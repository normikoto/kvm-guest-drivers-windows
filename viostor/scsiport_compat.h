/*
 * StorPort -> ScsiPort mappings for the ScsiPort (Windows 2000) build.
 *
 * The driver is written against StorPort. When it is built as a ScsiPort
 * miniport (see viostor_port.h), this header maps the StorPort routines
 * that have a direct ScsiPort equivalent.
 * StorPort-only facilities (DPCs, StorPortBusy, MSI, perf options,
 * passive initialization, ...) are left unmapped on purpose, so that
 * every use of them has to be dealt with explicitly under USE_STORPORT.
 *
 * Copyright (c) 2008-2017 Red Hat, Inc.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met :
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and / or other materials provided with the distribution.
 * 3. Neither the names of the copyright holders nor the names of their contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
#ifndef ___VIOSTOR_SCSIPORT_COMPAT_H___
#define ___VIOSTOR_SCSIPORT_COMPAT_H___

#ifndef USE_SCSIPORT
#error scsiport_compat.h is only for the ScsiPort build, include viostor_port.h
#endif

#include <scsi.h>

/*
 * The Windows Server 2003 DDK predates NTDDI_VERSION, and WDK 6001 predates
 * NTDDI_WIN7 and NTDDI_WIN8. Without these, a test such as
 * (NTDDI_VERSION >= NTDDI_WIN7) would compare with 0 and be true.
 */
#ifndef NTDDI_WIN2K
#define NTDDI_WIN2K                     0x05000000
#endif
#ifndef NTDDI_WINXP
#define NTDDI_WINXP                     0x05010000
#endif
#ifndef NTDDI_WS03
#define NTDDI_WS03                      0x05020000
#endif
#ifndef NTDDI_VISTA
#define NTDDI_VISTA                     0x06000000
#endif
#ifndef NTDDI_WIN7
#define NTDDI_WIN7                      0x06010000
/*
 * Headers that predate Windows 7 (the 2003 DDK, WDK 6001): INQUIRYDATA has
 * the whole version byte; ANSIVersion is its low bits.
 */
#define ANSIVersion Versions
#endif
#ifndef NTDDI_WIN8
#define NTDDI_WIN8                      0x06020000
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION                   NTDDI_WIN2K
#endif

#ifndef SCSIOP_READ16
/*
 * The Windows 2000 scsi.h of the 2003 DDK predates 12- and 16-byte CDBs,
 * VPD pages and the newer sense codes. Provide what viostor uses, as the
 * newer headers define it.
 */
#define SCSIOP_READ12                   0xA8
#define SCSIOP_WRITE12                  0xAA
#define SCSIOP_WRITE_VERIFY12           0xAE
#define SCSIOP_READ16                   0x88
#define SCSIOP_WRITE16                  0x8A
#define SCSIOP_WRITE_VERIFY16           0x8E
#define SCSIOP_VERIFY16                 0x8F
#define SCSIOP_SYNCHRONIZE_CACHE16      0x91
#define SCSIOP_READ_CAPACITY16          0x9E
#define SCSIOP_RESERVE_UNIT10           0x56
#define SCSIOP_RELEASE_UNIT10           0x57

#define SCSI_ADSENSE_WRITE_PROTECT      0x27
#define SCSI_ADSENSE_PARAMETERS_CHANGED 0x2A

#define MODE_PAGE_VENDOR_SPECIFIC       0x00

/* Never sent by ScsiPort on Windows 2000, but named in VirtIoStartIo. */
#define SRB_FUNCTION_RESET_LOGICAL_UNIT 0x20
#define SRB_FUNCTION_POWER              0x24

#define VPD_SUPPORTED_PAGES             0x00
#define VPD_SERIAL_NUMBER               0x80
#define VPD_DEVICE_IDENTIFIERS          0x83

/*
 * CDB in this scsi.h has no CDB6INQUIRY3, CDB16 or READ_CAPACITY16 member,
 * and a union cannot be extended. Use a CDB union of our own with the
 * members viostor uses, laid out as in scsi.h; SRB_CDB() and every CDB
 * pointer in viostor are PCDB, which is redirected to it.
 */
