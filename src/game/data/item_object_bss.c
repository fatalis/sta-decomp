#include "common.h"
#include "obj3d.h"
#include "game/item.h"

/* bss_004AC970: the game's .bss from 0x004AC970, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: item_object, item_object_spawn, map */

ItemLoad item_object_bss_004B4B70;
Obj3D item_object_bss_004AE370[2][64];
Obj3D item_object_bss_004AC970[2][16];
