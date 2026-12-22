// SPDX-License-Identifier: GPL-2.0
/*
 * mt6765-afe-clk.c  --  MediaTek MT6765 AFE clock control
 */

#include <linux/clk.h>
#include "mt6765-afe-common.h"
#include "mt6765-afe-clk.h"

enum {
	CLK_AFE,
	CLK_DAC,
	CLK_DAC_PREDIS,
	CLK_ADC,
	CLK_TML,
	CLK_INFRA_AUDIO,
	CLK_MTKAIF_26M,
	CLK_TOP_MUX_AUDIO,
	CLK_TOP_MUX_AUDIO_INT,
	CLK_TOP_SYSPLL1_D4,
	CLK_TOP_CLK26M,
	CLK_NUM
};

static const char * const aud_clks[CLK_NUM] = {
	[CLK_AFE] = "aud_afe_clk",
	[CLK_DAC] = "aud_dac_clk",
	[CLK_DAC_PREDIS] = "aud_dac_predis_clk",
	[CLK_ADC] = "aud_adc_clk",
	[CLK_TML] = "aud_tml_clk",
	[CLK_INFRA_AUDIO] = "aud_infra_clk",
	[CLK_MTKAIF_26M] = "mtkaif_26m_clk",
	[CLK_TOP_MUX_AUDIO] = "top_mux_audio",
	[CLK_TOP_MUX_AUDIO_INT] = "top_mux_audio_int",
	[CLK_TOP_SYSPLL1_D4] = "top_sys_pll1_d4",
	[CLK_TOP_CLK26M] = "top_clk26m_clk",
};

int mt6765_init_clock(struct mtk_base_afe *afe)
{
	struct mt6765_afe_private *afe_priv = afe->platform_priv;
	int i;

	afe_priv->clk = devm_kcalloc(afe->dev, CLK_NUM, sizeof(*afe_priv->clk),
				     GFP_KERNEL);
	if (!afe_priv->clk)
		return -ENOMEM;

	for (i = 0; i < CLK_NUM; i++) {
		afe_priv->clk[i] = devm_clk_get(afe->dev, aud_clks[i]);
		if (IS_ERR(afe_priv->clk[i])) {
			dev_err(afe->dev, "failed to get %s: %ld\n",
				aud_clks[i], PTR_ERR(afe_priv->clk[i]));
			return PTR_ERR(afe_priv->clk[i]);
		}
	}

	return 0;
}

int mt6765_afe_enable_clock(struct mtk_base_afe *afe)
{
	struct mt6765_afe_private *afe_priv = afe->platform_priv;
	int ret;

	ret = clk_prepare_enable(afe_priv->clk[CLK_INFRA_AUDIO]);
	if (ret)
		return ret;

	ret = clk_prepare_enable(afe_priv->clk[CLK_MTKAIF_26M]);
	if (ret)
		goto err_infra;

	ret = clk_prepare_enable(afe_priv->clk[CLK_TOP_MUX_AUDIO]);
	if (ret)
		goto err_26m;

	ret = clk_set_parent(afe_priv->clk[CLK_TOP_MUX_AUDIO],
			     afe_priv->clk[CLK_TOP_CLK26M]);
	if (ret)
		goto err_mux_aud;

	ret = clk_prepare_enable(afe_priv->clk[CLK_TOP_MUX_AUDIO_INT]);
	if (ret)
		goto err_mux_aud;

	ret = clk_set_parent(afe_priv->clk[CLK_TOP_MUX_AUDIO_INT],
			     afe_priv->clk[CLK_TOP_SYSPLL1_D4]);
	if (ret)
		goto err_mux_int;

	ret = clk_prepare_enable(afe_priv->clk[CLK_AFE]);
	if (ret)
		goto err_mux_int;

	return 0;

err_mux_int:
	clk_disable_unprepare(afe_priv->clk[CLK_TOP_MUX_AUDIO_INT]);
err_mux_aud:
	clk_disable_unprepare(afe_priv->clk[CLK_TOP_MUX_AUDIO]);
err_26m:
	clk_disable_unprepare(afe_priv->clk[CLK_MTKAIF_26M]);
err_infra:
	clk_disable_unprepare(afe_priv->clk[CLK_INFRA_AUDIO]);
	return ret;
}

void mt6765_afe_disable_clock(struct mtk_base_afe *afe)
{
	struct mt6765_afe_private *afe_priv = afe->platform_priv;

	clk_disable_unprepare(afe_priv->clk[CLK_AFE]);
	clk_disable_unprepare(afe_priv->clk[CLK_TOP_MUX_AUDIO_INT]);
	clk_disable_unprepare(afe_priv->clk[CLK_TOP_MUX_AUDIO]);
	clk_disable_unprepare(afe_priv->clk[CLK_MTKAIF_26M]);
	clk_disable_unprepare(afe_priv->clk[CLK_INFRA_AUDIO]);
}
