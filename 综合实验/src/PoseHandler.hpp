#pragma once

#include "Executor.hpp"

#include <cstdint>

namespace adas {

// 状态对象：位姿 + 加速/倒车标志。只提供“原子动作”，不解释任何指令，
// 这样同一种原子动作可以被不同车型的编排方式复用。
class PoseHandler final {
public:
    enum class Direction { Forward, Backward };

    explicit PoseHandler(const Pose& initial) noexcept;

    Pose Query() const noexcept;

    void MoveOneStep(Direction direction) noexcept; // 按朝向走一格（不做倒车取反）
    void TurnLeft() noexcept;                       // 逆时针转 90 度
    void TurnRight() noexcept;                      // 顺时针转 90 度
    void ToggleFast() noexcept;
    void ToggleReverse() noexcept;

    bool IsFast() const noexcept;
    bool IsReverse() const noexcept;

private:
    void Rotate(std::int32_t direction) noexcept;

    Pose pose;
    bool fast{false};
    bool reverse{false};
};

} // namespace adas
