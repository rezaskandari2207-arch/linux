#pragma once
#include "Command.hpp"

namespace sim {
class Mv final : public Command {
public:
    void execute(Context& ctx, const Args& args) override;
};
}
