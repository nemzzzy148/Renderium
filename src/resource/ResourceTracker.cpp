//
// Created by Nemesis Verstraete on 13/11/2026.
//

#include "ResourceTracker.h"

#include <algorithm>

namespace rhi {
class IRenderPipeline;
class IBuffer;
class ITexture;
}

namespace resource {

void ResourceTracker::addDependencies(const std::vector<ResourceId> &ids, const uint32_t timelineIndex) {
    if (timelineIndex < timeline) return;
    if (timelineIndex != timeline) insertFrame(timelineIndex);

    auto& front = *dependencies.front().second;
    front.insert(front.end(), ids.begin(), ids.end());
}

void ResourceTracker::reserveAt(const uint32_t timelineIndex, const uint32_t size) {
    if (timelineIndex < timeline) return;
    if (timelineIndex != timeline) insertFrame(timelineIndex);
    dependencies.front().second->reserve(size);
}

void ResourceTracker::addDependency(const ResourceId &id, const uint32_t timelineIndex) {
    if (timelineIndex < timeline) return;
    if (timelineIndex != timeline) insertFrame(timelineIndex);
    dependencies.front().second->push_back(id);
}

void ResourceTracker::insertFrame(uint32_t timelineIndex) {
    dependencies.emplace_front(timelineIndex, std::make_unique<std::vector<ResourceId>>());
    timeline = timelineIndex;
}

template<typename T>
void ResourceTracker::removeDependencies(ResourceManager<T> &resourceManager, const uint32_t currentTimelineIndex) {
}

template void ResourceTracker::removeDependencies<rhi::IRenderPipeline>(
    ResourceManager<rhi::IRenderPipeline>&, const uint32_t);
template void ResourceTracker::removeDependencies<rhi::IBuffer>(
    ResourceManager<rhi::IBuffer>&, const uint32_t);
template void ResourceTracker::removeDependencies<rhi::ITexture>(
    ResourceManager<rhi::ITexture>&, const uint32_t);

}