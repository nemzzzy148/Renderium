//
// Created by Nemesis Verstraete on 13/11/2026.
//

#include "Queue.h"

#include <vector>

#include "CommandBuffer.h"

namespace renderium {

void Queue::submit(const std::vector<std::reference_wrapper<const CommandBuffer>>& commandBuffers) const {
    for (const auto& commandBuffer : commandBuffers) {
        if (!commandBuffer.get().impl) return;
    }
    impl->submit(commandBuffers);
}

void Queue::submit(const CommandBuffer &commandBuffer) const {
    if (!commandBuffer.impl) return;
    impl->submit({commandBuffer});
}

}
