#include "todo.h"

auto Todo::GetUtc() {
    try
    {
        return std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()};
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

Todo::StatusCode Todo::NewEntry() {
    Entry new_entry;
    std::cout << "Title: ";
    
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    try {
        std::string buf {};

        if(std::getline(std::cin, buf) && buf.empty()) throw std::runtime_error("Empty input provided.");
        new_entry.set_title(buf);

        buf = '\0';

        std::cout << "Body: ";
        if(std::getline(std::cin, buf) && buf.empty()) throw std::runtime_error("Empty input provided.");
        new_entry.set_body(buf);

        std::string date = std::format("{:%F}", this->GetUtc());
        new_entry.set_date(date);

        this->entry_list_.push_back(new_entry);

        std::cout << "Entry added to list." << std::endl;
    }

    catch(const std::ios_base::failure& e) {
         std::cerr << "Caught: " << e.what() << std::endl;
         return Todo::StatusCode::kFatal;
    }

    catch(const std::runtime_error &e) {
        std::cerr << e.what() << std::endl;
        return Todo::StatusCode::kRetry;
    }

    return Todo::StatusCode::kOk;
}

// As of now only deletes the first entry of the list
Todo::StatusCode Todo::DeleteEntry()
{
    try {
        if(this->entry_list_.begin() == this->entry_list_.end()) 
            throw std::runtime_error("List is empty, nothing to do.");
        
        this->entry_list_.erase(this->entry_list_.begin());
    }

    catch(const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return Todo::StatusCode::kRetry;
    }

    return Todo::StatusCode::kOk;
}

// Refine this later when you get to it
void Todo::ViewEntries() {
    if(this->entry_list_.empty()) {
        std::cout << "List is empty." << std::endl;
        return;
    };

    for(Entry entry: this->entry_list_) {
        std::cout << entry.get_title().data() << ' ' << entry.get_body().data() << std::endl;
    }

    std::cout << std::endl;
}

Todo::StatusCode Todo::Serialize(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if(!file.is_open()) {
        std::cerr << "error: failed to open file for writing." << std::endl;
        return Todo::StatusCode::kFatal;
    }

    const auto& entry_title = entry_list_[0].get_title();
    const auto& entry_body = entry_list_[0].get_body();
    const auto& entry_date = entry_list_[0].get_date();

    file.write(entry_title.data(), static_cast<std::streamsize>(entry_title.size()));
    file.write(entry_body.data(), static_cast<std::streamsize>(entry_body.size()));
    file.write(entry_date.data(), static_cast<std::streamsize>(entry_date.size()));

    file.close();

    return Todo::StatusCode::kOk;
}

Todo::StatusCode Todo::Desearlize(const std::string& filename) {
    std::ifstream infile(filename, std::ios::binary);
    if(!infile.is_open()) {
        std::cerr << "error: failed to open file for reading." << std::endl;
        return Todo::StatusCode::kFatal;
    }

    std::array<char, Entry::kMaxRecordSize> record_buf {};
    std::array<char, Entry::kMaxTitleSize> title_buf {};
    std::array<char, Entry::kMaxBodySize> body_buf {};
    std::array<char, Entry::kMaxDateSize> date_buf {};

    char* base_offset = record_buf.begin();
    char* body_offset = record_buf.begin() + Entry::kMaxTitleSize;
    char* date_offset = body_offset + Entry::kMaxBodySize;

    while(infile.read(record_buf.data(), static_cast<std::streamsize>(record_buf.size()))) {
        std::copy_n(base_offset, Entry::kMaxTitleSize, title_buf.begin());
        std::copy_n(body_offset, Entry::kMaxBodySize, body_buf.begin());
        std::copy_n(date_offset, Entry::kMaxDateSize, date_buf.begin());
    }

    this->entry_list_.push_back(Entry(title_buf, body_buf, date_buf));

    infile.close();

    return Todo::StatusCode::kOk;
}

void Todo::ModeInteractive() {
    char char_buf {};

    do {
        std::cout << "(n = new entry, v = view all, d = delete entry, q = quit): ";

        if(std::cin.get(char_buf)) {
            int next = std::cin.peek();

            if(next != '\n' && next != EOF) {
                std::cerr << "Error: Input must be a single character." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                switch (char_buf)
                {
                case static_cast<char>(Todo::Interactive::kNew):
                    while(this->NewEntry() == Todo::StatusCode::kRetry);
                    break;
                
                case static_cast<char>(Todo::Interactive::kDelete):
                    this->DeleteEntry();
                    break;

                case static_cast<char>(Todo::Interactive::kView):
                    this->ViewEntries();
                    break;
                default:
                    break;
                }
            }
        } 
    } while(char_buf != 'q');
}

