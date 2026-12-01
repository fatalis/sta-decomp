#include "m2c.h"
#include "game/ui.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"

typedef struct {
    u8 p : 2;
    u8 v : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} B;

extern MenuDialog shop_bss_004A32E0;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
u16 shop_bss_004A3310[0x8];

extern s32 shop_bss_004A3328[];
extern B shop_bss_004A332C[];

static void ShopProc_BackA(MenuEvent *o);
static void ShopProc_BackB(MenuEvent *o);

void Shop_ConfirmRepair(MenuEvent *ev) {
    s32 id;
    s16 v;
    ItemDefinition *e;
    u8 *q;
    s16 r;

    if (shop_bss_004A332C[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = Notify_DrawItemGet;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        shop_bss_004A332C[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
    } else if (ev->buttons & 0x2000) {
        id = shop_bss_004A3310[0];
        v = 0;
        e = Item_GetTable();
        q = Inventory_GetEntry(id);
        if (id == -1) {
            r = -1;
        } else {
            switch (e[id].category) {
            case 1:
                v = e[id].unk_3D;
                break;
            case 2:
                v = e[id].unk_3D;
                break;
            }
            if (q[0] <= 0) {
                r = (100 - q[0]) * (v / 5) * 2;
            } else {
                r = (100 - q[0]) * (v / 5);
            }
        }
        if (PlayerData_Get()->summary.hp > r) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            shop_bss_004A332C[0].v = 1;
            Snd_PlaySe(0x67, ev->se_volume);
        } else {
            MenuProc_Set(&shop_bss_004A32E0, 0xA4, 2, ShopProc_BackA, 0, 1.0f);
            MenuProc_Run(&shop_bss_004A32E0);
            ev->unk_A = 1;
            ev->unk_B = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
        }
    } else if (ev->buttons & 0x4000) {
        shop_bss_004A332C[0].v = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_ConfirmHeal(MenuEvent *ev) {
    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = (void *)Notify_DrawItemName;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (ev->buttons & 0x2000) {
        if (PlayerData_Get()->summary.hp == PlayerData_Get()->summary.hp_max &&
                PlayerData_Get()->summary.mp == PlayerData_Get()->summary.mp_max) {
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        shop_bss_004A3318[0] = shop_bss_004A331C[0];
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x67, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_WithdrawQuantity(MenuEvent *ev) {
    s16 n;
    s32 m;
    u8 c;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = (void *)Notify_DrawItemCount;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (ev->buttons & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (Inventory_GetSlot(shop_bss_004A3310[0])->deposit < m) {
            D_004A3312[0] = Inventory_GetSlot(shop_bss_004A3310[0])->deposit;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x2000) {
        n = D_004A3312[0];
        c = Inventory_GetEntry(shop_bss_004A3310[0])->count;
        if ((s16)n + c > 99) {
            MenuProc_Set(&shop_bss_004A32E0, 0xA2, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(&shop_bss_004A32E0);
            ev->unk_A = 1;
            ev->unk_B = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        if (n) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        Snd_PlaySe(0x68, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_DepositQuantity(MenuEvent *ev) {
    s16 n;
    s32 m;
    u8 c;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = (void *)Notify_DrawItemCountB;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (ev->buttons & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (Inventory_GetEntry(shop_bss_004A3310[0])->count < m) {
            D_004A3312[0] = Inventory_GetEntry(shop_bss_004A3310[0])->count;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x2000) {
        n = D_004A3312[0];
        c = Inventory_GetSlot(shop_bss_004A3310[0])->deposit;
        if ((s16)n + c > 99) {
            MenuProc_Set(&shop_bss_004A32E0, 0xA1, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(&shop_bss_004A32E0);
            ev->unk_A = 1;
            ev->unk_B = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        if (n) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        Snd_PlaySe(0x68, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_ConfirmSell(MenuEvent *ev) {
    s32 id;
    ItemDefinition *t;
    s16 m;
    s16 r;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = (void *)Notify_DrawGold;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (ev->buttons & 0x2000) {
        id = shop_bss_004A3310[0];
        t = Item_GetTable();
        if (Inventory_GetSlot(id)->state == 2) {
            m = 5;
        } else if (Inventory_GetEntry(id)->durability <= 0) {
            m = 1;
        } else {
            m = t[id].unk_07;
        }
        r = PlayerData_GetCunes();
        if (r + D_004A3312[0] * m > 99) {
            MenuProc_Set(&shop_bss_004A32E0, 0xA5, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(&shop_bss_004A32E0);
            ev->unk_A = 1;
            ev->unk_B = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        shop_bss_004A3318[0] = shop_bss_004A331C[0];
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x67, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_BuyQuantity(MenuEvent *ev) {
    s32 m;
    s32 id;
    ItemDefinition *t;
    s16 k;
    s16 r;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = (void *)Notify_DrawItemGold;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (ev->buttons & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (Inventory_GetSlot(shop_bss_004A3310[0])->stock < m) {
            D_004A3312[0] = Inventory_GetSlot(shop_bss_004A3310[0])->stock;
        } else {
            Snd_PlaySe(0x6A, ev->se_volume);
        }
        if (D_004A3312[0] > 99) {
            D_004A3312[0] = 99;
        }
    } else if (ev->buttons & 0x2000) {
        if (D_004A3312[0] + Inventory_GetEntry(shop_bss_004A3310[0])->count > 99) {
            MenuProc_Set(&shop_bss_004A32E0, 0xA0, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(&shop_bss_004A32E0);
            ev->unk_A = 1;
            ev->unk_B = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        id = (u16)shop_bss_004A3310[0];
        t = Item_GetTable();
        if (Inventory_GetSlot(id)->state == 2) {
            k = 5;
        } else {
            k = t[id].unk_06;
        }
        r = PlayerData_GetCunes();
        if (!(r < D_004A3312[0] * k)) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        MenuProc_Set(&shop_bss_004A32E0, 0xA3, 2, ShopProc_BackB, 0, 1.0f);
        MenuProc_Run(&shop_bss_004A32E0);
        ev->unk_A = 1;
        ev->unk_B = 1;
        Snd_PlaySe(0x6B, ev->se_volume);
    } else if (ev->buttons & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

static void ShopProc_BackA(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        Snd_PlaySe(0x68, o->se_volume);
        o->unk_A = 2;
        ((Rec10 *)shop_bss_004A332C)->f = 1;
    }
    o->buttons = 0;
}

static void ShopProc_BackB(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        Snd_PlaySe(0x68, o->se_volume);
        o->unk_A = 2;
        ((Rec10G *)shop_bss_004A332C)->f = 1;
    }
    o->buttons = 0;
}

/* .bss */
MenuDialog shop_bss_004A32E0;
