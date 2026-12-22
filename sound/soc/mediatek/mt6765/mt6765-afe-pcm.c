// SPDX-License-Identifier: GPL-2.0
/*
 * MediaTek ALSA SoC AFE platform driver for MT6765/MT6761
 */

#include <linux/delay.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/pm_runtime.h>

#include "mt6765-afe-common.h"
#include "mt6765-afe-clk.h"
#include "../mt8183/mt8183-interconnection.h"
#include "../mt8183/mt8183-reg.h"
#include "../common/mtk-afe-platform-driver.h"
#include "../common/mtk-afe-fe-dai.h"

enum {
	MTK_AFE_RATE_8K = 0,
	MTK_AFE_RATE_11K = 1,
	MTK_AFE_RATE_12K = 2,
	MTK_AFE_RATE_384K = 3,
	MTK_AFE_RATE_16K = 4,
	MTK_AFE_RATE_22K = 5,
	MTK_AFE_RATE_24K = 6,
	MTK_AFE_RATE_130K = 7,
	MTK_AFE_RATE_32K = 8,
	MTK_AFE_RATE_44K = 9,
	MTK_AFE_RATE_48K = 10,
	MTK_AFE_RATE_88K = 11,
	MTK_AFE_RATE_96K = 12,
	MTK_AFE_RATE_176K = 13,
	MTK_AFE_RATE_192K = 14,
	MTK_AFE_RATE_260K = 15,
};

unsigned int mt6765_general_rate_transform(struct device *dev,
					   unsigned int rate)
{
	switch (rate) {
	case 8000:
		return MTK_AFE_RATE_8K;
	case 11025:
		return MTK_AFE_RATE_11K;
	case 12000:
		return MTK_AFE_RATE_12K;
	case 16000:
		return MTK_AFE_RATE_16K;
	case 22050:
		return MTK_AFE_RATE_22K;
	case 24000:
		return MTK_AFE_RATE_24K;
	case 32000:
		return MTK_AFE_RATE_32K;
	case 44100:
		return MTK_AFE_RATE_44K;
	case 48000:
		return MTK_AFE_RATE_48K;
	case 88200:
		return MTK_AFE_RATE_88K;
	case 96000:
		return MTK_AFE_RATE_96K;
	case 176400:
		return MTK_AFE_RATE_176K;
	case 192000:
		return MTK_AFE_RATE_192K;
	default:
		dev_warn(dev, "%s(), rate %u invalid, use 48kHz\n",
			 __func__, rate);
		return MTK_AFE_RATE_48K;
	}
}

unsigned int mt6765_rate_transform(struct device *dev,
				   unsigned int rate, int aud_blk)
{
	return mt6765_general_rate_transform(dev, rate);
}

static const struct snd_pcm_hardware mt6765_afe_hardware = {
	.info = (SNDRV_PCM_INFO_MMAP |
		 SNDRV_PCM_INFO_INTERLEAVED |
		 SNDRV_PCM_INFO_MMAP_VALID),
	.formats = (SNDRV_PCM_FMTBIT_S16_LE |
		    SNDRV_PCM_FMTBIT_S24_LE |
		    SNDRV_PCM_FMTBIT_S32_LE),
	.period_bytes_min = 256,
	.period_bytes_max = 4 * 48 * 1024,
	.periods_min = 2,
	.periods_max = 256,
	.buffer_bytes_max = 4 * 48 * 1024,
	.fifo_size = 0,
};

static int mt6765_memif_fs(struct snd_pcm_substream *substream,
			   unsigned int rate)
{
	struct snd_soc_pcm_runtime *rtd = asoc_substream_to_rtd(substream);
	struct snd_soc_component *component =
		snd_soc_rtdcom_lookup(rtd, AFE_PCM_NAME);
	struct mtk_base_afe *afe = snd_soc_component_get_drvdata(component);
	int id = asoc_rtd_to_cpu(rtd, 0)->id;

	return mt6765_rate_transform(afe->dev, rate, id);
}

