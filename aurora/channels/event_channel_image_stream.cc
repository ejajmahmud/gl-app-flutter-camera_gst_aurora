// Copyright 2023 Alexander Syrykh. All rights reserved
// Copyright 2021 Sony Group Corporation. All rights reserved.
// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "channels/event_channel_image_stream.h"

// #include <flutter/event_stream_handler_functions.h>
#include <flutter/method-codec-type.h>

#include <vector>

namespace {
constexpr char kChannelName[] = "plugins.flutter.io/camera/imageStream";

// See: [getFormat()] in
// https://developer.android.com/reference/android/media/Image
constexpr int32_t kImageFormatRGBA8888 = 4;
};  // namespace

EventChannelImageStream::EventChannelImageStream(
        PluginRegistrar* registrar) {
    auto event_channel =
        std::make_unique<EventChannel>(
                kChannelName,
                MethodCodecType::Standard);
    
    registrar->RegisterEventChannel(
        kChannelName,
        MethodCodecType::Standard,
        [this](const Encodable &){
          // instance->event_sink = std::move(events);
          return EventResponse();
        },
        [this](const Encodable &){
          //instance->event_sink = nullptr;
          return EventResponse();
        }
    );  
}

// See: [setImageStreamImageAvailableListener] in
// flutter/plugins/packages/camera/camera/android/src/main/java/io/flutter/plugins/camera/Camera.java
void EventChannelImageStream::Send(const int32_t& width, const int32_t& height,
                                   std::shared_ptr<uint8_t> pixels) {
    const uint32_t len = width * 4 * height;
    std::vector<uint8_t> bytes(pixels.get(), pixels.get() + len);

    Encodable::List planes;
    Encodable::Map plane = {
        {Encodable::String("bytesPerRow"), Encodable::Int(width)},
        {Encodable::String("bytesPerPixel"), Encodable::Int(4)},
        {Encodable::String("bytes"), Encodable::Uint8List(bytes)},
    };
    Encodable plane_value(plane);
    planes.push_back(plane_value);

    Encodable::Map encodables = {
        {Encodable::String("width"), Encodable::Int(width)},
        {Encodable::String("height"), Encodable::Int(height)},
        {Encodable::String("format"),
        Encodable::Int(kImageFormatRGBA8888)},
        {Encodable::String("planes"), Encodable::List(planes)}};

    Encodable event(encodables);
    channel_->SendEvent(event);
  //event_sink_->Success(event);
}