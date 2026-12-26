/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * VDI on-disk format definitions extracted and adapted from QEMU block/vdi.c
 * Copyright (c) 2009, 2012 Stefan Weil
 */
#ifndef _VDLOOP_VDI_FORMAT_H
#define _VDLOOP_VDI_FORMAT_H

#include <linux/types.h>

#define VDI_SIGNATURE       0xbeda107fU
#define VDI_VERSION_1_1     0x00010001U

#define VDI_TYPE_DYNAMIC    1U
#define VDI_TYPE_STATIC     2U

#define VDI_UNALLOCATED     0xffffffffU
#define VDI_DISCARDED       0xfffffffeU
#define VDI_IS_ALLOCATED(x) ((x) < VDI_DISCARDED)

#define VDI_DEFAULT_BLOCK_SIZE (1024U * 1024U)

struct vdi_header {
	char text[0x40];
	__u32 signature;
	__u32 version;
	__u32 header_size;
	__u32 image_type;
	__u32 image_flags;
	char description[256];
	__u32 offset_bmap;
	__u32 offset_data;
	__u32 cylinders;
	__u32 heads;
	__u32 sectors;
	__u32 sector_size;
	__u32 unused1;
	__u64 disk_size;
	__u32 block_size;
	__u32 block_extra;
	__u32 blocks_in_image;
	__u32 blocks_allocated;
	__u8 uuid_image[16];
	__u8 uuid_last_snap[16];
	__u8 uuid_link[16];
	__u8 uuid_parent[16];
	__u64 unused2[7];
} __attribute__((packed));

#endif /* _VDLOOP_VDI_FORMAT_H */
