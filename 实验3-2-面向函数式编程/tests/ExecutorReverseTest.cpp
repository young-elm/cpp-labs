#include "Executor.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <string>

// 需求3-支持倒车功能：B 切换倒车状态；倒车时 M 后退、L/R 转向方向相反，可与 F 组合。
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

TEST(ExecutorReverseTest, should_reverse_without_changing_heading)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BM");
    ExpectPose(executor->Query(), -1, 0, 'E');
}

TEST(ExecutorReverseTest, should_reverse_left_turn)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BL");
    ExpectPose(executor->Query(), 0, 0, 'S');
}

TEST(ExecutorReverseTest, should_reverse_right_turn)
{
    ExpectPose(RunCommands({0, 0, 'E'}, "BR"), 0, 0, 'N');
}

TEST(ExecutorReverseTest, should_combine_reverse_and_fast)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BFM");
    ExpectPose(executor->Query(), -2, 0, 'E');
}

TEST(ExecutorReverseTest, should_cancel_reverse_state)
{
    const std::unique_ptr<Executor> executor = MakeExecutor({0, 0, 'E'});
    ASSERT_NE(executor, nullptr) << "Executor::NewExecutor 不应返回空指针。";
    executor->Execute("BBM");
    ExpectPose(executor->Query(), 1, 0, 'E');
}

TEST(ExecutorReverseTest, should_back_and_move_before_fast_turn)
{
    // 倒车 + 加速：转向时先倒车一格，再按倒车规则转向。
    ExpectPose(RunCommands({0, 0, 'E'}, "BFL"), -1, 0, 'S');
    ExpectPose(RunCommands({0, 0, 'E'}, "BFR"), -1, 0, 'N');
}

TEST(ExecutorReverseTest, should_back_in_every_heading)
{
    ExpectPose(RunCommands({0, 0, 'N'}, "BM"), 0, -1, 'N');
    ExpectPose(RunCommands({0, 0, 'S'}, "BM"), 0, 1, 'S');
    ExpectPose(RunCommands({0, 0, 'W'}, "BM"), 1, 0, 'W');
}

TEST(ExecutorReverseTest, should_cancel_fast_and_reverse_independently)
{
    // B F M：倒车 + 加速，后退两格；再 F 取消加速、B 取消倒车，回到普通状态。
    ExpectPose(RunCommands({0, 0, 'E'}, "BFMFB"), -2, 0, 'E');
}

TEST(ExecutorReverseTest, should_execute_batch_in_reverse)
{
    // E 倒车一格 -> (-1,0)，倒车右转（即左转到 N）... 见下一行注释的完整推演。
    // B: 倒车开；M: 后退一格 -> (-1,0)；L: 倒车状态右转 -> S；
    // B: 倒车关；F: 加速开；M: 朝 S 前进两格 -> (-1,-2)。
    ExpectPose(RunCommands({0, 0, 'E'}, "BMLBFM"), -1, -2, 'S');
}

} // namespace adas
