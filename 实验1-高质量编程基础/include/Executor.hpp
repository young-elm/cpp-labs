#pragma once

#include <cstdint>
#include <string>

namespace adas {

// 实验1：位姿由坐标 (x, y) 与朝向 heading（'N'/'E'/'S'/'W'）组成。
struct Pose {
    std::int32_t x;
    std::int32_t y;
    char heading;
};

// 执行器对外接口：创建、批量执行指令、查询当前位姿。
class Executor {
public:
    static Executor* NewExecutor(const Pose& pose = {0, 0, 'N'}) noexcept;

    virtual ~Executor() = default;

    virtual void Execute(const std::string& commands) noexcept = 0;
    virtual Pose Query() const noexcept = 0;
};

} // namespace adas
