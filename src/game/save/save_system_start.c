#include "game/data.h"
#include "game/save.h"

extern s32 save_system_start_sbss_002023DC;

s32 SaveSys_GetSlotCount(s32 *o) {
    SaveCard *s;
    s32 i;
    s32 *a;
    s32 k;
    s32 *b;

    k = save_system_step_sbss_002023E4;
    if (save_system_start_sbss_002023B8 == 0) {
        return -1;
    }
    s = &save_cards[k];
    a = &s->empty_files;
    b = &s->files;
    for (i = 0; i < 12; i++, o++) {
        if ((*a >> i) & 1) {
            *o = 2;
        } else if ((*b >> i) & 1) {
            *o = 1;
        } else {
            *o = 0;
        }
    }
    return 0;
}

static inline s32 st_SaveSys_StartRead(void) {
    if (save_cards[save_system_step_sbss_002023E4].present == 0) {
        return 1;
    }
    if (save_cards[save_system_step_sbss_002023E4].formatted != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartRead(s32 arg0_in, s32 arg1_in) {
    u8 **arg0 = (u8 **)arg0_in;
    s32 *arg1 = (s32 *)arg1_in;
    s32 a = save_system_start_sbss_002023DC != 2;
    s32 z = st_SaveSys_StartRead() == 0;
    s32 ok;

    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 2;
    save_cards[save_system_step_sbss_002023E4].request = 2;
    save_cards[save_system_step_sbss_002023E4].status = 2;
    if (arg0 != NULL) {
        *arg0 = save_cards[save_system_step_sbss_002023E4].dir;
    }
    if (arg1 != NULL) {
        *arg1 = save_cards[save_system_step_sbss_002023E4].dir_count;
    }
    return 0;
}

int SaveSys_GetFreeClusters(int index) {
    return save_cards[index].free_clusters;
}

int SaveSys_GetCurFreeClusters(void) {
    return save_cards[save_system_step_sbss_002023E4].free_clusters;
}

int SaveSys_GetRequest(s32 *third) {
    int i = save_system_step_sbss_002023E4;

    if (third) {
        *third = save_cards[i].status;
    }
    return save_cards[i].request;
}

s32 SaveSys_GetCardKind(s32 i) {
    s32 r;

    if (save_cards[i].present == 0) {
        return 1;
    }
    if (save_cards[i].formatted) {
        r = 0;
    } else {
        r = 2;
    }
    return r;
}

s32 SaveSys_IsCardReady(void) {
    s32 r;

    if (save_cards[save_system_step_sbss_002023E4].present == 0) {
        r = 1;
    } else if (save_cards[save_system_step_sbss_002023E4].formatted != 0) {
        r = 0;
    } else {
        r = 2;
    }
    return r;
}

static inline s32 st_SaveSys_StartWrite(void) {
    if (save_cards[save_system_step_sbss_002023E4].present == 0) {
        return 1;
    }
    if (save_cards[save_system_step_sbss_002023E4].formatted != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartWrite(s32 arg0, void *arg1_in, s32 arg2) {
    s32 arg1 = (s32)arg1_in;
    s32 a;
    s32 z;
    s32 ok;

    if (arg0 < -1 || arg0 > 7) {
        return -3;
    }
    a = save_system_start_sbss_002023DC != 2;
    z = st_SaveSys_StartWrite() == 0;
    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    if (!((save_cards[save_system_step_sbss_002023E4].files >> (arg0 + 4)) & 1)) {
        return -2;
    }
    save_system_start_sbss_002023D0 = arg1;
    save_system_step_sbss_002023D4 = arg0;
    save_system_start_sbss_002023CC = arg2;
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 6;
    save_cards[save_system_step_sbss_002023E4].request = 6;
    save_cards[save_system_step_sbss_002023E4].status = 2;
    return 0;
}

static inline s32 st_SaveSys_StartLoad(void) {
    if (save_cards[save_system_step_sbss_002023E4].present == 0) {
        return 1;
    }
    if (save_cards[save_system_step_sbss_002023E4].formatted != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartLoad(s32 a0, void *a1_in, s32 a2) {
    s32 a1 = (s32)a1_in;
    s32 a;
    s32 z;
    s32 ok;
    s32 n;
    s32 lim;

    if (a0 < -1 || a0 > 7) {
        return -3;
    }
    a = save_system_start_sbss_002023DC != 2;
    z = st_SaveSys_StartLoad() == 0;
    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    if (!((save_cards[save_system_step_sbss_002023E4].files >> (a0 + 4)) & 1)) {
        lim = save_cards[save_system_step_sbss_002023E4].free_clusters;
        n = a2 + 0x800;
        if (save_cards[save_system_step_sbss_002023E4].dir_exists == 0) {
            n += 0x15E70;
        }
        if (n >= lim << 10) {
            return -2;
        }
    }
    save_system_start_sbss_002023D0 = a1;
    save_system_step_sbss_002023D4 = a0;
    save_system_start_sbss_002023CC = a2;
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 5;
    save_cards[save_system_step_sbss_002023E4].request = 5;
    save_cards[save_system_step_sbss_002023E4].status = 2;
    return 0;
}

static inline s32 st_SaveSys_StartFormat(void) {
    if (save_cards[save_system_step_sbss_002023E4].present == 0) {
        return 1;
    }
    if (save_cards[save_system_step_sbss_002023E4].formatted != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartFormat(s32 unused0) {
    s32 a = save_system_start_sbss_002023DC != 2;
    s32 z = st_SaveSys_StartFormat() == 0;
    s32 ok;

    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 3;
    save_cards[save_system_step_sbss_002023E4].request = 3;
    save_cards[save_system_step_sbss_002023E4].status = 2;
    return 0;
}
