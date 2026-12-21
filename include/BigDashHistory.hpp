#pragma once
#include "Command.hpp"

namespace sim {
class BigDashHistory final : public Command {
public:
    void execute(Context& ctx, const Args& args) override;
};
}
