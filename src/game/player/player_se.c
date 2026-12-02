#include "game/input.h"
#include "game/input_port.h"
#include "game/map.h"
#include "game/player.h"
#include "obj3d.h"
#include "game/sound.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
f32 player_held_item_rot[0x4];
f32 player_held_item_pos[0x4];
s32 player_held_item_frames;
s32 player_held_item_step;
struct Obj3D *player_held_item;

/* item.h is not included: its ItemObj_SpawnAt takes s16, this unit passes an s32 untouched. */
void Inventory_ChangeCount(s32 id, s32 n, s32 durability);
Obj3D *ItemObj_SpawnAt(s32 id, Vec *pos, Vec *rot);
void ItemObj_GetScale(Obj3D *n, Vec *out);
void ItemObj_Free(Obj3D *o);
void ItemObj_GetMatrix(Obj3D *n, Mtx *out);

void Player_UpdateStatusSounds(void) {
    StatusSeInterval intervals;
    ActorCtl *ctl;
    PlayerData *pd;
    u32 dark_level;
    s8 status;
    PlayerData *pd2;
    s32 low_hp;
    s32 hp;
    s32 vol;

    ctl = Player_GetCtl();
    intervals = status_se_intervals;
    if (ctl != 0) {
        pd = PlayerData_Get();
        if (pd->immunity[2] == 0 && pd->status[2] != 0) {
            dark_level = pd->status[2] >> 24;
        } else {
            dark_level = 0;
        }

        if (dark_level != 0 && frame_counter % intervals.w[dark_level - 1] == 0) {
            Player_PlayStatusSe(2);
        }

        status = ctl->worst_status;
        if (status != -1) {
            if (frame_counter % intervals.w[ctl->worst_status_level - 1] == 0) {
                Player_PlayStatusSe(status);
            }
        }

        pd2 = ctl->status;
        low_hp = 0.3f * pd2->summary.hp_max;
        if (low_hp == 0) {
            low_hp = 1;
        }

        hp = pd2->summary.hp;
        if (hp <= low_hp) {
            vol = 0x7F - (hp << 6) / low_hp;
            if (frame_counter % (hp * 10 / low_hp + 20) == 0) {
                Snd_PlaySe(300, vol);
                Vibe_StartLarge(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}

StatusSeInterval status_se_intervals = { .w = { 90, 45 } };

s32 Player_PlayStatusSe(u32 status) {
    switch (status) {
    case 0:
        return Snd_PlaySe(0x131, 0x7F);
    case 1:
        return Snd_PlaySe(0x12F, 0x7F);
    case 2:
        return Snd_PlaySe(0x12D, 0x7F);
    case 3:
        return Snd_PlaySe(0x137, 0x7F);
    case 4:
        return Snd_PlaySe(0x133, 0x7F);
    case 5:
        return Snd_PlaySe(0x135, 0x7F);
    case 7:
        return Snd_PlaySe(0x139, 0x7F);
    default:
        return -1;
    }
}

void Player_PlayHurtSe(s32 unused0) {
    Snd_PlaySe(0x13B, 0x7F);
}

void Player_PlayFallSe(void) {
    Snd_PlaySe(0x118, 0x7F);
}

s32 Player_PlayLandingSe(s32 surface) {
    switch (surface) {
    case 0:
        return Snd_PlaySe(0x8EA, 0x7F);
    case 1:
        return Snd_PlaySe(0x8EB, 0x7F);
    case 2:
        return Snd_PlaySe(0x8EC, 0x7F);
    case 3:
        return Snd_PlaySe(0x8EE, 0x7F);
    case 4:
        return Snd_PlaySe(0x8ED, 0x7F);
    case 5:
        return Snd_PlaySe(0x8F0, 0x7F);
    case 6:
        return Snd_PlaySe(0x8F1, 0x7F);
    case 7:
        return Snd_PlaySe(0x8F3, 0x7F);
    case 8:
        return Snd_PlaySe(0x8EF, 0x7F);
    case 9:
        return Snd_PlaySe(0x8F5, 0x7F);
    case 10:
        return Snd_PlaySe(0x8F6, 0x7F);
    case 11:
        return Snd_PlaySe(0x8F4, 0x7F);
    case 12:
        return Snd_PlaySe(0x8EA, 0x7F);
    case 13:
        return Snd_PlaySe(0x8EC, 0x7F);
    case 14:
        return Snd_PlaySe(0x8F2, 0x7F);
    case 16:
        return Snd_PlaySe(0x127, 0x7F);
    default:
        return -1;
    }
}

s32 Player_PlayFootstepSe(u32 surface, s32 loud) {
    s32 volume;

    volume = (loud != 0) ? 0x7F : 0x35;
    switch (surface) {
    case 0:
        return Snd_PlaySe((Rand_Next() & 3) + 0xC8, volume);
    case 1:
        return Snd_PlaySe((Rand_Next() & 3) + 0xCD, volume);
    case 2:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8A2, volume);
    case 3:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8AC, volume);
    case 4:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8A7, volume);
    case 5:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8B6, volume);
    case 6:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8BB, volume);
    case 7:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8C5, volume);
    case 8:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8B1, volume);
    case 9:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8CF, volume);
    case 10:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8D4, volume);
    case 11:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8CA, volume);
    case 12:
        return Snd_PlaySe(0x8DE, volume);
    case 13:
        return Snd_PlaySe(0x8E3, volume);
    case 14:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8C0, volume);
    case 16:
        return Snd_PlaySe((Rand_Next() & 3) + 0x8D9, volume);
    default:
        return -1;
    }
}

