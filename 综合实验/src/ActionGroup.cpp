#include "ActionGroup.hpp"

#include "PoseHandler.hpp"

namespace adas {

void ActionGroup::PushAction(ActionType action) noexcept { actions.push_back(action); }

void ActionGroup::DoOperate(PoseHandler& poseHandler) const noexcept
{
    for (const ActionType action : actions) {
        switch (action) {
        case ActionType::ForwardOneStep: poseHandler.MoveOneStep(PoseHandler::Direction::Forward); break;
        case ActionType::BackwardOneStep: poseHandler.MoveOneStep(PoseHandler::Direction::Backward); break;
        case ActionType::TurnLeft: poseHandler.TurnLeft(); break;
        case ActionType::TurnRight: poseHandler.TurnRight(); break;
        case ActionType::Fast: poseHandler.ToggleFast(); break;
        case ActionType::Reverse: poseHandler.ToggleReverse(); break;
        }
    }
}

} // namespace adas
