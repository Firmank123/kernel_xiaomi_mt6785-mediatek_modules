// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2021 MediaTek Inc.
 */

#include <uapi/linux/sched/types.h>
#include <linux/sched/task.h>
#include <linux/cpufreq.h>
#include "precomp.h"

#ifdef CONFIG_WLAN_MTK_EMI
#include <soc/mediatek/emi.h>
#define DOMAIN_AP	0
#define DOMAIN_CONN	2
#endif

#if CFG_SUPPORT_CPU_BOOST
#define DEFAULT_CPU_FREQ (0)
#define CPU_ALL_CORE (0xff)
#define MAX_CPU_FREQ (3 * 1024 * 1024) /* in kHZ */

static LIST_HEAD(wlan_policy_list);
struct wlan_policy {
	struct freq_qos_request	qos_req;
	struct list_head	list;
	int cpu;
};
#endif /* CFG_SUPPORT_CPU_BOOST */

uint32_t kalGetCpuBoostThreshold(void)
{
	DBGLOG(SW4, TRACE, "enter kalGetCpuBoostThreshold\n");
	/*  3, stands for 100Mbps */
	return 3;
}

#if CFG_SUPPORT_CPU_BOOST
static void kalSetCpuFreq(int32_t freq, uint32_t set_mask)
{
	int cpu, ret;
	struct cpufreq_policy *policy;
	struct wlan_policy *wReq;

	if (list_empty(&wlan_policy_list)) {
		for_each_possible_cpu(cpu) {
			policy = cpufreq_cpu_get(cpu);
			if (!policy)
				continue;

			wReq = kzalloc(sizeof(struct wlan_policy), GFP_KERNEL);
			if (!wReq) {
				cpufreq_cpu_put(policy);
				break;
			}
			wReq->cpu = cpu;

			ret = freq_qos_add_request(&policy->constraints,
				&wReq->qos_req, FREQ_QOS_MIN, DEFAULT_CPU_FREQ);
			if (ret < 0) {
				DBGLOG(INIT, INFO,
					"freq_qos_add_request fail cpu%d ret=%d\n",
					wReq->cpu, ret);
				kfree(wReq);
				cpufreq_cpu_put(policy);
				break;
			}

			list_add_tail(&wReq->list, &wlan_policy_list);
			cpufreq_cpu_put(policy);
		}
	}

	list_for_each_entry(wReq, &wlan_policy_list, list) {
		if (!((0x1 << wReq->cpu) & set_mask))
			continue;

		ret = freq_qos_update_request(&wReq->qos_req, freq);
		if (ret < 0) {
			DBGLOG(INIT, INFO,
				"freq_qos_update_request fail cpu%d freq=%d ret=%d\n",
				wReq->cpu, freq, ret);
		}
	}
}
#endif /* CFG_SUPPORT_CPU_BOOST */

int32_t kalBoostCpu(struct ADAPTER *prAdapter,
		    uint32_t u4TarPerfLevel,
		    uint32_t u4BoostCpuTh)
{
#if CFG_SUPPORT_CPU_BOOST
	int32_t i4Freq = (u4TarPerfLevel >= u4BoostCpuTh) ? MAX_CPU_FREQ : -1;

	kalSetCpuFreq(i4Freq, CPU_ALL_CORE);
	return 0;
#else
	return -1;
#endif /* CFG_SUPPORT_CPU_BOOST */
}

#ifdef CONFIG_WLAN_MTK_EMI
void kalSetEmiMpuProtection(phys_addr_t emiPhyBase, bool enable)
{
}

void kalSetDrvEmiMpuProtection(phys_addr_t emiPhyBase, uint32_t offset,
			       uint32_t size)
{
}
#endif

int32_t kalGetFwFlavorByPlat(uint8_t *flavor)
{
	*flavor = 'a';
	return 1;
}
