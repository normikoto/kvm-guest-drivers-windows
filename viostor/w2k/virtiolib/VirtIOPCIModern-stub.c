/*
 * Windows 2000 / 2003 DDK build only: stand-in for VirtIO\VirtIOPCIModern.c.
 *
 * The Windows 2000 build works with legacy virtio devices, and the virtio 1.0
 * ("modern") code needs a C99 compiler and PCI definitions the 2003 DDK
 * lacks. Reporting STATUS_DEVICE_NOT_CONNECTED makes
 * virtio_device_initialize() fall back to the legacy interface.
 */
#include "osdep.h"
#include "virtio_pci.h"
#include "virtio.h"
#include "kdebugprint.h"
#include "virtio_ring.h"
#include "virtio_pci_common.h"

NTSTATUS vio_modern_initialize(VirtIODevice *vdev)
{
    UNREFERENCED_PARAMETER(vdev);
    return STATUS_DEVICE_NOT_CONNECTED;
}
