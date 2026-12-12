add_executable(bloom_triangle triangle.cpp)

target_link_libraries(bloom_triangle
    PRIVATE bloom::backend::vulkan
    PRIVATE bloom::platform
)
