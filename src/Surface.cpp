//
// Created by Nemesis Verstraete on 17/08/2026.
//

#include "Surface.h"

namespace renderium {

SurfaceCapabilities Surface::getCapabilities(const Device &device) const {
    if (!impl) return {};
    return impl->getCapabilities(device);
}

void Surface::configure(const SurfaceConfiguration &configuration) const {
    if (!impl || !configuration.device) return;
    if (!impl->configure(configuration)) {
        impl->currentTextureState = {
            .size = {.width = configuration.width, .height = configuration.height, .depthOrArrayLayers = 1},
            .mipLevelCount = 1,
            .sampleCount = 1,
            .dimension = TextureDimension::D2,
            .format = configuration.format,
            .usage = configuration.usage,
            .viewFormats = {configuration.format}
        };
    }
}

SurfaceTexture Surface::getCurrentTexture() const {
    if (!impl) return {Texture(nullptr, {})};
    return {Texture(impl->getCurrentTexture(), impl->currentTextureState)};
}

SurfaceConfiguration Surface::getConfiguration() const {
    if (!impl) return {};
    return impl->currentConfiguration;
}

void Surface::present() const {
    if (!impl) return;
    impl->present();
}

}