void Player_PlayReloadSe(void) {
    Snd_PlaySe(0x94A, 0x7F);
}

s32 Player_PlayHitObjectSe(s32 attack_kind, s32 material) {
    switch (attack_kind) {
    case 1:
        return Snd_PlaySe(material + 0x952, 0x7F);
    case 2:
        return Snd_PlaySe(material + 0x952, 0x7F);
    case 3:
        return Snd_PlaySe(material + 0x952, 0x7F);
    case 4:
        return Snd_PlaySe(material + 0x952, 0x7F);
    default:
        return -1;
    }
}

s32 Player_PlayHitEnemySe(s32 attack_kind, s32 material) {
    switch (attack_kind) {
    case 1:
        return Snd_PlaySe((material * 4) + 0x928, 0x7F);
    case 2:
        return Snd_PlaySe((material * 4) + 0x92B, 0x7F);
    case 3:
        return Snd_PlaySe((material * 4) + 0x929, 0x7F);
    case 4:
        return Snd_PlaySe((material * 4) + 0x92A, 0x7F);
    default:
        return -1;
    }
}

void Player_PlayGunshotSe(void) {
    Snd_PlaySe(0x91B, 0x7F);
}

void Player_PlayBowReleaseSe(void) {
    Snd_PlaySe(0x940, 0x7F);
}

s32 Player_PlayMeleeSwingSe(s32 kind) {
    switch (kind) {
    case 1:
        return Snd_PlaySe(0x924, 0x7F);
    case 2:
        return Snd_PlaySe(0x927, 0x7F);
    case 3:
        return Snd_PlaySe(0x925, 0x7F);
    case 4:
        return Snd_PlaySe(0x926, 0x7F);
    default:
        return -1;
    }
}

void Player_PlayRaiseGunSe(void) {
    Snd_PlaySe(0x91A, 0x7F);
}

void Player_PlayDrawBowSe(void) {
    Snd_PlaySe(0x91A, 0x7F);
}

void Player_PlayNullSe(void) {
    Snd_PlaySe(0x270F, 0x7F);
}

