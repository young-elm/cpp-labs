#include "ExecutorImpl.hpp"

#include "Command.hpp"

#include <cstdint>
#include <string>

namespace adas {
namespace {

constexpr char kHeadings[] = {'N', 'E', 'S', 'W'};
constexpr int kHeadingCount = sizeof(kHeadings) / sizeof(kHeadings[0]);

int IndexOfHeading(char heading) noexcept
{
    for (int index = 0; index < kHeadingCount; ++index) {
        if (kHeadings[index] == heading) {
            return index;
        }
    }
    return 0;
}

} // namespace

ExecutorImpl::ExecutorImpl(const Pose& initial) noexcept : pose{initial} {}

Pose ExecutorImpl::Query() const noexcept { return pose; }

bool ExecutorImpl::IsFast() const noexcept { return fast; }

void ExecutorImpl::Move() noexcept
{
    // 加速状态下一次前进两格；状态是否会取消由 F 指令（Fast）负责，M 本身不改变状态。
    const std::int32_t steps = fast ? 2 : 1;
    for (std::int32_t step = 0; step < steps; ++step) {
        MoveOneStep(1);
    }
}

void ExecutorImpl::TurnLeft() noexcept { Turn(-1); }

void ExecutorImpl::TurnRight() noexcept { Turn(1); }

void ExecutorImpl::Fast() noexcept { fast = !fast; }

void ExecutorImpl::Turn(std::int32_t direction) noexcept
{
    if (fast) {
        // 需求2：加速状态下转向，先沿当前朝向前进一格再转向。
        MoveOneStep(1);
    }
    const int index = (IndexOfHeading(pose.heading) + direction + kHeadingCount) % kHeadingCount;
    pose.heading = kHeadings[index];
}

void ExecutorImpl::MoveOneStep(std::int32_t sign) noexcept
{
    switch (pose.heading) {
    case 'N': pose.y += sign; break;
    case 'E': pose.x += sign; break;
    case 'S': pose.y -= sign; break;
    case 'W': pose.x -= sign; break;
    default: break;
    }
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    for (const char command : commands) {
        DispatchCommand(command);
    }
}

void ExecutorImpl::DispatchCommand(char command) noexcept
{
    // 命令对象无状态，可安全地复用同一份常量实例。
    static const MoveCommand move;
    static const TurnLeftCommand turnLeft;
    static const TurnRightCommand turnRight;
    static const FastCommand fastCommand;

    switch (command) {
    case 'M': move.DoOperate(*this); break;
    case 'L': turnLeft.DoOperate(*this); break;
    case 'R': turnRight.DoOperate(*this); break;
    case 'F': fastCommand.DoOperate(*this); break;
    default: break;
    }
}

} // namespace adas