static int mt6765_irq_fs(struct snd_pcm_substream *substream, unsigned int rate)
{
	struct snd_soc_pcm_runtime *rtd = asoc_substream_to_rtd(substream);
	struct snd_soc_component *component =
		snd_soc_rtdcom_lookup(rtd, AFE_PCM_NAME);
	struct mtk_base_afe *afe = snd_soc_component_get_drvdata(component);

	return mt6765_general_rate_transform(afe->dev, rate);
}

static struct snd_soc_dai_driver mt6765_memif_dai_driver[] = {
	{
		.name = "DL1",
		.id = MT6765_MEMIF_DL1,
		.playback = {
			.stream_name = "DL1",
			.channels_min = 1,
			.channels_max = 2,
			.rates = SNDRV_PCM_RATE_8000_192000,
			.formats = SNDRV_PCM_FMTBIT_S16_LE |
				   SNDRV_PCM_FMTBIT_S24_LE |
				   SNDRV_PCM_FMTBIT_S32_LE,
		},
		.ops = &mtk_afe_fe_ops,
	},
	{
		.name = "VUL",
		.id = MT6765_MEMIF_VUL,
		.capture = {
			.stream_name = "VUL",
			.channels_min = 1,
			.channels_max = 2,
			.rates = SNDRV_PCM_RATE_8000_192000,
			.formats = SNDRV_PCM_FMTBIT_S16_LE |
				   SNDRV_PCM_FMTBIT_S24_LE |
				   SNDRV_PCM_FMTBIT_S32_LE,
		},
		.ops = &mtk_afe_fe_ops,
	},
};

static const struct snd_kcontrol_new mtk_vul_ch1_mix[] = {
	SOC_DAPM_SINGLE_AUTODISABLE("ADDA_UL_CH1", AFE_CONN21,
				    I_ADDA_UL_CH1, 1, 0),
};

static const struct snd_kcontrol_new mtk_vul_ch2_mix[] = {
	SOC_DAPM_SINGLE_AUTODISABLE("ADDA_UL_CH2", AFE_CONN22,
				    I_ADDA_UL_CH2, 1, 0),
};

static const struct snd_soc_dapm_widget mt6765_memif_widgets[] = {
	SND_SOC_DAPM_MIXER("VUL_CH1", SND_SOC_NOPM, 0, 0,
			   mtk_vul_ch1_mix, ARRAY_SIZE(mtk_vul_ch1_mix)),
	SND_SOC_DAPM_MIXER("VUL_CH2", SND_SOC_NOPM, 0, 0,
			   mtk_vul_ch2_mix, ARRAY_SIZE(mtk_vul_ch2_mix)),
};

static const struct snd_soc_dapm_route mt6765_memif_routes[] = {
	{"ADDA_DL_CH1", "DL1_CH1", "DL1"},
	{"ADDA_DL_CH2", "DL1_CH2", "DL1"},

	{"VUL", NULL, "VUL_CH1"},
	{"VUL", NULL, "VUL_CH2"},
	{"VUL_CH1", "ADDA_UL_CH1", "ADDA Capture"},
	{"VUL_CH2", "ADDA_UL_CH2", "ADDA Capture"},
};

static const struct snd_soc_component_driver mt6765_afe_pcm_dai_component = {
	.name = "mt6765-afe-pcm-dai",
};

