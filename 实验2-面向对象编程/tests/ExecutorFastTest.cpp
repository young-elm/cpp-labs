#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 需求2-支持加速功能：F 切换加速状态；加速时 M 走两格、转向先前进一格。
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

TEST(ExecutorFastTest, should_move_two_steps_when_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FM");
    ExpectPose(executor->Query(), 2, 0, 'E');
}

TEST(ExecutorFastTest, should_move_before_fast_left_turn)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FL");
    ExpectPose(executor->Query(), 1, 0, 'N');
}

TEST(ExecutorFastTest, should_move_before_fast_right_turn)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "FR"), 1, 0, 'S');
}

TEST(ExecutorFastTest, should_cancel_fast_state)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FFM");
    ExpectPose(executor->Query(), 1, 0, 'E');
}

TEST(ExecutorFastTest, should_keep_fast_state_across_moves)
{
    // 加速状态只由 F 取反，连续的 M 都应走两格。
    ExpectPose(RunCommands({0, 0, 'E'}, "FMM"), 4, 0, 'E');
}

TEST(ExecutorFastTest, should_turn_fast_in_every_heading)
{
    // 从 E 出发：F 后每个转向都先走一格。
    ExpectPose(RunCommands({0, 0, 'E'}, "FL"), 1, 0, 'N');
    ExpectPose(RunCommands({0, 0, 'E'}, "FLL"), 1, 1, 'W');
    ExpectPose(RunCommands({0, 0, 'E'}, "FLR"), 1, 1, 'E');
}

TEST(ExecutorFastTest, should_not_move_on_fast_turn_when_state_toggled_off)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "FFL"), 0, 0, 'N');
}

TEST(ExecutorFastTest, should_execute_batch_with_fast_state)
{
    // F M L M：前进两格到 (2,0)；加速转向先走一格到 (3,0) 再转 N；再前进两格到 (3,2)。
    ExpectPose(RunCommands({0, 0, 'E'}, "FMLM"), 3, 2, 'N');
}

} // namespace adas
