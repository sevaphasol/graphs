#pragma once

#include <string>

#include "types/result.hpp"

namespace io {

Result<std::string>
ReadFile(const std::string& path);

}