static const struct mtk_base_memif_data memif_data[MT6765_MEMIF_NUM] = {
	[MT6765_MEMIF_DL1] = {
		.name = "DL1",
		.id = MT6765_MEMIF_DL1,
		.reg_ofs_base = AFE_DL1_BASE,
		.reg_ofs_cur = AFE_DL1_CUR,
		.fs_reg = AFE_DAC_CON1,
		.fs_shift = DL1_MODE_SFT,
		.fs_maskbit = DL1_MODE_MASK,
		.mono_reg = AFE_DAC_CON1,
		.mono_shift = DL1_DATA_SFT,
		.enable_reg = AFE_DAC_CON0,
		.enable_shift = DL1_ON_SFT,
		.hd_reg = AFE_MEMIF_HD_MODE,
		.hd_align_reg = AFE_MEMIF_HDALIGN,
		.hd_shift = DL1_HD_SFT,
		.hd_align_mshift = DL1_HD_ALIGN_SFT,
		.agent_disable_reg = -1,
		.agent_disable_shift = -1,
		.msb_reg = -1,
		.msb_shift = -1,
	},
	[MT6765_MEMIF_VUL] = {
		.name = "VUL",
		.id = MT6765_MEMIF_VUL,
		.reg_ofs_base = AFE_VUL_BASE,
		.reg_ofs_cur = AFE_VUL_CUR,
		.fs_reg = AFE_DAC_CON1,
		.fs_shift = VUL_MODE_SFT,
		.fs_maskbit = VUL_MODE_MASK,
		.mono_reg = AFE_DAC_CON1,
		.mono_shift = VUL_DATA_SFT,
		.enable_reg = AFE_DAC_CON0,
		.enable_shift = VUL_ON_SFT,
		.hd_reg = AFE_MEMIF_HD_MODE,
		.hd_align_reg = AFE_MEMIF_HDALIGN,
		.hd_shift = VUL_HD_SFT,
		.hd_align_mshift = VUL_HD_ALIGN_SFT,
		.agent_disable_reg = -1,
		.agent_disable_shift = -1,
		.msb_reg = -1,
		.msb_shift = -1,
	},
};

static const struct mtk_base_irq_data irq_data[MT6765_IRQ_NUM] = {
	[MT6765_IRQ_1] = {
		.id = MT6765_IRQ_1,
		.irq_cnt_reg = AFE_IRQ_MCU_CNT1,
		.irq_cnt_shift = 0,
		.irq_cnt_maskbit = 0x3ffff,
		.irq_fs_reg = AFE_IRQ_MCU_CON1,
		.irq_fs_shift = IRQ1_MCU_MODE_SFT,
		.irq_fs_maskbit = IRQ1_MCU_MODE_MASK,
		.irq_en_reg = AFE_IRQ_MCU_CON0,
		.irq_en_shift = IRQ1_MCU_ON_SFT,
		.irq_clr_reg = AFE_IRQ_MCU_CLR,
		.irq_clr_shift = IRQ1_MCU_CLR_SFT,
	},
	[MT6765_IRQ_2] = {
		.id = MT6765_IRQ_2,
		.irq_cnt_reg = AFE_IRQ_MCU_CNT2,
		.irq_cnt_shift = 0,
		.irq_cnt_maskbit = 0x3ffff,
		.irq_fs_reg = AFE_IRQ_MCU_CON1,
		.irq_fs_shift = IRQ2_MCU_MODE_SFT,
		.irq_fs_maskbit = IRQ2_MCU_MODE_MASK,
		.irq_en_reg = AFE_IRQ_MCU_CON0,
		.irq_en_shift = IRQ2_MCU_ON_SFT,
		.irq_clr_reg = AFE_IRQ_MCU_CLR,
		.irq_clr_shift = IRQ2_MCU_CLR_SFT,
	},
};

static irqreturn_t mt6765_afe_irq_handler(int irq_id, void *dev)
{
	struct mtk_base_afe *afe = dev;
	struct mtk_base_afe_irq *irq;
	unsigned int status;
	unsigned int status_mcu;
	unsigned int mcu_en;
	int ret;
	int i;

	ret = regmap_read(afe->regmap, AFE_IRQ_MCU_STATUS, &status);
	if (ret)
		return IRQ_NONE;

	ret = regmap_read(afe->regmap, AFE_IRQ_MCU_EN, &mcu_en);
	if (ret)
		return IRQ_NONE;

	status_mcu = status & mcu_en;
	regmap_write(afe->regmap, AFE_IRQ_MCU_CLR, status_mcu);

	for (i = 0; i < afe->memif_size; i++) {
		struct mtk_base_afe_memif *memif = &afe->memif[i];

		if (!memif->substream || memif->irq_usage < 0)
			continue;

		irq = &afe->irqs[memif->irq_usage];
		if (status_mcu & (1U << irq->irq_data->irq_clr_shift))
			snd_pcm_period_elapsed(memif->substream);
	}

	return IRQ_HANDLED;
}

