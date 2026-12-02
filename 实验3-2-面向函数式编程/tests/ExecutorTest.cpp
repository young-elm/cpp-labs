#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 改造为函数对象之后的基础行为回归。
namespace adas {
namespace {

std::unique_ptr<Executor> MakeExecutor(const Pose& pose = {0, 0, 'N'})
{
    return std::unique_ptr<Executor>(Executor::NewExecutor(pose));
}

Pose RunCommands(const Pose& start, const std::string& commands)
{
    const std::unique_ptr<Executor> executor = MakeExecutor(start);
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

TEST(ExecutorTest, should_return_default_pose)
{
    const std::unique_ptr<Executor> executor = MakeExecutor();
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    ExpectPose(executor->Query(), 0, 0, 'N');
}

TEST(ExecutorTest, should_move_in_every_heading)
{
    ExpectPose(RunCommands({0, 0, 'N'}, "M"), 0, 1, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "M"), 1, 0, 'E');
    ExpectPose(RunCommands({0, 0, 'S'}, "M"), 0, -1, 'S');
    ExpectPose(RunCommands({0, 0, 'W'}, "M"), -1, 0, 'W');
}

TEST(ExecutorTest, should_turn_left_and_right)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "L"), 0, 0, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "R"), 0, 0, 'S');
}

TEST(ExecutorTest, should_execute_batch)
{
    ExpectPose(RunCommands({0, 0, 'N'}, "MLMMRM"), -2, 2, 'N');
}

TEST(ExecutorTest, should_ignore_unknown_commands)
{
    ExpectPose(RunCommands({0, 0, 'N'}, "MXQL-mr"), 0, 1, 'W');
}

TEST(ExecutorTest, should_execute_fast)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "FM"), 2, 0, 'E');
    ExpectPose(RunCommands({0, 0, 'E'}, "FL"), 1, 0, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "FFM"), 1, 0, 'E');
}

} // namespace adas
