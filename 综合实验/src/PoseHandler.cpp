#include "PoseHandler.hpp"

namespace adas {
namespace {

constexpr char kHeadings[] = {'N', 'E', 'S', 'W'};
constexpr int kHeadingCount = sizeof(kHeadings) / sizeof(kHeadings[0]);

int IndexOfHeading(char heading) noexcept
{
    for (int index = 0; index < kHeadingCount; ++index) {
        if (kHeadings[index] == heading) {
            return index;
        }
    }
    return 0;
}

} // namespace

PoseHandler::PoseHandler(const Pose& initial) noexcept : pose{initial} {}

Pose PoseHandler::Query() const noexcept { return pose; }

void PoseHandler::MoveOneStep(Direction direction) noexcept
{
    const std::int32_t sign = (direction == Direction::Forward) ? 1 : -1;
    switch (pose.heading) {
    case 'N': pose.y += sign; break;
    case 'E': pose.x += sign; break;
    case 'S': pose.y -= sign; break;
    case 'W': pose.x -= sign; break;
    default: break;
    }
}

void PoseHandler::TurnLeft() noexcept { Rotate(-1); }

void PoseHandler::TurnRight() noexcept { Rotate(1); }

void PoseHandler::ToggleFast() noexcept { fast = !fast; }

void PoseHandler::ToggleReverse() noexcept { reverse = !reverse; }

bool PoseHandler::IsFast() const noexcept { return fast; }

bool PoseHandler::IsReverse() const noexcept { return reverse; }

void PoseHandler::Rotate(std::int32_t direction) noexcept
{
    const int index = (IndexOfHeading(pose.heading) + direction + kHeadingCount) % kHeadingCount;
    pose.heading = kHeadings[index];
}

} // namespace adas
