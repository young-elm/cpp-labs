#pragma once

#include "PoseHandler.hpp"

#include <functional>

namespace adas {

// 实验3-2：命令退化为“对 PoseHandler 的一步操作”，用 std::function 统一存放。
// 具体动作由无状态的函数对象（重载 operator()）实现：
//   - 值语义：表里存的是对象本体，不保存任何指针或引用捕获，不存在悬垂引用；
//   - 可替换：后续要支持新指令，只需实现一个新的函数对象并登记到表里。
using Command = std::function<void(PoseHandler&)>;

class MoveCommand final {
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class TurnLeftCommand final {
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class TurnRightCommand final {
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class FastCommand final {
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

class ReverseCommand final {
public:
    void operator()(PoseHandler& poseHandler) const noexcept;
};

} // namespace adas
