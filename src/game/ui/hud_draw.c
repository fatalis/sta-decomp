#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/stdio.h"
#include "game/gfx.h"

const s16 hud_equip_slot_ids[7] = { 2, 3, 6, 5, 4, 1, 0 };

static void Hud_DrawStatus(UiList *list, UiSpriteGroup *groups);
static void Hud_HandleInput(MenuEvent *ev);
static void Hud_UpdateGauges(void);
static void Hud_DrawEquipSlot(UiElem *elem, UiSpriteGroup *group, s32 id);
static void Hud_UpdateEquipSprites(void);
static void Hud_UpdateEquipWear(void);

HudEquipSlot hud_equip_slots[7];
HudFade hud_attack_pips[64];
HudFade hud_magic_pips[64];
s32 hud_shown_mp;
s32 hud_shown_hp;
s32 hud_draw_sbss_002021D4;
f32 hud_hand_change_timer;
s32 hud_reset_pending;
f32 hud_mp_bar;
f32 hud_hp_bar;
s32 hud_world_active;

s32 Hud_IsWorldActive(void) {
    s32 active = hud_world_active;

    if (active) {
        hud_reset_pending = 0;
    }

    if (hud_reset_pending) {
        return Menu_GetId() == MENU_HUD;
    }

    return active;
}

void Hud_Reset(MenuEvent *ev) {
    hud_shown_hp = -1;
    hud_shown_mp = -1;
    hud_reset_pending = 1;
    hud_hp_bar = 0;
    hud_mp_bar = 0;
    hud_hp_gauge.flags.b0 = 1;
    hud_mp_gauge.flags.b0 = 1;
}

void Hud_ClearPipFades(void) {
    s32 i;

    for (i = 63; i >= 0; i--) {
        hud_attack_pips[i].alpha = 0;
        hud_magic_pips[i].alpha = 0;
    }
}

void Hud_DrawMain(MenuEvent *ev) {
    UiList *list = MenuLayout_Get(LAYOUT_FRONTEND)->lists[0];
    UiSpriteGroup *groups = MenuLayout_GetGroups(LAYOUT_FRONTEND);

    Msg_Draw();
    Ui_FlushSprites();
    Hud_DrawStatus(list, groups);
    Text_DrawGlyphs(0);
    Ui_FlushSprites();
}

