#ifndef TODO_H
#define TODO_H

#include "entry.h"

#include <iostream>
#include <chrono>
#include <format>
#include <limits>
#include <fstream>
#include <vector>

class Todo {
    private:
        enum class Interactive { kNew = 'n', kDelete = 'd', kView = 'v' };
        std::vector<Entry> entry_list_ {};

        auto GetUtc();
    
    public:
        enum class StatusCode { kOk, kRetry, kFatal };
        StatusCode NewEntry();
        StatusCode DeleteEntry();
        void ViewEntries();
        StatusCode Serialize(const std::string& filename);
        StatusCode Desearlize(const std::string& filename);
        void ModeInteractive();
};

#endif