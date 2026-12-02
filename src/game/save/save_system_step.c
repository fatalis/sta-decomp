#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/libmc.h"
#include "game/save.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .rodata */
/* .bss */
u8 save_system_step_bss_004BCF40[0x3d0];
u8 save_system_step_bss_004BCBC0[0x380];
char save_path_buf[0x40];
/* .bss */
SaveCard save_cards[2];
u8 save_system_step_bss_004BC370[0x10];
s32 save_system_step_sbss_002023D8;
s32 save_system_step_sbss_002023D4;
s32 save_system_start_sbss_002023D0;
s32 save_system_start_sbss_002023CC;
s8 *save_system_step_sbss_002023C8;
s32 save_system_step_sbss_002023C4;
s32 save_system_step_sbss_002023C0;
s32 save_system_step_sbss_002023BC;
s32 save_system_start_sbss_002023B8;
s32 save_system_step_sbss_002023B4;

static void SaveSys_ClassifyEntry(s32 idx, s32 *pa, s32 *pb);

#define FAIL()                                                 \
    {                                                          \
        save_system_step_sbss_002023D8 = -1;                   \
        save_cards[save_system_step_sbss_002023E4].status = 1; \
    }

static inline s32 chk(s32 r) {
    s32 s = save_system_step_sbss_002023D8;

    if (r != 0) {
        if (!(++save_system_step_sbss_002023B4 < 5)) {
            return 2;
        }
        return 1;
    }
    save_system_step_sbss_002023D8 = s + 1;
    save_system_step_sbss_002023B4 = 0;
    return 0;
}

static inline void clean(void) {
    s32 len;
    s32 d;
    s32 i;
    s32 n;
    sceMcTblGetDir *e;

    d = save_system_step_sbss_002023D4;
    e = save_cards[save_system_step_sbss_002023E4].dir;
    n = save_cards[save_system_step_sbss_002023E4].dir_count;
    for (i = 2; i < n; i++) {
        s32 c;

        len = strlen("GAMEDATA");
        if (strncmp((char *)e[i].EntryName, "GAMEDATA", len) == 0) {
            c = e[i].EntryName[len] - '0';
            if (c == d) {
                e[i].FileSizeByte = 0;
            }
        }
    }
    SaveSys_ClassifyEntry(save_system_step_sbss_002023E4,
            &save_cards[save_system_step_sbss_002023E4].files,
            &save_cards[save_system_step_sbss_002023E4].empty_files);
}

