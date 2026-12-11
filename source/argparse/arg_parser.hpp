#pragma once

#include <string>

#include "types/result.hpp"

namespace ap {

struct Args {
  std::string input_filename;
  std::string output_filename;
};

class ArgParser {
 public:
  Result<Args>
  Parse(int argc, const char* const argv[]);
};

}  // namespace ap
