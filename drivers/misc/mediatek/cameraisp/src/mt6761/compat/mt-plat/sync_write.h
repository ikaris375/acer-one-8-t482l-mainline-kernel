/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MT_PLAT_SYNC_WRITE_COMPAT_H
#define _MT_PLAT_SYNC_WRITE_COMPAT_H

#include <linux/io.h>

#define mt_reg_sync_writel(v, a) \
	do { writel((v), (void __iomem *)(unsigned long)(a)); mb(); } while (0)
#define mt65xx_reg_sync_writel(v, a) mt_reg_sync_writel((v), (a))

#endif
