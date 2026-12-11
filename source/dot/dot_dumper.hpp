#pragma once

#include <string>

#include "types/result.hpp"
#include "graph/tagged_directional_graph.hpp"

namespace dot {

class DotDumper {
 public:
  Result<void>
  Dump(const graph::TaggedDirectionalGraph& tagged,
       const std::string& output_filename) const;
  Result<void>
  Dump(const graph::TaggedDirectionalGraph& tagged,
       const algo::DirectionalGraph& graph,
       const std::string& output_filename) const;
};

}  // namespace dot