static void Hud_DrawStatus(UiList *list, UiSpriteGroup *groups) {
    f32 o = 0.0f;
    PlayerData *pd;
    ActorCtl *ctl;
    u32 i;
    s32 id;
    u8 j;
    UiElem *unused;
    UiColor col;
    s8 hp_text[0x100];
    s8 mp_text[0x100];

    pd = PlayerData_Get();
    Hud_UpdateGauges();
    if (Player_Exists()) {
        ctl = &player_actor->body->ctl;
    } else {
        return;
    }

    for (i = 0; i < list->count; i++) {
        id = list->elems[i].id;
        if (id == 5000) {
            for (j = 0; j < ctl->attack_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 8]));
            }

            for (j = 0; j < ctl->attack_gauge; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_attack_pips[j].alpha += 16.0f;
                if (hud_attack_pips[j].alpha > 128.0f) {
                    hud_attack_pips[j].alpha = 128.0f;
                }

                list->elems[i].color.c.a = (s32)hud_attack_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 5]));
            }

            for (; j < ctl->attack_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 16 + (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_attack_pips[j].alpha -= 16.0f;
                if (hud_attack_pips[j].alpha < 0.0f) {
                    hud_attack_pips[j].alpha = 0.0f;
                }

                list->elems[i].color.c.a = (s32)hud_attack_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 5]));
            }
        }

        if (id == 6000) {
            for (j = 0; j < ctl->magic_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 14]));
            }

            for (j = 0; j < ctl->magic_gauge; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_magic_pips[j].alpha += 16.0f;
                if (hud_magic_pips[j].alpha > 128.0f) {
                    hud_magic_pips[j].alpha = 128.0f;
                }

                list->elems[i].color.c.a = (s32)hud_magic_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 11]));
            }

            for (; j < ctl->magic_gauge_max; j++) {
                list->elems[i].zoom_x = 1.2f;
                list->elems[i].zoom_y = 1.2f;
                list->elems[i].x = 28 + j * 13;
                list->elems[i].y = 69 - (j % 2) * 2;
                list->elems[i].color.w = 0x80FFFFFF;
                hud_magic_pips[j].alpha -= 16.0f;
                if (hud_magic_pips[j].alpha < 0.0f) {
                    hud_magic_pips[j].alpha = 0.0f;
                }

                list->elems[i].color.c.a = (s32)hud_magic_pips[j].alpha;
                Ui_DrawElem(&list->elems[i], (&groups[j % 3 + 11]));
            }
        }

        if (id == 3000) {
            list->elems[i].x = 33.0f;
            col = list->elems[i].color;
            col.b[3] = (s32)hud_hp_gauge.alpha;
            Text_Draw(o + list->elems[i].x, o + list->elems[i].y, "HP", 0, col, 1.0f);
        }

        if (id == 3010) {
            sprintf(hp_text, "%4d/", hud_shown_hp);
            col = list->elems[i].color;
            col.b[3] = (s32)hud_hp_gauge.alpha;
            Text_DrawFixedPitch(o + (list->elems[i].x - 120.0f), o + list->elems[i].y, hp_text, 0,
                    16, col, 1.0f);
            sprintf(hp_text, "%d", pd->summary.hp_max);
            Text_DrawFixedPitch(o + (list->elems[i].x - 36.0f), o + list->elems[i].y, hp_text, 0,
                    16, col, 1.0f);
        }

        if (id == 4000) {
            list->elems[i].x = 28.0f;
            col = list->elems[i].color;
            col.b[3] = (s32)hud_mp_gauge.alpha;
            Text_Draw(list->elems[i].x, list->elems[i].y, "MP", 0, col, 1.0f);
        }

        if (id == 4010) {
            sprintf(mp_text, "%4d/", hud_shown_mp);
            col = list->elems[i].color;
            col.b[3] = (s32)hud_mp_gauge.alpha;
            Text_DrawFixedPitch(
                    list->elems[i].x - 120.0f, list->elems[i].y, mp_text, 0, 16, col, 1.0f);
            sprintf(mp_text, "%d", pd->summary.mp_max);
            Text_DrawFixedPitch(
                    list->elems[i].x - 36.0f, list->elems[i].y, mp_text, 0, 16, col, 1.0f);
        }

        if (id == 1010) {
            hud_hp_bar = Approachf(hud_hp_bar, (f32)pd->summary.hp / (f32)pd->summary.hp_max, 4.0f);
            list->elems[i].color.w = 0x80A0A0A0;
            list->elems[i].zoom_x = hud_hp_bar;
            groups[list->elems[i].group].sprites->uv.v[2] = 170.0f * hud_hp_bar;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 2010) {
            hud_mp_bar = Approachf(hud_mp_bar, (f32)pd->summary.mp / (f32)pd->summary.mp_max, 4.0f);
            list->elems[i].color.w = 0x80A0A0A0;
            list->elems[i].zoom_x = hud_mp_bar;
            groups[list->elems[i].group].sprites->uv.v[2] = 170.0f * hud_mp_bar;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 1000) {
            list->elems[i].color.w = 0x80A0A0A0;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 2000) {
            list->elems[i].color.w = 0x80A0A0A0;
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        if (id == 0) {
            Ui_DrawElem(&list->elems[i], (&groups[list->elems[i].group]));
        }

        Hud_DrawEquipSlot(&list->elems[i], &groups[list->elems[i].group], id);
    }
}

void Hud_Update(MenuEvent *ev) {
    Hud_HandleInput(ev);
    Hud_UpdateEquipWear();
    Hud_UpdateEquipSprites();
}