static int mt6765_afe_runtime_suspend(struct device *dev)
{
	struct mtk_base_afe *afe = dev_get_drvdata(dev);

	if (!afe->regmap)
		goto skip_regmap;

	regmap_update_bits(afe->regmap, AFE_DAC_CON0, 0x1, 0x0);

skip_regmap:
	mt6765_afe_disable_clock(afe);
	return 0;
}

static int mt6765_afe_runtime_resume(struct device *dev)
{
	struct mtk_base_afe *afe = dev_get_drvdata(dev);
	int ret;

	ret = mt6765_afe_enable_clock(afe);
	if (ret)
		return ret;

	regmap_write(afe->regmap, AFE_MEMIF_PBUF_SIZE, 0x0);
	regmap_update_bits(afe->regmap, AFE_IRQ_MCU_EN, 0x3, 0x3);
	regmap_update_bits(afe->regmap, AFE_DAC_CON0, 0x1, 0x1);
	return 0;
}

static int mt6765_afe_component_probe(struct snd_soc_component *component)
{
	return mtk_afe_add_sub_dai_control(component);
}

static const struct snd_soc_component_driver mt6765_afe_component = {
	.name = AFE_PCM_NAME,
	.probe = mt6765_afe_component_probe,
	.pointer = mtk_afe_pcm_pointer,
	.pcm_construct = mtk_afe_pcm_new,
};

static int mt6765_dai_memif_register(struct mtk_base_afe *afe)
{
	struct mtk_base_afe_dai *dai;

	dai = devm_kzalloc(afe->dev, sizeof(*dai), GFP_KERNEL);
	if (!dai)
		return -ENOMEM;

	list_add(&dai->list, &afe->sub_dais);

	dai->dai_drivers = mt6765_memif_dai_driver;
	dai->num_dai_drivers = ARRAY_SIZE(mt6765_memif_dai_driver);
	dai->dapm_widgets = mt6765_memif_widgets;
	dai->num_dapm_widgets = ARRAY_SIZE(mt6765_memif_widgets);
	dai->dapm_routes = mt6765_memif_routes;
	dai->num_dapm_routes = ARRAY_SIZE(mt6765_memif_routes);

	return 0;
}

static const struct regmap_config mt6765_afe_regmap_config = {
	.reg_bits = 32,
	.reg_stride = 4,
	.val_bits = 32,
	.max_register = AFE_MAX_REGISTER,
	.cache_type = REGCACHE_NONE,
};

