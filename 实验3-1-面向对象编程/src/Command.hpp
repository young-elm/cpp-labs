#pragma once

#include "PoseHandler.hpp"

namespace adas {

// 实验3-1：命令只依赖 PoseHandler，不再认识 ExecutorImpl，二者依赖方向单一。
class ICommand {
public:
    virtual ~ICommand() = default;

    virtual void DoOperate(PoseHandler& poseHandler) const noexcept = 0;
};

class MoveCommand final : public ICommand {
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class TurnLeftCommand final : public ICommand {
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class TurnRightCommand final : public ICommand {
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

class FastCommand final : public ICommand {
public:
    void DoOperate(PoseHandler& poseHandler) const noexcept override;
};

} // namespace adas
