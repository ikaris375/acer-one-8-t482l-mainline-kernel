/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MMDVFS_PMQOS_COMPAT_H
#define _MMDVFS_PMQOS_COMPAT_H

#include <linux/pm_qos.h>

#define PM_QOS_CAM_FREQ 0
#define PM_QOS_MM_MEMORY_BANDWIDTH 1
#define MAX_FREQ_STEP   16

static inline void pm_qos_add_request(struct pm_qos_request *req,
				      int pm_qos_class, s32 value)
{
}

static inline void pm_qos_remove_request(struct pm_qos_request *req)
{
}

static inline void pm_qos_update_request(struct pm_qos_request *req,
					 s32 new_value)
{
}

static inline int mmdvfs_qos_get_freq_steps(u32 pm_qos_class, u64 *freq_steps,
					    u32 *step_size)
{
	if (step_size)
		*step_size = 0;
	return 0;
}

static inline u64 mmdvfs_qos_get_freq(u32 pm_qos_class)
{
	return 0;
}

#endif
