#include "ExecutorImpl.hpp"

namespace adas {
namespace {

using CommandTable = std::map<char, std::shared_ptr<const ICommand>>;

CommandTable BuildCommandTable()
{
    CommandTable table;
    table.emplace('M', std::make_shared<const MoveCommand>());
    table.emplace('L', std::make_shared<const TurnLeftCommand>());
    table.emplace('R', std::make_shared<const TurnRightCommand>());
    table.emplace('F', std::make_shared<const FastCommand>());
    return table;
}

} // namespace

ExecutorImpl::ExecutorImpl(const Pose& initial) noexcept : poseHandler{initial} {}

Pose ExecutorImpl::Query() const noexcept { return poseHandler.Query(); }

const ExecutorImpl::CommandTable& ExecutorImpl::Table() noexcept
{
    // 函数内静态对象：首次调用时构造，C++11 起保证线程安全，进程结束时统一释放。
    static const CommandTable table = BuildCommandTable();
    return table;
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    const CommandTable& table = Table();
    for (const char command : commands) {
        const auto it = table.find(command);
        if (it != table.end()) {
            it->second->DoOperate(poseHandler);
        }
        // 未登记的字符直接忽略，保持 noexcept。
    }
}

} // namespace adas
