// Copyright 2026 Project Izumi
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <hardware/sensors.h>
namespace izumi {
#if defined(__arm__) && !defined(__aarch64__)
static_assert(sizeof(sensor_t) == 68, "HAL 0.1 descriptor stride must remain 68 bytes on ARM32");
#endif
// HAL 0.1 uses the same sensor_t ABI storage, but only fields through minDelay
// are defined. Never interpret its reserved words as pointers or newer flags.
inline sensor_t legacySensorInfo(const sensor_t& src) {
    sensor_t out = {};
    out.name = src.name ? src.name : "";
    out.vendor = src.vendor ? src.vendor : "";
    out.version = src.version;
    out.handle = src.handle;
    out.type = src.type;
    out.maxRange = src.maxRange;
    out.resolution = src.resolution;
    out.power = src.power;
    out.minDelay = src.minDelay;
    out.stringType = "";
    out.requiredPermission = "";
    // Match the legacy reporting-mode inference in frameworks/native Sensor.cpp.
    if (src.type == SENSOR_TYPE_LIGHT || src.type == SENSOR_TYPE_PROXIMITY ||
        src.type == SENSOR_TYPE_AMBIENT_TEMPERATURE || src.type == SENSOR_TYPE_RELATIVE_HUMIDITY)
        out.flags = SENSOR_FLAG_ON_CHANGE_MODE;
    else if (src.minDelay < 0)
        out.flags = SENSOR_FLAG_ONE_SHOT_MODE;
    else if (src.minDelay == 0)
        out.flags = SENSOR_FLAG_ON_CHANGE_MODE;
    if (src.type == SENSOR_TYPE_PROXIMITY) out.flags |= SENSOR_FLAG_WAKE_UP;
    return out;
}
}
