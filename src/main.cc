#include <iostream>

#include "CLI11.hpp"
#include "notebook.h"

int main(int argc, char** argv) {
    CLI::App app{"Simple command line notes app"};
    argv = app.ensure_utf8(argv);

    Notebook notebook;
    notebook.Desearalize();

    app.add_option_function<std::string>("-n,--new", [&notebook](const std::string& opt) {
        do{} while(notebook.NewRecord(opt) == Notebook::StatusCode::kRetry);

        notebook.Serialize();
    }, "Creates a new entry with a specified title")
        ->default_str("Untitled")
        ->expected(0, 1);
    
    app.add_option_function<std::size_t>("-d,--delete", [&notebook](const std::size_t& record_loc_opt) {
        notebook.DeleteRecord(record_loc_opt);

        notebook.Serialize();
    }, "Deletes an entry with a specified id");

    app.add_option_function<std::size_t>("-e,--edit", [&notebook](const std::size_t& record_loc_opt) {
        notebook.EditRecord(record_loc_opt);

        notebook.Serialize();
    }, "Edits an entry with a specified id");

    app.add_option_function<std::size_t>("-v, --view", [&notebook](const std::size_t& record_loc_opt) {
        notebook.PrintRecord(record_loc_opt);
    }, "Views an entry with a specified id");

    /*
    app.add_flag("-i,--interactive", [&todo_list](const std::int64_t cli_fl) {
        todo_list.ModeInteractive();

        todo_list.Serialize();
    },"Interactive mode to the todo list application");
    */

    app.add_flag("-s,--simple", [&notebook](const std::int64_t cli_fl) {
        notebook.PrintSimple();
    },"Lists all entries with their respective titles and dates");

    CLI11_PARSE(app, argc, argv);

    if(argc <= 1)
        std::cout << app.help() << std::endl;

    return 0;
} 