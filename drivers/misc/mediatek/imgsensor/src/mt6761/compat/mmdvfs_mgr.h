/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MMDVFS_MGR_COMPAT_H
#define _MMDVFS_MGR_COMPAT_H

#define MMSYS_CLK_HIGH   0
#define MMSYS_CLK_MEDIUM 1
#define MMSYS_CLK_LOW    2

static inline int mmdvfs_get_stable_isp_clk(void)
{
	return MMSYS_CLK_LOW;
}

static inline int mmdvfs_register_mmclk_switch_cb(
	int (*cb)(int, int), int id)
{
	return 0;
}

#endif
