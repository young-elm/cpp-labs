#pragma once

#include "Executor.hpp"
#include "PoseHandler.hpp"

#include <string>

namespace adas {

class ExecutorImpl final : public Executor {
public:
    ExecutorImpl(const Pose& initial, VehicleType type) noexcept;

    void Execute(const std::string& commands) noexcept override;
    Pose Query() const noexcept override;

private:
    void DoCommand(char command) noexcept;

    PoseHandler poseHandler;
    VehicleType type;
};

} // namespace adas