static void Hud_HandleInput(MenuEvent *ev) {
    PlayerData *pd;

    pd = PlayerData_Get();
    if (ev->event == MENU_EV_ENTER) {
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();
    }

    if (ev->event == MENU_EV_READY) {
        Ui_SetScrollSpeed(90.0f);
        hud_shown_hp = pd->summary.hp;
        hud_shown_mp = pd->summary.mp;
    }

    hud_world_active = 0;
    if (ev->event == MENU_EV_IDLE) {
        hud_world_active = 1;
        if (ev->request) {
            SndEmit_StopAllA();
            SndEmit_SetEnabled(0);
            SndCh_PauseAll();
            SndCh_StopAllUnlooped();
        }

        switch (ev->request) {
        case MENU_MERCHANT:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_GAME_OVER:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_SAVE_CARD:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            SaveMenu_SetClearData(0);
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_A, ev->se_volume);
            break;
        case MENU_STATUS:
            ev->menu = ev->request;
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_MENU_OPEN, ev->se_volume);
            break;
        case MENU_REQ_HEAL:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            shop_screen.page = 5;
            ev->menu = MENU_SHOP;
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_REQ_REPAIR:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            shop_screen.page = 6;
            ev->menu = MENU_SHOP;
            MenuStack_Push(MENU_HUD);
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            Snd_PlaySe(SE_HUD_MENU_B, ev->se_volume);
            break;
        case MENU_ENDING:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_ENDING;
            MenuStack_Push(MENU_CARD_CHECK);
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            break;
        case MENU_PAUSE:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_PAUSE;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_MAP_SHEET:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_MAP_SHEET;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_DEMO_END:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_DEMO_END;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        case MENU_DEMO_NOTICE:
            ev->request = MENU_NONE;
            hud_world_active = 0;
            ev->menu_arg = 0;
            ev->menu = MENU_DEMO_NOTICE;
            ev->buttons = 0;
            ev->event = MENU_EV_SWITCH;
            break;
        }
    }
}

static inline void Hud_UpdateGaugeInline(HudGauge *gauge, s32 *shown, s16 *value) {
    if (gauge->flags.b0) {
        if (*shown != *value) {
            gauge->time = 0.0f;
            *shown = *value;
            gauge->flags.b0 = 0;
            gauge->alpha = 0.0f;
        }

        return;
    }

    if (*shown != *value) {
        *shown = *value;
        gauge->time = 0.0f;
    }

    if (gauge->time < 20.0f) {
        gauge->alpha += 8.0f;
        if (gauge->alpha > 128.0f) {
            gauge->alpha = 128.0f;
        }
    }

    if (gauge->time > 120.0f) {
        gauge->alpha -= 8.0f;
        if (gauge->alpha < 0.0f) {
            gauge->alpha = 0.0f;
        }
    }

    if (gauge->time > 160.0f) {
        gauge->flags.b0 = 1;
    }

    gauge->time += 1.0f;
}

static void Hud_UpdateGauges(void) {
    PlayerData *pd = PlayerData_Get();

    Hud_UpdateGaugeInline(&hud_hp_gauge, &hud_shown_hp, &pd->summary.hp);
    Hud_UpdateGaugeInline(&hud_mp_gauge, &hud_shown_mp, &pd->summary.mp);
}

static inline s32 Hud_WeaponHandsInline(s32 item, ItemDefinition *def) {
    if (item < 0) {
        return -1;
    }

    Item_GetCategory(item);
    switch (def->type) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 14:
        return 1;
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        return 2;
    }

    return -1;
}

