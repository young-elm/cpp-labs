#include "ExecutorImpl.hpp"

#include "VehiclePolicy.hpp"

#include <cstddef>

namespace adas {

ExecutorImpl::ExecutorImpl(const Pose& initial, VehicleType type) noexcept : poseHandler{initial}, type{type} {}

Pose ExecutorImpl::Query() const noexcept { return poseHandler.Query(); }

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    for (std::size_t index = 0; index < commands.size(); ++index) {
        // 需求4：TR 是两字符复合指令，先整体识别再执行，避免把 'T' 当成普通指令。
        if (commands[index] == 'T' && index + 1 < commands.size() && commands[index + 1] == 'R') {
            PlanTurnRound(poseHandler.IsFast()).DoOperate(poseHandler);
            ++index;
            continue;
        }
        DoCommand(commands[index]);
    }
}

void ExecutorImpl::DoCommand(char command) noexcept
{
    const bool fast = poseHandler.IsFast();
    const bool reverse = poseHandler.IsReverse();

    switch (command) {
    case 'M': PlanMove(type, fast, reverse).DoOperate(poseHandler); break;
    case 'L': PlanTurn(type, true, fast, reverse).DoOperate(poseHandler); break;
    case 'R': PlanTurn(type, false, fast, reverse).DoOperate(poseHandler); break;
    case 'F': PlanFast().DoOperate(poseHandler); break;
    case 'B': PlanReverse().DoOperate(poseHandler); break;
    default: break; // 未定义指令忽略
    }
}

} // namespace adas
