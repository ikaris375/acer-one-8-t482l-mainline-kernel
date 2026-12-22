/* SPDX-License-Identifier: GPL-2.0 */
/*
 * mt6765-afe-common.h  --  MediaTek MT6765 audio driver definitions
 *
 * Copyright (c) 2024 MediaTek Inc.
 */

#ifndef _MT_6765_AFE_COMMON_H_
#define _MT_6765_AFE_COMMON_H_

#include <sound/soc.h>
#include <linux/regmap.h>
#include "../common/mtk-base-afe.h"

enum {
	MT6765_MEMIF_DL1,
	MT6765_MEMIF_VUL,
	MT6765_MEMIF_NUM,
	MT6765_DAI_ADDA = MT6765_MEMIF_NUM,
	MT6765_DAI_NUM,
};

enum {
	MT6765_IRQ_1,
	MT6765_IRQ_2,
	MT6765_IRQ_NUM,
};

struct clk;

struct mt6765_afe_private {
	struct clk **clk;
	int mtkaif_calibration_ok;
	int mtkaif_chosen_phase[4];
	int mtkaif_phase_cycle[4];
};

unsigned int mt6765_general_rate_transform(struct device *dev,
					   unsigned int rate);
unsigned int mt6765_rate_transform(struct device *dev,
				   unsigned int rate, int aud_blk);

int mt6765_dai_adda_register(struct mtk_base_afe *afe);

#endif
