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
#define StorPortGetStartIoPerfParams(h, s, p)   STOR_STATUS_UNSUCCESSFUL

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
