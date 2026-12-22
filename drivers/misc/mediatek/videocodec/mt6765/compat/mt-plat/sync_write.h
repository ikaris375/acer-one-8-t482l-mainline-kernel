#ifndef _COMPAT_SYNC_WRITE_H
#define _COMPAT_SYNC_WRITE_H
#include <linux/io.h>
#define mt_reg_sync_writel(v, a) writel((v), (void __iomem *)(a))
#endif
