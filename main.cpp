#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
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

int main() {
  std::string line;
  for (;;) {
    std::cout << "$ " << std::flush;
    if (!std::getline(std::cin, line)) {
      break;
    }

    std::vector<std::string> args = split(line);
    if (args.empty()) {
      continue;
    }
    if (args[0] == "exit") {
      break;
    }

    execute(args);
  }
}
