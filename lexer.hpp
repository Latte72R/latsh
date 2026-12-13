#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TokenKind {
  Word,
  Pipe,
  RedirectIn,
  RedirectOut,
  RedirectAppend,
  Background,
};

struct Token {
  TokenKind kind;
  std::string value;
};

std::optional<std::vector<Token>> tokenize(std::string_view line);
