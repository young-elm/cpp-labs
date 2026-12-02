#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 表驱动用例：三种车型 x 四种状态（普通 / B / F / B+F）x 三条指令（M / L / R）。
// 全部从 (0,0,'E') 出发，便于人工核算。
namespace adas {
namespace {

struct PoseCase {
    VehicleType type;
    const char* name;
    const char* commands;
    std::int32_t x;
    std::int32_t y;
    char heading;
};

std::unique_ptr<Executor> MakeExecutor(VehicleType type)
{
    return std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}, type));
}

const PoseCase kCases[] = {
    // 普通汽车
    {VehicleType::Normal, "normal/M", "M", 1, 0, 'E'},
    {VehicleType::Normal, "normal/BM", "BM", -1, 0, 'E'},
    {VehicleType::Normal, "normal/FM", "FM", 2, 0, 'E'},
    {VehicleType::Normal, "normal/BFM", "BFM", -2, 0, 'E'},
    {VehicleType::Normal, "normal/L", "L", 0, 0, 'N'},
    {VehicleType::Normal, "normal/BL", "BL", 0, 0, 'S'},
    {VehicleType::Normal, "normal/FL", "FL", 1, 0, 'N'},
    {VehicleType::Normal, "normal/BFL", "BFL", -1, 0, 'S'},
    {VehicleType::Normal, "normal/R", "R", 0, 0, 'S'},
    {VehicleType::Normal, "normal/BR", "BR", 0, 0, 'N'},
    {VehicleType::Normal, "normal/FR", "FR", 1, 0, 'S'},
    {VehicleType::Normal, "normal/BFR", "BFR", -1, 0, 'N'},

    // 跑车：每步两格，转向后滑行一格
    {VehicleType::Sport, "sport/M", "M", 2, 0, 'E'},
    {VehicleType::Sport, "sport/BM", "BM", -2, 0, 'E'},
    {VehicleType::Sport, "sport/FM", "FM", 4, 0, 'E'},
    {VehicleType::Sport, "sport/BFM", "BFM", -4, 0, 'E'},
    {VehicleType::Sport, "sport/L", "L", 0, 1, 'N'},
    {VehicleType::Sport, "sport/BL", "BL", 0, 1, 'S'},
    {VehicleType::Sport, "sport/FL", "FL", 1, 1, 'N'},
    {VehicleType::Sport, "sport/BFL", "BFL", -1, 1, 'S'},
    {VehicleType::Sport, "sport/R", "R", 0, -1, 'S'},
    {VehicleType::Sport, "sport/BR", "BR", 0, -1, 'N'},
    {VehicleType::Sport, "sport/FR", "FR", 1, -1, 'S'},
    {VehicleType::Sport, "sport/BFR", "BFR", -1, -1, 'N'},

    // 公交车：每步一格，转向要先直行
    {VehicleType::Bus, "bus/M", "M", 1, 0, 'E'},
    {VehicleType::Bus, "bus/BM", "BM", -1, 0, 'E'},
    {VehicleType::Bus, "bus/FM", "FM", 2, 0, 'E'},
    {VehicleType::Bus, "bus/BFM", "BFM", -2, 0, 'E'},
    {VehicleType::Bus, "bus/L", "L", 1, 0, 'N'},
    {VehicleType::Bus, "bus/BL", "BL", -1, 0, 'S'},
    {VehicleType::Bus, "bus/FL", "FL", 2, 0, 'N'},
    {VehicleType::Bus, "bus/BFL", "BFL", -2, 0, 'S'},
    {VehicleType::Bus, "bus/R", "R", 1, 0, 'S'},
    {VehicleType::Bus, "bus/BR", "BR", -1, 0, 'N'},
    {VehicleType::Bus, "bus/FR", "FR", 2, 0, 'S'},
    {VehicleType::Bus, "bus/BFR", "BFR", -2, 0, 'N'},
};

} // namespace

TEST(VehicleMatrixTest, should_match_expected_pose_for_every_state_and_vehicle)
{
    for (const PoseCase& item : kCases) {
        const std::unique_ptr<Executor> executor = MakeExecutor(item.type);
        ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
        executor->Execute(item.commands);
        const Pose actual = executor->Query();
        EXPECT_EQ(actual.x, item.x) << item.name;
        EXPECT_EQ(actual.y, item.y) << item.name;
        EXPECT_EQ(actual.heading, item.heading) << item.name;
    }
}

TEST(VehicleMatrixTest, should_be_independent_between_instances)
{
    const std::unique_ptr<Executor> sport = MakeExecutor(VehicleType::Sport);
    const std::unique_ptr<Executor> bus = MakeExecutor(VehicleType::Bus);
    sport->Execute("FM");
    bus->Execute("FM");
    EXPECT_EQ(sport->Query().x, 4);
    EXPECT_EQ(bus->Query().x, 2);
}

} // namespace adas
