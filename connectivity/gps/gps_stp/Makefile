include $(wildcard $(KERNEL_SRC)/$(DEVICE_MODULES_REL_DIR)/Makefile.include)

EXTRA_SYMBOLS += $(wildcard $(abspath $(OUT_DIR)/$(M)/../../common/Module.symvers) $(abspath $(CURDIR)/../../common/Module.symvers) $(OUT_DIR)/../vendor/mediatek/kernel_modules/connectivity/common/Module.symvers)

modules modules_install clean:
	$(MAKE) -C $(KERNEL_SRC) M=$(M) $(KBUILD_OPTIONS) KBUILD_EXTRA_SYMBOLS="$(EXTRA_SYMBOLS)" $(@)
