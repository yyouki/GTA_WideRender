LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE    := WideRender
LOCAL_SRC_FILES := main.cpp
LOCAL_CFLAGS += -Ofast -DNDEBUG

# softfp is an ARM32-only compiler option; AArch64 uses its standard FP ABI.
ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
LOCAL_CFLAGS += -mfloat-abi=softfp
endif

include $(BUILD_SHARED_LIBRARY)
