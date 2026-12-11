
#include <cassert>
#include <functional>
#include <iomanip>
#include <iostream>

#include <Renderium.h>

#include "Engine.h"

void printUInt8Vector(const std::vector<uint8_t>& text) {
    for (const uint8_t byte : text) {
        if (std::isprint(byte)) {
            std::cout << static_cast<char>(byte);
        } else {
            if (byte == '\n') {
                std::cout << std::endl;
            }
        }
    }
    std::cout << std::dec << std::endl;
}

#define DEBUG false


using namespace renderium;

int main() {
    int frameCount = 0;
    const Engine::LoopFunction loop = [&] (Engine& engine) {
        if constexpr (DEBUG) std::printf("Frame: %i\n", frameCount++);
        const auto [surfaceTexture] = engine.getSurface().getCurrentTexture();
        const auto surfaceView = surfaceTexture.createView(TextureViewDescriptor{});
        if constexpr (DEBUG)  std::printf("Received surface tex successful!\n");

        RenderPassColorAttachment colorAttachment{
            .textureView = surfaceView,
            .clearValue = Color::Black,
            .loadOp = LoadOp::Clear,
            .storeOp = StoreOp::Store
        };

        // command encoder
        engine.getDevice().pushErrorScope(ErrorFilter::Internal);
        const auto commandEncoder = engine.getDevice().createCommandEncoder();
        if (auto error = engine.getDevice().popErrorScope().get()) {
            std::printf("%s\n",error.value().message.c_str());
        }

        if constexpr (DEBUG) std::printf("Command encoder created successfully!\n");

        // render pass
        const auto renderPass = commandEncoder.beginRenderPass({
            .colorAttachments = {colorAttachment}
        });

        renderPass.setPipeline(engine.getRenderPipeline());

        renderPass.draw(3);

        renderPass.end();

        if constexpr (DEBUG) std::printf("Render pass ended.\n");

        const auto commandBuffer = commandEncoder.finish();

        if constexpr (DEBUG) std::printf("Command buffer successfully packed!\n");

        engine.getDevice().queue().submit(commandBuffer);

        if constexpr (DEBUG) std::printf("Command buffer submitted for translation and execution.\n");

        engine.getSurface().present();

        if constexpr (DEBUG) std::printf("Presentation successful!");
    };


    auto engineResult = Engine::create();
    assert(engineResult.isOk());
    auto engine = engineResult.unwrap();
    std::printf("Engine creation successful!\n");
    engine->setLoopFunction(loop); // will crash when set
    std::printf("Loop func set.\n");
    engine->startLoop();

    return 0;
}