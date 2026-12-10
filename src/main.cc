#include <iostream>

#include "CLI11.hpp"
#include "todo.h"

int main(int argc, char** argv) {
    CLI::App app{"Simple command line todo list"};
    argv = app.ensure_utf8(argv);

    Todo todo_list;
    todo_list.Desearalize();

    app.add_option_function<std::string>("-n,--new", [&todo_list](const std::string& opt) {
        do{} while(todo_list.NewEntry(opt) == Todo::StatusCode::kRetry);

        todo_list.Serialize();
    }, "Creates a new entry with a specified title")
        ->default_str("Untitled")
        ->expected(0, 1);

    app.add_flag("-i,--interactive", [&todo_list](const std::int64_t cli_fl) {
        todo_list.ModeInteractive();

        todo_list.Serialize();
    },"Interactive mode to the todo list application");

    app.add_flag("-s,--simple", [&todo_list](const std::int64_t cli_fl) {
        todo_list.ViewEntries();
    },"Lists all entries with their respective titles and dates");

    CLI11_PARSE(app, argc, argv);

    if(argc <= 1)
        std::cout << app.help() << std::endl;

    return 0;
}