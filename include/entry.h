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
        static constexpr std::size_t kMaxRecordSize { kMaxTitleSize + kMaxBodySize + kMaxDateSize };

        Entry() { this->SetDate(); }
        Entry(std::array<char, kMaxTitleSize> title, std::array<char, kMaxBodySize> body, std::array<char, kMaxDateSize> date):
            title_{ title }, body_{ body }, date_{ date } {};

        void SetTitle(std::string title) { CopyToArray(this->title_, title); }
        void SetBody(std::string body) { CopyToArray(this->body_, body); }
        void SetDate();
        void SetDate(std::string date) { CopyToArray(this->date_, date); }
        void SetRawRecord(std::array<char, kMaxTitleSize + kMaxBodySize> raw_record);

        std::array<char, kMaxTitleSize> GetTitle() const& { return this->title_; }
        std::array<char, kMaxBodySize> GetBody() const& { return this->body_; }
        std::array<char, kMaxDateSize> GetDate() const& { return this->date_; }

    private:
        std::array<char, kMaxTitleSize> title_ {};
        std::array<char, kMaxBodySize> body_ {};
        std::array<char, kMaxDateSize> date_ {};
        
        void CopyToArray(std::span<char> dest, std::string &src);
};

#endif