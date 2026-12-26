/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Pluggable virtual disk backend interface, inspired by VirtualBox
 * include/VBox/vd-image-backend.h (VDIMAGEBACKEND).
 */
#ifndef _VDLOOP_BACKEND_IFACE_H
#define _VDLOOP_BACKEND_IFACE_H

#ifdef __KERNEL__
#include <linux/types.h>
struct file;
struct vdloop_device;

struct vdloop_fmt_ops {
	const char *name;
	int (*open)(struct vdloop_device *lo, struct file *file, u64 *virtual_size);
	void (*close)(struct vdloop_device *lo);
	int (*read)(struct vdloop_device *lo, void *buf, size_t len, loff_t pos);
	int (*write)(struct vdloop_device *lo, const void *buf, size_t len, loff_t pos);
	int (*flush)(struct vdloop_device *lo);
	int (*discard)(struct vdloop_device *lo, size_t len, loff_t pos);
	int (*compact)(struct vdloop_device *lo);
};

void *vdloop_get_priv(struct vdloop_device *lo);
void vdloop_set_priv(struct vdloop_device *lo, void *priv);
#endif

#endif /* _VDLOOP_BACKEND_IFACE_H */
