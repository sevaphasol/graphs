#pragma once

#include <string_view>

#include "types/result.hpp"
#include "graph/tagged_directional_graph.hpp"

namespace graph {

Result<TaggedDirectionalGraph>
ParseGraph(std::string_view text);

}  // namespace graph
