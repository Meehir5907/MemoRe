#pragma once

#include "core/types.hpp"

#include <expected>
#include <vector>

namespace memore::core {

std::expected<std::vector<Trial>, CoreError> generateSequence(const SessionConfig &cfg);

}
