#pragma once

#include "Command.hpp"
#include "Executor.hpp"
#include "PoseHandler.hpp"

#include <map>
#include <string>

namespace adas {

class ExecutorImpl final : public Executor {
public:
    explicit ExecutorImpl(const Pose& initial) noexcept;

    void Execute(const std::string& commands) noexcept override;
    Pose Query() const noexcept override;

private:
    using CommandTable = std::map<char, Command>;

    static const CommandTable& Table() noexcept;

    PoseHandler poseHandler;
};

} // namespace adas
