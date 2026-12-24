#include "interactiveui.h"

InteractiveUi::InteractiveUi(Notebook& notebook): notebook_(notebook) {
    this->UpdateRecordTitles();
    this->InitMenu();

    this->menu_record_options_.on_enter = [&] {
        this->screen_.WithRestoredIO([&] {
            if(static_cast<std::size_t>(this->record_menu_selector_) == this->notebook_.GetRecords().size()) {
                this->notebook_.NewRecord("Untitled");
            }
            else {
                this->notebook_.EditRecord(this->record_menu_selector_);
            }

            this->UpdateRecordTitles();
        })();
    };

    this->menu_record_options_.entries_option.transform = [](EntryState state) {
        state.label = (state.active ? "▶ ": "  ") + state.label;
        Element e = text(state.label);

            if(state.active)
                e |= bgcolor(Color::White);

        return e;
    };
    this->records_menu_ = Menu(&this->record_titles_, &this->record_menu_selector_, this->menu_record_options_);

    this->tabs_ = Container::Tab({
        Renderer(this->records_menu_, [&] {
            return hbox({
                hbox({
                    this->records_menu_->Render() | flex,
                    emptyElement() | size(WIDTH, EQUAL, 5)
                }) | borderLight,
                vbox({
                    hflow(paragraph((static_cast<std::size_t>(this->record_menu_selector_) == this->notebook_.GetRecords().size() ? "Add a note": std::format("{}\n{}\nCreated at: {}", this->notebook_.GetRecords().at(record_menu_selector_).GetTitle().data(), this->notebook_.GetRecords().at(record_menu_selector_).GetBody().data(), this->notebook_.GetRecords().at(record_menu_selector_).GetDate().data())))) | flex,
                }) | borderLight | flex,
            }) | flex;
        }),
    }, &this->base_tab_selector_);

    this->container_ = Container::Vertical({
        this->screen_menu_,
        tabs_,
    });

    this->renderer_ = Renderer(this->container_, [&] {
        return vbox({
            this->screen_menu_->Render(),
            separator(),
            this->tabs_->Render()
        }) | borderLight;
    });
}

void InteractiveUi::Loop() {
    this->screen_.Loop(this->renderer_);
}

// Main top menu ui
void InteractiveUi::InitMenu() {
    this->base_menu_options_.on_enter = [&] {
        this->base_tab_selector_ = this->base_menu_selector_;
        
        switch (this->base_tab_selector_)
        {
        case 0:
            this->UpdateRecordTitles();
            break;
        case 1:
            this->screen_.Exit();
            break;
        
        default:
            break;
        }
    };

    this->screen_menu_ = Menu(&this->kMenuEntries, &this->base_menu_selector_, this->base_menu_options_);
}

void InteractiveUi::UpdateRecordTitles() {
    this->record_titles_.clear();
    
    for(const Entry& entry: this->notebook_.GetRecords()) {
        this->record_titles_.push_back(entry.GetTitle().data());
    }

    this->record_titles_.push_back("New Note [+]");
}