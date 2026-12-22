/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _CMDQ_CORE_COMPAT_H
#define _CMDQ_CORE_COMPAT_H

#define CMDQ_GROUP_ISP 0

typedef int32_t (*CmdqClockOnCB)(uint64_t engineFlag);
typedef int32_t (*CmdqDumpInfoCB)(uint64_t engineFlag, int level);
typedef int32_t (*CmdqResetEngCB)(uint64_t engineFlag);
typedef int32_t (*CmdqClockOffCB)(uint64_t engineFlag);

static inline int32_t cmdqCoreRegisterCB(int group,
	CmdqClockOnCB clockOn, CmdqDumpInfoCB dumpInfo,
	CmdqResetEngCB resetEng, CmdqClockOffCB clockOff)
{
	return 0;
}

static inline int32_t cmdqCoreRegisterDebugRegDumpCB(void *begin, void *end)
{
	return 0;
}

#endif
