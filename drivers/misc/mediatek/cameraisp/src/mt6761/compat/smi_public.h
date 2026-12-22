/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _SMI_PUBLIC_COMPAT_H
#define _SMI_PUBLIC_COMPAT_H

#define SMI_LARB2_REG_INDX 2
#define SMI_PARAM_BUS_OPTIMIZATION 0

static inline int smi_bus_prepare_enable(int larb_index, const char *user,
	bool pm)
{
	return 0;
}

static inline int smi_bus_disable_unprepare(int larb_index, const char *user,
	bool pm)
{
	return 0;
}

#define smi_debug_bus_hang_detect(...) 0
#define get_detect_count() 0
#define set_detect_count(x) do {} while (0)

#endif
