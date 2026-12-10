#ifndef ENTRY_H
#define ENTRY_H

#include <iostream>
#include <array>

class Entry {
    private:
        static constexpr std::size_t kMaxTitleSize = { 64 };
        static constexpr std::size_t kMaxBodySize = { 512 };

        std::array<char, kMaxTitleSize> title = {};
        std::array<char, kMaxBodySize> body = {};
    
};

#endif