#ifndef TODO_H
#define TODO_H

#include "entry.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <cstdio>
#include <unistd.h>
#include <vector>

#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/screen/screen.hpp>

using namespace ftxui;

class Todo {
    private:
        const std::filesystem::path kConfigDirectory { std::filesystem::path(std::getenv("HOME")) / ".config/latte" };
        const std::string kSaveFile { this->kConfigDirectory / "notes.dat" };
        enum class Interactive { kNew = 'n', kDelete = 'd', kView = 'v' };
        std::vector<Entry> entry_list_ {};
    
    public:
        Todo();

        enum class StatusCode { kOk, kRetry, kFatal };
        StatusCode NewEntry(std::string entry_title);
        StatusCode DeleteEntry();
        void ViewEntries();
        StatusCode Serialize();
        StatusCode Desearalize();
        void ModeInteractive();
};

#endif