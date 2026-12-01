#include "game/ui.h"

void Menu_RestoreOptions(void) {
    Option_Load(&option_bss_004A1070);
}

void Menu_SaveOptions(void) {
    Option_Store(&option_bss_004A1070);
}
