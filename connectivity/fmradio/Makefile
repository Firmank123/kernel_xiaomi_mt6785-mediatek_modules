# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2021 Mediatek Inc.
#
include $(wildcard $(KERNEL_SRC)/$(DEVICE_MODULES_REL_DIR)/Makefile.include)

CONN_OUT_DIR := $(abspath $(OUT_DIR)/$(M)/..)
EXTRA_SYMBOLS += $(wildcard $(CONN_OUT_DIR)/common/Module.symvers $(abspath $(CURDIR)/../common/Module.symvers) $(OUT_DIR)/../vendor/mediatek/kernel_modules/connectivity/common/Module.symvers)
EXTRA_SYMBOLS += $(wildcard $(CONN_OUT_DIR)/conninfra/Module.symvers $(OUT_DIR)/../vendor/mediatek/kernel_modules/connectivity/conninfra/Module.symvers)

modules modules_install clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) $(KBUILD_OPTIONS) KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" $(@)
