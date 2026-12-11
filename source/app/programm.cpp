#include "app/programm.hpp"

#include <filesystem>
#include <iostream>
#include <utility>

#include "dot/dot_dumper.hpp"
#include "graph/graph_parser.hpp"
#include "io/file_reader.hpp"

namespace app {

Result<void>
Programm::Run(int argc, const char* const argv[]) {
  auto graph = LoadGraph(argc, argv);
  if (!graph) {
    return std::unexpected(graph.error());
  }

  auto analysis = AnalyzeGraph(*graph);
  if (!analysis) {
    return std::unexpected(analysis.error());
  }

  return WriteResults(*graph, *analysis);
}

Result<graph::TaggedDirectionalGraph>
Programm::LoadGraph(int argc, const char* const argv[]) {
  auto args = ap::ArgParser().Parse(argc, argv);
  if (!args) {
    return std::unexpected(args.error());
  }
  args_ = std::move(*args);

  return io::ReadFile(args_.input_filename)
      .and_then([](const std::string& text) {
        return graph::ParseGraph(text);
      });
}

Result<Programm::GraphAnalysis>
Programm::AnalyzeGraph(graph::TaggedDirectionalGraph& tagged) {
  if (!tagged.GetGraph().IsDAG()) {
    return std::unexpected<std::string>("Input graph contains a cycle");
  }

  tagged.AddTerminals();
  const auto& graph = tagged.GetGraph();
  return GraphAnalysis{graph.GetTopologicalOrder(), graph.GetDominatorTree(),
                       graph.GetPostDominatorTree()};
}

Result<void>
Programm::WriteResults(const graph::TaggedDirectionalGraph& tagged,
                       const GraphAnalysis& analysis) const {
  dot::DotDumper dumper;
  auto result = dumper.Dump(tagged, args_.output_filename);
  if (!result) {
    return std::unexpected(result.error());
  }

  PrintTopologicalOrder(tagged, analysis.topological_order);

  result = dumper.Dump(tagged, analysis.dominator_tree,
                       DerivedFilename(args_.output_filename, "_dominators"));
  if (!result) {
    return std::unexpected(result.error());
  }

  return dumper.Dump(tagged, analysis.postdominator_tree,
                     DerivedFilename(args_.output_filename, "_postdominators"));
}

void
Programm::PrintTopologicalOrder(const graph::TaggedDirectionalGraph& tagged,
                                const algo::TopoligcalOrder& order) {
  std::cout << "Topological order:";
  for (const algo::Vertex vertex : order) {
    std::cout << ' ' << tagged.GetTags().at(vertex);
  }
  std::cout << '\n';
}

std::string
Programm::DerivedFilename(const std::string& filename,
                          std::string_view suffix) {
  std::filesystem::path path(filename);
  path.replace_filename(path.stem().string() + std::string(suffix) + ".dot");
  return path.string();
}

}  // namespace app
