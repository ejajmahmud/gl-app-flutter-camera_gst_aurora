// Copyright 2023 Alexander Syrykh. All rights reserved.
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_EVENT_CAMERA_INITIALIZED_EVENT_H_
#define PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_EVENT_CAMERA_INITIALIZED_EVENT_H_

#include <flutter/encodable.h>

#include <string>
#include <variant>

#include "../types/exposure_mode.h"
#include "../types/focus_mode.h"

// See:
// flutter/plugins/packages/camera/camera_platform_interface/lib/src/events/camera_event.dart
class CameraInitializedEvent {
 public:
  CameraInitializedEvent() = default;
  ~CameraInitializedEvent() = default;

  // Prevent copying.
  CameraInitializedEvent(CameraInitializedEvent const&) = default;
  CameraInitializedEvent& operator=(CameraInitializedEvent const&) = default;

  void SetPreviewWidth(const double& width) { preview_width_ = width; }
  double GetPreviewWidth() const { return preview_width_; }

  void SetPreviewHeight(const double& height) { preview_height_ = height; }
  double GetPreviewHeight() const { return preview_height_; }

  void SetFocusMode(const FocusMode& focus_mode) { focus_mode_ = focus_mode; }
  FocusMode GetFocusMode() const { return focus_mode_; }

  void SetExposureMode(const ExposureMode& exposure_mode) {
    exposure_mode_ = exposure_mode;
  }
  ExposureMode GetExposureMode() const { return exposure_mode_; }

  void SetFocusPointSupported(const bool& supported) {
    focus_point_supported_ = supported;
  }
  bool GetFocusPointSupported() const { return focus_point_supported_; }

  void SetExposurePointSupported(const bool& supported) {
    exposure_point_supported_ = supported;
  }
  bool GetExposurePointSupported() const { return exposure_point_supported_; }

  Encodable::Map ToMap() {
    Encodable::Map map = {
        {Encodable::String("previewWidth"),
         Encodable::Float(preview_width_)},
        {Encodable::String("previewHeight"),
         Encodable::Float(preview_height_)},
        {Encodable::String("focusMode"),
         Encodable::String(SerializeFocusMode(focus_mode_))},
        {Encodable::String("exposureMode"),
         Encodable::String(SerializeExposureMode(exposure_mode_))},
        {Encodable::String("focusPointSupported"),
         Encodable::Boolean(focus_point_supported_)},
        {Encodable::String("exposurePointSupported"),
         Encodable::Boolean(exposure_point_supported_)},
    };
    return Encodable::Map(map);
  }

  static CameraInitializedEvent FromMap(const Encodable& value) {
    CameraInitializedEvent message;
    if (std::holds_alternative<Encodable::Map>(value)) {
      auto map = std::get<Encodable::Map>(value);

      Encodable& preview_width =
          map[Encodable::String("previewWidth")];
      if (std::holds_alternative<double>(preview_width)) {
        message.SetPreviewWidth(std::get<double>(preview_width));
      }

      Encodable& preview_height =
          map[Encodable::String("previewHeight")];
      if (std::holds_alternative<double>(preview_height)) {
        message.SetPreviewHeight(std::get<double>(preview_height));
      }

      Encodable& focus_mode =
          map[Encodable::String("focusMode")];
      if (std::holds_alternative<std::string>(focus_mode)) {
        message.SetFocusMode(
            DeserializeFocusMode(std::get<std::string>(focus_mode)));
      }

      Encodable& exposure_mode =
          map[Encodable::String("exposureMode")];
      if (std::holds_alternative<std::string>(exposure_mode)) {
        message.SetExposureMode(
            DeserializeExposureMode(std::get<std::string>(exposure_mode)));
      }

      Encodable& focus_point_supported =
          map[Encodable::String("focusPointSupported")];
      if (std::holds_alternative<bool>(focus_point_supported)) {
        message.SetFocusPointSupported(std::get<bool>(focus_point_supported));
      }

      Encodable& exposure_point_supported =
          map[Encodable::String("exposurePointSupported")];
      if (std::holds_alternative<bool>(exposure_point_supported)) {
        message.SetExposurePointSupported(
            std::get<bool>(exposure_point_supported));
      }
    }

    return message;
  }

 private:
  double preview_width_;
  double preview_height_;
  FocusMode focus_mode_;
  ExposureMode exposure_mode_;
  bool focus_point_supported_;
  bool exposure_point_supported_;
};

#endif  // PACKAGES_CAMERA_CAMERA_GST_AURORA_CAMERA_EVENT_CAMERA_INITIALIZED_EVENT_H_