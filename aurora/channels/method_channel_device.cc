// Copyright 2023 Alexander Syrykh. All rights reserved
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "channels/method_channel_device.h"

#include <flutter/method-codec-type.h>

namespace {
constexpr char kChannelName[] = "plugins.flutter.io/camera/fromPlatform";
constexpr char kChannelMethodOrientationChanged[] = "orientation_changed";

constexpr char kOrientation[] = "orientation";
};  // namespace

MethodChannelDevice::MethodChannelDevice(PluginRegistrar* registrar) {
  channel_ = std::make_unique<MethodChannel>(
    kChannelName, MethodCodecType::Standard); 

  registrar->RegisterMethodChannel(kChannelName,
    MethodCodecType::Standard,
    [this](const MethodCall& call) {});
}

void MethodChannelDevice::SendDeviceOrientationChangeEvent(
    const DeviceOrientation& orientation) {
  Encodable::Map mp;
  mp[Encodable::String(kOrientation)] =
      Encodable::String(SerializeDeviceOrientation(orientation));
  auto value = Encodable(mp);

  Send(kChannelMethodOrientationChanged, value);
}

void MethodChannelDevice::Send(
    const std::string& method,
    Encodable& arguments) {
  channel_->InvokeMethod(method, arguments);
}