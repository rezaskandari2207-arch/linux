#pragma once
#include "Command.hpp"

namespace sim {
class Ls final : public Command {
public:
    void execute(Context& ctx, const Args& args) override;
};
}
