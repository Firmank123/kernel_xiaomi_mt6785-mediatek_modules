KO_CODE_PATH := $(TOP)/mediatek_modules/connectivity/wlan/core/gen4m/build/connac1x/6785
ccflags-y += -Wno-error=missing-prototypes -Wno-error=ignored-qualifiers -include $(DEVICE_MODULES_PATH)/include/rosemary_73_compat.h

_CONNAC_VER := 1_0
_CONNAC_DENPENDENCY_SYMBOLS := wlan/adaptor/build/connac1x/Module.symvers
_CONNAC_DENPENDENCY_SYMBOLS += common/Module.symvers
_MODULE_NAME := wlan_drv_gen4m_6785

$(info M=$(M))
$(info Kernel src=$(KERNEL_SRC))

include $(KERNEL_SRC)/$(M)/../../../Makefile
