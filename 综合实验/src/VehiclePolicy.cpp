#include "VehiclePolicy.hpp"

namespace adas {
namespace {

void PushSteps(ActionGroup& group, std::int32_t steps, bool forward) noexcept
{
    for (std::int32_t step = 0; step < steps; ++step) {
        group.PushAction(forward ? ActionType::ForwardOneStep : ActionType::BackwardOneStep);
    }
}

} // namespace

std::int32_t ForwardSteps(VehicleType type, bool fast) noexcept
{
    switch (type) {
    case VehicleType::Sport: return fast ? 4 : 2; // 跑车每一步都更快
    case VehicleType::Bus: return fast ? 2 : 1;
    case VehicleType::Normal:
    default: return fast ? 2 : 1;
    }
}

TurnPlan MakeTurnPlan(VehicleType type, bool fast) noexcept
{
    // 普通汽车：原地转向；加速时先前进一格再转向。
    // 跑车：转向后仍要滑行一格；加速时“先走一格再转向，再滑行一格”。
    // 公交车：转弯半径大，必须先直行（加速时两格）再转向。
    switch (type) {
    case VehicleType::Sport: return fast ? TurnPlan{1, 1} : TurnPlan{0, 1};
    case VehicleType::Bus: return fast ? TurnPlan{2, 0} : TurnPlan{1, 0};
    case VehicleType::Normal:
    default: return fast ? TurnPlan{1, 0} : TurnPlan{0, 0};
    }
}

ActionGroup PlanMove(VehicleType type, bool fast, bool reverse) noexcept
{
    ActionGroup group;
    PushSteps(group, ForwardSteps(type, fast), !reverse);
    return group;
}

ActionGroup PlanTurn(VehicleType type, bool left, bool fast, bool reverse) noexcept
{
    const TurnPlan plan = MakeTurnPlan(type, fast);
    const bool effectiveLeft = reverse ? !left : left;
    const bool forward = !reverse;

    ActionGroup group;
    PushSteps(group, plan.preSteps, forward);
    group.PushAction(effectiveLeft ? ActionType::TurnLeft : ActionType::TurnRight);
    PushSteps(group, plan.postSteps, forward);
    return group;
}

ActionGroup PlanFast() noexcept
{
    ActionGroup group;
    group.PushAction(ActionType::Fast);
    return group;
}

ActionGroup PlanReverse() noexcept
{
    ActionGroup group;
    group.PushAction(ActionType::Reverse);
    return group;
}

ActionGroup PlanTurnRound(bool fast) noexcept
{
    // 需求4：掉头 = 转弯一格 -> 前进一格 -> 再转弯一格。
    // 不受倒车状态影响（始终向车头方向前进一格）；加速状态下先前进一格。
    ActionGroup group;
    if (fast) {
        group.PushAction(ActionType::ForwardOneStep);
    }
    group.PushAction(ActionType::TurnLeft);
    group.PushAction(ActionType::ForwardOneStep);
    group.PushAction(ActionType::TurnLeft);
    return group;
}

} // namespace adas