s8 Player_StepGiveItem(void) {
    f32 mtx[16];
    f32 scale[4];

    if (player_held_item == NULL) {
        return -1;
    }

    switch (player_held_item_step) {
    case 1:
        if (!player_held_item->unk_A8.f.b1 && player_held_item->unk_A8.f.b0) {
            player_held_item_step++;
        }

        player_held_item_frames = 0;
        break;
    case 2:
        Player_GetHandMatrix((f32 *)mtx, player_held_item, 0, frame_counter);
        Mtx_Lerp(player_held_item, player_held_item, mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        if (player_held_item_frames < 0xF) {
            player_held_item_frames++;
        } else {
            player_held_item_frames = 0;
            player_held_item_step++;
        }

        break;
    case 3:
        ItemObj_GetScale(player_held_item, scale);
        Mtx_Compose(mtx, player_held_item_pos, player_held_item_rot, scale);
        Mtx_Lerp(player_held_item, player_held_item, mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        player_held_item_frames++;
        if (player_held_item_frames >= 0xF) {
            ItemObj_Free(player_held_item);
            player_held_item = NULL;
            player_held_item_step = 0;
            player_held_item_frames = 0;

            return 1;
        }

        break;
    default:
        return 1;
    }

    return 0;
}

s32 Player_StartGiveItem(s32 item_id, s32 count, Vec *pos, Vec *rot) {
    s32 tmp_pos[4];
    s32 hand_mtx[12];

    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = ItemObj_SpawnAt(item_id, pos, rot);
    if (player_held_item != NULL) {
        Player_GetHandMatrix((f32 *)hand_mtx, player_held_item, 1, frame_counter);
        sceVu0CopyVector(&player_held_item->pos, tmp_pos);
        ItemObj_GetMatrix(player_held_item, player_held_item);
        sceVu0CopyVector(player_held_item_pos, pos);
        sceVu0CopyVector(player_held_item_rot, rot);
        {
            MapObjArea **area = player_map_area;

            player_held_item->area = area;
            player_held_item_step = 1;
            player_held_item_frames = 0;
            Inventory_ChangeCount(item_id, -count, 0);
        }

        return 0;
    }

    player_held_item_step = 0;
    player_held_item_frames = 0;

    return -1;
}

s32 Player_StepReceiveItem(void) {
    u8 hand_mtx[0x40];

    if (player_held_item == NULL) {
        return -1;
    }

    switch (player_held_item_step) {
    case 1:
        if (!player_held_item->unk_A8.f.b1 && player_held_item->unk_A8.f.b0) {
            player_held_item_step++;
        }

        player_held_item_frames = 0;
        break;
    case 2:
        if (player_held_item_frames < 0xF) {
            player_held_item_frames++;
        }

        Player_GetHandMatrix((f32 *)hand_mtx, player_held_item, 0, frame_counter);
        Mtx_Lerp(player_held_item, player_held_item, hand_mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        if (input_ports[0].pressed & 0x2000) {
            Inventory_Give(player_held_item->item_id);
            player_held_item_frames = 0;
            player_held_item_step++;
        }

        break;
    case 3:
        Player_GetHandMatrix((f32 *)hand_mtx, player_held_item, 1, frame_counter);
        Mtx_Lerp(player_held_item, player_held_item, hand_mtx,
                1.0f - (f32)player_held_item_frames / 15.0f);
        player_held_item_frames++;
        if (player_held_item_frames >= 0xF) {
            ItemObj_Free(player_held_item);
            player_held_item = NULL;
            player_held_item_step = 0;
            player_held_item_frames = 0;

            return 1;
        }

        break;
    default:
        return 1;
    }

    return 0;
}

s32 Player_StartReceiveItem(s32 item_id, Vec *pos, Vec *rot, s32 unused) {
    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = ItemObj_SpawnAt(item_id, pos, rot);
    if (player_held_item != NULL) {
        player_held_item->area = player_map_area;
        player_held_item_step = 1;
        player_held_item_frames = 0;

        return 0;
    }

    player_held_item_step = 0;
    player_held_item_frames = 0;

    return -1;
}

void Player_ReleaseHeldItem(void) {
    if (player_held_item != NULL) {
        ItemObj_Free(player_held_item);
    }

    player_held_item = NULL;
    player_held_item_step = 0;
    player_held_item_frames = 0;
    sceVu0CopyVector(player_held_item_pos, &vec_zero);
    sceVu0CopyVector(player_held_item_rot, &vec_zero);
}
