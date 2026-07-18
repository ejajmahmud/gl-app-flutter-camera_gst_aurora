// Copyright 2023 Alexander Syrykh. All rights reserved.
// Copyright 2022 Sony Group Corporation. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <camera_gst_aurora/camera_gst_aurora_plugin.h>

#include <flutter/method-channel.h>
#include <flutter/plugin-registrar.h>
#include <flutter/method-codec-type.h>

#include <memory>

#include "camera_stream_handler_impl.h"
#include "channels/event_channel_image_stream.h"
#include "channels/method_channel_camera.h"
#include "channels/method_channel_device.h"
#include "events/camera_initialized_event.h"
#include "gst_camera.h"
#include "messages/messages.h"

constexpr char kCameraChannelName[] = "plugins.flutter.io/camera";

constexpr char kCameraChannelApiAvailableCameras[] = "availableCameras";
constexpr char kCameraChannelApiCreate[] = "create";
constexpr char kCameraChannelApiInitialize[] = "initialize";
constexpr char kCameraChannelApiTakePicture[] = "takePicture";
constexpr char kCameraChannelApiPrepareForVideoRecording[] =
    "prepareForVideoRecording";
constexpr char kCameraChannelApiStartVideoRecording[] = "startVideoRecording";
constexpr char kCameraChannelApiStopVideoRecording[] = "stopVideoRecording";
constexpr char kCameraChannelApiPauseVideoRecording[] = "pauseVideoRecording";
constexpr char kCameraChannelApiResumeVideoRecording[] = "resumeVideoRecording";
constexpr char kCameraChannelApiSetFlashMode[] = "setFlashMode";
constexpr char kCameraChannelApiSetExposureMode[] = "setExposureMode";
constexpr char kCameraChannelApiSetExposurePoint[] = "setExposurePoint";
constexpr char kCameraChannelApiGetMinExposureOffset[] = "getMinExposureOffset";
constexpr char kCameraChannelApiGetMaxExposureOffset[] = "getMaxExposureOffset";
constexpr char kCameraChannelApiGetExposureOffsetStepSize[] =
    "getExposureOffsetStepSize";
constexpr char kCameraChannelApiSetExposureOffset[] = "setExposureOffset";
constexpr char kCameraChannelApiSetFocusMode[] = "setFocusMode";
constexpr char kCameraChannelApiSetFocusPoint[] = "setFocusPoint";
constexpr char kCameraChannelApiStartImageStream[] = "startImageStream";
constexpr char kCameraChannelApiStopImageStream[] = "stopImageStream";
constexpr char kCameraChannelApiGetMaxZoomLevel[] = "getMaxZoomLevel";
constexpr char kCameraChannelApiGetMinZoomLevel[] = "getMinZoomLevel";
constexpr char kCameraChannelApiSetZoomLevel[] = "setZoomLevel";
constexpr char kCameraChannelApiLockCaptureOrientation[] =
    "lockCaptureOrientation";
constexpr char kCameraChannelApiUnlockCaptureOrientation[] =
    "unlockCaptureOrientation";
constexpr char kCameraChannelApiDispose[] = "dispose";

CameraGstAuroraPlugin::CameraGstAuroraPlugin() {
    GstCamera::GstLibraryLoad();
}

CameraGstAuroraPlugin::~CameraGstAuroraPlugin() {
    if (camera_) {
        camera_->Stop();
        camera_ = nullptr;
    }
    GstCamera::GstLibraryUnload();
}
 
void CameraGstAuroraPlugin::RegisterWithRegistrar(PluginRegistrar& registrar) {
    plugin_registrar_ = &(registrar);
    texture_registrar_ = registrar.GetTextureRegistrar();

    plugin_registrar_->RegisterMethodChannel(kCameraChannelName,
    MethodCodecType::Standard,
    [this](const MethodCall& call) { 
      this->HandleMethodCall(call);});
}

