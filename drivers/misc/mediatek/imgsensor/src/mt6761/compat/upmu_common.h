/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _UPMU_COMMON_COMPAT_H
#define _UPMU_COMMON_COMPAT_H

enum {
	INT_VCAMA_OC = 0,
	INT_VCAMD_OC = 1,
	INT_VCAMIO_OC = 2,
};

static inline void pmic_register_interrupt_callback(unsigned int intNo,
						    void (*callback)(void))
{
}

static inline void pmic_enable_interrupt(unsigned int intNo, unsigned int en,
					 char *str)
{
}

#endif
