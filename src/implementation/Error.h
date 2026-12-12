//
// Created by Nemesis Verstraete on 17/08/2026.
//

#pragma once

namespace rhi {

// --- Graphics API's Errors ---

// Vulkan
namespace vulkan {
enum class VulkanError {
    UnhandledException,
    InvalidArgument,
    InstanceCreationFailed,
    DeviceCreationFailed,
    FailedToWaitOnDevice,
    UnableToListLayers,
    UnableToListExtensions,
    RequiredExtensionMissing,
    RequiredLayerMissing,
    WindowBackendFailedToCreateSurface,
    SwapChainCreationFailed,
    SwapChainOutOfDate,
    SwapChainPresentationFailed,
    UnableToGetSwapChainImages,
    FailedToCreateSwapChainSemaphores,
    FailedToCreateSwapChainImageViews,
    FailedToGetSurfaceCapabilities,
    NoPhysicalDevicesFound,
    NoPhysicalDevicesSuitable,
    NoQueueFamilySuitable,
    NoCompatibleMemoryTypeFound,
    OutOfDeviceMemory,
    OutOfHostMemory,
    InvalidBufferSize,
    BufferCreationFailed,
    InvalidImageDimensions,
    ImageCreationFailed,
    ImageViewCreationFailed,
    VertexEntryPointNotFound,
    FragmentEntryPointNotFound,
    ShaderModuleCreationError,
    PipelineLayoutCreationError,
    PipelineCreationError,
    CommandPoolCreationError,
    CommandBufferCreationError,
    FailedToResetCommandPool,
    TimelineSemaphoreCreationFailed,
    FailedToGetValueOfTimelineSemaphore,
    ResetPoolInUse,
    TooEarlyToResetPool,
    CommandPoolNotEmpty,
    NoRequiredExtensions,
    FailedToWaitForFence,
    FailedToAcquireNextSwapChainImage,
    FailedToResetFence,
    ImageBindingToMemoryFailed,
    FailedToCreateFence,
    FailedToBeginCommandBuffer,
    FailedToEndCommandBuffer
};
}

// --- Window API's Errors ---

// GLFW
namespace window::glfw {
enum class GlfwError {
    UnhandledException,
    WindowDescriptorBackendMismatch,
    FailedToInit,
    FailedToCreateWindow,
    FailedToCreateVulkanSurface
};
}

// --- Shader API's Errors ---

// Slang
namespace shader::slang {
enum class SlangError {
    UnsupportedShadingLanguage,
    UnknownTargetProfile,
    FailedToCreateGlobalSession,
    FailedToCreateSession,
    FailedToCreateSlangShaderModule,
    ShaderCompilationError,
    MissingShaderEntryPoints,
    FailedToComposeShader,
    FailedToLinkShader,
    FailedToGenerateEntryPointCode,
};
}

}