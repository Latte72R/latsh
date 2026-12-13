#include "lexer.hpp"
#include "parser.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <utility>
#include <vector>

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
