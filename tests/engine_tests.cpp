#include <gtest/gtest.h>

#include <bloom/core/core_types.h>

TEST(Core, Version)
{
    EXPECT_STREQ(BLOOM_PROJECT_VERSION, bloom::core::version());
}