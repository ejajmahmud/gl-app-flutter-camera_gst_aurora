#ifndef FLUTTER_PLUGIN_CAMERA_CAMERA_GST_AURORA_PLUGIN_H_
#define FLUTTER_PLUGIN_CAMERA_CAMERA_GST_AURORA_PLUGIN_H_

#include <camera_gst_aurora/globals.h>
#include <flutter/plugin-interface.h>
#include <flutter/basic-message-channel.h>
#include <flutter/event-channel.h>
#include <flutter/texture-variant.h>

#include "../channels/event_channel_image_stream.h"
#include "../channels/method_channel_camera.h"
#include "../channels/method_channel_device.h"
#include "../events/camera_initialized_event.h"

#include <../gst_camera.h>


class PLUGIN_EXPORT CameraGstAuroraPlugin final : public PluginInterface {
 public:
  void RegisterWithRegistrar(PluginRegistrar& registrar) override;
  
  CameraGstAuroraPlugin();
  virtual ~CameraGstAuroraPlugin();

private:
  void HandleMethodCall(
      const MethodCall& method_call);
      
  void HandleAvailableCamerasCall(
      const MethodCall& method_call);
  void HandleCreateCall(
      const MethodCall& method_call);
  void HandleInitializeCall(
      const MethodCall& method_call);
  void HandleTakePictureCall(
      const MethodCall& method_call);
  void HandleGetMinExposureOffsetCall(
      const MethodCall& method_call);
  void HandleGetMaxExposureOffsetCall(
      const MethodCall& method_call);
  void HandleStartImageStreamCall(
      const MethodCall& method_call);
  void HandleStopImageStreamCall(
      const MethodCall& method_call);
  void HandleGetMaxZoomLevelCall(
      const MethodCall& method_call);
  void HandleGetMinZoomLevelCall(
      const MethodCall& method_call);
  void HandleSetZoomLevelCall(
      const MethodCall& method_call);
  void HandleLockCaptureOrientationCall(
      const MethodCall& method_call);
  void HandleDisposeCall(
      const MethodCall& method_call);

  void unimplemented(const MethodCall& call);

  PluginRegistrar* plugin_registrar_;
  TextureRegistrar* texture_registrar_;


  std::unique_ptr<FlutterPixelBuffer> buffer_;
  //std::unique_ptr<flutter::TextureVariant> texture_;
  std::unique_ptr<GstCamera> camera_ = nullptr;
  int64_t texture_id_;

  std::unique_ptr<EventChannelImageStream> event_channel_image_stream_ =
      nullptr;
  std::unique_ptr<MethodChannelCamera> method_channel_camera_;
  std::unique_ptr<MethodChannelDevice> method_channel_device_;
};

#endif //FLUTTER_PLUGIN_CAMERA_CAMERA_GST_AURORA_PLUGIN_H_