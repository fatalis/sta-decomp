#include "game/map_object.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/map.h"

/* Kept for the match: the declaration order, and the re-reads of the loaded area
 * through map_areas[other] instead of reusing loaded. */
void Map_LoadArea(MapObjArea *area, MapAreaLink *link, s32 install) {
    MapStreamResult info;
    Vec pos;
    Vec offset;
    Vec light_pos;
    Vec offset_b;
    Vec plight_pos;
    s16 side;
    MapObjArea *area_b;
    s32 j;
    MapPointLight *plight;
    MapObjArea *loaded;
    s32 i;
    MapFog *fog;
    s32 state;
    s16 other;
    Flags8 *flags;
    s32 group;

    side = -1;
    if (area->id == link->id) {
        return;
    }
    if ((map_areas[0]) && *(map_areas[0]) == area) {
        side = 0;
    }
    if ((map_areas[1]) && *(map_areas[1]) == area) {
        side = 1;
    }
    other = !side;
    if (map_slot != other && map_areas[side]) {
        sceVu0CopyVector(&pos, &(*map_areas[side])->offset);
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            recenter_state = 1;
            pos.w = 0.0f;
            sceVu0CopyVector(&recenter_offset, &pos);
        }
    }
    if (map_areas[0]) {
        sceVu0CopyVector(&pos, &(*map_areas[0])->offset);
    }
    if (map_areas[1]) {
        sceVu0CopyVector(&pos, &(*map_areas[1])->offset);
    }
    group = other;
    map_slot = group;
    pos.x = -1.0f * link->x;
    pos.y = -1.0f * link->y;
    pos.z = -1.0f * link->z;
    pos.w = 0.0f;
    if (map_areas[other]) {
        if (link->id == (*map_areas[other])->id) {
            return;
        }
        flags = &(*map_areas[other])->flags;
        if (!flags->f.b3) {
            flags->f.b3 = 1;
            return;
        }
        LightGroup_Clear(group);
        PointLightGroup_Clear(group);
        Map_FreeArea(map_areas[other]);
        map_areas[other] = 0;
        return;
    }
    state = Map_StreamGetResult(&info);
    if (info.area_id != -1) {
        if (info.area_id == link->id) {
            if (install != 0 && (u8)state != 0 && (u8)state != 2) {
                Map_StreamStart();
                map_areas[other] = info.area;
                loaded = *map_areas[other];
                sceVu0CopyVector(&offset, &loaded->offset);
                LightGroup_Clear(group);
                for (i = 0; i < loaded->fog_count; i++) {
                    fog = &loaded->fog[i];
                    if (fog->kind == 0) {
                        sceVu0CopyVector(&light_pos, &fog->pos);
                        sceVu0AddVector(&light_pos, &light_pos, &offset);
                        light_pos.w = fog->pos.w;
                        Light_Add(group, &light_pos, &fog->color, &fog->range, light_pos.w,
                                fog->color.w, fog->intensity, fog->exponent);
                    }
                }
                area_b = *map_areas[other];
                sceVu0CopyVector(&offset_b, &area_b->offset);
                PointLightGroup_Clear(group);
                for (j = 0; j < area_b->eff_count; j++) {
                    plight = &area_b->eff[j];
                    sceVu0CopyVector(&plight_pos, &plight->pos);
                    sceVu0AddVector(&plight_pos, &plight_pos, &offset_b);
                    plight_pos.w = plight->pos.w;
                    PointLight_Add(group, &plight_pos, plight_pos.w, plight->unk_18, plight->unk_10,
                            plight->unk_14, plight->unk_1C, plight->unk_1D, plight->unk_1E,
                            plight->unk_1F, plight->unk_20, plight->unk_22);
                }
            }
        } else {
            Map_FreeArea(info.area);
            info.area = 0;
            Map_StreamFlush();
        }
    } else {
        Map_RequestArea(link->id, (f32 *)(&pos), (s32)(0));
    }
}
