# Game reference

What Shadow Tower Abyss is and does, for naming functions, fields and data.
Player-facing facts come from the web (sources at the end). Many were then
checked against this repository's code and the retail data.

Each section or row says how far to trust it:

- **[code]**: read from the matched code, the retail ELF or tables on the disc.
- **[web]**: from guides, blogs or wikis, not checked against the code.
- **[guess]**: an inference. Check it before relying on it.

A name that disagrees with a [code] row is a rename candidate; see
"Names that look wrong". Nothing has been renamed on the strength of this file.

## The game

[web] First-person dungeon RPG, FromSoftware, PS2, Japan only, 23 October 2003,
sequel to Shadow Tower (PS1, 1998). The English version was cancelled, so the
only English is a 2011 fan patch (and English already in the retail menus).
Single player. No experience points: each kill raises stats. Enemies in an area
are largely finite, equipment wears out, and the databook tracks what you found
and killed. A weapon goes in each hand and the player switches hands; there are
no shields (the first game had them). Two-handed weapons and bows use both hands.
Enemies can be hit on individual body parts and lose limbs or heads. The story:
an explorer is sealed in the tower as an offering (供物) and must find the
Spear (槍) and climb out.

Do not carry facts over from the first Shadow Tower: search results mix the two.

## Vocabulary

English in quotes is in the retail disc (menu text, the stat texture `STFE_014`).

| Japanese | English | note |
| --- | --- | --- |
| クーン | Cune | the currency; item id 1 |
| ソウルポット | Soul Pot / Soul Pod | spends points on stats; ids 2 and 80 |
| 耐久 | "Durability" | |
| 重量 | "Weight", "Total weight" | |
| 斬撃 / 打撃 (砕) / 刺突 (貫) | "Slash" / "Break" / "Pierce" | physical damage |
| 粒 / 溶 / 霊 | "Element" / "Solvent" / "Spirit" | magic: fire and ice / poison and acid / light and dark |
| 毒 麻痺 暗闇 重化 呪い 封印 | Poison, Paralyze, Dark, Gravity, Curse, Seal | status effects |
| データブック | Data book | maps, creatures, items |
| クリーチャー | Creature | what the databook calls enemies and NPCs |
| 指輪 / 腕輪 / アミュレット | "RING" / "BRACELET" / "AMULET" | |
| 在庫 所有 預け 引き出し | stock, held, deposit, withdraw | shop and storage |
| 所持クーン | Cunes held | capped at 99 in the sell check |

## Stats [code]

The base stats are `u16[8]` at `PlayerData + 0x20`; the totals with equipment
are `u16[8]` at `ctl + 0x460` (`Player_RecalcStats`). Each is 0 to 999.

| index | retail name | JP initial | role |
| ---: | --- | --- | --- |
| 0 | "Stamina" | 身 | HP (x4) |
| 1 | "Vitality" | 地 | HP (x2); [web] attack gauge count |
| 2 | "Strength" | 甲 | HP (x2), main stat of Break |
| 3 | "Dexterity" | 閃 | HP (x2), main stat of Pierce; [web] attack gauge speed |
| 4 | "Magic" | 気 | MP (x4) |
| 5 | "Concentration" | 詠 | MP (x2), main stat of Spirit; slows ring wear; [web] magic gauge speed |
| 6 | "Mentality" | 陣 | MP (x2), main stat of Solvent; lowers the chance of status effects |
| 7 | "Mind" | 浄 | MP (x2); shortens status effects; [web] magic gauge count |

`PlayerData + 0` is max HP, `+2` max MP, `+4` HP, `+6` MP (all `s16`). Guides
disagree on which of stats 5 to 7 feeds which magic type; trust the formulas:

