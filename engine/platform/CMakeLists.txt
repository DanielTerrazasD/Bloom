set(src
    src/glfw_window.cpp
)

set(inc
    include/bloom/platform/glfw_window.h
    include/bloom/platform/window.h
)

set(TARGET bloom_platform)

add_library(${TARGET} STATIC ${src} ${inc})
add_library(bloom::platform ALIAS ${TARGET})

target_include_directories(${TARGET}
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${TARGET}
    PUBLIC bloom::core
    PRIVATE glfw
)
