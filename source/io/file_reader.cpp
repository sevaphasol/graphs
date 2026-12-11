#include "file_reader.hpp"

#include <fstream>

namespace io {

Result<std::string>
ReadFile(const std::string& path) {
  std::ifstream input(path, std::ios::binary | std::ios::ate);
  if (!input) {
    return std::unexpected("Cannot open input file: " + path);
  }

  const std::streamsize size = input.tellg();
  if (size < 0) {
    return std::unexpected<std::string>("Cannot determine input size");
  }

  std::string text;
  text.resize(static_cast<size_t>(size));
  input.seekg(0);
  input.read(text.data(), size);
  if (!input) {
    return std::unexpected("Cannot read input file: " + path);
  }

  return text;
}

}  // namespace io
