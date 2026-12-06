//////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) 2007  Qumranet All Rights Reserved
//
// Module Name:
// osdep.h
//
// Abstract:
// Windows OS dependent definitions of data types
//
// Author:
// Yan Vugenfirer  - February 2007.
//
//////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <ntddk.h>

#ifdef VIRTIO_NO_PCI_COMMON_HEADER
// Old DDKs (e.g. Windows Server 2003 DDK) only have PCI_COMMON_CONFIG, whose
// leading fields have the same layout as PCI_COMMON_HEADER.
typedef PCI_COMMON_CONFIG PCI_COMMON_HEADER, *PPCI_COMMON_HEADER;
#endif

#define ENOSPC 1

#ifndef ARRAYSIZE
#define ARRAYSIZE(A) (sizeof(A) / sizeof((A)[0]))
#endif

#if !defined(__cplusplus) && !defined(bool)
// Important note: in MSFT C++ bool length is 1 bytes
// C++ does not define length of bool
// inconsistent definition of 'bool' may create compatibility problems
#define bool u8
#define false FALSE
#define true TRUE
#endif

#define inline __forceinline
#define SMP_CACHE_BYTES 64
