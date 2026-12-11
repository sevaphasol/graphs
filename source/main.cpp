#include <cstdlib>
#include <iostream>

#include "app/programm.hpp"

int
main(int argc, char* argv[]) {
  const auto result = app::Programm().Run(argc, argv);
  if (!result) {
    std::cerr << result.error() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
