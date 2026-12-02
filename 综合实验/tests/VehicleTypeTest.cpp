#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 综合课件第55页：跑车、公交车扩展。
namespace adas {
namespace {

std::unique_ptr<Executor> MakeExecutor(const Pose& pose, VehicleType type)
{
    return std::unique_ptr<Executor>(Executor::NewExecutor(pose, type));
}

Pose RunCommands(const Pose& start, const std::string& commands, VehicleType type)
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

TEST(VehicleTypeTest, sport_should_move_two_steps)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Sport);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("M");
    ExpectPose(executor->Query(), 2, 0, 'E');
}

TEST(VehicleTypeTest, sport_should_turn_then_move)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Sport);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("L");
    ExpectPose(executor->Query(), 0, 1, 'N');
}

TEST(VehicleTypeTest, bus_should_move_one_step)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Bus);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("M");
    ExpectPose(executor->Query(), 1, 0, 'E');
}

TEST(VehicleTypeTest, bus_should_move_then_turn)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Bus);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("L");
    ExpectPose(executor->Query(), 1, 0, 'N');
}

TEST(VehicleTypeTest, sport_should_move_four_steps_when_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Sport);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FM");
    ExpectPose(executor->Query(), 4, 0, 'E');
}

TEST(VehicleTypeTest, sport_should_turn_then_reverse_when_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Sport);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BL");
    ExpectPose(executor->Query(), 0, 1, 'S');
}

TEST(VehicleTypeTest, sport_should_reverse_turn_reverse_when_fast_and_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Sport);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BFL");
    ExpectPose(executor->Query(), -1, 1, 'S');
}

TEST(VehicleTypeTest, bus_should_move_two_steps_then_turn_when_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Bus);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FL");
    ExpectPose(executor->Query(), 2, 0, 'N');
}

TEST(VehicleTypeTest, bus_should_reverse_then_turn_when_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Bus);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BL");
    ExpectPose(executor->Query(), -1, 0, 'S');
}

TEST(VehicleTypeTest, bus_should_reverse_two_steps_then_turn_when_fast_and_backing)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Bus);
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BFL");
    ExpectPose(executor->Query(), -2, 0, 'S');
}

TEST(VehicleTypeTest, unknown_vehicle_type_value_should_behave_as_normal)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'}, VehicleType::Normal);
    executor->Execute("M");
    ExpectPose(executor->Query(), 1, 0, 'E');
}

TEST(VehicleTypeTest, should_keep_vehicle_traits_in_long_batch)
{
    // MLM：普通车 (1,1,'N')；跑车走两格、转向后滑行一格 (2,3,'N')；公交先直行再转弯 (2,1,'N')。
    ExpectPose(RunCommands({0, 0, 'E'}, "MLM", VehicleType::Normal), 1, 1, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "MLM", VehicleType::Sport), 2, 3, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "MLM", VehicleType::Bus), 2, 1, 'N');
}

} // namespace adas
