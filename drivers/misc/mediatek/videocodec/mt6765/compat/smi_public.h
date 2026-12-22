#ifndef _COMPAT_SMI_PUBLIC_H
#define _COMPAT_SMI_PUBLIC_H
#define SMI_LARB1_REG_INDX 1
#define SMI_PARAM_BUS_OPTIMIZATION 0
static inline int smi_bus_prepare_enable(int idx, const char *user, bool pm) { return 0; }
static inline int smi_bus_disable_unprepare(int idx, const char *user, bool pm) { return 0; }
static inline int smi_debug_bus_hang_detect(int a, int b, int c, int d) { return 0; }
#endif