typedef union _VIOSTOR_CDB {
    struct {
        UCHAR OperationCode;
        UCHAR Immediate : 1;
        UCHAR CommandUniqueBits : 4;
        UCHAR LogicalUnitNumber : 3;
        UCHAR CommandUniqueBytes[3];
        UCHAR Link : 1;
        UCHAR Flag : 1;
        UCHAR Reserved : 4;
        UCHAR VendorUnique : 2;
    } CDB6GENERIC;
    struct {
        UCHAR OperationCode;
        UCHAR LogicalBlockMsb1 : 5;
        UCHAR LogicalUnitNumber : 3;
        UCHAR LogicalBlockMsb0;
        UCHAR LogicalBlockLsb;
        UCHAR TransferBlocks;
        UCHAR Control;
    } CDB6READWRITE;
    struct {
        UCHAR OperationCode;
        UCHAR EnableVitalProductData : 1;
        UCHAR CommandSupportData : 1;
        UCHAR Reserved1 : 6;
        UCHAR PageCode;
        UCHAR Reserved2;
        UCHAR AllocationLength;
        UCHAR Control;
    } CDB6INQUIRY3;
    struct {
        UCHAR OperationCode;
        UCHAR RelativeAddress : 1;
        UCHAR Reserved1 : 2;
        UCHAR ForceUnitAccess : 1;
        UCHAR DisablePageOut : 1;
        UCHAR LogicalUnitNumber : 3;
        UCHAR LogicalBlockByte0;
        UCHAR LogicalBlockByte1;
        UCHAR LogicalBlockByte2;
        UCHAR LogicalBlockByte3;
        UCHAR Reserved2;
        UCHAR TransferBlocksMsb;
        UCHAR TransferBlocksLsb;
        UCHAR Control;
    } CDB10;
    struct {
        UCHAR OperationCode;
        UCHAR RelativeAddress : 1;
        UCHAR Reserved1 : 2;
        UCHAR ForceUnitAccess : 1;
        UCHAR DisablePageOut : 1;
        UCHAR LogicalUnitNumber : 3;
        UCHAR LogicalBlock[4];
        UCHAR TransferLength[4];
        UCHAR Reserved2;
        UCHAR Control;
    } CDB12;
    struct {
        UCHAR OperationCode;
        UCHAR Reserved1 : 3;
        UCHAR ForceUnitAccess : 1;
        UCHAR DisablePageOut : 1;
        UCHAR Protection : 3;
        UCHAR LogicalBlock[8];
        UCHAR TransferLength[4];
        UCHAR Reserved2;
        UCHAR Control;
    } CDB16;
    struct {
        UCHAR OperationCode;
        UCHAR ServiceAction : 5;
        UCHAR Reserved1 : 3;
        UCHAR LogicalBlock[8];
        UCHAR BlockCount[4];
        UCHAR PMI : 1;
        UCHAR Reserved2 : 7;
        UCHAR Control;
    } READ_CAPACITY16;
    struct {
        UCHAR OperationCode;
        UCHAR Reserved1 : 3;
        UCHAR Dbd : 1;
        UCHAR Reserved2 : 1;
        UCHAR LogicalUnitNumber : 3;
        UCHAR PageCode : 6;
        UCHAR Pc : 2;
        UCHAR Reserved3;
        UCHAR AllocationLength;
        UCHAR Control;
    } MODE_SENSE;
    UCHAR AsByte[16];
} VIOSTOR_CDB, *PVIOSTOR_CDB;
#define PCDB PVIOSTOR_CDB

typedef struct _READ_CAPACITY_DATA_EX {
    LARGE_INTEGER LogicalBlockAddress;
    ULONG BytesPerBlock;
} READ_CAPACITY_DATA_EX, *PREAD_CAPACITY_DATA_EX;

