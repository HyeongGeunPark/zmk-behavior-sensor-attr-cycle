/*
 * Copyright (c) 2026 HyeongGeun Park
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <zephyr/device.h>
#include <zephyr/types.h>

/**
 * The value a zmk,behavior-sensor-attr-cycle device currently has selected.
 *
 * This is the behavior's own record of the selection, on whichever part of
 * the keyboard calls it. On a part without the sensor it is what that part
 * last asked for, not something read back from the sensor.
 *
 * Safe to call from any thread.
 */
int32_t zmk_behavior_sensor_attr_cycle_value(const struct device *dev);
