#pragma once

#include "Executor.hpp"

#include <cstdint>

namespace adas {

// 实验3-1：把“位姿 + 加速/倒车状态”从执行器中抽离出来。
// 命令只依赖该状态对象，执行器只负责分派，从而消除命令与执行器的相互依赖。
class PoseHandler final {
public:
    explicit PoseHandler(const Pose& initial) noexcept;

    Pose Query() const noexcept;

    void Move() noexcept;      // 沿行驶方向前进一步（倒车时即后退一步）
    void TurnLeft() noexcept;  // 倒车状态下为右转
    void TurnRight() noexcept; // 倒车状态下为左转
    void Fast() noexcept;      // 切换加速状态
    void Reverse() noexcept;   // 切换倒车状态
    bool IsFast() const noexcept;
    bool IsReverse() const noexcept;

private:
    void Rotate(std::int32_t direction) noexcept;

    Pose pose;
    bool fast{false};
    bool reverse{false};
};

} // namespace adas
