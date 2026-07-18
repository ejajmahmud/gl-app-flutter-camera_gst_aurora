// Copyright 2023 Alexander Syrykh. All rights reserved
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_CHANNELS_METHOD_CHANNEL_CAMERA_H_
#define PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_CHANNELS_METHOD_CHANNEL_CAMERA_H_

#include <flutter/encodable.h>
#include <flutter/method-channel.h>
#include <flutter/plugin-registrar.h>

#include <string>

#include "../events/camera_initialized_event.h"

class MethodChannelCamera {
 public:
  MethodChannelCamera(PluginRegistrar* registrar, int64_t camera_id);
  ~MethodChannelCamera() = default;

  void SendInitializedEvent(CameraInitializedEvent& message);

 private:
  void Send(const std::string& method,
            Encodable& arguments);

  std::unique_ptr<MethodChannel> channel_;
};

#endif  // PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_CHANNELS_METHOD_CHANNEL_CAMERA_H_