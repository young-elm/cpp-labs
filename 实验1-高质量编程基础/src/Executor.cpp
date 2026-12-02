#include "Executor.hpp"

#include <cstddef>
#include <cstdint>
#include <new>

namespace adas {
namespace {

// 'N' -> 0, 'E' -> 1, 'S' -> 2, 'W' -> 3，顺时针递增。
constexpr char kHeadings[] = {'N', 'E', 'S', 'W'};
constexpr int kHeadingCount = sizeof(kHeadings) / sizeof(kHeadings[0]);

int IndexOfHeading(char heading) noexcept
{
    for (int index = 0; index < kHeadingCount; ++index) {
        if (kHeadings[index] == heading) {
            return index;
        }
    }
    return 0; // 非法朝向按 'N' 处理，保证 Execute 不产生未定义行为
}

char HeadingOfIndex(int index) noexcept
{
    const int wrapped = (index % kHeadingCount + kHeadingCount) % kHeadingCount;
    return kHeadings[wrapped];
}

void MoveOneStep(std::int32_t& x, std::int32_t& y, char heading) noexcept
{
    switch (heading) {
    case 'N': ++y; break;
    case 'E': ++x; break;
    case 'S': --y; break;
    case 'W': --x; break;
    default: break;
    }
}

// 本阶段实现类放在匿名命名空间：只通过 Executor 抽象接口对外可见。
class ExecutorImpl final : public Executor {
public:
    explicit ExecutorImpl(const Pose& initial) noexcept : pose{initial} {}

    void Execute(const std::string& commands) noexcept override
    {
        for (const char command : commands) {
            DoCommand(command);
        }
    }

    Pose Query() const noexcept override { return pose; }

private:
    void DoCommand(char command) noexcept
    {
        switch (command) {
        case 'M': MoveOneStep(pose.x, pose.y, pose.heading); break;
        case 'L': Turn(-1); break; // 逆时针
        case 'R': Turn(1); break;  // 顺时针
        default: break;            // 未定义指令忽略，接口为 noexcept，不能抛异常
        }
    }

    void Turn(int direction) noexcept { pose.heading = HeadingOfIndex(IndexOfHeading(pose.heading) + direction); }

    Pose pose;
};

} // namespace

Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}

} // namespace adas
