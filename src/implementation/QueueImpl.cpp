//
// Created by Nemesis Verstraete on 06/11/2026.
//

#include "QueueImpl.h"

#include "API.h"
#include "vulkan/VulkanDevice.h"

namespace rhi {

template<typename Api>
QueueImpl<Api>::QueueResult QueueImpl<Api>::create(std::shared_ptr<DeviceState<Api>> deviceState) {
    auto result = Api::Queue::create(*deviceState->device);
    if (!result.isOk()) {
        return QueueResult::err(renderium::RequestError::QueueCreateError);
    }
    return QueueResult::ok(std::shared_ptr<QueueImpl>(
        new QueueImpl(std::move(result.unwrap()), std::move(deviceState)) ));
}

template<typename Api>
void QueueImpl<Api>::submit(const std::vector<std::reference_wrapper<const renderium::CommandBuffer>>& commandBuffers) {
    completedTimeline.set(devicePoll());
    incrementTimeline();
}

template<typename Api>
void QueueImpl<Api>::trackBuffers(const std::vector<resource::ResourceId> &ids) {
    bufferTracker.addDependencies(ids, submitTimeline.get());
}

template<typename Api>
void QueueImpl<Api>::trackTextures(const std::vector<resource::ResourceId> &ids) {
    textureTracker.addDependencies(ids, submitTimeline.get());
}

template<typename Api>
void QueueImpl<Api>::trackRenderPipelines(const std::vector<resource::ResourceId> &ids) {
    renderPipelineTracker.addDependencies(ids, submitTimeline.get());
}

template<typename Api>
void QueueImpl<Api>::incrementTimeline() {
    submitTimeline.increase();

    auto currentCompletedTimeline = completedTimeline.get();
    bufferTracker.removeDependencies(deviceState->buffers, currentCompletedTimeline);
    textureTracker.removeDependencies(deviceState->textures, currentCompletedTimeline);
    renderPipelineTracker.removeDependencies(deviceState->renderPipelines, currentCompletedTimeline);
}

template<typename Api>
uint32_t QueueImpl<Api>::devicePoll() {
    auto pollingResult = deviceState->device->poll(); // Polls current completed timeline index.
    auto process = Process(deviceState->errorState);
    if (!pollingResult.isOk()) {
        process.report(Api::toError(pollingResult.unwrapError()));
        return 0;
    }
    return pollingResult.unwrap();
}

template class QueueImpl<VulkanApi>;

}