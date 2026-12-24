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
std::pair<std::string, std::string> Notebook::GetEditorBuffer(const std::string& str_pipe) {
    char tmp_file_path[] { "/tmp/.out.XXXXXX" };
    int fd { mkstemp(tmp_file_path) };
    close(fd);

    std::ofstream write_fd(tmp_file_path);
    if(!write_fd)
        std::cerr << "error: cannot open temporary file for writing to buffer." << std::endl;

    write_fd << str_pipe;
    write_fd.close();

    std::string cmd { "/bin/nano " + std::string(tmp_file_path) };
    std::system(cmd.c_str());

    std::string record_title_buf {};
    std::string record_body_buf {};

    std::ifstream read_fd(tmp_file_path);
    if(read_fd.is_open()) {
        std::getline(read_fd, record_title_buf);

        record_body_buf = { std::istreambuf_iterator<char>(read_fd), std::istreambuf_iterator<char>() };
        read_fd.close();
    }

    unlink(tmp_file_path);
    
    return { record_title_buf, record_body_buf };
}

Notebook::StatusCode Notebook::DeleteRecord(std::size_t record_loc) {
    try {
        if(this->entry_list_.begin() == this->entry_list_.end()) {
            throw std::runtime_error("List is empty, nothing to do.");
        }
        
        if(record_loc >= this->entry_list_.size()) {
            throw std::runtime_error("error: specified note is out of range.");
        }
            
        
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

Notebook::StatusCode Notebook::NewRecord(const std::string record_title) {
    Entry new_entry;
    auto [new_entry_title, new_entry_body] = this->GetEditorBuffer(record_title);

    try {
        new_entry.SetTitle(new_entry_title);
        new_entry.SetBody(new_entry_body);

        this->entry_list_.push_back(new_entry);
    }
    catch(const std::runtime_error& e) {
        std::cerr << "error: could not make a new note, too large." << std::endl;
        return Notebook::StatusCode::kFatal;
    }

    return Notebook::StatusCode::kOk;
}

Notebook::StatusCode Notebook::EditRecord(const std::size_t record_loc) {
    try {
        const std::string& current_title = this->entry_list_.at(record_loc).GetTitle().data();
        const std::string& current_body = this->entry_list_.at(record_loc).GetBody().data();

        auto [edited_title, edited_body] = this->GetEditorBuffer(std::format("{}\n{}", current_title, current_body));

        this->entry_list_.at(record_loc).SetTitle(edited_title);
        this->entry_list_.at(record_loc).SetBody(edited_body);
    }
    catch(const std::out_of_range& e) {
        std::cerr << "error: could not find note." << std::endl;
        return Notebook::StatusCode::kFatal;
    }

    catch(const std::runtime_error& e) {
        std::cerr << "error: could not edit note, too large." << std::endl;
        return Notebook::StatusCode::kFatal;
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
        table_data.push_back({ this->entry_list_.at(itr).GetTitle().data(), " ", this->entry_list_.at(itr).GetDate().data(), std::to_string(itr) });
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
        std::cout << this->entry_list_.at(record_loc).GetBody().data() << std::endl;
    }

    catch(const std::out_of_range& e) {
        std::cout << "Specified note does not exist." << std::endl;
    }
}

Notebook::StatusCode Notebook::Serialize() {
    std::ofstream file(this->kSaveFile, std::ios::binary);

    std::filesystem::permissions(
        this->kSaveFile,
        std::filesystem::perms::owner_read | std::filesystem::perms::owner_write,
        std::filesystem::perm_options::replace
    );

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

        std::copy_n(this->entry_list_[it].GetTitle().begin(), Entry::kMaxTitleSize, base_offset);
        std::copy_n(this->entry_list_[it].GetBody().begin(), Entry::kMaxBodySize, body_offset);
        std::copy_n(this->entry_list_[it].GetDate().begin(), Entry::kMaxDateSize, date_offset);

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