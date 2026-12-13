#include "executor.hpp"
#include "parser.hpp"
#include <cstdio>
#include <fcntl.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <utility>
#include <vector>

namespace {
class FileDescriptor {
private:
  int fd;

public:
  explicit FileDescriptor(int fd) noexcept : fd(fd) {}
  ~FileDescriptor() {
    if (valid()) {
      close(fd);
    }
  }

  int get() const noexcept { return fd; }
  bool valid() const noexcept { return fd >= 0; }
  int release() { return std::exchange(fd, -1); }

  FileDescriptor(const FileDescriptor &) = delete;
  FileDescriptor &operator=(const FileDescriptor &) = delete;
};

bool apply_redirection(const Redirection &redirect) {
  int flags;
  int target_fd;

  if (redirect.kind == RedirectKind::Input) {
    flags = O_RDONLY;
    target_fd = STDIN_FILENO;
  } else if (redirect.kind == RedirectKind::Output) {
    flags = O_WRONLY | O_CREAT | O_TRUNC;
    target_fd = STDOUT_FILENO;
  } else {
    flags = O_WRONLY | O_CREAT | O_APPEND;
    target_fd = STDOUT_FILENO;
  }

  FileDescriptor file(open(redirect.path.c_str(), flags, 0666));
  if (!file.valid()) {
    perror("open");
    return false;
  }

  if (file.get() == target_fd) {
    file.release();
    return true;
  }

  if (dup2(file.get(), target_fd) == -1) {
    perror("dup2");
    return false;
  }
  return true;
}
} // namespace

void execute(Command &command) {
  std::vector<std::string> &args = command.args;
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

  for (const auto &redirect : command.redirects) {
    if (!apply_redirection(redirect)) {
      _exit(1);
    }
  }

  execvp(argv[0], argv.data());
  perror("execvp");
  _exit(127);
}
