set(src
    src/core_types.cpp
)

set(inc
    include/bloom/core/core_types.h
)

# Set the target name
set(TARGET bloom_core)

# Create the library and set up an alias bloom::<folder> for it
add_library(${TARGET} STATIC ${src} ${inc})
add_library(bloom::core ALIAS ${TARGET})

# Set include directories
target_include_directories(${TARGET}
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)