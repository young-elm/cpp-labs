#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 需求1-基本控制指令：初始化与查询、M/L/R 与批量执行。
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
    const std::unique_ptr<Executor> executor(Executor::NewExecutor());
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    ExpectPose(executor->Query(), 0, 0, 'N');
}

TEST(ExecutorTest, should_return_initial_pose)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({7, -3, 'W'});
    ExpectPose(executor->Query(), 7, -3, 'W');
}

TEST(ExecutorTest, should_move_north)
{
    const std::unique_ptr<Executor> executor = MakeExecutor();
    executor->Execute("M");
    ExpectPose(executor->Query(), 0, 1, 'N');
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
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    executor->Execute("L");
    ExpectPose(executor->Query(), 0, 0, 'N');
}

TEST(ExecutorTest, should_turn_right_from_north)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'N'});
    executor->Execute("R");
    ExpectPose(executor->Query(), 0, 0, 'E');
}

TEST(ExecutorTest, should_turn_around_after_four_left_turns)
{
    ExpectPose(RunCommands({2, 3, 'N'}, "LLLL"), 2, 3, 'N');
}

TEST(ExecutorTest, should_execute_batch)
{
    const std::unique_ptr<Executor> executor = MakeExecutor();
    executor->Execute("MLMMRM");
    ExpectPose(executor->Query(), -2, 2, 'N');
}

TEST(ExecutorTest, should_execute_long_batch)
{
    // 每个方向各前进一格再左转，四轮之后回到原点与初始朝向。
    ExpectPose(RunCommands({0, 0, 'N'}, "MLMLMLML"), 0, 0, 'N');
}

TEST(ExecutorTest, should_ignore_unknown_commands)
{
    const std::unique_ptr<Executor> executor = MakeExecutor();
    executor->Execute("MXQL-mr");
    ExpectPose(executor->Query(), 0, 1, 'W');
}

TEST(ExecutorTest, should_keep_pose_for_empty_commands)
{
    ExpectPose(RunCommands({0, 0, 'N'}, ""), 0, 0, 'N');
}

TEST(ExecutorTest, should_not_share_state_between_executors)
{
    const std::unique_ptr<Executor> first = MakeExecutor();
    const std::unique_ptr<Executor> second = MakeExecutor();
    first->Execute("MMM");
    ExpectPose(first->Query(), 0, 3, 'N');
    ExpectPose(second->Query(), 0, 0, 'N');
}

} // namespace adas
