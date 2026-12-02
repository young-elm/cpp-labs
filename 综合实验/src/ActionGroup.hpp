#pragma once

#include <cstddef>
#include <vector>

namespace adas {

class PoseHandler;

// 原子动作：一个动作只做一件事，且与车型无关。
enum class ActionType {
    ForwardOneStep,
    BackwardOneStep,
    TurnLeft,
    TurnRight,
    Fast,
    Reverse,
};

// 动作组：把若干原子动作按顺序组合成一条指令的效果（原子动作编排）。
class ActionGroup final {
public:
    void PushAction(ActionType action) noexcept;

    void DoOperate(PoseHandler& poseHandler) const noexcept;

    std::size_t Size() const noexcept { return actions.size(); }

private:
    std::vector<ActionType> actions;
};

} // namespace adas
