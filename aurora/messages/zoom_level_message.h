// Copyright 2023 Alexander Syrykh. All rights reserved.
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ZOOM_LEVEL_MESSAGE_H_
#define PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ZOOM_LEVEL_MESSAGE_H_

#include <flutter/encodable.h>

#include <variant>

class ZoomLevelMessage {
 public:
  ZoomLevelMessage() = default;
  ~ZoomLevelMessage() = default;

  // Prevent copying.
  ZoomLevelMessage(ZoomLevelMessage const&) = default;
  ZoomLevelMessage& operator=(ZoomLevelMessage const&) = default;

  void SetZoom(double zoom) { zoom_ = zoom; }
  double GetZoom() const { return zoom_; }

  Encodable::Map ToMap() {
    Encodable::Map map = {
        {Encodable::String("zoom"), Encodable::Float(zoom_)}};
    return Encodable::Map(map);
  }

  static ZoomLevelMessage FromMap(const Encodable& value) {
    ZoomLevelMessage message;
    if (std::holds_alternative<Encodable::Map>(value)) {
      auto map = std::get<Encodable::Map>(value);

      Encodable& zoom = map[Encodable::String("zoom")];
      if (std::holds_alternative<double>(zoom)) {
        message.SetZoom(std::get<double>(zoom));
      }
    }
    return message;
  }

 private:
  double zoom_;
};

#endif  // PACKAGES_CAMERA_CAMERA_GST_AURORA_MESSAGES_ZOOM_LEVEL_MESSAGE_H_