void SaveSys_StepSave(s32 arg0) {
    s32 r;
    s32 e;
    s32 r2;
    s32 f, f4;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            save_cards[save_system_step_sbss_002023E4].present = 0;
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        } else if (r == 2) {
            save_cards[save_system_step_sbss_002023E4].present = 1;
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        }
        if (r == 0) {
            save_cards[save_system_step_sbss_002023E4].present = 1;
            r2 = Mc_GetState();
            save_cards[save_system_step_sbss_002023E4].formatted = 1;
            switch (r2) {
            case 3:
                save_cards[save_system_step_sbss_002023E4].formatted = 0;
                break;
            }
        } else {
            save_cards[save_system_step_sbss_002023E4].present = 0;
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        }
        e = *(volatile s32 *)&save_system_step_sbss_002023E4;
        save_cards[e].free_clusters =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_cards[e].unk_00 = 1;
        if (save_cards[e].formatted == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[e].status = 1;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 2:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    "BISLPS-25217", 0, 0xE, save_system_step_bss_004BCBC0)) == 2) {
            FAIL();
            return;
        }
        break;
    case 3:
        r = Mc_GetResult() > 0;
        save_cards[save_system_step_sbss_002023E4].dir_exists = r;
        if (r) {
            sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
            save_system_step_sbss_002023D8 = 8;
        } else {
            sprintf(save_path_buf, "%s", "BISLPS-25217");
            Mc_StartChdir(
                    save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, save_path_buf);
            save_system_step_sbss_002023D8++;
        }
        break;
    case 4:
        if (Mc_GetState() == 0x64) {
            FAIL();
            return;
        }
        if (arg0 != 0) {
            FAIL();
            return;
        }
        save_cards[save_system_step_sbss_002023E4].dir_exists = 1;
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        save_system_step_sbss_002023D8++;
        break;
    case 5:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, 0, 0xE, save_cards[save_system_step_sbss_002023E4].dir)) == 2) {
            FAIL();
            return;
        }
        break;
    case 6:
        if (Mc_GetState() == 0x64) {
            FAIL();
            return;
        }
        if (arg0 != 0) {
            FAIL();
            return;
        }
        e = save_system_step_sbss_002023E4;
        save_cards[e].dir_count = Mc_GetResult();
        SaveSys_ClassifyEntry(e, &save_system_step_sbss_002023C0, &save_cards[e].empty_files);
        save_cards[save_system_step_sbss_002023E4].files = save_system_step_sbss_002023C0;
        save_system_step_sbss_002023D8++;
    case 7:
        f4 = save_system_step_sbss_002023C0 & 4;
        if (!(save_system_step_sbss_002023C0 & 1)) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "BISLPS-25217");
            Mc_StartWriteChecked(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, 0, 0);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 1;
            return;
        }
        if (!f4) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "sta_abyss.ico");
            Mc_StartWrite(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, save_system_step_sbss_002023C8, save_system_step_sbss_002023C4);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 4;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 8:
        if (save_system_step_sbss_002023D4 < 0) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "SYSTEMDATA",
                    save_system_step_sbss_002023D4);
        } else {
            sprintf(save_path_buf, "/%s/%s%d", "BISLPS-25217", "GAMEDATA",
                    save_system_step_sbss_002023D4);
        }
        save_system_step_sbss_002023D8++;
    case 9:
        if (chk(Mc_StartWriteChecked(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, save_system_start_sbss_002023D0,
                    save_system_start_sbss_002023CC)) == 2) {
            FAIL();
            return;
        }
        break;
    case 10:
        r = Mc_GetState();
        if (r != 0x3E) {
            FAIL();
        }
        if (r == 0x64) {
            clean();
            FAIL();
            return;
        }
        if (arg0 != 0) {
            clean();
            FAIL();
            return;
        }
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        save_system_step_sbss_002023D8++;
        break;
    case 11:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, 0, 0xE, save_cards[save_system_step_sbss_002023E4].dir)) == 2) {
            FAIL();
            return;
        }
        break;
    case 12:
        if (!(save_system_step_sbss_002023C0 & 2)) {
            sprintf(save_path_buf, "/%s/icon.sys", "BISLPS-25217");
            Mc_StartWrite(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, save_system_step_bss_004BCF40, 0x3C4);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 2;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 13:
        f = Mc_GetState();
        e = save_system_step_sbss_002023E4;
        save_cards[e].free_clusters = Mc_GetFreeClusters(e, save_system_step_sbss_002023E0);
        save_cards[e].dir_count = Mc_GetResult();
        SaveSys_ClassifyEntry(e, &save_cards[e].files, &save_cards[e].empty_files);
        if (f == 0x64) {
            clean();
            FAIL();
            return;
        }
        if (arg0 != 0) {
            clean();
            FAIL();
            return;
        }
        save_cards[save_system_step_sbss_002023E4].status = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

static inline s32 retry(s32 r) {
    s32 s = save_system_step_sbss_002023D8;

    if (r != 0) {
        if (++save_system_step_sbss_002023B4 >= 5) {
            return 2;
        }
        return 1;
    }
    save_system_step_sbss_002023D8 = s + 1;
    save_system_step_sbss_002023B4 = 0;
    return 0;
}

/* SaveSys_StepLoad only matches reading save_cards through word arrays of its members,
   indexed by port << 8 (the card's offset in words). */
extern s32 save_system_step_bss_004BC384[];
extern s32 save_system_step_bss_004BC388[];
extern s32 save_system_step_bss_004BC394[];
extern s32 save_system_step_bss_004BC39C[];
extern s32 save_system_step_bss_004BC3A0[];
extern s32 save_system_step_bss_004BC740[];

void SaveSys_StepLoad(s32 arg0) {
    s32 r;
    s32 t;
    s32 i;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
        } else if (r == 2) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 1;
            save_system_step_bss_004BC388[t] = 0;
        }
        if (r == 0) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 1;
            save_system_step_bss_004BC388[t] = 1;
        } else {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
        }
        save_system_step_bss_004BC394[t] =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        ((s32 *)save_cards)[t] = 1;
        if (*(s32 *)((s32)save_system_step_bss_004BC388 + t * 4) == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
        } else {
            save_system_step_sbss_002023D8++;
        }
        break;
    case 2:
        if (retry(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    "BISLPS-25217", 0, 0xE, save_system_step_bss_004BCBC0)) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
        }
        break;
    case 3:
        r = Mc_GetResult() > 0;
        save_cards[save_system_step_sbss_002023E4].dir_exists = r;
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217", r);
        save_system_step_sbss_002023D8++;
        break;
    case 4:
        if (retry(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    save_path_buf, 0, 0xE, save_cards[save_system_step_sbss_002023E4].dir)) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
        }
        break;
    case 5:
        Mc_GetState();
        i = save_system_step_sbss_002023E4;
        t = i << 8;
        save_system_step_bss_004BC3A0[t] = Mc_GetResult();
        SaveSys_ClassifyEntry(i, &save_system_step_sbss_002023BC,
                (s32 *)((s32) & ((s32 *)save_cards)[t] + 0x3C4));
        t = save_system_step_sbss_002023E4 << 8;
        save_system_step_bss_004BC740[t] = save_system_step_sbss_002023BC;
        if ((save_system_step_sbss_002023D4 < 0
                            ? (save_system_step_sbss_002023BC & 8) != 0
                            : (save_system_step_sbss_002023BC &
                                      (1 << (save_system_step_sbss_002023D4 + 4))) != 0) == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
            break;
        }
        if (save_system_step_sbss_002023D4 < 0) {
            sprintf(save_path_buf, "/%s/%s", "BISLPS-25217", "SYSTEMDATA",
                    save_system_step_sbss_002023D4);
        } else {
            sprintf(save_path_buf, "/%s/%s%d", "BISLPS-25217", "GAMEDATA",
                    save_system_step_sbss_002023D4);
        }
        save_system_step_sbss_002023D8++;
        break;
    case 6:
        r = *(volatile s32 *)&save_system_start_sbss_002023CC;
        if (retry(Mc_StartReadChecked(save_system_step_sbss_002023E4,
                    save_system_step_sbss_002023E0, (s32)save_path_buf,
                    save_system_start_sbss_002023D0, r)) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
        }
        break;
    case 7:
        r = Mc_GetState();
        if (r == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
        } else if (r == 1) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
        } else if (arg0 != 0) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
        } else {
            save_cards[save_system_step_sbss_002023E4].status = 0;
            save_system_step_sbss_002023D8 = -1;
        }
        break;
    }
}

