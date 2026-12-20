#include "interactiveui.h"

InteractiveUi::InteractiveUi(Notebook& notebook): notebook_(notebook) {
    this->UpdateRecordTitles();
    this->InitMenu();

    this->menu_record_options_.on_enter = [&] {
        this->screen_.WithRestoredIO([&] {
            this->notebook_.EditRecord(this->record_menu_selector_);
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

    this->entry_input_options_.multiline = false;
    this->entry_input_options_.on_enter = [&] {
        this->notebook_.NewRecord(this->entry_title_);
        this->UpdateRecordTitles();
    };
    this->input_entry_ = Input(&this->entry_title_, this->entry_input_options_);

    this->tabs_ = Container::Tab({
        Renderer(this->records_menu_, [&] {
            return hbox({
                hbox({
                    this->records_menu_->Render() | flex,
                    emptyElement() | size(WIDTH, EQUAL, 5)
                }) | borderLight,
                vbox({
                    hflow(paragraph(std::format("{}\n{}", this->notebook_.get_records().at(record_menu_selector_).GetTitle().data(), this->notebook_.get_records().at(record_menu_selector_).GetBody().data())) | flex),
                }) | borderLight | flex,
            }) | flex;
        }),

        Renderer(this->input_entry_, [&] {
            return vbox({
                hbox({
                    text("Title:"),
                    this->input_entry_->Render(),
                }),
            });
        })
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
        case 2:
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
    
    for(Entry entry: this->notebook_.get_records()) {
        this->record_titles_.push_back(entry.GetTitle().data());
    }
}