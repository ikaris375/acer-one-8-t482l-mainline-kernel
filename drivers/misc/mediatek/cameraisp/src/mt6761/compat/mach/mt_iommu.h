/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MACH_MT_IOMMU_COMPAT_H
#define _MACH_MT_IOMMU_COMPAT_H

typedef enum {
	M4U_CALLBACK_HANDLED,
	M4U_CALLBACK_NOT_HANDLED,
} m4u_callback_ret_t;

enum mtk_iommu_callback_ret_t {
	MTK_IOMMU_CALLBACK_HANDLED,
	MTK_IOMMU_CALLBACK_NOT_HANDLED,
};

typedef m4u_callback_ret_t (*m4u_fault_callback_t)(int port,
	unsigned int mva, void *data);

#define M4U_PORT_CAM_IMGI 0
#define M4U_PORT_CAM_IMGO 1
#define M4U_PORT_CAM_RRZO 2
#define M4U_PORT_CAM_AAO 3
#define M4U_PORT_CAM_LCSO 4
#define M4U_PORT_CAM_ESFKO 5
#define M4U_PORT_CAM_IMGO_S 6
#define M4U_PORT_CAM_IMGO_S2 7
#define M4U_PORT_CAM_LSCI 8
#define M4U_PORT_CAM_LSCI_D 9
#define M4U_PORT_CAM_AFO 10
#define M4U_PORT_CAM_AFO_D 11
#define M4U_PORT_CAM_BPCI 12
#define M4U_PORT_CAM_BPCI_D 13
#define M4U_PORT_CAM_UFDI 14
#define M4U_PORT_CAM_IMG2O 15
#define M4U_PORT_CAM_IMG3O 16
#define M4U_PORT_CAM_VIPI 17
#define M4U_PORT_CAM_VIP2I 18
#define M4U_PORT_CAM_VIP3I 19
#define M4U_PORT_CAM_LCEI 20
#define M4U_PORT_CAM_RB 21
#define M4U_PORT_CAM_RP 22
#define M4U_PORT_CAM_WR 23
#define M4U_PORT_CAM_PDO 24
#define M4U_PORT_CAM_PSO 25
#define M4U_PORT_CAM_RSSO_A 26
#define M4U_PORT_CAM_UFEO 27
#define M4U_PORT_CAM_SOCO 28
#define M4U_PORT_CAM_SOC1 29
#define M4U_PORT_CAM_SOC2 30
#define M4U_PORT_CAM_CCUI 31
#define M4U_PORT_CAM_CCUO 32
#define M4U_PORT_CAM_CACI 33
#define M4U_PORT_CAM_RAWI_A 34
#define M4U_PORT_CAM_RAWI_B 35
#define M4U_PORT_CAM_CCUG 36

static inline int m4u_register_fault_callback(int port,
	m4u_fault_callback_t fn, void *data)
{
	return 0;
}

#define mtk_iommu_register_fault_callback(port, fn, data) 0
#define mtk_iommu_unregister_fault_callback(port) do {} while (0)

static inline int m4u_mva_map_kernel(unsigned int mva, unsigned int size,
	unsigned long *map_va, unsigned int *map_size)
{
	return -ENODEV;
}

static inline int m4u_mva_unmap_kernel(unsigned int mva, unsigned int size,
	unsigned long map_va)
{
	return 0;
}

#endif
