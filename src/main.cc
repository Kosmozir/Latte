#include <iostream>

#include "CLI11.hpp"
#include "todo.h"

int main(int argc, char** argv) {
    CLI::App app{"Simple command line todo list"};
    argv = app.ensure_utf8(argv);

    CLI::Option *fl_new = app.add_flag("-n,--new", "Adds a new entry to the todo list");
    CLI::Option *fl_interactive = app.add_flag("-i,--interactive", "Interactive mode to the todo list application");

    CLI11_PARSE(app, argc, argv);

    Todo todo_list;
    todo_list.Desearlize("test.bin");

    if(static_cast<bool>(*fl_new)) {
        while(todo_list.NewEntry() == Todo::StatusCode::kRetry);
    }

    if(static_cast<bool>(*fl_interactive)) {
        todo_list.ModeInteractive();
    }

    return 0;
}