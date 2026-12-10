#ifndef ENTRY_H
#define ENTRY_H

#include <array>
#include <chrono>
#include <format>
#include <iostream>
#include <span>
#include <string>

class Entry {
    public:
        static constexpr std::size_t kMaxTitleSize { 256 };
        static constexpr std::size_t kMaxBodySize { 3584 };
        static constexpr std::size_t kMaxDateSize { 256 };

        Entry() { this->SetUtc(); }
        Entry(std::array<char, kMaxTitleSize> title, std::array<char, kMaxBodySize> body, std::array<char, kMaxDateSize> date):
            title_{ title }, body_{ body }, date_{ date } {};

        static constexpr std::size_t kMaxRecordSize { kMaxTitleSize + kMaxBodySize + kMaxDateSize };
        void SetUtc();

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