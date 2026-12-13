#include "lexer.hpp"
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

std::optional<std::vector<Token>> tokenize(std::string_view line) {
  enum class LexerState {
    Normal,
    SingleQuote,
    DoubleQuote,
  };

  std::vector<Token> tokens;
  std::string word;
  LexerState state = LexerState::Normal;
  bool word_started = false;

  auto flush_word = [&tokens, &word, &word_started]() {
    if (word_started) {
      tokens.push_back({TokenKind::Word, word});
      word.clear();
      word_started = false;
    }
  };

  for (std::size_t i = 0; i < line.size(); ++i) {
    const char ch = line[i];
    if (state == LexerState::SingleQuote) {
      if (ch == '\'') {
        state = LexerState::Normal;
      } else {
        word += ch;
      }
    } else if (state == LexerState::DoubleQuote) {
      if (ch == '"') {
        state = LexerState::Normal;
      } else {
        word += ch;
      }
    } else {
      switch (ch) {
      case '|':
        flush_word();
        tokens.push_back({TokenKind::Pipe, "|"});
        break;
      case '<':
        flush_word();
        tokens.push_back({TokenKind::RedirectIn, "<"});
        break;
      case '>':
        flush_word();
        if (i + 1 < line.size() && line[i + 1] == '>') {
          tokens.push_back({TokenKind::RedirectAppend, ">>"});
          i += 1;
        } else {
          tokens.push_back({TokenKind::RedirectOut, ">"});
        }
        break;
      case '&':
        flush_word();
        tokens.push_back({TokenKind::Background, "&"});
        break;
      case '\'': {
        state = LexerState::SingleQuote;
        word_started = true;
        break;
      }
      case '\"': {
        state = LexerState::DoubleQuote;
        word_started = true;
        break;
      }
      case ' ':
      case '\t':
        flush_word();
        break;
      default:
        word += ch;
        word_started = true;
        break;
      }
    }
  }
  if (state != LexerState::Normal) {
    std::cerr << "Unterminated quote\n";
    return std::nullopt;
  }
  flush_word();
  return tokens;
}
