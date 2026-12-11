#include "dot/dot_dumper.hpp"

#include <fstream>
#include <string>

#include "dot_graph/graph.h"

namespace dot {

Result<void>
DotDumper::Dump(const graph::TaggedDirectionalGraph& tagged,
                const std::string& output_filename) const {
  return Dump(tagged, tagged.GetGraph(), output_filename);
}

Result<void>
DotDumper::Dump(const graph::TaggedDirectionalGraph& tagged,
                const algo::DirectionalGraph& graph,
                const std::string& output_filename) const {
  const auto& tags = tagged.GetTags();
  if (graph.GetVertexCount() != tags.size()) {
    return std::unexpected<std::string>("Graph and tags have different sizes");
  }

  dot_graph::Graph output_graph("graph");
  for (const auto& tag : tags) {
    output_graph.addNode(tag);
  }
  for (algo::Vertex from = 0; from < graph.GetVertexCount(); ++from) {
    for (const algo::Vertex to : graph.GetSuccessors(from)) {
      output_graph.addEdge(tags.at(from), tags.at(to));
    }
  }

  std::ofstream output(output_filename, std::ios::binary);
  if (!output) {
    return std::unexpected("Cannot open output file: " + output_filename);
  }

  output << static_cast<std::string>(output_graph);
  output.close();
  if (!output) {
    return std::unexpected("Cannot write output file: " + output_filename);
  }

  return {};
}

}  // namespace dot
