#pragma once

#include "ActionGroup.hpp"
#include "Executor.hpp"

#include <cstdint>

namespace adas {

// 转向编排：前进（倒车时后退）preSteps 格 -> 原地旋转 -> 前进（倒车时后退）postSteps 格。
struct TurnPlan final {
    std::int32_t preSteps;
    std::int32_t postSteps;
};

// 每条指令都被翻译成一个动作组，车型差异只体现在这张“策略表”里。
std::int32_t ForwardSteps(VehicleType type, bool fast) noexcept;
TurnPlan MakeTurnPlan(VehicleType type, bool fast) noexcept;

ActionGroup PlanMove(VehicleType type, bool fast, bool reverse) noexcept;
ActionGroup PlanTurn(VehicleType type, bool left, bool fast, bool reverse) noexcept;
ActionGroup PlanFast() noexcept;
ActionGroup PlanReverse() noexcept;
ActionGroup PlanTurnRound(bool fast) noexcept;

} // namespace adas
