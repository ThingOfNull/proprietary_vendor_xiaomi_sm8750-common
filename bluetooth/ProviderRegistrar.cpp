// SPDX-FileCopyrightText: 2026 The LineageOS Project
// SPDX-License-Identifier: Apache-2.0

#define LOG_TAG "QtiBtAudioProviderRegistrar"

#include <cerrno>
#include <cstdint>

#include <log/log.h>

// These C++ entry points are exported by the stock QTI provider.  They are
// deliberately different from the C entry point exported by Xiaomi's copy of
// the AOSP provider, so this does not depend on global symbol interposition.
extern int32_t createIBluetoothAudioProviderFactory();
extern bool isIBluetoothAudioProviderFactoryAvailable();

extern "C" __attribute__((visibility("default"))) int32_t
registerQtiBluetoothAudioProviderFactory() {
    createIBluetoothAudioProviderFactory();

    if (!isIBluetoothAudioProviderFactoryAvailable()) {
        // The QTI implementation also uses this result when its property gate
        // (persist.vendor.qcom.bluetooth.aidl_hal) is explicitly disabled.
        ALOGW("QTI Bluetooth Audio provider factory is unavailable");
        return -ENODEV;
    }

    ALOGI("QTI Bluetooth Audio provider factory registered");
    return 0;
}
