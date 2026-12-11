#pragma once

#include "types/all.hpp"

namespace algo {

class GraphCache {
 public:
  void
  Clear();

  void
  Revalidate();
  void
  Invalidate();

  bool
  IsValid();

  Sources&
  GetSources() &;
  Sinks&
  GetSinks() &;
  TopoligcalOrder&
  GetTopologicalOrder() &;
  InDeg&
  GetInDegTmpBuffer() &;

 private:
  bool valid_{false};
  Sources sources_;
  Sinks sinks_;
  TopoligcalOrder toporder_;
  InDeg indeg_tmp_buf_;
};

}  // namespace algo