typedef union _EIGHT_BYTE {
    struct {
        UCHAR Byte0;
        UCHAR Byte1;
        UCHAR Byte2;
        UCHAR Byte3;
        UCHAR Byte4;
        UCHAR Byte5;
        UCHAR Byte6;
        UCHAR Byte7;
    };
    ULONGLONG AsULongLong;
} EIGHT_BYTE, *PEIGHT_BYTE;

#define REVERSE_BYTES_QUAD(Destination, Source) {           \
    PEIGHT_BYTE d = (PEIGHT_BYTE)(Destination);             \
    PEIGHT_BYTE s = (PEIGHT_BYTE)(Source);                  \
    d->Byte7 = s->Byte0;                                    \
    d->Byte6 = s->Byte1;                                    \
    d->Byte5 = s->Byte2;                                    \
    d->Byte4 = s->Byte3;                                    \
    d->Byte3 = s->Byte4;                                    \
    d->Byte2 = s->Byte5;                                    \
    d->Byte1 = s->Byte6;                                    \
    d->Byte0 = s->Byte7;                                    \
}

typedef enum _VPD_CODE_SET {
    VpdCodeSetReserved = 0,
    VpdCodeSetBinary = 1,
    VpdCodeSetAscii = 2,
    VpdCodeSetUTF8 = 3
} VPD_CODE_SET, *PVPD_CODE_SET;

typedef enum _VPD_IDENTIFIER_TYPE {
    VpdIdentifierTypeVendorSpecific = 0,
    VpdIdentifierTypeVendorId = 1,
    VpdIdentifierTypeEUI64 = 2,
    VpdIdentifierTypeFCPHName = 3,
    VpdIdentifierTypePortRelative = 4,
    VpdIdentifierTypeTargetPortGroup = 5,
    VpdIdentifierTypeLogicalUnitGroup = 6,
    VpdIdentifierTypeMD5LogicalUnitId = 7,
    VpdIdentifierTypeSCSINameString = 8
} VPD_IDENTIFIER_TYPE, *PVPD_IDENTIFIER_TYPE;

/* zero-sized trailing arrays, as in the newer scsi.h */
#pragma warning(push)
#pragma warning(disable: 4200)

typedef struct _VPD_SUPPORTED_PAGES_PAGE {
    UCHAR DeviceType : 5;
    UCHAR DeviceTypeQualifier : 3;
    UCHAR PageCode;
    UCHAR Reserved;
    UCHAR PageLength;
    UCHAR SupportedPageList[0];
} VPD_SUPPORTED_PAGES_PAGE, *PVPD_SUPPORTED_PAGES_PAGE;

typedef struct _VPD_SERIAL_NUMBER_PAGE {
    UCHAR DeviceType : 5;
    UCHAR DeviceTypeQualifier : 3;
    UCHAR PageCode;
    UCHAR Reserved;
    UCHAR PageLength;
    UCHAR SerialNumber[0];
} VPD_SERIAL_NUMBER_PAGE, *PVPD_SERIAL_NUMBER_PAGE;

typedef struct _VPD_IDENTIFICATION_DESCRIPTOR {
    UCHAR CodeSet : 4;          /* VPD_CODE_SET */
    UCHAR Reserved : 4;
    UCHAR IdentifierType : 4;   /* VPD_IDENTIFIER_TYPE */
    UCHAR Association : 2;
    UCHAR Reserved2 : 2;
    UCHAR Reserved3;
    UCHAR IdentifierLength;
    UCHAR Identifier[0];
} VPD_IDENTIFICATION_DESCRIPTOR, *PVPD_IDENTIFICATION_DESCRIPTOR;

typedef struct _VPD_IDENTIFICATION_PAGE {
    UCHAR DeviceType : 5;
    UCHAR DeviceTypeQualifier : 3;
    UCHAR PageCode;
    UCHAR Reserved;
    UCHAR PageLength;
    UCHAR Descriptors[0];
} VPD_IDENTIFICATION_PAGE, *PVPD_IDENTIFICATION_PAGE;

#pragma warning(pop)
#endif /* SCSIOP_READ16 */

