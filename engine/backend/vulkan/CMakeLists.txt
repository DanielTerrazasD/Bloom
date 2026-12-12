set (src
    src/vulkan_allocator.cpp
    src/vulkan_backend.cpp
    src/vulkan_device.cpp
    src/vulkan_instance.cpp
    src/vulkan_surface.cpp
)

set (inc
    include/bloom/backend/vulkan/vulkan_common.h
    include/bloom/backend/vulkan/vulkan_backend.h
    include/bloom/backend/vulkan/vulkan_device.h
    include/bloom/backend/vulkan/vulkan_handle_pool.h
    include/bloom/backend/vulkan/vulkan_instance.h
    include/bloom/backend/vulkan/vulkan_surface.h
    include/bloom/backend/vulkan/vulkan_swapchain.h
)

# Find the Vulkan SDK package
find_package(Vulkan REQUIRED)

# Set the target name
set(TARGET bloom_backend_vulkan)

# Create the library and set up an alias bloom::<folder> for it
add_library(${TARGET} STATIC ${src} ${inc})
add_library(bloom::backend::vulkan ALIAS ${TARGET})

# Set include directories
target_include_directories(${TARGET}
    PUBLIC  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Link dependencies
target_link_libraries(${TARGET}
    PRIVATE Vulkan::Vulkan
    PRIVATE GPUOpen::VulkanMemoryAllocator
    PRIVATE glfw
    PUBLIC bloom::rhi
    PUBLIC bloom::core
)