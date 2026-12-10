#pragma once

#include <cstdint>
#include <limits>
#include <ranges>
#include <vector>
#include <cassert>
#include "binary_lifting.hpp"

namespace algo {

class DirectionalGraph {
 public:
  using Vertex = uint64_t;

 private:
  static constexpr Vertex kPoisonVertex = std::numeric_limits<Vertex>::max();

  std::vector<std::vector<Vertex>> adj_;
  std::vector<size_t> indeg_;

 private:
  mutable struct {
    bool dirty{true};

    std::vector<Vertex> sources;
    std::vector<Vertex> sinks;
    std::vector<Vertex> topological;
    std::vector<size_t> indeg_tmp;
  } cache_;

 public:
  Vertex AddVertex() {
    assert(adj_.size() == indeg_.size());

    const Vertex v = adj_.size();

    adj_.emplace_back();
    indeg_.push_back(0);

    InvalidateCache();

    return v;
  }

  Vertex AddVerticesBatch(size_t batch_size) {
    assert(adj_.size() == indeg_.size());

    const Vertex start = adj_.size();
    const size_t new_size = adj_.size() + batch_size;

    adj_.resize(new_size);
    indeg_.resize(new_size, 0);

    InvalidateCache();

    return start;
  }

  void AddEdge(Vertex from, Vertex to) {
    assert(from < adj_.size() && to < adj_.size());

    adj_[from].emplace_back(to);
    ++indeg_[to];

    InvalidateCache();
  }

  std::vector<Vertex> GetSources() const {
    ActualizeCache();
    return cache_.sources;
  };

  std::vector<Vertex> GetSinks() const {
    ActualizeCache();
    return cache_.sinks;
  };

  std::vector<Vertex> GetTopological() const {
    ActualizeCache();
    return cache_.topological;
  };

  bool IsDAG() const {
    ActualizeCache();
    return cache_.topological.size() == adj_.size();
  }

  DirectionalGraph Reverse() const {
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

  DirectionalGraph GetDominatorTree() const {
    ActualizeCache();

    assert(IsDAG());
    assert(GetSources().size() == 1);

    Vertex root = cache_.sources.front();

    DirectionalGraph reversed = Reverse();

    DirectionalGraph tree;
    tree.AddVerticesBatch(adj_.size());

    BinaryLifting lifting(adj_.size(), root);

    for (const Vertex v : cache_.topological | std::views::drop(1)) {
      const Vertex parent = lifting.LCA(reversed.adj_[v]);
      tree.AddEdge(parent, v);
      lifting.AddTreeNode(v, parent);
    }

    return tree;
  }

  DirectionalGraph GetPostDominatorTree() const {
    return Reverse().GetDominatorTree();
  }

 private:
  void InvalidateCache() const {
    cache_.dirty = true;
  }

  void ClearCache() const {
    cache_.sinks.clear();
    cache_.sources.clear();
    cache_.topological.clear();
  }

  void ActualizeCache() const {
    if (!cache_.dirty) {
      return;
    }

    ClearCache();

    ActualizeSourcesAndSinks();
    ActualizeTopological();

    cache_.dirty = false;
  }

  void ActualizeSourcesAndSinks() const {
    for (Vertex v = 0; v < adj_.size(); ++v) {
      if (indeg_[v] == 0) {
        cache_.sources.push_back(v);
      }

      if (adj_[v].empty()) {
        cache_.sinks.push_back(v);
      }
    }
  }

  void ActualizeTopological() const {
    cache_.indeg_tmp = indeg_;
    cache_.topological = cache_.sources;

    for (size_t head = 0; head < cache_.topological.size(); ++head) {
      const Vertex v = cache_.topological[head];

      for (Vertex u : adj_[v]) {
        if (--cache_.indeg_tmp[u] == 0) {
          cache_.topological.push_back(u);
        }
      }
    }
  }
};

}  // namespace algo