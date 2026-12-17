#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

void child_command(int pid, std::vector<std::string> &command_line) {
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
}

std::vector<std::vector<std::string>> interpret_line() {
    std::string line;
    std::getline(std::cin, line);

    std::vector<std::vector<std::string>> commands;
    std::vector<std::string> command;
    std::string word;

    std::unordered_map<char, int> operator_count;

    for (char c : line) {
        if (c == ' ') {
            if (word.empty()) {
                continue;
            }
            if (word == "&&") {
                commands.push_back(command);
                command.clear();
                word.clear();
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
    command.push_back(word);
    commands.push_back(command);

    return commands;
}

int process_command(std::vector<std::string> command_line) {
    int pid = fork();
    child_command(pid, command_line);

    int result;
    waitpid(pid, &result, 0);
    if (WIFEXITED(result)) {
        int exit_code = WEXITSTATUS(result);
        return exit_code;
    }

    int exit_code = WTERMSIG(result);
    std::cerr << "child killed by other process" << '\n';
    return exit_code;
}

int main() {
    bool stop_program = false;
    while (true) {
        if (stop_program) {
            break;
        }

        std::cout << "> ";
        std::vector<std::vector<std::string>> commands = interpret_line();

        for (std::vector<std::string> command : commands) {
            if (command.size() == 1 && command[0] == "exit") {
                stop_program = true;
                break;
            }
            int exit_code = process_command(command);
            if (exit_code == 0) {
                continue;
            }
            if (exit_code == 127) {
                std::cerr << "command not found" << '\n';
            } else {
                std::cerr << "Exit code: " << exit_code << '\n';
            }
        }
    }
    return 0;
}