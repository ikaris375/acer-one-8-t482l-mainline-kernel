// SPDX-License-Identifier: GPL-2.0
/*
 * mt6765-mt6357.c  --  MT6765/MT6761 MT6357 ALSA SoC machine driver
 */

#include <linux/module.h>
#include <linux/pinctrl/consumer.h>
#include <sound/soc.h>

#include "mt6765-afe-common.h"

SND_SOC_DAILINK_DEFS(playback_1,
	DAILINK_COMP_ARRAY(COMP_CPU("DL1")),
	DAILINK_COMP_ARRAY(COMP_DUMMY()),
	DAILINK_COMP_ARRAY(COMP_EMPTY()));

SND_SOC_DAILINK_DEFS(capture_1,
	DAILINK_COMP_ARRAY(COMP_CPU("VUL")),
	DAILINK_COMP_ARRAY(COMP_DUMMY()),
	DAILINK_COMP_ARRAY(COMP_EMPTY()));

SND_SOC_DAILINK_DEFS(primary_codec,
	DAILINK_COMP_ARRAY(COMP_CPU("ADDA")),
	DAILINK_COMP_ARRAY(COMP_CODEC(NULL, "mt6357-snd-codec-aif1")),
	DAILINK_COMP_ARRAY(COMP_EMPTY()));

static struct snd_soc_dai_link mt6765_mt6357_dai_links[] = {
	/* FE */
	{
		.name = "Playback_1",
		.stream_name = "Playback_1",
		.trigger = {SND_SOC_DPCM_TRIGGER_PRE,
			    SND_SOC_DPCM_TRIGGER_PRE},
		.dynamic = 1,
		.dpcm_playback = 1,
		SND_SOC_DAILINK_REG(playback_1),
	},
	{
		.name = "Capture_1",
		.stream_name = "Capture_1",
		.trigger = {SND_SOC_DPCM_TRIGGER_PRE,
			    SND_SOC_DPCM_TRIGGER_PRE},
		.dynamic = 1,
		.dpcm_capture = 1,
		SND_SOC_DAILINK_REG(capture_1),
	},
	/* BE */
	{
		.name = "Primary Codec",
		.no_pcm = 1,
		.dpcm_playback = 1,
		.dpcm_capture = 1,
		.ignore_suspend = 1,
		SND_SOC_DAILINK_REG(primary_codec),
	},
};

static const struct snd_soc_dapm_widget mt6765_mt6357_widgets[] = {
	SND_SOC_DAPM_SPK("Speaker", NULL),
	SND_SOC_DAPM_HP("Headphone", NULL),
	SND_SOC_DAPM_MIC("Headset Mic", NULL),
	SND_SOC_DAPM_MIC("Main Mic", NULL),
};

static const struct snd_soc_dapm_route mt6765_mt6357_routes[] = {
	{"Speaker", NULL, "LO"},
	{"Headphone", NULL, "HPL"},
	{"Headphone", NULL, "HPR"},
	{"AIN0", NULL, "Main Mic"},
	{"AIN1", NULL, "Headset Mic"},
};

static struct snd_soc_card mt6765_mt6357_card = {
	.name = "mt6765-mt6357",
	.owner = THIS_MODULE,
	.dai_link = mt6765_mt6357_dai_links,
	.num_links = ARRAY_SIZE(mt6765_mt6357_dai_links),
	.dapm_widgets = mt6765_mt6357_widgets,
	.num_dapm_widgets = ARRAY_SIZE(mt6765_mt6357_widgets),
	.dapm_routes = mt6765_mt6357_routes,
	.num_dapm_routes = ARRAY_SIZE(mt6765_mt6357_routes),
};

static int mt6765_mt6357_dev_probe(struct platform_device *pdev)
{
	struct snd_soc_card *card = &mt6765_mt6357_card;
	struct device_node *platform_node, *codec_node;
	struct snd_soc_dai_link *dai_link;
	struct pinctrl *pinctrl;
	int i;

	pinctrl = devm_pinctrl_get_select_default(&pdev->dev);
	if (IS_ERR(pinctrl))
		dev_warn(&pdev->dev, "pinctrl default select failed: %ld\n",
			 PTR_ERR(pinctrl));

	platform_node = of_parse_phandle(pdev->dev.of_node,
					 "mediatek,platform", 0);
	if (!platform_node) {
		dev_err(&pdev->dev, "Property 'mediatek,platform' missing\n");
		return -EINVAL;
	}

	codec_node = of_parse_phandle(pdev->dev.of_node,
				      "mediatek,audio-codec", 0);
	if (!codec_node) {
		of_node_put(platform_node);
		dev_err(&pdev->dev, "Property 'mediatek,audio-codec' missing\n");
		return -EINVAL;
	}

	for_each_card_prelinks(card, i, dai_link) {
		if (!dai_link->platforms->name)
			dai_link->platforms->of_node = platform_node;
		if (dai_link->codecs && !dai_link->codecs->name)
			dai_link->codecs->of_node = codec_node;
	}

	card->dev = &pdev->dev;
	return devm_snd_soc_register_card(&pdev->dev, card);
}

static const struct of_device_id mt6765_mt6357_dt_match[] = {
	{ .compatible = "mediatek,mt6765-mt6357-sound", },
	{},
};
MODULE_DEVICE_TABLE(of, mt6765_mt6357_dt_match);

static struct platform_driver mt6765_mt6357_driver = {
	.driver = {
		.name = "mt6765-mt6357",
		.of_match_table = mt6765_mt6357_dt_match,
		.pm = &snd_soc_pm_ops,
	},
	.probe = mt6765_mt6357_dev_probe,
};

module_platform_driver(mt6765_mt6357_driver);

MODULE_DESCRIPTION("MT6765 MT6357 ALSA SoC machine driver");
MODULE_LICENSE("GPL v2");
