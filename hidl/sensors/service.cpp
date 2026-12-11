// Copyright 2026 Project Izumi
// SPDX-License-Identifier: Apache-2.0
#include "Sensors.h"
#include <hidl/HidlTransportSupport.h>
using android::hardware::sensors::V1_0::implementation::Sensors;
int main() {
    android::hardware::configureRpcThreadpool(2, true);
    android::sp<Sensors> service = new Sensors();
    if (service->initCheck() != android::OK || service->registerAsService() != android::OK) return 1;
    android::hardware::joinRpcThreadpool();
    return 1;
}
