/*
 * This file contains NDIS5.X specific procedure definitions in NDIS driver.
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
#ifndef _PARA_NDIS5_H
#define _PARA_NDIS5_H

#include "ndis56common.h"

#ifndef NDIS51_MINIPORT
#ifndef NTDDI_VERSION
// The Windows 2000 ndis.h of the Windows Server 2003 DDK (which predates
// NTDDI_VERSION; the WDK has it): NDIS 5.0 carries only the 802.1p priority,
// in the per-packet info slot NDIS 5.1 renamed from Ieee8021pPriority to
// Ieee8021QInfo, and has no NDIS_PACKET_8021Q_INFO. Same layout as NDIS 5.1:
// priority in bits 0-2. The WDK ndis.h has both for NDIS 5.0 builds too.
#define Ieee8021QInfo Ieee8021pPriority

#pragma warning(push)
#pragma warning(disable:4201) // nameless struct/union, as in the NDIS 5.1 ndis.h
typedef struct _NDIS_PACKET_8021Q_INFO
{
    union
    {
        struct
        {
            UINT32 UserPriority      : 3;
            UINT32 CanonicalFormatId : 1;
            UINT32 VlanId            : 12;
            UINT32 Reserved          : 16;
        } TagHeader;
        PVOID Value;
    };
} NDIS_PACKET_8021Q_INFO, *PNDIS_PACKET_8021Q_INFO;
#pragma warning(pop)
#endif // NTDDI_VERSION

// NDIS 5.1 shorthands with NDIS 5.0 equivalents
#ifndef NdisQueryPacketLength
#define NdisQueryPacketLength(_Packet, _TotalPacketLength) \
    NdisQueryPacket(_Packet, NULL, NULL, NULL, _TotalPacketLength)
#endif

#ifndef NDIS_TASK_TCP_LARGE_SEND_V0
// version field of NDIS_TASK_TCP_LARGE_SEND, 0 in NDIS 5.0 as well
#define NDIS_TASK_TCP_LARGE_SEND_V0 0
#endif
#endif


NDIS_STATUS ParaNdis5_SetOID(IN NDIS_HANDLE MiniportAdapterContext,
                                            IN NDIS_OID Oid,
                                            IN PVOID InformationBuffer,
                                            IN ULONG InformationBufferLength,
                                            OUT PULONG BytesRead,
                                            OUT PULONG BytesNeeded);

NDIS_STATUS ParaNdis5_QueryOID(IN NDIS_HANDLE  MiniportAdapterContext,
                                              IN NDIS_OID     Oid,
                                              IN PVOID        InformationBuffer,
                                              IN ULONG        InformationBufferLength,
                                              OUT PULONG      BytesWritten,
                                              OUT PULONG      BytesNeeded);


VOID ParaNdis5_SendPackets(IN NDIS_HANDLE MiniportAdapterContext,
                               IN PPNDIS_PACKET PacketArray,
                               IN UINT NumberOfPackets);


VOID ParaNdis5_ReturnPacket(IN NDIS_HANDLE  MiniportAdapterContext,IN PNDIS_PACKET Packet);

VOID ParaNdis5_IndicateConnect(PARANDIS_ADAPTER *pContext, BOOLEAN bConnected);


//NDIS 5.1 related functions
#ifdef NDIS51_MINIPORT
VOID ParaNdis5_CancelSendPackets(IN NDIS_HANDLE MiniportAdapterContext,IN PVOID CancelId);
#endif

NDIS_STATUS ParaNdis5_StopSend(
    PARANDIS_ADAPTER *pContext,
    BOOLEAN bStop,
    ONPAUSECOMPLETEPROC Callback);
NDIS_STATUS ParaNdis5_StopReceive(
    PARANDIS_ADAPTER *pContext,
    BOOLEAN bStop,
    ONPAUSECOMPLETEPROC Callback
    );
VOID ParaNdis5_HandleDPC(
    IN NDIS_HANDLE MiniportAdapterContext);

typedef struct _tagPowerWorkItem
{
    NDIS_WORK_ITEM              wi;
    PPARANDIS_ADAPTER           pContext;
    NDIS_DEVICE_POWER_STATE     state;
}tPowerWorkItem;

typedef struct _tagGeneralWorkItem
{
    NDIS_WORK_ITEM              wi;
    PPARANDIS_ADAPTER           pContext;
}tGeneralWorkItem;

#endif    // _PARA_NDIS5_H