void CameraGstAuroraPlugin::unimplemented(const MethodCall& call) {
  call.SendSuccessResponse(nullptr);
}

void CameraGstAuroraPlugin::HandleMethodCall(
    const MethodCall& method_call) {
  const std::string& method_name = method_call.GetMethod();

  if (!method_name.compare(kCameraChannelApiAvailableCameras)) {
    HandleAvailableCamerasCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiCreate)) {
    HandleCreateCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiInitialize)) {
    HandleInitializeCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiTakePicture)) {
    HandleTakePictureCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiPrepareForVideoRecording)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiStartVideoRecording)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiStopVideoRecording)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiPauseVideoRecording)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiResumeVideoRecording)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetFlashMode)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetExposureMode)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetExposurePoint)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiGetMinExposureOffset)) {
    HandleGetMinExposureOffsetCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiGetMaxExposureOffset)) {
    HandleGetMaxExposureOffsetCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiGetExposureOffsetStepSize)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetExposureOffset)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetFocusMode)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetFocusPoint)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiStartImageStream)) {
    HandleStartImageStreamCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiStopImageStream)) {
    HandleStopImageStreamCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiGetMaxZoomLevel)) {
    HandleGetMaxZoomLevelCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiGetMinZoomLevel)) {
    HandleGetMinZoomLevelCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiSetZoomLevel)) {
    HandleSetZoomLevelCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiLockCaptureOrientation)) {
    HandleLockCaptureOrientationCall(method_call);
  } else if (!method_name.compare(kCameraChannelApiUnlockCaptureOrientation)) {
    unimplemented(method_call);
  } else if (!method_name.compare(kCameraChannelApiDispose)) {
    HandleDisposeCall(method_call);
  } else {
    unimplemented(method_call);
  }
}

void CameraGstAuroraPlugin::HandleAvailableCamerasCall(
    const MethodCall& method_call) {
  Encodable::List cameras;

  // TODO: add multi camera support.
  for (int i = 0; i < 1; i++) {
    AvailableCamerasMessage camera;
    camera.SetName("camera" + std::to_string(i));
    camera.SetSensorOrientation(0);
    camera.SetLensFacing("external");
    cameras.push_back(camera.ToMap());
  }

  method_call.SendSuccessResponse(Encodable(cameras));
}

void CameraGstAuroraPlugin::HandleCreateCall(
    const MethodCall& method_call) {
  buffer_ = std::make_unique<FlutterPixelBuffer>();

  auto texture_id = texture_registrar_->RegisterTexture(
          [this](size_t width, size_t height) -> std::optional<BufferVariant> {        
            buffer_->width = camera_->GetPreviewWidth();
            buffer_->height = camera_->GetPreviewHeight();
            buffer_->buffer = camera_->GetPreviewFrameBuffer();
            // TODO: We need to handle this code (event_channel_image_stream_)
            // in the proper place, but the Camera plugin doesn't have a main
            // loop.
            if (event_channel_image_stream_) {
              event_channel_image_stream_->Send(buffer_->width, buffer_->height,
                                                buffer_->buffer);
            }          
            
            if (buffer_.get()->buffer && buffer_->width != 0 && buffer_->height != 0) {
                return std::make_optional(BufferVariant(
                    FlutterPixelBuffer{buffer_.get()->buffer, (size_t) buffer_->width, (size_t) buffer_->height}));
            }      
            return std::nullopt;
      });
  auto stream_handler =
      std::make_unique<CameraStreamHandlerImpl>([texture_id, this]() {
        texture_registrar_->MarkTextureAvailable(texture_id);
      });

  camera_ = std::make_unique<GstCamera>(std::move(stream_handler));
  texture_id_ = texture_id;

  Encodable::Map reply;
  reply[Encodable::String("cameraId")] =
      Encodable::Int(texture_id);

  method_call.SendSuccessResponse(Encodable::Map(reply));
}

