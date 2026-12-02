#include "game/ui.h"

void Menu_RestoreOptions(void) {
    Option_Load(&option_edit);
}

void Menu_SaveOptions(void) {
    Option_Store(&option_edit);
}
