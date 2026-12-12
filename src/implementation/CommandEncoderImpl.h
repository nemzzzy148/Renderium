//
// Created by Nemesis Verstraete on 02/11/2026.
//

#pragma once
#include <optional>
#include <memory>

#include "CommandEncoder.h"
#include "DeviceState.h"
#include "vulkan/VulkanCommandBuffer.h"
#include "Texture.h"

namespace rhi {
template<track::Usage Usage>
struct Transformation {
    resource::ResourceId id;
    std::optional<Usage> beginUsage;
    Usage endUsage;
};

enum class CommandUnitType {
    TextureTransformation,
    BufferTransformation,
    RenderPass,
    ComputePass
};

using CommandOffset = std::pair<CommandUnitType, uint32_t>; // A command that is stored in a heap
struct CommandCollection {
    std::vector<CommandOffset> commandUnits;
    std::vector<std::byte> data;

    template<typename T>
    T* getObject(const uint32_t offset) {
        if (offset >= data.size()) return nullptr;
        return std::launder(reinterpret_cast<T*>(data.data() + offset));
    }
};

template<typename Api>
class CommandEncoderImpl : public renderium::CommandEncoder::Impl {
public:
    using Device = Api::Device;
    using CommandBuffer = Api::CommandBuffer;

    std::shared_ptr<IPassImpl>
        beginRenderPass(const renderium::RenderPassDescriptor &descriptor) override;
    std::unique_ptr<renderium::CommandBuffer::Impl>
        finish(const renderium::CommandBufferDescriptor &descriptor) override;
private:
    explicit CommandEncoderImpl(std::shared_ptr<DeviceState<Api>> device, std::unique_ptr<CommandBuffer> commandBuffer)
        : deviceState(std::move(device)), commandBuffer(std::move(commandBuffer)) {}

    CommandCollection generateCommandCollection();
    void generateRenderPassCommands(CommandCollection& collection, std::shared_ptr<IPassImpl> pass);

    template<track::Usage Usage>
    static void insertChanges(const track::ScopeTracker<Usage>& scope, CommandCollection& collection, CommandUnitType type);
    template<typename Unit>
    static Unit& insertCommand(CommandCollection& collection, CommandUnitType type);

    std::shared_ptr<DeviceState<Api>> deviceState;
    std::unique_ptr<CommandBuffer> commandBuffer;

    std::queue<std::shared_ptr<IPassImpl>> passes;
    bool hasFinished = false;

    friend class DeviceImpl<Api>;
};

}