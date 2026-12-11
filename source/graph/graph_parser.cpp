#include "graph/graph_parser.hpp"

#include <charconv>
#include <string>

namespace graph {

namespace {

std::string_view
NextToken(std::string_view line, size_t& position) {
  const size_t begin = line.find_first_not_of(" \t\r\v\f", position);
  if (begin == std::string_view::npos) {
    return {};
  }

  const size_t end = line.find_first_of(" \t\r\v\f", begin);
  position = end == std::string_view::npos ? line.size() : end;
  return line.substr(begin, position - begin);
}

Result<TaggedDirectionalGraph::Number>
ParseVertex(std::string_view token, size_t line_number) {
  TaggedDirectionalGraph::Number value = 0;
  const auto [end, error] =
      std::from_chars(token.data(), token.data() + token.size(), value);

  if (error != std::errc{} || end != token.data() + token.size()) {
    return std::unexpected("Invalid vertex on line " +
                           std::to_string(line_number) + ": " +
                           std::string(token));
  }

  return value;
}

Result<void>
ParseLine(std::string_view line, size_t line_number,
          TaggedDirectionalGraph& graph) {
  size_t position = 0;
  const std::string_view first = NextToken(line, position);
  if (first.empty()) {
    return {};
  }

  const auto from = ParseVertex(first, line_number);
  if (!from) {
    return std::unexpected(from.error());
  }
  graph.GetOrAddVertex(*from);

  for (std::string_view token = NextToken(line, position); !token.empty();
       token = NextToken(line, position)) {
    const auto to = ParseVertex(token, line_number);
    if (!to) {
      return std::unexpected(to.error());
    }
    graph.AddEdge(*from, *to);
  }

  return {};
}

}  // namespace

Result<TaggedDirectionalGraph>
ParseGraph(std::string_view text) {
  TaggedDirectionalGraph graph;
  size_t line_number = 1;

  for (size_t begin = 0; begin < text.size(); ++line_number) {
    const size_t end = text.find('\n', begin);
    const auto result =
        ParseLine(text.substr(begin, end - begin), line_number, graph);
    if (!result) {
      return std::unexpected(result.error());
    }
    if (end == std::string_view::npos) {
      break;
    }
    begin = end + 1;
  }

  return graph;
}

}  // namespace graph
