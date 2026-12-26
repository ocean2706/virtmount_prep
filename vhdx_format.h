/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * VHDX / VPC on-disk format definitions adapted from QEMU block/vhdx.h
 */
#ifndef _VDLOOP_VHDX_FORMAT_H
#define _VDLOOP_VHDX_FORMAT_H

#include <linux/types.h>

#define VHDX_FILE_ID_SIGNATURE   0x656c696678646876ULL /* "vhdxfile" */
#define VHDX_HEADER_SIGNATURE    0x64616568U           /* "head" */
#define VHDX_REGION_SIGNATURE    0x69676572U           /* "regi" */

#define VHDX_HEADER_SECTION_START 0x00000000ULL
#define VHDX_HEADER1_OFFSET       0x00010000ULL
#define VHDX_HEADER2_OFFSET       0x00020000ULL
#define VHDX_REGION_TABLE_OFFSET  0x00030000ULL

struct vhdx_file_identifier {
	__u64 signature;
	__u16 creator[256];
} __attribute__((packed));

struct vhdx_header {
	__u32 signature;
	__u32 checksum;
	__u64 sequence_number;
	__u8  file_write_guid[16];
	__u8  data_write_guid[16];
	__u8  log_guid[16];
	__u16 log_version;
	__u16 version;
	__u32 log_length;
	__u64 log_offset;
} __attribute__((packed));

#endif /* _VDLOOP_VHDX_FORMAT_H */
