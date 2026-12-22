/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _CCU_INC_COMPAT_H
#define _CCU_INC_COMPAT_H

#include <linux/types.h>

struct ccu_sensor_info {
	int slave_addr;
	const char *sensor_name_string;
	int i2c_id;
};

static inline void ccu_set_sensor_info(int sensor_idx,
				       struct ccu_sensor_info *info)
{
}

static inline void ccu_set_current_fps(int fps)
{
}

#endif
