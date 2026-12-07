#ifndef GAME_ITEM_ID_H
#define GAME_ITEM_ID_H

/* Item ids (0 to 1023), the ones the code names. Names translate dbitem.txm, the item text table
   on the disc (archive entry 16). Some names belong to several ids (an item's variants); the
   later ones carry their id. The samurai set (helm, cuirass, gauntlets, greaves) adds
   10% to the stats when worn together (Player_RecalcStats). */
#define ITEM_MAX 1024 /* one past the last item id */

#define ITEM_CUNES 0x1 /* the money */
#define ITEM_SOUL_POT 0x2
#define ITEM_NORMA_DORADO_ASHES 0x3
#define ITEM_HEALING_POTION 0x4
#define ITEM_MAGIC_POTION 0x5
#define ITEM_ANTIDOTE 0x6
#define ITEM_UNCURSE_STATUE 0x9
#define ITEM_SOUL_POT_50 0x50
#define ITEM_ARROWS 0x12
#define ITEM_BOLTS 0x13
#define ITEM_AMMO_M1911 0x14
#define ITEM_AMMO_M3_SUPER90 0x15
#define ITEM_AMMO_SSG69 0x16
#define ITEM_AMMO_GRENADE 0x17
#define ITEM_AMMO_BLACKHAWK 0x3F
#define ITEM_AMMO_SW_NO2 0x40
#define ITEM_AMMO_FLINTLOCK 0x41
#define ITEM_CORONET 0x65
#define ITEM_ROUND_HELM 0x6A
#define ITEM_ROUND_HELM_6B 0x6B
#define ITEM_FEEL_ROUND_HELM 0x6E
#define ITEM_BARREL_HELM 0x71
#define ITEM_SOLID_CROSS_HELM 0x7B
#define ITEM_SHISHAK 0x82
#define ITEM_IRON_STAR_HELM 0x84
#define ITEM_SILVER_STAR_HELM 0x85
#define ITEM_GOGGLES 0x90
#define ITEM_HIDE_QUILT 0xC8
#define ITEM_LORICA_HAMATA 0xD2
#define ITEM_HARD_ARMOR_LIQUID 0xE0
#define ITEM_RATTAN_ARMOR 0xEB
#define ITEM_COTTON_ARMOR 0xED
#define ITEM_COTTON_ARMOR_EE 0xEE
#define ITEM_BLACK_PLATE_CUIRASS 0xEF
#define ITEM_BELT_MAIL 0xF0
#define ITEM_BREASTPLATE 0xF5
#define ITEM_BODY_ARMOR 0x107
#define ITEM_HIDE_GLOVES 0x12C
#define ITEM_CHIP_GLOVES 0x130
#define ITEM_CHIP_GLOVES_133 0x133
#define ITEM_LAMELLAR_GLOVES 0x136
#define ITEM_METAL_HAND 0x13F
#define ITEM_STEEL_ARM_FROST 0x148
#define ITEM_PLEIADES_RISE 0x14A
#define ITEM_SCARLET_CORD_GAUNTLETS 0x14B
#define ITEM_BLUE_CORD_GAUNTLETS 0x14C
#define ITEM_RADIANT_ARM 0x152
#define ITEM_DISMAL_ARM 0x153
#define ITEM_KNUCKLE_DUSTER 0x151
#define ITEM_TACTICAL_GLOVES 0x155
#define ITEM_ARM_PROTECTOR 0x158
#define ITEM_HIDE_BOOTS 0x190
#define ITEM_STEEL_BOOTS 0x1A1
#define ITEM_SHIN_GUARDS 0x1A2
#define ITEM_SCARLET_CORD_GREAVES 0x1B0
#define ITEM_BLUE_CORD_GREAVES 0x1B1
#define ITEM_COMBAT_BOOTS 0x1B9
#define ITEM_RAPID_BRACELET 0x1FA
#define ITEM_TALISMAN_VENOM 0x25B
#define ITEM_RELIC_NAIL 0x25D
#define ITEM_SAD_JADE 0x2D6
#define ITEM_AMETHYST_EYE 0x2DF
#define ITEM_EARTH_RING 0x2FF
#define ITEM_GAZER_RING 0x300
#define ITEM_LOW_SWORD 0x320
#define ITEM_INFIGHT_SWORD 0x323
#define ITEM_INFIGHT_SWORD_324 0x324
#define ITEM_INFIGHT_SWORD_325 0x325
#define ITEM_HIGH_SWORD 0x328
#define ITEM_HORNED_MALICE 0x32F
#define ITEM_EPEE 0x331
#define ITEM_PLATE_SWORD 0x33A
#define ITEM_PLATE_SWORD_33F 0x33F
#define ITEM_HUNTER_SWORD_SHADE 0x347
#define ITEM_BULKY_SWORD_BLAZE 0x355
#define ITEM_KRIS 0x35F
#define ITEM_HARPE 0x369
#define ITEM_INFIGHT_MACE 0x36C
#define ITEM_BREAK_MACE 0x36F
#define ITEM_BATTLE_SPIKE 0x375
#define ITEM_HECATE 0x380
#define ITEM_AXE 0x38E
#define ITEM_COURT_AXE 0x392
#define ITEM_HEAVY_AXE 0x397
#define ITEM_SEVER_HEAVY_AXE 0x39C
#define ITEM_WOOD_BOW 0x3A9
#define ITEM_M1911 0x3B6
#define ITEM_M1911_3B7 0x3B7
#define ITEM_SUPER_BLACKHAWK 0x3C6
#define ITEM_SW_NO2 0x3C7
#define ITEM_FLINTLOCK 0x3C9
#define ITEM_INGRAM_M11 0x3CC
#define ITEM_CAUCASUS_SABER 0x3DA
#define ITEM_HOLY_KNIGHTS_DAGGER 0x3E0
#define ITEM_DIRK 0x3E2
#define ITEM_KINJADOR 0x3E5
#define ITEM_BARE_HAND 0x3FF /* not in dbitem.txm: the model an empty hand spawns [guess] */

