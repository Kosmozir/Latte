#ifndef ENTRY_H
#define ENTRY_H

#include <iostream>
#include <array>
#include <span>
#include <string>

class Entry {
    public:
        static constexpr std::size_t kMaxTitleSize { 64 };
        static constexpr std::size_t kMaxBodySize { 256 };
        static constexpr std::size_t kMaxDateSize { 16 };

        Entry() {}
        Entry(std::array<char, kMaxTitleSize> title, std::array<char, kMaxBodySize> body, std::array<char, kMaxDateSize> date);

        static constexpr std::size_t kMaxRecordSize { kMaxTitleSize + kMaxBodySize + kMaxDateSize };

        void set_title(std::string title) { CopyToArray(this->title_, title); };
        void set_body(std::string body) { CopyToArray(this->body_, body); };
        void set_date(std::string date) { CopyToArray(this->date_, date); }

        std::array<char, kMaxTitleSize> get_title() const { return this->title_; }
        std::array<char, kMaxBodySize> get_body() const { return this->body_; }
        std::array<char, kMaxDateSize> get_date() const { return this->date_; }

    private:
        std::array<char, kMaxTitleSize> title_ {};
        std::array<char, kMaxBodySize> body_ {};
        std::array<char, kMaxDateSize> date_ {};
        
        void CopyToArray(std::span<char> dest, std::string &src);
};

#endif