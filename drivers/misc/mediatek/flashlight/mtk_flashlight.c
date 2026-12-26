// SPDX-License-Identifier: GPL-2.0
/*
 * MediaTek /dev/flashlight compatibility bridge over Linux LED flash class
 * (mt6370_flashlight) for MT6761 / Acer One 8 T4-82L.
 */

#include <linux/fs.h>
#include <linux/led-class-flash.h>
#include <linux/leds.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/uaccess.h>

#include "flashlight.h"

#define MTK_FLASH_DUTY_NUM       16
#define MTK_FLASH_MAX_TORCH_DUTY 4
#define MTK_FLASH_HW_TIMEOUT_MS  1248

static const int mtk_flash_duty_ma[MTK_FLASH_DUTY_NUM] = {
	25, 50, 75, 100, 150, 200, 250, 300,
	350, 400, 450, 500, 550, 600, 650, 700
};

struct mtk_flashlight_dev {
	struct device *dev;
	struct led_classdev *lcdev;
	struct led_classdev_flash *flcdev;
	struct mutex lock;
	int duty;
	int timeout_ms;
	bool enabled;
};

static struct mtk_flashlight_dev *g_fl_dev;

static int mtk_flashlight_apply(struct mtk_flashlight_dev *fdev, bool on)
{
	int ret = 0;

	if (!fdev->lcdev)
		return -ENODEV;

	if (!on) {
		if (fdev->flcdev && fdev->flcdev->ops && fdev->flcdev->ops->strobe_set)
			fdev->flcdev->ops->strobe_set(fdev->flcdev, false);
		led_set_brightness_sync(fdev->lcdev, LED_OFF);
		fdev->enabled = false;
		return 0;
	}

	if (fdev->duty <= MTK_FLASH_MAX_TORCH_DUTY) {
		u32 br = max_t(u32, 1,
			       (u32)(fdev->duty + 1) * fdev->lcdev->max_brightness /
			       (MTK_FLASH_MAX_TORCH_DUTY + 1));
		ret = led_set_brightness_sync(fdev->lcdev,
					      min(br, fdev->lcdev->max_brightness));
	} else if (fdev->flcdev && fdev->flcdev->ops && fdev->flcdev->ops->strobe_set) {
		u32 tout_us = clamp_t(u32, fdev->timeout_ms, 64,
				      MTK_FLASH_HW_TIMEOUT_MS) * 1000U;
		if (fdev->flcdev->ops->timeout_set)
			fdev->flcdev->ops->timeout_set(fdev->flcdev, tout_us);
		ret = fdev->flcdev->ops->strobe_set(fdev->flcdev, true);
	} else {
		ret = led_set_brightness_sync(fdev->lcdev, fdev->lcdev->max_brightness);
	}

	if (!ret)
		fdev->enabled = true;
	return ret;
}

