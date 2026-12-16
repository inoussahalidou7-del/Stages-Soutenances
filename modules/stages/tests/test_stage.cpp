#include <gtest/gtest.h>
#include "uincampus/stages/stage.hpp"

// TEST(SuiteName, TestName)
TEST(TestStage, CreationValide) {
    EXPECT_NO_THROW(uin::stages::Stage(1, 1, uin::stages::EtatStage::Propose, "2024-06-01", "2024-08-31"));
}

TEST(TestStage, DatesInverseesDoiventPlanter) {
    EXPECT_THROW(uin::stages::Stage(2, 1, uin::stages::EtatStage::Propose, "2024-12-01", "2024-01-01"), std::invalid_argument);
}