static int mt6765_afe_pcm_dev_probe(struct platform_device *pdev)
{
	struct mtk_base_afe *afe;
	struct mt6765_afe_private *afe_priv;
	struct device *dev = &pdev->dev;
	struct resource res;
	void __iomem *base_addr;
	int i, irq_id, ret;

	afe = devm_kzalloc(dev, sizeof(*afe), GFP_KERNEL);
	if (!afe)
		return -ENOMEM;

	afe_priv = devm_kzalloc(dev, sizeof(*afe_priv), GFP_KERNEL);
	if (!afe_priv)
		return -ENOMEM;

	afe->platform_priv = afe_priv;
	afe->dev = dev;

	ret = of_address_to_resource(dev->parent->of_node, 0, &res);
	if (ret)
		return ret;

	base_addr = devm_ioremap(dev, res.start, resource_size(&res));
	if (!base_addr)
		return -ENOMEM;

	afe->base_addr = base_addr;
	afe->regmap = devm_regmap_init_mmio(dev, base_addr,
					    &mt6765_afe_regmap_config);
	if (IS_ERR(afe->regmap))
		return PTR_ERR(afe->regmap);

	ret = mt6765_init_clock(afe);
	if (ret)
		return ret;

	afe->memif_size = MT6765_MEMIF_NUM;
	afe->memif = devm_kcalloc(dev, afe->memif_size, sizeof(*afe->memif),
				  GFP_KERNEL);
	if (!afe->memif)
		return -ENOMEM;

	for (i = 0; i < afe->memif_size; i++) {
		afe->memif[i].data = &memif_data[i];
		afe->memif[i].irq_usage = -1;
	}

	mutex_init(&afe->irq_alloc_lock);

	afe->irqs_size = MT6765_IRQ_NUM;
	afe->irqs = devm_kcalloc(dev, afe->irqs_size, sizeof(*afe->irqs),
				 GFP_KERNEL);
	if (!afe->irqs)
		return -ENOMEM;

	for (i = 0; i < afe->irqs_size; i++)
		afe->irqs[i].irq_data = &irq_data[i];

	irq_id = platform_get_irq(pdev, 0);
	if (irq_id < 0)
		return irq_id;

	ret = devm_request_irq(dev, irq_id, mt6765_afe_irq_handler,
			       IRQF_TRIGGER_NONE, "asys-isr", afe);
	if (ret)
		return ret;

	INIT_LIST_HEAD(&afe->sub_dais);
	ret = mt6765_dai_adda_register(afe);
	if (ret)
		return ret;

	ret = mt6765_dai_memif_register(afe);
	if (ret)
		return ret;

	ret = mtk_afe_combine_sub_dai(afe);
	if (ret)
		return ret;

	afe->mtk_afe_hardware = &mt6765_afe_hardware;
	afe->memif_fs = mt6765_memif_fs;
	afe->irq_fs = mt6765_irq_fs;
	afe->runtime_resume = mt6765_afe_runtime_resume;
	afe->runtime_suspend = mt6765_afe_runtime_suspend;

	platform_set_drvdata(pdev, afe);

	pm_runtime_enable(dev);
	if (!pm_runtime_enabled(dev))
		goto err_pm_disable;
	pm_runtime_get_sync(dev);

	ret = devm_snd_soc_register_component(dev, &mt6765_afe_component,
					      NULL, 0);
	if (ret)
		goto err_pm_put;

	ret = devm_snd_soc_register_component(dev,
					      &mt6765_afe_pcm_dai_component,
					      afe->dai_drivers,
					      afe->num_dai_drivers);
	if (ret)
		goto err_pm_put;

	pm_runtime_put_sync(dev);
	return 0;

err_pm_put:
	pm_runtime_put_sync(dev);
err_pm_disable:
	pm_runtime_disable(dev);
	return ret;
}

static void mt6765_afe_pcm_dev_remove(struct platform_device *pdev)
{
	pm_runtime_disable(&pdev->dev);
	if (!pm_runtime_status_suspended(&pdev->dev))
		mt6765_afe_runtime_suspend(&pdev->dev);
	pm_runtime_put_sync(&pdev->dev);
}

static const struct of_device_id mt6765_afe_pcm_dt_match[] = {
	{ .compatible = "mediatek,mt6765-audio", },
	{},
};
MODULE_DEVICE_TABLE(of, mt6765_afe_pcm_dt_match);

static const struct dev_pm_ops mt6765_afe_pm_ops = {
	SET_RUNTIME_PM_OPS(mt6765_afe_runtime_suspend,
			   mt6765_afe_runtime_resume, NULL)
};

static struct platform_driver mt6765_afe_pcm_driver = {
	.driver = {
		.name = "mt6765-audio",
		.of_match_table = mt6765_afe_pcm_dt_match,
		.pm = &mt6765_afe_pm_ops,
	},
	.probe = mt6765_afe_pcm_dev_probe,
	.remove_new = mt6765_afe_pcm_dev_remove,
};

module_platform_driver(mt6765_afe_pcm_driver);

MODULE_DESCRIPTION("MediaTek ALSA SoC AFE platform driver for MT6765");
MODULE_LICENSE("GPL v2");
