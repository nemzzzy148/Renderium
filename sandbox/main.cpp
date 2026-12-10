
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



using namespace renderium;

int main() {
    int frameCount = 0;
    const Engine::LoopFunction loop = [&] (Engine& engine) {
        // std::printf("Frame: %i\n", frameCount++);
        const auto [surfaceTexture] = engine.getSurface().getCurrentTexture();
        const auto surfaceView = surfaceTexture.createView(TextureViewDescriptor{});
        // std::printf("Received surface tex successful!\n");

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
            // std::printf("%s\n",error.value().message.c_str());
        }

        // std::printf("Command encoder created successfully!\n");

        // render pass
        const auto renderPass = commandEncoder.beginRenderPass({
            .colorAttachments = {colorAttachment}
        });

        renderPass.setPipeline(engine.getRenderPipeline());

        renderPass.draw(3);

        renderPass.end();

        // std::printf("Render pass ended.\n");

        const auto commandBuffer = commandEncoder.finish();

        // std::printf("Command buffer successfully packed!\n");

        engine.getDevice().queue().submit(commandBuffer);

        // std::printf("Command buffer submitted for translation and execution.\n");

        engine.getSurface().present();

        // std::printf("Presentation successful!");
    };


    auto engineResult = Engine::create();
    assert(engineResult.isOk());
    auto engine = engineResult.unwrap();
    std::printf("Engine creation successful!\n");
    engine->setLoopFunction(loop); // will crash when set
    engine->startLoop();

    return 0;
}