#include "Command.hpp"

namespace adas {
namespace {

// 加速状态下每次前进两格；转向则先前进一格再旋转（需求2）。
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

void MoveCommand::DoOperate(PoseHandler& poseHandler) const noexcept
{
    MoveSteps(poseHandler, poseHandler.IsFast() ? 2 : 1);
}

void TurnLeftCommand::DoOperate(PoseHandler& poseHandler) const noexcept { Turn(poseHandler, true); }

void TurnRightCommand::DoOperate(PoseHandler& poseHandler) const noexcept { Turn(poseHandler, false); }

void FastCommand::DoOperate(PoseHandler& poseHandler) const noexcept { poseHandler.Fast(); }

} // namespace adas
