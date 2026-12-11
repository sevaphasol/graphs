#pragma once

#include <string>
#include <string_view>

#include "types/result.hpp"
#include "argparse/arg_parser.hpp"
#include "graph/tagged_directional_graph.hpp"

namespace app {

class Programm {
 public:
  Result<void>
  Run(int argc, const char* const argv[]);

 private:
  struct GraphAnalysis {
    algo::TopoligcalOrder topological_order;
    algo::DirectionalGraph dominator_tree;
    algo::DirectionalGraph postdominator_tree;
  };

  Result<graph::TaggedDirectionalGraph>
  LoadGraph(int argc, const char* const argv[]);

  static Result<GraphAnalysis>
  AnalyzeGraph(graph::TaggedDirectionalGraph& tagged);

  Result<void>
  WriteResults(const graph::TaggedDirectionalGraph& tagged,
               const GraphAnalysis& analysis) const;

  static void
  PrintTopologicalOrder(const graph::TaggedDirectionalGraph& tagged,
                        const algo::TopoligcalOrder& order);

  static std::string
  DerivedFilename(const std::string& filename, std::string_view suffix);

  ap::Args args_;
};

}  // namespace app