/* storport.h brings min()/max() in; the Windows 2000 headers do not. */
#ifndef min
#define min(a,b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a,b) (((a) > (b)) ? (a) : (b))
#endif

typedef SCSI_PHYSICAL_ADDRESS STOR_PHYSICAL_ADDRESS, *PSTOR_PHYSICAL_ADDRESS;

/*
 * ScsiPort serialises HwStartIo and HwInterrupt on the adapter's interrupt
 * spinlock, so the per-queue locks the StorPort build takes are not needed.
 * VioStorVQLock/VioStorVQUnlock are no-ops on this handle.
 */
typedef struct _STOR_LOCK_HANDLE {
    ULONG Unused;
} STOR_LOCK_HANDLE, *PSTOR_LOCK_HANDLE;

#define STOR_STATUS_SUCCESS             0x00000000L
#define STOR_STATUS_UNSUCCESSFUL        0xC1000001L

/*
 * The ScsiPort build always has a single queue (num_queues == 1), so the
 * multi-queue paths that ask StorPort which queue to use are not taken.
 * Should one be, the call fails and the caller falls back to queue 0.
 */
typedef struct _STARTIO_PERFORMANCE_PARAMETERS {
    ULONG Version;
    ULONG Size;
    ULONG MessageNumber;
    ULONG ChannelNumber;
} STARTIO_PERFORMANCE_PARAMETERS, *PSTARTIO_PERFORMANCE_PARAMETERS;

static __inline ULONG
StorPortGetStartIoPerfParams(
    IN PVOID HwDeviceExtension,
    IN PSCSI_REQUEST_BLOCK Srb,
    IN OUT PSTARTIO_PERFORMANCE_PARAMETERS StartIoPerfParams
    )
{
    UNREFERENCED_PARAMETER(HwDeviceExtension);
    UNREFERENCED_PARAMETER(Srb);
    StartIoPerfParams->MessageNumber = 0;
    StartIoPerfParams->ChannelNumber = 0;
    return STOR_STATUS_UNSUCCESSFUL;
}

/* Same arguments in both port drivers. */
#define StorPortInitialize              ScsiPortInitialize
#define StorPortNotification            ScsiPortNotification
#define StorPortGetPhysicalAddress      ScsiPortGetPhysicalAddress
#define StorPortGetUncachedExtension    ScsiPortGetUncachedExtension
#define StorPortGetDeviceBase           ScsiPortGetDeviceBase
#define StorPortGetBusData              ScsiPortGetBusData
#define StorPortLogError                ScsiPortLogError
#define StorPortStallExecution          ScsiPortStallExecution
#define StorPortMoveMemory              ScsiPortMoveMemory
#define StorPortCopyMemory              ScsiPortMoveMemory

/* StorPort register access takes an unused HwDeviceExtension first. */
#define StorPortReadPortUchar(h, p)             ScsiPortReadPortUchar(p)
#define StorPortReadPortUshort(h, p)            ScsiPortReadPortUshort(p)
#define StorPortReadPortUlong(h, p)             ScsiPortReadPortUlong(p)
#define StorPortWritePortUchar(h, p, v)         ScsiPortWritePortUchar(p, v)
#define StorPortWritePortUshort(h, p, v)        ScsiPortWritePortUshort(p, v)
#define StorPortWritePortUlong(h, p, v)         ScsiPortWritePortUlong(p, v)
#define StorPortReadRegisterUchar(h, r)         ScsiPortReadRegisterUchar(r)
#define StorPortReadRegisterUshort(h, r)        ScsiPortReadRegisterUshort(r)
#define StorPortReadRegisterUlong(h, r)         ScsiPortReadRegisterUlong(r)
#define StorPortWriteRegisterUchar(h, r, v)     ScsiPortWriteRegisterUchar(r, v)
#define StorPortWriteRegisterUshort(h, r, v)    ScsiPortWriteRegisterUshort(r, v)
#define StorPortWriteRegisterUlong(h, r, v)     ScsiPortWriteRegisterUlong(r, v)

#endif ___VIOSTOR_SCSIPORT_COMPAT_H___
