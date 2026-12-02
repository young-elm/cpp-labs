#pragma once

#include "Command.hpp"
#include "Executor.hpp"
#include "PoseHandler.hpp"

#include <map>
#include <memory>
#include <string>

namespace adas {

// 实验3-1 的执行器：只持有状态与命令表，用表驱动代替 switch 分派。
class ExecutorImpl final : public Executor {
public:
    explicit ExecutorImpl(const Pose& initial) noexcept;

    void Execute(const std::string& commands) noexcept override;
    Pose Query() const noexcept override;

private:
    using CommandTable = std::map<char, std::shared_ptr<const ICommand>>;

    static const CommandTable& Table() noexcept;

    PoseHandler poseHandler;
};

} // namespace adas
