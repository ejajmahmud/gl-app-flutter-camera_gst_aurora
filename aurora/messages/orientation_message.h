// Copyright 2023 Alexander Syrykh. All rights reserved.
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ORIENTATION_MESSAGE_H_
#define PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ORIENTATION_MESSAGE_H_

#include <flutter/encodable.h>

#include <string>
#include <variant>

#include "types/orientation.h"

class OrientationMessage {
 public:
  OrientationMessage() = default;
  ~OrientationMessage() = default;

  // Prevent copying.
  OrientationMessage(OrientationMessage const&) = default;
  OrientationMessage& operator=(OrientationMessage const&) = default;

  void SetOrientation(DeviceOrientation orientation) {
    orientation_ = orientation;
  }
  DeviceOrientation GetOrientation() const { return orientation_; }

  Encodable::Map ToMap() {
    Encodable::Map map = {
        {Encodable::String("orientation"),
         Encodable::String(SerializeDeviceOrientation(orientation_))}};
    return Encodable::Map(map);
  }

  static OrientationMessage FromMap(const Encodable& value) {
    OrientationMessage message;
    if (std::holds_alternative<Encodable::Map>(value)) {
      auto map = std::get<Encodable::Map>(value);

      Encodable& orientation =
          map[Encodable::String("orientation")];
      if (std::holds_alternative<std::string>(orientation)) {
        message.SetOrientation(
            DeserializeDeviceOrientation(std::get<std::string>(orientation)));
      }
    }
    return message;
  }

 private:
  DeviceOrientation orientation_;
};

#endif  // PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ORIENTATION_MESSAGE_H_