//
// Created by Nemesis Verstraete on 05/12/2026.
//

#include "AdapterImpl.h"

#include "vulkan/VulkanAdapter.h"
#include "QueueImpl.h"
#include "API.h"

namespace rhi {

template<typename Api>
AdapterImpl<Api>::DeviceResult AdapterImpl<Api>::requestDevice(const renderium::DeviceDescriptor &descriptor) {
    auto deviceResult = adapter.requestDevice(descriptor);
    if (!deviceResult.isOk()) {
        return DeviceResult::err(renderium::RequestError::RequestDeviceError);
    }

    auto shaderCompilerResult = IShaderCompiler::create(
        descriptor.shadingLanguage, Api::shaderOutputLanguage);
    if (!shaderCompilerResult.isOk()) {
        return DeviceResult::err(shaderCompilerResult.unwrapError());
    }

    auto deviceState = std::make_shared<DeviceState<Api>>(std::make_shared<typename Api::Device>(std::move(deviceResult.unwrap())));
    auto queueResult = QueueImpl<Api>::create(deviceState);

    return DeviceResult::ok(
        std::unique_ptr<renderium::Device::Impl>(new DeviceImpl<Api>(
            std::move(deviceState), std::move(shaderCompilerResult.unwrap()), std::move(queueResult.unwrap()))));
}

template class AdapterImpl<VulkanApi>;

}
