# -----------------------------------------------------------------------------
# googletest
# -----------------------------------------------------------------------------
if (BUILD_TESTS)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    add_subdirectory(googletest EXCLUDE_FROM_ALL)
endif()

# -----------------------------------------------------------------------------
# VulkanMemoryAllocator
# -----------------------------------------------------------------------------
add_subdirectory(VulkanMemoryAllocator EXCLUDE_FROM_ALL)
