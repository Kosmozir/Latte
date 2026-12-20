#ifndef INTERACTIVEUI_H
#define INTERACTIVEUI_H

#include "notebook.h"
#include "entry.h"

#include <format>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/table.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>

using namespace ftxui;

class InteractiveUi {
    private:
        Notebook& notebook_;
        App screen_ { App::Fullscreen() };

        // ftxui base components
        Component screen_menu_ { nullptr };
        Component tabs_ { nullptr };
        Component container_ { nullptr };
        Component renderer_ { nullptr };
        
        // ftxui menu
        const std::vector<std::string> kMenuEntries { "Notes", "New Note", "Quit" };
        MenuOption base_menu_options_ { MenuOption::Horizontal() };

        int base_menu_selector_ { 0 };
        int base_tab_selector_ { 0 };

        // ftxui record selector
        Component records_menu_ { nullptr };
        std::vector<std::string> record_titles_ {};
        MenuOption menu_record_options_ { MenuOption() };
        int record_menu_selector_ { 0 };

        // New Entry Components
        std::string entry_title_ {};
        Component input_entry_ { nullptr };
        InputOption entry_input_options_ {};

        void InitMenu();
        void UpdateRecordTitles();
    public:
        InteractiveUi(Notebook& notebook);
        ~InteractiveUi() { std::cout << "\033[2J\033[H" << std::flush; }
        void Loop();
};

#endif 