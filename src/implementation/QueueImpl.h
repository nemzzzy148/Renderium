//
// Created by Nemesis Verstraete on 30/08/2026.
//

#pragma once

#include "CommandBufferImpl.h"
#include "DeviceState.h"
#include "DeviceImpl.h"
#include "Queue.h"
#include "../resource/ResourceTracker.h"
#include "../synchronization/TimelineCounter.h"
#include "vulkan/VulkanQueue.h"

namespace rhi {

template<typename Api>
class QueueImpl : public renderium::Queue::Impl {
public:
    using Queue = Api::Queue;

    using QueueResult = renderium::Result<std::shared_ptr<QueueImpl>, renderium::RequestError>;
    static QueueResult create(std::shared_ptr<DeviceState<Api>> deviceState);

    void submit(const std::vector<std::reference_wrapper<const renderium::CommandBuffer>>& commandBuffers) override;
    void trackBuffers(const std::vector<resource::ResourceId>& ids);
    void trackTextures(const std::vector<resource::ResourceId>& ids);
    void trackRenderPipelines(const std::vector<resource::ResourceId>& ids);
    void addRenderPipelineDependencies(const CommandBufferImpl<Api>& commandBuffer);
private:
    explicit QueueImpl(Queue queue, std::shared_ptr<DeviceState<Api>> deviceState)
        : queue(std::move(queue)), deviceState(std::move(deviceState)) {}
    Queue queue;
    std::shared_ptr<DeviceState<Api>> deviceState;

    void incrementTimeline();
    synchronization::TimelineCounter submitTimeline;
    uint32_t devicePoll();
    synchronization::TimelineCounter completedTimeline;

    resource::ResourceTracker bufferTracker;
    resource::ResourceTracker textureTracker;
    resource::ResourceTracker renderPipelineTracker;

    std::queue<CommandBufferImpl<Api>> commands;
    friend class DeviceImpl<Api>;
    friend class SurfaceImpl<Api>;
};

}