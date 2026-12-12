//
// Created by Nemesis Verstraete on 13/11/2026.
//

#pragma once
#include <map>
#include <unordered_map>
#include <vector>
#include "ResourceManager.h"


namespace resource {
struct ResourceId;
template<typename T>
class ResourceManager;

class ResourceTracker {
public:
    void addDependencies(const std::vector<ResourceId>& ids, uint32_t timelineIndex);
    void reserveAt(uint32_t timelineIndex, uint32_t size);
    void addDependency(const ResourceId& id, uint32_t timelineIndex);

    template<typename T>
    void removeDependencies(ResourceManager<T>& resourceManager, uint32_t currentTimelineIndex);
private:
    uint32_t timeline = 0;
    using TimelineFrame = std::unique_ptr<std::vector<ResourceId>>;
    void insertFrame(uint32_t timelineIndex);
    std::deque<std::pair<uint32_t, TimelineFrame>> dependencies;
};

}
