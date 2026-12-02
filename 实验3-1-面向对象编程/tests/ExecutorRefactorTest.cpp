#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 实验3-1 重构后的行为回归：结构设计体现在 PoseHandler 与 Command 的实现中，
// 对外的行为必须与实验2 完全一致。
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

TEST(ExecutorRefactorTest, should_move_two_steps_when_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FM");
    ExpectPose(executor->Query(), 2, 0, 'E');
}

TEST(ExecutorRefactorTest, should_move_before_fast_left_turn)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FL");
    ExpectPose(executor->Query(), 1, 0, 'N');
}

TEST(ExecutorRefactorTest, should_cancel_fast_state)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("FFM");
    ExpectPose(executor->Query(), 1, 0, 'E');
}

TEST(ExecutorRefactorTest, should_move_before_fast_right_turn)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "FR"), 1, 0, 'S');
}

TEST(ExecutorRefactorTest, should_keep_fast_state_across_moves)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "FMM"), 4, 0, 'E');
}

TEST(ExecutorRefactorTest, should_execute_batch_with_fast_state)
{
    // 前进两格到 (2,0)；加速转向先走一格到 (3,0) 再转 N；再前进两格到 (3,2)。
    ExpectPose(RunCommands({0, 0, 'E'}, "FMLM"), 3, 2, 'N');
}

TEST(ExecutorRefactorTest, should_behave_the_same_for_two_instances)
{
    const std::unique_ptr<Executor> first = MakeExecutor({0, 0, 'E'});
    const std::unique_ptr<Executor> second = MakeExecutor({0, 0, 'E'});
    first->Execute("FLM");
    second->Execute("FLM");
    ExpectPose(first->Query(), second->Query().x, second->Query().y, second->Query().heading);
    ExpectPose(second->Query(), 1, 2, 'N');
}

} // namespace adas
