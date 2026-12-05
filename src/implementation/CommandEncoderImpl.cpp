//
// Created by Nemesis Verstraete on 11/11/2026.
//

#include "CommandEncoderImpl.h"

#include "API.h"
#include "PassImpl.h"
#include "CommandBufferImpl.h"

namespace rhi {

template<typename Api>
std::shared_ptr<IPassImpl> CommandEncoderImpl<Api>::beginRenderPass(
    const renderium::RenderPassDescriptor &descriptor) {
    if (hasFinished) return nullptr;
    passes.emplace(std::shared_ptr<IPassImpl>(new PassImpl<PassType::Render, Api>(deviceState)));
    return passes.back();
}

template<typename Api>
std::unique_ptr<renderium::CommandBuffer::Impl> CommandEncoderImpl<Api>::finish(
    const renderium::CommandBufferDescriptor &descriptor) {
    std::putchar('a');
    if (hasFinished) return nullptr;
    hasFinished = true;

    auto commandCollection = generateCommandCollection(); // queue is invalid after this

    return std::unique_ptr<renderium::CommandBuffer::Impl>(new CommandBufferImpl<Api>(
        std::move(deviceState), std::move(commandBuffer), std::move(commandCollection)));
}

template<typename Api>
CommandCollection CommandEncoderImpl<Api>::generateCommandCollection() {
    CommandCollection collection;
    collection.commandUnits.reserve(3 * passes.size()); // average amount of transformations is 2 -> 2 + 1
    // Average size of the data buffer
    collection.data.reserve((sizeof(void *) + sizeof(Transformation<renderium::TextureUsages>) * 2) * passes.size());

    while (!passes.empty()) {
        std::putchar('a');
        std::shared_ptr<IPassImpl> pass = std::move(passes.front());
        passes.pop();

        if (pass->type == PassType::Render) generateRenderPassCommands(collection, std::move(pass));
        // implement compute
    }

    return std::move(collection);
}

template<typename Api>
void CommandEncoderImpl<Api>::generateRenderPassCommands(CommandCollection &collection, std::shared_ptr<IPassImpl> pass) {
    const auto& renderPass = static_cast<const PassImpl<PassType::Render, Api>&>(*pass);
    insertChanges(renderPass.bufferScope, collection, CommandUnitType::BufferTransformation);
    insertChanges(renderPass.textureScope, collection, CommandUnitType::TextureTransformation);
    auto& command = insertCommand<std::shared_ptr<IPassImpl>>
        (collection, CommandUnitType::RenderPass);
    command = std::move(pass);
}

template<typename Api>
template<track::Usage Usage>
void CommandEncoderImpl<Api>::insertChanges(const track::ScopeTracker<Usage>& scope, CommandCollection &collection, const CommandUnitType type) {
    for (const auto& change : scope.getChanges()) {
        if (!change.second.begin.has_value() && change.second.begin == change.second.end) continue;
        auto&[id, beginUsage, endUsage] =
            insertCommand<Transformation<Usage>>(collection, type);
        id = change.first;
        beginUsage.value() = change.second.begin.value();
        endUsage = change.second.end;
    }
}

template<typename Api>
template<typename Unit>
Unit& CommandEncoderImpl<Api>::insertCommand(CommandCollection& collection, const CommandUnitType type) {
    const uint32_t size = collection.data.size();
    collection.data.resize(size + sizeof(Unit) + sizeof(CommandUnitType));
    std::memcpy(&collection.data[size], &type, sizeof(CommandUnitType));

    collection.commandUnits.emplace_back(type, size);

    return * new(&collection.data[size + sizeof(CommandUnitType)])Unit{};
}

template class CommandEncoderImpl<VulkanApi>;

}