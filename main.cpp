#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <sys/wait.h>
#include <unistd.h>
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

std::vector<std::string> split(const std::string &line) {
  std::vector<std::string> vec;
  std::istringstream iss(line);
  std::string token;
  while (iss >> token) {
    vec.push_back(token);
  }
  return vec;
}

void execute(std::vector<std::string> &args) {
  pid_t pid = fork();
  if (pid < 0) {
    perror("fork");
    return;
  }
  if (pid != 0) {
    waitpid(pid, nullptr, 0);
    return;
  }
  std::vector<char *> argv;
  argv.reserve(args.size() + 1);
  for (auto &arg : args) {
    argv.push_back(arg.data());
  }
  argv.push_back(nullptr);

  execvp(argv[0], argv.data());
  perror("execvp");
  _exit(127);
}

void builtin_cd(const std::vector<std::string> &args) {
  if (args.size() > 2) {
    std::cerr << "too many arguments\n";
    return;
  }
  const char *path;
  if (args.size() == 1) {
    path = std::getenv("HOME");
    if (path == nullptr) {
      std::cerr << "cd: HOME not set\n";
      return;
    }
  } else {
    path = args[1].c_str();
  }

  if (chdir(path) == -1) {
    perror("cd");
  }
  return;
}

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

int main() {
  std::string line;
  for (;;) {
    std::cout << "$ " << std::flush;
    if (!std::getline(std::cin, line)) {
      break;
    }

    auto tokens = tokenize(line);
    if (!tokens) {
      continue;
    }
    const auto &args = tokens.value();
    if (args.empty()) {
      continue;
    }
    if (args[0].value == "exit") {
      break;
    }
    // if (args[0].value == "cd") {
    //   builtin_cd(args);
    //   continue;
    // }

    // execute(args);
  }
}
