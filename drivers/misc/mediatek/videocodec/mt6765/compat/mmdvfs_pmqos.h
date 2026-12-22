#ifndef _COMPAT_MMDVFS_PMQOS_H
#define _COMPAT_MMDVFS_PMQOS_H
#include <linux/errno.h>
#include <linux/pm_qos.h>
#define MAX_FREQ_STEP 8
#define PM_QOS_VDEC_FREQ 0
#define PM_QOS_VENC_FREQ 1
#define PM_QOS_MM_MEMORY_BANDWIDTH 0
static inline void pm_qos_add_request(struct pm_qos_request *req, int cls, s32 val) {}
static inline void pm_qos_update_request(struct pm_qos_request *req, s32 val) {}
static inline int mmdvfs_qos_get_freq_steps(int idx, u64 *steps, u32 *size) { *size = 0; return -EINVAL; }
static inline int get_detect_count(void) { return 0; }
static inline void set_detect_count(int c) {}
#endif
