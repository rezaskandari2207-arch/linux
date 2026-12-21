#pragma once
#include "Command.hpp"

namespace sim {
Args expandWildcards(const FileSystem& fs, const Args& args);
}