```
maxHP   = 500 + 4*s0 + 2*(s1+s2+s3)                        (max 9999)
maxMP   = 500 + 4*s4 + 2*(s5+s6+s7)                        (max 9999)
Slash   += (s0 + s3 + (s1+s2)/2) / 15
Break   += (s0/2 + s1/2 + 2*s2) / 15
Pierce  += (s0/2 + s1/2 + 2*s3) / 15
Element += (s4 + s5 + (s6+s7)/2) / 15
Solvent += (s4/2 + s7/2 + 2*s6) / 15
Spirit  += (s4/2 + s7/2 + 2*s5) / 15                       (all max 999)
weight limit = 500 + 0.04*maxHP     in tenths, so 899 shows as 89.9
```

A player's published status screen (身700 地450 甲413 閃385 / 気405 詠427 陣392
浄467, no equipment) gives HP 5796, MP 4692 and 断101 砕93 貫89 / 粒84 溶81 霊85.
The formulas reproduce all eight numbers, which fixes the stat order and the
order of the damage array.

`u16[6]` damage and defense arrays are always
`{ Slash, Break, Pierce, Element, Solvent, Spirit }`.

- Killing an enemy adds eight `u16` from its definition (`def + 0x250`) to the
  base stats. The Soul Pot menu adds through the same function.
- Soul Pot: item 2 (white) gives 5 points, item 80 (black) gives 20.
- Samurai set bonus, +10% to all eight stats: head 132/133, body 239,
  arms 331/332, legs 432/433.

## Status effects [code]

