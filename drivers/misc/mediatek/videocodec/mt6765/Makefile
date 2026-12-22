# SPDX-License-Identifier: GPL-2.0
vcodec_kernel_driver-objs := \
	videocodec_kernel_driver.o \
	common/val/src/val.o \
	common/drv/src/drv_base.o \
	common/drv/src/dvfs_v2.o

obj-$(CONFIG_MTK_VIDEOCODEC_DRIVER) += vcodec_kernel_driver.o

ccflags-y += \
	-I$(srctree)/drivers/misc/mediatek/videocodec/mt6765/compat \
	-I$(srctree)/drivers/misc/mediatek/videocodec/mt6765/common/drv/inc \
	-I$(srctree)/drivers/misc/mediatek/videocodec/include \
	-I$(srctree)/drivers/misc/mediatek/videocodec/include/kernel \
	-Wno-unused-variable -Wno-unused-function -Wno-misleading-indentation \
	-Wno-unused-but-set-variable
