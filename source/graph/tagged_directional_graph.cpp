#include "graph/tagged_directional_graph.hpp"

#include <cassert>

namespace graph {

algo::Vertex
TaggedDirectionalGraph::GetOrAddVertex(Number number) {
  auto [it, inserted] = vertices_.try_emplace(number);

  if (inserted) {
    it->second = graph_.AddVertex();
    tags_.push_back(std::to_string(number));
  }

  return it->second;
}

void
TaggedDirectionalGraph::AddEdge(Number from, Number to) {
  const algo::Vertex from_vertex = GetOrAddVertex(from);
  const algo::Vertex to_vertex = GetOrAddVertex(to);
  graph_.AddEdge(from_vertex, to_vertex);
}

void
TaggedDirectionalGraph::AddTerminals() {
  if (terminals_added_) {
    return;
  }
  assert(graph_.IsDAG());

  const auto sources = graph_.GetSources();
  const auto sinks = graph_.GetSinks();

  const algo::Vertex start = graph_.AddVertex();
  tags_.emplace_back("Start");
  const algo::Vertex end = graph_.AddVertex();
  tags_.emplace_back("End");

  if (sources.empty()) {
    graph_.AddEdge(start, end);
  }
  for (const algo::Vertex source : sources) {
    graph_.AddEdge(start, source);
  }
  for (const algo::Vertex sink : sinks) {
    graph_.AddEdge(sink, end);
  }

  terminals_added_ = true;
}

const algo::DirectionalGraph&
TaggedDirectionalGraph::GetGraph() const& {
  return graph_;
}

const std::vector<std::string>&
TaggedDirectionalGraph::GetTags() const& {
  return tags_;
}

}  // namespace graph
