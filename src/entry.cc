#include "entry.h"

void Entry::CopyToArray(std::span<char> dest, std::string &src) {
    try {
        if(src.size() >= dest.size()) {
            throw std::runtime_error("Destination std::array is too small to perform copy.\n");
        }

        std::copy(src.begin(), src.end(), dest.begin());
        std::fill(dest.begin() + src.size(), dest.end(), '\0');
    }

    catch(const std::runtime_error &e) {
        std::cerr << "Caught: " << e.what() << std::endl;
    }
}