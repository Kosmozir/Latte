#include "entry.h"

void Entry::CopyToArray(std::span<char> dest, std::string &src) {
    if(src.size() >= dest.size()) {
        throw std::runtime_error("Destination std::array is too small to perform copy.\n");
    }

    std::copy(src.begin(), src.end(), dest.begin());
    std::fill(dest.begin() + src.size(), dest.end(), '\0');

}

void Entry::SetDate() {
    try
    {
        const auto now = std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()};
        std::string date_fmt = std::format("{:%F} {:%H:%M}", now, now);

        this->CopyToArray(this->date_, date_fmt);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

 void Entry::SetRawRecord(std::array<char, kMaxTitleSize + kMaxBodySize> raw_record) {
    char* base_offset { raw_record.begin() };
    char* body_offset { base_offset + this->kMaxTitleSize };

    std::copy_n(base_offset, this->kMaxTitleSize, this->title_.begin());
    std::copy_n(body_offset, this->kMaxBodySize, this->body_.begin());
 }