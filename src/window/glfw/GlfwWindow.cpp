//
// Created by Nemesis Verstraete on 17/08/2026.
//

#define GLFW_INCLUDE_VULKAN
#include "GlfwWindow.h"

#include "Window.h"
#include "../../implementation/AdapterImpl.h"
#include "../../implementation/Error.h"
#include "../../implementation/vulkan/VulkanInstance.h"
#include "../../implementation/WindowImpl.h"


namespace rhi {

using InternalVulkanSurfaceResult = TemplateInternalSurfaceResult<VulkanApi, window::GlfwApi>;

template<>
TemplateInternalSurfaceResult<VulkanApi, window::GlfwApi> createSurface<VulkanApi, window::GlfwApi>(
    const VulkanApi::Instance& instance,
    void* windowHandle) {
    const auto window = static_cast<GLFWwindow*>(windowHandle);
    VulkanApi::InternalSurface surface_ = VK_NULL_HANDLE;
    if (glfwCreateWindowSurface(*instance.getHandle(), window, nullptr, &surface_) != VK_SUCCESS) {
        return InternalVulkanSurfaceResult::err(window::glfw::GlfwError::FailedToCreateVulkanSurface);
    }
    return InternalVulkanSurfaceResult::ok(surface_);
}

namespace window::glfw {

GlfwWindow::WindowResult GlfwWindow::create(const renderium::WindowDescriptor& descriptor) {
    if (descriptor.backend != renderium::WindowBackend::Glfw)
        return WindowResult::err(GlfwError::WindowDescriptorBackendMismatch);
    if (!glfwInit()) return WindowResult::err(GlfwError::FailedToInit);

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    GLFWwindow* window = glfwCreateWindow(static_cast<int>(descriptor.width), static_cast<int>(descriptor.height),
        descriptor.title.c_str(), nullptr, nullptr);
    if (!window) return WindowResult::err(GlfwError::FailedToCreateWindow);

    return WindowResult::ok(GlfwWindow(window));
}

std::pair<uint32_t, uint32_t> GlfwWindow::getDimensions() const {
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)};
}

}
}