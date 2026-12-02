#include "game/enemy.h"
#include "sdk/math.h"

f32 Enemy_GetHomeExtent(Actor *actor) {
    return actor->enemy.home_extent;
}

static inline MapSpawn *Enemy_GetSpawnInline(MapObjArea **area, u16 spawn_idx) {
    return area ? &(*area)->spawns[spawn_idx] : NULL;
}

static inline void Enemy_GetHomeAreaSizeInline(Actor *actor, f32 *out_width, f32 *out_height) {
    f32 width = 4000.0f;
    f32 height = 4000.0f;

    if (!actor->own_ids) {
        MapSpawn *entry = Enemy_GetSpawnInline(actor->area, actor->spawn_index);

        if (entry) {
            width = u2f(entry->width);
            height = u2f(entry->height);
        }
    }

    if (out_width) {
        *out_width = width;
    }

    if (out_height) {
        *out_height = height;
    }
}

u8 Enemy_IsInHomeArea(Actor *actor, f32 *out) {
    u8 inside = 0;
    Vec offset;
    f32 width = 0.0f;
    f32 height = 0.0f;
    f32 horizontal, vertical;
    f32 height_ratio, width_ratio;

    Enemy_GetHomeAreaSizeInline(actor, &width, &height);
    sceVu0CopyVector(&offset, &actor->enemy.home_pos);
    sceVu0SubVector(&offset, &actor->body->ctl.body->pos, &offset);
    vertical = offset.y;
    if (vertical < 0.0f) {
        vertical = -vertical;
    }

    offset.y = 0.0f;
    horizontal = sqrtf(sceVu0InnerProduct(&offset, &offset));
    if (out) {
        out[0] = horizontal;
        out[1] = vertical;
        out[2] = width;
        out[3] = height;
    }

    if (vertical < height && horizontal < width) {
        inside = 1;
    }

    height_ratio = vertical / height;
    width_ratio = horizontal / width;
    if (width_ratio < height_ratio) {
        width_ratio = height_ratio;
    }

    actor->enemy.home_extent = width_ratio;

    return inside;
}

void Enemy_GetHomeAreaSize(Actor *actor, f32 *out_width, f32 *out_height) {
    Enemy_GetHomeAreaSizeInline(actor, out_width, out_height);
}