void SaveSys_StepScan(s32 unused0) {
    s32 r;
    s32 c;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetState();
        save_cards[save_system_step_sbss_002023E4].present = 1;
        save_cards[save_system_step_sbss_002023E4].formatted = 1;
        switch (r) {
        case 3:
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        }
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            save_cards[save_system_step_sbss_002023E4].present = 0;
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        } else if (r == 2) {
            save_cards[save_system_step_sbss_002023E4].present = 1;
            save_cards[save_system_step_sbss_002023E4].formatted = 0;
        }
        save_cards[save_system_step_sbss_002023E4].free_clusters =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_cards[save_system_step_sbss_002023E4].unk_00 = 1;
        if (save_cards[save_system_step_sbss_002023E4].formatted == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
            break;
        }
        Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, "BISLPS-25217",
                0, 0xE, save_system_step_bss_004BCBC0);
        save_system_step_sbss_002023D8++;
        break;
    case 2:
        if (Mc_GetState() == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
            break;
        }
        c = Mc_GetResult() > 0;
        save_cards[save_system_step_sbss_002023E4].dir_exists = c;
        if (c == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].unk_10 = 1;
            save_cards[save_system_step_sbss_002023E4].status = 0;
            break;
        }
        sprintf(save_path_buf, "/%s/*", "BISLPS-25217");
        Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, save_path_buf,
                0, 0xE, save_cards[save_system_step_sbss_002023E4].dir);
        save_system_step_sbss_002023D8++;
        break;
    case 3:
        if (Mc_GetState() == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_cards[save_system_step_sbss_002023E4].status = 1;
            break;
        }
        r = Mc_GetResult();
        save_cards[save_system_step_sbss_002023E4].dir_count = r;
        save_cards[save_system_step_sbss_002023E4].unk_10 = 1;
        SaveSys_ClassifyEntry(save_system_step_sbss_002023E4,
                &save_cards[save_system_step_sbss_002023E4].files,
                &save_cards[save_system_step_sbss_002023E4].empty_files);
        save_cards[save_system_step_sbss_002023E4].status = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

