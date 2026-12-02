#include "game/model.h"
#include "game/map_object.h"

void MapObj_SetAnimFrame(MapObjArea *area, u32 index, s32 anim, s32 flags, f32 frame, f32 speed) {
    MapObjState *state;
    MdlInst *model;
    MdlRes **res;
    MdlInst **handle;
    u16 anim_idx;
    u16 node_idx;
    MapObjNode *nodes;
    MapObjNode *node;
    MapObjAnimationMap *animation;
    f32 length;
    MapObjState *states;
    MapObjEntry *entry;
    u32 status;

    if (area == NULL || index >= area->entry_count) {
        return;
    }

    /* volatile: retail reads it from memory each time it is named, in source order. */
    states = ((volatile MapObjArea *)area)->states;
    state = &states[index];
    status = state->status;
    entry = &area->entries[index];
    node_idx = entry->node_index;
    nodes = area->nodes;
    node = &nodes[node_idx];
    if (status && node->flags.f.b3) {
        anim_idx = area->nodes[node->alternate_node_index].id;
        handle = state->alternate_model;
    } else {
        handle = state->model;
        anim_idx = node_idx;
    }

    model = *handle;
    res = model->res;
    animation = &area->animations[anim_idx];
    if (res == NULL || *res == NULL) {
        return;
    }

    if ((*res)->motion_count <= 0) {
        return;
    }

    if (anim < 0 || (u32)anim >= animation->count) {
        return;
    }

    anim = animation->motion_ids[anim];
    if (anim == 0xFF) {
        return;
    }

    Mdl_StartMotion(model, anim, speed, 0.0f, 0.0f);
    state->anim_playing = 1;
    state->anim_done = 0;
    length = Mdl_GetMotionLength(*res, anim);
    if (flags & 0x80) {
        state->anim_loop = 1;
    } else {
        state->anim_loop = 0;
    }

    if (flags & 0x40) {
        state->anim_reverse = 1;
    } else {
        state->anim_reverse = 0;
    }

    if (!(flags & 1)) {
        model->frame = frame;
        model->prev_frame = frame;
        model->blend_frames = model->frame;
    } else {
        model->frame = length - frame;
        if (model->frame < 0.0f) {
            model->frame = 0.0f;
        }

        model->prev_frame = model->frame;
        model->blend_frames = model->frame;
    }
}
