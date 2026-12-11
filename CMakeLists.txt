cmake_minimum_required(VERSION 3.20)
project(graphs LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(3rd_party/dot-graph-lib)

add_library(graphs_core STATIC
  source/algo/graph/graph.cpp
  source/algo/graph/graph_cache.cpp
  source/algo/graph/binary_lifting.cpp
)
target_include_directories(graphs_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/source)
target_compile_features(graphs_core PUBLIC cxx_std_23)

add_executable(graphs
  source/main.cpp
  source/app/programm.cpp
  source/argparse/arg_parser.cpp
  source/io/file_reader.cpp
  source/graph/graph_parser.cpp
  source/graph/tagged_directional_graph.cpp
  source/dot/dot_dumper.cpp
)
target_link_libraries(graphs PRIVATE graphs_core DotGraphLib)
