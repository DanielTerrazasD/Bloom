
# Set the target name
set(TARGET bloom_rhi)

# Create the library and set up an alias bloom::<folder> for it
add_library(${TARGET} INTERFACE)
add_library(bloom::rhi ALIAS ${TARGET})

# Set include directories
target_include_directories(${TARGET} INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)