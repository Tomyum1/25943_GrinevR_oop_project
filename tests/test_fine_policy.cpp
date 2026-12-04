#include <gtest/gtest.h>

#include "fine_policy.h"
#include "skis.h"

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<FinePolicy>);
static_assert(std::has_virtual_destructor_v<FinePolicy>);

class FinePolicyTest : public testing::Test {
protected:
    Skis skis{"SKI-001", "Skis", 800.0, 170};
    RentalContract contract{1, "CL-1", "SKI-001", Date(1, 12, 2026), 7, 4480.0};
};

TEST_F(FinePolicyTest, LateFineIsZeroInTime) {
    const LateFinePolicy policy;

    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(8, 12, 2026), Damage::None), 0.0);
    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(3, 12, 2026), Damage::Major), 0.0);
}

TEST_F(FinePolicyTest, LateFineForEachDay) {
    const LateFinePolicy policy;

    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(10, 12, 2026), Damage::None), 2400.0);
}

TEST_F(FinePolicyTest, LongDelayAddsFixedFine) {
    const LateFinePolicy policy(1.0, 5, 500.0);

    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(13, 12, 2026), Damage::None), 4000.0);
    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(14, 12, 2026), Damage::None), 5300.0);
}

TEST_F(FinePolicyTest, DamageFineDependsOnLevel) {
    const DamageFinePolicy policy;

    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(8, 12, 2026), Damage::None), 0.0);
    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(8, 12, 2026), Damage::Minor), 2400.0);
    EXPECT_DOUBLE_EQ(policy.calculate(contract, skis, Date(8, 12, 2026), Damage::Major), 16000.0);
}

TEST_F(FinePolicyTest, WrongParametersAreRejected) {
    EXPECT_THROW(LateFinePolicy(-1.0), std::invalid_argument);
    EXPECT_THROW(DamageFinePolicy(5, 2), std::invalid_argument);
}

TEST_F(FinePolicyTest, PoliciesWorkThroughBasePointer) {
    std::vector<std::unique_ptr<FinePolicy>> policies;
    policies.push_back(std::make_unique<LateFinePolicy>());
    policies.push_back(std::make_unique<DamageFinePolicy>());

    double total = 0.0;
    for (const auto& policy : policies) {
        total += policy->calculate(contract, skis, Date(10, 12, 2026), Damage::Minor);
    }
    EXPECT_DOUBLE_EQ(total, 2400.0 + 2400.0);
    EXPECT_EQ(policies[0]->getName(), "late return");
    EXPECT_EQ(policies[1]->getName(), "damage");
}