Runtime order (`PlayerData + 0x30`, 7 words; index 6 has a timer but no known
effect). Each word is `level << 24 | frames left`; level 1 or 2 ([web]: "two
stages"). `+0x50` is a 150-frame immunity after a cure or expiry.

| index | effect | known behaviour |
| ---: | --- | --- |
| 0 | Poison | loses 3 HP (level 1) or 6 HP (level 2) every 30 frames |
| 1 | Paralyze | [web] blocks movement and attacks |
| 2 | Dark ("Darkness" in the ELF) | [web] cuts visibility |
| 3 | Gravity | [web] slows movement |
| 4 | Curse | halves all eight stats; level 2 also drains 1 MP every 30 frames |
| 5 | Seal | [web] no magic |

**Item data uses another order**: `{Poison, Paralyze, Dark, Curse, Gravity, Seal}`.
That is why the resist sums swap indices 3 and 4. It applies to the six
resist bytes (100 means immune), the cure bits of consumables and the special
effect ids below.

```
chance   = rate * (1 - 0.0005*s6) * (1 - 0.01*resist)      percent
duration = table[level][effect] * (1 - 0.0005*s7)          frames
```

Overweight: `ctl + 0x418` is the weight carried, `+0x41A` the limit. Over the limit is
stage 1, 10% over is stage 2: movement x0.67, then x0.33, and stage 2
also drains HP.

## Equipment and items [code]

Item ids are 0 to 1023. `ItemDefinition` is 0x90 bytes. The base table is the
`ITPM` file with hash 0x48F91304; `Item_LoadTables` then overlays 0x40-byte
records from 0x0DBC359C.

| ids | `0x0A` category | what |
| --- | ---: | --- |
| 1-99 | 0 | consumables, keys, ammunition, quest items |
| 100-145 | 1 | head (`0x20` type 0) |
| 200-265 | 1 | body (type 1) |
| 300-344 | 1 | arms (type 2) |
| 400-444 | 1 | legs (type 3) |
| 500-539 | 1 | bracelets (type 5) |
| 600-629 | 1 | amulets (type 6) |
| 700-769 | 1 | rings (type 4), which hold the spells |
| 800-1009 | 2 | weapons (types below) |

Equipment slots, `s16[10]` at `PlayerData + 0x80`: 0 weapon R, 1 weapon L, 2 head,
3 body, 4 arms, 5 legs, 6 ring, then 7 and 8 bracelet and amulet, 9 shortcut
(7 to 9 [guess], from the menu order RING, BRACELET, AMULET, SHORT CUT).
Bit 0 of `+0x94` is the active hand.
Inventory entries are 4 bytes each at `+0xA0`: `{ durability, wear remainder,
count, rounds loaded }`. The entry of item 1 is the Cunes held (`+0xA6`).

### Weapon types (`ItemDefinition + 0x20`, category 2)

| type | what | | type | what |
| ---: | --- | --- | ---: | --- |
| 1 | one-handed sword, dagger, sabre | | 11 | shotgun (M3 Super 90) |
| 2 | two-handed sword | | 12 | sniper rifle (SSG69) |
| 3 | mace, club | | 13 | grenade launcher |
| 4 | war hammer | | 14 | flintlock pistol |
| 5 | axe | | 15 | submachine gun (Ingram M11) |
| 6 | two-handed axe, halberd | | 16 | machine gun (RPK) |
| 7 | revolver | | 17 | rifle (AR-15, M14) |
| 8 | Derringer | | 18 | Panzerfaust |
| 9 | bow | | 19 | crossbow |
| 10 | automatic pistol (M1911, Nambu 14) | | | |

The switch over 2, 4, 6, 9, 11, 12, 13, 15 to 19, copied through many units,
is "is two-handed".

### Special effects (`0x22`/`0x23` ids, `0x24`/`0x25` values)

`Player_GetStat(id, ...)` looks these up over the equipped items. Names are from
the 特殊 line of the item descriptions, matched on the disc tables.

| id | effect | | id | effect |
| ---: | --- | --- | ---: | --- |
| 1-6 | inflicts Poison, Paralyze, Dark, Curse, Gravity, Seal on the wearer | | 13 | MP absorb on hit |
| 7 | immune to all status (no item uses it) | | 14 | critical chance, damage x1.5 |
| 8 | HP regen (one HP every N frames) | | 15 | weight reduction (percent) |
| 9 | HP loss | | 16 | water affinity (no slowdown in water) |
| 10 | HP absorb on hit (percent) | | 17 | physical damage taken, minus percent |
| 11 | MP regen | | 18 | magic damage taken, minus percent |
| 12 | MP loss | | | |

Ids 2, 5 and 7 have no item; their meaning comes from the code alone.

### Other fields

| offset | meaning |
| --- | --- |
| 0x04 | weight in tenths |
| 0x22, 0x24 | category 0 only: HP and MP restored (9999 = full) |
| 0x26, 0x27 | category 0 only: bit 0 usable; bits 1-6 cure (item order); bits 7-12 the six attack/defense buffs |
| 0x29 | category 0 only: use type. 1 Soul Pot, 2 repairs 50% durability, 3 heal or cure, 4 buff, 5 ammunition. Others are keys and quest items |
| 0x26-0x2B | armour: status resist, item order |
| 0x2C-0x3B | armour: the eight stat bonuses |
| 0x2A-0x2F | weapons: status inflicted, item order |
| 0x30-0x3B | weapons: the six attack values |
| 0x3C | maximum durability |
| 0x3E | wear per point of durability (the divisor in the wear function) |
| 0x3F | magazine size (guns), wear per cast (rings) |

Durability and wear:

- A use adds wear; each `0x3E` of it removes one point. At 0 the item is unequipped.
- Striking with a weapon wears it, by a factor of 1, 2 or 4 that depends on the
  target ([guess] its hardness). Being hit wears the armour with the same kind of
  factor, three times as much on the part that was hit.
- Casting wears the ring by `0x3F * (1 - 0.0007*s5)`.
- Buffs (type 4) last 900 frames and add 50% to one damage type's attack and defense.
- [web] Rings break much faster than anything else.

## Spells [code, from ring descriptions]

Spells have no names; each ring has one. The families are: Ruby Wing fire
(arrow, fireball, homing spear), Ill Sapphire ice (arrows, ground pillar, ice block),
Topaz Glass light (3 rings, ball lightning, homing flash), Sad Jade dark (4 swords,
bursting particles, skull), Amethyst Eye poison (bullet, ground pillar, homing fang),
Lost Amber acid (4 bubbles, ground smoke, bursting ball). Ids 746 to 751 are the
rare ones (tornado, acid spring, fire pillar, ice rain, dark thunder, light spear).
`Fx`/`Sfx` functions about homing, ground-hugging or bursting projectiles are
probably these.

## Damage [code]

- Enemy resist values are out of 200: `damage * (200 - resist) / 200`, summed over the three physical
  and the three magic types. The off side is scaled to 30%.
- `Enemy` drops: `def + 0x260` has four `u16` item ids and `+0x268` four percentages;
  the first success drops and the rest are skipped.
- [web] Severing both arms leaves a galp only its kick; the larger galp keeps
  moving without a head; flying creatures fall when their wings are shot.
  Functions about parts, severing and stagger are in `Enemy_*` and `Combat_*`.

## Shops, healing and saving

[code] Menu text ids and what they mean: 140 buy, 141 sell, 142 deposit,
143 withdraw, 145 "HP・MP回復", 146 repair, 157 "use this as payment?", 158 HP cost,
160 cannot buy more, 161 cannot deposit more, 162 cannot receive more,
163 not enough Cunes, 164 not enough HP, 165 too many Cunes to sell.
Player messages: 200 nothing happened, 201 will not open, 202 dead, 203 nothing,
204 cannot carry more.

| place | crystal [web] | what it does |
| --- | --- | --- |
| Merchant | green | buys, sells, stores items |
| Repair point | purple | restores durability, paid in HP (message 164) |
| Heal point | red | restores HP and MP, paid with one item |
| Save point | cyan | saves |

[web] The item given to a heal point can be bought back from the shop.

## World

[code] `menu/dbmap.txm` lists 15 areas. English is the fan patch, others
are literal. Maps are split into 42 map files (`STAM`), and `MapState` has
42 slots for them.

| id | name | English |
| ---: | --- | --- |
| 1 | 底森の祠 | Shrine Below the Forest |
| 2 | 静澄の岸 | Quiet Shore (silent river, the ferry) |
| 3 | 蒼光の域 | Blue Light Area |
| 4 | 奇虫の域 | Insect Area |
| 5 | 赤砂の塔 | Red Sand Spire |
| 6 | 白亜の域 | White Wall Area (chalk castle) |
| 7 | 烈毒の域 | Poison Area |
| 8 | 木賊の界 | Scouring Rush (ivy) |
| 9 | 落滝の界 | Waterfall World |
| 10 | 濃霧の陣 | Fog Area |
| 11 | 断崖の界 | Cliff World |
| 12 | 幻影の陣 | Illusion World |
| 13 | 移床の陣 | Moving Platform Area |
| 14 | 浮座の層 | Bridge Area (elevators; the hub) |
| 15 | 煌珠の層 | Dazzling Globe Area (final) |

Mechanics worth knowing when a map function looks odd:

- Elevators in 浮座の層 need four keys: 珀 (amber) 42, 翠 (emerald) 43, 紅 (crimson) 44,
  紫 (violet) 45. 虚の尖鍵 (41), from Rurufon, opens the way there.
- Insect doors open automatically with 奇虫牙/角/眼 (fang, antenna, eye; 31-33).
- Poison Area: placing 浄化の水晶 (37) on every pedestal in a room clears it.
- Fog door: 霧のかけら (39, 46-48), all pieces opens it.
- 渡空盤 (40) opens broken paths; 魔力鉱の原石 (36) powers devices; 奉魂珠 (35) opens
  the way its owner wants; 古い鍵 (38) opens steel locks.
- [web] Breakable walls and statues, hidden doors, sticky webs that slow walking,
  chutes and instant-death pits, water that slows or poisons.

## Creatures [code]

Ids are the numbers in `scr/chrNNNN_.bin` and
`chr/cNNNNm.stm`; the databook (`menu/dbchar.txm`) lists 68 of
them. They are [guess] also the `EnemyType` ids (0-255).
Romanized spellings follow the kana, which the fan patch does not always.

| ids | family |
| --- | --- |
| 21-24, 101 | ガープ Galp (forest) |
| 25, 26 | ロフ Rof the ferryman, ロフィス Rofis |
| 27-32, 102, 107 | ラルド Raldo (insects; 32 is the queen) |
| 33-36, 103 | マンダス Mandas; 35 ソルガンド Solgand |
| 37-41, 104 | モルドール Mordor |
| 42-46 | ヴァーム Vam (poison area, splits) |
| 47, 105, 108 | パラフェルム Paraferm |
| 48-50 | ビラッシュ Birash |
| 51-56 | グルンダム Grundam |
| 57-60, 109 | ファルト Falt |
| 61-64, 110 | バルーヴァ Baruva |
| 65, 81 | ペスティス Pestis |
| 66, 67, 82, 83 | ネメシス Nemesis |
| 68-73 | ガルディア Gardia |
| 91 | オーブ Orb, the final boss |
| 118, 119 | ネガ・ルルフォン Nega Rurufon (final), ルルフォン Rurufon |

Prefixes: クィドル/クィドリィ often a leader, ガレ a tougher rank; [guess] ミラ ranged,
ネガ and パラ variants. [web] The player can attack any NPC.

[web] Final fight: ネガ・ルルフォン is summoned again and again until the Orb on the ceiling is destroyed.
New Game+ exists, with items that only appear in the second run. The clear data save is menu text 46.
Killing Rof (the ferryman) gives unusually high stats.

## Files on the disc [code]

`TARGET/STAZ.STZ` holds everything except the movies and music: a `STAZ` header,
2,290 32-byte `STZ0` entries, files on 2048-byte sectors. The second checksum-like word
of an entry is the file-name hash (`File_HashName`: rotate left 6, xor upper-case
byte, over the base name). `menu/dbchar.sta` hashes to 0x03FE2DD1, entry 13.

| file | entry | content |
| --- | ---: | --- |
| `.txm` text tables (`STA `) | 15-18 | `dbchar.txm`, `dbitem.txm`, `dbmap.txm`, `help.txm`: creature, item, area and menu text, Shift-JIS |
| `.sta` data tables | | same magic, records with an id first |
| `.tdc`/`TTIX` | | textures: `mapsheet/ms`, `chrimg/cimg`, `item/img`, `area/m` |
| `.stm` (`STAM`) | | models and maps; `chr/c`, `item/i`, `equip/e` |
| `ITPM`, 0x48F91304 | 130 | item base table |
| 0x0DBC359C | 8 | item overlay records |
| 0x03F114AF | 7 | enemy type table, 64 bytes each |
| 0x84A23D27, 0x84A34CE9 | 5, 6 | font glyph table and textures |
| `*.PSS`, `*.ADX` | | on the disc itself: opening, prologue, ending; music `STA_SR`, `STA_TI`, `STA_GO` ([guess] staff roll, title, game over) |

The names in the hash calls tell you what a function loads. Hash a candidate file name and compare
before naming a function after a guess.

## Names that look wrong

Rename candidates, with the evidence. Not applied. Rows not marked [guess] were
read from the function bodies.

| current name | what it does | evidence |
| --- | --- | --- |
| `Player_AddExp_0_001CEAA0` | adds to HP and starts death at 0 | writes `+4` capped by max HP (`+0`); there is no exp in the game |
| `Player_UpdateMp_1_001CDF80` | damage over time | Poison HP loss, Curse MP loss, overweight |
| `Player_UpdateRegen` | equipment effects per frame | effect ids 8-12 and 1-6 |
| `Player_GetStat_2_001CD450` | looks up an equipped special effect | effect ids above |
| `Player_GetLevelInfo_0_001CD980` | status effect to display | status index and level; out 7 = overweight |
| `Player_GetWeight_1_001CDEC0` | overweight stage 0-2 | compares weight and limit |
| `PlayerData_ResetCounters_0_001CEBA0` | ticks the buff timers | decrements `+0x70[6]` |
| `PlayerData_GetGold_0_001CBA30` | Cunes held | item 1's count |
| `PlayerData_GetStatusTimer_0_001CE200` | status level | returns `>> 24`, 0 while immune |
| `Stats_CalcMaxHp_0_001D10B0`, `Stats_CalcMaxMp_0_001D1110` | **swapped** | `CalcMaxHp` reads stats 4-7, `CalcMaxMp` reads 0-3 |
| `Player_OnEnemyKilled_1_001CB980` | adds eight stat gains | also called by the Soul Pot menu |
| `Stats_CalcAttack`/`Defense` `b[6]` | status values | item order, hence the 3/4 swap |
| `ItemType_GetCategory_0_001D1CB0` | is two-handed | the type switch above |
| `ItemType_IsWeapon_0_001D1D50` | ranged kind: 1 gun, 2 bow | types 7-19 |
| `ItemType_IsShield_0_001D1DA0` | is bow or crossbow | types 9 and 19; no shields exist |
| `ItemType_IsGun_0_001D1DD0` | is full-automatic | types 15 and 16 |
| `ItemType_IsMagic_0_001D1E00` | is sniper rifle (scope) | type 12 |
| `Equip_FindSlot_0_001CD2D0` | is immune to a status | resist byte >= 100 |
| `Equip_GetDurability_1_001CCC10` | adds wear, returns broken | changes durability |
| `Equip_DamageWeapon_0_001CC450` | wears the ring | slot 6, item `0x3F` |
| `Equip_DamageAmmo_0_001CC5E0` | wears the active weapon by 1 | [guess] called when firing |
| `Shop_SelectItem_0_001A03C0` | repair item confirm | message 164, not enough HP |
| `Shop_BuyQuantity_0_001A0850` | withdraw quantity | message 162 |
| `Shop_SellQuantity_0_001A0B00` | deposit quantity | message 161 |
| `Shop_Repair_0_001A0DB0` | sell confirm | message 165 |
| `Shop_Heal_0_001A1000` | buy quantity | messages 160 and 163 |
| `Player_TakeHit_1_001C7DC0` | [guess] magic or projectile hit | special effect 18 |
| `Player_TakeHitB_1_001C8070` | [guess] melee hit | special effect 17 |

`D_00222A54[0] & 1` gates the overweight penalty: [guess] a debug or cheat flag.

## Where to look things up

- Item, creature, area and menu text: the four `.txm` tables. Records are
  `{id, offset, offset}` (12 bytes) or `{id, offset}` (8, `help.txm`) after a 16-byte header whose second word is
  the count; strings are cp932. Keep dumps out of the repository.
- The retail ELF has English UI strings too (`gStrPoison`, `gStrGravity`, "LOCATION",
  "SOUND SETTING", "BUY ITEM", "HEALING", "REPAIR"): they date from the original, not
  from the fan patch.

## Sources

Web (GameFAQs, Fandom and TV Tropes refuse automated reading: only the search
engine's extracts of GameFAQs were used, and neither Fandom's page body nor
TV Tropes was read):

- Wikipedia: https://en.wikipedia.org/wiki/Shadow_Tower_Abyss
- GameFAQs mechanics guide by ElucidatedByFir (extracts): https://gamefaqs.gamespot.com/ps2/533276-shadow-tower-abyss/faqs/81234
- Stat guide: https://pastebin.com/8R43CEWU (its stat effects agree with the code except where noted)
- Let's Play with area lore: https://lparchive.org/Shadow-Tower-Abyss/
- Area walkthroughs (fan names for creatures): https://kings-field.neocities.org/map1 and map3 to map11
- Japanese playthrough, with the status screen used above: https://otomemory.blog.jp/archives/1074269087.html, 1074269134, 1074295514
- Second-playthrough notes: same blog. First-playthrough review: https://jispylicious.wordpress.com/2024/03/07/first-playthru-shadow-tower-abyss/
- Spanish fan translation, with file formats, text limits and a term glossary: https://github.com/nox-traducciones/shadow-tower-abyss (`TECH.md`, `GLOSSARY.md`)

Not read: the Fandom wiki, a Japanese Wikipedia article on this game (404),
the official site (offline), the goo.ne.jp cheat page (unreachable). The PCSX2 cheat codes there would give
runtime addresses.
