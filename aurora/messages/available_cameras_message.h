// Copyright 2023 Alexander Syrykh. All rights reserved.
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_AVAILABLE_CAMERAS_MESSAGE_H_
#define PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_AVAILABLE_CAMERAS_MESSAGE_H_

#include <flutter/encodable.h>

#include <string>
#include <variant>

class AvailableCamerasMessage {
 public:
  AvailableCamerasMessage() = default;
  ~AvailableCamerasMessage() = default;

  // Prevent copying.
  AvailableCamerasMessage(AvailableCamerasMessage const&) = default;
  AvailableCamerasMessage& operator=(AvailableCamerasMessage const&) = default;

  void SetName(const std::string& name) { name_ = name; }
  std::string GetName() const { return name_; }

  void SetSensorOrientation(const int64_t& sensor_orientation) {
    sensor_orientation_ = sensor_orientation;
  }
  int64_t GetSensorOrientation() const { return sensor_orientation_; }

  void SetLensFacing(const std::string& lens_facing) {
    lens_facing_ = lens_facing;
  }
  std::string GetLensFacing() const { return lens_facing_; }

  Encodable::Map ToMap() {
    Encodable::Map map = {
        {Encodable::String("name"), Encodable::String(name_)},
        {Encodable::String("sensorOrientation"),
         Encodable::Int(sensor_orientation_)},
        {Encodable::String("lensFacing"),
         Encodable::String(lens_facing_)}};
    return Encodable::Map(map);
  }

  static AvailableCamerasMessage FromMap(const Encodable& value) {
    AvailableCamerasMessage message;
    if (std::holds_alternative<Encodable::Map>(value)) {
      auto map = std::get<Encodable::Map>(value);

      Encodable& name = map[Encodable::String("name")];
      if (std::holds_alternative<std::string>(name)) {
        message.SetName(std::get<std::string>(name));
      }

      Encodable& sensor_orientation =
          map[Encodable::String("sensorOrientation")];
      if (std::holds_alternative<int64_t>(sensor_orientation)) {
        message.SetSensorOrientation(std::get<int64_t>(sensor_orientation));
      }

      Encodable& lens_facing =
          map[Encodable::String("lensFacing")];
      if (std::holds_alternative<std::string>(lens_facing)) {
        message.SetLensFacing(std::get<std::string>(lens_facing));
      }
    }

    return message;
  }

 private:
  std::string name_;
  int64_t sensor_orientation_;
  std::string lens_facing_;
};

#endif  // PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_AVAILABLE_CAMERAS_MESSAGE_H_