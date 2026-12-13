#include "executor.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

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

int main() {
  std::string line;
  for (;;) {
    std::cout << "$ " << std::flush;
    if (!std::getline(std::cin, line)) {
      break;
    }

    auto tokens = tokenize(line);
    if (!tokens || tokens->empty()) {
      continue;
    }

    Parser parser(*tokens);
    auto pipeline = parser.parse();
    if (!pipeline) {
      continue;
    }

    auto &command = pipeline->commands[0];
    auto &args = command.args;
    if (args[0] == "exit") {
      break;
    }

    if (args[0] == "cd") {
      builtin_cd(args);
      continue;
    }

    execute(command);
  }
}
