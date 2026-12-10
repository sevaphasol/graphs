#include <bit>
#include <cassert>
#include <ranges>

#include "binary_lifting.hpp"

namespace algo {

using Node = BinaryLifting::Node;

BinaryLifting::BinaryLifting(size_t n_vertices, Node root) {
  n_levels_ = std::bit_width(n_vertices);

  depth_.resize(n_vertices, 0);
  up_.resize(n_vertices, std::vector(n_levels_, kPoisonNode));

  depth_[root] = 0;

  for (size_t k = 0; k < n_levels_; ++k) {
    up_[root][k] = root;
  }
}

void BinaryLifting::AddTreeNode(Node v, Node parent) {
  depth_[v] = depth_[parent] + 1;
  up_[v][0] = parent;

  for (size_t k = 1; k < n_levels_; ++k) {
    up_[v][k] = up_[up_[v][k - 1]][k - 1];
  }
}

Node BinaryLifting::Lift(Node v, size_t distance) const {
  for (size_t k = 0; k < n_levels_; ++k) {
    if (((distance >> k) & 1) != 0) {
      v = up_[v][k];
    }
  }

  return v;
}

Node BinaryLifting::LCA(Node u, Node v) const {
  if (depth_[u] < depth_[v]) {
    std::swap(u, v);
  }

  u = Lift(u, depth_[u] - depth_[v]);

  if (u == v) {
    return u;
  }

  for (size_t k = n_levels_ - 1;; k--) {
    if (up_[u][k] != up_[v][k]) {
      u = up_[u][k];
      v = up_[v][k];
    }

    if (k == 0) {
      break;
    }
  }

  return up_[u][0];
}

Node BinaryLifting::LCA(std::span<const Node> nodes) const {
  assert(!nodes.empty());

  Node lca = nodes.front();
  for (Node node : nodes | std::views::drop(1)) {
    lca = LCA(lca, node);
  }

  return lca;
}

}  // namespace algo