#include "Command.hpp"

namespace adas {
namespace {

// 需求2：加速时一次前进两格；需求3：倒车时前进即后退。
void MoveSteps(PoseHandler& poseHandler, std::int32_t steps) noexcept
{
    for (std::int32_t step = 0; step < steps; ++step) {
        poseHandler.Move();
    }
}

void Turn(PoseHandler& poseHandler, bool left) noexcept
{
    if (poseHandler.IsFast()) {
        poseHandler.Move();
    }
    if (left) {
        poseHandler.TurnLeft();
    } else {
        poseHandler.TurnRight();
    }
}

} // namespace

void MoveCommand::operator()(PoseHandler& poseHandler) const noexcept
{
    MoveSteps(poseHandler, poseHandler.IsFast() ? 2 : 1);
}

void TurnLeftCommand::operator()(PoseHandler& poseHandler) const noexcept { Turn(poseHandler, true); }

void TurnRightCommand::operator()(PoseHandler& poseHandler) const noexcept { Turn(poseHandler, false); }

void FastCommand::operator()(PoseHandler& poseHandler) const noexcept { poseHandler.Fast(); }

void ReverseCommand::operator()(PoseHandler& poseHandler) const noexcept { poseHandler.Reverse(); }

} // namespace adas
