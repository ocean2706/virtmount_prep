/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * VMDK4 sparse extent on-disk format definitions adapted from QEMU block/vmdk.c
 */
#ifndef _VDLOOP_VMDK_FORMAT_H
#define _VDLOOP_VMDK_FORMAT_H

#include <linux/types.h>

#define VMDK4_MAGIC (('V' << 24) | ('M' << 16) | ('D' << 8) | 'K') /* 0x564d444b */

struct vmdk4_header {
	__u32 version;
	__u32 flags;
	__u64 capacity;
	__u64 grain_size;
	__u64 desc_offset;
	__u64 desc_size;
	__u32 num_gtes_per_gt;
	__u64 rgd_offset;
	__u64 gd_offset;
	__u64 grain_offset;
	__u8  filler[1];
	__u8  check_bytes[4];
	__u16 compress_algorithm;
} __attribute__((packed));

#endif /* _VDLOOP_VMDK_FORMAT_H */
