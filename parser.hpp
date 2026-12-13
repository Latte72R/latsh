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

class Parser {
private:
  const std::vector<Token> &tokens;
  std::size_t pos = 0;

  bool at_end() const;
  const Token &peek() const;
  const Token &consume();
  bool match(TokenKind kind);

  std::optional<Pipeline> parse_pipeline();
  std::optional<Command> parse_command();
  std::optional<Redirection> parse_redirection();

public:
  explicit Parser(const std::vector<Token> &tokens);

  std::optional<Pipeline> parse();
};