void SaveSys_StepCheckSpace(s32 unused0) {
    s32 r;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E8, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetState();
        if (r == 1) {
            save_cards[save_system_step_sbss_002023E8].present = 0;
            save_cards[save_system_step_sbss_002023E8].formatted = 0;
            save_cards[save_system_step_sbss_002023E8].unk_10 = 0;
            save_cards[save_system_step_sbss_002023E8].dir_count = 0;
            save_cards[save_system_step_sbss_002023E8].files = 0;
            save_cards[save_system_step_sbss_002023E8].empty_files = 0;
        } else if (r == 3 || r == 4 || r == 0x15) {
            save_cards[save_system_step_sbss_002023E8].present = 1;
            save_cards[save_system_step_sbss_002023E8].formatted = 0;
            save_cards[save_system_step_sbss_002023E8].unk_10 = 0;
            save_cards[save_system_step_sbss_002023E8].dir_count = 0;
            save_cards[save_system_step_sbss_002023E8].files = 0;
            save_cards[save_system_step_sbss_002023E8].empty_files = 0;
        } else {
            save_cards[save_system_step_sbss_002023E8].present = 1;
            save_cards[save_system_step_sbss_002023E8].formatted = 1;
        }
        save_cards[save_system_step_sbss_002023E8].free_clusters =
                Mc_GetFreeClusters(save_system_step_sbss_002023E8, save_system_step_sbss_002023E0);
        save_cards[save_system_step_sbss_002023E8].unk_00 = 1;
        save_system_step_sbss_002023D8 = -1;
        save_system_step_sbss_002023E8 = !(save_system_step_sbss_002023E8 != 0);
        break;
    }
}

