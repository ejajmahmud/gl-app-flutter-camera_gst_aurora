// Copyright 2023 Alexander Syrykh. All rights reserved
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "channels/method_channel_camera.h"

#include <flutter/method-codec-type.h>

namespace {
constexpr char kChannelName[] = "plugins.flutter.io/camera/camera";
constexpr char kChannelMethodInitialized[] = "initialized";
};  // namespace

MethodChannelCamera::MethodChannelCamera(PluginRegistrar* registrar,
                                         int64_t camera_id) {
  std::string channel_name = kChannelName + std::to_string(camera_id);
  channel_ = std::make_unique<MethodChannel>(
       channel_name.c_str(), MethodCodecType::Standard);
  
  registrar->RegisterMethodChannel(channel_name.c_str(),
    MethodCodecType::Standard,
    [this](const MethodCall& call) {});
}

void MethodChannelCamera::SendInitializedEvent(
    CameraInitializedEvent& message) {
  auto value = Encodable(message.ToMap());
  Send(kChannelMethodInitialized, value);
}

void MethodChannelCamera::Send(
    const std::string& method,
    Encodable& arguments) {
  channel_->InvokeMethod(method, arguments);
}