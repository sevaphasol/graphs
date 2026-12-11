#pragma once

#include "graph_cache.hpp"

namespace algo {

void
GraphCache::Clear() {
  sinks_.clear();
  sources_.clear();
  toporder_.clear();
}

void
GraphCache::Revalidate() {
  valid_ = true;
}

void
GraphCache::Invalidate() {
  valid_ = false;
}

bool
GraphCache::IsValid() {
  return valid_;
}

Sources&
GraphCache::GetSources() & {
  return sources_;
}

Sinks&
GraphCache::GetSinks() & {
  return sinks_;
}

TopoligcalOrder&
GraphCache::GetTopologicalOrder() & {
  return toporder_;
}

InDeg&
GraphCache::GetInDegTmpBuffer() & {
  return indeg_tmp_buf_;
}

}  // namespace algo