void CameraGstAuroraPlugin::HandleInitializeCall(
    const MethodCall& method_call) {
  camera_->Play();
  double preview_width = camera_->GetPreviewWidth();
  double preview_height = camera_->GetPreviewHeight();

  {
    method_channel_camera_ =
        std::make_unique<MethodChannelCamera>(plugin_registrar_, texture_id_);

    CameraInitializedEvent message;
    message.SetPreviewWidth(preview_width);
    message.SetPreviewHeight(preview_height);
    message.SetFocusMode(FocusMode::kAuto);
    message.SetExposureMode(ExposureMode::kAuto);
    message.SetFocusPointSupported(false);
    message.SetExposurePointSupported(false);

    method_channel_camera_->SendInitializedEvent(message);
  }

  {
    method_channel_device_ =
        std::make_unique<MethodChannelDevice>(plugin_registrar_);
    auto orientation = DeviceOrientation::kLandscapeRight;

    method_channel_device_->SendDeviceOrientationChangeEvent(orientation);
  }
  method_call.SendSuccessResponse(nullptr);
}

void CameraGstAuroraPlugin::HandleTakePictureCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }
  camera_->TakePicture([p_method_call = method_call](
                           const std::string& captured_file_path) {
    if (!captured_file_path.empty()) {
      Encodable value(captured_file_path);
      p_method_call.SendSuccessResponse(value);
    } else {
      p_method_call.SendErrorResponse("","Failed to capture", "Failed to capture a camera image");
    }
  });
}

void CameraGstAuroraPlugin::HandleGetMinExposureOffsetCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }

  // TODO: Implement exposure control support
  double value = 0.0;
  method_call.SendSuccessResponse(Encodable::Float(value));
}

void CameraGstAuroraPlugin::HandleGetMaxExposureOffsetCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }

  // TODO: Implement exposure control support
  double value = 0.0;
  method_call.SendSuccessResponse(Encodable::Float(value));
}

void CameraGstAuroraPlugin::HandleStartImageStreamCall(
    const MethodCall& method_call) {
  event_channel_image_stream_ =
      std::make_unique<EventChannelImageStream>(plugin_registrar_);
  method_call.SendSuccessResponse(nullptr);
}

void CameraGstAuroraPlugin::HandleStopImageStreamCall(
    const MethodCall& method_call) {
  event_channel_image_stream_ = nullptr;
  method_call.SendSuccessResponse(nullptr);
}

void CameraGstAuroraPlugin::HandleGetMaxZoomLevelCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }
  method_call.SendSuccessResponse(Encodable::Float(camera_->GetMaxZoomLevel()));
}

void CameraGstAuroraPlugin::HandleGetMinZoomLevelCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }
  method_call.SendSuccessResponse(Encodable::Float(camera_->GetMinZoomLevel()));
}

void CameraGstAuroraPlugin::HandleSetZoomLevelCall(
    const MethodCall& method_call) {
  if (!camera_) {
    method_call.SendErrorResponse("","Not found an active camera",
                  "Check for creating a camera device");
    return;
  }

  auto meta = ZoomLevelMessage::FromMap(method_call.GetArguments());
  if (camera_->SetZoomLevel(meta.GetZoom())) {
    method_call.SendSuccessResponse(nullptr);
  } else {
    method_call.SendErrorResponse("","Failed to change the zoom level", "Check the zoom level");
  }
}

void CameraGstAuroraPlugin::HandleLockCaptureOrientationCall(
    const MethodCall& method_call) {
  unimplemented(method_call);
}

void CameraGstAuroraPlugin::HandleDisposeCall(
    const MethodCall& method_call) {
  // TODO: add multi camera support.
  if (camera_) {
    camera_->Stop();
    camera_ = nullptr;
    texture_registrar_->UnregisterTexture(texture_id_);
  }
  method_call.SendSuccessResponse(nullptr);
}