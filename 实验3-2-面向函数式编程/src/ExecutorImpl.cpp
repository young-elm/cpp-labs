#include "ExecutorImpl.hpp"

namespace adas {
namespace {

using CommandTable = std::map<char, Command>;

CommandTable BuildCommandTable()
{
    // 每一项都是函数对象的值拷贝：表建立之后与任何局部变量无关，
    // 因此不存在“保存指向已销毁对象的捕获”这类生命周期问题。
    return CommandTable{
        {'M', MoveCommand{}},
        {'L', TurnLeftCommand{}},
        {'R', TurnRightCommand{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
}

} // namespace

ExecutorImpl::ExecutorImpl(const Pose& initial) noexcept : poseHandler{initial} {}

Pose ExecutorImpl::Query() const noexcept { return poseHandler.Query(); }

const ExecutorImpl::CommandTable& ExecutorImpl::Table() noexcept
{
    static const CommandTable table = BuildCommandTable();
    return table;
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    const CommandTable& table = Table();
    for (const char command : commands) {
        const auto it = table.find(command);
        if (it != table.end()) {
            it->second(poseHandler); // 调用 operator()，等价于对状态执行一步操作
        }
    }
}

} // namespace adas
