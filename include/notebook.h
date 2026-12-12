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
#include <vector>

#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/screen/screen.hpp>

using namespace ftxui;

class Notebook {
    public:
        enum class StatusCode { kOk, kRetry, kFatal };

        Notebook();
        StatusCode NewRecord(std::string entry_title);
        StatusCode DeleteRecord(std::size_t record_loc);
        StatusCode EditRecord(std::size_t record_loc);
        void PrintSimple();
        void PrintRecord(std::size_t record_loc);
        StatusCode Serialize();
        StatusCode Desearalize();
        //void ModeInteractive();

    private:
        const std::filesystem::path kConfigDirectory { std::filesystem::path(std::getenv("HOME")) / ".config/latte" };
        const std::string kSaveFile { this->kConfigDirectory / "notes.dat" };
        enum class Interactive { kNew = 'n', kDelete = 'd', kView = 'v' };
        std::vector<Entry> entry_list_ {};

        std::string GetEditorBuffer(std::string str_pipe);
};

#endif