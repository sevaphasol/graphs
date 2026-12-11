#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace algo {

class BinaryLifting {
 public:
  using Node = uint64_t;

 private:
  static constexpr Node kPoisonNode = std::numeric_limits<Node>::max();

 public:
  BinaryLifting(size_t n_vertices, Node root);

  void
  AddTreeNode(Node v, Node parent);

  Node
  Lift(Node v, size_t distance) const;
  Node
  LCA(Node u, Node v) const;
  Node
  LCA(std::span<const Node> nodes) const;

 private:
  size_t n_levels_;

  std::vector<size_t> depth_;
  std::vector<std::vector<Node>> up_;
};

}  // namespace algo