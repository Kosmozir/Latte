#include "notebook.h"

Notebook::Notebook() {
    try {
        std::filesystem::create_directories(this->kConfigDirectory);
    }
    catch(std::filesystem::filesystem_error &e) {
        std::cerr << "failed to create directory: " << e.what() << std::endl;
        exit(static_cast<int>(Notebook::StatusCode::kFatal));
    }
}

// Plan to change return type to status code and rewrite logic to better fit it
std::string Notebook::GetEditorBuffer(std::string str_pipe = "\0") {
    std::string tmp_file_path { "/tmp/.out." + std::to_string(getpid()) };

    std::ofstream write_fd(tmp_file_path);
    if(!write_fd)
        std::cerr << "error: cannot open temporary file for writing to buffer." << std::endl;

    write_fd << str_pipe;
    write_fd.close();

    std::string cmd { "/bin/nano " + tmp_file_path };
    system(cmd.c_str());

    std::string body {};

    std::ifstream read_fd(tmp_file_path);
    if(read_fd.is_open()) {
        std::string content {};

        body = { std::istreambuf_iterator<char>(read_fd), std::istreambuf_iterator<char>() };
        read_fd.close();
    }

    unlink(tmp_file_path.c_str());

    return body;
}

Notebook::StatusCode Notebook::NewRecord(std::string entry_title = "Untitled") {
    Entry new_entry;
    new_entry.set_title(entry_title);
    new_entry.set_body(this->GetEditorBuffer());

    this->entry_list_.push_back(new_entry);

    return Notebook::StatusCode::kOk;
}

// As of now only deletes the first entry of the list
Notebook::StatusCode Notebook::DeleteRecord(std::size_t record_loc) {
    try {
        if(this->entry_list_.begin() == this->entry_list_.end()) 
            throw std::runtime_error("List is empty, nothing to do.");
        
        this->entry_list_.erase(this->entry_list_.begin() + record_loc);
    }

    catch(const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return Notebook::StatusCode::kRetry;
    }

    catch(const std::out_of_range& e) {
        std::cerr << "Failed to delete, note does not exist." << std::endl;
        return Notebook::StatusCode::kRetry;
    }

    return Notebook::StatusCode::kOk;
}

Notebook::StatusCode Notebook::EditRecord(std::size_t record_loc) {
    try {
        this->entry_list_.at(record_loc).set_body(this->GetEditorBuffer(this->entry_list_.at(record_loc).get_body().data()));
    }

    catch(const std::out_of_range& e) {
        std::cout << "Specified note does not exist." << std::endl;
    }

    return Notebook::StatusCode::kOk;
}

void Notebook::PrintSimple() {
    if(this->entry_list_.empty()) {
        std::cout << "List is empty." << std::endl;
        return;
    };

    std::vector<std::vector<std::string>> table_data {};

    for(std::size_t itr = 0; itr < this->entry_list_.size(); itr++) {
        table_data.push_back({ this->entry_list_.at(itr).get_title().data(), " ", this->entry_list_.at(itr).get_date().data(), std::to_string(itr) });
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

void Notebook::PrintRecord(std::size_t record_loc) {
    try {
        std::cout << this->entry_list_.at(record_loc).get_body().data() << std::endl;
    }

    catch(const std::out_of_range& e) {
        std::cout << "Specified note does not exist." << std::endl;
    }
}

Notebook::StatusCode Notebook::Serialize() {
    std::ofstream file(this->kSaveFile, std::ios::binary);
    if(!file.is_open()) {
        std::cerr << "error: failed to open file for writing." << std::endl;
        return Notebook::StatusCode::kFatal;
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

    return Notebook::StatusCode::kOk;
}

Notebook::StatusCode Notebook::Desearalize() {
    std::ifstream infile(this->kSaveFile, std::ios::binary);
    if(!infile.is_open()) {
        std::cerr << "error: failed to open file for reading." << std::endl;
        return Notebook::StatusCode::kFatal;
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

    return Notebook::StatusCode::kOk;
}

/*
void Notebook::ModeInteractive() {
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
*/
