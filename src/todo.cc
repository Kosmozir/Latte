#include "todo.h"

Todo::Todo() {
    try {
        std::filesystem::create_directories(this->kConfigDirectory);
    }
    catch(std::filesystem::filesystem_error &e) {
        std::cerr << "failed to create directory: " << e.what() << std::endl;
        exit(static_cast<int>(Todo::StatusCode::kFatal));
    }
}

Todo::StatusCode Todo::NewEntry(std::string entry_title = "Undefined") {
    std::string tmp_fd { "/tmp/.out." + std::to_string(getpid()) };
    std::string cmd { "/usr/bin/nano " + tmp_fd };
    system(cmd.c_str());

    std::ifstream tmp_read(tmp_fd);
    if(tmp_read.is_open()) {
        Entry new_entry;
        std::string content {};
        std::getline(tmp_read, content);
        
        new_entry.set_title(entry_title);
        new_entry.set_body(content);
        
        this->entry_list_.push_back(new_entry);

        tmp_read.close();
    }

    unlink(tmp_fd.c_str());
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

    std::vector<std::vector<std::string>> table_data {};

    for(Entry entry: this->entry_list_) {
        table_data.push_back({entry.get_title().data(), " ",entry.get_date().data()});
    }

    auto table = Table(table_data);
    table.SelectRow(0).Separator(EMPTY);
    table.SelectColumn(2).DecorateCells(align_right);

    auto document = table.Render();
    auto screen = Screen::Create(Dimension::Fit(document, true));
    Render(screen, document);
    screen.Print();

    std::cout << std::endl;
}

Todo::StatusCode Todo::Serialize() {
    std::ofstream file(this->kSaveFile, std::ios::binary);
    if(!file.is_open()) {
        std::cerr << "error: failed to open file for writing." << std::endl;
        return Todo::StatusCode::kFatal;
    }

    std::size_t max_size = this->entry_list_.size() * Entry::kMaxRecordSize;
    auto max_record = std::make_unique<char[]>(max_size);

    for(std::size_t it {0}; it < this->entry_list_.size(); it++) {
        std::array<char, Entry::kMaxRecordSize> record_buf {};

        char* base_offset = record_buf.begin();
        char* body_offset = base_offset + Entry::kMaxTitleSize;
        char* date_offset = body_offset + Entry::kMaxBodySize;

        std::copy_n(this->entry_list_[it].get_title().begin(), Entry::kMaxTitleSize, base_offset);
        std::copy_n(this->entry_list_[it].get_body().begin(), Entry::kMaxBodySize, body_offset);
        std::copy_n(this->entry_list_[it].get_date().begin(), Entry::kMaxDateSize, date_offset);

        std::copy_n(record_buf.begin(), Entry::kMaxRecordSize, max_record.get() + (it * Entry::kMaxRecordSize));
    }

    file.write(max_record.get(), static_cast<std::streamsize>(max_size));

    file.close();

    return Todo::StatusCode::kOk;
}

Todo::StatusCode Todo::Desearalize() {
    std::ifstream infile(this->kSaveFile, std::ios::binary);
    if(!infile.is_open()) {
        std::cerr << "error: failed to open file for reading." << std::endl;
        return Todo::StatusCode::kFatal;
    }

    std::array<char, Entry::kMaxRecordSize> record_buf {};
    std::array<char, Entry::kMaxTitleSize> title_buf {};
    std::array<char, Entry::kMaxBodySize> body_buf {};
    std::array<char, Entry::kMaxDateSize> date_buf {};

    while(infile.read(record_buf.data(), static_cast<std::streamsize>(record_buf.size()))) {
        char* base_offset = record_buf.begin();
        char* body_offset = record_buf.begin() + Entry::kMaxTitleSize;
        char* date_offset = body_offset + Entry::kMaxBodySize;

        std::copy_n(base_offset, Entry::kMaxTitleSize, title_buf.begin());
        std::copy_n(body_offset, Entry::kMaxBodySize, body_buf.begin());
        std::copy_n(date_offset, Entry::kMaxDateSize, date_buf.begin());

        this->entry_list_.push_back(Entry(title_buf, body_buf, date_buf));
    }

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

