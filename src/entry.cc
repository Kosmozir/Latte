#include "entry.h"

// TODO: work on logic that either loops back to ask for another input or return where it wont create a new entry

void Entry::CopyToArray(std::span<char> dest, std::string &src) {
    if(src.size() >= dest.size()) {
        throw std::runtime_error("Destination std::array is too small to perform copy.\n");
    }

    std::copy(src.begin(), src.end(), dest.begin());
    std::fill(dest.begin() + src.size(), dest.end(), '\0');

}

Entry::Entry(std::array<char, kMaxTitleSize> title, std::array<char, kMaxBodySize> body, std::array<char, kMaxDateSize> date) {
    this->title_ = title;
    this->body_ = body;
    this->date_ = date;
}