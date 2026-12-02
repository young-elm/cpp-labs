#pragma once

#include <cstdint>
#include <string>

namespace adas {

// 位姿由坐标 (x, y) 与朝向 heading（'N'/'E'/'S'/'W'）组成。
struct Pose {
    std::int32_t x;
    std::int32_t y;
    char heading;
};

// 综合实验：在原有接口上扩展车型参数（普通汽车、跑车、公交车）。
enum class VehicleType { Normal, Sport, Bus };

class Executor {
public:
    static Executor* NewExecutor(const Pose& pose = {0, 0, 'N'},
                                 VehicleType type = VehicleType::Normal) noexcept;

    virtual ~Executor() = default;

    virtual void Execute(const std::string& commands) noexcept = 0;
    virtual Pose Query() const noexcept = 0;
};

} // namespace adas
