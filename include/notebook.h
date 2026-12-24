#ifndef NOTEBOOK_H
#define NOTEBOOK_H

#include "entry.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <cstdio>
#include <unistd.h>
#include <sstream>
#include <utility>
#include <vector>

#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>


using namespace ftxui;

class Notebook {
    public:
        enum class StatusCode { kOk, kRetry, kFatal };

        Notebook();
        Notebook::StatusCode NewRecord(const std::string record_title = "Untitled");
        Notebook::StatusCode EditRecord(const std::size_t record_loc);
        StatusCode DeleteRecord(std::size_t record_loc);
        void PrintSimple();
        void PrintRecord(std::size_t record_loc);
        StatusCode Serialize();
        StatusCode Desearalize();

        const std::vector<Entry>& GetRecords() const { return this->entry_list_; }

    private:
        const std::filesystem::path kConfigDirectory { std::filesystem::path(std::getenv("HOME")) / ".config/latte" };
        const std::string kSaveFile { this->kConfigDirectory / "notes.dat" };
        std::vector<Entry> entry_list_ {};

        std::pair<std::string, std::string> GetEditorBuffer(const std::string& str_pipe);
};

#endif