//
// Created by Nemesis Verstraete on 14/11/2026.
//

#pragma once
#include <cstdint>
#include <optional>

#include "CommandBufferImpl.h"
#include "DeviceState.h"
#include "Result.h"

namespace renderium {
enum class RequestError;
}

namespace rhi {

template<typename Api>
struct ColorAttachmentImpl {
    const Api::Texture& texture;
    renderium::Color clearValue;
    renderium::LoadOp loadOp;
    renderium::StoreOp storeOp;
    ColorAttachmentImpl(const Api::Texture& texture, const renderium::Color &clearValue, const renderium::LoadOp loadOp,
        const renderium::StoreOp storeOp) : texture(texture), clearValue(clearValue), loadOp(loadOp), storeOp(storeOp) {}
};

template<typename Api>
class CommandTranslation {
public:
    static void translateCommands(CommandBufferImpl<Api>& commandBuffer);
private:
    using CommandBuffer = Api::CommandBuffer;
    // translation commands
    static void begin(CommandBuffer& commandBuffer, Process& process);

    static void transformTexture(CommandBuffer& commandBuffer,
        Transformation<renderium::TextureUsages>& transformation, Process& process);
    static void translateRenderPass(CommandBuffer& commandBuffer,
        std::shared_ptr<IPassImpl>& pass, Process& process);

    static void beginRenderPass(Api::CommandBuffer& commandBuffer, Process& process);
    static void draw(uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance,
        CommandBuffer& commandBuffer, Process& process);
    static void endRenderPass(CommandBuffer& commandBuffer, Process& process);

    static void end(CommandBuffer& commandBuffer, Process& process);

    Process process; // process by which calls, that could return errors, into the lower layer get captured
    const CommandBufferImpl<Api>& commandBuffer;
};


}
