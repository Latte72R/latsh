#pragma once

#include "lexer.hpp"
#include <optional>
#include <string>
#include <vector>

enum class RedirectKind {
  Input,
  Output,
  Append,
};

struct Redirection {
  RedirectKind kind;
  std::string path;
};

struct Command {
  std::vector<std::string> args;
  std::vector<Redirection> redirects;
};

struct Pipeline {
  std::vector<Command> commands;
  bool background = false;
};

std::optional<Pipeline> parse(const std::vector<Token> &tokens);
