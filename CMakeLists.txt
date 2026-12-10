cmake_minimum_required(VERSION 4.2)
project(Renderium)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(FindSlang)

find_package(Vulkan REQUIRED)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw
        GIT_TAG 3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

add_library(Renderium SHARED
        src/Instance.cpp
        src/Surface.cpp
        src/implementation/vulkan/VulkanInstance.cpp
        src/implementation/vulkan/VulkanSurface.cpp
        src/implementation/vulkan/VulkanPipeline.cpp
        src/implementation/vulkan/VulkanDevice.cpp
        include/Window.h
        src/implementation/WindowImpl.h
        src/window/glfw/GlfwWindow.cpp
        src/window/glfw/GlfwWindow.h
        src/Window.cpp
        src/implementation/Error.h
        src/implementation/DeviceImpl.h
        src/utils/BitwiseOperations.h
        src/Device.cpp
        src/implementation/vulkan/VulkanQueue.cpp
        src/implementation/vulkan/VulkanQueue.h
        src/implementation/QueueImpl.h
        include/Renderium.h
        include/ComputeRenderium.h
        src/implementation/PipelineImpl.h
        src/implementation/ShaderCompilerImpl.h
        src/shader/slang/SlangCompiler.cpp
        src/shader/slang/SlangCompiler.h
        src/implementation/vulkan/VulkanConversion.cpp
        src/implementation/vulkan/VulkanConversion.h
        include/Adapter.h
        src/implementation/AdapterImpl.h
        src/implementation/vulkan/VulkanAdapter.cpp
        src/implementation/vulkan/VulkanAdapter.h
        src/Adapter.cpp
        src/implementation/TextureImpl.h
        src/implementation/vulkan/VulkanTexture.cpp
        src/implementation/vulkan/VulkanTexture.h
        src/memory/TLSF.cpp
        src/memory/TLSF.h
        src/implementation/BufferImpl.h
        src/implementation/vulkan/VulkanBuffer.cpp
        src/implementation/vulkan/VulkanBuffer.h
        src/utils/Hashes.h
        src/implementation/DeviceImpl.cpp
        src/implementation/DeviceErrorState.h
        src/implementation/DeviceErrorState.cpp
        src/implementation/PipelineImpl.cpp
        src/implementation/BufferImpl.cpp
        src/implementation/TextureImpl.cpp
        src/implementation/ShaderCompilerImpl.cpp
        src/implementation/SurfaceImpl.cpp
        include/CommandEncoder.h
        src/implementation/CommandEncoderImpl.h
        include/Pass.h
        src/implementation/PassImpl.h
        src/implementation/vulkan/VulkanPass.cpp
        src/implementation/vulkan/VulkanPass.h
        src/resource/ResourceManager.cpp
        src/resource/ResourceManager.h
        src/implementation/ITexture.h
        src/implementation/IBuffer.h
        src/implementation/IPipeline.h
        src/Texture.cpp
        src/Buffer.cpp
        src/Pipeline.cpp
        include/Resource.h
        src/implementation/DeviceState.h
        src/track/UsageTracker.cpp
        src/track/UsageTracker.h
        src/track/ScopeTracker.cpp
        src/track/ScopeTracker.h
        src/implementation/QueueImpl.cpp
        src/implementation/InstanceImpl.cpp
        src/CommandEncoder.cpp
        src/Pass.cpp
        src/synchronization/TimelineCounter.cpp
        src/synchronization/TimelineCounter.h
        src/implementation/CommandBufferImpl.h
        src/implementation/vulkan/VulkanCommandBuffer.cpp
        src/implementation/vulkan/VulkanCommandBuffer.h
        src/implementation/PassImpl.cpp
        src/implementation/CommandEncoderImpl.cpp
        src/Queue.cpp
        src/resource/ResourceTracker.cpp
        src/resource/ResourceTracker.h
        src/implementation/CommandTranslation.cpp
        src/implementation/CommandTranslation.h
        src/implementation/CommandBufferImpl.cpp
        src/implementation/AdapterImpl.cpp
)

target_include_directories( Renderium PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

enable_testing()

target_compile_definitions(Renderium PUBLIC
        VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
        VULKAN_HPP_NO_EXCEPTIONS
        VK_ENABLE_BETA_EXTENSIONS
)
if(WIN32)
    target_compile_definitions(Renderium PRIVATE
            VK_USE_PLATFORM_WIN32_KHR
            WIN32_LEAN_AND_MEAN
            NOMINMAX
    )
endif()


add_subdirectory(sandbox)

target_link_libraries( Renderium
        Vulkan::Vulkan
        glfw
        slang::slang
)

foreach(_file ${SLANG_RUNTIME_FILES})
    add_custom_command(TARGET Renderium POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${_file}"
            "$<TARGET_FILE_DIR:Renderium>")
endforeach()