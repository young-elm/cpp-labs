#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 重构前后的基础行为回归：M/L/R、初始化与查询、批量执行。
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

struct MoveCase {
    char heading;
    std::int32_t x;
    std::int32_t y;
};

} // namespace

TEST(ExecutorTest, should_return_default_pose)
{
    const std::unique_ptr<Executor> executor = MakeExecutor();
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    ExpectPose(executor->Query(), 0, 0, 'N');
}

TEST(ExecutorTest, should_move_in_every_heading)
{
    const MoveCase cases[] = {
        {'N', 0, 1},
        {'E', 1, 0},
        {'S', 0, -1},
        {'W', -1, 0},
    };
    for (const MoveCase& item : cases) {
        ExpectPose(RunCommands({0, 0, item.heading}, "M"), item.x, item.y, item.heading);
    }
}

TEST(ExecutorTest, should_turn_left_from_east)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "L"), 0, 0, 'N');
}

TEST(ExecutorTest, should_turn_right_from_east)
{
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

TEST(ExecutorTest, should_keep_pose_for_empty_commands)
{
    ExpectPose(RunCommands({5, 5, 'S'}, ""), 5, 5, 'S');
}

} // namespace adas