/* Item id ranges (dbitem.txm order). */
#define ITEM_ARMOUR_FIRST 0x64 /* first armour, ring or accessory */
#define ITEM_CONSUMABLE_FIRST 0x3 /* Norma Dorado ashes .. */
#define ITEM_CONSUMABLE_LAST 0xB /* .. unseal stone */
#define ITEM_KEY_FIRST 0x1F /* key items: insect fang .. */
#define ITEM_KEY_LAST 0x31 /* .. cursed stone of hunger; cleared on new game plus */
#define ITEM_AMMO2_FIRST 0x3D /* derringer ammo .. */
#define ITEM_AMMO2_LAST 0x45 /* .. M14 ammo */
#define ITEM_AMMO_INGRAM_M11 0x42
#define ITEM_AMMO_RPK 0x43
#define ITEM_HIDE_GLOVES_FIRST 0x12C /* hide, chip and lamellar gloves .. */
#define ITEM_LAMELLAR_GLOVES_LAST 0x137
#define ITEM_TACTICAL_GLOVES_FIRST 0x154 /* tactical gloves .. */
#define ITEM_FLIGHT_GLOVES_LAST 0x157 /* .. flight gloves */

/* ItemDefinition + 0x20 of a weapon (category 2): its type (docs/GAME.md). */
typedef enum WeaponType {
    WEAPON_NONE = 0, /* unarmed, or no weapon in the slot */
    WEAPON_SWORD = 1, /* one-handed sword, dagger, sabre */
    WEAPON_GREATSWORD = 2, /* two-handed sword */
    WEAPON_MACE = 3, /* mace, club */
    WEAPON_WAR_HAMMER = 4,
    WEAPON_AXE = 5,
    WEAPON_GREAT_AXE = 6, /* two-handed axe, halberd */
    WEAPON_REVOLVER = 7,
    WEAPON_DERRINGER = 8,
    WEAPON_BOW = 9,
    WEAPON_PISTOL = 10, /* automatic pistol (M1911, Nambu 14) */
    WEAPON_SHOTGUN = 11, /* shotgun (M3 Super 90) */
    WEAPON_SNIPER_RIFLE = 12, /* sniper rifle (SSG69) */
    WEAPON_GRENADE_LAUNCHER = 13,
    WEAPON_FLINTLOCK = 14, /* flintlock pistol */
    WEAPON_SMG = 15, /* submachine gun (Ingram M11) */
    WEAPON_MACHINE_GUN = 16, /* machine gun (RPK) */
    WEAPON_RIFLE = 17, /* rifle (AR-15, M14) */
    WEAPON_PANZERFAUST = 18,
    WEAPON_CROSSBOW = 19
} WeaponType;

/* ItemDefinition + 0x20 of an armour (category 1): its type, the equip slot it goes in less
   EQUIP_HEAD (Equip_BuildList; docs/GAME.md); the weapon side of the same offset is WeaponType.
   Bracelets and amulets: no durability (Item_GetMaxDurability). */
typedef enum ArmourType {
    ARMOUR_HEAD = 0, /* the 100-145 item ids */
    ARMOUR_BODY = 1, /* 200-265 */
    ARMOUR_ARMS = 2, /* 300-344 */
    ARMOUR_LEGS = 3, /* 400-444 */
    ARMOUR_RING = 4, /* 700-769 */
    ARMOUR_BRACELET = 5, /* 500-539 */
    ARMOUR_AMULET = 6 /* 600-629 */
} ArmourType;

/* An equipment special effect, the ids at ItemDefinition + 0x22 and 0x23 that Player_GetEquipEffect
   looks up over the equipped items (docs/GAME.md; the "special" line of the item descriptions). 1-6 put
   a status on the wearer, in item order. */
typedef enum EquipEffect {
    EFFECT_SELF_POISON = 1, /* inflicts poison on the wearer */
    EFFECT_SELF_PARALYZE = 2, /* paralyze (no item has it) */
    EFFECT_SELF_DARK = 3, /* dark */
    EFFECT_SELF_CURSE = 4, /* curse */
    EFFECT_SELF_GRAVITY = 5, /* gravity (no item has it) */
    EFFECT_SELF_SEAL = 6, /* seal */
    EFFECT_STATUS_IMMUNE = 7, /* immune to all status (no item has it) */
    EFFECT_HP_REGEN = 8, /* HP +1 every N frames */
    EFFECT_HP_LOSS = 9, /* HP -1 every N frames */
    EFFECT_HP_ABSORB = 10, /* HP absorb on hit, percent */
    EFFECT_MP_REGEN = 11, /* MP +1 every N frames */
    EFFECT_MP_LOSS = 12, /* MP -1 every N frames */
    EFFECT_MP_ABSORB = 13, /* MP absorb on hit */
    EFFECT_CRITICAL = 14, /* critical chance, damage x1.5 */
    EFFECT_WEIGHT_CUT = 15, /* weight reduction, percent */
    EFFECT_WATER = 16, /* no slowdown in water */
    EFFECT_PHYSICAL_GUARD = 17, /* physical damage taken, minus percent */
    EFFECT_MAGIC_GUARD = 18 /* magic damage taken, minus percent */
} EquipEffect;
#endif
