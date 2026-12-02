#pragma once

namespace adas {

class ExecutorImpl;

// 实验2：把每个控制指令封装成对象，执行器只负责把字符分派给对应的命令对象。
// 命令操作的是 ExecutorImpl 自身持有的状态，因此本阶段“指令”与“执行器”仍然耦合，
// 实验3-1 再把状态抽离成 PoseHandler 完成解耦。
class ICommand {
public:
    virtual ~ICommand() = default;

    virtual void DoOperate(ExecutorImpl& executor) const noexcept = 0;
};

class MoveCommand final : public ICommand {
public:
    void DoOperate(ExecutorImpl& executor) const noexcept override;
};

class TurnLeftCommand final : public ICommand {
public:
    void DoOperate(ExecutorImpl& executor) const noexcept override;
};

class TurnRightCommand final : public ICommand {
public:
    void DoOperate(ExecutorImpl& executor) const noexcept override;
};

class FastCommand final : public ICommand {
public:
    void DoOperate(ExecutorImpl& executor) const noexcept override;
};

} // namespace adas
