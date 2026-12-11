#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "algo/graph/graph.hpp"

namespace graph {

class TaggedDirectionalGraph {
 public:
  using Number = std::uint64_t;

  algo::Vertex
  GetOrAddVertex(Number number);
  void
  AddEdge(Number from, Number to);
  void
  AddTerminals();

  const algo::DirectionalGraph&
  GetGraph() const&;
  const std::vector<std::string>&
  GetTags() const&;

 private:
  algo::DirectionalGraph graph_;
  std::unordered_map<Number, algo::Vertex> vertices_;
  std::vector<std::string> tags_;
  bool terminals_added_{false};
};

}  // namespace graph
