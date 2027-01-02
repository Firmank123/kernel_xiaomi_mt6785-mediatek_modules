# SPDX-License-Identifier: BSD-2-Clause
KVERSION := $(shell uname -r)

CONN_M_ROOT := $(firstword $(subst /wlan/core/gen4m, ,$(M)))
CONN_M_OUT_PATH := $(wildcard $(abspath $(O)/$(CONN_M_ROOT)))
CONN_ALPS_OUT_PATH := $(wildcard $(abspath $(O)/../vendor/mediatek/kernel_modules/connectivity/))
CONN_M_SRC_PATH := $(wildcard $(abspath $(KERNEL_SRC)/$(CONN_M_ROOT)))
CONNECTIVITY_OUT_PATH := $(if $(wildcard $(CONN_M_OUT_PATH)/common/Module.symvers),$(CONN_M_OUT_PATH),$(if $(wildcard $(CONN_M_SRC_PATH)/common/Module.symvers),$(CONN_M_SRC_PATH),$(if $(CONN_M_OUT_PATH),$(CONN_M_OUT_PATH),$(if $(CONN_ALPS_OUT_PATH),$(CONN_ALPS_OUT_PATH),$(CONN_EAP_OUT_PATH)))))

$(info Connectivity out path=$(CONNECTIVITY_OUT_PATH))

ifneq ($(CONNECTIVITY_OUT_PATH),)
	SEGMENT := SP
	KERNEL_DIR=$(KERNEL_SRC)
	MODULE_PWD=$(if $(or $(CONN_M_OUT_PATH),$(CONN_M_SRC_PATH)),$(CONN_M_ROOT)/wlan/core/gen4m,../vendor/mediatek/kernel_modules/connectivity/wlan/core/gen4m)
	include $(KERNEL_SRC)/$(DEVICE_MODULES_REL_DIR)/Makefile.include
ifneq ($(_CONNAC_VER), 1_0)
	EXTRA_SYMBOLS += $(abspath $(CONNECTIVITY_OUT_PATH)/conninfra/Module.symvers)
	EXTRA_SYMBOLS += $(abspath $(CONNECTIVITY_OUT_PATH)/connfem/Module.symvers)
	EXTRA_SYMBOLS += $(abspath $(CONNECTIVITY_OUT_PATH)/wlan/adaptor/wlan_page_pool/Module.symvers)
endif
	EXTRA_SYMBOLS += $(foreach dep, $(_CONNAC_DENPENDENCY_SYMBOLS), $(abspath $(CONNECTIVITY_OUT_PATH)/$(dep)))
else
	KERNEL_DIR=/lib/modules/$(shell uname -r)/build
	MODULE_PWD=$(PWD)
	EXTRA_SYMBOLS := $(MODULE_PWD)/../conninfra/Module.symvers
	EXTRA_SYMBOLS += $(MODULE_PWD)/../adaptor/wlan_page_pool/Module.symvers
	EXTRA_SYMBOLS += $(MODULE_PWD)/../connfem/Module.symvers
endif
$(info gen4m depends on following symbols:[${EXTRA_SYMBOLS}])
modules modules_install clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(MODULE_PWD) $(KBUILD_OPTIONS) EXTRA_CFLAGS="$(EXTRA_CFLAGS)" KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" MODULE_NAME=$(_MODULE_NAME) SEGMENT=$(SEGMENT) $(@)
	mkdir -p $(O)/$(M)
	-cp -f $(O)/$(MODULE_PWD)/Module.symvers $(O)/$(M)/Module.symvers
	-cp -f $(O)/$(MODULE_PWD)/*.ko $(O)/$(M)
