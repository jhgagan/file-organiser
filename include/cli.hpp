#pragma once                // makes sure a header file is only loaded once by the compiler even if we have multiple includes for the same header file
#include <optional>
#include <string>

// hard set of commands that the user might use
enum class Command {
Run,
Search, 
Recent, 
Undo, 
Help, 
Invalid
};

// This is a single structure that will hold all the user typed command details
struct CliOptions{
    Command command = Command::Invalid;
    bool dry_run = false;
    std::string query;
    int recent_limit = 10;
    bool undo_last_batch = false;
    std::optional<int> undo_move_id;
    std::string error_message;
};

// A funtion declaration
CliOptions parse_args(int argc, char* argv[]);
void print_usage();