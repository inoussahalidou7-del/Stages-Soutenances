#include <gtest/gtest.h>
#include "uincampus/stages/convention_stage.hpp"

TEST(TestConventionStage, CreationValide) {
    EXPECT_NO_THROW(uin::stages::ConventionStage(1, "ETU-123", 1, 10, 20, "Dev", "2024-06-01", "2024-08-31"));
}

TEST(TestConventionStage, SujetVideDoitPlanter) {
    EXPECT_THROW(uin::stages::ConventionStage(2, "ETU-123", 1, 10, 20, "", "2024-06-01", "2024-08-31"), std::invalid_argument);
}
