//
// Created by Nemesis Verstraete on 27/09/2026.
//

#include "VulkanConversion.h"

#include "Buffer.h"
#include "Primitive.h"
#include "Texture.h"
#include "Vertex.h"
#include "Surface.h"
#include "Error.h"
#include "../Error.h"

namespace rhi::vulkan {
vk::SampleCountFlagBits VulkanConversion::mapSampleCount(const uint32_t sampleCount) {
    switch (sampleCount) {
        case 1: return vk::SampleCountFlagBits::e1;
        case 2: return vk::SampleCountFlagBits::e2;
        case 4: return vk::SampleCountFlagBits::e4;
        case 8: return vk::SampleCountFlagBits::e8;
        case 16: return vk::SampleCountFlagBits::e16;
        case 32: return vk::SampleCountFlagBits::e32;
        case 64: return vk::SampleCountFlagBits::e64;
        default: return vk::SampleCountFlagBits::e1; // An uneven power of 2 is checked at texture creation
    }
}

vk::ImageType VulkanConversion::mapTextureDimension(const renderium::TextureDimension dimension) {
    switch (dimension) {
        case renderium::TextureDimension::D1: return vk::ImageType::e1D;
        case renderium::TextureDimension::D2: return vk::ImageType::e2D;
        case renderium::TextureDimension::D3: return vk::ImageType::e3D;
        default: return vk::ImageType::e2D; // auto compiler = Emotion::Happy;
    }
}

vk::Extent3D VulkanConversion::mapExtent3D(const renderium::Extent3D extent3d) {
    return {.width = extent3d.width, .height = extent3d.height, .depth = extent3d.depthOrArrayLayers};
}

vk::Format VulkanConversion::mapTextureFormat(const renderium::TextureFormat textureFormat) {
    switch (textureFormat) {
        case renderium::TextureFormat::R8Unorm: return vk::Format::eR8Unorm;
        case renderium::TextureFormat::RG8Unorm: return vk::Format::eR8G8Unorm;
        case renderium::TextureFormat::RGBA8Unorm: return vk::Format::eR8G8B8A8Unorm;
        case renderium::TextureFormat::RGBA8UnormSRGB: return vk::Format::eR8G8B8A8Srgb;
        case renderium::TextureFormat::BGRA8Unorm: return vk::Format::eB8G8R8A8Unorm;
        case renderium::TextureFormat::BGRA8UnormSRGB: return vk::Format::eB8G8R8A8Srgb;
        case renderium::TextureFormat::RGBA16Float: return vk::Format::eR16G16B16A16Sfloat;
        case renderium::TextureFormat::RGBA32Float: return vk::Format::eR32G32B32A32Sfloat;
        case renderium::TextureFormat::Depth16Unorm: return vk::Format::eD16Unorm;
        case renderium::TextureFormat::Depth24UnormStencil8Uint: return vk::Format::eD24UnormS8Uint;
        case renderium::TextureFormat::Depth32Float: return vk::Format::eD32Sfloat;
        case renderium::TextureFormat::Depth32FloatStencil8Uint: return vk::Format::eD32SfloatS8Uint;
        default: return vk::Format::eB8G8R8A8Unorm; // Can't happen but makes compiler happy
    }
}

renderium::TextureFormat VulkanConversion::toTextureFormat(const vk::Format format) {
    switch (format) {
        case vk::Format::eR8Unorm: return renderium::TextureFormat::R8Unorm;
        case vk::Format::eR8G8Unorm: return renderium::TextureFormat::RG8Unorm;
        case vk::Format::eR8G8B8A8Unorm: return renderium::TextureFormat::RGBA8Unorm;
        case vk::Format::eR8G8B8A8Srgb: return renderium::TextureFormat::RGBA8UnormSRGB;
        case vk::Format::eB8G8R8A8Unorm: return renderium::TextureFormat::BGRA8Unorm; // most common
        case vk::Format::eB8G8R8A8Srgb: return renderium::TextureFormat::BGRA8UnormSRGB;
        case vk::Format::eR16G16B16A16Sfloat: return renderium::TextureFormat::RGBA16Float;
        case vk::Format::eR32G32B32A32Sfloat: return renderium::TextureFormat::RGBA32Float;
        case vk::Format::eD16Unorm: return renderium::TextureFormat::Depth16Unorm;
        case vk::Format::eD24UnormS8Uint: return renderium::TextureFormat::Depth24UnormStencil8Uint;
        case vk::Format::eD32Sfloat: return renderium::TextureFormat::Depth32Float;
        case vk::Format::eD32SfloatS8Uint: return renderium::TextureFormat::Depth32FloatStencil8Uint;
        default: return renderium::TextureFormat::BGRA8Unorm; // will not happen
    }
}

vk::PresentModeKHR VulkanConversion::mapPresentMode(const renderium::PresentMode presentMode) {
    switch (presentMode) {
        case renderium::PresentMode::Immediate: return vk::PresentModeKHR::eImmediate;
        case renderium::PresentMode::VSync: return vk::PresentModeKHR::eFifo;
        case renderium::PresentMode::Mailbox: return vk::PresentModeKHR::eMailbox;
        case renderium::PresentMode::Relaxed: return vk::PresentModeKHR::eFifoRelaxed;
        default: return vk::PresentModeKHR::eFifo; // will never happen but makes compiler happy
    }
}

renderium::PresentMode VulkanConversion::toPresentMode(const vk::PresentModeKHR presentMode) {
    switch (presentMode) {
        case vk::PresentModeKHR::eImmediate: return renderium::PresentMode::Immediate;
        case vk::PresentModeKHR::eMailbox: return renderium::PresentMode::Mailbox;
        case vk::PresentModeKHR::eFifo: return renderium::PresentMode::VSync;
        case vk::PresentModeKHR::eFifoRelaxed: return renderium::PresentMode::Relaxed;
        default: return renderium::PresentMode::VSync; // will not happen
    }
}

vk::ImageUsageFlags VulkanConversion::mapTextureUsages(const renderium::TextureUsages textureUsages) {
    vk::ImageUsageFlags finalUsage = {};

    if (utils::any(textureUsages & renderium::TextureUsages::RenderAttachment))
        finalUsage |= vk::ImageUsageFlagBits::eColorAttachment;
    if (utils::any(textureUsages & renderium::TextureUsages::TransientAttachment))
        finalUsage |= vk::ImageUsageFlagBits::eTransientAttachment;
    if (utils::any(textureUsages & renderium::TextureUsages::TextureBinding))
        finalUsage |= vk::ImageUsageFlagBits::eSampled;
    if (utils::any(textureUsages & renderium::TextureUsages::StorageBinding))
        finalUsage |= vk::ImageUsageFlagBits::eStorage;
    if (utils::any(textureUsages & renderium::TextureUsages::CopyDst))
        finalUsage |= vk::ImageUsageFlagBits::eTransferDst;
    if (utils::any(textureUsages & renderium::TextureUsages::CopySrc))
        finalUsage |= vk::ImageUsageFlagBits::eTransferSrc;

    return finalUsage;
}

renderium::TextureUsages VulkanConversion::toTextureUsages(const vk::ImageUsageFlags usages) {
    auto finalUsages = renderium::TextureUsages::None;
    if (usages & vk::ImageUsageFlagBits::eColorAttachment) finalUsages |= renderium::TextureUsages::RenderAttachment;
    if (usages & vk::ImageUsageFlagBits::eSampled) finalUsages |= renderium::TextureUsages::TextureBinding;
    if (usages & vk::ImageUsageFlagBits::eStorage) finalUsages |= renderium::TextureUsages::StorageBinding;
    if (usages & vk::ImageUsageFlagBits::eTransferDst) finalUsages |= renderium::TextureUsages::CopyDst;
    if (usages & vk::ImageUsageFlagBits::eTransferSrc) finalUsages |= renderium::TextureUsages::CopySrc;
    if (usages & vk::ImageUsageFlagBits::eTransientAttachment) finalUsages |= renderium::TextureUsages::TransientAttachment;
    return finalUsages;
}

vk::ImageViewType VulkanConversion::mapTextureViewDimension(const renderium::TextureViewDimension dimension) {
    switch (dimension) {
        case renderium::TextureViewDimension::D1: return vk::ImageViewType::e1D;
        case renderium::TextureViewDimension::D2: return vk::ImageViewType::e2D;
        case renderium::TextureViewDimension::D2Array: return  vk::ImageViewType::e2DArray;
        case renderium::TextureViewDimension::Cube: return vk::ImageViewType::eCube;
        case renderium::TextureViewDimension::CubeArray:  return vk::ImageViewType::eCubeArray;
        case renderium::TextureViewDimension::D3: return vk::ImageViewType::e3D;
        default: return vk::ImageViewType::e1D;
    }
}

vk::VertexInputRate VulkanConversion::mapVertexStepMode(const renderium::VertexStepMode stepMode) {
    switch (stepMode) {
        case renderium::VertexStepMode::Vertex: return vk::VertexInputRate::eVertex;
        case renderium::VertexStepMode::Instance: return vk::VertexInputRate::eInstance;
        default: return vk::VertexInputRate::eVertex; // will never happen but makes compiler happy
    }
}

vk::Format VulkanConversion::mapVertexFormat(const renderium::VertexFormat vertexFormat) {
    switch (vertexFormat) {
        case renderium::VertexFormat::Float32: return vk::Format::eR32Sfloat;
        case renderium::VertexFormat::Float32x2: return vk::Format::eR32G32Sfloat;
        case renderium::VertexFormat::Float32x3: return vk::Format::eR32G32B32Sfloat;
        case renderium::VertexFormat::Float32x4: return vk::Format::eR32G32B32A32Sfloat;
        default: return vk::Format::eR32G32B32Sfloat; // will never happen but makes compiler happy
    }
}

vk::PrimitiveTopology VulkanConversion::mapPrimitiveTopology(const renderium::PrimitiveTopology primitiveTopology) {
    switch (primitiveTopology) {
        case renderium::PrimitiveTopology::PointList: return vk::PrimitiveTopology::ePointList;
        case renderium::PrimitiveTopology::LineList: return vk::PrimitiveTopology::eLineList;
        case renderium::PrimitiveTopology::LineStrip: return vk::PrimitiveTopology::eLineStrip;
        case renderium::PrimitiveTopology::TriangleList: return vk::PrimitiveTopology::eTriangleList;
        case renderium::PrimitiveTopology::TriangleStrip: return vk::PrimitiveTopology::eTriangleStrip;
        default: return vk::PrimitiveTopology::eTriangleList; // will never happen but makes compiler happy
    }
}

vk::FrontFace VulkanConversion::mapFrontFace(const renderium::FrontFace frontFace) {
    switch (frontFace) {
        case renderium::FrontFace::CW: return vk::FrontFace::eClockwise;
        default: return vk::FrontFace::eCounterClockwise;
    }
}

vk::CullModeFlagBits VulkanConversion::mapCullMode(const renderium::CullMode cullMode) {
    switch (cullMode) {
        case renderium::CullMode::Back: return vk::CullModeFlagBits::eBack;
        case renderium::CullMode::Front: return vk::CullModeFlagBits::eFront;
        case renderium::CullMode::None: return vk::CullModeFlagBits::eNone;
        default: return vk::CullModeFlagBits::eBack; // will never happen but makes compiler happy
    }
}

vk::BufferUsageFlags VulkanConversion::mapBufferUsages(const renderium::BufferUsages bufferUsages) {
    vk::BufferUsageFlags finalUsage;

    if (utils::any(bufferUsages & renderium::BufferUsages::CopySrc))
        finalUsage |= vk::BufferUsageFlagBits::eTransferSrc;
    if (utils::any(bufferUsages & renderium::BufferUsages::CopyDst))
        finalUsage |= vk::BufferUsageFlagBits::eTransferDst;
    if (utils::any(bufferUsages & renderium::BufferUsages::Index))
        finalUsage |= vk::BufferUsageFlagBits::eIndexBuffer;
    if (utils::any(bufferUsages & renderium::BufferUsages::Vertex))
        finalUsage |= vk::BufferUsageFlagBits::eVertexBuffer;
    if (utils::any(bufferUsages & renderium::BufferUsages::Uniform))
        finalUsage |= vk::BufferUsageFlagBits::eUniformBuffer;
    if (utils::any(bufferUsages & renderium::BufferUsages::Storage))
        finalUsage |= vk::BufferUsageFlagBits::eStorageBuffer;
    if (utils::any(bufferUsages & renderium::BufferUsages::Indirect))
        finalUsage |= vk::BufferUsageFlagBits::eIndirectBuffer;

    // The other buffer usages (map read, map write and query resolve) are handled differently.

    return finalUsage;
}

renderium::Error VulkanConversion::toError(const VulkanError error) {
    switch (error) {
        case VulkanError::InvalidBufferSize: return {
            renderium::ErrorFilter::Validation,
            "Buffer size must be greater than zero."
        };
        case VulkanError::NoCompatibleMemoryTypeFound: return {
            renderium::ErrorFilter::Internal,
            "The device could not find a compatible memory type for this resource."
        };
        case VulkanError::OutOfDeviceMemory: return {
            renderium::ErrorFilter::OutOfMemory,
            "The system ran out of gpu memory."
        };
        case VulkanError::OutOfHostMemory: return {
            renderium::ErrorFilter::OutOfMemory,
            "The system ran out of host memory."
        };
        case VulkanError::InvalidImageDimensions: return {
            renderium::ErrorFilter::Validation,
            "Texture dimensions must be greater than zero."
        };
        case VulkanError::VertexEntryPointNotFound: return {
            renderium::ErrorFilter::Validation,
            "The shader module does not contain a vertex entry point."
        };
        case VulkanError::FragmentEntryPointNotFound: return {
                renderium::ErrorFilter::Validation,
            "The shader module does not contain a fragment entry point."
        };
        case VulkanError::FailedToGetValueOfTimelineSemaphore: return {
            renderium::ErrorFilter::Internal,
            "The vulkan device could not fetch a timeline value."
        };
        default: return {
            renderium::ErrorFilter::Internal,
            "An unexpected exception occurred in the vulkan backend."
        };
    }
}

renderium::RequestError VulkanConversion::toRequestError(const VulkanError error) {
    switch (error) {
        case VulkanError::RequiredExtensionMissing:
        case VulkanError::RequiredLayerMissing: return renderium::RequestError::InstanceCreateError;
        case VulkanError::WindowBackendFailedToCreateSurface: return renderium::RequestError::SurfaceCreateError;
        case VulkanError::NoPhysicalDevicesFound:
        case VulkanError::NoPhysicalDevicesSuitable: return renderium::RequestError::RequestAdapterError;
        case VulkanError::NoQueueFamilySuitable: return renderium::RequestError::RequestDeviceError;
        default: return renderium::RequestError::UnhandledException;
    }
}

}