void SaveSys_StepUnformat(s32 unused0) {
    s32 sp1C;
    s32 temp_11;
    s32 temp_12;

    switch (save_system_step_sbss_002023D8) { /* irregular */
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 1:
        sp1C = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (sp1C < 0) {
            temp_11 = save_system_step_sbss_002023E4;
            save_cards[temp_11].present = 0;
            save_cards[temp_11].formatted = 0;
            save_cards[temp_11].unk_00 = 0;
            save_cards[temp_11].unk_10 = 0;
            save_cards[temp_11].free_clusters = -1;
            save_cards[temp_11].status = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        sceMcUnformat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        sceMcSync(0, 0, &sp1C);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 2:
        temp_12 = save_system_step_sbss_002023E4;
        save_cards[temp_12].present = 1;
        save_cards[temp_12].formatted = 0;
        save_cards[temp_12].unk_10 = 0;
        save_cards[temp_12].dir_count = 0;
        save_cards[temp_12].files = 0;
        save_cards[temp_12].empty_files = 0;
        save_cards[temp_12].status = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

void SaveSys_StepCheckCard(s32 unused0) {
    s32 r;
    s32 t;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 1:
        switch (Mc_GetState()) {
        case 3:
            if (++save_system_step_sbss_002023B4 >= 5) {
                save_system_step_sbss_002023B4 = 0;
                save_system_step_sbss_002023D8 += 1;
            }
            break;
        default:
            t = save_system_step_sbss_002023E4;
            save_cards[t].present = 0;
            save_cards[t].formatted = 0;
            save_cards[t].unk_00 = 0;
            save_cards[t].unk_10 = 0;
            save_cards[t].free_clusters = -1;
            save_cards[t].status = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        break;
    case 2:
        if (Mc_GetCardStatus(save_system_step_sbss_002023E4, 0) < 0) {
            t = save_system_step_sbss_002023E4;
            save_cards[t].present = 0;
            save_cards[t].formatted = 0;
            save_cards[t].unk_00 = 0;
            save_cards[t].unk_10 = 0;
            save_cards[t].free_clusters = -1;
            save_cards[t].status = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        Mc_StartCheck(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 3:
        r = Mc_GetState();
        if (r == 0x32) {
            t = save_system_step_sbss_002023E4;
            save_cards[t].formatted = 0;
            save_system_step_sbss_002023D8 = -1;
            save_cards[t].status = 1;
        } else if (r != 0x33) {
            t = save_system_step_sbss_002023E4;
            save_cards[t].unk_00 = 1;
            save_cards[t].present = 1;
            save_cards[t].formatted = 1;
            save_cards[t].dir_exists = 0;
            save_cards[t].unk_10 = 1;
            save_cards[t].status = 0;
            save_cards[t].dir_count = 0;
            save_cards[t].files = 0;
            save_cards[t].empty_files = 0;
            save_system_step_sbss_002023D8 = -1;
        }
        break;
    }
}

s32 SaveSys_GetPort(void) {
    return save_system_step_sbss_002023E4;
}

s32 SaveSys_SetPort(s32 a) {
    volatile s32 t;

    if (a < 0 || a > 1) {
        return 0;
    }
    t = save_cards[save_system_step_sbss_002023E4].status;
    if (t == 2) {
        return 0;
    }
    save_system_step_sbss_002023E4 = a;
    return 1;
}

static void SaveSys_ClassifyEntry(s32 idx, s32 *pa, s32 *pb) {
    s32 n;
    s32 i;
    s32 a;
    s32 b;
    s32 len;
    s32 z;
    s32 c;

    i = 2;
    a = 0;
    n = save_cards[idx].dir_count;
    b = 0;
    for (; i < n; i++) {
        z = save_cards[idx].dir[i].FileSizeByte == 0;
        if (strcmp(save_cards[idx].dir[i].EntryName, "BISLPS-25217") == 0) {
            a |= 1;
        }
        if (strcmp(save_cards[idx].dir[i].EntryName, "icon.sys") == 0) {
            if (z) {
                b |= 2;
            } else {
                a |= 2;
            }
        }
        if (strcmp(save_cards[idx].dir[i].EntryName, "sta_abyss.ico") == 0) {
            if (z) {
                b |= 4;
            } else {
                a |= 4;
            }
        }
        if (strcmp(save_cards[idx].dir[i].EntryName, "SYSTEMDATA") == 0) {
            if (z) {
                b |= 8;
            } else {
                a |= 8;
            }
        }
        len = strlen("GAMEDATA");
        if (strncmp(save_cards[idx].dir[i].EntryName, "GAMEDATA", len) == 0) {
            c = save_cards[idx].dir[i].EntryName[len] - '0';
            if (z) {
                b |= 1 << (c + 4);
            } else {
                a |= 1 << (c + 4);
            }
        }
    }
    if (pa != NULL) {
        *pa = a;
    }
    if (pb != NULL) {
        *pb = b;
    }
}
