#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 需求4-支持掉头功能：TR 不受 B 影响，F 或 B+F 状态下按加速掉头规则执行。
namespace adas {
namespace {

std::unique_ptr<Executor> MakeExecutor(const Pose& pose = {0, 0, 'N'},
                                       VehicleType type = VehicleType::Normal)
{
    return std::unique_ptr<Executor>(Executor::NewExecutor(pose, type));
}

Pose RunCommands(const Pose& start, const std::string& commands,
                 VehicleType type = VehicleType::Normal)
{
    const std::unique_ptr<Executor> executor = MakeExecutor(start, type);
    executor->Execute(commands);
    return executor->Query();
}

void ExpectPose(const Pose& actual, std::int32_t x, std::int32_t y, char heading)
{
    EXPECT_EQ(actual.x, x);
    EXPECT_EQ(actual.y, y);
    EXPECT_EQ(actual.heading, heading);
}

} // namespace

TEST(ExecutorTurnRoundTest, should_turn_round_normally)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("TR");
    ExpectPose(executor->Query(), 0, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_when_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FTR");
    ExpectPose(executor->Query(), 1, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_while_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BTR");
    ExpectPose(executor->Query(), 0, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_when_fast_and_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BFTR");
    ExpectPose(executor->Query(), 1, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_in_every_heading)
{
    ExpectPose(RunCommands({0, 0, 'N'}, "TR"), -1, 0, 'S');
    ExpectPose(RunCommands({0, 0, 'S'}, "TR"), 1, 0, 'N');
    ExpectPose(RunCommands({0, 0, 'W'}, "TR"), 0, -1, 'E');
}

TEST(ExecutorTurnRoundTest, should_turn_round_for_sport_car)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "TR", VehicleType::Sport), 0, 1, 'W');
    ExpectPose(RunCommands({0, 0, 'E'}, "FTR", VehicleType::Sport), 1, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_for_bus)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "TR", VehicleType::Bus), 0, 1, 'W');
    ExpectPose(RunCommands({0, 0, 'E'}, "FTR", VehicleType::Bus), 1, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_turn_round_twice_to_original_pose)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "TRTR"), 0, 0, 'E');
}

TEST(ExecutorTurnRoundTest, should_handle_turn_round_inside_batch)
{
    // M 到 (1,0)；TR 掉头到 (1,1,'W')；再 M 向西一格 -> (0,1,'W')。
    ExpectPose(RunCommands({0, 0, 'E'}, "MTRM"), 0, 1, 'W');
}

TEST(ExecutorTurnRoundTest, should_ignore_lone_t)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "MT"), 1, 0, 'E');
    ExpectPose(RunCommands({0, 0, 'E'}, "T"), 0, 0, 'E');
}

} // namespace adas
