#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

std::vector<std::string> read_command() {
    std::vector<std::string> command;
    std::string word;

    char c;
    while (true) {
        std::cin.get(c);

        if (c == ' ') {
            if (word.empty()) {
                continue;
            }
            command.push_back(word);
            word.clear();
            continue;
        }

        if (c == '\n') {
            command.push_back(word);
            break;
        }

        word.push_back(c);
    }
    return command;
}

int main() {
    while (true) {
        std::cout << "> ";
        std::vector<std::string> command_line = read_command();

        if (command_line.size() == 1) {
            if (command_line[0] == "exit") {
                break;
            }
        }

        int pid = fork();

        if (pid == 0) {
            std::vector<char *> args = {};
            args.reserve(command_line.size());
            for (std::string &word : command_line) {
                args.push_back(word.data());
            }
            args.push_back(nullptr);

            execvp(args[0], args.data());
            int child_error = errno;
            if (child_error == 2) {
                _exit(127);
            }
            _exit(126);
        }

        int result;
        waitpid(pid, &result, 0);
        if (WIFEXITED(result)) {
            int exit_code = WEXITSTATUS(result);
            if (exit_code == 0) {
                continue;
            }
            if (exit_code == 127) {
                std::cerr << "command not found" << '\n';
            } else {
                std::cerr << "Exit code: " << exit_code << '\n';
            }
        } else {
            std::cerr << "child killed by other process" << '\n';
        }
    }

    return 0;
}
