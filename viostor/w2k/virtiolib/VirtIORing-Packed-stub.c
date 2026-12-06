/*
 * Windows 2000 / 2003 DDK build only: stand-in for VirtIO\VirtIORing-Packed.c.
 *
 * Packed rings need VIRTIO_F_RING_PACKED, a virtio 1.0 feature that legacy
 * devices cannot negotiate, so these are never called with packed = true.
 */
#include "osdep.h"
#include "virtio_pci.h"
#include "virtio.h"
#include "kdebugprint.h"
#include "virtio_ring.h"
#include "windows\virtio_ring_allocation.h"

unsigned int vring_control_block_size_packed(u16 qsize)
{
    UNREFERENCED_PARAMETER(qsize);
    return 0;
}

unsigned long vring_size_packed(unsigned int num, unsigned long align)
{
    UNREFERENCED_PARAMETER(num);
    UNREFERENCED_PARAMETER(align);
    return 0;
}

struct virtqueue *vring_new_virtqueue_packed(
    unsigned int index,
    unsigned int num,
    unsigned int vring_align,
    VirtIODevice *vdev,
    void *pages,
    void (*notify)(struct virtqueue *),
    void *control)
{
    UNREFERENCED_PARAMETER(index);
    UNREFERENCED_PARAMETER(num);
    UNREFERENCED_PARAMETER(vring_align);
    UNREFERENCED_PARAMETER(vdev);
    UNREFERENCED_PARAMETER(pages);
    UNREFERENCED_PARAMETER(notify);
    UNREFERENCED_PARAMETER(control);
    return NULL;
}
