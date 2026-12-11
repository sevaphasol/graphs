#pragma once

#include <ranges>
#include <vector>
#include <cassert>

#include "graph.hpp"
#include "binary_lifting.hpp"

namespace algo {

Vertex
DirectionalGraph::AddVertex() {
  assert(adj_.size() == indeg_.size());

  const Vertex v = adj_.size();

  adj_.emplace_back();
  indeg_.push_back(0);

  cache_.Invalidate();

  return v;
}

Vertex
DirectionalGraph::AddVerticesBatch(size_t batch_size) {
  assert(adj_.size() == indeg_.size());

  const Vertex start = adj_.size();
  const size_t new_size = adj_.size() + batch_size;

  adj_.resize(new_size);
  indeg_.resize(new_size, 0);

  cache_.Invalidate();

  return start;
}

void
DirectionalGraph::AddEdge(Vertex from, Vertex to) {
  assert(from < adj_.size() && to < adj_.size());

  adj_[from].emplace_back(to);
  ++indeg_[to];

  cache_.Invalidate();
}

size_t
DirectionalGraph::GetVertexCount() const {
  return adj_.size();
}

std::span<const Vertex>
DirectionalGraph::GetSuccessors(Vertex vertex) const {
  return std::span<const Vertex>(adj_.at(vertex));
}

Sources
DirectionalGraph::GetSources() const {
  ActualizeCache();
  return cache_.GetSources();
};

Sinks
DirectionalGraph::GetSinks() const {
  ActualizeCache();
  return cache_.GetSinks();
};

TopoligcalOrder
DirectionalGraph::GetTopologicalOrder() const {
  ActualizeCache();
  return cache_.GetTopologicalOrder();
};

bool
DirectionalGraph::IsDAG() const {
  ActualizeCache();
  return cache_.GetTopologicalOrder().size() == adj_.size();
}

DirectionalGraph
DirectionalGraph::Reverse() const {
  DirectionalGraph result;

  for (Vertex v = 0; v < adj_.size(); ++v) {
    result.AddVertex();
  }

  for (Vertex from = 0; from < adj_.size(); ++from) {
    for (const Vertex to : adj_[from]) {
      result.AddEdge(to, from);
    }
  }

  return result;
}

template <typename Order>
DirectionalGraph
DirectionalGraph::BuildDominatorTree(
    Vertex root, const std::vector<std::vector<Vertex>>& predecessors,
    Order order) const {
  DirectionalGraph tree;
  tree.AddVerticesBatch(adj_.size());

  BinaryLifting lifting(adj_.size(), root);

  for (const Vertex v : order) {
    const Vertex parent = lifting.LCA(predecessors[v]);
    tree.AddEdge(parent, v);
    lifting.AddTreeNode(v, parent);
  }

  return tree;
}

DirectionalGraph
DirectionalGraph::GetDominatorTree() const {
  ActualizeCache();

  assert(IsDAG());
  assert(GetSources().size() == 1);

  const DirectionalGraph reversed = Reverse();
  return BuildDominatorTree(cache_.GetSources().front(), reversed.adj_,
                            cache_.GetTopologicalOrder() | std::views::drop(1));
}

DirectionalGraph
DirectionalGraph::GetPostDominatorTree() const {
  ActualizeCache();

  assert(IsDAG());
  assert(GetSinks().size() == 1);

  return BuildDominatorTree(
      cache_.GetSinks().front(), adj_,
      cache_.GetTopologicalOrder() | std::views::reverse | std::views::drop(1));
}

void
DirectionalGraph::ActualizeCache() const {
  if (cache_.IsValid()) {
    return;
  }

  cache_.Clear();
  ActualizeSourcesAndSinks();
  ActualizeTopological();
  cache_.Revalidate();
}

void
DirectionalGraph::ActualizeSourcesAndSinks() const {
  for (Vertex v = 0; v < adj_.size(); ++v) {
    if (indeg_[v] == 0) {
      cache_.GetSources().push_back(v);
    }

    if (adj_[v].empty()) {
      cache_.GetSinks().push_back(v);
    }
  }
}

void
DirectionalGraph::ActualizeTopological() const {
  cache_.GetInDegTmpBuffer() = indeg_;
  cache_.GetTopologicalOrder() = cache_.GetSources();

  for (size_t head = 0; head < cache_.GetTopologicalOrder().size(); ++head) {
    const Vertex v = cache_.GetTopologicalOrder()[head];

    for (Vertex u : adj_[v]) {
      if (--cache_.GetInDegTmpBuffer()[u] == 0) {
        cache_.GetTopologicalOrder().push_back(u);
      }
    }
  }
}

}  // namespace algo