#pragma once

#include <cstddef>
#include <limits>
#include <span>
#include <vector>

#include "types/all.hpp"
#include "graph_cache.hpp"

namespace algo {

class DirectionalGraph {
 public:
  Vertex
  AddVertex();
  Vertex
  AddVerticesBatch(size_t batch_size);

  void
  AddEdge(Vertex from, Vertex to);

  size_t
  GetVertexCount() const;
  std::span<const Vertex>
  GetSuccessors(Vertex vertex) const;

  Sources
  GetSources() const;
  Sinks
  GetSinks() const;
  TopoligcalOrder
  GetTopologicalOrder() const;
  DirectionalGraph
  GetDominatorTree() const;
  DirectionalGraph
  GetPostDominatorTree() const;

  bool
  IsDAG() const;

  DirectionalGraph
  Reverse() const;

 private:
  template <typename Order>
  DirectionalGraph
  BuildDominatorTree(Vertex root,
                     const std::vector<std::vector<Vertex>>& predecessors,
                     Order order) const;

  void
  ActualizeCache() const;
  void
  ActualizeSourcesAndSinks() const;
  void
  ActualizeTopological() const;

 private:
  static constexpr Vertex kPoisonVertex = std::numeric_limits<Vertex>::max();

  std::vector<std::vector<Vertex>> adj_;
  std::vector<size_t> indeg_;

  mutable GraphCache cache_;
};

}  // namespace algo