/* SPDX-License-Identifier: GPL-2.0 */
/*
 * mt6765-afe-clk.h  --  MediaTek MT6765 AFE clock control
 */

#ifndef _MT6765_AFE_CLK_H_
#define _MT6765_AFE_CLK_H_

struct mtk_base_afe;

int mt6765_init_clock(struct mtk_base_afe *afe);
int mt6765_afe_enable_clock(struct mtk_base_afe *afe);
void mt6765_afe_disable_clock(struct mtk_base_afe *afe);

#endif
