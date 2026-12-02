#pragma once

#include "Executor.hpp"

#include <cstdint>
#include <string>

namespace adas {

// 实验2 的执行器实现：位姿与加速状态都放在执行器内部，
// 各命令对象通过 ExecutorImpl 的公有操作修改这些状态。
class ExecutorImpl final : public Executor {
public:
    explicit ExecutorImpl(const Pose& initial) noexcept;

    void Execute(const std::string& commands) noexcept override;
    Pose Query() const noexcept override;

    // 命令对象的“接收者”接口。
    void Move() noexcept;
    void TurnLeft() noexcept;
    void TurnRight() noexcept;
    void Fast() noexcept;

    bool IsFast() const noexcept;

private:
    void DispatchCommand(char command) noexcept;
    void Turn(std::int32_t direction) noexcept;
    void MoveOneStep(std::int32_t sign) noexcept;

    Pose pose;
    bool fast{false};
};

} // namespace adas
