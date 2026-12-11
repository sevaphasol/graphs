#include "arg_parser.hpp"

namespace ap {

Result<Args>
ArgParser::Parse(int argc, const char* const argv[]) {
  if (argc != 3) {
    return std::unexpected<std::string>(std::string("Usage: ") + argv[0] +
                                        " <input-file> <output-file>\n");
  }

  return Args{argv[1], argv[2]};
}

}  // namespace ap