static void Hud_DrawEquipSlot(UiElem *elem, UiSpriteGroup *group, s32 id) {
    u32 slot;
    PlayerData *pd;
    s32 item;
    HudEquipSlot *entry;
    ItemDefinition *def;
    UiElem copy;

    pd = PlayerData_Get();
    if (hud_last_hand != (pd->flags.b & 1) ||
            hud_last_right_weapon != (s16)Equip_GetSlotItem(EQUIP_WEAPON_R)) {
        hud_last_hand = pd->flags.b & 1;
        hud_last_right_weapon = (s16)Equip_GetSlotItem(EQUIP_WEAPON_R);
        hud_hand_change_timer = 150.0f;
    }

    slot = 0;
    entry = hud_equip_slots;
    do {
        if (id == entry->id[0] || id == entry->id[1]) {
            copy = *elem;
            if (entry->mode == 2) {
                copy.color.b[3] = copy.color.b[3] * 48 / 128;
            } else if (entry->mode == 1) {
                copy.color.w = 0x80101080;
                Color_Pulse(ui_clock, copy.color.b);
            }

            item = (s16)Equip_GetSlotItem(EQUIP_WEAPON_R);
            def = &Item_GetTable()[item];
            switch (Hud_WeaponHandsInline(item, def)) {
            case 0:
                break;
            case 1:
                if (slot == 6 && !(pd->flags.b & 1)) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                if (slot == 5 && (pd->flags.b & 1) == 1) {
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            case 2:
                if (slot == 6 || slot == 5) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            }

            item = (s16)Equip_GetSlotItem(EQUIP_WEAPON_L);
            def = &Item_GetTable()[item];
            switch (Hud_WeaponHandsInline(item, def)) {
            case 1:
                if (slot == 5 && (pd->flags.b & 1) == 1) {
                    Color_Double(ui_clock, copy.color.b);
                    if (!(hud_hand_change_timer <= 0.0f)) {
                        hud_hand_change_timer -= 1.0f;
                    }
                }

                break;
            }

            Ui_DrawElem(&copy, group);
        }

        slot++;
        entry++;
    } while (slot < 7);
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
static inline void Hud_SetArmsSpriteInline(ItemDefinition *right) {
    switch (right->type) {
    case 5:
        hud_equip_slots[4].id[1] = 0x2717;
        break;
    case 6:
        hud_equip_slots[4].id[1] = 0x2727;
        break;
    case 7:
    case 8:
    case 10:
    case 14:
        break;
    case 9:
        hud_equip_slots[4].id[1] = 0x2713;
        break;
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        hud_equip_slots[4].id[1] = -1;
        break;
    }
}

static void Hud_UpdateEquipSprites(void) {
    s32 right_item;
    InventoryEntry *right_entry;
    InventoryEntry *left_entry;
    ItemDefinition *left;
    s32 left_item;
    ItemDefinition *right;

    hud_equip_slots[0].id[0] = 0x2715;
    hud_equip_slots[1].id[0] = 0x2716;
    hud_equip_slots[2].id[0] = 0x272D;
    left_item = (s16)Equip_GetSlotItem(hud_equip_slot_ids[5]);
    left_entry = Equip_GetSlotEntry(hud_equip_slot_ids[5]);
    if (left_item != -1) {
        left = &Item_GetTable()[left_item];
    } else {
        left = 0;
    }

    right_item = (s16)Equip_GetSlotItem(hud_equip_slot_ids[6]);
    right_entry = Equip_GetSlotEntry(hud_equip_slot_ids[6]);
    if (right_item != -1) {
        right = &Item_GetTable()[right_item];
    } else {
        right = 0;
    }

    if (left_entry == 0 && right_entry == 0) {
        hud_equip_slots[6].id[0] = -1;
        hud_equip_slots[5].id[0] = -1;
        hud_equip_slots[6].id[1] = -1;
        hud_equip_slots[5].id[1] = -1;
        hud_equip_slots[4].id[0] = 0x271B;
        hud_equip_slots[4].id[1] = 0x271F;
        hud_equip_slots[3].id[0] = 0x2711;

        return;
    }

    hud_equip_slots[3].id[0] = 0x2714;
    if (right != 0 && right->type == 10) {
        hud_equip_slots[3].id[0] = 0x2711;
    }

    hud_equip_slots[4].id[0] = 0x271B;
    if (right != 0) {
        switch (right->type) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 14:
            hud_equip_slots[4].id[0] = 0x2721;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            hud_equip_slots[4].id[0] = 0x272F;
            break;
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
        case 18:
        case 19:
            hud_equip_slots[4].id[0] = 0x2725;
            break;
        case 15:
            hud_equip_slots[4].id[0] = 0x2730;
            break;
        default:
            hud_equip_slots[4].id[0] = 0x271B;
            break;
        }
    }

    hud_equip_slots[4].id[1] = 0x271F;
    if (left != 0) {
        switch (left->type) {
        case 1:
            if (right != 0) {
                if (right->type == 1) {
                    hud_equip_slots[4].id[1] = 0x2726;
                } else {
                    hud_equip_slots[4].id[1] = 0x2717;
                }
            } else {
                hud_equip_slots[4].id[1] = 0x2717;
            }

            break;
        case 14:
        case 7:
        case 8:
        case 10:
            hud_equip_slots[4].id[1] = 0x2726;
            break;
        case 3:
        case 5:
            hud_equip_slots[4].id[1] = 0x2717;
            break;
        case 2:
        case 4:
            hud_equip_slots[4].id[1] = 0x272B;
            break;
        default:
            hud_equip_slots[4].id[1] = 0x271F;
            if (right != 0) {
                Hud_SetArmsSpriteInline(right);
            }

            break;
        }
    }

    hud_equip_slots[6].id[0] = -1;
    hud_equip_slots[6].id[1] = -1;
    if (right != 0) {
        switch (right->type) {
        case 0:
            break;
        case 7:
        case 8:
        case 10:
        case 14:
            hud_equip_slots[6].id[0] = 0x2723;
            break;
        case 9:
            hud_equip_slots[6].id[0] = 0x2710;
            break;
        case 1:
            hud_equip_slots[6].id[0] = 0x271A;
            break;
        case 2:
            hud_equip_slots[6].id[0] = 0x271D;
            break;
        case 3:
            hud_equip_slots[6].id[0] = 0x2724;
            break;
        case 4:
            hud_equip_slots[6].id[0] = 0x271E;
            break;
        case 5:
            hud_equip_slots[6].id[0] = 0x2718;
            break;
        case 6:
            hud_equip_slots[6].id[0] = 0x2722;
            break;
        case 19:
            hud_equip_slots[6].id[0] = 0x2712;
            break;
        case 11:
        case 12:
        case 13:
        case 16:
        case 17:
            hud_equip_slots[6].id[0] = 0x271C;
            break;
        case 15:
            hud_equip_slots[6].id[0] = 0x2734;
            hud_equip_slots[6].id[1] = 0x2735;
            break;
        case 18:
            hud_equip_slots[6].id[0] = 0x2731;
            hud_equip_slots[6].id[1] = 0x2732;
            break;
        }
    }

    hud_equip_slots[5].id[0] = -1;
    hud_equip_slots[5].id[1] = -1;
    if (left != 0) {
        switch (left->type) {
        case 14:
        case 7:
        case 8:
        case 10:
            hud_equip_slots[5].id[0] = 0x272C;
            break;
        case 1:
            hud_equip_slots[5].id[0] = 0x2729;
            if (hud_equip_slots[6].id[0] == 0x271A) {
                hud_equip_slots[5].id[0] = 0x272E;
            }

            break;
        case 3:
            hud_equip_slots[5].id[0] = 0x2728;
            break;
        case 5:
            hud_equip_slots[5].id[0] = 0x2719;
            break;
        case 18:
            hud_equip_slots[5].id[0] = 0x2733;
            break;
        }
    }
}

static void Hud_UpdateEquipWear(void) {
    s32 i;
    s32 item;
    s32 max;
    InventoryEntry *inv;
    const s16 *slot;
    HudEquipSlot *entry;
    ItemDefinition *def;
    u8 durability;

    i = 0;
    max = 0;
    slot = hud_equip_slot_ids;
    entry = hud_equip_slots;
    do {
        item = (s16)Equip_GetSlotItem(*slot);
        inv = Equip_GetSlotEntry(*slot);
        def = &Item_GetTable()[item];
        switch (def->category) {
        case 1:
            max = def->max_durability;
            break;
        case 2:
            max = def->max_durability;
            break;
        }

        if (inv != NULL) {
            durability = inv->durability;
            if ((s32)(100.0f * ((f32)durability / (f32)max)) < 20 || (durability & 0xFF) < 5) {
                entry->mode = 1;
            } else {
                entry->mode = 0;
            }
        } else {
            entry->mode = 2;
        }

        i++;
        slot++;
        entry++;
    } while (i < 7);
}

HudGauge hud_hp_gauge = { 0.0f, 10.0f };
HudGauge hud_mp_gauge = { 0.0f, 10.0f };
s32 hud_last_right_weapon = -1;
s32 hud_last_hand = -1;
