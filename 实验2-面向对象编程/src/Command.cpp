#include "Command.hpp"

#include "ExecutorImpl.hpp"

namespace adas {

void MoveCommand::DoOperate(ExecutorImpl& executor) const noexcept { executor.Move(); }

void TurnLeftCommand::DoOperate(ExecutorImpl& executor) const noexcept { executor.TurnLeft(); }

void TurnRightCommand::DoOperate(ExecutorImpl& executor) const noexcept { executor.TurnRight(); }

void FastCommand::DoOperate(ExecutorImpl& executor) const noexcept { executor.Fast(); }

} // namespace adas
