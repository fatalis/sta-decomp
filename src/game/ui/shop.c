#include "game/ui.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
ShopDeal shop_bss_004A3310;

static void ShopProc_BackA(MenuEvent *o);
static void ShopProc_BackB(MenuEvent *o);

void Shop_ConfirmRepair(MenuEvent *ev) {
    s32 id;
    s16 v;
    ItemDefinition *e;
    u8 *q;
    s16 r;

    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawRepair;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
    } else if (ev->buttons & 0x2000) {
        id = shop_bss_004A3310.item;
        v = 0;
        e = Item_GetTable();
        q = Inventory_GetEntry(id);
        if (id == -1) {
            r = -1;
        } else {
            switch (e[id].category) {
            case 1:
                v = e[id].repair_cost;
                break;
            case 2:
                v = e[id].repair_cost;
                break;
            }
            if (q[0] <= 0) {
                r = (100 - q[0]) * (v / 5) * 2;
            } else {
                r = (100 - q[0]) * (v / 5);
            }
        }
        if (PlayerData_Get()->summary.hp > r) {
            shop_bss_004A3310.pending = shop_bss_004A3310.mode;
            shop_draw_bss_004A3320.flags.f.b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
        } else {
            MenuDialog_Init(&shop_bss_004A32E0, 0xA4, 2, ShopProc_BackA, 0, 1.0f);
            MenuDialog_Open(&shop_bss_004A32E0);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
        }
    } else if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_ConfirmHeal(MenuEvent *ev) {
    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawHeal;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
        return;
    }
    if (ev->buttons & 0x2000) {
        if (PlayerData_Get()->summary.hp == PlayerData_Get()->summary.hp_max &&
                PlayerData_Get()->summary.mp == PlayerData_Get()->summary.mp_max) {
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        shop_bss_004A3310.pending = shop_bss_004A3310.mode;
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x67, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_WithdrawQuantity(MenuEvent *ev) {
    s16 n;
    s32 m;
    u8 c;

    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawWithdraw;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
        return;
    }
    if (ev->buttons & 0x80) {
        shop_bss_004A3310.count--;
        if (shop_bss_004A3310.count <= 0) {
            shop_bss_004A3310.count = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        shop_bss_004A3310.count++;
        m = shop_bss_004A3310.count;
        if (Inventory_GetSlot(shop_bss_004A3310.item)->deposit < m) {
            shop_bss_004A3310.count = Inventory_GetSlot(shop_bss_004A3310.item)->deposit;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x2000) {
        n = shop_bss_004A3310.count;
        c = Inventory_GetEntry(shop_bss_004A3310.item)->count;
        if ((s16)n + c > 99) {
            MenuDialog_Init(&shop_bss_004A32E0, 0xA2, 2, ShopProc_BackB, 0, 1.0f);
            MenuDialog_Open(&shop_bss_004A32E0);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        if (n) {
            shop_bss_004A3310.pending = shop_bss_004A3310.mode;
            shop_draw_bss_004A3320.flags.f.b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        Snd_PlaySe(0x68, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_DepositQuantity(MenuEvent *ev) {
    s16 n;
    s32 m;
    u8 c;

    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawDeposit;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
        return;
    }
    if (ev->buttons & 0x80) {
        shop_bss_004A3310.count--;
        if (shop_bss_004A3310.count <= 0) {
            shop_bss_004A3310.count = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        shop_bss_004A3310.count++;
        m = shop_bss_004A3310.count;
        if (Inventory_GetEntry(shop_bss_004A3310.item)->count < m) {
            shop_bss_004A3310.count = Inventory_GetEntry(shop_bss_004A3310.item)->count;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x2000) {
        n = shop_bss_004A3310.count;
        c = Inventory_GetSlot(shop_bss_004A3310.item)->deposit;
        if ((s16)n + c > 99) {
            MenuDialog_Init(&shop_bss_004A32E0, 0xA1, 2, ShopProc_BackB, 0, 1.0f);
            MenuDialog_Open(&shop_bss_004A32E0);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        if (n) {
            shop_bss_004A3310.pending = shop_bss_004A3310.mode;
            shop_draw_bss_004A3320.flags.f.b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        Snd_PlaySe(0x68, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_ConfirmSell(MenuEvent *ev) {
    s32 id;
    ItemDefinition *t;
    s16 m;
    s16 r;

    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawSell;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
        return;
    }
    if (ev->buttons & 0x2000) {
        id = shop_bss_004A3310.item;
        t = Item_GetTable();
        if (Inventory_GetSlot(id)->state == 2) {
            m = 5;
        } else if (Inventory_GetEntry(id)->durability <= 0) {
            m = 1;
        } else {
            m = t[id].sell_price;
        }
        r = PlayerData_GetCunes();
        if (r + shop_bss_004A3310.count * m > 99) {
            MenuDialog_Init(&shop_bss_004A32E0, 0xA5, 2, ShopProc_BackB, 0, 1.0f);
            MenuDialog_Open(&shop_bss_004A32E0);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        shop_bss_004A3310.pending = shop_bss_004A3310.mode;
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x67, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

void Shop_BuyQuantity(MenuEvent *ev) {
    s32 m;
    s32 id;
    ItemDefinition *t;
    s16 k;
    s16 r;

    if (shop_draw_bss_004A3320.flags.f.b4) {
        shop_bss_004A32E0.msg = 0;
        shop_bss_004A32E0.prompt = 3;
        shop_bss_004A32E0.on_draw = ShopDialog_DrawBuy;
        shop_bss_004A32E0.scale = 1.0f;
        shop_bss_004A32E0.on_ready = 0;
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        shop_draw_bss_004A3320.flags.f.b4 = 0;
        shop_draw_bss_004A3320.delay = 10.0f;
        return;
    }
    if (ev->buttons & 0x80) {
        shop_bss_004A3310.count--;
        if (shop_bss_004A3310.count <= 0) {
            shop_bss_004A3310.count = 1;
            return;
        }
        Snd_PlaySe(0x6A, ev->se_volume);
        return;
    }
    if (ev->buttons & 0x20) {
        shop_bss_004A3310.count++;
        m = shop_bss_004A3310.count;
        if (Inventory_GetSlot(shop_bss_004A3310.item)->stock < m) {
            shop_bss_004A3310.count = Inventory_GetSlot(shop_bss_004A3310.item)->stock;
        } else {
            Snd_PlaySe(0x6A, ev->se_volume);
        }
        if (shop_bss_004A3310.count > 99) {
            shop_bss_004A3310.count = 99;
        }
    } else if (ev->buttons & 0x2000) {
        if (shop_bss_004A3310.count + Inventory_GetEntry(shop_bss_004A3310.item)->count > 99) {
            MenuDialog_Init(&shop_bss_004A32E0, 0xA0, 2, ShopProc_BackB, 0, 1.0f);
            MenuDialog_Open(&shop_bss_004A32E0);
            ev->dialog = 1;
            ev->modal = 1;
            Snd_PlaySe(0x6B, ev->se_volume);
            return;
        }
        id = (u16)shop_bss_004A3310.item;
        t = Item_GetTable();
        if (Inventory_GetSlot(id)->state == 2) {
            k = 5;
        } else {
            k = t[id].price;
        }
        r = PlayerData_GetCunes();
        if (!(r < shop_bss_004A3310.count * k)) {
            shop_bss_004A3310.pending = shop_bss_004A3310.mode;
            shop_draw_bss_004A3320.flags.f.b2 = 1;
            Snd_PlaySe(0x67, ev->se_volume);
            return;
        }
        MenuDialog_Init(&shop_bss_004A32E0, 0xA3, 2, ShopProc_BackB, 0, 1.0f);
        MenuDialog_Open(&shop_bss_004A32E0);
        ev->dialog = 1;
        ev->modal = 1;
        Snd_PlaySe(0x6B, ev->se_volume);
    } else if (ev->buttons & 0x4000) {
        shop_draw_bss_004A3320.flags.f.b2 = 1;
        Snd_PlaySe(0x68, ev->se_volume);
    }
}

static void ShopProc_BackA(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        Snd_PlaySe(0x68, o->se_volume);
        o->dialog = 2;
        shop_draw_bss_004A3320.flags.f.b2 = 1;
    }
    o->buttons = 0;
}

static void ShopProc_BackB(MenuEvent *o) {
    if (o->buttons & 0x2000) {
        Snd_PlaySe(0x68, o->se_volume);
        o->dialog = 2;
        shop_draw_bss_004A3320.flags.f.b4 = 1;
    }
    o->buttons = 0;
}

/* .bss */
MenuDialog shop_bss_004A32E0;
