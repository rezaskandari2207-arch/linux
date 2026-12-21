#pragma once
#include "Command.hpp"

namespace sim {
class Nano final : public Command {
public:
    void execute(Context& ctx, const Args& args) override;
};
}
