#pragma once

extern int virtioDebugLevel;
extern int bDebugPrint;
typedef void (*tDebugPrintFunc)(const char *format, ...);
extern tDebugPrintFunc VirtioDebugPrintProc;

#if defined(_MSC_VER) && _MSC_VER < 1400
// Compilers before Visual C++ 2005 (e.g. the Windows Server 2003 DDK) have
// no variadic macros, so DPrintf is a function that formats into a buffer.
#include <stdarg.h>
#include <ntstrsafe.h>
static __inline void VirtioDPrintf(int Level, const char *MSG, ...)
{
    char buf[256];
    va_list list;
    if ((!bDebugPrint) || Level > virtioDebugLevel)
        return;
    va_start(list, MSG);
    if (RtlStringCbVPrintfA(buf, sizeof(buf), MSG, list) != STATUS_INVALID_PARAMETER)
        VirtioDebugPrintProc("%s", buf);
    va_end(list);
}
#define DPrintf VirtioDPrintf
#else
#define DPrintf(Level, MSG, ...) if ((!bDebugPrint) || Level > virtioDebugLevel) {} else VirtioDebugPrintProc(MSG, __VA_ARGS__)
#endif

#define DEBUG_ENTRY(level)  DPrintf(level, "[%s]=>\n", __FUNCTION__)
#define DEBUG_EXIT_STATUS(level, status) DPrintf((status == NDIS_STATUS_SUCCESS ? level : 0), "[%s]<=0x%X\n", __FUNCTION__, (status))
