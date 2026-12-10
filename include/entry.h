#ifndef ENTRY_H
#define ENTRY_H

#include <iostream>
#include <array>
#include <span>
#include <string>

class Entry {
    private:
        static constexpr std::size_t kMaxTitleSize = { 64 };
        static constexpr std::size_t kMaxBodySize = { 512 };

        std::array<char, kMaxTitleSize> title_ = {};
        std::array<char, kMaxBodySize> body_ = {};
        
        void CopyToArray(std::span<char> dest, std::string &src);
    
    public:
        void set_title(std::string title) { CopyToArray(this->title_, title); };
        void set_body(std::string body) { CopyToArray(this->body_, body); };
        std::array<char, kMaxTitleSize> get_title() const { return this->title_; }
        std::array<char, kMaxBodySize> get_body() const { return this->body_; }
};

#endif