static long mtk_flashlight_ioctl(struct file *file, unsigned int cmd,
				 unsigned long arg)
{
	struct mtk_flashlight_dev *fdev = g_fl_dev;
	struct flashlight_user_arg fl_arg;
	int val = 0;
	int ret = 0;

	if (!fdev)
		return -ENODEV;

	mutex_lock(&fdev->lock);

	switch (cmd) {
	case FLASH_IOC_GET_PROTOCOL_VERSION:
		val = 2;
		if (copy_to_user((void __user *)arg, &val, sizeof(val)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_IS_CHARGER_READY:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = FLASHLIGHT_CHARGER_READY;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_IS_HARDWARE_READY:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = fdev->lcdev ? 1 : 0;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_GET_DUTY_NUMBER:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = MTK_FLASH_DUTY_NUM;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_GET_MAX_TORCH_DUTY:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = MTK_FLASH_MAX_TORCH_DUTY;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_GET_DUTY_CURRENT:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = mtk_flash_duty_ma[clamp_t(int, fl_arg.arg, 0,
						       MTK_FLASH_DUTY_NUM - 1)];
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_GET_HW_TIMEOUT:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = MTK_FLASH_HW_TIMEOUT_MS;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_GET_HW_FAULT:
	case FLASH_IOC_GET_HW_FAULT2:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fl_arg.arg = 0;
		if (copy_to_user((void __user *)arg, &fl_arg, sizeof(fl_arg)))
			ret = -EFAULT;
		break;

	case FLASH_IOC_SET_TIME_OUT_TIME_MS:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fdev->timeout_ms = fl_arg.arg;
		break;

	case FLASH_IOC_SET_DUTY:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		fdev->duty = clamp_t(int, fl_arg.arg, 0, MTK_FLASH_DUTY_NUM - 1);
		break;

	case FLASH_IOC_SET_ONOFF:
		if (copy_from_user(&fl_arg, (void __user *)arg, sizeof(fl_arg))) {
			ret = -EFAULT;
			break;
		}
		ret = mtk_flashlight_apply(fdev, fl_arg.arg != 0);
		break;

	case FLASH_IOC_SET_SCENARIO:
	case FLASH_IOC_UNINIT:
		if (cmd == FLASH_IOC_UNINIT)
			mtk_flashlight_apply(fdev, false);
		break;

	default:
		ret = -ENOTTY;
		break;
	}

	mutex_unlock(&fdev->lock);
	return ret;
}

static int mtk_flashlight_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int mtk_flashlight_release(struct inode *inode, struct file *file)
{
	if (g_fl_dev && g_fl_dev->enabled) {
		mutex_lock(&g_fl_dev->lock);
		mtk_flashlight_apply(g_fl_dev, false);
		mutex_unlock(&g_fl_dev->lock);
	}
	return 0;
}

static const struct file_operations mtk_flashlight_fops = {
	.owner = THIS_MODULE,
	.open = mtk_flashlight_open,
	.release = mtk_flashlight_release,
	.unlocked_ioctl = mtk_flashlight_ioctl,
	.compat_ioctl = compat_ptr_ioctl,
};

static struct miscdevice mtk_flashlight_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = FLASHLIGHT_DEVNAME,
	.fops = &mtk_flashlight_fops,
};

static int mtk_flashlight_probe(struct platform_device *pdev)
{
	struct mtk_flashlight_dev *fdev;
	struct led_classdev *lcdev;
	int ret;

	lcdev = devm_of_led_get(&pdev->dev, 0);
	if (IS_ERR(lcdev))
		return dev_err_probe(&pdev->dev, PTR_ERR(lcdev),
				     "failed to get flash LED\n");

	fdev = devm_kzalloc(&pdev->dev, sizeof(*fdev), GFP_KERNEL);
	if (!fdev)
		return -ENOMEM;

	fdev->dev = &pdev->dev;
	fdev->lcdev = lcdev;
	if (lcdev->flags & LED_DEV_CAP_FLASH)
		fdev->flcdev = lcdev_to_flcdev(lcdev);
	fdev->timeout_ms = 600;
	mutex_init(&fdev->lock);

	g_fl_dev = fdev;
	platform_set_drvdata(pdev, fdev);

	ret = misc_register(&mtk_flashlight_misc);
	if (ret) {
		g_fl_dev = NULL;
		return ret;
	}

	dev_info(&pdev->dev, "registered /dev/flashlight backed by %s\n",
		 lcdev->name ? lcdev->name :
		 (lcdev->dev ? dev_name(lcdev->dev) : "(null)"));
	return 0;
}

static int mtk_flashlight_remove(struct platform_device *pdev)
{
	misc_deregister(&mtk_flashlight_misc);
	g_fl_dev = NULL;
	return 0;
}

static const struct of_device_id mtk_flashlight_of_match[] = {
	{ .compatible = "mediatek,flashlight_core" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_flashlight_of_match);

static struct platform_driver mtk_flashlight_driver = {
	.probe = mtk_flashlight_probe,
	.remove = mtk_flashlight_remove,
	.driver = {
		.name = "mtk-flashlight",
		.of_match_table = mtk_flashlight_of_match,
	},
};
module_platform_driver(mtk_flashlight_driver);

MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("MediaTek /dev/flashlight compatibility bridge");
