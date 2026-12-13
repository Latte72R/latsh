#include "parser.hpp"
#include "lexer.hpp"
#include <cassert>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

Parser::Parser(const std::vector<Token> &tokens) : tokens(tokens) {}

// トークン列の末尾か確認
bool Parser::at_end() const { return pos >= tokens.size(); }

// 	指定された種類なら消費してtrueを返す
bool Parser::match(TokenKind kind) {
  if (at_end() || tokens[pos].kind != kind) {
    return false;
  }

  ++pos;
  return true;
}

// 現在のトークンを参照
const Token &Parser::peek() const {
  assert(!at_end());
  return tokens[pos];
}

// 現在のトークンを取得して消費
const Token &Parser::consume() {
  assert(!at_end());
  return tokens[pos++];
}

std::optional<Pipeline> Parser::parse_pipeline() {}

std::optional<Command> Parser::parse_command() {
  Command command;
  while (!at_end()) {
    const Token &next = peek();
    if (next.kind == TokenKind::Word) {
      command.args.push_back(consume().value);
    } else if (next.kind == TokenKind::RedirectIn ||
               next.kind == TokenKind::RedirectOut ||
               next.kind == TokenKind::RedirectAppend) {
      auto redirect = parse_redirection();
      if (!redirect) {
        return std::nullopt;
      }
      command.redirects.push_back(std::move(*redirect));
    } else {
      break;
    }
  }
  if (command.args.empty()) {
    std::cerr << "Expected command\n";
    return std::nullopt;
  }
  return command;
}

std::optional<Redirection> Parser::parse_redirection() {
  if (at_end()) {
    return std::nullopt;
  }
  RedirectKind kind;
  if (peek().kind == TokenKind::RedirectIn) {
    kind = RedirectKind::Input;
  } else if (peek().kind == TokenKind::RedirectOut) {
    kind = RedirectKind::Output;
  } else if (peek().kind == TokenKind::RedirectAppend) {
    kind = RedirectKind::Append;
  } else {
    return std::nullopt;
  }
  consume();
  if (at_end() || peek().kind != TokenKind::Word) {
    std::cerr << "Expected redirection path\n";
    return std::nullopt;
  }
  const Token &next = consume();
  return Redirection{kind, next.value};
}
