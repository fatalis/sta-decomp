# Function names

The name and certainty of every game function, and the evidence where it is
recorded. This file is the only place certainty is kept: function names in the
code carry no suffix. A change of name or certainty is logged under
[Change log](#change-log) with its evidence.

## Certainty

How sure the name is accurate and representative:

| certainty | meaning | functions |
| ---: | --- | ---: |
| 3 | clear evidence in the function itself (file-path strings, SDK calls, an unambiguous body) | 176 |
| 2 | well supported by its callees and callers, or by the game data its body reads | 971 |
| 1 | subsystem clear, exact role guessed; or a purely mechanical name (`Enemy_Get5B4b5`) | 488 |
| 0 | best guess from shape and callees | 588 |

Evidence is what this repository's code and the retail disc show. A name
shared with another game's decompilation (King's Field IV) is not evidence on
its own. Every name can change.

## Renaming a function

1. Replace the name as a whole identifier across `src/`, `include/` and
   `config/` (names are unique, so this is safe), then rebuild: `make`.
2. Update the function's row under [Functions](#functions).
3. Add a row to the change log: date, address, old and new name and
   certainty, and the evidence in one sentence.

A certainty change without a rename is logged the same way.

## Change log

| date | address | change | evidence |
| --- | --- | --- | --- |
| 2026-12-01 | `0014D8A0` | `FxTable_GetEntry` 0 -> `FxTable_GetFlags` 2 | returns entry i of fx_proc_flags_001F1E60, the FxProcFlags that tell Fx_UpdateParticle which of its own steps proc i does instead |
| 2026-12-01 | `0014D8E0` | `FxTable_CallA` 0 -> `FxTable_CallEnd` 2 | calls fx_proc_table_001F1EA0[i].end, the third slot (FxProc_NopA, FxProc_ReleaseChild, FxProc_StopLight, Proj_ReleaseEffect); Fx_EndParticle calls it when it lets a particle go |
| 2026-12-01 | `0014D940` | `FxTable_CallB` 0 -> `FxTable_CallUpdate` 2 | calls the second slot with the particle and the frame time; Fx_UpdateParticle calls it every frame |
| 2026-12-01 | `0014D9A0` | `FxTable_CallC` 0 -> `FxTable_CallInit` 2 | calls the first slot; Fx_SpawnParticle calls it on the new particle |
| 2026-12-01 | `0017F890` | `UiAnim_SetColor` 0 -> `UiAnim_Set` 2 | copies a draw record and a list record into list animation i (UiAnim.draw, UiAnim.list) and sets its target to the list's position; no colour involved |
| 2026-12-01 | `00167260` | `Sfx_GetParam180` 1 -> `Sfx_GetScale` 2 | returns FxInstance.scale (0x180), which Fx_UpdateParticle multiplies the sprites' size by and Sfx_DrawMesh the models' scale |
| 2026-12-01 | `00167270` | `Sfx_SetParam180` 1 -> `Sfx_SetScale` 2 | sets that FxInstance.scale |
| 2026-12-01 | `00167280` | `Sfx_GetParam17C` 1 -> `Sfx_GetAlpha` 2 | returns FxInstance.alpha (0x17C), which Fx_UpdateParticle and Sfx_DrawBillboard multiply the particles' alpha by |
| 2026-12-01 | `00167290` | `Sfx_SetParam17C` 1 -> `Sfx_SetAlpha` 2 | sets that FxInstance.alpha |
| 2026-12-01 | `001672A0` | `Sfx_GetDataPtr` 0 -> `Sfx_GetAttack` 1 | returns &FxInstance.attack (0xE80), the record FxProc_AreaDamage hands Combat_ProcessHitWrap as the hit's source while bit b17 is set |
| 2026-12-01 | `001672B0` | `Sfx_GetState` 0 -> `Sfx_SetAttack` 1 | copies the caller's 0x40-byte record into FxInstance.attack and sets b17; it gets nothing |
| 2026-12-01 | `00167670` | `Sfx_SetColor` 0 -> `Sfx_SetLine` 1 | copies two points into FxInstance.line (0x150) and sets b15, which makes Fx_SpawnParticle start the particles from that line instead of the instance's shape; no colour involved |
| 2026-12-01 | `00163C40` | `Fx_GetParentIdx` 0 -> `Fx_GetParent` 3 | returns NULL when the particle's parent index is 0xFFFF, else that particle of the pool sfx_system_sbss_00201FC0; Fx_GetWorldMatrix and Fx_GetWorldVel use the result as a particle |
| 2026-12-01 | `00178870` | `Display_BuildProjection`, 4 -> 3 | builds a perspective matrix: unit matrix, x/y scale = screen_scale / 1024, z = (f+n)/(f-n), w = -2fn/(f-n); game_main calls it with (640, 1, 65536) |
| 2026-12-01 | `001D3DA8` | `Mc_SetErrorStatus`, 4 -> 2 | maps an sceMcSync result to an error code in McState (0x4B6450 is McState + 0x98, the field the step functions set); called by the read and write steps after a failed sync |
| 2026-12-01 | `001D3E30` | `Mc_StepCheck`, 4 -> 3 | state machine over sceMcGetInfo + sceMcSync that fills McState's type, free and format slots of the port/slot; command 3 of Mc_Update |
| 2026-12-01 | `001D3FE8` | `Mc_StepGetDir`, 4 -> 3 | state machine over sceMcGetDir + sceMcSync; command 4 of Mc_Update |
| 2026-12-01 | `001D5280` | `Mc_StepWrite`, 4 -> 3 | sceMcOpen (create/write), sceMcWrite of the caller's buffer in 0x400-byte pieces, sceMcClose; command 7 of Mc_Update, started by Mc_StartWrite |
| 2026-12-01 | `001D58C0` | `Mc_StepCopyFile`, 4 -> 3 | sceRead of an sceOpen'ed file in 0x400-byte pieces, each written to the card with sceMcWrite, then sceClose/sceMcClose; command 8 of Mc_Update |
| 2026-12-01 | `001D5F88` | `Mc_StepRead`, 4 -> 3 | sceMcOpen, sceMcRead, sceMcClose; command 12 of Mc_Update |
| 2026-12-01 | `001D6428` | `Mc_StepFormat`, 4 -> 3 | sceMcFormat + sceMcSync; command 9 of Mc_Update |
| 2026-12-01 | `001D6550` | `Mc_StepChdir`, 5 -> 3 | sceMcChdir + sceMcSync; command 10 of Mc_Update |
| 2026-12-01 | `001D6688` | `Mc_StepMkdir`, 5 -> 3 | sceMcMkdir + sceMcSync; command 11 of Mc_Update |
| 2026-12-01 | `001D67A8` | `Mc_StepFindFile`, 5 -> 3 | sceMcGetDir of the name with at most one entry; a result above 0 sets status 0x2E (found), 0 sets 0x2D; command 13 of Mc_Update |
| 2026-12-01 | `001D6D00` | `Mc_Update`, 4 -> 3 | dispatches McState's command to its step function and clears the command when the step ends |
| 2026-12-01 | `001D6E48` | `Mc_GetCardStatus`, 4 -> 2 | turns the card type and sceMcGetInfo result Mc_StepGetInfo stored for a port/slot into an error code; SaveSys_StepSave and SaveSys_StepLoad call it before their card operations |
| 2026-12-01 | `001D70B8` | `Mc_CheckRoom`, 4 -> 2 | compares the free clusters from sceMcGetInfo (less 2) with the size asked for; error 30 when full, 31 when too small |
| 2026-12-01 | `001D7110` | `Pad_Read`, 4 -> 3 | scePadRead into a local buffer; on a good read checks the terminal id and stores the data with the button word inverted |
| 2026-12-01 | `001DC398` | `Vu0_ProjectToScreen`, 5 -> 3 | VU0: vector times the matrix in vf1-vf4, divide by w, vftoi4 (GS 12.4 fixed point), store |
| 2026-12-01 | `001DC400` | `Vu0_ProjectToScreenFog`, 5 -> 2 | as Vu0_ProjectToScreen, with w = vf12.w + vf13.w / w; that this is the fog value is inferred, nothing in the repo reads it as fog |
| 2026-12-01 | `001DC468` | `Vu0_ProjectToScreen3`, 5 -> 3 | Vu0_ProjectToScreen for three vectors, interleaved |
| 2026-12-01 | `001DC510` | `Vu0_ProjectToScreenFog3`, 5 -> 2 | Vu0_ProjectToScreenFog for three vectors, interleaved; the fog reading is inferred as for Vu0_ProjectToScreenFog |
| 2026-12-01 | `001DC5C0` | `Vu0_LightColor`, 5 -> 3 | VU0: normal times the light directions in vf5-vf7, clamped at 0, times the light colours and ambient in vf8-vf11, times the vertex colour, vftoi0 |
| 2026-12-01 | `001DC6F8` | `Matrix_Multiply`, 5 -> 3 | VU0: 4x4 matrix product |
| 2026-12-01 | `001DC770` | `Vector_WeightedSum4`, 5 -> 3 | VU0: the four rows of a matrix weighted by x, y, z, w of a vector and summed |
| 2026-12-01 | `001DC858` | `Vector_Scale3`, 4 -> 3 | VU0: xyz times a float |
| 2026-12-01 | `001DC870` | `Vector_Scale4`, 5 -> 3 | VU0: xyzw times a float |
| 2026-12-01 | `001DC888` | `Vector_Cross`, 5 -> 3 | VU0: vopmula/vopmsub, the cross product |
| 2026-12-01 | `001CEAA0` | `Player_AddExp` -> `Player_AddHp`, 0 -> 3 | adds to PlayerData + 4 (HP), clamped to 0 and to + 0 (max HP); at 0 starts the death sequence; the game has no experience |
| 2026-12-01 | `001CDF80` | `Player_UpdateMp` -> `Player_UpdateStatusDamage`, 1 -> 2 | every 30 frames: Poison (status 0) costs 3 or 6 HP by level, Curse level 2 (status 4) 1 HP and 1 MP, overweight stage 2 at least 5 HP |
| 2026-12-01 | `001CD6C0` | `Player_UpdateRegen` -> `Player_UpdateEquipEffects`, 1 -> 2 | per frame, applies the equipped special effects 8, 9, 11, 12 (HP/MP regen and loss every N frames) and 1-6 (inflict a status on the wearer) |
| 2026-12-01 | `001CD450` | `Player_GetStat` -> `Player_GetEquipEffect`, 2 | scans the equipped items' special effect ids (ItemDefinition + 0x22/0x23) for an id and returns the largest or smallest value (+ 0x24/0x25) |
| 2026-12-01 | `001CD980` | `Player_GetLevelInfo` -> `Player_GetWorstStatus`, 0 -> 2 | returns the status index and level to show, level 2 effects first, then level 1; 7 is the overweight stage |
| 2026-12-01 | `001CDEC0` | `Player_GetWeight` -> `Player_GetOverweightStage`, 1 -> 3 | compares the weight carried (ctl + 0x418) with the limit (+ 0x41A): 0 under, 1 over, 2 at least 10% over |
| 2026-12-01 | `001CEBA0` | `PlayerData_ResetCounters` -> `PlayerData_TickBuffs`, 0 -> 2 | counts down the six u16 timers at PlayerData + 0x70, which Player_CalcAttack and Player_RecalcStats read as +50% attack and defense per damage type |
| 2026-12-01 | `001CBA30` | `PlayerData_GetGold` -> `PlayerData_GetCunes`, 0 -> 3 | returns the count of inventory entry 1 (PlayerData + 0xA6), item 1 being the Cune; the shop compares it with prices |
| 2026-12-01 | `001CE200` | `PlayerData_GetStatusTimer` -> `PlayerData_GetStatusLevel`, 0 -> 3 | returns the level (the top byte of the status word) of a status, 0 while the status's immunity timer runs |
| 2026-12-01 | `001D10B0` | `Stats_CalcMaxHp` -> `Stats_CalcMaxMp`, 0 -> 3 | swapped with 001D1110: 500 + 4*s4 + 2*(s5+s6+s7) capped at 9999, the max MP formula Player_RecalcStats stores at PlayerData + 2 |
| 2026-12-01 | `001D1110` | `Stats_CalcMaxMp` -> `Stats_CalcMaxHp`, 0 -> 3 | swapped with 001D10B0: 500 + 4*s0 + 2*(s1+s2+s3) capped at 9999, the max HP formula Player_RecalcStats stores at PlayerData + 0 |
| 2026-12-01 | `001CB980` | `Player_OnEnemyKilled` -> `Player_AddBaseStats`, 1 -> 3 | adds eight u16 to the base stats at PlayerData + 0x20 (clamped 0-999) and recalculates; called on an enemy's death and by the Soul Pot in the item menu |
| 2026-12-01 | `001D1CB0` | `ItemType_GetCategory` -> `ItemType_IsTwoHanded`, 0 -> 2 | true for weapon types 2, 4, 6, 9, 11-13, 15-19: the two-handed swords, hammers and axes, bows, crossbows and long guns |
| 2026-12-01 | `001D1D50` | `ItemType_IsWeapon` -> `ItemType_GetRangedKind`, 0 -> 2 | 1 for the gun types 7, 8, 10-18, 2 for the bow and crossbow (9, 19), 0 for melee weapons |
| 2026-12-01 | `001D1DA0` | `ItemType_IsShield` -> `ItemType_IsBow`, 0 -> 2 | true for weapon types 9 (bow) and 19 (crossbow); the game has no shields |
| 2026-12-01 | `001D1DD0` | `ItemType_IsGun` -> `ItemType_IsFullAuto`, 0 -> 2 | true for weapon types 15 (submachine gun) and 16 (machine gun) |
| 2026-12-01 | `001D1E00` | `ItemType_IsMagic` -> `ItemType_IsSniperRifle`, 0 -> 2 | true for weapon type 12, the sniper rifle |
| 2026-12-01 | `001CD2D0` | `Equip_FindSlot` -> `Equip_IsStatusImmune`, 0 -> 2 | true when an equipped armour piece (slots 2-8) has a resist byte of 100 or more for the status (item order, hence the 3/4 swap); Player_AddStatus checks it before applying a status |
| 2026-12-01 | `001CCC10` | `Equip_GetDurability` -> `Equip_AddWear`, 1 -> 3 | adds wear to an item, takes one durability point per ItemDefinition + 0x3E of it, keeps the remainder, returns whether the item broke |
| 2026-12-01 | `001CC450` | `Equip_DamageWeapon` -> `Equip_WearRing`, 0 -> 2 | wears the item in slot 6 (the ring) by + 0x3F * (1 - 0.0007 * Concentration) and unequips broken items |
| 2026-12-01 | `001CC5E0` | `Equip_DamageAmmo` -> `Equip_WearActiveWeapon`, 0 -> 2 | wears the weapon in the active hand (slot by bit 0 of PlayerData + 0x94) by 1 and unequips broken items |
| 2026-12-01 | `001A03C0` | `Shop_SelectItem` -> `Shop_ConfirmRepair`, 0 -> 2 | prices the repair from the durability lost (doubled for a broken item) and checks it against the player's HP; message 164 (not enough HP) |
| 2026-12-01 | `001A0850` | `Shop_BuyQuantity` -> `Shop_WithdrawQuantity`, 0 -> 2 | quantity up to the stored count; refuses with message 162 (cannot receive more) past 99 held |
| 2026-12-01 | `001A0B00` | `Shop_SellQuantity` -> `Shop_DepositQuantity`, 0 -> 2 | quantity up to the held count; refuses with message 161 (cannot deposit more) past 99 stored |
| 2026-12-01 | `001A0DB0` | `Shop_Repair` -> `Shop_ConfirmSell`, 0 -> 2 | prices the sale (ItemDefinition + 7 per unit, 5 or 1 in special cases) and refuses with message 165 (too many Cunes) past 99 |
| 2026-12-01 | `001A1000` | `Shop_Heal` -> `Shop_BuyQuantity`, 0 -> 2 | quantity up to the stock and 99; refuses with message 160 (cannot buy more) past 99 held and 163 (not enough Cunes) |
| 2026-12-01 | `001C7DC0` | `Player_TakeHit` -> `Player_TakeMagicHit`, 1 -> 2 | the hit Combat_ProcessHit sends when the attack's flag is set: no attacker, reduced by special effect 18 (magic damage taken) |
| 2026-12-01 | `001C8070` | `Player_TakeHitB` -> `Player_TakePhysicalHit`, 1 -> 2 | the other hit of Combat_ProcessHit: takes the attacker, reduced by special effect 17 (physical damage taken), armour wear scaled by the attacker |
| 2026-12-01 | `0014DCD0` | `Node_FindById` 2 -> `Stam_FindChunk` 2 | walks a STAM file's chunk tree (StamChunk: child_offset, child_count, size to the next sibling) depth-first for a chunk tag; callers pass tags such as `STSI`, `TDIC`, `CAPS`, `TANI` |
| 2026-12-01 | `00131180` | `SndCh_GetPosition` 1 -> `SndCh_SetRadius` 2 | copies its two floats into SndCh.inner_radius and SndCh.falloff and gets nothing |
| 2026-12-01 | `001311E0` | `SndCh_SetPosition` 2 -> `SndCh_SetDir` 2 | copies the vector into SndCh.dir, not the position |
| 2026-12-01 | `00131250` | `SndCh_SetRange` 0 -> `SndCh_SetDirPower` 2 | stores the float, clamped at 0, in SndCh.dir_power, the exponent of the direction term |
| 2026-12-01 | `001DA7D0` | `Se_RegisterBank` 0 -> `Se_FreeSfx` 2 | marks SeState.effects[i] free (id = -1) for i in 0..4, -1 if it was free already; Snd_LoadBank calls it on the previous slot before Se_RegisterEffect |
| 2026-12-01 | `0013DE50` | `Enemy_GetParamPtr290` -> `Enemy_GetMoveParams`, 1 -> 2 | returns &def->move (ActorDef + 0x290): the turn rate Enemy_GetTurnRateRad reads, the fade time Enemy_UpdateFade reads, the attachment height offset actor_attachments.c adds |
| 2026-12-01 | `0013DE60` | `Enemy_GetParamPtr270` -> `Enemy_GetSenses`, 1 -> 2 | returns &def->senses (ActorDef + 0x270): the sight range, angle and height and the near and active ranges the player-detection check in combat.c compares against |
| 2026-12-01 | `0013E060` | `Enemy_GetParamPtr210` -> `Enemy_GetStats`, 1 -> 2 | returns &def->stats (ActorDef + 0x210): the eight defender stats Enemy_ScaleStats scales into the resistance Combat_SumDamage takes, and the status resist bytes Combat_RollStatusEffects reads |
| 2026-12-01 | `0013E070` | `Enemy_GetParamPtr10` -> `Enemy_GetAttacks`, 1 -> 3 | returns def->attacks (ActorDef + 0x10), the eight Attack records Enemy_InitState and the attack-choosing script command read |
| 2026-12-01 | `0019FD00` | `Inventory_Sort` -> `Shop_ApplyTransaction`, 0 -> 2 | applies the shop action pending in shop_bss_004A3318 and clears it: 1 buy (pays Cunes, moves stock to held), 2 sell, 3 deposit, 4 withdraw, 5 the heal point (takes the item, refills HP and MP), 6 repair (pays HP, restores durability) |
| 2026-12-01 | `001452E0` | `EnemyCmd_SetMapObjFlag` -> `EnemyCmd_RestoreHpMp`, 0 -> 3 | bit 0 of its argument sets the player's HP to the maximum, bit 1 the MP, then plays the level-up sound and spawns effects 0x1EA + bit |
| 2026-12-01 | `0017D170` | `MapCmd_GetEffectState` -> `MapCmd_GetItemCount`, 0 -> 3 | writes Inventory_GetEntry(argument 0)->count, the held count of that item, to the result argument (0 for a bad id) |
| 2026-12-01 | `001444F0` | `EnemyCmd_FindSpawnPoint` -> `EnemyCmd_ChooseAttack`, 0 -> 2 | picks one of the actor's attacks (Enemy_GetAttacks) whose [min_range, max_range) holds the argument, inside the attack's angle cone, off cooldown and passing its chance, lowest priority first, a random one of ties, and returns 0xFF when the map blocks the line to the player |
| 2026-12-01 | `001CC250` | `Equip_CheckAmmo` -> `Equip_GetMainDamageType`, 0 -> 3 | returns the index (Slash, Break, Pierce, Element, Solvent, Spirit) of the largest of the weapon's six attack values, 0 for an item that is not a weapon |
| 2026-12-01 | `001A06B0` | `Shop_Confirm` -> `Shop_ConfirmHeal`, 0 -> 2 | the heal point's confirm: refuses with sound 0x6B while HP and MP are both full, otherwise queues the pending shop action (Shop_ApplyTransaction case 5 refills them) |
| 2026-12-01 | `001CC6F0` | `Equip_DamageOnHit` -> `Equip_WearWeaponOnHit`, 0 -> 2 | adds the hit's wear (times 1, 2 or 4 by its second argument) to the weapon in the active hand with Equip_AddWear and unequips broken items; Player_OnHitEnemy and Player_OnHitObject call it |
| 2026-12-01 | `001CC830` | `Equip_DamageArmor` -> `Equip_WearArmor`, 0 -> 2 | adds wear to the head, body, arms and legs pieces with Equip_AddWear, three times as much to the part the attack hit (Attack.part, 4 = random), and unequips broken items |
| 2026-12-01 | `001E1E70` | `GsText_SetBuffer` -> `GsText_SetFont`, 0 -> 3 | stores its argument as the text state's font, the record GsText_FindGlyph searches and GsText_DrawString takes the line height from |
| 2026-12-01 | `00189020` | `MenuLayout_GetSub` -> `MenuLayout_GetGroups`, 1 -> 3 | returns menu_layouts[i].groups, the sprite groups array of layout i |
| 2026-12-01 | `001D7AF0` | `Pad_GetButtons` -> `Pad_GetState`, 1 -> 3 | returns the slot's scePadGetState result (Pad_UpdateAll stores it; Input_Update compares it with 6, scePadStateStable) |
| 2026-12-01 | `001D7B40` | `Pad_GetTrigger` -> `Pad_GetReqState`, 0 -> 3 | returns the slot's scePadGetReqState result, stored by Pad_UpdateAll |
| 2026-12-01 | `001D7B90` | `Pad_GetStickLX` -> `Pad_GetHeld`, 0 -> 2 | returns the button word of the slot's read record (inverted to active high by Pad_Read) |
| 2026-12-01 | `001D7BB8` | `Pad_GetStickLY` -> `Pad_GetPressed`, 0 -> 2 | returns the buttons that went down this frame (Pad_UpdateAll: buttons & ~previous) |
| 2026-12-01 | `001D7BE0` | `Pad_GetStickR` -> `Pad_GetRepeated`, 0 -> 2 | returns the auto-repeat edges Pad_StepRepeat computes |
| 2026-12-01 | `001D7E38` | `Pad_IsAnalog` -> `Pad_RequestPressure`, 1 -> 2 | asks Pad_UpdateAll for mode 2 (pressure) like Pad_RequestAnalog asks for 1, refusing when the pad is analog without pressure mode |
| 2026-12-01 | `001E2B60` | `GsText_SetColor` -> `GsText_SetClip`, 0 -> 3 | stores its four arguments in the clip rectangle GsText_EmitGlyph tests every glyph against (GsText_Init sets it to 0, 0, 640, 448) |
| 2026-12-01 | `001E2AB0` | `GsText_SetColorIdx` -> `GsText_SetColor`, 0 -> 3 | sets the current and the default text colour, the 0xAARRGGBB word GsText_SetVertex copies into each vertex (credits passes its RGBA bytes) |
| 2026-12-01 | `001E2D08` | `GsText_GetColor` -> `GsText_GetAttr`, 1 -> 3 | returns the four escape attributes (colour, bold, italic, ruby) that GsText_ParseEscape updates |
| 2026-12-01 | `001E2D38` | `GsText_SetColorQ` -> `GsText_SetAttr`, 0 -> 3 | copies the four escape attributes back into the style after GsText_ParseEscape (GsText_DrawString) |
| 2026-12-01 | `001E2AE8` | `GsText_SetFlagA` -> `GsText_SetBold`, 0 -> 3 | sets the attribute the B/b escapes set; GsText_EmitGlyph draws each glyph twice while it is set |
| 2026-12-01 | `001E2AF8` | `GsText_SetFlagB` -> `GsText_SetItalic`, 0 -> 3 | sets the attribute the I/i escapes set; GsText_EmitGlyph shifts the top vertices by it times the slant |
| 2026-12-01 | `001E2B08` | `GsText_SetFlagC` -> `GsText_SetRuby`, 0 -> 3 | sets the attribute the R/r escapes set; GsText_EmitGlyph then draws above the last glyph at the ruby scale without advancing the pen, and GsText_Measure skips the glyph |
| 2026-12-01 | `001E2A48` | `GsText_SetScaleVec` -> `GsText_SetRubyScale`, 0 -> 3 | sets the two factors GsText_EmitGlyph multiplies into the scale only for ruby glyphs (GsText_ResetState: 1/3) |
| 2026-12-01 | `001E2A08` | `GsText_SetPriority` -> `GsText_SetEscapeChar`, 0 -> 3 | sets the character GsText_ParseEscape takes as the start of an escape (GsText_Init passes '#') |
| 2026-12-01 | `001E2AC8` | `GsText_SetLineHeight` -> `GsText_SetItalicSlant`, 0 -> 3 | sets the value GsText_EmitGlyph multiplies by the italic flag and the x scale to shift the top of each glyph |
| 2026-12-01 | `001E2A18` | `GsText_SetSpacing` -> `GsText_SetLineSpacing`, 0 -> 3 | sets the gap GsText_DrawString and GsText_Measure add to the font height for each new line |
| 2026-12-01 | `001E2610` | `GsText_PrintId` -> `GsText_Print`, 0 -> 3 | converts its argument as a Shift-JIS string (Sjis_ToWide) and draws it at the pen |
| 2026-12-01 | `001E26F8` | `GsText_PrintIdAt` -> `GsText_PrintAt`, 0 -> 3 | converts its second argument as a Shift-JIS string (Sjis_ToWide) and draws it at the position given first |
| 2026-12-01 | `00131520` | `Snd_PlaySeVolPan` -> `Snd_PlaySeAtHandle`, 1 -> 2 | plays a sound whose position Snd_StartRequest and the channel update read as *handle + offset, a point inside a pool block that can move (map_command passes a map area's handle and a model frame's offset in it); it sets no pan |
| 2026-12-01 | `0015A2F0` | `File_GetSize` -> `File_GetEntry`, 1 -> 2 | stores the handle's directory entry (FileHandle.entry) in *out; ResTask keeps it as its entry |
| 2026-12-01 | `0015A350` | `File_GetOffset` -> `File_GetSize`, 0 -> 2 | returns the file's unpacked size, ArcEntry.size, or FileHandle.size when flags bit 0 is set; ResTask stores it as its size |
| 2026-12-01 | `0015A300` | `File_GetSectorOrSize` -> `File_GetBufSize`, 0 -> 2 | returns the buffer the file needs, ArcEntry.buf_size (Arc_LoadFileTo unpacks in place inside it), or FileHandle.size when flags bit 0 is set; Iop_LoadModulesFromArc memaligns that much before Arc_LoadFileTo |
| 2026-12-01 | `001E1760` | `ImageLoader_SetFlag` -> `ImageLoader_SetPool`, 0 -> 2 | stores the MemPool the image loader allocates its files from (Pool_Alloc in its task, Pool_Free in ImageLoader_Request); menu.c passes the menu pool |
| 2026-12-01 | `001E1250` | `MapSe_StreamUpdate` -> `ImageLoader_Update`, 0 -> 2 | the task ImageLoader_Init registers: reads the file each ImageLoader_Request slot names into the loader's pool, 0x80000 bytes at a time; nothing in it is a sound |
| 2026-12-01 | `001D9EA0` | `Se_SetMode` -> `Se_SetSpuBase`, 0 -> 2 | stores its argument as both the start and the next free address of the sound RAM allocation (SeSpuHeap); Snd_Init passes 0xD010 after Se_Init has set 0x5010 |
| 2026-12-01 | `001AA130` | `MapState_IncVisits` -> `MapState_AddKill`, 0 -> 2 | increments the area's area_kills and raises area_best_kills to it (Enemy_RecordDefeat calls it for the actor's area when its second argument is set) |
| 2026-12-01 | `001A9FF0` | `MapState_GetKillCount` -> `MapState_GetBestKills`, 0 -> 2 | returns the area's area_best_kills entry (0 for an area with no slot) |
| 2026-12-01 | `001AA090` | `MapState_GetBestKillRate` -> `MapState_GetKills`, 0 -> 2 | returns the area's area_kills entry, the current count MapState_AddKill increments (0 for an area with no slot) |
| 2026-12-01 | `001B77A0` | `MapObj_GetNode` -> `MapObj_FindEntry`, 0 -> 2 | returns the MapObjEntry of area a whose id % 100 is k (NULL when there is none); it searches MapObjArea.entries, not the nodes |
| 2026-12-01 | `001A9430` | `Option_GetSoundMode` -> `Option_GetBrightness`, 0 -> 2 | returns GameOptions byte 0, which the option screen shows as BRIGHTNESS (0..0x40, default 0x20) and menu.c passes to ScreenFx_DrawFade as (v - 0x20) * 2 + 0x80, a full-screen add or subtract around 0x80 |
| 2026-12-01 | `001A94A0` | `Option_GetByte2` -> `Option_GetScreenRatio`, 0 -> 2 | returns GameOptions byte 2, which the option screen shows as SCREEN RATIO with the labels 4:3, 16:9, 16:9(LB); hud_warning moves the HUD by 0x2C when it is 2 |
| 2026-12-01 | `001A9490` | `Option_GetByte3` -> `Option_GetVibration`, 0 -> 2 | returns GameOptions byte 3, which the option screen shows as VIBRATION on/off; game_main passes it to Vibe_Update as its on flag |
| 2026-12-01 | `001B7300` | `Map_FindSfxEntry` -> `Map_FindFog`, 0 -> 2 | returns the area's FOG chunk record of kind 1 with the given id, whose range and colour its callers pass to Fog_RangeToParams and Fog_SetReg |
| 2026-12-01 | `001B72F0` | `Map_GetDefaultLight` -> `Map_GetDefaultFog`, 0 -> 2 | returns the fog record Actor_UpdateFog and the effect draws (sfx_draw.c, sfx_draw_billboard.c) use when Map_FindFog finds none, whose colour and range Map_SetupAmbient writes |
| 2026-12-01 | `001B40B0` | `Map_UpdateTexAnim` -> `Map_ApplyFogScale`, 0 -> 2 | passes the area's SYS fog_scale to Gfx_SetCullFar and does nothing else |
| 2026-12-01 | `001B1560` | `MapObj_GetCamera` -> `MapObj_GetBgColor`, 0 -> 2 | returns the four SYS colour bytes Player_UpdateArea fades the screen clear colour (gs_packet_sdata_00201C5C, drawn by Draw_Rect over the screen) to |
| 2026-12-01 | `0017BD70` | `MapCmd_SpawnSfxOnObject` -> `MapCmd_LerpFog`, 0 -> 2 | finds three fog records of an area by id (Map_FindFog) and sets the first to the blend of the other two |
| 2026-12-01 | `0017BF50` | `MapCmd_SpawnSfxOnObjectB` -> `MapCmd_GetFog`, 0 -> 2 | finds a fog record of an area by id (Map_FindFog) and copies its fields into the script's arguments |
| 2026-12-01 | `0017C150` | `MapCmd_SetObjectAnim` -> `MapCmd_SetFog`, 0 -> 2 | finds a fog record of an area by id (Map_FindFog) and writes the script's arguments into its fields |
| 2026-12-01 | `001B13B0` | `MapObj_SetCamera` -> `MapObj_SetBgColor`, 0 -> 2 | writes its four arguments into the area's SYS colour bytes (MapSys.bg_color), the ones MapObj_GetBgColor returns |
| 2026-12-01 | `0015D580` | `TextColour_Get` -> `Glow_Get`, 1 -> 2 | returns &glows_0030D9A0[i], an entry of the 256 glows Glow_Add fills; its one caller (model_layer.c) reads the radius and frame position and colour of a glow Glow_FindNear returned |
| 2026-12-01 | `0018A410` | `Menu_SetParam` -> `Menu_SetPool`, 0 -> 2 | stores its argument in MenuEvent.pool; Menu_LoadGameRes passes it the menus' MemPool (menu_sbss_002020DC), the one it loads the layouts from |
| 2026-12-01 | `00179DB0` | `MapObj_FindById` -> `Map_FindMessage`, 0 -> 2 | looks up a message by id in the message table (MapObjArea.msg) of the loaded area with the given id and returns it; both callers hand the result to Msg_ShowWrap |
| 2026-12-01 | `001B40F0` | `Map_GetFogEntry` -> `Map_GetLightDef`, 0 -> 2 | returns &area->ltd[i], the area's i-th MapLightDef (the record Map_BuildLights hands to Light_BuildModelLights); the script commands that edit a light definition take it from here |
| 2026-12-01 | `001B8F30` | `MapObj_IsSame` -> `MapObj_GetMaterial`, 0 -> 2 | returns the low three bits of the entry's node byte 0x13; Player_OnHitObject passes it to Equip_WearWeaponOnHit (wear x1 for 1, x2 for 0, x4 otherwise) and Player_PlayHitObjectSe (SE 0x952 + it; 2 for the area's own mesh), so it is the object's material |
| 2026-12-01 | `001374E0` | `Actor_SpawnEffect` -> `Actor_UpdateFog`, 0 -> 2 | takes the MapFog of the part or placed object the actor stands on (Map_FindFog by its fog_id, Map_GetDefaultFog otherwise) and copies its colour, range and intensity into the actor's fog_color / fog_range / fog_intensity, or blends towards them; it spawns nothing |
| 2026-12-01 | `00169D00` | `Sfx_RegisterList` -> `Sfx_FreeStam`, 0 -> 2 | calls Mdl_Free on each non-null entry of the list Sfx_LoadStam fills (MapObjArea.sfx_list, Actor.sfx_list) and clears it; its callers are the area and enemy release paths |
| 2026-12-01 | `001536F0` | `Pool_MarkDead` -> `Pool_InitList`, 0 -> 2 | sets a list block's list words to an empty ring (kind 2, count 0, next and prev the block itself) on a pool; Mdl_InitPool calls it for MdlPool's model and instance lists |
| 2026-12-01 | `001531A0` | `Pool_FreeChunk` -> `Pool_ListRemove`, 0 -> 2 | removes an element from a pool list: kind 1 closes the gap in the array (memcpy or Dma_SprCopy), kind 2 unlinks the block from the ring and frees it (Pool_Free); count drops by one |
| 2026-12-01 | `001535B0` | `Pool_ArrayAppend` -> `Pool_ListAppend`, 0 -> 2 | adds an element at the end of a pool list: kind 1 copies elem_size bytes after the last record (growing the array with Pool_Realloc when full), kind 2 links the block in through Pool_ListInsertAfter |
| 2026-12-01 | `00153360` | `Pool_GrowArray` -> `Pool_ListInsertAfter`, 1 -> 2 | inserts its third argument after its second in a pool list: kind 1 opens a gap in the array after that position and copies the record in, kind 2 links the block in after the given one |
| 2026-12-01 | `001C9B40` | `Player_GetCameraData` -> `Player_GetLights`, 0 -> 3 | returns the address of player_lights, the MdlLights the player is drawn with (Player_UpdateArea eases it towards the area light set under the player, Player_DrawArms copies it into the weapon model's frame); ItemObj_DrawAll uses it for a held item |
| 2026-12-01 | `0017B0F0` | `MapCmd_MoveObject` -> `MapCmd_LerpLightDef`, 0 -> 3 | sets light definition arg 1 of the area to the blend of definitions arg 2 and arg 3 by arg 4 (Map_GetLightDef), the rows chosen by the flag bits of arg 5, then rebuilds the area's lights (Map_BuildLights); no object is moved |
| 2026-12-01 | `0017B410` | `MapCmd_RotateObject` -> `MapCmd_SetLightDefB`, 0 -> 2 | writes args 2-5 into row 4 of light definition arg 1 (Map_GetLightDef) and arg 6 into row 5's x unless it is -100, then rebuilds the area's lights (Map_BuildLights); a second, shorter setter beside MapCmd_SetLightDef |
| 2026-12-01 | `0017B4D0` | `MapCmd_StopObject` -> `MapCmd_SetLightDef`, 0 -> 3 | writes args 2-15 into rows 1, 3, 4 and 5 (x, y) of light definition arg 1 (Map_GetLightDef), then rebuilds the area's lights (Map_BuildLights) |
| 2026-12-01 | `0017B5A0` | `MapCmd_GetObjectState` -> `MapCmd_GetLightDef`, 0 -> 3 | copies rows 1, 3, 4 and 5 (x, y) of light definition arg 1 (Map_GetLightDef) to result args 2-15, the same fields MapCmd_SetLightDef writes |
| 2026-12-01 | `001454E0` | `EnemyCmd_SpawnItem` -> `EnemyCmd_ShowMessage`, 0 -> 3 | looks up message arg 0 (area = arg / 1000, id = arg % 1000, Map_FindMessage) and shows it with Msg_ShowWrap (arg 2 picks 0 or -1), writing its result to arg 1, or 3 when the message does not exist |
| 2026-12-01 | `00144A00` | `EnemyCmd_SpawnEffect` -> `EnemyCmd_HoldItem`, 0 -> 3 | when Player_StepGiveItem returns -1 (no give in progress), starts Player_StartGiveItem with item arg 0 (count arg 1) placed in front of, above and beside the actor by args 3-5 with the actor's rotation; result arg 2 is 0 on success |
| 2026-12-01 | `00144BE0` | `EnemyCmd_SpawnEffectB` -> `EnemyCmd_PlaceItem`, 0 -> 3 | when Player_StepReceiveItem returns -1 (no receive in progress), starts Player_StartReceiveItem with item arg 0 placed in front of, above and beside the actor by args 2-4 with the actor's rotation; result arg 1 is 0 on success |
| 2026-12-01 | `00144B80` | `EnemyCmd_StopEffect` -> `EnemyCmd_GetItemCount`, 0 -> 3 | writes the held count of item arg 0 (Inventory_GetEntry(arg)->count), capped at 0x80, to result arg 1, as MapCmd_GetItemCount does |
| 2026-12-01 | `0017CA60` | `MapCmd_SetFloat` -> `MapCmd_Sqrt`, 0 -> 3 | writes sqrtf(arg 0) to result arg 1 |
| 2026-12-01 | `0017CC90` | `MapCmd_GetPlayerVar` -> `MapCmd_GetMaxHp`, 0 -> 3 | writes PlayerData_Get()->summary.hp_max to result arg 0 |
| 2026-12-01 | `0017CCE0` | `MapCmd_SetPlayerVar4` -> `MapCmd_DamagePlayer`, 0 -> 3 | calls Player_ApplyDamage with its four arguments |
| 2026-12-01 | `0017CD00` | `MapCmd_SetPlayerVar3` -> `MapCmd_AddPlayerStatus`, 0 -> 3 | calls Player_AddStatus with its three arguments |
| 2026-12-01 | `0017CD10` | `MapCmd_GetPlayerStat2` -> `MapCmd_GetStatusLevel`, 0 -> 3 | writes PlayerData_GetStatusLevel(arg 0) to result arg 1 |
| 2026-12-01 | `00129EE0` | `RenderState_Init` -> `Mdl_InitMaterial`, 0 -> 2 | clears a 0x40 MdlMaterial and gives it the default values (0x1000 in its sixteen halfwords, ALPHA fields 0/1/2/1 with FIX 0x80, no texture, no sprite); Game_StartSession fills mdl_override_material with it |
| 2026-12-01 | `0018AEA0` | `Msg_SetParam` -> `Msg_SetPool`, 0 -> 2 | stores the MemPool it is handed; Menu_LoadGameRes passes it the menus' pool (menu_sbss_002020DC) |
| 2026-12-01 | `00189F00` | `Camera_SetShake` -> `Menu_SetOverlayColor`, 0 -> 2 | copies four floats into the colour Menu_Draw halves into a full-screen sprite drawn over the frame while the fourth (alpha) is positive; its one caller passes black with an alpha |
| 2026-12-01 | `0014DB00` | `Task_SetPriorityWrap` -> `Res_StartRead`, 0 -> 2 | returns Task_Request(name, priority, buf): a free ResTask of the read queue, opened on the file and set to request 2 (read), as the handle; it sets no priority of a task |
| 2026-12-01 | `0014DAF0` | `Task_KillWrap` -> `Res_GetState`, 0 -> 2 | returns Task_GetState(handle): the read request's state (the queue's when the handle is NULL); it kills nothing |
| 2026-12-01 | `0014DA70` | `Obj_FreeTimer` -> `Res_LzDone`, 0 -> 2 | returns Lz_GetPackedOffset(&task->lz) for a read-queue task; no object or timer involved |
| 2026-12-01 | `0014DA90` | `Obj_SetTimerEx` -> `Res_LzInit`, 0 -> 2 | returns Lz_StreamInit(&handle->lz, dst, src): starts unpacking the handle's file from src into dst |
| 2026-12-01 | `0014DA80` | `Obj_SetTimer` -> `Res_LzStep`, 0 -> 2 | returns Lz_StreamStep(&handle->lz, steps): unpacks up to steps chunks of the handle's file |
| 2026-12-01 | `0014DC00` | `Res_ReleaseHandle` -> `Res_WaitRead`, 0 -> 2 | returns File_WaitRead(task->file, 0): polls whether the task's file read is still running; releases nothing |
| 2026-12-01 | `0015CC40` | `Mtx_ScaleRotation` -> `Mdl_ScaleLightAlpha`, 0 -> 2 | multiplies the alpha (w) of the five colours of an MdlLights (col[0..3], extra_col) by a factor; every caller passes a light set, no matrix |
| 2026-12-01 | `0015CC80` | `Mtx_LerpRows` -> `Mdl_LerpLightColors`, 0 -> 2 | lerps the five colours of an MdlLights (col[0..3], extra_col) towards a colour, keeping each alpha |
| 2026-12-01 | `001B76C0` | `MapObj_GetNodeFlags` -> `MapObj_FindNode`, 0 -> 2 | returns &area->nodes[entry->node_index] for the entry of area a whose id % 100 is k (NULL when there is none): the node, not flags |
| 2026-12-01 | `001E6040` | `SaveSys_GetSlotState` -> `SaveSys_GetFreeClusters`, 0 -> 2 | returns save_cards[port].free_clusters (Mc_GetFreeClusters' result), not a slot state |
| 2026-12-01 | `001E6060` | `SaveSys_GetCurSlotState` -> `SaveSys_GetCurFreeClusters`, 0 -> 2 | returns save_cards[current port].free_clusters |
| 2026-12-01 | `001E6080` | `SaveSys_GetResult` -> `SaveSys_GetRequest`, 0 -> 1 | returns the current card's request and its status through the argument: 2 scan, 3 format, 5 write, 6 read (what SaveSys_StartScan, StartFormat, StartWriteFile and StartReadFile set), 1 the card poll and 4 unformat (SaveSys_Update's other cases) |
| 2026-12-01 | `0012C7B0` | `Snd_SetStreamParamF054` -> `Snd_SetBank1Offset`, 0 -> 2 | stores its argument as snd_bank_load_0022F040[1].offset (the image loader passes the offset of a bank inside the loaded file) |
| 2026-12-01 | `0012C7A0` | `Snd_SetStreamParamF064` -> `Snd_SetBank2Offset`, 0 -> 2 | stores its argument as snd_bank_load_0022F040[2].offset |
| 2026-12-01 | `0013DCE0` | `Enemy_GetModelData` -> `Enemy_GetAreaOffset`, 1 -> 3 | returns the address of the offset vector of the actor's area (MapObjArea.offset), or 0 without an area; callers add it to waypoints and spawn positions |
| 2026-12-01 | `0013DD10` | `Enemy_GetModelParam174` -> `Enemy_GetRoute`, 1 -> 3 | returns the actor's area's waypoint graph (MapObjArea.rout, the ROUT chunk), or 0 without an area; its callers pass it to the Waypoint_* and Enemy_*Waypoint* functions |
| 2026-12-01 | `0013E0B0` | `Enemy_GetModelField8` -> `Enemy_GetMotion`, 0 -> 2 | returns the motion word of the actor's model instance (MdlInst.motion_w); its one caller passes it to Enemy_GetMotionLength, which takes the motion's length |
| 2026-12-01 | `001455B0` | `EnemyCmd_ShakeCamera` -> `EnemyCmd_FadeScreen`, 0 -> 2 | builds a UiColorF with r, g, b 0 and alpha 256 times its argument and hands it to Menu_SetOverlayColor, whose colour Menu_Draw lays over the whole screen while its alpha is above 0: a fade to black, not a camera shake |
| 2026-12-01 | `0016F410` | `Mdl_SetDrawFlag` -> `Mdl_SetTextures`, 0 -> 2 | stores the texture archive a model binds from (MdlRes.textures, which Mdl_BindMaterial searches) and the flag Mdl_Free tests before freeing that archive |
| 2026-12-01 | `0012C6B0` | `Snd_SetFlagEC15` -> `Snd_QueuePortVolume`, 0 -> 2 | Sets the flag on which Snd_Update, once Se_GetFlag reports the driver idle, sends se_volume to all four ports and resets se_volume to 0x7F; the options menu calls it right after Snd_SetSeVolume. |
| 2026-12-01 | `00156920` | `Draw_ShadowDisc` -> `Draw_DebugCapsule`, 0 -> 2 | its only callers draw collider and weapon capsules under game_settings.debug_lines; it scales a unit ring by the radius (pos.w), aims it along dir and passes the length (dir.w) to Draw_CapsuleWire |
| 2026-12-01 | `00156450` | `Draw_SelectionRing` -> `Draw_CapsuleWire`, 0 -> 1 | Draw_DebugCapsule calls it with the capsule matrix and length / radius: it projects rings of a unit circle and two arcs per segment, raised by that height |
| 2026-12-01 | `001E8C50` | `Movie_VblankHandler` -> `Movie_EndImageHandler`, 0 -> 3 | Movie_Init installs it with AddDmacHandler(2, ...) (GIF DMA end) as video_dec.hid_endimage, and it counts the decoded-picture ring (vo_buf.count) down once a picture has gone out |
| 2026-12-01 | `001E8CB0` | `Movie_DisplayHandler` -> `Movie_VblankHandler`, 0 -> 3 | Movie_Init installs it with AddIntcHandler(2, ...) (INTC vblank start) as video_dec.hid_vblank; it reads the field from GS_CSR, rewrites the fade colour registers and flips the display to the next picture |
| 2026-12-01 | `001E3AF8` | `Credits_InitText` -> `Credits_GetWorkSize`, 0 -> 2 | it returns the text renderer's two buffer sizes plus 0x80 bytes (one CreditsNode) per entry of the file; Ending_* pass a block of that size to Credits_Load, whose Credits_Alloc carves the nodes and buffers out of it |
| 2026-12-01 | `001957E0` | `DbTable_FindA` -> `DbTable_GetText`, 0 -> 2 | returns the string at the entry's third word of a text table (menu/db*.txm); DbItem_GetText's callers show it as the item's description, DbMap_GetText's on the help line |
| 2026-12-01 | `00195840` | `DbTable_FindB` -> `DbTable_GetName`, 0 -> 2 | returns the string at the entry's second word of a text table, the word DbChar_GetName and DbMap_GetLocationName (the place a save slot shows) read |
| 2026-12-01 | `001958A0` | `DbItem_GetCount` -> `DbItem_GetTable`, 1 -> 2 | returns the data of the loaded menu/dbitem.txm, which its callers pass to DbTable_GetText / DbTable_GetName; it counts nothing |
| 2026-12-01 | `001958C0` | `DbChar_GetCount` -> `DbChar_GetTable`, 0 -> 2 | returns the data of the loaded menu/dbchar.txm, which its callers walk as a text table; it counts nothing |
| 2026-12-01 | `001958E0` | `DbMap_GetCount` -> `DbMap_GetTable`, 1 -> 2 | returns the data of the loaded menu/dbmap.txm, whose header count its callers read; it counts nothing |
| 2026-12-01 | `00195900` | `DbChar_FindEntry` -> `DbChar_GetText`, 0 -> 1 | returns the text string of an id in menu/dbchar.txm (the same lookup as DbMap_GetText on the creature table) |
| 2026-12-01 | `001959E0` | `DbMap_GetKillRate` -> `DbMap_GetEnemyCount`, 0 -> 2 | returns a map's value from menu/dbmap.sta, which DbMapProc_DrawInfo divides the map's kill count by for the enemy annihilation rate it prints |
| 2026-12-01 | `00195A30` | `DbMap_GetName` -> `DbMap_GetText`, 0 -> 2 | returns the text string of a map in menu/dbmap.txm (not its name: DbMap_GetLocationName reads that), drawn on the help line by DbMap_Draw |
| 2026-12-01 | `00195BE0` | `ItemSort_GetCount` -> `ItemSort_GetItem`, 0 -> 2 | returns the i-th s16 of menu/itemsort.tbl, which every caller uses as an item id (Inventory_GetEntry, the item definitions) |
| 2026-12-01 | `0019D4A0` | `DbItem_FindA` -> `DbItem_GetText`, 1 -> 2 | DbTable_GetText of menu/dbitem.txm: the item description the shop and the databook item page show |
| 2026-12-01 | `0019D510` | `DbItem_Find` -> `DbItem_GetName`, 1 -> 2 | DbTable_GetName of menu/dbitem.txm: the label of the item lists (UiAnimList.lookup) and the item named in shop notices |
| 2026-12-01 | `00176FB0` | `Vram_AllocBlock` -> `Vram_ReleaseBlock`, 1 -> 3 | its body takes the block off the busy ring, merges its space into a free neighbour or puts it on the hole ring, and sets the owner texture's block to -1; Tex_Release, Vram_AllocForTex (evicting non-resident textures), Vram_Init and Vram_Reset call it to give blocks back |
| 2026-12-02 | `0012C0E0` | `Game_IsNotFlag19A790` -> `Game_IsHudShown`, 0 -> 3 | returns !Hud_IsWorldActive() |
| 2026-12-02 | `001AA750` | `Save_GetByte2F` -> `Save_GetLocation`, 0 -> 3 | returns save_data->player.summary.location |
| 2026-12-02 | `001C99C0` | `Player_GetHpS16` -> `Player_GetHp`, 0 -> 3 | returns the player's status summary hp (0 without a player) |
| 2026-12-02 | `0013E830` | `Enemy_Get5B2b3` -> `Enemy_IsRemoved`, 1 -> 2 | reads EnemyState.removed: set by Enemy_UpdateDeath, blocks Enemy_CanAct, despawns the enemy in Map_UpdateEnemySpawns and hides it from ActorList_Next |
| 2026-12-01 | `00146B90` | `Angle_Wrap2PiB` -> `CosTable_Lookup`, 2 -> 3 | wraps the angle to [0, 2pi) and returns cosine_table[100 * angle], the table CosTable_Init fills with cosf(i * 2pi / 629): a cosine lookup |
| 2026-12-01 | `001CBA60` | `Inventory_RemoveOne` -> `Inventory_AddCunes`, 1 -> 2 | calls Inventory_ChangeCount(1, amount, 0): changes the count of item 1, the Cunes; the shop passes -price * quantity when buying and the sell price when selling |
| 2026-12-01 | `001CBC20` | `Inventory_HasItem` -> `Inventory_CountRounds`, 0 -> 2 | returns rounds + count * rounds_per_unit for an item of use type 5 (ammunition), else 0; Inventory_Consume subtracts from the same sum |
| 2026-12-01 | `001CC060` | `Inventory_GetFlag` -> `Inventory_GetCount`, 0 -> 2 | returns the item's inventory entry count |
| 2026-12-01 | `00187130` | `Item_GetStatValue` -> `Item_IsDurabilityLow`, 0 -> 2 | returns 1 when the item's durability, in the inventory (flag 0) or in storage (Inventory_GetSlot), is at most 20% of max_durability or below 5; the shop and the equipment screens test it per item |
| 2026-12-01 | `001B0B30` | `Map_SetVar` -> `Map_SetGroupOverride`, 0 -> 2 | stores its second argument in the group override (MapObjArea + 0x8E) of the active loaded area with the given id; Map_DrawArea, Map_UpdateSfxVisibility and the item and enemy visibility tests use it instead of the stood-on group unless it is -2 |
| 2026-12-01 | `001B2160` | `MapColl_ClampIndex` -> `MapColl_QueryHit`, 0 -> 2 | clamps the mode to -1 and up and runs MapObj_QueryColliders with no result list: only the CollHit is filled |
| 2026-12-01 | `001A9810` | `MapState_OffsetObjects` -> `MapState_ClearItems`, 0 -> 2 | sets the map's 16 lying-item ids to -1 and their positions to zero; it offsets nothing |
| 2026-12-01 | `001AA650` | `Inventory_FindItem` -> `MapState_CountItem`, 0 -> 2 | counts the lying-item ids equal to the item id over the 42 map states; Inventory_CanObtain adds it to the count, stock and deposit |
| 2026-12-01 | `001AA6B0` | `Inventory_GetSlotFlag` -> `Inventory_GetDeposit`, 0 -> 2 | returns StockEntry.deposit of the item, the count the player stored with the merchant |
| 2026-12-01 | `001AA6D0` | `Inventory_GetSlotCount` -> `Inventory_GetStock`, 0 -> 2 | returns StockEntry.stock of the item while it is listed (state nonzero), else 0 |
| 2026-12-01 | `001AA740` | `Save_GetByte2E` -> `Save_GetNewGamePlus`, 0 -> 2 | returns PlayerSummary.new_game_plus of the save image: 1 after Save_InitNewGamePlus, 2 once the start position was loaded; map items with flag b0 are only placed while it is set (GAME.md: items only in the second run) |
| 2026-12-01 | `001AA760` | `Save_InitNewGame` -> `Save_InitNewGamePlus`, 1 -> 2 | clears the map states and the key items 31-49 but keeps the rest of the player's items, stats and equipment, stocks the shop, sets new_game_plus to 1 and the location to 10 |
| 2026-12-01 | `001AA700` | `Player_SetStatByte` -> `Player_SetNewGamePlus`, 0 -> 2 | stores its argument in PlayerSummary.new_game_plus of the player data and of the save image; the game loop sets 2 after placing the player at the start of a New Game+ |
| 2026-12-01 | `001E62A0` | `SaveSys_StartLoad` -> `SaveSys_StartWriteFile`, 0 -> 2 | sets request 5, which SaveSys_Update runs as SaveSys_StepSave (Mc_StartWriteChecked of SYSTEMDATA or GAMEDATAn); when the file is absent it first checks the free clusters |
| 2026-12-01 | `001E6170` | `SaveSys_StartWrite` -> `SaveSys_StartReadFile`, 0 -> 2 | sets request 6, which SaveSys_Update runs as SaveSys_StepLoad (Mc_StartReadChecked); returns -2 when the file is not on the card |
| 2026-12-01 | `001E5F30` | `SaveSys_StartRead` -> `SaveSys_StartScan`, 0 -> 2 | sets request 2, which SaveSys_Update runs as SaveSys_StepScan (reads the game directory); hands out the card's dir and dir_count |
| 2026-12-01 | `001E7C10` | `SaveSys_StepCheckSpace` -> `SaveSys_StepPollCards`, 0 -> 2 | request 1, what SaveSys_Update runs when idle: refreshes present, formatted and free_clusters of one port and switches to the other port for the next call |
| 2026-12-01 | `001E5E80` | `SaveSys_GetSlotCount` -> `SaveSys_GetFileStates`, 0 -> 2 | fills CardFiles with 0, 1 or 2 per file (absent, present, empty) from the current card's files and empty_files bits |
| 2026-12-01 | `001E6110` | `SaveSys_IsCardReady` -> `SaveSys_GetCurCardKind`, 0 -> 2 | the body of SaveSys_GetCardKind for the current port: 1 no card, 2 unformatted, 0 ready (the name read the other way round) |
| 2026-12-01 | `001A8F00` | `Save_ParseOptionsB` -> `Save_ParseGameImage`, 0 -> 2 | walks the save image's chunks until END_ and copies PCSa, MAPa, ENEa, ITMa and SCHa into the game's save data |
| 2026-12-01 | `001A9080` | `Save_ParseGame` -> `Save_StoreGame`, 1 -> 2 | copies the player data, with the play time, into the save image and writes its six chunk headers: the image to be written |
| 2026-12-01 | `001D6CB0` | `Mc_StartMkdir` -> `Mc_StartFindFile`, 1 -> 2 | sets cmd 13, which Mc_Update runs as Mc_StepFindFile (sceMcGetDir of the name, one entry) |
| 2026-12-01 | `001D6C60` | `Mc_StartChdir` -> `Mc_StartMkdir`, 1 -> 3 | sets cmd 11, which Mc_Update runs as Mc_StepMkdir (sceMcMkdir); SaveSys_StepSave calls it with the game directory's name when the directory is absent |
| 2026-12-01 | `001D6C10` | `Mc_StartGetDir` -> `Mc_StartChdir`, 1 -> 3 | sets cmd 10, which Mc_Update runs as Mc_StepChdir (sceMcChdir of name with path2 as the current-directory buffer) |
| 2026-12-01 | `001D6958` | `Mc_StartRead` -> `Mc_StartGetDir`, 2 -> 3 | sets cmd 4, which Mc_Update runs as Mc_StepGetDir (sceMcGetDir with name, mode, maxent and the table); the save code lists the game directory through it |
| 2026-12-01 | `001D6B50` | `Mc_StartReadB` -> `Mc_StartRead`, 1 -> 3 | sets cmd 12, which Mc_Update runs as Mc_StepRead (sceMcOpen for reading, sceMcRead in 0x400-byte blocks into buf) |
| 2026-12-01 | `001D6910` | `Mc_StartFormat` -> `Mc_StartGetInfo`, 2 -> 3 | sets cmd 3, which Mc_Update runs as Mc_StepGetInfo (sceMcGetInfo); every SaveSys step starts with it before reading the card state |
| 2026-12-01 | `001D6BB8` | `Mc_StartCheck` -> `Mc_StartFormat`, 1 -> 3 | sets cmd 9, which Mc_Update runs as Mc_StepFormat (sceMcFormat); SaveSys_StartFormat's request runs it |
| 2026-12-01 | `001E1FC8` | `GsText_GetVramOffset` -> `GsText_GetWorkSize`, 0 -> 2 | returns 0x1C8 + 2 * n: the GsTextState and GsTextStyle that GsText_Init allocates plus n wide characters; Credits_Setup allocates that much for GsText_Init |
| 2026-12-01 | `001E1EE0` | `GsText_PackColor` -> `GsText_GetPacketSize`, 0 -> 2 | returns 16 * (12 * glyphs + ...) bytes; Credits_Setup allocates that much and hands it to GsText_SetPacketBuf, which divides it back into a glyph capacity |
| 2026-12-01 | `001E1F28` | `GsText_SetVram` -> `GsText_SetPacketBuf`, 0 -> 2 | aligns the buffer to 16, stores it as packet_base and packet_bytes and derives the glyph capacity from the size |
| 2026-12-01 | `001E1FF0` | `GsText_SetRange` -> `GsText_SetQueue`, 0 -> 2 | stores its arguments as gs_text->queue_base and queue_bytes |
| 2026-12-01 | `001E7FA0` | `SaveSys_StepCheckCard` -> `SaveSys_StepFormat`, 0 -> 2 | the step of request 3 (SaveSys_StartFormat): it starts Mc_StartFormat, cmd 9, which runs Mc_StepFormat (sceMcFormat), and marks the card formatted when that succeeds |
| 2026-12-01 | `001E41A8` | `CreditsCb_DrawImage` -> `CreditsCb_UpdateImage`, 0 -> 3 | Credits_InitImageNode stores it as the image node's update callback; it evaluates the keys into the node's corner positions and colours and draws nothing |
| 2026-12-01 | `001E4460` | `CreditsCb_DrawRect` -> `CreditsCb_DrawImage`, 0 -> 3 | stored as the image node's draw callback; it draws the node's TIM as one sprite through Gs_DrawSpriteDirect |
| 2026-12-01 | `001E4318` | `CreditsCb_DrawSprites` -> `CreditsCb_UpdateText`, 0 -> 3 | Credits_InitTextNode stores it as the text node's update callback (CreditsCb_DrawText is the draw one); it sets the text position, fills the trail and the colour, and draws nothing |
| 2026-12-01 | `001E40D0` | `Credits_ParseHeader` -> `Credits_InitImageNode`, 0 -> 3 | Credits_Run calls it for entries of type 2 (images): it sets the image callbacks, the rectangle keys, the TIM pointer and the uv corners from the entry |
| 2026-12-01 | `001E4080` | `Credits_BindCallbacks` -> `Credits_InitTextNode`, 1 -> 3 | Credits_Run calls it for entries of type 0 and 1 (texts): it sets the text callbacks, the text pointer and the rectangle and colour keys |
| 2026-12-01 | `001E4F98` | `Ease_In` -> `Ease_OutQuad`, 1 -> 3 | returns t * (2 - t): fast at the start, slow at the end (quadratic ease-out) |
| 2026-12-01 | `001E5020` | `Ease_Out` -> `Ease_InQuad`, 1 -> 3 | returns t * t: slow at the start (quadratic ease-in) |
| 2026-12-01 | `001E5098` | `Ease_InOut` -> `Ease_OutCubic`, 1 -> 3 | returns t * (t * (t - 3) + 3) = 1 - (1 - t)^3 (cubic ease-out) |
| 2026-12-01 | `001E5128` | `Ease_Smooth` -> `Ease_InCubic`, 1 -> 3 | returns t * t * t (cubic ease-in) |
| 2026-12-01 | `001E51A8` | `GifTag_SetAd` -> `DmaTag_Set`, 1 -> 3 | writes qwc in bits 0-15 and id in bits 28-30 of a DMA tag; Gs_DrawSpriteDirect passes qwc 10 (the GIF tag, four registers and five vertices that follow) and id 7 (end) |
| 2026-12-01 | `001D6FE8` | `Mc_GetCardTypeRaw` -> `Mc_GetInfoResult`, 0 -> 2 | returns McState.res[port][slot], the sceMcGetInfo result Mc_StepGetInfo (command 3) and Mc_PollGetInfo store; not the card type |
| 2026-12-01 | `001D7078` | `Mc_GetFormatRaw` -> `Mc_GetCardType`, 0 -> 2 | returns McState.type[port][slot], the card type sceMcGetInfo reports (2 PS2 card, 3 PocketStation in Mc_GetCardStatus); not the format |
| 2026-12-01 | `001D70A8` | `Mc_GetState` -> `Mc_GetError`, 1 -> 2 | returns McState.err, the error code each Mc_Step* sets (100 on a failed SDK call); SaveSys compares it with 100 |
| 2026-12-01 | `00165260` | `Script_StoreLocal` -> `Script_StoreStack`, 0 -> 3 | writes the value at off in the slot's stack window (stack_base + 0x158), the mirror of Script_LoadStack; Script_OpArith calls it for destination kind 2 |
| 2026-12-01 | `00165400` | `Script_LoadLocal` -> `Script_StoreTable`, 1 -> 3 | writes the value into variable table key & 0xFF (script_local_ptrs, the enemy and map tables) at off; Script_OpArith calls it for destination kind 1, it loads nothing |
| 2026-12-01 | `00165770` | `Script_LoadLocalB` -> `Script_LoadTable`, 1 -> 3 | reads variable table key & 0xFF at off into the operand; Script_FetchOperand calls it for kind 1 beside Script_LoadStack (2) and Script_LoadGlobal (3) |
| 2026-12-01 | `0017ECD0` | `MapCmd_GetItemName` -> `MapCmd_ShowMessage`, 0 -> 2 | shows Msg_GetText(arg 0) with Msg_ShowWrap and stores its result in arg 1 |
| 2026-12-01 | `0017ED20` | `MapCmd_GetObjectName` -> `MapCmd_ShowMapMessage`, 0 -> 2 | shows the area's message Map_FindMessage(id / 1000, id % 1000) with Msg_ShowWrap and stores its result in arg 1 |
| 2026-12-01 | `0017A850` | `MapCmd_SetMapVar` -> `MapCmd_SetGroupOverride`, 0 -> 2 | calls Map_SetGroupOverride(arg 0, arg 1) for areas below 201 |
| 2026-12-01 | `0017A890` | `MapCmd_GetFlagWord` -> `MapCmd_GetFlagByte`, 0 -> 2 | returns byte arg 1 of map state arg 0's flag words (MapState_GetWord(map, byte / 4) >> byte % 4 * 8) as a u8 |
| 2026-12-01 | `0017A920` | `MapCmd_SetFlagBits` -> `MapCmd_SetFlagByte`, 0 -> 2 | replaces byte arg 1 of map state arg 0's flag words with arg 2 (mask and shift by byte % 4) |
| 2026-12-01 | `0017AA40` | `MapCmd_GetPlayerStat` -> `MapCmd_GetButtonPressed`, 0 -> 3 | returns input_ports[0].pressed masked with one of twelve button bits picked by arg 0; no player stat is read |
| 2026-12-01 | `0017B730` | `MapCmd_GetDoorState` -> `MapCmd_GetAnimState`, 0 -> 2 | returns MapObj_GetLight(arg 0, arg 1) |
| 2026-12-01 | `0017B780` | `MapCmd_SetDoor` -> `MapCmd_SetAnimState`, 0 -> 2 | calls MapObj_SetLight(arg 0, arg 1, arg 2) |
| 2026-12-01 | `0017B7A0` | `MapCmd_GetValue` -> `MapCmd_GetPlayerAreaId`, 0 -> 3 | stores the id of player_map_area's area, 0 when the player stands in none |
| 2026-12-01 | `0017C490` | `MapCmd_SetCameraPath` -> `MapCmd_SetBgColor`, 0 -> 2 | passes its five arguments to MapObj_SetBgColor |
| 2026-12-01 | `0017C4B0` | `MapCmd_GetCameraState` -> `MapCmd_GetBgColor`, 0 -> 2 | calls MapObj_GetBgColor(arg 0, &arg 1..4) |
| 2026-12-01 | `0017C6D0` | `MapCmd_SetObjParam` -> `MapCmd_SetNodeFlag`, 0 -> 2 | calls MapObj_SetPartLight(arg 0, arg 1, arg 2) |
| 2026-12-01 | `0017C6F0` | `MapCmd_FadeLight` -> `MapCmd_LerpLight`, 0 -> 3 | sets light arg 1 to light arg 2 * (1 - t) + light arg 3 * t (colour, range, intensity, exponent), as MapCmd_LerpFog does for fogs |
| 2026-12-01 | `0017C930` | `MapCmd_ResetObjects` -> `MapCmd_SetRespawn`, 0 -> 3 | sets or clears the spawn's bit in MapObjArea.respawn_enabled (clearing respawn_held when set) for spawn id arg 1 of area arg 0 |
| 2026-12-01 | `0017C2A0` | `MapCmd_WaitEvent` -> `MapCmd_AdjustBusy`, 0 -> 2 | moves map_busy_count down (mode 0) or up (mode 1) within limits picked by arg 1, reports in arg 2 whether it moved, and calls Game_SetBusy(count > 0) |
| 2026-12-01 | `0017CC80` | `MapCmd_SetItemFlag` -> `MapCmd_DropItem`, 0 -> 2 | calls MapObj_DropItem(arg 0, arg 1) |
| 2026-12-01 | `0017CE80` | `MapCmd_GetPlayerPos` -> `MapCmd_GetPlayerRotation`, 1 -> 3 | stores the player body's rot x, y, z in degrees; the position is MapCmd_GetPlayerPos's |
| 2026-12-01 | `0017CF40` | `MapCmd_SetPlayerPos` -> `MapCmd_SetPlayerRotation`, 1 -> 3 | sets the player body's rot x, y, z from three angles in degrees |
| 2026-12-01 | `0017CFB0` | `MapCmd_SetPlayerPosVec` -> `MapCmd_SetPlayerPos`, 0 -> 3 | sets the player position to (arg 0, arg 1, arg 2) with Player_SetPosAndYaw |
| 2026-12-01 | `0017D350` | `MapCmd_GetPlayerPosB` -> `MapCmd_GetPlayerPos`, 0 -> 3 | stores Player_GetHeadPos's x, y, z |
| 2026-12-01 | `0017D240` | `MapCmd_GetPlayerRot` -> `MapCmd_GetPlayerYaw`, 1 -> 3 | stores the player body's rot y, wrapped to -180..180 degrees |
| 2026-12-01 | `0017D300` | `MapCmd_GetPlayerVarB` -> `MapCmd_GetHp`, 0 -> 3 | stores PlayerData summary.hp, beside MapCmd_GetMaxHp's hp_max |
| 2026-12-01 | `0017D0E0` | `MapCmd_GetPlayerFlag` -> `MapCmd_IsPlayerRunning`, 0 -> 3 | stores ActorCtl.running of Player_GetCtl, 0 without one |
| 2026-12-01 | `0017D930` | `MapCmd_GetGlobal` -> `MapCmd_GetNewGamePlus`, 0 -> 3 | stores Save_GetNewGamePlus() |
| 2026-12-01 | `0017CD50` | `MapCmd_SetPlayerFlags` -> `MapCmd_RollStatusEffect`, 0 -> 2 | fills a seven-entry rate array with arg 1 (or 1000000 when arg 2 is 1) at status arg 0 and passes it to Player_RollStatusEffect |
| 2026-12-01 | `0017D1C0` | `MapCmd_CopyVar` -> `MapCmd_ConvertIntFloat`, 0 -> 2 | mode 0 stores the float arg 1 as an int in arg 0, mode 1 the int arg 0 as a float in arg 1 |
| 2026-12-01 | `0017E050` | `MapCmd_PlayBgm` -> `MapCmd_RunAction`, 0 -> 2 | runs one of eight actions picked by arg 0 (clear a status, add an item, clear an item's new flag, close the message, set a part's light, play or stop a sound, open the map sheet); no music |
| 2026-12-01 | `0017E150` | `MapCmd_SetObjectTexture` -> `MapCmd_SetPartLight`, 0 -> 2 | sets MapPart.light_index to v (-1..31) on every part of the area whose id matches; MapCmd_RunAction's mode 6 |
| 2026-12-01 | `0017E5B0` | `MapCmd_SetSfxParamA` -> `MapCmd_SetSfxAlpha`, 0 -> 2 | calls Sfx_SetAlpha on the effect of the area's sfx entry arg 1 |
| 2026-12-01 | `0017E760` | `MapCmd_GetSfxParamA` -> `MapCmd_GetSfxAlpha`, 0 -> 2 | stores Sfx_GetAlpha of the area's sfx entry arg 1, -1 when there is none |
| 2026-12-01 | `0017E940` | `MapCmd_SetSfxParamB` -> `MapCmd_SetSfxScale`, 0 -> 2 | calls Sfx_SetScale on the effect of the area's sfx entry arg 1 |
| 2026-12-01 | `0017EAF0` | `MapCmd_GetSfxParamB` -> `MapCmd_GetSfxScale`, 0 -> 2 | stores Sfx_GetScale of the area's sfx entry arg 1, -1 when there is none |
| 2026-12-01 | `0017E260` | `MapCmd_GetSfxState` -> `MapCmd_SetSfxPos`, 0 -> 2 | reads the sfx matrix, puts its translation at args 3-5 (mode 1) or at a node's matrix (mode 2) and writes it back with MapObj_SetSfxMatrix |
| 2026-12-01 | `0017DD90` | `MapCmd_GetObjectFlag` -> `MapCmd_GetObjectPos`, 0 -> 1 | stores the translation row of the matrix MapObj_GetBoneMatrix(arg 0, arg 1, arg 2, &m) fills in args 3-5; no flag is read |
| 2026-12-01 | `0017DC00` | `MapCmd_SetLightPos` -> `MapCmd_SpawnSfx`, 0 -> 2 | calls MapObj_SpawnSfx(arg 0, arg 1, &pos, &dir) with two vectors from args 2-7 |
| 2026-12-01 | `0017DB40` | `MapCmd_SetCameraTarget` -> `MapCmd_SetCameraParams`, 0 -> 2 | passes its four float arguments to Camera_StartShake (amplitudes x and y, decay, frames) |
| 2026-12-01 | `0017DEA0` | `MapCmd_SetObjectAnimB` -> `MapCmd_StartObjectAnim`, 0 -> 2 | calls MapObj_TriggerById(arg 0, arg 1) |
| 2026-12-01 | `0017DEB0` | `MapCmd_SetObjectAnimC` -> `MapCmd_StopObjectAnim`, 0 -> 2 | calls MapObj_ResetById(arg 0, arg 1) |
| 2026-12-01 | `0017DE40` | `MapCmd_PlayObjectAnim` -> `MapCmd_SetObjectAnimFrame`, 0 -> 2 | calls MapObj_SetAnimFrame on the node with anim, flags, frame and speed from args 2-5 |
| 2026-12-01 | `0017DEC0` | `MapCmd_GetObjectAnim` -> `MapCmd_GetObjectAnimFrame`, 0 -> 2 | stores MapObj_GetAnimLengthById(arg 0, arg 1, arg 2) |
| 2026-12-01 | `0017E370` | `MapCmd_SetSfx` -> `MapCmd_SetSfxFlag`, 0 -> 2 | calls MapObj_SetSfxVisible(arg 0, arg 1, arg 2) |
| 2026-12-01 | `0013AB00` | `Actor_UpdateAttachments` -> `Actor_Animate`, 0 -> 2 | runs the actor's motion (Enemy_UpdateMotion, Mdl_AnimateAll), blends each part's own motion, rebuilds the bones (Actor_UpdateBones) and adds the root motion to the position; it attaches nothing |
| 2026-12-01 | `00132DB0` | `Combat_CalcDamage` -> `Combat_ChooseAction`, 1 -> 2 | scores seven candidate actions from the distance and angles to the player, the damage taken per hit and EnemyScr_GetActionBias's bias, takes the best and starts its motion with Enemy_SelectMotion; it computes no damage (Combat_ChooseActionByMode's mode 0) |
| 2026-12-01 | `00135490` | `Enemy_SelectAttack` -> `Enemy_SelectTarget`, 1 -> 2 | picks the target by Enemy_GetTargetKind: 0 the player when Enemy_CanSensePlayer holds, 1 the enemy paired with it by area spawn id, 2 the nearest enemy of types 0x33-0x35; stores its position and rotation and returns whether there is one; no attack is chosen |
| 2026-12-01 | `00135990` | `Enemy_EvalAttackRange` -> `Enemy_CanSensePlayer`, 1 -> 2 | returns 1 when the player is within ActorSenses.near_range, within active_range while the player attacks, casts or runs (Player_IsAttacking, Player_IsCasting, Player_IsRunning), or within sight range, height and angle with a clear raycast; then stores the player as the target |
| 2026-12-01 | `001AB2C0` | `Combat_RandomizeDamage` -> `Combat_CalcDamage`, 0 -> 3 | sums damage * (200 - resist) / 200 over the three physical and the three magic types, scales the off side by 0.3 and physical damage by AttackDamage.scale, and applies the x1.5 critical of special effect 14; the only random part is that roll (runs after the old Combat_CalcDamage became Combat_ChooseAction) |
| 2026-12-01 | `001AB500` | `Combat_SumResist` -> `Combat_SumDamage`, 0 -> 2 | sums damage * (200 - resist) / 200 over the six damage types, without the off-side, scale and critical of Combat_CalcDamage; it returns damage, not a resistance |
| 2026-12-01 | `001B8F70` | `Door_CheckOpen` -> `MapObj_UseItem`, 0 -> 2 | Player_UseItem calls it with the item id before using the item: for each object the player faces it stores the id where a map script command reads it and sends event 3, and a nonzero result means the item went to the object; nothing in it is about doors |
| 2026-12-01 | `001B90F0` | `Door_UpdateLocked` -> `MapObj_Interact`, 0 -> 2 | the action button calls it when Player_TryPickup took nothing: on each faced object it opens a type-1 object with open mode 1 (motion 11), opens a type-3 object (motion 10) and drops its item, and sends event 7 |
| 2026-12-01 | `001B9F10` | `MapObj_SnapToGround` -> `MapObj_TriggerBySwing`, 0 -> 2 | the player's attack step calls it with the player's position raised by 220 and the body's rotation: it starts (status 1, motion 1) each type-4 object within reach in front of that position, about 80 degrees either side, and marks it struck; it moves nothing to the ground |
| 2026-12-01 | `001BA3F0` | `Trap_Update` -> `MapObj_UpdateNearTrigger`, 0 -> 2 | MapObj_UpdateAll's step for type-4 objects: plays motion 11 once when the player or an enemy comes within the node's reach (MapObj_IsActorNear), clears the flag when none is, and hands over to MapObj_UpdateStatus once MapObj_TriggerBySwing struck it |
| 2026-12-01 | `001BA680` | `Trap_UpdateIdle` -> `MapObj_UpdateStatus`, 1 -> 2 | MapObj_UpdateAll's step for type-2 objects: advances MapObjState.status from 1 (motion playing) to 2 (fading out by timer, then hidden) or 3 (finished); in status 0 it runs the idle motion |
| 2026-12-01 | `001BA850` | `Trap_SetState` -> `MapObj_UpdateIdleAnim`, 0 -> 2 | counts the object's timer down and restarts motion 0 when it runs out, with a random new timer of 1 to 3, for objects whose entry mode is 2; it sets no state |
| 2026-12-01 | `001BAA10` | `Trap_Attack` -> `MapObj_OnMotionEvent`, 0 -> 2 | the callback MapObj_UpdateAll passes to Mdl_RunMotionEvents: event kind 0 plays a sound (Attack_PlaySe), kind 1 spawns an effect from the area's sfx_list (Attack_SpawnSfx) |
| 2026-12-01 | `001B7D80` | `MapObj_GetAnimState` -> `MapObj_GetLight`, 0 -> 2 | returns MapObjState.light_index of the object whose id % 100 is the key, the light set MapObj_DrawAll uses instead of the entry's when it is not 0xFF |
| 2026-12-01 | `001B7E80` | `MapObj_SetAnimState` -> `MapObj_SetLight`, 0 -> 2 | stores its third argument in MapObjState.light_index of the object whose id % 100 is the key: the light set MapObj_DrawAll draws it with |
| 2026-12-01 | `001B16E0` | `MapObj_SetNodeFlag` -> `MapObj_SetPartLight`, 0 -> 2 | stores its third argument in MapPart.light_index of the part with the given id in the given area: the light set Map_DrawArea draws the part with |
| 2026-12-01 | `001B17E0` | `MapObj_GetCount` -> `MapObj_GetFloorPart`, 0 -> 2 | returns the id of the part the player stands on (MapObjArea.floor_part of player_map_area), -1 for none, and writes that area's id to the out pointer |
| 2026-12-01 | `001B18D0` | `MapObj_GetCountB` -> `MapObj_GetFloorEntry`, 0 -> 2 | returns the id of the object the player stands on (MapObjArea.floor_entry of player_map_area), -1 for none, and writes that area's id to the out pointer |
| 2026-12-01 | `001B7840` | `MapObj_GetNodeIndex` -> `MapObj_FindEntryIndex`, 0 -> 2 | returns the index in MapObjArea.entries of the entry whose id % 100 is the key, -1 for none; it never reads a node |
| 2026-12-01 | `001B78D0` | `MapObj_SetNodeMatrix` -> `MapObj_GetBoneMatrix`, 0 -> 2 | copies the world matrix of mesh n of the object's model (bones[n + 1].m) into the caller's matrix; it writes nothing into the object |
| 2026-12-01 | `001B7A30` | `MapObj_SetNodeMatrixB` -> `MapObj_SetTransform`, 0 -> 2 | copies the caller's matrix into MapObjState.transform and marks the bones for a refresh |
| 2026-12-01 | `001B7B30` | `MapObj_GetNodeMatrix` -> `MapObj_GetTransform`, 0 -> 2 | copies MapObjState.transform of the object into the caller's matrix |
| 2026-12-01 | `001B7480` | `MapObj_GetAnimFrame` -> `MapObj_GetAnimLength`, 1 -> 2 | returns 30 times Mdl_GetMotionLength of the object's motion n (through MapObjArea.animations), 0 when it has none: a length, not the current frame |
| 2026-12-01 | `001B7610` | `MapObj_GetAnimFrameB` -> `MapObj_GetAnimLengthById`, 1 -> 2 | finds the object whose id % 100 is the key and returns MapObj_GetAnimLength of its motion n |
| 2026-12-01 | `001BB320` | `MapObj_InitAnim` -> `MapObj_RestoreState`, 1 -> 2 | MapObj_UpdateAll runs it for every object on the area's first update: starts the entry's idle motion and puts each object type back in the state its MapState field records (opened, broken), dropping a contained item not yet taken |
| 2026-12-01 | `001B11F0` | `MapObj_SetSfxFlag` -> `MapObj_SetSfxVisible`, 0 -> 2 | marks the area effect as visibility set by hand (Map_UpdateSfxVisibility then leaves it) and passes its argument to Sfx_SetEnabled, the flag MapObj_DrawAll and Map_UpdateSfxVisibility clear and set to hide and show effects |
| 2026-12-01 | `0012C400` | `Snd_GetStreamFlag` -> `Snd_IsBankLoaded`, 0 -> 2 | returns the loaded flag of bank group i (0 to 3), which the bank loader sets when a group's bank is in and the cancel and request paths clear; Snd_PlaySe refuses a sound whose group's flag is clear |
| 2026-12-01 | `0012F550` | `Snd_StopStream` -> `Snd_CancelBankLoad`, 1 -> 2 | clears group i's loaded flag and its request and load-in-progress bits in snd_load (resetting the upload when the load had started) and recomputes the pending flag; nothing about streams |
| 2026-12-01 | `0012DA80` | `Snd_StopStream3` -> `Snd_CancelHandBank`, 0 -> 2 | Snd_CancelBankLoad(3): group 3 is the bank Snd_RequestHandBank takes from the held item's model; the player code calls it when the held item changes |
| 2026-12-01 | `0012DD10` | `Snd_StartStream1` -> `Snd_RequestMapSeBank`, 0 -> 2 | marks bank group 1 (the area's SE bank, from the map SE file MapSe loads) for loading after cancelling its current load, and records the area id / 10 the bank belongs to; MapSe's step calls it once the file is in |
| 2026-12-01 | `0012DE00` | `Snd_StartStream2` -> `Snd_RequestMapBgmBank`, 0 -> 2 | marks bank group 2 for loading, once, when the player's area is the one whose map SE file is loaded; Snd_UpdateBankLoad loads group 2 through SndBank_TransferStep, which hands it to Bgm_Play |
| 2026-12-01 | `0012C790` | `Snd_SetStreamId` -> `Snd_SetBankArea`, 0 -> 2 | stores the area id of the map SE file just loaded (MapSe passes the same id to Snd_RequestMapSeBank); Snd_RequestMapBgmBank compares the player's area with it |
| 2026-12-01 | `0012C430` | `Snd_SetMuteFlag` -> `Snd_SetBgmBankRequested`, 0 -> 2 | sets the flag that makes Snd_RequestMapBgmBank do nothing until the area group changes (Snd_UpdateArea clears it); it mutes nothing |
| 2026-12-01 | `0012C7C0` | `Snd_UpdateBgm` -> `Snd_UpdateBankLoad`, 0 -> 2 | steps the loading of the requested bank groups 3, 1 and 2 in turn (register the set, then SndBank_LoadStep or SndBank_TransferStep until done) and sets each group's loaded flag; the game loop waits on it after an area load |
| 2026-12-01 | `0012C4D0` | `Snd_UpdateStreams` -> `Snd_UpdateArea`, 0 -> 2 | when the player's area id / 10 changes it unregisters the old area SE set, cancels groups 1 and 2, requests the new map SE file and the area's sfx; when the area id changes it respawns the area's emitters; returns 1 or 2 for those cases |
| 2026-12-01 | `0012DA90` | `Snd_BindMapSe` -> `Snd_RequestHandBank`, 0 -> 1 | finds the SNDa chunk under STSE in the model file of the item object the player holds (ActorCtl + 0x3C0 or + 0x3C4 by the active-hand bit), stores its offset as bank group 3's and requests group 3 |
| 2026-12-01 | `0012E810` | `SndBank_UploadIndexed` -> `SndBank_UnregisterSet`, 0 -> 2 | sets the SndSeDef of every sound id the block lists back to -1 and clears the group's registered flag: the reverse of SndBank_ParseHeader; it uploads nothing |
| 2026-12-01 | `001303C0` | `Strm_GetParam` -> `Strm_GetVolume`, 0 -> 2 | returns the streamed music's volume (StrmState.volume), the value Strm_SetVolume and the fade in Strm_Update write; the title screen waits for it to reach 0 |
| 2026-12-01 | `001313C0` | `Snd_SetMasterVolume` -> `Snd_StartBgm`, 1 -> 2 | sets the BGM volume, calls Bgm_Resume and marks the BGM playing and not fading; Snd_UpdateBankLoad calls it when the BGM bank (group 2) is in |
| 2026-12-01 | `001313A0` | `Snd_RequestStopAll` -> `Snd_FadeOutBgm`, 1 -> 2 | sets bgm_fading when the BGM is playing; Snd_Update then lowers bgm_fade_volume by 4 a frame and stops the BGM at 0; it stops nothing else |
| 2026-12-01 | `001D9680` | `Bgm_Update` -> `Bgm_StopAfterFade`, 0 -> 2 | ends the BGM like Bgm_Stop (driver command 0x020E instead of 0x0206, waits for the DMA, state 0); Snd_Update calls it when the fade-out volume reaches 0; it updates nothing |
| 2026-12-01 | `001DA720` | `Se_SetPortVolume` -> `Se_ApplySfx`, 0 -> 2 | copies SeState.effects[i] (the effect settings Se_RegisterEffect stored from the area's SEEa chunk) into entry 4 and sends entry 4 to the driver; Snd_Update calls it with snd_state.effect while effect_pending; no volume is involved |
| 2026-12-01 | `001DA8F0` | `Se_SetPortParam` -> `Se_SetPortVolume`, 0 -> 2 | sends the port's channel and a value to the driver (0x20A00); every caller passes a volume (Snd_SetAllPortVolume and Snd_Update with snd_state.se_volume, Snd_UpdateBankLoad with the SE option level x2 capped at 0x7F after a bank load) |
| 2026-12-01 | `001DA920` | `Se_FreeBank` -> `Se_FreePort`, 1 -> 2 | frees the IOP memory of SePort i (sceSifFreeSysMemory of iop_addr) and clears it; SndCh_StopGroup passes snd_state.port[group], and Se_UnloadBank is the one for banks |
| 2026-12-01 | `001DAC30` | `Se_FindFreeBank` -> `Se_FindFreePort`, 0 -> 2 | returns the first of the eight SePorts with no IOP memory (iop_addr 0), -1 when none; its caller stores it in snd_state.port[group] |
| 2026-12-01 | `001DB6B0` | `Se_FindFreeSlot` -> `Se_FindFreeBank`, 0 -> 2 | returns the first of the sixteen SeBanks with no IOP memory (iop_addr 0), -1 when none; SndBank_IopTransferC stores it in snd_state.bank[group] |
| 2026-12-01 | `001DAA90` | `Se_UploadBank` -> `Se_UploadPort`, 1 -> 2 | the IOP upload state machine for SePort i (0 to 7): allocates the port's IOP heap, then copies the buffer with Se_DmaBegin/Se_DmaStep; the SeBank version is the next row |
| 2026-12-01 | `001DB510` | `Se_UploadBankB` -> `Se_UploadBank`, 1 -> 2 | the same upload state machine for SeBank i (0 to 15) and its own state word: allocates the bank's IOP heap and copies the buffer with Se_DmaBegin/Se_DmaStep |
| 2026-12-01 | `001DBEA0` | `Se_VolumeCurveA` -> `Se_Cos`, 0 -> 2 | 0x3FFF * cos of an angle of 0x800 to the turn: Se_Sin of the angle plus a quarter turn (0x200), read from the quarter sine table with linear interpolation; Se_CalcVoiceParam splits a pan with it |
| 2026-12-01 | `001DC0F0` | `Se_VolumeCurveB` -> `Se_Sin`, 0 -> 2 | 0x3FFF * sin of an angle of 0x800 to the turn, read from the 128-entry quarter sine table (0x3FFF * sin(i * pi / 256)) by quadrant with linear interpolation |
| 2026-12-01 | `001D7FD0` | `SndDrv_CallRpcSyncWaitB` -> `SndDrv_SaveState`, 2 -> 2 | waits for the RPC client, calls driver command 0x70000 receiving 0x200 bytes and copies them into a save buffer; Strm_PlayFile and the movie path call it before they take the driver over, Snd_Init at its end |
| 2026-12-01 | `001D7EC0` | `SndDrv_CallRpcSyncWait` -> `SndDrv_RestoreState`, 2 -> 2 | waits for the RPC client, copies the save buffer SndDrv_SaveState filled into the uncached RPC buffer and sends it with driver command 0x80000; Strm_Stop and the movie path call it when they hand the driver back |
| 2026-12-01 | `001E1D20` | `MapSe_GetState` -> `MapSe_IsReady`, 0 -> 2 | returns MapSeLoad.ready, set once the map SE file is in and its banks requested; the game loop's area load waits on it |
| 2026-12-01 | `001D8C60` | `Strm_DrvSetParamA` -> `Strm_DrvCloseFile`, 0 -> 1 | sends stream command 0x03040000 for a channel: Strm_Stop sends it after Strm_DrvStop, and Strm_DrvOpenFile sends the same command when an open fails |
| 2026-12-01 | `0013ED20` | `Enemy_GetMotionId` -> `Enemy_GetSpawnId`, 0 -> 2 | returns the actor's spawn id % 100: Actor.spawn_id when own_ids is set, else the id of its MapSpawn (area spawns[spawn_index]), the number scripts and the MapState counters address an enemy by |
| 2026-12-01 | `0013EDE0` | `Enemy_GetTargetHandle` -> `Enemy_GetAreaId`, 0 -> 2 | returns Actor.area_id when own_ids is set, else the id of the actor's MapObjArea, 0 without one |
| 2026-12-01 | `0013E110` | `Enemy_GetCurrentParamIdx` -> `Enemy_GetAreaSpawnId`, 0 -> 2 | returns area id * 100 + spawn id % 100, both chosen like Enemy_GetAreaId and Enemy_GetSpawnId |
| 2026-12-01 | `0013EE30` | `Ent_IsNull0` -> `Actor_IsPlayer`, 1 -> 2 | returns Actor.id == 0: Actor.id is the EnemyData_Alloc id (MapSpawn.enemy_id for map enemies), and the game loop allocates the player with id 0 |
| 2026-12-01 | `0013F5A0` | `Model_GetMotionFrames` -> `Enemy_GetPartMaxValue`, 2 -> 2 | returns ActorPartDef.max_value of part i, the bound Enemy_AddPartValue clamps the part's value to; combat.c divides damage by it for a part as it divides by Enemy_GetMaxHp for the whole enemy |
| 2026-12-01 | `001A8670` | `Enemy_ResetPartAnim` -> `Enemy_ShowPart`, 1 -> 2 | clears hide_tree on the part's bone in both frames of the instance, the bit Enemy_HidePart sets |
| 2026-12-01 | `0013F0B0` | `Enemy_LoadPartWrap` -> `Enemy_HidePartWrap`, 0 -> 2 | calls Enemy_HidePart with its arguments |
| 2026-12-01 | `001A5970` | `ActorList_FromHandle` -> `Actor_GetHandle`, 1 -> 2 | returns the actor list's handle for the actor's slot (enemy_list_bss_004A4570.handles[a->slot]); Enemy_Destroy and the effect owner fields take that handle |
| 2026-12-01 | `00145620` | `Player_GetFlag521b5` -> `Player_IsRunning`, 1 -> 2 | returns the player's ActorCtl.running (the bit MapCmd_IsPlayerRunning reads) |
| 2026-12-01 | `0017E150` | `MapCmd_SetPartLight` -> `Script_SetPartsLight`, 2 -> 2 | a static helper, not a command (MapCmd_RunAction's mode 6 calls it): sets MapPart.light_index to the light (-1..31) on every part of the area whose id matches; frees the command name for the handler that calls MapObj_SetPartLight |
| 2026-12-01 | `0017C6D0` | `MapCmd_SetNodeFlag` -> `MapCmd_SetPartLight`, 2 -> 2 | calls MapObj_SetPartLight(arg 0, arg 1, arg 2), which sets MapPart.light_index of the area's part with that id; no node flag is set |
| 2026-12-01 | `0017B730` | `MapCmd_GetAnimState` -> `MapCmd_GetObjectLight`, 2 -> 2 | stores MapObj_GetLight(arg 0, arg 1): the object's MapObjState.light_index (MapCmd_GetLight is the one for Light records) |
| 2026-12-01 | `0017B780` | `MapCmd_SetAnimState` -> `MapCmd_SetObjectLight`, 2 -> 2 | calls MapObj_SetLight(arg 0, arg 1, arg 2), which stores the light set in the object's MapObjState.light_index |
| 2026-12-01 | `0017B800` | `MapCmd_ShowObject` -> `MapCmd_SetObjectAnimLoop`, 0 -> 2 | stores arg 2 in MapObjState.anim_loop of the area's object whose entry id is arg 1; visibility is not touched |
| 2026-12-01 | `0017B8A0` | `MapCmd_HideObject` -> `MapCmd_SetObjectIdleAnim`, 0 -> 2 | stores arg 2 in MapObjState.idle_anim of the area's object whose entry id is arg 1; visibility is not touched |
| 2026-12-01 | `0017B930` | `MapCmd_FindObjectNode` -> `MapCmd_FindPartState`, 0 -> 2 | returns the MapPartState (MapObjArea.part_states) parallel to the area's MapPart whose id matches, NULL for none; no object node is read |
| 2026-12-01 | `0017B9E0` | `MapCmd_SetObjectNode` -> `MapCmd_SetPartFlag`, 0 -> 1 | sets bit 0 of MapPartState.flags of part arg 1 in area arg 0 (MapCmd_FindPartState) to arg 2; what the bit means is not known |
| 2026-12-01 | `0017BA30` | `MapCmd_StartStream` -> `MapCmd_RequestMapBgmBank`, 0 -> 2 | calls Snd_RequestMapBgmBank(), which requests the area's BGM bank (bank group 2); no stream is started |
| 2026-12-01 | `0017DD90` | `MapCmd_GetObjectPos` -> `MapCmd_GetBonePos`, 1 -> 2 | stores the translation row of MapObj_GetBoneMatrix(arg 0, arg 1, arg 2): the world position of mesh arg 2 of the object's model, not the object's own transform |
| 2026-12-01 | `0017DA60` | `MapCmd_GetNodePos` -> `MapCmd_GetObjectPos`, 0 -> 2 | stores the translation row of MapObj_GetTransform(arg 0, arg 1), the object's MapObjState.transform (runs after MapCmd_GetObjectPos became MapCmd_GetBonePos) |
| 2026-12-01 | `0017D5B0` | `MapCmd_RotateNode` -> `MapCmd_RotateObject`, 0 -> 2 | replaces the rotation of the object's transform (MapObj_GetTransform/SetTransform) by Mtx_AxisAngle(axis args 2-4, angle arg 5), keeping its translation |
| 2026-12-01 | `0017D6E0` | `MapCmd_RotateNodeRel` -> `MapCmd_RotateObjectRel`, 0 -> 2 | multiplies the object's transform (MapObj_GetTransform/SetTransform) by Mtx_AxisAngle(axis args 2-4, angle arg 5) |
| 2026-12-01 | `0017D810` | `MapCmd_TranslateNode` -> `MapCmd_MoveObject`, 0 -> 2 | adds args 2-4 to the translation of the object's transform (MapObj_GetTransform/SetTransform): the relative move, while the old ...Rel one sets the position |
| 2026-12-01 | `0017D960` | `MapCmd_TranslateNodeRel` -> `MapCmd_SetObjectPos`, 0 -> 2 | sets the translation of the object's transform (MapObj_GetTransform/SetTransform) to args 2-4: an absolute position, not a relative move |
| 2026-12-01 | `0017DC70` | `MapCmd_GetObjectVar` -> `MapCmd_GetFloorPart`, 0 -> 2 | stores MapObj_GetFloorPart(&area_id), the part the player stands on, or -1 when the player's area is not arg 1 |
| 2026-12-01 | `0017DCD0` | `MapCmd_GetObjectVarB` -> `MapCmd_GetFloorEntry`, 0 -> 2 | stores MapObj_GetFloorEntry(), the object the player stands on (-1 for none) |
| 2026-12-01 | `0017DEC0` | `MapCmd_GetObjectAnimFrame` -> `MapCmd_GetObjectAnimLength`, 2 -> 2 | stores MapObj_GetAnimLengthById(arg 0, arg 1, arg 2): the length of the object's motion, not its current frame |
| 2026-12-01 | `0017E370` | `MapCmd_SetSfxFlag` -> `MapCmd_SetSfxVisible`, 2 -> 2 | calls MapObj_SetSfxVisible(arg 0, arg 1, arg 2), which shows or hides the area effect by hand |
| 2026-12-01 | `0017DF20` | `MapCmd_SpawnItem` -> `MapCmd_MoveMapItem`, 0 -> 1 | mode 1 finds the map item arg 2 of area arg 1 (ItemObj_OffsetAll), adds the offset args 4, 9, 10 to its position and sets it with ItemMdl_SetTransform; mode 0 only stores Save_TestItemBit(arg 1); nothing is spawned |
| 2026-12-01 | `0017CAC0` | `MapCmd_SetEffectPos` -> `MapCmd_SpawnItem`, 0 -> 2 | calls MapObj_SpawnItem(item arg 0, position args 1-3, rotation args 4-6, ..., area arg 11, ground arg 12); no effect is positioned (the old MapCmd_SpawnItem is now MapCmd_TestOrMoveItem) |
| 2026-12-01 | `00179E50` | `Event_FindEnemyByMotion` -> `Event_FindEnemyBySpawn`, 0 -> 2 | returns the first actor that is not the player whose Enemy_GetSpawnId and Enemy_GetAreaId match its two arguments (MapCmd_GetEnemyPosition / Rotation pass args 0 and 1); no motion is compared |
| 2026-12-01 | `001E03C0` | `Task_Init` -> `Task_Update`, 1 -> 2 | the per-frame step of the resource queue: runs the registered pollers, recomputes res_queue.state from the requests' states and calls Task_Schedule; Res_Update wraps it and the frame code and the map's wait loop call that every frame; it initialises nothing |
| 2026-12-01 | `001E0590` | `Task_Start` -> `Task_Init`, 1 -> 2 | sets up the resource queue once (res_queue_started): copies the ResIo, stores the task array, its stride and count, clears the mode bits and frees every task (Task_Cancel(NULL)); runs after the old Task_Init became Task_Update |
| 2026-12-01 | `0014DB60` | `Task_InitAll` -> `Res_Init`, 1 -> 2 | the game's set-up of the resource queue (Game_Boot): clears res_pollers and calls Task_Init with res_tasks and the ResIo of Res_Open, Res_Read, Res_Close and Res_WaitRead |
| 2026-12-01 | `001DFCB0` | `Task_RunAll` -> `Task_Cancel`, 1 -> 2 | for one task (or all, NULL): turns a pending read request (2) into a stop request (3), waits (Task_Wait) while a read is in progress, then frees the task (state and request 0, owner -1, ResIo close); Task_Init calls it with NULL to clear the queue |
| 2026-12-01 | `0014DC10` | `Res_Free` -> `Res_Close`, 0 -> 2 | the close operation of the ResIo (ResIo.close): closes the task's file (File_Close) and clears ResTask.file; frees the name for the wrapper below |
| 2026-12-01 | `001DFEE0` | `Task_Run` -> `Task_Free`, 1 -> 2 | for one task (or all, NULL): waits (Task_Wait) while a read is in progress, then frees the task (state and request 0, owner -1, ResIo close); it runs nothing |
| 2026-12-01 | `0014DAB0` | `Task_RunWrap` -> `Res_Free`, 0 -> 2 | calls Task_Free: the streamers (map, map SE, enemies, item models, images) call it on a task whose state is 0 before they drop it, Game_Shutdown with NULL (runs after the old Res_Free became Res_Close) |
| 2026-12-01 | `001E02C0` | `Task_Find` -> `Task_Request`, 0 -> 2 | takes the first free task, opens the file through ResIo.open and queues its read (state and request 2) with the priority and buffer given, owned by the current poller; NULL when no task is free or the open fails; Res_StartRead wraps it |
| 2026-12-01 | `001E0560` | `Task_SetCallback` -> `Task_SetPollers`, 1 -> 2 | stores the poller array and count Task_Update runs (res_queue.pollers, poller_count) and resets the current poller to -1 |
| 2026-12-01 | `001E0020` | `Task_Step` -> `Task_Wait`, 1 -> 2 | runs Task_Update until res_queue.state (NULL) or the task's state is no longer reading (1 or 4), with only the current poller running meanwhile; it does one thing, wait |
| 2026-12-01 | `001E0AB0` | `Task_Dispatch` -> `Task_ReadChunk`, 0 -> 2 | reads the next 0x20000 bytes of a reading task through ResIo.read; then advances the buffer (continuous) or rewinds it and asks to pause (state 4, request 3); when the read returns 0 it closes the task as done (3) or failed (6) |
| 2026-12-01 | `001E0160` | `Task_SetPriority` -> `Task_SetContinuous`, 0 -> 2 | stores its value in ResTask.continuous, which makes Task_ReadChunk advance through the buffer instead of pausing after each chunk; ResTask.priority is a separate field that Task_Request sets |
| 2026-12-01 | `0014DAC0` | `Task_FlushWrap` -> `Res_SetContinuous`, 0 -> 2 | calls Task_SetContinuous; every streamer calls it with 0 right after Res_StartRead, so its reads pause after each chunk of load_buf |
| 2026-12-01 | `001E0180` | `Task_Add` -> `Task_Release`, 0 -> 2 | sets request 1 on one task (or all, NULL): Task_Schedule then frees the task once any read in progress has finished; the streamers call the wrapper on a task still busy when they drop it |
| 2026-12-01 | `0014DAD0` | `Task_AddWrap` -> `Res_Release`, 0 -> 2 | calls Task_Release |
| 2026-12-01 | `001E01F0` | `Task_Remove` -> `Task_Resume`, 0 -> 2 | puts a waiting (2) or paused (5) task back to waiting with a read request (2): the streamers call the wrapper in state 5 after they copied the chunk out of load_buf |
| 2026-12-01 | `0014DAE0` | `Task_RemoveWrap` -> `Res_Resume`, 0 -> 2 | calls Task_Resume |
| 2026-12-01 | `0014DAA0` | `Task_InitWrap` -> `Res_Update`, 0 -> 2 | calls Task_Update: once per frame from the packet flip (GsPkt), and in the map's loop that waits for an area |
| 2026-12-01 | `00178FD0` | `Lz_StreamDone` -> `Lz_GetPackedOffset`, 0 -> 2 | returns (buf_size - (packed_size + 1)) & ~15 of the stream's ArcEntry for a compressed file, 0 for a stored one: the offset in the buffer where the packed data goes so it unpacks in place (the same sum Lz_StreamInit and Arc_LoadFile make); it tests nothing |
| 2026-12-01 | `0014DA70` | `Res_LzDone` -> `Res_GetPackedOffset`, 2 -> 2 | returns Lz_GetPackedOffset of the task's stream; the streamers store it as the byte count already in the buffer before they start copying chunks, so the packed file lands at that offset |
| 2026-12-01 | `0012B8E0` | `Game_RunSubLoop` -> `Game_MenuLoop`, 0 -> 2 | main's loop for the menus (title and the like): opens Menu_Open(the requested menu), then runs frames of input, sound, camera and Frame_RenderLoading with no map or actor update until a request ends it |
| 2026-12-01 | `0012C0A0` | `Game_RequestMode12A` -> `Game_RequestLoadedGame`, 0 -> 2 | the menu calls it after Save_ParseOptions and Save_ParseGameImage of a loaded save: sets game_from_save (Loading_Loop applies the save, Game_StartSession takes the save's location) and skips the menu loop, menu 0x12 |
| 2026-12-01 | `0012C0C0` | `Game_RequestMode12B` -> `Game_RequestNewGame`, 0 -> 1 | the title calls it: clears game_from_save, so Game_StartSession calls Save_StartNewGame, and lets main run the menu loop with menu 0x12 before the game loop |
| 2026-12-01 | `001E9E70` | `MovieCb_Error` -> `MovieCb_StopDma`, 0 -> 2 | libmpeg callback 2 (sceMpegCbStopDMA in the SDK's order, as the ezmpeg sample registers it): calls MovieVideo_StopDma; frees the name for callback 0 |
| 2026-12-01 | `001E9E40` | `MovieCb_Nodata` -> `MovieCb_RestartDma`, 0 -> 2 | libmpeg callback 3 (sceMpegCbRestartDMA): calls MovieVideo_RestartDma; frees the name for callback 1 |
| 2026-12-01 | `001E9EA0` | `MovieCb_AudioYield` -> `MovieCb_Nodata`, 0 -> 2 | libmpeg callback 1 (sceMpegCbNodata), the ezmpeg sample's mpegNodata: sends audio to the IOP, yields the thread and feeds newly read blocks to the IPU DMA (MovieVideo_AddDma) |
| 2026-12-01 | `001E9EE0` | `MovieCb_Nop` -> `MovieCb_Error`, 2 -> 2 | libmpeg callback 0 (sceMpegCbError): returns 1 and does nothing else (runs after the old MovieCb_Error became MovieCb_StopDma) |
| 2026-12-01 | `001E9E10` | `MovieCb_Audio` -> `MovieCb_Background`, 0 -> 2 | libmpeg callback 4 (sceMpegCbBackground): sends the audio ring to the IOP (MovieAudio_Send) |
| 2026-12-01 | `001E9DC0` | `MovieCb_Image` -> `MovieCb_TimeStamp`, 0 -> 2 | libmpeg callback 5 (sceMpegCbTimeStamp): fills the decoder's time stamp request from MovieVideo_GetTs |
| 2026-12-01 | `001EAB10` | `MovieVideo_Reset` -> `MovieVideo_StopDma`, 0 -> 2 | stops the IPU input DMA (ch 4) and the output DMA (ch 3), saves their registers and IPU_BP / IPU_CTRL into the ring's env and clears is_active: the ezmpeg sample's viBufStopDMA |
| 2026-12-01 | `001EA750` | `MovieVideo_DmaHandler` -> `MovieVideo_RestartDma`, 0 -> 2 | restarts the IPU DMA from the registers MovieVideo_StopDma saved, rewinding by the bytes still in the IPU FIFO and re-issuing the IPU command: viBufRestartDMA; it is no handler |
| 2026-12-01 | `001EAC70` | `MovieVideo_IpuHandler` -> `MovieVideo_AddDma`, 0 -> 2 | drops the blocks the IPU DMA consumed and appends the blocks read since (read_bytes / 2048) to the DMA tag chain, then restarts channel 4: viBufAddDMA |
| 2026-12-01 | `001EA2E0` | `MovieVideo_GetFrame` -> `MovieVideo_GetTs`, 0 -> 2 | finds the time stamp of the stream position the IPU is decoding (D4_MADR minus the FIFO) among the ring's MovieTimeStamps, returns its pts / dts and releases the older ones: viBufGetTs |
| 2026-12-01 | `001EA4D0` | `MovieVideo_FindTimestamp` -> `MovieVideo_ModifyTs`, 0 -> 2 | before a new stamp is stored, trims or releases the older stamps whose regions it overlaps: viBufModifyTs; it returns 0 and finds nothing |
| 2026-12-01 | `001EB060` | `MovieVideo_Clear` -> `MovieVideo_Reset`, 0 -> 2 | resets the ring's counters and DMA state and rebuilds its tag chain (one tag per 0x800 block, then a jump back): viBufReset (runs after the old MovieVideo_Reset became MovieVideo_StopDma) |
| 2026-12-01 | `001EA0D0` | `MovieVideo_PutData` -> `MovieVideo_Flush`, 0 -> 2 | writes the MPEG sequence end code (00 00 01 B7) into the ring and rounds read_bytes up to a whole block so the IPU gets the tail: the ezmpeg sample's videoDecFlush |
| 2026-12-01 | `001E9EF0` | `Movie_DecodeFrame` -> `Movie_Decode`, 1 -> 2 | decodes pictures until sceMpegIsEnd (or a stop request, state 1), each into the next free VoBuf picture marked ready for the vblank handler, then sceMpegReset: all the pictures of the movie, not one frame |
| 2026-12-01 | `001EA060` | `Movie_DecodeWrap` -> `Movie_DecodeMain`, 0 -> 2 | the decode thread's entry: resets the video ring and the VoBuf, runs Movie_Decode, waits for the shown pictures to drain and sets the decoder's state to 3 (the ezmpeg sample's videoDecMain) |
| 2026-12-01 | `001E9020` | `Movie_BuildUploadPacket` -> `Movie_BuildFadePacket`, 0 -> 2 | builds a sprite over the rectangle (PRIM 0x44, alpha blended) in the movie_fade colour and records the colour register's address in movie_fade.colour_regs[j][i] so the vblank handler can raise the fade; nothing is uploaded |
| 2026-12-01 | `00162CE0` | `Fx_EvalTrackB` -> `Fx_EvalEmitterCurves`, 1 -> 2 | evaluates an emitter's curves (rate, start position, life, start velocity, spread, its exponent, inherited velocity) into an FxSample for the bits of curveMask |
| 2026-12-01 | `00162490` | `Fx_EvalTrack` -> `Fx_EvalShapeCurves`, 1 -> 2 | evaluates the effect header's curves into the FxShape where particles start (six vectors, five values) for the bits of curveMask |
| 2026-12-01 | `00160370` | `Fx_UpdateEmitter` -> `Fx_UpdateParticle`, 0 -> 2 | steps one FxParticle a frame (life, curves, its proc's update, motion, the draw record, child emission) and returns 1 when it ends; Sfx_UpdateAll calls it per particle |
| 2026-12-01 | `00162700` | `Fx_UpdateChildren` -> `Fx_EmitNodes`, 1 -> 2 | spawns the particles due this frame from an instance's emitter node and its next siblings (Fx_SpawnBurst with no parent), counting them in FxNode.emitted |
| 2026-12-01 | `001629E0` | `Fx_UpdateChildrenEx` -> `Fx_EmitChildNodes`, 1 -> 2 | the same for the child nodes of a particle: Fx_SpawnBurst with the particle as parent, counting in FxParticle.emitted[depth] |
| 2026-12-01 | `00168D70` | `Sfx_UpdateInstance` -> `Fx_EndParticle`, 0 -> 2 | ends a particle: the first call runs its proc's end, stops its sound, raises event 1 and marks it dead; the next returns it to the free list (Fx_FreeParticle) |
| 2026-12-01 | `00169030` | `Sfx_UpdateTransforms` -> `Sfx_UpdateInstances`, 1 -> 2 | per live instance: range check against the fog distance, camera-fixed matrix, frees it when stopped and empty, else Sfx_StepInstance; returns the number of live instances |
| 2026-12-01 | `001697A0` | `Sfx_UpdateNode` -> `Sfx_StepInstance`, 1 -> 2 | advances an instance's time (looping or stopping at the header's period) and emits from its nodes (Fx_EmitNodes) while enabled |
| 2026-12-01 | `0016AF40` | `Sfx_ListInsert` -> `Fx_FreeParticle`, 0 -> 2 | unlinks a particle from its live list and its node's sibling chain, pushes it on the free list and counts it free |
| 2026-12-01 | `0016B0F0` | `Sfx_ListAlloc` -> `Fx_AllocParticle`, 0 -> 2 | pops a particle off the free list onto the live list (1: depth sorted), links it before the node's head and marks it active |
| 2026-12-01 | `00169630` | `Sfx_CullFinished` -> `Fx_CopyLastFramePrims`, 0 -> 2 | copies every active particle's draw record of the other buffer into the current one; nothing is culled |
| 2026-12-01 | `00167640` | `Sfx_SetFlag` -> `Sfx_SetEnabled`, 0 -> 2 | sets FxInstance.enabled: emission and time run only while it is set, billboards draw with alpha 0 and model particles not at all while it is clear |
| 2026-12-01 | `0016B200` | `Sfx_SetOwnerFlag` -> `Sfx_SetDrawLayer`, 0 -> 1 | sets FxHeader.b3, which makes Sfx_DrawAll open the instance with GsPkt_SetLayer instead of GsPkt_SetLayerB; no owner is involved |
| 2026-12-01 | `00163FF0` | `Fx_DrawSprites` -> `LightTex_Bind`, 0 -> 2 | finds this frame's 16x16 light texture for the TXFN digits, the model's light block and colour by LightTex_HashKey, builds it (LightTex_Build) when missing and calls its upload packet |
| 2026-12-01 | `00164320` | `Fx_ResetSpriteCount` -> `LightTex_ResetBound`, 0 -> 2 | forgets the light texture bound last, so the next LightTex_Bind sends its packet again |
| 2026-12-01 | `00164330` | `Fx_FreeSpriteBuffer` -> `LightTex_ReleaseVram`, 0 -> 2 | releases the resident texture whose VRAM the light textures are uploaded to |
| 2026-12-01 | `00164350` | `Fx_BeginFrame` -> `LightTex_BeginFrame`, 0 -> 2 | empties this frame's light texture cache and takes a resident texture's VRAM (Tex_Resident) as the upload address |
| 2026-12-01 | `001643B0` | `Lightning_InitAll` -> `LightTex_InitAll`, 1 -> 2 | lays out the packets of both frames' 64 light textures and the 16x16 normals |
| 2026-12-01 | `00164440` | `Lightning_BuildStrip` -> `LightTex_Build`, 0 -> 2 | lights 256 sphere normals with two directional lights (camera space, diffuse plus highlight) and writes the 16x16 texels |
| 2026-12-01 | `00164940` | `Lightning_ResetPoints` -> `LightTex_InitNormals`, 0 -> 2 | fills the 16x16 table of sphere normals the light texture's texels are lit from |
| 2026-12-01 | `00164A60` | `Fx_HashKey` -> `LightTex_HashKey`, 1 -> 2 | hashes the light block (0xA0 bytes) and the colour into the key LightTex_Bind caches light textures by |
| 2026-12-01 | `00164BB0` | `Lightning_Init` -> `LightTex_InitPacket`, 0 -> 2 | writes a light texture's DMA and GIF tags: a BITBLTBUF/TRXDIR image upload of 0x40 quadwords and the TEX0 that binds it |
| 2026-12-01 | `00148120` | `FxProc_OrientToVelocity` -> `FxProc_Tumble`, 0 -> 1 | adds gravity (+980 on y) and two forces off the particle's axes to its velocity, moves it and turns its matrix about x by a rate from its tilt; proc 26's update |
| 2026-12-01 | `001484D0` | `FxProc_RandomSpin` -> `FxProc_InitTumble`, 0 -> 1 | proc 26's init: picks FxProc_Tumble's three coefficients in FxParticle.work from the parameters with random spread, and optionally a random orientation |
| 2026-12-01 | `001489B0` | `FxProc_FollowEnemy` -> `FxProc_AimAtEnemyById`, 0 -> 2 | proc 25's init: finds the actor whose id is parameter 0, stores its Enemy_GetAreaSpawnId and turns the particle's matrix toward it |
| 2026-12-01 | `00148B30` | `FxProc_SpawnRandomChild` -> `FxProc_SpawnEffectDelayed`, 0 -> 2 | spawns system effect parameter 2 at the particle once, at its start or after a random part of the emitter's period (parameter 1) |
| 2026-12-01 | `00149EB0` | `FxProc_RandomBounce` -> `FxProc_DeflectOntoGround`, 0 -> 2 | proc 20's init: turns the velocity by a random yaw and pitch within the parameters and puts the particle on the ground below it, ending it when there is none |
| 2026-12-01 | `0014A210` | `FxProc_ScatterAround` -> `FxProc_PlaceAroundPlayer`, 0 -> 2 | moves the particle to a random point in a ring around the player, offset along the player's direction, facing a set or the player's yaw |
| 2026-12-01 | `0014AB80` | `FxProc_SeekNearestEnemy` -> `FxProc_InitAtNearestEnemy`, 0 -> 2 | proc 16's init: moves the particle to the nearest enemy (Proj_FindNearestEnemy) or the player, scaled by its definition's size |
| 2026-12-01 | `0014AF10` | `FxProc_AimAlongGround` -> `FxProc_PlaceAheadOfPlayer`, 0 -> 2 | moves the particle to an offset turned by the player's yaw, ending it when the line from the player to there is blocked |
| 2026-12-01 | `0014B1B0` | `FxProc_HomingProjectile` -> `FxProc_UpdateBeam`, 0 -> 2 | keeps the particle at the player, turns it toward an enemy in the cone at a limited rate, ray-tests the beam and hits the first enemy or wall, stretching scale.y to the hit |
| 2026-12-01 | `0014B9E0` | `FxProc_InitHoming` -> `FxProc_InitBeam`, 0 -> 2 | FxProc_UpdateBeam's init: start length, the player's yaw and no hit effect |
| 2026-12-01 | `0014BA10` | `FxProc_PullTowardEnemy` -> `FxProc_HomeOnEnemy`, 0 -> 2 | steers the velocity toward the enemy found by FxProc_InitHomeOnEnemy with a weakening pull and raises its event when close |
| 2026-12-01 | `0014BC90` | `FxProc_TrackEnemyBone` -> `FxProc_InitHomeOnEnemy`, 0 -> 2 | proc 12's init: finds the actor whose id is parameter 1, stores its Enemy_GetAreaSpawnId and the pull strength from its distance |
| 2026-12-01 | `0014BE70` | `FxProc_SpawnTimed` -> `FxProc_SpawnOnLanding`, 0 -> 2 | ends the particle once it is below the ground point FxProc_FindGround stored and spawns effect parameter 0 there |
| 2026-12-01 | `0014BF60` | `FxProc_SnapToGround` -> `FxProc_FindGround`, 0 -> 2 | proc 11's init: line-tests down from the particle and stores the ground point and whether there is one in FxParticle.work; it does not move the particle |
| 2026-12-01 | `0014C6F0` | `FxProc_ScaleByDistance` -> `FxProc_FadeByDistance`, 0 -> 2 | sets the particle's alpha from its distance to the player between two ranges; nothing is scaled |
| 2026-12-01 | `0014C870` | `FxProc_SetDone` -> `FxProc_InitFadeByDistance`, 0 -> 2 | proc 8's init: sets the bit that makes Fx_UpdateParticle rebuild the colour every frame, for FxProc_FadeByDistance |
| 2026-12-01 | `0014D310` | `FxProc_MoveToward` -> `FxProc_HomeOnPlayer`, 0 -> 2 | steers the velocity toward the player with a weakening pull |
| 2026-12-01 | `0014D410` | `FxProc_InitTowardEnemy` -> `FxProc_InitHomeOnPlayer`, 0 -> 2 | proc 3's init: the pull strength from the distance to the player's Enemy_GetBodyPosPtr point |
| 2026-12-01 | `0014DA30` | `FxProc_InitAtOrigin` -> `FxProc_ClearState`, 0 -> 2 | clears FxParticle.work (the union with hit_ids) and state.w; nothing is placed |
| 2026-12-01 | `0014CAC0` | `FxProc_AimAtEnemyCone` -> `FxProc_PlaceAtEnemyOnGround`, 0 -> 2 | moves the particle to the ground under an enemy in the player's cone, or under an offset ahead of the player, facing the player's direction |
| 2026-12-01 | `0014D020` | `FxProc_AimAtBestTarget` -> `FxProc_PlaceAtBestTarget`, 0 -> 2 | moves the particle to Proj_FindBestTarget's actor or an offset ahead of the player, ending it when the line from the player is blocked |
| 2026-12-01 | `0014CEC0` | `FxProc_SlideOnSurface` -> `FxProc_InitOnGround`, 0 -> 2 | proc 5's init: puts the particle on the ground within parameter 0 and flattens its velocity, ending it when there is no ground |
| 2026-12-01 | `0014CDC0` | `FxProc_StopAtWall` -> `FxProc_FollowGround`, 0 -> 2 | proc 5's update: keeps the particle on the ground within parameter 1, ending it when there is none |
| 2026-12-01 | `00163D90` | `Fx_GetWorldPos` -> `Fx_GetWorldVel`, 1 -> 2 | returns the particle's velocity in world space (its vel through the matrices of up to three local parents); Fx_SpawnParticle adds a share of the parent's to the new particle's velocity |
| 2026-12-01 | `001325F0` | `ScreenFx_DrawLetterbox` -> `ScreenFx_TargetFrame`, 0 -> 2 | sets FRAME, ZBUF and SCISSOR of both contexts back to the frame buffer of this frame and the default blend and test registers; it draws nothing |
| 2026-12-01 | `00156F60` | `ScreenFx_DrawFade` -> `ScreenFx_DrawLetterbox`, 0 -> 2 | draws the black bars at the top and bottom of the screen while game_settings.screen_ratio is 2 |
| 2026-12-01 | `00157110` | `ScreenFx_DrawBars` -> `ScreenFx_DrawFade`, 0 -> 2 | draws a full-screen fade: alpha |level - 0x80| with a blend that darkens below 0x80 and brightens above |
| 2026-12-01 | `001327B0` | `ScreenFx_DrawRestore` -> `ScreenFx_TargetOffscreen`, 0 -> 2 | points FRAME, ZBUF and SCISSOR of both contexts at the offscreen buffer ScreenFx_BeginOffscreen set up (offscreen_fbp, offscreen_zbp, its size) |
| 2026-12-01 | `001329D0` | `ScreenFx_Begin` -> `ScreenFx_BeginOffscreen`, 0 -> 2 | lays out an offscreen colour buffer of w x h at FBP n with its depth buffer after it, once, and clears it (ScreenFx_DrawCopy) |
| 2026-12-01 | `00132930` | `ScreenFx_Draw` -> `ScreenFx_EndOffscreen`, 0 -> 2 | composites the offscreen buffer (ScreenFx_DrawBlurPasses with the colour), restores the default blend and marks the offscreen buffer free |
| 2026-12-01 | `00157320` | `ScreenFx_DrawTint` -> `ScreenFx_ClearDepth`, 0 -> 2 | draws full-screen strips with z = the argument, the alpha test failing with AFAIL ZB_ONLY and the depth test ALWAYS: only the depth buffer is written |
| 2026-12-01 | `00157FE0` | `Weather_RespawnParticle` -> `Weather_ResetGrid`, 0 -> 2 | zeroes the velocities of one 8x11 grid of the water warp and scatters its inner points randomly, the border at 0 |
| 2026-12-01 | `00159340` | `ScreenFx_SetFlashParams` -> `ScreenFx_SetRadialBlur`, 0 -> 2 | fills blur[0], the first radial blur: tint, alpha, ring radius and angle step, two copies (PointLight_Update passes its blend) |
| 2026-12-01 | `00159400` | `ScreenFx_SetFadeTarget` -> `ScreenFx_SetFilterTarget`, 0 -> 2 | starts blending ScreenFx.filter, the colour filter, from its value to the given colour over the duration |
| 2026-12-01 | `00159480` | `ScreenFx_InitEntry` -> `ScreenFx_InitRadialBlur`, 0 -> 2 | sets a ScreenFxBlur's defaults (small buffer at FBP 0x182, 256x128, two copies, tint and angles) |
| 2026-12-01 | `00159590` | `ScreenFx_GetParamsA` -> `ScreenFx_EnableRadialBlur2`, 0 -> 2 | sets flags.radial_blur2 and returns blur[1] |
| 2026-12-01 | `001595C0` | `ScreenFx_GetParamsB` -> `ScreenFx_EnableRadialBlur`, 0 -> 2 | sets flags.radial_blur and returns blur[0] |
| 2026-12-01 | `001595F0` | `ScreenFx_SetEnabledB` -> `ScreenFx_EnableShift`, 0 -> 2 | sets flags.shift, the screen shift that follows the camera's motion (ScreenFx_DrawShift) |
| 2026-12-01 | `00159620` | `ScreenFx_GetParamsC` -> `ScreenFx_EnableMotionBlur2`, 0 -> 2 | sets flags.motion_blur2 and returns echo[1] |
| 2026-12-01 | `00159650` | `ScreenFx_GetParamsD` -> `ScreenFx_EnableMotionBlur`, 0 -> 2 | sets flags.motion_blur and returns echo[0] |
| 2026-12-01 | `001559C0` | `GsPkt_EndLayerEx` -> `GsPkt_PushLayer`, 0 -> 2 | pushes packet layer entry n on the layer stack and makes it current; it ends nothing (GsPkt_EndLayer pops) |
| 2026-12-01 | `001552A0` | `Gfx_WaitDraw` -> `Gfx_SendPacket`, 1 -> 2 | waits for the previous transfer, starts DMA channel 1 (VIF1) on the frame's packet chain and swaps the two packet buffers |
| 2026-12-01 | `00154B70` | `Gfx_KickFrame` -> `Gfx_BeginFramePacket`, 1 -> 2 | starts the frame's packet: copies the layer table in from scratchpad, opens layers, uploads the matrices and the VU1 constants, builds the frustum |
| 2026-12-01 | `00154B00` | `GsPkt_SetBaseTex` -> `GsPkt_UploadMatrices`, 0 -> 2 | adds a DMA ref of 16 quadwords with VIF UNPACK to VU1 address 0: the four matrices at the argument (game_main.c passes matrix blocks) |
| 2026-12-01 | `001541E0` | `Gfx_SetFogScale` -> `Gfx_SetCullFar`, 0 -> 2 | sets the far distance Gfx_SphereInFrustum culls beyond (game_main.c passes 20000) |
| 2026-12-01 | `0015CD30` | `Fog_BuildPlanes` -> `Light_BuildModelLights`, 0 -> 2 | fills an MdlLights: four light directions from yaw/pitch angles in degrees with their intensities, the colours and the ambient; nothing about fog |
| 2026-12-01 | `0015D300` | `Fog_UpdatePlanes` -> `Light_UpdateDefaultLights`, 0 -> 2 | fills default_lights, the MdlLights models fall back on, from the default angle, colour and ambient tables |
| 2026-12-01 | `0015B360` | `Light_UpdateModel` -> `Light_UpdateFog`, 0 -> 2 | blends the colour and fog range of the lights in view by their intensity into this buffer's fog registers (VU1 fog parameters and FOGCOL), smoothed |
| 2026-12-01 | `0015B6B0` | `Light_CopyColor` -> `Fog_RangeToParams`, 0 -> 2 | turns a fog range (near, far, the fade at each) into the VU1 fog parameters, as Light_UpdateFog does |
| 2026-12-01 | `0015D900` | `Glow_DrawList` -> `Glow_UploadList`, 0 -> 2 | adds a DMA ref per glow id that unpacks its registers of this buffer to VU1 address 0x3C + 2n, for the models' lighting; it draws nothing |
| 2026-12-01 | `0015DB60` | `Glow_Enable` -> `Glow_Release`, 0 -> 2 | marks the glow released and unused and puts its index back on the free list |
| 2026-12-01 | `00176440` | `Tex_FlushLayer` -> `Tex_QueueUpload`, 0 -> 2 | queues the texture for upload at the current packet layer (one entry per texture and layer, with the DMA tag the layer continues from); Tex_Bind calls it, Tex_UploadQueued sends the queue |
| 2026-12-01 | `001746A0` | `TexAnim_InitTables` -> `Gfx_InitGifTagTables`, 0 -> 2 | fills the GIFtag tables model_emit uses: per vertex count and PRIM bit combination (IIP, TME, FGE, ABE, AA1) the tags for triangle lists and strips; nothing about animated textures |
| 2026-12-01 | `0018A200` | `Menu_Update` -> `Menu_RunHandlers`, 1 -> 2 | reads the input (Menu_ReadInput), calls the current menu's update handler unless a modal dialog is open and the dialog's handler while one is, then advances the event (Menu_HandleEvent); Menu_Update calls it once per frame |
| 2026-12-01 | `00188F80` | `Menu_ResetTimers` -> `Menu_Update`, 0 -> 2 | the menus' per-frame step game_main calls each frame: sets the clock rate to 60, advances the UI clock by 60 / fps and runs Menu_RunHandlers; it resets nothing |
| 2026-12-01 | `0018A320` | `Menu_GetMode` -> `Menu_GetId`, 1 -> 2 | returns MenuEvent.menu, the menu id the handlers set to switch menus (Hud_IsWorldActive compares it with 0x12, the HUD) |
| 2026-12-01 | `0018A330` | `Menu_SetSubMode` -> `Menu_Request`, 0 -> 2 | stores a menu id in MenuEvent.request while the HUD (menu 0x12) is current; Hud_Update switches to that menu (the map sheet asks for 0x11, game_main for its requests) |
| 2026-12-01 | `0018A310` | `Menu_SetFlags` -> `Menu_ShowSwingLists`, 0 -> 2 | ORs bits into menu_swing_mask, which Menu_UpdateSwingLists reads and clears every frame: each bit swings one list of layout 0 in (angle to -0.01) instead of out (-2.89) |
| 2026-12-01 | `00189270` | `Menu_FreeRes` -> `Menu_FreeTitleRes`, 0 -> 2 | releases the textures and frees the texture files of layouts 2, 1 and 6, the three Menu_LoadTitleRes loads |
| 2026-12-01 | `0018A580` | `Menu_DrawSlider` -> `Menu_DrawDim`, 0 -> 2 | steps an alpha toward max while its flag is set and toward min otherwise, and draws a black full-screen sprite with that alpha |
| 2026-12-01 | `0018A650` | `Pause_Update` -> `Menu_UpdateExitFade`, 0 -> 2 | while one of three MenuEvent flags is set (b2 load the save: Save_ParseOptions, Save_ParseGameImage, Game_RequestLoadedGame; b0 and b1 Game_RequestExit 0 and 1) fades the screen to black by 4 a frame and carries the request out once the alpha passes 128; nothing pauses |
| 2026-12-01 | `0018A910` | `Menu_UpdateFades` -> `Menu_UpdateSwingLists`, 1 -> 2 | moves the four angles of menu_swing_angles toward -0.01 (bit set in menu_swing_mask) or -2.89 and draws each list of layout 0 that is not all the way out, turned by its angle (Menu_DrawSwingBottomRight, Menu_DrawSwingLeft, Menu_DrawSwingTopLeft and Menu_DrawSwingTopRight) |
| 2026-12-01 | `0018AAD0` | `Menu_WaitLoad` -> `Menu_ReadInput`, 0 -> 2 | fills MenuEvent.buttons from pad 0 (pressed and repeated) with the left stick as a d-pad repeating every 4 frames after 12; at event 0x1F it first waits for Ui_IsImageLoading and makes the requested menu current |
| 2026-12-01 | `00186E70` | `Menu_FadeListA` -> `Menu_DrawSwingList3`, 0 -> 2 | sets the angle of every element of layout 0's list 3 to its argument and draws it; nothing fades |
| 2026-12-01 | `00186F20` | `Menu_FadeListB` -> `Menu_DrawSwingList2`, 0 -> 2 | sets the angle of every element of layout 0's list 2 to its argument and draws it |
| 2026-12-01 | `00186FD0` | `Menu_FadeListC` -> `Menu_DrawSwingList1`, 0 -> 2 | sets the angle of every element of layout 0's list 1 to its argument and draws it |
| 2026-12-01 | `00187080` | `Menu_FadeListD` -> `Menu_DrawSwingList0`, 0 -> 2 | sets the angle of every element of layout 0's list 0 to its argument and draws it |
| 2026-12-01 | `00187B20` | `Menu_DrawBackground` -> `Text_DrawGlyphs`, 0 -> 2 | draws the glyphs Text_Render queued in text_glyphs (modes 1 and 2 add trailing or spread copies), then empties the queue; every text drawer calls it after its text, and it draws no background |
| 2026-12-01 | `00187680` | `Text_DrawCentered` -> `Text_DrawFixedPitch`, 1 -> 2 | draws a string with TextParam.fixed_pitch set and the given spacing; the alignment is the caller's, nothing is centred |
| 2026-12-01 | `001874F0` | `Text_DrawScaledH` -> `Text_DrawSpaced`, 1 -> 2 | draws a string with the given extra spacing per glyph (TextParam.spacing); the argument is the spacing, not a height |
| 2026-12-01 | `0018B150` | `MenuProc_Set` -> `MenuDialog_Init`, 1 -> 2 | fills a MenuDialog: message, prompt, the on_ready and on_draw callbacks and the text scale; alpha and offset 0 |
| 2026-12-01 | `0018B320` | `MenuProc_Run` -> `MenuDialog_Open`, 1 -> 2 | copies a MenuDialog into menu_dialog, the dialog the menus run while MenuEvent.dialog is set |
| 2026-12-01 | `0018B2E0` | `MenuProc_CheckReady` -> `MenuDialog_Update`, 0 -> 2 | the dialog's update handler (slot 0 of the update table): calls on_ready once the dialog's alpha passes 0x74 |
| 2026-12-01 | `0018B180` | `MenuProc_DrawList` -> `MenuDialog_Draw`, 0 -> 2 | the dialog's draw handler (slot 0 of the draw table): fades the dialog in, or out while MenuEvent.dialog is 2 (then clears dialog and modal), draws layout 0's list 10 with MenuDialog_DrawSprite and calls on_draw |
| 2026-12-01 | `0018B380` | `MenuProc_DrawConfirm` -> `MenuDialog_DrawSprite`, 0 -> 2 | the dialog's sprite proc: sprites below 500 with the dialog's alpha; 500 the message, 501 to 503 the button lines (Msg_GetText 100 to 0x68) chosen by MenuDialog.prompt |
| 2026-12-01 | `0018B110` | `Msg_GetAlpha` -> `MenuDialog_GetAlpha`, 0 -> 2 | returns menu_dialog.alpha, 0 below 0x40; the dialogs' on_draw callbacks draw their text with it |
| 2026-12-01 | `0019F050` | `Notify_DrawItemGet` -> `ShopDialog_DrawRepair`, 0 -> 2 | Shop_ConfirmRepair's on_draw: message 0x92, the item and the repair cost (repair_cost / 5 per missing point of durability, doubled at 0) |
| 2026-12-01 | `0019F310` | `Notify_DrawItemName` -> `ShopDialog_DrawHeal`, 0 -> 2 | Shop_ConfirmHeal's on_draw: message 0x91 and the item given at the heal point |
| 2026-12-01 | `0019F410` | `Notify_DrawItemCount` -> `ShopDialog_DrawWithdraw`, 0 -> 2 | Shop_WithdrawQuantity's on_draw: the count deposited, the count held and the count chosen |
| 2026-12-01 | `0019F690` | `Notify_DrawItemCountB` -> `ShopDialog_DrawDeposit`, 0 -> 2 | Shop_DepositQuantity's on_draw: the count held and the count chosen |
| 2026-12-01 | `0019F890` | `Notify_DrawGold` -> `ShopDialog_DrawSell`, 0 -> 2 | Shop_ConfirmSell's on_draw: the item and its sell price (5 in state 2, 1 when broken) |
| 2026-12-01 | `0019FA00` | `Notify_DrawItemGold` -> `ShopDialog_DrawBuy`, 0 -> 2 | Shop_BuyQuantity's on_draw: the stock, the count held, the count chosen and count * price |
| 2026-12-01 | `0019EF60` | `Notify_DrawBackground` -> `ShopDialog_DrawBackground`, 0 -> 2 | draws the shop's notice background with ShopScreen.alpha and starts closing the dialog when the screen asks (flags b2) |
| 2026-12-01 | `00181420` | `Ui_BeginSprites` -> `Ui_FlushSprites`, 1 -> 2 | sends the queued sprites (ui_sprite_count, 9 quadwords each) as one GIF packet and empties the queue; Ui_DrawSprite calls it when the texture changes or 16 are queued |
| 2026-12-01 | `00180110` | `Movie_Stop` -> `Title_GetCardKinds`, 0 -> 2 | returns SaveSys_GetCurCardKind of port 0 and of port 1 coded in two nibbles (kind 0: 3, kind 2: 1, kind 1: 0); the title's card check reads it; nothing about movies |
| 2026-12-01 | `001801F0` | `Movie_Update` -> `Title_ScanCard`, 0 -> 2 | scans the card in the given port (SaveSys_SetPort, SaveSys_StartScan) and returns 1 (no save files), 2 (save files), +4 when system file 3 is there, 0 while busy; the title's card check calls it per port |
| 2026-12-01 | `001803B0` | `Ui_SetOffsetA` -> `UiProc_SetRedTable`, 0 -> 2 | stores the table UiProc_DrawText looks entries up in to draw their text red (0x80404080); the shop clears it |
| 2026-12-01 | `001803C0` | `Ui_SetOffsetB` -> `UiProc_SetBadgeTable`, 0 -> 2 | stores the table UiProc_DrawText looks entries up in to draw sprite group 24 over them; the shop passes its table |
| 2026-12-01 | `001803D0` | `Ui_SetOffset` -> `UiProc_SetMarkedKeys`, 0 -> 2 | stores the two keys UiProc_DrawText marks with sprite group 19 (the shop the equipped item, the databook the current area) |
| 2026-12-01 | `001805D0` | `Ui_DrawCursor` -> `Ui_DrawScrollBar`, 1 -> 2 | draws the three sprites of layout 0's group 13 as a scroll bar thumb in the track rectangle, placed by row between first and last |
| 2026-12-01 | `0017F0D0` | `Ui_DrawItemIcon` -> `Ui_DrawScrollFrame`, 0 -> 2 | draws layout 5's list 4 sliding in by 80 px (with UiProc_DrawIcon's swinging arrows) and its scroll bar; the option pages call it; no item icon |
| 2026-12-01 | `0017EDC0` | `Ui_DrawItemIconEx` -> `Ui_DrawScrollFrameEx`, 0 -> 2 | the same frame at y 166 with its own slide and track, the arrows shown on the caller's flag (the save menu's slot list) |
| 2026-12-01 | `00183090` | `Ui_DrawCursorB` -> `Ui_DrawScrollBarB`, 0 -> 2 | the float copy of Ui_DrawScrollBar that Menu_DrawFrame uses |
| 2026-12-01 | `001832D0` | `Ui_DrawElemAt` -> `Ui_DrawItemImageSmall`, 0 -> 2 | draws small item image slot i (item_image_small_sprites, loaded by Ui_LoadItemImageSmall), fading it in through ui_elem_colors |
| 2026-12-01 | `00183650` | `Ui_DrawWindow` -> `Ui_DrawImage`, 0 -> 2 | draws the large image (ui_image_sprite: the map sheet, area, creature or item image of the Ui_Load* functions), fading it in |
| 2026-12-01 | `00184040` | `Menu_DrawRingA` -> `Menu_DrawItemStatsRing`, 0 -> 2 | draws layout 2's list 5 turned by an angle about (735, 129) with MenuProc_DrawItemStats for the item given |
| 2026-12-01 | `00184960` | `Menu_DrawRingB` -> `Menu_DrawItemImageRing`, 0 -> 2 | draws layout 2's list 4 turned about (108, 72) with MenuProc_DrawItemImage (the small item images) |
| 2026-12-01 | `00184DF0` | `Menu_DrawRingC` -> `Menu_DrawSlotCursorRing`, 0 -> 2 | draws layout 2's list 4 turned about (108, 72) with MenuProc_DrawSlotCursor for the slot given |
| 2026-12-01 | `00185510` | `Menu_DrawRingD` -> `Menu_DrawHpMpRing`, 0 -> 2 | draws layout 0's list 6 turned about (-70, 276) with MenuProc_DrawHpMp |
| 2026-12-01 | `00185B40` | `Menu_DrawRingE` -> `Menu_DrawWeightRing`, 0 -> 2 | draws layout 0's list 8 turned about (-70, 276) with MenuProc_DrawWeight |
| 2026-12-01 | `00184CF0` | `MenuProc_DrawScrolled` -> `MenuProc_DrawItemImage`, 0 -> 2 | for sprites 500 and up draws small item image slot n - 500 (or n - 1500) with Ui_DrawItemImageSmall; nothing scrolls |
| 2026-12-01 | `00185030` | `MenuProc_DrawGauge` -> `MenuProc_DrawSlotCursor`, 0 -> 2 | draws the pulsing highlight (layout 0's group 15) over the element of the selected slot and keeps its position for the cursor; no gauge |
| 2026-12-01 | `00185B30` | `Menu_SetOffset` -> `Menu_SetHpMpDiff`, 0 -> 2 | stores the two values MenuProc_DrawHpMp shows after the HP and MP lines (+n, red when negative) |
| 2026-12-01 | `001848A0` | `Item_GetDurability` -> `Item_GetMaxDurability`, 0 -> 2 | returns ItemDefinition.max_durability of armour and weapons, 0 for bracelets and amulets (types 5 and 6) and consumables |
| 2026-12-01 | `001866B0` | `Menu_CalcStatBar` -> `Menu_PackStatValue`, 0 -> 2 | packs the value and the difference of stat ring element id (the eight stats, then the six damage values) into one word for MenuProc_DrawStatValue |
| 2026-12-01 | `00182EF0` | `Ui_DrawGauge` -> `Ui_DrawSideArrows`, 0 -> 2 | draws layout 0's group 16 sprite at (x0, y0) and mirrored at (x1, y1), swinging 6 px; the shop's quantity dialogs put it either side of the count |
| 2026-12-01 | `0019A790` | `Hud_IsHidden` -> `Hud_IsWorldActive`, 0 -> 1 | game_main draws and updates the world only while it returns nonzero (hud_draw_sbss_002021C0 set, or the HUD menu 0x12 current): the reverse of hidden |
| 2026-12-01 | `00182990` | `Ui_SetGlobalFlag` -> `Ui_SetPool`, 0 -> 2 | stores the menus' MemPool (Menu_LoadGameRes passes it) in ui_pool; it sets no flag |
| 2026-12-01 | `001BBCC0` | `Hud_DrawCompass` -> `Hud_DrawHitMarkers`, 0 -> 1 | draws the two hud_splats (Hud_AddSplatter starts them when an enemy is hit, combat.c) as quads of the player's textures about the screen centre, with a short full-screen flash in the first frames; there is no compass |
| 2026-12-01 | `001BC0E0` | `Hud_ResetMarkers` -> `Hud_UpdateHitMarkers`, 0 -> 2 | counts each marker's delay, then its life down, sinking it below drift_start; game_main calls it every frame; it resets nothing |
| 2026-12-01 | `001BC170` | `Hud_RandomizeMarker` -> `Hud_StartHitMarkers`, 0 -> 2 | starts both markers (life 60, staggered delay) at random offsets, scales and flips in the colour given |
| 2026-12-01 | `001BC320` | `Hud_AddMarker` -> `Hud_AddHitMarker`, 0 -> 1 | combat.c calls it at the position of a hit enemy (by a damage-based chance); starts the markers in colour hud_splatter_colors[kind] when the point is within 400 units and 40 degrees of the view and the player is not in water |
| 2026-12-01 | `0013E240` | `Enemy_Get60B` -> `Enemy_GetTargetKind`, 1 -> 2 | returns EnemyState.target_kind, the case Enemy_SelectTarget switches on (0 player, 1 partner, 2 nearest of types 0x33-0x35) |
| 2026-12-01 | `0013E250` | `Enemy_Set60B` -> `Enemy_SetTargetKind`, 1 -> 2 | stores EnemyState.target_kind (EnemyCmd_SetTargetKind) |
| 2026-12-01 | `0013E260` | `Enemy_Get609` -> `Enemy_GetHitMarker`, 1 -> 2 | returns EnemyState.splatter_kind, the kind Combat_ApplyDamage passes to Hud_AddSplatter |
| 2026-12-01 | `0013E270` | `Enemy_Get60A` -> `Enemy_GetLastAttackKind`, 1 -> 2 | returns EnemyState.last_attack_kind, which Combat_ApplyDamage stores and Combat_UpdateProjectile reads to pick the variant of hit effects 0x1F2/0x1F3 |
| 2026-12-01 | `0013E280` | `Enemy_Set60A` -> `Enemy_SetLastAttackKind`, 1 -> 2 | Combat_ApplyDamage stores the attack kind with it |
| 2026-12-01 | `0013E290` | `Enemy_Get608` -> `Enemy_GetFloorType`, 1 -> 2 | returns EnemyState.floor_type, the floor vertex type Actor_ProcessHitEvents stores and Actor_ResolveGround reads |
| 2026-12-01 | `0013E2A0` | `Enemy_Set608` -> `Enemy_SetFloorType`, 1 -> 2 | Actor_ProcessHitEvents stores the floor vertex's type (or -1) with it |
| 2026-12-01 | `0013E3F0` | `Enemy_SetPartValue` -> `Enemy_SetActionFlags`, 1 -> 2 | stores a motion set's action flags (EnemyState.action_flags[set]); no part is involved |
| 2026-12-01 | `0013E410` | `Enemy_GetSelPartValue` -> `Enemy_GetActionFlags`, 1 -> 2 | returns the action flags of the current motion set, the mask Combat_SpreadClass and Combat_ThresholdClass choose actions with |
| 2026-12-01 | `0013E430` | `Enemy_Set5D8` -> `Enemy_SetRevealTimer`, 1 -> 2 | stores EnemyState.reveal_timer, during which Enemy_UpdateFade keeps visibility at 1 |
| 2026-12-01 | `0013E440` | `Enemy_Get5CC` -> `Enemy_GetLookBlend`, 1 -> 2 | returns EnemyState.look_blend, the blend Actor_BuildLookMatrix applies |
| 2026-12-01 | `0013E450` | `Enemy_Set5C8` -> `Enemy_SetFadeInTime`, 1 -> 2 | stores the seconds Enemy_UpdateFadeIn ramps fade over |
| 2026-12-01 | `0013E460` | `Enemy_Get5C4` -> `Enemy_GetStatusPulse`, 1 -> 2 | returns EnemyState.status_pulse, the 0-2 phase Enemy_Draw tints a status effect by |
| 2026-12-01 | `0013E470` | `Enemy_Set5C0` -> `Enemy_SetFade`, 1 -> 2 | stores EnemyState.fade, one factor of Enemy_CalcAlpha |
| 2026-12-01 | `0013E480` | `Enemy_Set5B8` -> `Enemy_SetAlphaTarget`, 1 -> 2 | stores the alpha Enemy_UpdateAlpha eases EnemyState.alpha toward |
| 2026-12-01 | `0013E490` | `Enemy_Set5B4b6` -> `Enemy_SetForceVisible`, 1 -> 2 | stores EnemyState.force_visible, with which Enemy_UpdateFade fades in |
| 2026-12-01 | `0013E4B0` | `Enemy_Set5B4b5` -> `Enemy_SetAiStopsOnDeath`, 1 -> 2 | stores the flag with which Enemy_UpdateAI returns at once for a dead actor |
| 2026-12-01 | `0013E4D0` | `Enemy_Get5B4b5` -> `Enemy_GetAiStopsOnDeath`, 1 -> 2 | Enemy_UpdateAI returns at once for a dead actor while it is set |
| 2026-12-01 | `0013E4E0` | `Enemy_Get5B5b4w2` -> `Enemy_GetStatusTint`, 1 -> 2 | returns the index of the last status effect, which picks Enemy_Draw's tint colour |
| 2026-12-01 | `0013E5E0` | `Enemy_Get5B5mF` -> `Enemy_GetStatus`, 1 -> 2 | returns the status effect flags Enemy_AddStatusFlags sets (bit 0 poisons in Enemy_UpdateTimers) |
| 2026-12-01 | `0013E5F0` | `Enemy_Set5B4b4` -> `Enemy_SetIgnorePlayer`, 1 -> 2 | stores the flag with which Enemy_CanSensePlayer reports nothing |
| 2026-12-01 | `0013E610` | `Enemy_Get5B4b4` -> `Enemy_IsIgnoringPlayer`, 1 -> 2 | Enemy_CanSensePlayer clears its result while it is set |
| 2026-12-01 | `0013E620` | `Enemy_Set5B4b3` -> `Enemy_SetFadingIn`, 1 -> 2 | starts or stops Enemy_UpdateFadeIn's ramp |
| 2026-12-01 | `0013E640` | `Enemy_Set5B4b2` -> `Enemy_SetSightTick`, 1 -> 2 | Actors_UpdateAll sets it on the actor's frame of eight |
| 2026-12-01 | `0013E660` | `Enemy_Get5B4b2` -> `Enemy_IsSightTick`, 1 -> 2 | Enemy_CanSensePlayer casts its sight ray only while it is set |
| 2026-12-01 | `0013E670` | `Enemy_Set5B4b1` -> `Enemy_SetHitWall`, 1 -> 2 | Actor_ResolveWallCollision sets it when pushed out of a wall |
| 2026-12-01 | `0013E690` | `Enemy_Get5B4b1` -> `Enemy_HasHitWall`, 1 -> 2 | read (and cleared) by Combat_SpreadClass and Enemy_TurnTowardTarget after Actor_ResolveWallCollision set it |
| 2026-12-01 | `0013E6A0` | `Enemy_Set5B4b0` -> `Enemy_SetHitActor`, 1 -> 2 | Actor_ResolveActorCollision sets it on touching the player |
| 2026-12-01 | `0013E6C0` | `Enemy_Get5B4m1` -> `Enemy_HasHitActor`, 1 -> 2 | Combat_SpreadClass reads and clears what Actor_ResolveActorCollision set |
| 2026-12-01 | `0013E6D0` | `Enemy_Set5B3b7` -> `Enemy_SetBonusStats`, 1 -> 2 | stores the flag with which Enemy_ScaleStats adds ActorStats.bonus |
| 2026-12-01 | `0013E6F0` | `Enemy_Set5B6b1` -> `Enemy_SetNoReward`, 1 -> 2 | Enemy_Kill skips Player_AddBaseStats while it is set |
| 2026-12-01 | `0013E710` | `Enemy_Set5B3b6` -> `Enemy_SetNoDrops`, 1 -> 2 | Enemy_Kill skips Enemy_DropItems while it is set |
| 2026-12-01 | `0013E730` | `Enemy_Set5B2b6w2` -> `Enemy_SetAirState`, 1 -> 2 | stores EnemyState.air_state: 0 ground, 1 falling, 2 jumping, 3 flying |
| 2026-12-01 | `0013E750` | `Enemy_Get5B2b6w2` -> `Enemy_GetAirState`, 1 -> 2 | returns EnemyState.air_state (Enemy_UpdateMotion lands at 1 with on_ground, jumps at 2) |
| 2026-12-01 | `0013E760` | `Enemy_Set5B2b5` -> `Enemy_SetOnGround`, 1 -> 2 | Actor_ResolveGround sets and clears it |
| 2026-12-01 | `0013E780` | `Enemy_Get5B2b5` -> `Enemy_IsOnGround`, 1 -> 2 | Enemy_UpdateMotion lands a falling actor only while it is set |
| 2026-12-01 | `0013E790` | `Enemy_Set5B2b4` -> `Enemy_SetOneHitKill`, 1 -> 2 | stores the flag with which Combat_ApplyDamage takes all the HP |
| 2026-12-01 | `0013E7B0` | `Enemy_Get5B2b4` -> `Enemy_IsOneHitKill`, 1 -> 2 | Combat_ApplyDamage takes all the HP while it is set |
| 2026-12-01 | `0013E7C0` | `Enemy_Set5B3b3` -> `Enemy_SetRemovePending`, 1 -> 2 | Enemy_UpdateDeath marks the actor removed the frame after it is set |
| 2026-12-01 | `0013E7E0` | `Enemy_SetStateResetTimer` -> `Enemy_SetDying`, 1 -> 2 | sets EnemyState.dying and restarts fade at 1, which Enemy_UpdateDeath counts down to the removal |
| 2026-12-01 | `0013E820` | `Enemy_Get5B3b2` -> `Enemy_IsDying`, 1 -> 2 | returns EnemyState.dying (Enemy_SetDying) |
| 2026-12-01 | `0013E840` | `Enemy_Set5B2b2` -> `Enemy_SetAlwaysActive`, 1 -> 2 | Enemy_CheckOutOfRange never reports out of range while it is set |
| 2026-12-01 | `0013E860` | `Enemy_Set5B2b1` -> `Enemy_SetNoWallCollision`, 1 -> 2 | Actor_ResolveWallCollision skips the walls while it is set |
| 2026-12-01 | `0013E880` | `Enemy_Get5B2b1` -> `Enemy_GetNoWallCollision`, 1 -> 2 | Actor_ResolveWallCollision collides with walls only while it is clear |
| 2026-12-01 | `0013E890` | `Enemy_Set5B2b0` -> `Enemy_SetNoActorCollision`, 1 -> 2 | Actor_ResolveActorCollision ignores the actor while it is set; Enemy_UpdateMotion sets it when the death motion ends |
| 2026-12-01 | `0013E8B0` | `Enemy_Get5B2m1` -> `Enemy_GetNoActorCollision`, 1 -> 2 | Actor_ResolveActorCollision(B) skips actors that have it |
| 2026-12-01 | `0013E8C0` | `Enemy_Set5B1b7` -> `Enemy_SetNoObjectCollision`, 1 -> 2 | Actor_ResolveWallCollision and Actor_ResolveGround leave placed objects out while it is set |
| 2026-12-01 | `0013E8E0` | `Enemy_Get5B1b7` -> `Enemy_GetNoObjectCollision`, 1 -> 2 | the map ray's object flag (2) is added only while it is clear |
| 2026-12-01 | `0013E8F0` | `Enemy_Set5B1b6` -> `Enemy_SetImmovable`, 1 -> 2 | Actor_ResolveActorCollision does not push the actor while it is set |
| 2026-12-01 | `0013E910` | `Enemy_Get5B1b6` -> `Enemy_IsImmovable`, 1 -> 2 | Actor_ResolveActorCollision does nothing for an actor that has it |
| 2026-12-01 | `0013E920` | `Enemy_Set5B1b5` -> `Enemy_SetInMotion`, 1 -> 2 | every Enemy_TryStart*Motion sets it, Enemy_UpdateMotion clears it when the motion ends |
| 2026-12-01 | `0013E940` | `Enemy_Get5B1b5` -> `Enemy_IsInMotion`, 1 -> 2 | Enemy_StartIdleMotion and EnemyCmd_ChooseAttack do nothing while a motion runs |
| 2026-12-01 | `0013E950` | `Enemy_Set5B5b7` -> `Enemy_SetEndMotion`, 1 -> 2 | Enemy_UpdateMotion ends the motion at once while it is set |
| 2026-12-01 | `0013E970` | `Enemy_Get5B5b7` -> `Enemy_GetEndMotion`, 1 -> 2 | Enemy_UpdateMotion ends the motion at once while it is set |
| 2026-12-01 | `0013E980` | `Enemy_Set5B1b4IfUnlocked` -> `Enemy_SetUnk1Bit4IfIdle`, 0 -> 1 | stores EnemyState.unk_1_4 only while in_motion is clear; Enemy_UpdateMotion ends the motion while it is set unless alt_events |
| 2026-12-01 | `0013E9C0` | `Enemy_Get5B1b4` -> `Enemy_GetUnk1Bit4`, 1 -> 1 | returns EnemyState.unk_1_4 (meaning not shown beyond Enemy_UpdateMotion's test) |
| 2026-12-01 | `0013E9D0` | `Enemy_Set5B1b3IfUnlocked` -> `Enemy_SetUnk1Bit3IfIdle`, 1 -> 1 | stores EnemyState.unk_1_3 only while in_motion is clear; Enemy_UpdateMotion ends the motion while it is set |
| 2026-12-01 | `0013EA10` | `Enemy_Get5B1b3` -> `Enemy_GetUnk1Bit3`, 1 -> 1 | returns EnemyState.unk_1_3 (meaning not shown beyond Enemy_UpdateMotion's test) |
| 2026-12-01 | `0013EA20` | `Enemy_Set5B1b2` -> `Enemy_SetCameraFocus`, 1 -> 2 | Actors_UpdateAll points the camera at the actor that has it (EnemyCmd_SetCameraFocus) |
| 2026-12-01 | `0013EA40` | `Enemy_Get5B1b2` -> `Enemy_HasCameraFocus`, 1 -> 2 | Actors_UpdateAll points the camera at the first actor that has it and sets the game busy |
| 2026-12-01 | `0013EA50` | `Enemy_Set5B1b1` -> `Enemy_SetTalkable`, 1 -> 2 | stores the flag Event_CheckTrigger needs to start the talk event |
| 2026-12-01 | `0013EA70` | `Enemy_Get5B1b1` -> `Enemy_IsTalkable`, 1 -> 2 | Event_CheckTrigger starts EnemyScr_Talk for a faced actor only while it is set |
| 2026-12-01 | `0013EA80` | `Enemy_Set5B6b4` -> `Enemy_SetTargetingPlayer`, 1 -> 2 | Enemy_CanSensePlayer sets it, Enemy_SelectTarget clears it for the other target kinds |
| 2026-12-01 | `0013EAA0` | `Enemy_Get5B6b4` -> `Enemy_IsTargetingPlayer`, 1 -> 2 | EnemyCmd_ChooseAttack checks the line to the player only while it is set |
| 2026-12-01 | `0013EAB0` | `Enemy_Set5B6b3` -> `Enemy_SetFrameUnhittable`, 1 -> 2 | motion event 3 (param 0) sets it, Actor_UpdateCollision clears it every frame |
| 2026-12-01 | `0013EAD0` | `Enemy_Get5B6b3` -> `Enemy_IsFrameUnhittable`, 1 -> 2 | Combat_CanHit refuses the target while it is set |
| 2026-12-01 | `0013EAE0` | `Enemy_Set5B6b2` -> `Enemy_SetFrameInvulnerable`, 1 -> 2 | motion event 3 (param 1) sets it, Actor_UpdateCollision clears it every frame |
| 2026-12-01 | `0013EB00` | `Enemy_Get5B6b2` -> `Enemy_IsFrameInvulnerable`, 1 -> 2 | Combat_ApplyDamage returns 0 while it is set |
| 2026-12-01 | `0013EB10` | `Enemy_Set5B1b0` -> `Enemy_SetInvulnerable`, 1 -> 2 | stores the flag with which Combat_ApplyDamage returns 0 (EnemyCmd_SetInvulnerable) |
| 2026-12-01 | `0013EB30` | `Enemy_Get5B1m1` -> `Enemy_IsInvulnerable`, 1 -> 2 | Combat_ApplyDamage returns 0 while it is set |
| 2026-12-01 | `0013EB40` | `Enemy_Set5B0b7` -> `Enemy_SetUnk0Bit7`, 1 -> 1 | stores EnemyState.alt_events (it switches the move command event and the end-of-motion event) |
| 2026-12-01 | `0013EB60` | `Enemy_Get5B0b7` -> `Enemy_GetUnk0Bit7`, 1 -> 1 | returns EnemyState.alt_events |
| 2026-12-01 | `0013EB70` | `Enemy_Set5B0b6` -> `Enemy_SetAttackActive`, 1 -> 2 | the attack motion event sets it at the start, Combat_ProcessHit clears it when the attack lands |
| 2026-12-01 | `0013EB90` | `Enemy_Get5B0b6` -> `Enemy_GetAttackActive`, 1 -> 2 | Combat_UpdateAttack sets it when an attack event starts and checks the attack's hits (Combat_CheckAttackHits) only while it is 1; Combat_ProcessHit clears it |
| 2026-12-01 | `0013EBF0` | `Enemy_Set5B0b2` -> `Enemy_SetUnk0Bit2`, 1 -> 1 | stores EnemyState.unk_0_2, which Enemy_SelectMotion ors into the idle slot |
| 2026-12-01 | `0013EC10` | `Enemy_Set5B0b1` -> `Enemy_SetUnk0Bit1`, 1 -> 1 | stores EnemyState.unk_0_1, which picks between two slot pairs in Enemy_SelectMotion's kind 3 |
| 2026-12-01 | `0013EC30` | `Enemy_Set5B0b0` -> `Enemy_SetMotionSet`, 1 -> 2 | stores EnemyState.motion_set, the set of 32 motions every Enemy_SelectMotion id is built from |
| 2026-12-01 | `0013EC50` | `Enemy_Get5B0m1` -> `Enemy_GetMotionSet`, 1 -> 2 | returns EnemyState.motion_set |
| 2026-12-01 | `0013EE90` | `Enemy_Set5A1b5` -> `Enemy_SetUnk5A1Bit5`, 1 -> 1 | stores Actor.busy, one of the three flags Enemy_IsBusy ors |
| 2026-12-01 | `0013EEB0` | `Enemy_SetDeadFlag` -> `Enemy_SetLookBlendRising`, 0 -> 2 | stores ActorBody.look_blend_rising (not dead, which is bit 0), the flag Enemy_UpdateLookBlend raises the look blend with |
| 2026-12-01 | `0013EF00` | `Enemy_Get6B9` -> `Enemy_GetHitsLanded`, 1 -> 2 | returns the count EnemyScr_HitLanded raises when the actor's attack lands |
| 2026-12-01 | `0013EF10` | `Enemy_IncCounter6B9` -> `Enemy_CountHitLanded`, 1 -> 2 | raises EnemyState.hits_landed up to 0x80 (EnemyScr_HitLanded, after Combat_ProcessHit landed) |
| 2026-12-01 | `0013EF40` | `Enemy_Get6B8` -> `Enemy_GetHitsTaken`, 1 -> 2 | returns the count EnemyScr_OnHit raises |
| 2026-12-01 | `0013EF50` | `Enemy_IncCounter6B8` -> `Enemy_CountHitTaken`, 1 -> 2 | raises EnemyState.hits_taken up to 0x80 (EnemyScr_OnHit) |
| 2026-12-01 | `0013F8B0` | `Enemy_Get5B6b5` -> `Enemy_IsOutOfRange`, 1 -> 2 | returns Enemy_CheckOutOfRange's result, with which Actors_UpdateAll skips the actor |
| 2026-12-01 | `0013F8C0` | `Enemy_Set5B6b5` -> `Enemy_SetOutOfRange`, 1 -> 2 | Actors_UpdateAll stores Enemy_CheckOutOfRange's result with it |
| 2026-12-01 | `0013F8E0` | `Enemy_CheckReachable` -> `Enemy_CheckOutOfRange`, 0 -> 2 | returns 1 when the actor is beyond the area's height range from the player or outside a circle ahead of the player, never while dead, airborne, just spawned or always_active |
| 2026-12-01 | `0013FC00` | `Enemy_Get81` -> `Enemy_GetColliderCount`, 1 -> 2 | returns Actor.collider_count, the count Enemy_GetCollider checks and the collision loops run to |
| 2026-12-01 | `0013FF90` | `Enemy_Ptr700` -> `Enemy_GetCameraTargetPtr`, 1 -> 2 | returns EnemyState.camera_target, the point Actors_UpdateAll gives Camera_SetLookAt |
| 2026-12-01 | `0013FFA0` | `Enemy_Ptr6F0` -> `Enemy_GetBodyPosPtr`, 1 -> 2 | returns EnemyState.body_pos, the kind 2 part's bone position (Actor_UpdateBones) that effects aim at |
| 2026-12-01 | `0013FFB0` | `Enemy_Ptr6E0` -> `Enemy_GetHeadPosPtr`, 1 -> 2 | returns EnemyState.head_pos, the kind 5 part's bone position (Actor_UpdateBones, which builds its look matrix) |
| 2026-12-01 | `00140300` | `Enemy_CopyVec690` -> `Enemy_CopyTargetRot`, 1 -> 2 | copies EnemyState.target_rot, which Enemy_SelectTarget and Enemy_CanSensePlayer store |
| 2026-12-01 | `00140310` | `Enemy_CopyVec680` -> `Enemy_CopyTargetPos`, 1 -> 2 | copies EnemyState.target_pos, which Enemy_SelectTarget and Enemy_CanSensePlayer store |
| 2026-12-01 | `00140320` | `Enemy_PtrVec670` -> `Enemy_GetHomeRotPtr`, 1 -> 2 | returns EnemyState.home_rot, the spawn rotation Enemy_UpdateAI returns an unseen actor to |
| 2026-12-01 | `00140330` | `Enemy_CopyVec670` -> `Enemy_CopyHomeRot`, 1 -> 2 | copies EnemyState.home_rot |
| 2026-12-01 | `00140340` | `Enemy_PtrVec660` -> `Enemy_GetHomePosPtr`, 1 -> 2 | returns EnemyState.home_pos, the spawn position Enemy_UpdateAI returns an unseen actor to and the default move goal (kind 8) |
| 2026-12-01 | `00140350` | `Enemy_CopyVec660` -> `Enemy_CopyHomePos`, 1 -> 2 | copies EnemyState.home_pos |
| 2026-12-01 | `0013D1C0` | `Enemy_Clear5B7b7` -> `Enemy_ClearFlash`, 1 -> 2 | clears EnemyState.flash after Enemy_Draw tinted the lights with it |
| 2026-12-01 | `0013D1E0` | `Enemy_Get5B7b7` -> `Enemy_IsFlashing`, 1 -> 2 | Enemy_Draw tints the lights with a pulsing colour while it is set |
| 2026-12-01 | `0013D680` | `Enemy_SetGlobalFlagF1C` -> `Enemy_SetCameraFocused`, 0 -> 2 | Actors_UpdateAll sets it while an actor has the camera and clears it (with Game_SetBusy(0)) after |
| 2026-12-01 | `0013D690` | `Enemy_GetGlobalFlagF1C` -> `Enemy_IsCameraFocused`, 0 -> 2 | Actors_UpdateAll releases the busy state only while it is set |
| 2026-12-01 | `0013D6C0` | `Enemy_CalcSpeedScale` -> `Enemy_CalcAlpha`, 0 -> 2 | Enemy_Draw scales the light alpha by its result and depth-sorts below 1: alpha * fade, times visibility when game_settings.enemy_visibility |
| 2026-12-01 | `0013DA20` | `Enemy_UpdateBlend5CC` -> `Enemy_UpdateLookBlend`, 0 -> 2 | moves EnemyState.look_blend toward 1 while look_blend_rising is set, toward 0 otherwise |
| 2026-12-01 | `0013DA90` | `Enemy_UpdateLerp` -> `Enemy_UpdateAlpha`, 0 -> 2 | eases EnemyState.alpha toward alpha_target at 2 per second |
| 2026-12-01 | `0013DB10` | `Enemy_UpdateTimer5C0` -> `Enemy_UpdateFadeIn`, 0 -> 2 | ramps EnemyState.fade to 1 over fade_in_time while fading_in, then clears it |
| 2026-12-01 | `0013DD40` | `Enemy_GetParam298` -> `Enemy_GetRevealTime`, 1 -> 1 | returns ActorMoveParams.reveal_time, which EnemyScr_OnHit stores as the reveal timer after a hit |
| 2026-12-01 | `0013C0D0` | `Enemy_AttachEffect` -> `Enemy_PlayMotion`, 1 -> 2 | starts a motion of the actor (Mdl_StartMotion with the motion table's id, speed and blend) or, for ids from 1000, a part's own motion; attaches no effect |
| 2026-12-01 | `0013F760` | `Enemy_UpdateParamFlags` -> `Enemy_RecordDefeat`, 0 -> 1 | bumps the map state counter of the actor's area and spawn (MapState_IncCounter) and, when asked, the area's kill count (MapState_AddKill) |
| 2026-12-01 | `0013E080` | `Enemy_GetParamByte6` -> `Enemy_GetHpVariance`, 1 -> 1 | Enemy_InitState takes up to this percent of the max HP off at random |
| 2026-12-01 | `0013EC60` | `Enemy_GetPartFlagU` -> `Enemy_PartSwitchesMotionSet`, 0 -> 2 | returns ActorPartDef.switches_motion_set; Combat_ApplyDamage sets motion set 1 when it is set |
| 2026-12-01 | `001438A0` | `EnemyCmd_Set5B5b7` -> `EnemyCmd_EndMotion`, 1 -> 2 | script command: sets end_motion, which ends the current motion |
| 2026-12-01 | `001438B0` | `EnemyCmd_GetFlag` -> `EnemyCmd_TestItemBit`, 0 -> 2 | script command: Save_TestItemBit of its argument |
| 2026-12-01 | `001438F0` | `EnemyCmd_GetGlobal` -> `EnemyCmd_IsNewGamePlus`, 0 -> 2 | script command: Save_GetNewGamePlus |
| 2026-12-01 | `00143920` | `EnemyCmd_Set5B4b6` -> `EnemyCmd_SetForceVisible`, 1 -> 2 | script command: Enemy_SetForceVisible |
| 2026-12-01 | `00143930` | `EnemyCmd_Set5B4b5` -> `EnemyCmd_SetAiStopsOnDeath`, 1 -> 2 | script command: Enemy_SetAiStopsOnDeath |
| 2026-12-01 | `00143940` | `EnemyCmd_Set5B8` -> `EnemyCmd_SetAlphaTarget`, 1 -> 2 | script command: Enemy_SetAlphaTarget |
| 2026-12-01 | `00143950` | `EnemyCmd_Set60B` -> `EnemyCmd_SetTargetKind`, 1 -> 2 | script command: Enemy_SetTargetKind |
| 2026-12-01 | `00143960` | `EnemyCmd_GetRelativePos` -> `EnemyCmd_SetCameraTarget`, 0 -> 2 | script command: sets camera_target (head position, home plus an offset, or position plus a local offset); returns nothing |
| 2026-12-01 | `00143B20` | `EnemyCmd_Get608` -> `EnemyCmd_GetFloorType`, 1 -> 2 | script command: Enemy_GetFloorType |
| 2026-12-01 | `00143B60` | `EnemyCmd_GetPlayerValue` -> `EnemyCmd_IsPlayerRunning`, 0 -> 2 | script command: Player_IsRunning |
| 2026-12-01 | `00143BB0` | `EnemyCmd_Set5A1b5` -> `EnemyCmd_SetUnk5A1Bit5`, 1 -> 1 | script command: Enemy_SetBusy |
| 2026-12-01 | `00143BC0` | `EnemyCmd_Set5B4b4` -> `EnemyCmd_SetIgnorePlayer`, 1 -> 2 | script command: Enemy_SetIgnorePlayer |
| 2026-12-01 | `00143BD0` | `EnemyCmd_StartTimer` -> `EnemyCmd_StartFadeIn`, 0 -> 2 | script command: restarts fade at 0 and ramps it in over the given seconds |
| 2026-12-01 | `00143D10` | `EnemyCmd_SetPartValue` -> `EnemyCmd_SetActionFlags`, 1 -> 2 | script command: packs six values into a motion set's action flags (Enemy_SetActionFlags) |
| 2026-12-01 | `00143D60` | `EnemyCmd_GetVec660` -> `EnemyCmd_GetHomePos`, 0 -> 2 | script command: returns home_pos |
| 2026-12-01 | `00143E00` | `EnemyCmd_LoadPart` -> `EnemyCmd_HidePart`, 1 -> 2 | script command: Enemy_HidePartWrap; loads nothing |
| 2026-12-01 | `00143E20` | `EnemyCmd_FindTargetInCone` -> `Enemy_PlaceOtherInFront`, 0 -> 1 | moves the enemy of the given spawn id in the area to a point ahead of the actor (stopped short of the map) and turns it to the actor's yaw plus an angle; not a script command |
| 2026-12-01 | `001441B0` | `EnemyCmd_GetTargetPos` -> `EnemyCmd_Reposition`, 0 -> 2 | script command: kind 0 places another enemy ahead (Enemy_PlaceOtherInFront), 1 moves the actor, 2 moves home_pos by an offset |
| 2026-12-01 | `00144370` | `EnemyCmd_SetHiddenFlags` -> `EnemyCmd_DisableRewards`, 0 -> 2 | script command: sets no_drops and no_reward, which make Enemy_Kill skip the drops and the stat gain |
| 2026-12-01 | `001443E0` | `EnemyCmd_Set5B2b6w2` -> `EnemyCmd_SetAirState`, 1 -> 2 | script command: Enemy_SetAirState |
| 2026-12-01 | `001443F0` | `EnemyCmd_Set5B2b2` -> `EnemyCmd_SetAlwaysActive`, 1 -> 2 | script command: Enemy_SetAlwaysActive |
| 2026-12-01 | `00144400` | `EnemyCmd_Set5B2b1` -> `EnemyCmd_SetNoWallCollision`, 1 -> 2 | script command: Enemy_SetNoWallCollision |
| 2026-12-01 | `00144410` | `EnemyCmd_Set5B0b2` -> `EnemyCmd_SetUnk0Bit2`, 1 -> 1 | script command: Enemy_SetUnk0Bit2 |
| 2026-12-01 | `001444E0` | `EnemyCmd_Set5B1b4` -> `EnemyCmd_SetUnk1Bit4`, 1 -> 1 | script command: Enemy_SetUnk1Bit4IfIdle(1) |
| 2026-12-01 | `00144960` | `EnemyCmd_Set5B2b4` -> `EnemyCmd_SetOneHitKill`, 1 -> 2 | script command: Enemy_SetOneHitKill(1) |
| 2026-12-01 | `00144D50` | `EnemyCmd_ResetState` -> `EnemyCmd_StartDying`, 1 -> 2 | script command: Enemy_SetDying(1), the fade-out that ends in the removal |
| 2026-12-01 | `00144D60` | `EnemyCmd_Set5B3b3` -> `EnemyCmd_Remove`, 1 -> 2 | script command: Enemy_SetRemovePending(1) |
| 2026-12-01 | `00144D70` | `EnemyCmd_Set5B2b0` -> `EnemyCmd_SetNoActorCollision`, 1 -> 2 | script command: Enemy_SetNoActorCollision |
| 2026-12-01 | `00144DF0` | `EnemyCmd_Set5B1b7` -> `EnemyCmd_SetNoObjectCollision`, 1 -> 2 | script command: Enemy_SetNoObjectCollision |
| 2026-12-01 | `00144E00` | `EnemyCmd_Set5B1b6` -> `EnemyCmd_SetImmovable`, 1 -> 2 | script command: Enemy_SetImmovable |
| 2026-12-01 | `00144E30` | `EnemyCmd_Set5B0b0` -> `EnemyCmd_SetMotionSet`, 1 -> 2 | script command: Enemy_SetMotionSet |
| 2026-12-01 | `00144EE0` | `EnemyCmd_Set5B1b5` -> `EnemyCmd_SetInMotion`, 1 -> 2 | script command: Enemy_SetInMotion(1) |
| 2026-12-01 | `00144EF0` | `EnemyCmd_Set5B1b3` -> `EnemyCmd_SetUnk1Bit3`, 1 -> 1 | script command: Enemy_SetUnk1Bit3IfIdle(1) |
| 2026-12-01 | `00144F00` | `EnemyCmd_Set5B1b2Notify` -> `EnemyCmd_SetCameraFocus`, 0 -> 2 | script command: Enemy_SetCameraFocus, closing the message window when the focus starts |
| 2026-12-01 | `00144F60` | `EnemyCmd_GetParamIdx` -> `EnemyCmd_GetAreaSpawnId`, 1 -> 2 | script command: Enemy_GetAreaSpawnId |
| 2026-12-01 | `00144FA0` | `EnemyCmd_Set5B1b1` -> `EnemyCmd_SetTalkable`, 1 -> 2 | script command: Enemy_SetTalkable |
| 2026-12-01 | `00144FB0` | `EnemyCmd_UpdateParamFlags` -> `EnemyCmd_RecordDefeat`, 1 -> 1 | script command: Enemy_RecordDefeat |
| 2026-12-01 | `00145060` | `EnemyCmd_Set5B1b0` -> `EnemyCmd_SetInvulnerable`, 1 -> 2 | script command: Enemy_SetInvulnerable |
| 2026-12-01 | `001450D0` | `EnemyCmd_SetDead` -> `EnemyCmd_SetLookBlendRising`, 1 -> 2 | script command: Enemy_SetLookBlendRising (ActorBody bit 1, not the dead bit) |
| 2026-12-01 | `001450E0` | `EnemyCmd_Set5B0b7` -> `EnemyCmd_SetUnk0Bit7`, 1 -> 1 | script command: Enemy_SetAltEvents |
| 2026-12-01 | `00145180` | `EnemyCmd_Set5B0b1` -> `EnemyCmd_SetUnk0Bit1`, 1 -> 1 | script command: Enemy_SetUnk0Bit1 |
| 2026-12-01 | `001451A0` | `EnemyCmd_Get5B0b0` -> `EnemyCmd_GetMotionSet`, 1 -> 2 | script command: Enemy_GetMotionSet |
| 2026-12-01 | `001451E0` | `EnemyCmd_AddPartValue` -> `EnemyCmd_SetMovement`, 0 -> 2 | script command: stores move_kind, turn_speed and move_interval and can restart the move timer; touches no part |
| 2026-12-01 | `001452C0` | `EnemyCmd_Set609` -> `EnemyCmd_SetHitMarker`, 1 -> 2 | script command: stores splatter_kind, Hud_AddSplatter's kind |
| 2026-12-01 | `00145410` | `EnemyCmd_GetModelPos` -> `EnemyCmd_GetAreaOffset`, 0 -> 2 | script command: returns Enemy_GetAreaOffset (or zero) |
| 2026-12-01 | `0013FCC0` | `Enemy_IsOnScreen` -> `Enemy_IsInHomeArea`, 0 -> 2 | returns 1 while the actor is within its spawn's width and height of home_pos (horizontally and vertically) and stores the larger ratio; nothing about the screen |
| 2026-12-01 | `0013FEB0` | `Enemy_GetScreenSize` -> `Enemy_GetHomeAreaSize`, 0 -> 2 | returns the spawn's width and height (4000 by default), the box Enemy_IsInHomeArea tests |
| 2026-12-01 | `0013FCB0` | `Enemy_Get6BC` -> `Enemy_GetHomeExtent`, 1 -> 2 | returns EnemyState.home_extent, the larger distance-to-size ratio Enemy_IsInHomeArea stores |
| 2026-12-01 | `0013ECA0` | `Enemy_GetMotionFrame` -> `Enemy_GetSpawnGroup`, 0 -> 1 | returns the spawn record's spawn_group, the key EnemyScr_BroadcastMessage selects receivers by; no motion frame |
| 2026-12-01 | `00143C30` | `EnemyCmd_GetMotionFrame` -> `EnemyCmd_GetSpawnGroup`, 1 -> 1 | script command: Enemy_GetSpawnGroup |
| 2026-12-01 | `00140F90` | `EnemyScr_BroadcastMotionEvent` -> `EnemyScr_SendMessage`, 0 -> 2 | sends event 0x2019 with the sender's spawn id and a value to the one enemy of the area with the given spawn id |
| 2026-12-01 | `001410C0` | `EnemyScr_BroadcastFrameEvent` -> `EnemyScr_BroadcastMessage`, 0 -> 2 | sends event 0x2019 with the sender's spawn id and a value to every enemy of the area in the given spawn group |
| 2026-12-01 | `001442F0` | `EnemyCmd_BroadcastMotion` -> `EnemyCmd_SendMessage`, 1 -> 2 | script command: EnemyScr_SendMessage from the actor's area and spawn id |
| 2026-12-01 | `00144D80` | `EnemyCmd_BroadcastFrame` -> `EnemyCmd_BroadcastMessage`, 1 -> 2 | script command: EnemyScr_BroadcastMessage from the actor's area and spawn id |
| 2026-12-01 | `0013DCC0` | `Enemy_GetPartFlag` -> `Enemy_GetDamagePart`, 0 -> 2 | returns the part with HP that owns the part's bone (Actor.bone_hp_parts), the part Combat_ApplyDamage and Enemy_InitPart damage or restore |
| 2026-12-01 | `001A8510` | `Enemy_InitPartState` -> `Enemy_ReattachPart`, 1 -> 2 | clears the detached flag of the part's bone in both frame buffers and removes the part from Actor.detached_parts |
| 2026-12-01 | `001A51E0` | `EnemyMgr_ReleaseData` -> `EnemyMgr_RequestData`, 0 -> 2 | finds or claims the data table entry for the actor's id and marks the actor awaiting_data; releases nothing (EnemyData_Alloc) |
| 2026-12-01 | `001A5070` | `EnemyMgr_FreeSlot` -> `EnemyMgr_ReleaseData`, 0 -> 2 | drops the actor's reference to its data table entry and frees the entry (and a load in progress) at zero |
| 2026-12-01 | `001A6950` | `Enemies_ResetFlags` -> `Enemies_RebindData`, 0 -> 2 | recomputes every spawned actor's def, motion and part-def pointers from the offsets into its model file, and its body and part pointers; resets no flag |
| 2026-12-01 | `001A6FF0` | `Enemy_SetPartModel` -> `Enemy_SetSpawn`, 0 -> 2 | stores the area, the spawn index and the spawn's light index override (Map_UpdateArea calls it per spawn); no model |
| 2026-12-01 | `001A58A0` | `Actor_ClosestOnSegment` -> `Actor_SegmentToRay`, 0 -> 2 | turns two points into a ray: the start with w = radius, and the unit direction with w = the length (Combat_UpdateAttack feeds it to Actor_TransformRay) |
| 2026-12-01 | `001A5530` | `ActorList_AllocSlot` -> `ActorList_NextAllocated`, 0 -> 2 | continues the actor_list_cursor walk over handles whose actor is spawned or awaiting data; allocates nothing |
| 2026-12-01 | `001A55E0` | `ActorList_FindFree` -> `ActorList_FirstAllocated`, 0 -> 2 | starts the actor_list_cursor walk at 0 and returns the first handle whose actor is spawned or awaiting data; nothing free is found |
| 2026-12-01 | `001A5660` | `ActorList_NextTargetable` -> `ActorList_NextActive`, 0 -> 2 | continues the actor_list_cursor walk over spawned, active actors |
| 2026-12-01 | `001A5710` | `ActorList_NextB` -> `ActorList_FirstActive`, 0 -> 2 | starts the actor_list_cursor walk at 0 and returns the first spawned, active actor |
| 2026-12-01 | `001A5430` | `ActorList_GetCount` -> `ActorList_GetCurrent`, 1 -> 2 | returns ActorList.current, the actor Actors_UpdateAll is updating (motion event 3 reads it); no count |
| 2026-12-01 | `001A5440` | `ActorList_SetCount` -> `ActorList_SetCurrent`, 1 -> 2 | stores ActorList.current and returns the previous one |
| 2026-12-01 | `0013E090` | `Enemy_PlayModelAnim` -> `Enemy_GetMotionLength`, 0 -> 2 | returns Mdl_GetMotionLength of the motion (through f0, no return statement); Enemy_UpdateMotion clamps the frame to it; plays nothing |
| 2026-12-01 | `0013E0C0` | `Enemy_GetPartAngle` -> `Enemy_GetPartMotionBase`, 1 -> 2 | returns the part def's motion_base (0x40 for none or -1), which Enemy_TryStartAttackMotion and Enemy_TryStartReactMotion add the motion set to as a motion id; no angle |
| 2026-12-01 | `001402A0` | `Enemy_GetDistSqToPlayer` -> `Enemy_GetDistToPlayer`, 1 -> 2 | returns sqrtf of the squared distance to the player |
| 2026-12-01 | `00192F70` | `LoadMenu_ConfirmLoad` -> `SaveMenu_ConfirmSave`, 0 -> 2 | the handler of the save menu's "overwrite this data?" / "save this data?" dialog (help.txm 114 / 115): OK opens 110 "saving" with SaveMenu_WriteSlot and resets the step, cancel closes the dialog; it loads nothing |
| 2026-12-01 | `00191CB0` | `LoadMenu_DrawList` -> `SaveMenu_DrawSlotList`, 0 -> 2 | the draw handler of menu 12, the save menu's slot list: scrolls the seven slots' rows (SaveMenu_LerpSlotRow) and draws each with SaveMenu_DrawSlotText |
| 2026-12-01 | `00192110` | `LoadMenu_DrawSlotInfo` -> `SaveMenu_DrawSlotText`, 2 -> 2 | the save slot list's element callback: draws a slot's "SAVEDATA%d", HP, MP, LOCATION and TIME texts from card_options' PlayerSummary (kinds 2002-2007), "EMPTY" or help.txm 105 "corrupt file" |
| 2026-12-01 | `00192580` | `LoadMenu_LerpLayout` -> `SaveMenu_LerpSlotRow`, 0 -> 2 | interpolates the position and colour of the save slot list between two rows of layout 4's list 1 (the fraction of the scroll position) |
| 2026-12-01 | `00192900` | `LoadMenu_HandleEvent` -> `SaveMenu_UpdateSlotList`, 0 -> 2 | the update handler of menu 12, the save slot list: on opening (event 25) puts the cursor on the port's remembered slot, then runs SaveMenu_HandleSlotInput while the list is idle |
| 2026-12-01 | `001929C0` | `LoadMenu_SelectSlot` -> `SaveMenu_HandleSlotInput`, 0 -> 2 | the save slot list's input: up and down move the slot (scrolling past the ends), OK checks the card's free space (help.txm 124 / 137) and opens "overwrite?" (114) or "save?" (115), cancel goes back |
| 2026-12-01 | `00192E90` | `LoadMenu_CheckCard` -> `SaveMenu_CheckCardRemoved`, 1 -> 2 | opens help.txm 121 "card removed" (0) or 123 "removed while saving" (1) with SaveMenu_LeaveOnOk when SaveSys_GetCurCardKind says the card is no longer there; it checks nothing else |
| 2026-12-01 | `00193070` | `LoadMenu_Load` -> `SaveMenu_WriteSlot`, 0 -> 2 | the save's steps: scans the card, marks the slot in the slot-info file (card file 7), writes SaveData to the slot (SaveSys_StartWriteFile), writes the options file with the slot's PlayerSummary, clears the mark, then shows 112 "save complete" |
| 2026-12-01 | `00193780` | `LoadMenu_Back` -> `SaveMenu_LeaveOnOk`, 0 -> 2 | the handler of the save menu's "card removed" dialogs: OK closes the dialog and pops the menu stack (back to the menu before) |
| 2026-12-01 | `001937E0` | `LoadMenu_Retry` -> `SaveMenu_ReturnToList`, 0 -> 2 | the handler of the save menu's notices (no space, save failed, save complete): OK closes the dialog and gives the input back to the slot list; it retries nothing |
| 2026-12-01 | `00193850` | `LoadMenu_SetFromTitle` -> `SaveMenu_SetClearData`, 0 -> 2 | sets whether the save menu saves the clear data: the ending calls it with 1 (the card select then opens help.txm 46 "save the clear data" and cancel asks 45 "return to the title?"), the HUD's save point with 0; the title never calls it |
| 2026-12-01 | `00193880` | `LoadMenu_DrawFrame` -> `SaveMenu_DrawCardSelect`, 0 -> 2 | the draw handler of menu 10, the save menu's card select: fades the two memory card ports in or out and draws them with SaveMenu_DrawPort |
| 2026-12-01 | `001939B0` | `LoadMenu_Open` -> `SaveMenu_UpdateCardSelect`, 0 -> 2 | the update handler of menu 10, the save menu's card select: polls both ports, resets the screen on opening (and opens the clear-data notice when the ending asked for it), runs SaveMenu_HandlePortInput while shown |
| 2026-12-01 | `00193AF0` | `LoadMenu_DrawSlot` -> `SaveMenu_DrawPort`, 1 -> 2 | the save card select's element callback: the port's card icon (pulsing on the selected port, drawn when a card is in) and its "SLOT %d" label (the memory card slot) |
| 2026-12-01 | `00193E80` | `LoadMenu_SelectDevice` -> `SaveMenu_HandlePortInput`, 0 -> 2 | the save card select's input: left and right pick the port, OK sets it (SaveSys_SetPort) and opens 122 "checking the card" (SaveMenu_ScanCard), 118 "not formatted" or 129/130 "no card in slot N"; cancel asks 45 or goes back |
| 2026-12-01 | `00194150` | `LoadMenu_SelectSlotB` -> `SaveMenu_FinishFormat`, 0 -> 2 | the handler of help.txm 116 "format complete": OK sets up empty options for the card, clears the slot-info buffer and opens menu 12, the save slot list; it selects no slot |
| 2026-12-01 | `001942E0` | `LoadMenu_Format` -> `SaveMenu_Format`, 0 -> 2 | formats the selected card (SaveSys_StartFormat) under help.txm 117 "formatting", then opens 116 "format complete" or 121 "card removed" |
| 2026-12-01 | `00194440` | `LoadMenu_WaitCard` -> `SaveMenu_ConfirmFormat`, 0 -> 2 | the handler of help.txm 118 "not formatted, format it?": OK opens 117 "formatting" with SaveMenu_Format, cancel closes the dialog |
| 2026-12-01 | `001945B0` | `LoadMenu_LoadB` -> `SaveMenu_ScanCard`, 0 -> 2 | the save menu's card check under help.txm 122: scans the card, reports 133/134 "not enough space in slot N" for a card without game files, reads the options file and the slot-info file (SaveSys_StartReadFile) and opens menu 12, the slot list |
| 2026-12-01 | `00194B90` | `LoadMenu_BackB` -> `SaveMenu_ConfirmQuit`, 0 -> 2 | the handler of help.txm 45 "return to the title?" (cancel on the card select after the ending): OK pops the menu stack, cancel closes the dialog |
| 2026-12-01 | `00194C20` | `LoadMenu_CheckCardB` -> `SaveMenu_CloseNoticeCheckCard`, 0 -> 2 | the handler of help.txm 133/134 "not enough space": opens 121 when the card was removed, else OK closes the dialog |
| 2026-12-01 | `00194D20` | `LoadMenu_RetryB` -> `SaveMenu_CloseNotice`, 0 -> 2 | the handler of the save card select's notices (121 card removed, 129/130 no card, 46 clear data): polls the ports, OK closes the dialog; it retries nothing |
| 2026-12-01 | `00194D90` | `LoadMenu_UpdateCardFlags` -> `SaveMenu_UpdatePortFlags`, 1 -> 2 | stores a port's card state in its SaveMenuCard flags from SaveSys_GetCardKind: b0 a card is in, b1 it is formatted (kind 0 both, 2 only b0, 1 neither) |
| 2026-12-01 | `0018C8B0` | `SaveMenu_ConfirmOverwrite` -> `LoadMenu_ConfirmLoad`, 0 -> 2 | the handler of help.txm 113 "load this data?": OK opens 107 "loading" with LoadMenu_ReadSlot and resets the step, cancel closes the dialog; nothing is overwritten |
| 2026-12-01 | `0018B860` | `MenuProc_DrawItemList` -> `LoadMenu_DrawSlotList`, 0 -> 2 | the draw handler of menu 11, the load menu's slot list: scrolls the seven slots' rows (LoadMenu_LerpSlotRow) and draws each with LoadMenu_DrawSlotText |
| 2026-12-01 | `0018BCC0` | `SaveMenu_DrawSlotInfo` -> `LoadMenu_DrawSlotText`, 2 -> 2 | the load slot list's element callback: draws a slot's "SAVEDATA %d", HP, MP, LOCATION and TIME texts from card_options' PlayerSummary (kinds 2002-2007), "EMPTY" or help.txm 105 "corrupt file" |
| 2026-12-01 | `0018C140` | `Menu_LerpLayout` -> `LoadMenu_LerpSlotRow`, 0 -> 2 | interpolates the position and colour of the load slot list between two rows of layout 4's list 1 (the fraction of the scroll position) |
| 2026-12-01 | `0018C4C0` | `SaveMenu_HandleEvent` -> `LoadMenu_UpdateSlotList`, 0 -> 2 | the update handler of menu 11, the load slot list: on opening (event 0x19) puts the cursor on the port's remembered slot (menu_cursors), then runs LoadMenu_HandleSlotInput while the list is idle |
| 2026-12-01 | `0018C590` | `SaveMenu_SelectSlot` -> `LoadMenu_HandleSlotInput`, 0 -> 2 | the load slot list's input: up and down move the slot (scrolling past the ends), OK on a slot holding a save opens 113 "load this data?" (a buzzer otherwise), cancel goes back |
| 2026-12-01 | `0018CA20` | `SaveMenu_Save` -> `LoadMenu_ReadSlot`, 0 -> 2 | the load's steps: scans the card, reads the options file and the slot's SaveData into the menu's state buffers (SaveSys_StartReadFile), then shows 109 "load complete", or 108 "data corrupt" when the file is broken or its PlayerSummary differs from the options file's; it saves nothing |
| 2026-12-01 | `0018D000` | `MenuProc_BackOnCancel` -> `LoadMenu_LeaveOnOk`, 0 -> 2 | the handler of the load menu's "card removed" dialog (help.txm 121): OK (pad bit 0x2000) closes the dialog and pops the menu stack; cancel is not handled |
| 2026-12-01 | `0018D060` | `SaveMenu_ConfirmLoad` -> `LoadMenu_ReturnToList`, 0 -> 2 | the handler of help.txm 108 "data corrupt": opens 121 when the card was removed, OK closes the dialog and gives the input back to the slot list; it confirms no load |
| 2026-12-01 | `0018D140` | `SaveMenu_Exit` -> `LoadMenu_FinishLoad`, 0 -> 2 | the handler of help.txm 109 "load complete": OK closes the dialog, sets the MenuEvent flag b2, fades the stream out (Strm_SetFadeStep) and remembers the slot as the port's cursor (menu_cursors) |
| 2026-12-01 | `0018D1F0` | `SaveMenu_DrawFrame` -> `LoadMenu_DrawCardSelect`, 0 -> 2 | the draw handler of menu 9, the load menu's card select: fades the two memory card ports in or out and draws them with LoadMenu_DrawPort |
| 2026-12-01 | `0018D360` | `SaveMenu_Open` -> `LoadMenu_UpdateCardSelect`, 1 -> 2 | the update handler of menu 9, the load menu's card select: polls both ports, resets the screen on opening, runs LoadMenu_HandlePortInput while shown |
| 2026-12-01 | `0018D420` | `SaveMenu_DrawSlot` -> `LoadMenu_DrawPort`, 1 -> 2 | the load card select's element callback: the port's card icon (pulsing on the selected port, drawn when a card is in) and its "SLOT %d" label (the memory card slot) |
| 2026-12-01 | `0018D7B0` | `SaveMenu_SelectDevice` -> `LoadMenu_HandlePortInput`, 0 -> 2 | the load card select's input: left and right pick the port, OK sets it (SaveSys_SetPort) and opens 122 "checking the card" (LoadMenu_ScanCard), 120 "no data" or 129/130 "no card in slot N"; cancel goes back |
| 2026-12-01 | `0018DA20` | `SaveMenu_Load` -> `LoadMenu_ScanCard`, 0 -> 2 | the load menu's card check under help.txm 122: scans the card, reads the options file and the slot-info file (SaveSys_StartReadFile) when a slot holds a save and opens menu 11, the slot list, else 120 "no data"; it loads no save |
| 2026-12-01 | `0018DFB0` | `SaveMenu_CheckCard` -> `LoadMenu_CloseNoticeCheckCard`, 0 -> 2 | the handler of help.txm 120 "no data": opens 121 when the card was removed, else OK closes the dialog |
| 2026-12-01 | `0018E0B0` | `SaveMenu_Retry` -> `LoadMenu_CloseNotice`, 0 -> 2 | the handler of the load card select's notices (121 card removed, 129/130 no card): polls the ports, OK closes the dialog; it retries nothing |
| 2026-12-01 | `0018E120` | `SaveMenu_UpdateCardFlags` -> `LoadMenu_UpdatePortFlags`, 1 -> 2 | stores a port's card state in its SaveMenuCard flags from SaveSys_GetCardKind: b0 a card is in, b1 it is formatted (kind 0 both, 2 only b0, 1 neither) |
| 2026-12-01 | `001A1C80` | `Shop_Update` -> `Shop_UpdateList`, 0 -> 2 | the shop list's input while no deal is open: on opening builds the list of the first category (Shop_BuildList), up and down move the cursor, the shoulder buttons change the category, triangle shows the item text, square the stat comparison, OK opens the deal for the item (refused for a repair at full durability), cancel leaves |
| 2026-12-01 | `001A1B40` | `Shop_Open` -> `Shop_Update`, 1 -> 2 | the shop's update handler (menu 0x22): loads the small images of the equipped items and the selected item's image, waits out the delay, then runs the list (Shop_UpdateList) or the deal handler of ShopDeal.mode (Shop_BuyQuantity .. Shop_ConfirmRepair); it opens nothing |
| 2026-12-01 | `001A1380` | `ShopProc_BackA` -> `Shop_CloseDealOnOk`, 0 -> 2 | the handler of the repair's help.txm 164 "not enough HP": OK closes the dialog and sets ShopScreen flag b2, which ends the deal (ShopDialog_DrawBackground clears ShopDeal.mode) |
| 2026-12-01 | `001A13F0` | `ShopProc_BackB` -> `Shop_ReopenDealOnOk`, 0 -> 2 | the handler of the quantity and sell refusals (help.txm 160, 161, 162, 163, 165): OK closes the dialog and sets ShopScreen flag b4, which reopens the deal's dialog |
| 2026-12-01 | `001A2DE0` | `Shop_ResetPrices` -> `Shop_ClearNewMarksIfShown`, 0 -> 2 | when the buy page marked the items just stocked (ShopList flag b6), clears the mark table and turns each StockEntry.state 3 (just stocked) into 1 (shown); the storage screen calls it when the merchant is left; it touches no price |
| 2026-12-01 | `001A2EA0` | `Shop_RecalcPrices` -> `Shop_ClearNewMarks`, 0 -> 2 | clears the mark table and turns each StockEntry.state 3 (just stocked) into 1 (shown), unconditionally; called right after Shop_ClearNewMarksIfShown; it computes no price |
| 2026-12-01 | `001DD7F0` | `ShopMenu_DrawRingA` -> `ShopMenu_DrawItemInfoRing`, 0 -> 2 | draws layout 2's list 10 turned about (735, 129) by the angle with ShopProc_DrawItemInfo for an item: its durability, maximum durability and weight; the shop passes its page, the equipment screen -1 |
| 2026-12-01 | `001DE0D0` | `ShopMenu_DrawRingB` -> `ShopMenu_DrawItemStatsRing`, 0 -> 2 | draws layout 6's list 1 turned about (735, 129) by the angle with ShopProc_DrawItemStats for an item: durability, maximum durability, weight and price |
| 2026-12-01 | `001DEB00` | `ShopMenu_DrawRingC` -> `ShopMenu_DrawCategoryRing`, 0 -> 2 | draws layout 6's list 0 turned about (108, 72), fading with the angle, with ShopProc_DrawCategory: the category icons and cursor, the page title and the Cunes held; stores the page and category the procs read |
| 2026-12-01 | `001DED50` | `ShopProc_DrawCommand` -> `ShopProc_DrawCategory`, 2 -> 2 | the category ring's element proc: hides the icons the page does not offer, draws the cursor on the category (the list Shop_BuildList fills), the page title ("BUY", "SELL", "PUT", "DRAW", "HEALING", "REPAIR") and the Cunes held (PlayerData_GetCunes) |
| 2026-12-01 | `001DF460` | `Menu_ResetDescScroll` -> `Menu_ResetItemDescFade`, 0 -> 2 | sets the item text's fade-in alpha that Menu_DrawItemDesc raises 0x10 a frame back to 0; nothing scrolls |
| 2026-12-01 | `001DF470` | `Menu_DrawItemFrame` -> `Menu_DrawSlotLabel`, 0 -> 2 | draws layout 0's list 9 slid left by 80 * the fraction with MenuProc_DrawLabel: the equipment slot's name, help.txm 80 + slot ("WEAPON R" .. "SHORT CUT"; 100 gives 90 "ITEM", -1 79 "WEAPON") |
| 2026-12-01 | `00197B80` | `DbItem_Update` -> `DbItem_UpdateList`, 0 -> 2 | the databook item list's input: on opening builds the category 6 list (DbItem_BuildList, DbItem_SetupList), up and down move the cursor, the shoulder buttons switch the category (ItemSort_GetEntry(7, ...)), cancel goes back to the databook; loads the item's image |
| 2026-12-01 | `001979C0` | `DbItem_Open` -> `DbItem_Update`, 0 -> 2 | the update handler of menu 0x1B, the databook's item page: once the delay has run out switches to the next category's list (state 1), fades the page in and runs DbItem_UpdateList; it opens nothing |
| 2026-12-01 | `00197DD0` | `DbItem_ResetLayout` -> `DbItem_SetupList`, 0 -> 2 | computes the share of the items (ids from 100) the player has found (Save_TestItemBit, the "%d %" the info proc prints) and sets up the list animation of the current category |
| 2026-12-01 | `00197F90` | `DbItem_LoadEntry` -> `DbItem_BuildList`, 0 -> 2 | fills the item list of a category (equipment slot 0-8 by ItemDefinition category and type, 9 consumables, in itemsort.tbl order) with each found item's id or -1; it loads no entry |
| 2026-12-01 | `00198D80` | `DbMap_ResetLayout` -> `DbMap_SetupList`, 0 -> 2 | computes the share of the areas visited (MapState_IsVisited over each area's ten maps, the "%d %" the info proc prints) and sets up the area list animation |
| 2026-12-01 | `00195D80` | `DbCharProc_Layout` -> `DatabookProc_PlaceTab`, 0 -> 2 | the place proc of the databook's tab list (UiAnim 3, "MAP", "CREATURE", "ITEM"; Databook_Update): puts the tabs within three of the cursor on the list position and the others away (-5) |
| 2026-12-01 | `0019D580` | `ItemMenu_Update` -> `ItemMenu_UpdateSoulPot`, 0 -> 2 | the Soul Pot's input: up and down pick one of the eight stats, right adds a point from those left, left takes one back, OK with no point left adds them (Player_AddBaseStats), uses up the pot and rebuilds the list, cancel goes back to the list |
| 2026-12-01 | `0019DA70` | `ItemMenu_UseItem` -> `ItemMenu_UpdateList`, 0 -> 2 | the item list's input: up and down move the cursor, OK on a Soul Pot (items 2 and 80) opens the stat distribution with 5 or 20 points, on another item uses it (Player_UseItem) and returns to the game, cancel goes back to the pause menu |
| 2026-12-01 | `0019D290` | `ItemMenu_Open` -> `ItemMenu_Update`, 0 -> 2 | the update handler of menu 0x15, the item menu: builds the list and its animation on opening, loads the item's image, runs the list or the Soul Pot after the delay, then switches mode as the state asks; it opens nothing |
| 2026-12-01 | `0019C9B0` | `ItemMenu_DrawStats` -> `ItemMenu_DrawSoulPot`, 0 -> 2 | draws the Soul Pot panel at its slide position: layout 2's list 1 with ItemMenuProc_DrawSoulPot (the cursor and the points left) and layout 0's list 11, the eight stats with the points added (MenuProc_DrawStatValue) |
| 2026-12-01 | `0019CB90` | `ItemMenuProc_DrawGauge` -> `ItemMenuProc_DrawSoulPot`, 0 -> 2 | the Soul Pot panel's element proc: the side arrows on the selected stat's row (Ui_DrawSideArrows) and the points left ("+%d"); it draws no gauge |
| 2026-12-01 | `0019DE30` | `ItemMenu_IsUsable` -> `ItemMenu_IsAmmo`, 0 -> 2 | tests an item for category 0 with use type 5, ammunition (GAME.md; the item list shows its rounds loaded as "(+%d)"); the equipment screen leaves those out |
| 2026-12-01 | `0019DF80` | `ItemMenu_Reset` -> `PauseMenu_Reset`, 0 -> 2 | sets pause_menu_state.cursor to 0; Menu_Open calls it with the other screens' resets (Hud_Reset, GameOver_Reset, Equip_Reset); it touches no item menu state |
| 2026-12-01 | `0018E480` | `Hud_Draw` -> `Option_Draw`, 0 -> 2 | the draw handler of menu 13, the option screen (Option_Update is its update handler): draws the page's rows, the help line of the selected row (help.txm 40 + cursor, 50 + sound row, 60 + screen row, 70 + controller row) and the frame; nothing of the HUD |
| 2026-12-01 | `0018E980` | `Option_DrawFrame` -> `Option_DrawSetupBackground`, 0 -> 1 | a background handler of the title's menus: while the options are the first-boot setup (option_first_setup) draws layout 3's list 1 with PressStartProc_DrawBg and a dim fading in, out while menu 6 is shown |
| 2026-12-01 | `0018EC40` | `Option_QuitGame` -> `Option_UpdateQuitDialog`, 0 -> 2 | the handler of page 4, help.txm 43 "quit the game and return to the title": OK stops the sound and closes the screen with the quit flag (page 5), cancel goes back to the main list |
| 2026-12-01 | `0018EDA0` | `Option_ScreenSetting` -> `Option_UpdateControllerPage`, 1 -> 2 | page 3's input, the controller settings: row 0 toggles the vibration, row 1 steps the control type (0-5); the rows are help.txm 70 and 71, "VIBRATION" and "KEY ASSIGN"; it sets nothing of the screen |
| 2026-12-01 | `0018F0D0` | `Option_ControllerSetting` -> `Option_UpdateScreenPage`, 1 -> 2 | page 2's input, the screen settings: row 0 toggles the move effect, row 1 steps the screen ratio (4:3, 16:9, 16:9 letterboxed), row 2 the brightness (0-0x40); the rows are help.txm 60-62 |
| 2026-12-01 | `0018F490` | `Option_SoundSetting` -> `Option_UpdateSoundPage`, 1 -> 2 | page 1's input, the sound settings: row 0 the output mode (Snd_SetOutputMode), row 1 the BGM level (Snd_SetBgmVolume), row 2 the SE level (Snd_SetSeVolume); waits for the voices to stop first |
| 2026-12-01 | `0018F940` | `Option_MainMenu` -> `Option_UpdateMainMenu`, 0 -> 2 | the main list's input: up and down pick an entry, OK opens the sound, screen or controller page (setting their lists up) or the quit dialog, cancel closes the screen |
| 2026-12-01 | `0018FFE0` | `Option_Open` -> `Option_HandleEvent`, 0 -> 2 | runs first every frame from Option_Update: on opening (event 0x19) resets the screen, sets up the main list and in the first-boot setup opens help.txm 44 "set up the play environment"; stops the stream on 0x1E; advances the page time and the arrows' swing |
| 2026-12-01 | `00190340` | `Option_ResetLayoutA` -> `Option_SetupControllerPage`, 0 -> 2 | sets up the controller page: list 11 with the rows "VIBRATION" and "KEY ASSIGN" and list 12 with the key assignment panel (OptionProc_DrawKeyAssign) |
| 2026-12-01 | `00190490` | `Option_ResetLayoutB` -> `Option_SetupScreenPage`, 0 -> 2 | sets up the screen page: list 11 with the rows "MOVE EFFECT", "SCREEN RATIO", "BRIGHTNESS" and list 12, its second panel |
| 2026-12-01 | `001905E0` | `Option_MapKeyTypeA` -> `Option_ScreenRowElem`, 0 -> 2 | the screen list's element per row: 4 for the two choice rows, 0 for the brightness slider; it maps no key |
| 2026-12-01 | `00190630` | `Option_MapKeyTypeB` -> `Option_SoundRowElem`, 0 -> 2 | the sound list's element per row: 0 for the output mode, 8 for the two volume sliders; it maps no key |
| 2026-12-01 | `00190680` | `Option_MapKeyTypeC` -> `Option_GetControllerLabel`, 0 -> 2 | the controller list's row label: "VIBRATION", "KEY ASSIGN" |
| 2026-12-01 | `001906D0` | `Option_MapKeyTypeD` -> `Option_GetScreenLabel`, 0 -> 2 | the screen list's row label: "MOVE EFFECT", "SCREEN RATIO", "BRIGHTNESS" |
| 2026-12-01 | `00190720` | `Option_MapKeyTypeE` -> `Option_GetSoundLabel`, 0 -> 2 | the sound list's row label: "SOUND", "BGM VOLUME", "SE VOLUME" |
| 2026-12-01 | `00190770` | `Option_MapKeyTypeF` -> `Option_GetMainLabel`, 0 -> 2 | the main list's label: "SOUND SETTING", "SCREEN SETTING", "CONTROLLER SETTING", "QUIT GAME" |
| 2026-12-01 | `00190A50` | `OptionProc_DrawSound` -> `OptionProc_DrawControllerRow`, 0 -> 2 | the controller list's proc (option_controller_draw, set up for page 3): the row label, "ON" / "OFF" for the vibration and the control type's name, the side arrows; it draws no sound setting |
| 2026-12-01 | `00191110` | `OptionProc_DrawController` -> `OptionProc_DrawSoundRow`, 0 -> 2 | the sound list's proc (option_sound_draw, set up for page 1): the row label, the output mode ("MONO", "STEREO", "Dolby ProLogic II") and the two volume sliders, the side arrows |
| 2026-12-01 | `00190DC0` | `OptionProc_DrawScreen` -> `OptionProc_DrawScreenRow`, 0 -> 2 | the screen list's proc: the row label, "ON" / "OFF" for the move effect, the screen ratio and the brightness slider, the side arrows |
| 2026-12-01 | `00191420` | `OptionProc_DrawMain` -> `OptionProc_DrawMainRow`, 0 -> 2 | the main list's proc: the entry's sprite (greyed while a page is open) and its label |
| 2026-12-01 | `00191C40` | `OptionProc_Back` -> `Option_CloseSetupNotice`, 0 -> 2 | the handler of help.txm 44 "set up the play environment", opened by the first-boot setup: OK closes the dialog and lets the main list take input |
| 2026-12-01 | `001A9480` | `Option_GetSeVolume` -> `Option_GetBgmLevel`, 1 -> 2 | returns the options' BGM level (0-0x40): the row "BGM VOLUME" edits it and feeds it to Snd_SetBgmVolume, as Game_StartSession and the title do with this value |
| 2026-12-01 | `001A9470` | `Option_GetBgmVolume` -> `Option_GetSeLevel`, 1 -> 2 | returns the options' SE level (0-0x40): the row "SE VOLUME" edits it and feeds it to Snd_SetSeVolume; the session start gives it to Snd_SetAllPortVolume |
| 2026-12-01 | `001A9EC0` | `Bestiary_IsSeen` -> `Bestiary_WasKilled`, 2 -> 1 | tests the creature's flag that only EnemyCmd_RegisterKill sets (bit 1); the databook lists, names and shows the stats of the creatures it reports and counts them for the share; it is the killed flag, not the seen one |
| 2026-12-01 | `001A9F10` | `Bestiary_SetSeen` -> `Bestiary_MarkKilled`, 1 -> 1 | sets the creature's flag that only EnemyCmd_RegisterKill sets (bit 1, the one Bestiary_WasKilled tests): the killed flag |
| 2026-12-01 | `001A9F60` | `Bestiary_IsKilled` -> `Bestiary_WasSeen`, 1 -> 1 | tests the creature's flag that both EnemyCmd_RegisterFight and EnemyCmd_RegisterKill set (bit 0); the scripts on the disc set it on an exchanged hit, so it is the fought flag (see the 2026-12-02 row) |
| 2026-12-01 | `001A9FA0` | `Bestiary_SetKilled` -> `Bestiary_MarkSeen`, 1 -> 1 | sets the creature's flag that both EnemyCmd_RegisterFight and EnemyCmd_RegisterKill set (bit 0, the one Bestiary_WasFought tests); the scripts on the disc set it on an exchanged hit, so it is the fought flag (see the 2026-12-02 row) |
| 2026-12-01 | `0019E400` | `PauseMenu_Update` -> `PauseMenu_HandleInput`, 0 -> 2 | the pause menu's input: up and down pick an entry, OK opens the item menu (0x15), equipment (0x16), databook (0x18), load menu (9) or options (13), cancel returns to the game |
| 2026-12-01 | `0019E2F0` | `PauseMenu_Open` -> `PauseMenu_Update`, 0 -> 2 | the update handler of menu 0x14, the pause menu: sets up its list on opening (event 0x19), then runs PauseMenu_HandleInput once the delay has run out; it opens nothing |
| 2026-12-01 | `001CC390` | `Item_GetMotionId` -> `Item_GetWeight`, 0 -> 3 | returns ItemDefinition.weight of the item (0 outside 0-0x3FF); the player's arm-motion setup subtracts 0.01 per unit from the swing speed (25 more above 3), it is no motion index |
| 2026-12-01 | `001CE370` | `Player_ApplyEquipVisualA` -> `Player_FillMagicGauge`, 0 -> 2 | adds one to ActorCtl.magic_gauge (up to magic_gauge_max) each time magic_gauge_timer passes 30 * (0.03 * mp_cost - 0.00003 * Concentration * mp_cost) frames of the ring in slot 6; draws nothing |
| 2026-12-01 | `001CE4B0` | `Player_ApplyEquipVisualB` -> `Player_FillAttackGauge`, 0 -> 2 | for a melee weapon (ranged kind 0) adds one to ActorCtl.attack_gauge each time attack_gauge_timer passes (0.3 + 0.05 * weight - 0.00004 * Dexterity * weight) * 30 frames; draws nothing |
| 2026-12-01 | `001CE660` | `Player_UpdateEquipModelA` -> `Player_SetupMagicGauge`, 1 -> 2 | sets magic_gauge_max from the ring's MP cost (1 at 100 or more, 2 at 50, else 3) plus Mind / 300, capped at 6, and clears or clamps the gauge (the flag clears it); no ring or no spell empties it |
| 2026-12-01 | `001CE7D0` | `Player_UpdateEquipModel` -> `Player_SetupAttackGauge`, 0 -> 2 | sets attack_gauge_max from the weapon weight (1 at 30 or more, 2 at 15, else 3) plus Vitality / 300, capped at 6, or the magazine size for a gun (gauge = rounds loaded) and a bow (gauge 0); the flag clears the gauge |
| 2026-12-01 | `001CEA50` | `Player_RefreshEquipModel` -> `Player_SetupGauges`, 0 -> 2 | calls Player_SetupAttackGauge and Player_SetupMagicGauge on the player's ActorCtl with its flag; the equipment menu passes 1 after a change |
| 2026-12-01 | `001D0000` | `Stats_CalcDefense` -> `Stats_CalcHandsAttack`, 0 -> 2 | fills the six attack values (and the inflicted status) of the weapons in the hands of the mask (bit 0 right, bit 1 left; a two-handed weapon replaces them), adds the ring's six values and the stat bonus of Stats_AddWeighted: Player_RecalcStats stores it in ActorCtl.attack; no defense is computed |
| 2026-12-01 | `0019A0D0` | `Equip_SelectBest` -> `Equip_MarkWornItems`, 0 -> 2 | sets a flag per item id (100-1023) where Item_IsDurabilityLow holds and hands the table to UiProc_SetRedTable, so the menus draw worn items in red; it selects nothing |
| 2026-12-01 | `001CA960` | `Player_ThrowItem` -> `Player_StepGiveItem`, 0 -> 2 | the step of Player_StartGiveItem: waits for the item object to settle, moves it to the hand over 15 frames, then to the target position and rotation and frees it; -1 when no item is held, 1 when done |
| 2026-12-01 | `001CAB20` | `Player_HoldItem` -> `Player_StartGiveItem`, 0 -> 2 | spawns the item at the position given (an NPC's, from the enemy script), removes count from the inventory and starts the hand animation Player_StepGiveItem plays: the player hands an item over |
| 2026-12-01 | `001CAC30` | `Player_DropItem` -> `Player_StepReceiveItem`, 0 -> 2 | the step of Player_StartReceiveItem: moves the offered item toward the hand, adds it to the inventory (Inventory_Give) when the player presses the button 0x2000, then brings it to the hand and frees it; 1 when done |
| 2026-12-01 | `001CADF0` | `Player_PlaceItem` -> `Player_StartReceiveItem`, 0 -> 2 | spawns the item an NPC offers at the position given (enemy script) and starts Player_StepReceiveItem; nothing is given until the player accepts |
| 2026-12-01 | `001D2890` | `Attack_TestActor` -> `Attack_FindHitPart`, 0 -> 2 | returns the index of the nearest of the actor's targetable parts (ActorPartDef bit, kinds 1 and 2 skipped for enemies) that the particle's segment crosses, and that hit, or -1 |
| 2026-12-01 | `001D2A70` | `Attack_IsNull` -> `Attack_IsPlayer`, 1 -> 2 | returns whether the actor's id (its first u16) is 0, the player; Attack_TraceProjectile skips the player with it unless the hit rules allow the player |
| 2026-12-01 | `001D2A80` | `Attack_GetHitMask` -> `Attack_GetActorMask`, 0 -> 2 | ors the actor kinds the particle's four hit rules hit (1 player, 2 4 8 the enemy kinds); Attack_TraceProjectile tests the actors against it |
| 2026-12-01 | `001D2C60` | `Attack_GetParams` -> `Attack_GetHitRules`, 0 -> 2 | returns the particle's emitter's four FxHitRule records (the same address every hit-rule loop computes) |
| 2026-12-01 | `001C9FF0` | `Player_UpdateStatusEffects` -> `Player_UpdateStatusSounds`, 0 -> 2 | plays the Dark sound and the shown status effect's sound every 90 or 45 frames by level, and the low-HP heartbeat (sound 300 with a vibration) under 30% HP; it changes no status |
| 2026-12-01 | `001C93A0` | `Player_GetHeadPos` -> `Player_GetPrevHeadPos`, 0 -> 2 | copies ActorBody.prev_pos, the position the frame's move started from (PlayerProc_Collide sweeps from it to ActorCtl.pos), without the 220 to the feet; frees the name for the next row |
| 2026-12-01 | `001C9490` | `Player_GetPosB` -> `Player_GetHeadPos`, 0 -> 2 | copies ActorCtl.pos, which sits 220 above the ground (y points down: the ground contact minus 220 when the player stands); the entity code uses it as the top of the player |
| 2026-12-01 | `001C9410` | `Player_GetPos` -> `Player_GetFootPos`, 1 -> 2 | copies ActorCtl.pos plus 220 on y (y points down), the point on the ground under the player: the landing sfx and the bottom of the player's segment in the entity code use it |
| 2026-12-01 | `001C9320` | `Player_SetPosition` -> `Player_GetPrevFootPos`, 0 -> 2 | writes ActorBody.prev_pos (the move's start position) plus 220 on y into its argument; it sets nothing |
| 2026-12-01 | `001C92C0` | `Player_Warp` -> `Player_Push`, 0 -> 2 | stores the vector in ActorCtl.impulse, which PlayerProc_Update adds to the velocity once and clears; the player is pushed, not moved there |
| 2026-12-01 | `001C94F0` | `Player_SetPosAndGround` -> `Player_SetPosAndYaw`, 0 -> 2 | sets the body's position and previous position from x, y, z and both rotations to yaw w (pitch and roll 0), clears velocity; no ground test |
| 2026-12-01 | `001CA2C0` | `Player_PlayLandSe` -> `Player_PlayFallSe`, 0 -> 2 | plays sound 0x118; its one caller is Player_UpdateAir at the tenth frame in the air |
| 2026-12-01 | `001CA2D0` | `Player_PlayStepSe` -> `Player_PlayLandingSe`, 1 -> 2 | plays the landing sound of a surface (ActorCtl.surface, 16 water); Player_OnLand and the water splash call it |
| 2026-12-01 | `001CA4A0` | `Player_PlayMoveSe` -> `Player_PlayFootstepSe`, 1 -> 2 | plays one of four step sounds of a surface (16 water), loud while running; Player_UpdateHeadBob calls it at each step of the bob and Player_UpdateClimb while climbing |
| 2026-12-01 | `001CA930` | `Player_PlaySwingSe` -> `Player_PlayRaiseGunSe`, 0 -> 2 | plays 0x91A when Player_HandleGunInput raises the gun (motion 1); the same sound as Player_PlayDrawBowSe |
| 2026-12-01 | `001CA940` | `Player_PlaySwingSeB` -> `Player_PlayDrawBowSe`, 0 -> 2 | plays 0x91A when Player_HandleBowInput starts drawing the bow (motion 1) |
| 2026-12-01 | `001CA6F0` | `Player_PlayAttackSe` -> `Player_PlayReloadSe`, 0 -> 2 | plays 0x94A when Player_HandleGunInput reloads the magazine from the inventory (motion 5) |
| 2026-12-01 | `001CA860` | `Player_PlaySeA` -> `Player_PlayGunshotSe`, 1 -> 2 | plays 0x91B when Player_HandleGunInput fires a round (motion 4) |
| 2026-12-01 | `001CA870` | `Player_PlayMagicSe` -> `Player_PlayBowReleaseSe`, 0 -> 2 | plays 0x940 when Player_HandleBowInput releases the arrow or bolt (motion 4) and consumes one |
| 2026-12-01 | `001CA880` | `Player_PlaySwitchSe` -> `Player_PlayMeleeSwingSe`, 0 -> 2 | plays the swing sound of a melee attack direction (1-4) when Player_HandleMeleeInput starts that attack |
| 2026-12-01 | `001C55A0` | `PlayerProc_Attack` -> `PlayerProc_MotionEvent`, 0 -> 2 | the player actor's motion-event callback (Actor.attack): kind 0 plays a sound at a bone, 1 spawns an sfx, 2 runs the attack hit and the swing trigger of map objects, 3 nothing |
| 2026-12-01 | `001C9830` | `Player_UpdateFrame` -> `Player_StorePosition`, 0 -> 2 | stores the area id, the position from the area origin and 4096 * pitch and yaw in PlayerData (location, pos, rot) for the save; game_main calls it every frame |
| 2026-12-01 | `001C9CD0` | `Player_LoadModel` -> `Player_InitActor`, 1 -> 2 | the type-0 init of the actor table: stores the actor as the player, installs the five PlayerProc callbacks, ties ActorCtl to PlayerData and loads the HUD textures (RIFLE01, JYO, DM_09, DM_10, TEN) |
| 2026-12-01 | `001BCFF0` | `Player_DrawWeapon` -> `Player_DrawArms`, 0 -> 2 | draws the player actor's own model (the first-person arms) with the player's lights, its meshes by part draw mode, and places the parts' sfx; the weapons are item objects drawn elsewhere |
| 2026-12-01 | `001BD350` | `Player_GetEquipSlot` -> `Player_IsArmMeshShown`, 0 -> 2 | PlayerProc_Update hides each bone of the arm model where it returns 0: the arms armour in slot 4 (300-311, 340-343, 331/332, 338/339) covers those meshes |
| 2026-12-01 | `001BFB70` | `Player_UpdateHeldItem` -> `Player_SpawnHandObjects`, 0 -> 2 | respawns the item objects of the right and left weapon (an empty hand is item 0x3FF) and of the arms armour when the item in slot 0, 1 or 4 changed; two-handed weapons drop the left object |
| 2026-12-01 | `001BF940` | `Player_UpdateEquipSounds` -> `Player_UpdateHandObjects`, 0 -> 1 | sets the draw flags of the hand objects (the idle hand's hidden, the active one shown while the arm moves, the arms armour shown), requests the hand sound bank, updates weapon_type and the gun's gauge from rounds loaded |
| 2026-12-01 | `001C0020` | `Player_FireWeapon` -> `Player_CastSpell`, 0 -> 3 | spawns the ring's spell (armour_ex.spell) when the magic gauge and MP allow, spends mp_cost, wears the ring, starts cast_delay and gives the sfx a magic Attack from the player's attack values |
| 2026-12-01 | `001BE050` | `Player_CheckLadder` -> `Player_CheckInWater`, 0 -> 2 | casts a segment from y = -29000 (y points down) to the player's head position against colliders of kind 0x80, so it holds while such a surface is above the head, and plays the splash on entry; its result sets ActorCtl.in_water, which halves the speed without the water-affinity effect (16), spawns bubbles and picks the water step sounds |
| 2026-12-01 | `001BE510` | `Player_SpawnStepSfx` -> `Player_OnLand`, 0 -> 2 | on touching the ground after more than 8 frames in the air plays the landing sfx and sound of the surface, and after 20 or more applies fall damage from the vertical speed |
| 2026-12-01 | `001C3EF0` | `Player_UpdateSlide` -> `Player_UpdateClimb`, 0 -> 2 | runs while ActorCtl.climb_time: forward and back move the player up and down against the climbable surface (types 12 and 13, Player_CheckFrontWall and Player_CheckLedge start it), with step sounds every 10000 units climbed |
| 2026-12-01 | `001C34F0` | `Player_UpdateTurn` -> `Player_UpdateAir`, 0 -> 2 | the step while not on the ground: counts air_time, steers a little during the first frames, turns, damps the horizontal speed and tilts the view down while falling (fall_pitch) |
| 2026-12-01 | `001C39D0` | `Player_UpdateFall` -> `Player_UpdateFreeMove`, 0 -> 1 | runs while ActorCtl.free_move, which no code sets: damped movement in all directions with two button pairs moving up and down; no falling in it |
| 2026-12-01 | `001C27C0` | `Player_ReadStick` -> `Player_UpdatePitch`, 0 -> 2 | moves the view pitch (body rot.x) by the look axes, or recentres it while the look button of control types 2 and up is held |
| 2026-12-01 | `001C1900` | `Player_UpdateInput` -> `Player_UpdateWeaponInput`, 0 -> 2 | while no hand switch is pending and the hand object is ready, dispatches to the gun, bow or melee input by the weapon's ranged kind |
| 2026-12-01 | `001C1A00` | `Player_HandleAttackInput` -> `Player_HandleGunInput`, 0 -> 2 | the input of guns: raises, fires (held for full-auto), reloads from the ammunition item (weapon_ex.ammo_id) and lowers the gun; only called for ranged weapons that are not bows |
| 2026-12-01 | `001C2190` | `Player_HandleMagicInput` -> `Player_HandleBowInput`, 1 -> 2 | the input of bows and crossbows: draws while the button is held, releases and consumes an arrow (item 0x12) or bolt (0x13) |
| 2026-12-01 | `001C23E0` | `Player_HandleWeaponSwitch` -> `Player_HandleMeleeInput`, 1 -> 2 | the input of melee weapons: picks the attack direction 1-4 from the attack axes, spends a pip of the attack gauge and starts that swing (Player_StartMeleeMotion); it switches nothing |
| 2026-12-01 | `001C5FB0` | `Player_UpdateAttackState` -> `Player_UpdateGunState`, 0 -> 2 | the arm-state machine of guns (PlayerProc_Animate calls it for ranged weapons that are not bows): the follow-up motions of raise, aim, fire, reload, lower |
| 2026-12-01 | `001C6250` | `Player_UpdateMagicState` -> `Player_UpdateBowState`, 0 -> 2 | the arm-state machine of bows (PlayerProc_Animate calls it for bows): the follow-up motions of draw, hold, release |
| 2026-12-01 | `001C6470` | `Player_UpdateSwitchState` -> `Player_UpdateMeleeState`, 0 -> 2 | the arm-state machine of melee weapons: the end of a swing, or the recoil swing after hitting a wall (ActorCtl.bounced) |
| 2026-12-01 | `001C6590` | `Player_StartAttackMotion` -> `Player_StartGunMotion`, 1 -> 2 | starts gun arm motion n (0 idle, 1 raise, 3 aim, 4 fire, 5 reload, 6 lower, 7 and 8 interrupted) and the hand object's animation |
| 2026-12-01 | `001C69A0` | `Player_StartMagicMotion` -> `Player_StartBowMotion`, 0 -> 2 | starts bow arm motion n (draw, hold, release, lower), slowed by the bow's weight |
| 2026-12-01 | `001C6D40` | `Player_StartSwitchMotion` -> `Player_StartMeleeMotion`, 1 -> 2 | starts melee arm motion n: 1-4 the swing of that direction (attack kind by the active hand), 5 the recoil, 0 idle; slowed by the weapon's weight |
| 2026-12-01 | `001C8EA0` | `Camera_SetPosition` -> `Camera_SetLookAt`, 0 -> 2 | stores a point and a speed for Camera_LookAt, which turns the player's view toward it on the next update; the camera is not moved |
| 2026-12-01 | `001C8F30` | `Camera_SetParams` -> `Camera_StartShake`, 0 -> 2 | stores the shake amplitudes x and y, the decay per frame and the frame count PlayerProc_Update turns into the view offsets; Player_ApplyDamage uses 10, 30, 0.9, 10 for a heavy hit |
| 2026-12-01 | `001C9A20` | `Player_IsCrouching` -> `Player_IsAttacking`, 0 -> 2 | returns ActorCtl.attacking, which the gun, bow and melee states set while the shot or swing is out; there is no crouch |
| 2026-12-01 | `001C9A80` | `Player_IsMoving` -> `Player_IsCasting`, 0 -> 2 | returns ActorCtl.spell_cast, set by Player_CastSpell in the frame the spell spawns |
| 2026-12-01 | `001C9B50` | `Player_GetCameraMode` -> `Player_GetAreaSlot`, 0 -> 2 | returns which of the two loaded map areas (0 or 1) the player stands in (PlayerProc_Collide); game_main turns it into the fog mask |
| 2026-12-01 | `001C7CA0` | `Player_ClampPitch` -> `Player_ScaleByPitch`, 0 -> 2 | returns its value times 1 + |pitch| / 60 degrees (the pitch capped at 60); the entity code widens the weapon segment's radius with it, as Player_GetWeaponSegment does; it clamps nothing |
| 2026-12-01 | `0016B2D0` | `Mdl_SetLayerTex` -> `Mdl_SetLayerSlot`, 0 -> 2 | opens packet layer mode.layer + base at slot n (GsPkt_SetLayer), unless that layer and slot are open already; nothing about textures |
| 2026-12-01 | `0016B360` | `Mdl_SetLayerForMesh` -> `Mdl_SetLayer`, 0 -> 2 | opens the packet layer of an instance: by the depth of the model's centre when mode.depth_sort is set (Mdl_SetLayerByDepth), else layer mode.layer + base at the top |
| 2026-12-01 | `0016B480` | `Mdl_SetLayerSimple` -> `Mdl_SetLayerFixed`, 0 -> 2 | opens packet layer mode.layer + base at the top unless it is open already: Mdl_SetLayer's fixed case without an instance |
| 2026-12-01 | `0016B500` | `Mdl_SetLayerForBounds` -> `Mdl_SetLayerByDepth`, 0 -> 2 | opens packet layer mode.layer + base at a slot from the screen depth of a point (0..32000 to 511..0, GsPkt_SetLayerB) |
| 2026-12-01 | `0016B600` | `Mdl_DecodeVerts` -> `Mdl_DecodeMorphKey`, 0 -> 2 | decodes a packed morph key of Mdl_Animate (formats 2 and 3): per value two bits of the key's kinds pick 0, 1 or an entry of the value table; no vertices |
| 2026-12-01 | `0016B730` | `Mdl_DecodeVertsScaled` -> `Mdl_DecodeBoneKey`, 0 -> 2 | decodes a packed bone key of Mdl_Animate (formats 2 and 3): the seven vectors of a key (position, rotation, scale and tangents), 0, 1, a repeat of the previous or an entry of the value table, positions scaled |
| 2026-12-01 | `0016B960` | `Mdl_DrawLitWrap` -> `Mdl_UploadLightsCopy`, 0 -> 2 | Mdl_UploadLights with the copy flag set; draws nothing |
| 2026-12-01 | `0016B970` | `Mdl_DrawLit` -> `Mdl_UploadLights`, 0 -> 2 | sends the frame header and a light set to VU1 (0x2A, 0x2B; copied into the packet or referenced), first turning the nearest glows into point lights (Glow_UploadList) or into the last directional lights; draws nothing |
| 2026-12-01 | `0016D380` | `Mdl_DrawMeshesC` -> `Mdl_DrawMesh`, 1 -> 2 | draws one mesh of the model, the one its index argument names (callers loop over the meshes), with the translucent flag the last argument gives |
| 2026-12-01 | `0016D830` | `Mdl_DrawMeshesD` -> `Mdl_DrawBoneMesh`, 1 -> 2 | draws the mesh of one bone of the frame (MdlBone.index, nothing for the root's 0xFF) with that bone's matrix (Mdl_UploadBone) |
| 2026-12-01 | `0016DC70` | `Mdl_EmitStripD` -> `Mdl_UploadBone`, 0 -> 2 | sends one bone's matrix, its morph weights, the mode quadword and a vector of the bone to VU1 and runs the setup program; no strip |
| 2026-12-01 | `0016DED0` | `Mdl_EmitStrip` -> `Mdl_UploadMeshBones`, 1 -> 2 | sends a mesh's bone matrix (and, for a skinned instance, the matrices of the bones it blends), its morph weights and the mode quadword to VU1 and runs the setup program; no strip |
| 2026-12-01 | `0016E760` | `Mdl_EmitMeshVu1` -> `Mdl_EmitBatchesPerMaterial`, 1 -> 2 | for a mesh without a material: per batch binds the batch's own material (Mdl_BindMaterial), then sends its GIF tag and vertex data and runs the mesh program |
| 2026-12-01 | `0016EB70` | `Mdl_EmitMeshVu1B` -> `Mdl_EmitBatchesCulled`, 1 -> 2 | sends a mesh's batches one packet each, culling each batch by its bounds when the mesh is partly outside, and runs the clipping program for those that need it |
| 2026-12-01 | `0016EF70` | `Mdl_EmitPolys` -> `Mdl_EmitBatches`, 1 -> 2 | sends all batches of a mesh inside the guard band in one packet (GIF tag, vertex data, the mesh program), or only game_settings.only_strip |
| 2026-12-01 | `0016F280` | `Mdl_SetBlendMode` -> `Mdl_SetTestMode`, 1 -> 2 | sets the GS TEST_1 register (alpha test reference, ZTST always or GEQUAL, AFAIL to the frame buffer only) and PABE 0 from the draw mode; no blend register |
| 2026-12-01 | `0016F440` | `Mdl_BindTexture` -> `Mdl_BindMaterial`, 0 -> 2 | sends a material to VU1, sets ALPHA_1 and PABE from it and binds its texture and its sprite's light texture, filling the draw flags |
| 2026-12-01 | `0016F950` | `Tex_LoadArchive` -> `Mdl_Load`, 0 -> 2 | makes a MdlRes from a model file (STAM root chunk) in a model pool and relocates it (Mdl_Relocate); the pool frees the file with the model |
| 2026-12-01 | `0016FB80` | `Tex_LoadAnimated` -> `Mdl_LoadAnimModels`, 0 -> 2 | makes a MdlRes of every STAM chunk under the STOI chunks of an area's file and returns each with its TANI motion table (count and offset), which map_object_all.c stores in MapObjArea.animations |
| 2026-12-01 | `0016FF80` | `Tex_FindAnim` -> `Mdl_FindMotionTable`, 0 -> 2 | returns the offset in the model's file of its TANI chunk, the animation-to-motion table item_object.c reads motion ids from |
| 2026-12-01 | `001710D0` | `Mdl_SetBoneRotation` -> `Mdl_StartMotion`, 0 -> 2 | sets the instance's motion, speed and blend times and starts its frame below 0 by the blend, copying the current pose into both frames' blend_pose; Enemy_PlayMotion calls it with the motion table's id, speed and blend |
| 2026-12-01 | `00171610` | `Mdl_ResetBones` -> `Mdl_CopyOtherFrame`, 0 -> 2 | copies the matrix and base matrix of every bone of the instance's other frame into the current one; resets nothing |
| 2026-12-01 | `00171AF0` | `Mdl_AnimateCur` -> `Mdl_AnimateBones`, 0 -> 2 | Mdl_Animate of a range of bones (start, count) into the current frame |
| 2026-12-01 | `00171B30` | `Mdl_AnimateSel` -> `Mdl_AnimateIntoFrame`, 0 -> 2 | Mdl_Animate of all bones into the frame the argument selects |
| 2026-12-01 | `00171B70` | `Mdl_AnimateWrap` -> `Mdl_AnimateAll`, 0 -> 2 | Mdl_Animate of all bones into the current frame |
| 2026-12-01 | `0019A840` | `Hud_ClearTimers` -> `Hud_ClearPipFades`, 0 -> 2 | zeroes the fade alpha of the 64 attack and 64 magic gauge pips Hud_DrawStatus steps; there is no timer |
| 2026-12-01 | `0019BBE0` | `Hud_DrawShortcuts` -> `Hud_DrawEquipSlot`, 0 -> 2 | draws a HUD element when its id is one of the seven equipment slots' sprite ids (hud_equip_slots), dimmed for an empty slot, pulsing for a worn item, the active hand's weapon brighter |
| 2026-12-01 | `0019BFF0` | `Hud_UpdateShortcuts` -> `Hud_UpdateEquipSprites`, 0 -> 2 | picks the sprite ids of the HUD's equipment slots from the types of the weapons in the right and left hands (equipment slots 0 and 1) |
| 2026-12-01 | `0019C560` | `Hud_UpdateWeaponSlots` -> `Hud_UpdateEquipWear`, 0 -> 2 | sets each of the seven HUD equipment slots' draw mode from its equipped item (hud_equip_slot_ids): 2 empty, 1 below 20% or 5 points of durability, 0 otherwise; all seven slots, not only the weapons |
| 2026-12-01 | `001A3380` | `Storage_Update` -> `Merchant_HandleInput`, 0 -> 2 | moves the merchant menu's cursor over its four entries (BUY, SELL, PUT, DRAW ITEM) and opens the shop screen (menu 0x22) at page cursor + 1, or closes back to the HUD |
| 2026-12-01 | `001A30E0` | `Storage_Draw` -> `Merchant_Draw`, 0 -> 2 | menu 0x1F's draw handler: the merchant menu (labels BUY ITEM, SELL ITEM, PUT ITEM, DRAW ITEM, help text 0x8C + cursor) and the status rings |
| 2026-12-01 | `001A31E0` | `Storage_DrawStatus` -> `Merchant_DrawStatus`, 0 -> 2 | draws the stat, HP/MP and weight rings and the frame of the merchant menu |
| 2026-12-01 | `001A32A0` | `Storage_Open` -> `Merchant_Update`, 0 -> 2 | menu 0x1F's update handler: sets up the entry list on event 0x19, then handles input (Merchant_HandleInput) on 0x16; it does more than open |
| 2026-12-01 | `001A3500` | `StorageProc_Pos` -> `MerchantProc_Pos`, 0 -> 2 | the merchant menu list's place callback (UiAnimList.place): the entry's position against the scroll position |
| 2026-12-01 | `001A3560` | `Storage_GetEntry` -> `Merchant_GetLabel`, 0 -> 2 | returns the label string of merchant menu entry i (merchant_menu_labels: BUY, SELL, PUT, DRAW ITEM), the list's lookup callback |
| 2026-12-01 | `00194F60` | `Ending_OpenLoadMenu` -> `Ending_OpenSaveMenu`, 0 -> 2 | menu 41's update handler: opens menu 10, the save menu's card select (SaveMenu_UpdateCardSelect), with the clear-data flag set (SaveMenu_SetClearData(1)) |
| 2026-12-01 | `00194FC0` | `Ending_StaffRoll` -> `Ending_PlayStaffRoll`, 2 -> 2 | loads the staff roll file, runs Credits_Step over it with STA_SR.ADX playing until it ends, then fades the stream out |
| 2026-12-01 | `001ED9A0` | `Ending_Update` -> `Ending_UpdateText`, 0 -> 2 | menu 36's update handler, the pair of DemoNotice_Draw: fades text 0x190 in, holds it 450 frames, fades it out and goes to menu 4 |
| 2026-12-01 | `001DC900` | `Credits_DrawFrame` -> `PressStart_Draw`, 0 -> 2 | menu 5's draw handler (between the opening movie, menu 4, and the title menu, 6): fades in the title layout's elements and pulses the glow, drawing the list with PressStartProc_DrawPrompt; no credits |
| 2026-12-01 | `001DCC30` | `Credits_Update` -> `PressStart_Update`, 0 -> 2 | menu 5's update handler: a button press goes to the title menu 6 (setting the event's flag b5 when it came in the first 100 frames), and after 1800 idle frames fades the title music out and returns to the opening (menu 4) |
| 2026-12-01 | `001DCE70` | `Credits_DrawBg` -> `PressStart_DrawBg`, 0 -> 1 | draws list 1 of the title layout (3) with PressStartProc_DrawBg after fading in its two alphas; no caller in C (menu 5 draws list 0) |
| 2026-12-01 | `001DCF80` | `CreditsProc_DrawText` -> `PressStartProc_DrawBg`, 0 -> 1 | the draw proc of the title layout's background elements: sprites faded by press_start_bg_alpha, kind 0x64 by press_start_sprite_alpha, kind 0x65 text 0x80, kind 0x66 the pulsing glow with additive blend; option.c uses it too |
| 2026-12-01 | `001DD510` | `TitleProc_DrawPushStart` -> `PressStartProc_DrawPrompt`, 0 -> 2 | the draw proc of the press-start list: kind 0xC8 the pulsing prompt sprite and 0xC9 the text PUSH START, both at the prompt's alpha |
| 2026-12-01 | `001DD650` | `Credits_HandleEvent` -> `PressStart_HandleEvent`, 0 -> 2 | on menu 5's entry event (25) resets the press-start fades and timer and starts the title music STA_TI.ADX |
| 2026-12-01 | `0018E470` | `Loading_SetVisible` -> `Option_SetFirstSetup`, 0 -> 2 | only sets option_first_setup (the option screen then hides its last entry); the title calls it with 1, the pause menu and game over with 0; nothing about loading |
| 2026-12-01 | `0012C0E0` | `Game_IsHudShown` -> `Game_IsPaused`, 3 -> 2 | returns !Hud_IsWorldActive(): set while a menu other than the HUD is up; Gfx_BeginFramePacket advances its two VU1 phase counters only while it is clear, as game_main updates the world only while Hud_IsWorldActive |
| 2026-12-01 | `001A35B0` | `Title_LoadGame` -> `Title_UpdateCardCheck`, 0 -> 2 | the update handler of menu 1, the card check at boot (game_menu starts at 1): reads both ports' card kinds and scans them (Title_ScanCard), picks the port with the options file, opens help.txm 125 / 131 / 132 / 135 "start without saving?" when no card can take a save, then opens menu 3; it loads no game |
| 2026-12-01 | `001A35A0` | `Title_Nop` -> `Title_DrawCardCheck`, 2 -> 2 | the draw handler of menu 1, the card check at boot (Title_UpdateCardCheck); it draws nothing |
| 2026-12-01 | `001A3B60` | `TitleProc_Back` -> `Title_ConfirmStartAnyway`, 0 -> 2 | the handler of the card check's help.txm 125 / 131 / 132 / 135 dialog "start the game anyway?": OK closes it and moves the check to its end (menu 3), cancel closes it and starts the check again |
| 2026-12-01 | `001A3C70` | `Title_ResetOnEvent` -> `Title_UpdateOpening`, 0 -> 2 | the update handler of menu 4, whose draw handler plays the opening movie: on the first frame resets the title menu (Title_Reset) and opens menu 5 |
| 2026-12-01 | `001A3EB0` | `Title_UpdateWrap` -> `Title_UpdateLogo`, 0 -> 2 | the update handler of menu 3, the logo Title_DrawLogo draws; calls Title_StepLogo |
| 2026-12-01 | `001A3EC0` | `Title_HandleEvent` -> `Title_StepLogo`, 0 -> 2 | menu 3's frame: restarts the logo clock on entry, counts it up and opens menu 4 (the opening) after 150 frames or when start is pressed |
| 2026-12-01 | `001A3FB0` | `Title_Draw` -> `TitleMenu_Draw`, 0 -> 2 | the draw handler of menu 6, the title menu (TitleMenu_Update its update handler): shows its swing lists unless it leaves to the options, then runs the list animations and draws the text |
| 2026-12-01 | `001A3CC0` | `Title_DrawLogo` -> `Title_DrawLogo`, 0 -> 1 | the draw handler of menu 3: draws layout 3's list 2 over a dark full-screen rectangle, fading in over 30 frames and out from frame 120 to 150; that the list is a logo is not shown by the code |
| 2026-12-01 | `001A3F80` | `Title_Reset` -> `Title_Reset`, 0 -> 2 | puts the title menu's cursor on NEW GAME and sets the flag that makes it check the card for a save first; menu 4 calls it before the title |
| 2026-12-01 | `001A4010` | `TitleMenu_Update` -> `TitleMenu_Update`, 1 -> 2 | the update handler of menu 6, the title menu: TitleMenu_Open on entry, TitleMenu_Select every frame |
| 2026-12-01 | `001A40A0` | `TitleMenu_Select` -> `TitleMenu_Select`, 1 -> 2 | the title menu's frame: checks the card for a save (the cursor starts on LOAD GAME when there is one), moves the cursor between NEW GAME and LOAD GAME, and on OK leaves to the options as the first setup and then the prologue (menu 7) or to the load menu (menu 9) |
| 2026-12-01 | `001A4420` | `TitleMenu_Open` -> `TitleMenu_Open`, 1 -> 2 | on the title menu's entry event only: resets its state, sets up the NEW GAME / LOAD GAME list animation (TitleMenu_GetLabel) and starts the title music STA_TI.ADX |
| 2026-12-01 | `001A4570` | `Title_CheckSaveData` -> `Title_CheckSaveData`, 1 -> 2 | scans the cards in port 0, then port 1 (SaveSys_SetPort, SaveSys_StartScan, SaveSys_GetFileStates) and returns 2 when one has a save file, 1 when neither has, 0 while busy; the title menu uses it to start on LOAD GAME |
| 2026-12-01 | `001A4930` | `Title_StartNewGame` -> `Title_StartNewGame`, 0 -> 2 | the update handler of menu 7: on entry arms the prologue (Title_PlayPrologue plays it), afterwards calls Game_RequestNewGame and opens menu 18, the HUD |
| 2026-12-02 | `0017CE20` | `MapCmd_WarpPlayer` -> `MapCmd_PushPlayer`, 0 -> 2 | builds a vector from its three float arguments and hands it to Player_Push, which only stores an impulse that the next player update adds to the velocity once |
| 2026-12-02 | `001B8350` | `MapObj_PlayAnimImpl` -> `MapObj_TriggerEx`, 1 -> 2 | starts a type-2 object at rest (status 0 -> 1): plays motion 1 forward or reversed or starts its fade, spawns its contained item the first time and records it in MapState; MapObj_Hit calls it when a hit reaches the node's threshold, as MapObj_TriggerBySwing does for type 4 |
| 2026-12-02 | `001B7CC0` | `MapObj_PlayAnimWrap` -> `MapObj_Trigger`, 0 -> 2 | MapObj_TriggerEx(area, index, 0); the fx procs call it for each object at rest within an effect's radius |
| 2026-12-02 | `001B7CD0` | `MapObj_PlayAnim` -> `MapObj_TriggerById`, 1 -> 2 | MapObj_TriggerEx on the entry whose id % 100 is the script's object id |
| 2026-12-02 | `001B80B0` | `MapObj_StopAnimImpl` -> `MapObj_Reset`, 0 -> 2 | undoes MapObj_TriggerEx on a type-2 object: status 0, visible, alpha 1, clears MapState bit 0 and restores its rest frame or idle motion |
| 2026-12-02 | `001B7C10` | `MapObj_StopAnim` -> `MapObj_ResetById`, 1 -> 2 | MapObj_Reset on the entry whose id % 100 is the script's object id |
| 2026-12-02 | `0017DEA0` | `MapCmd_StartObjectAnim` -> `MapCmd_TriggerObject`, 2 -> 2 | calls MapObj_TriggerById(arg 0, arg 1) |
| 2026-12-02 | `0017DEB0` | `MapCmd_StopObjectAnim` -> `MapCmd_ResetObject`, 2 -> 2 | calls MapObj_ResetById(arg 0, arg 1) |
| 2026-12-02 | `001B9360` | `Chest_CheckOpen` -> `MapObj_OpenFacingChest`, 0 -> 1 | for the type-5 object the player faces: plays motion 10 and records it opened the first time, shows message 0xCA when it was emptied or its item cannot be obtained (0xCC when it cannot be carried), else spawns the item at it and returns it as Player_TryPickup's pickup target |
| 2026-12-02 | `001BC7A0` | `Hud_DrawWarning` -> `Hud_DrawStatusTint`, 0 -> 2 | Hud_DrawOverlay passes the worst status and its level; each status (0 Poison, 1 Paralyze, 3 Gravity, 4 Curse, 5 Seal, 7 overweight) picks a colour drawn over the whole screen, pulsing every 60 or 20 frames by level |
| 2026-12-02 | `001C9B60` | `Player_GetBodyState` -> `Player_GetCtl`, 1 -> 2 | returns &player_actor->body->ctl, the player's ActorCtl, or NULL; the static inline copy in actor.h that carried this name is now Player_GetCtlInline |
| 2026-12-02 | `0017DB40` | `MapCmd_SetCameraParams` -> `MapCmd_ShakeCamera`, 2 -> 2 | passes its four float arguments to Camera_StartShake (amplitudes x and y, decay, frames) |
| 2026-12-02 | `001D9990` | `Bgm_UpdateWrap` -> `Bgm_TickWrap`, 0 -> 1 | its body is a call of Bgm_Tick |
| 2026-12-02 | `001BBCC0` | `Hud_DrawHitMarkers` -> `Hud_DrawSplatter`, 1 -> 2 | draws the two hud_splats as quads of the player's textures DM_09 and DM_10 at their random offsets, scales and flips, fading them out, and for the first frames tints the whole screen in their colour |
| 2026-12-02 | `001BC0E0` | `Hud_UpdateHitMarkers` -> `Hud_UpdateSplatter`, 2 -> 2 | counts each splat's delay, then its life down, sinking it on screen by life / drift_start a frame; game_main calls it every frame |
| 2026-12-02 | `001BC170` | `Hud_StartHitMarkers` -> `Hud_StartSplatter`, 2 -> 2 | starts both splats (life 60, staggered delay) at random offsets near the screen centre with random scales of 1.5 to 3 and random flips, in the colour given |
| 2026-12-02 | `001BC320` | `Hud_AddHitMarker` -> `Hud_AddSplatter`, 1 -> 2 | Combat_ApplyDamage (by a damage-based chance) and Enemy_BreakPart (at the severed bone) call it with the creature's splatter_kind; starts the splatter in hud_splatter_colors[kind] when the point is within 400 units and 40 degrees of the view and the player is not in water; kinds 6 and 8 have none |
| 2026-12-02 | `0013E260` | `Enemy_GetHitMarker` -> `Enemy_GetSplatterKind`, 2 -> 2 | returns EnemyState.splatter_kind, which picks the screen splatter's colour (Hud_AddSplatter) and the variant of hit effects 0x1F2/0x1F3 (Combat_UpdateProjectile) |
| 2026-12-02 | `001452C0` | `EnemyCmd_SetHitMarker` -> `EnemyCmd_SetSplatterKind`, 2 -> 2 | script command: stores its argument in the owner's EnemyState.splatter_kind (see Enemy_GetSplatterKind) |
| 2026-12-02 | `00157620` | `Weather_GetState` -> `WaterWarp_GetColor`, 0 -> 2 | returns screen_effects.water_warp.color, the tint WaterWarp_Draw multiplies by 128 into its vertex colour |
| 2026-12-02 | `00157630` | `Weather_Draw` -> `WaterWarp_Draw`, 0 -> 2 | draws the frame back over itself through a 7x10 grid of quads whose texture coordinates are displaced by the blended grid points, tinted by WaterWarp.color; ScreenFx_DrawAll calls it while flags.water_warp is set |
| 2026-12-02 | `00157D50` | `Weather_Update` -> `WaterWarp_Update`, 0 -> 2 | moves each inner point of both 8x11 grids toward the mean of its four neighbours (a spring mesh), advances the blend t and, past 1, copies grid 1 into grid 0 and resets grid 1 |
| 2026-12-02 | `00157FE0` | `Weather_ResetGrid` -> `WaterWarp_ResetGrid`, 2 -> 2 | zeroes the velocities of one 8x11 grid of the water warp and scatters its inner points randomly, the border at 0 |
| 2026-12-02 | `00159500` | `ScreenFx_EnableWeather` -> `ScreenFx_EnableWaterWarp`, 0 -> 2 | sets flags.water_warp (resetting both grids when it turns on) and returns the warp's colour; its only caller, PlayerProc_UpdateMove, passes 1 while Player_CheckInWater holds and 0 otherwise |
| 2026-12-02 | `0017CBA0` | `MapCmd_GetWeather` -> `MapCmd_AccessWaterWarpColor`, 0 -> 2 | map script command: mode 0 writes the three arguments into the water warp's colour (WaterWarp_GetColor), any other mode reads it into the three output arguments |
| 2026-12-02 | `001A9EC0` | `Bestiary_WasKilled` -> `Bestiary_WasKilled`, 1 -> 2 | tests bit 1 of the creature's BestiaryEntry, which only EnemyCmd_RegisterKill sets, and the creature scripts on the disc run that command only in the death event 0x2017 (Enemy_Kill); the databook lists, names, shows the stats of and counts only these creatures |
| 2026-12-02 | `001A9F10` | `Bestiary_MarkKilled` -> `Bestiary_MarkKilled`, 1 -> 2 | sets bit 1 of the creature's BestiaryEntry; its one caller, EnemyCmd_RegisterKill, runs only in the creature scripts' death event 0x2017 (EnemyScr_OnDeath, from Enemy_Kill) |
| 2026-12-02 | `001A9F60` | `Bestiary_WasSeen` -> `Bestiary_WasFought`, 1 -> 2 | tests bit 0 of the creature's BestiaryEntry, which EnemyCmd_RegisterFight sets in the scripts' hit events and EnemyCmd_RegisterKill on death; only EnemyCmd_RegisterFight calls it, and it discards the result |
| 2026-12-02 | `001A9FA0` | `Bestiary_MarkSeen` -> `Bestiary_MarkFought`, 1 -> 2 | sets bit 0 of the creature's BestiaryEntry; EnemyCmd_RegisterFight runs it in the creature scripts' events 0x200B (the creature lands a hit, EnemyScr_HitLanded) and 0x200C (it is hit, EnemyScr_OnHit), EnemyCmd_RegisterKill on death |
| 2026-12-02 | `00144FC0` | `EnemyCmd_RegisterKill` -> `EnemyCmd_RegisterKill`, 0 -> 2 | enemy command 26: Bestiary_MarkFought and Bestiary_MarkKilled for the owner's type; 70 of the 74 creature scripts on the disc run it, all in the handler of the death event 0x2017 (EnemyScr_OnDeath) |
| 2026-12-02 | `00145010` | `EnemyCmd_RegisterSeen` -> `EnemyCmd_RegisterFight`, 0 -> 2 | enemy command 25: Bestiary_MarkFought for the owner's type; 73 of the 74 creature scripts on the disc run it, all in the handlers of events 0x200B (it lands a hit) and 0x200C (it is hit) |
| 2026-12-02 | `00135E30` | `Combat_ResolveHit` -> `Combat_ChooseActionByMode`, 1 -> 2 | zeroes the four outputs and runs mode 0 Combat_ChooseAction (the scored choice) or mode 1 Combat_ChooseHomeAction (by the distance from home); its one caller is the script command EnemyCmd_ChooseActionByMode |
| 2026-12-02 | `00132BA0` | `Combat_ApplyHitEffect` -> `Combat_ChooseHomeAction`, 0 -> 1 | mode 1 of Combat_ChooseActionByMode: classes EnemyState.home_extent (<= 0.1, <= 0.5, more) and by the motion set's action flags picks motion 3 variant 0 or 1 or none, then starts it with Enemy_SelectMotion like Combat_ChooseAction; nothing about a hit |
| 2026-12-02 | `00143C70` | `EnemyCmd_ResolveHit` -> `EnemyCmd_ChooseActionByMode`, 0 -> 2 | script command: Combat_ChooseActionByMode for the owner with mode arg 0 and the four result arguments 1-4 |
| 2026-12-02 | `001DA720` | `Se_ApplySfx` -> `Se_ApplyEffect`, 2 -> 2 | copies SeState.effects[i] (the SPU effect settings Se_RegisterEffect stored from the area's SEEa chunk) into entry 4 and sends entry 4 to the sound driver (command 0x400800); Snd_Update calls it with snd_state.effect while effect_pending; no volume is involved |
| 2026-12-02 | `001DA7D0` | `Se_FreeSfx` -> `Se_FreeEffect`, 2 -> 2 | marks SeState.effects[i] free (id = -1) and flushes the cache; Snd_LoadBank frees the area's previous settings with it before registering the new ones |
| 2026-12-02 | `001DA840` | `Se_RegisterSfx` -> `Se_RegisterEffect`, 0 -> 2 | stores a map bank's SEEa values in the first free SeState.effects entry as an sceSdEffectAttr-shaped record (mode with 0x100, depth_l, depth_r, delay, feedback) and returns its index, -2 when all four are taken |
| 2026-12-02 | `001D3BF0` | `Mc_StepGetInfo` -> `Mc_PollGetInfo`, 3 -> 2 | one step of sceMcGetInfo + sceMcSync for a port/slot on the caller's step counter (a second try after a failed call), storing the result in McState.res; Mc_StepWriteChecked and Mc_StepReadChecked call it, Mc_Update never runs it as a command |
| 2026-12-02 | `001D3E30` | `Mc_StepCheck` -> `Mc_StepGetInfo`, 3 -> 3 | command 3 of Mc_Update (started by Mc_StartGetInfo): sceMcGetInfo + sceMcSync into McState's type, free, format and res slots of the port/slot |
| 2026-12-02 | `001D69B0` | `Mc_StartWriteChecked` -> `Mc_StartWriteChecked`, 1 -> 3 | sets cmd 5 with the name, buffer and size, which Mc_Update runs as Mc_StepWriteChecked (Mc_PollGetInfo, sceMcGetDir, sceMcOpen for create/write) |
| 2026-12-02 | `001D6A18` | `Mc_StartReadChecked` -> `Mc_StartReadChecked`, 1 -> 3 | sets cmd 6 with the name, buffer and size, which Mc_Update runs as Mc_StepReadChecked (Mc_PollGetInfo, sceMcOpen for read) |
| 2026-12-02 | `001D6A80` | `Mc_StartWrite` -> `Mc_StartWrite`, 1 -> 3 | sets cmd 7 with the name, buffer and size, which Mc_Update runs as Mc_StepWrite (sceMcOpen for create/write, sceMcWrite, sceMcClose) |
| 2026-12-02 | `001D6AE8` | `Mc_StartCopyFile` -> `Mc_StartCopyFile`, 1 -> 3 | sets cmd 8 with the card name and the host path, which Mc_Update runs as Mc_StepCopyFile (sceRead of the host file, sceMcWrite to the card) |
| 2026-12-02 | `001438F0` | `EnemyCmd_IsNewGamePlus` -> `EnemyCmd_GetNewGamePlus`, 2 -> 2 | script command: stores Save_GetNewGamePlus (0, 1 or 2) in result arg 0, the same body as MapCmd_GetNewGamePlus |
| 2026-12-02 | `001450F0` | `EnemyCmd_KillNow` -> `EnemyCmd_KillNoCause`, 1 -> 2 | script command: Enemy_Kill(owner, 0xFF), the cause no attacker type uses; EnemyCmd_KillWithCause passes arg 0 instead |
| 2026-12-02 | `00144360` | `EnemyCmd_Kill` -> `EnemyCmd_KillWithCause`, 1 -> 2 | script command: Enemy_Kill(owner, arg 0), the cause the death event 0x2017 receives |
| 2026-12-02 | `001455B0` | `EnemyCmd_FadeScreen` -> `EnemyCmd_SetOverlayAlpha`, 2 -> 2 | script command: hands Menu_SetOverlayColor black with alpha 256 times its argument, once; Menu_Draw lays that colour over the whole screen while the alpha is above 0; it does not fade by itself |
| 2026-12-02 | `0014DB10` | `Task_Register` -> `Res_RegisterPoller`, 0 -> 2 | stores a function in the next free res_pollers slot (Res_Init hands the table to Task_SetPollers); the image loader, item models, map SE, enemy manager and map stream register their per-frame steps with it |
| 2026-12-02 | `001CC0C0` | `Inventory_CountItem` -> `Inventory_CanObtain`, 0 -> 2 | 1 while the player's held, stocked and deposited count (with the flag also MapState_CountItem's lying copies) is under the item's max_count, or for an item without max_count while none is held anywhere; enemy drops, map items and chests test it |
| 2026-12-02 | `001A9410` | `Game_GetFlag54b6` -> `Game_IsSplatterEnabled`, 0 -> 2 | returns GameSettings.splatter_enabled, which only Game_Boot sets (to 1); while it is clear Hud_AddSplatter and Hud_DrawSplatter do nothing and Combat_UpdateProjectile skips effects 0x1F2-0x24B, the two splatter triggers and their 9 x 10 variants (0x1F4-0x1FB + splatter kind * 10) |
| 2026-12-02 | `0017A640` | `MapCmd_SetFlag2034` -> `MapCmd_SetUnusedByte`, 0 -> 2 | script command (the last of map_cmd_table): stores byte arg 0 in map_cmd_unused_byte, which no code reads |
| 2026-12-02 | `001D2A40` | `Attack_IsActive` -> `Attack_IsEnemy1Class`, 0 -> 1 | a non-player actor (id != 0) whose def's move.unk_1D.b2 is clear: the actors Attack_TraceProjectile lets a particle hit only when one of its hit rules has enemy_1 (mask 2); nothing tests activity |
| 2026-12-02 | `001D2A20` | `Attack_GetFlagB2` -> `Attack_IsEnemy3Class`, 0 -> 1 | returns the def's move.unk_1D.b2, the actor class that hit-rule bit enemy_3 (mask 8) selects in Attack_TraceProjectile and Attack_SpawnHitEffect; the bit is clear in every creature def on the disc, so the data does not say what the class is |
| 2026-12-02 | `001B4100` | `Map_UpdateFog` -> `Map_BuildLights`, 0 -> 2 | rebuilds area->lights[i] from each of the area's light definitions (ltd[i]) with Light_BuildModelLights; the light-definition script commands call it after an edit, and game_main for both areas; nothing in it is fog |
| 2026-12-02 | `001B40B0` | `Map_ApplyFogScale` -> `Map_ApplyCullFar`, 2 -> 2 | passes the area's MapSys.cull_far to Gfx_SetCullFar (the distance beyond which the GsPkt sphere test rejects a model), as Map_Draw does, and does nothing else |
| 2026-12-02 | `00144A00` | `EnemyCmd_HoldItem` -> `EnemyCmd_RunGiveItem`, 3 -> 3 | script command: steps the player's give (Player_StepGiveItem) and, when none is running, starts one (Player_StartGiveItem) with item arg 0 and count arg 1 in front of, above and beside the actor by args 3-5; result arg 2 is 0 while it runs, 1 when it is done or could not start |
| 2026-12-02 | `00144BE0` | `EnemyCmd_PlaceItem` -> `EnemyCmd_RunReceiveItem`, 3 -> 3 | script command: steps the player's receive (Player_StepReceiveItem) and, when none is running, starts one (Player_StartReceiveItem) with item arg 0 in front of, above and beside the actor by args 2-4; result arg 1 is 0 while it runs, 1 when it is done or could not start |
| 2026-12-02 | `0019A790` | `Hud_IsWorldActive` -> `Hud_IsWorldActive`, 1 -> 2 | returns hud_world_active, which Hud_Update sets while the HUD menu idles (event 0x16) and clears whenever it switches to another menu (pausing the sound channels); after Hud_Reset, whether the HUD menu 0x12 is current; game_main updates and draws the world only while it is set, and Game_IsPaused is its negation |
| 2026-12-02 | `001D7D58` | `Pad_SetRumbleLarge` -> `Pad_SetRumbleSmall`, 2 -> 2 | writes the level to act[0] while the port's small_rumble_enabled is set (Input_Poll sets it every frame); act[0] is the actuator Pad_SetRumble switches only on or off (and leaves alone while small_rumble_enabled is set), the DualShock's small motor |
| 2026-12-02 | `0015FD90` | `Vibe_StartA` -> `Vibe_StartLarge`, 0 -> 2 | starts a rumble on motor 1, which Vibe_Update sums, scales to 0-255 and hands to Pad_SetRumble for act[1], the graded large motor; the callers give it the larger amplitudes (50 against 5 or 10) |
| 2026-12-02 | `0015FE20` | `Vibe_StartB` -> `Vibe_StartSmall`, 0 -> 2 | starts a rumble on motor 0, which Vibe_Update hands to Pad_SetRumbleSmall for act[0], the on/off small motor |
| 2026-12-02 | `001ED850` | `Ending_DrawText` -> `DemoNotice_Draw`, 0 -> 2 | menu 36's draw handler: draws layout list 14 and text 0x190 (help.txm 400, the demo version's disclaimer) at demo_notice_alpha |
| 2026-12-02 | `001ED9A0` | `Ending_UpdateText` -> `DemoNotice_Update`, 2 -> 2 | menu 36's update handler, the pair of DemoNotice_Draw: fades text 0x190 (the demo disclaimer) in, holds it 450 frames, fades it out and goes to menu 4 |
| 2026-12-02 | `001EDAD0` | `Ending_Draw` -> `DemoEnd_Draw`, 0 -> 2 | menu 37's draw handler: a black overlay at demo_end_fade_alpha, then layout list 15 and text 0x191 (help.txm 401, which says the game continues in the retail version) |
| 2026-12-02 | `001EDCC0` | `Ending_HandleEvent` -> `DemoEnd_Update`, 0 -> 2 | menu 37's update handler, the pair of DemoEnd_Draw: stops the sound, plays STA_GO.ADX, fades to black, fades text 0x191 in, holds it 450 frames, fades it out, stops the stream and sets the event's exit_demo flag |
| 2026-12-02 | `001B9360` | `MapObj_OpenFacingChest` -> `MapObj_SearchFacingCorpse`, 1 -> 1 | for the type-5 object the player faces: plays its motion 10 the first time, shows message 0xCA (help.txm 202, that it is dead) once it was emptied or its item cannot be obtained and 0xCC when it cannot be carried, else spawns its item at the object and returns it as Player_TryPickup's target; nothing opens |
| 2026-12-02 | `0017DF20` | `MapCmd_MoveMapItem` -> `MapCmd_TestOrMoveItem`, 1 -> 2 | mode arg 0: 0 stores Save_TestItemBit(arg 1), the found bit the databook reads; 1 offsets map item arg 2 of area arg 1 (ItemObj_OffsetAll) by args 4, 9, 10 and sets it with ItemMdl_SetTransform, storing the result in arg 5 |
| 2026-12-02 | `00147E90` | `Proj_Update` -> `Proj_InitHoming`, 0 -> 2 | the init of particle procedure 27 (fx_proc_table): ends the particle unless its owner is valid, takes the start yaw from the owner's bone param_vec.y, sets work.x from params[1] and runs one Proj_UpdateHoming step; Proj_UpdateHoming is the slot's update |
| 2026-12-02 | `001475F0` | `Proj_AttachToBoneB` -> `Proj_InitAttachToBone`, 0 -> 2 | the init of particle procedure 28: the same body as its update Proj_AttachToBone (the particle placed at its node's sample point on the owner's bone params[0]) |
| 2026-12-02 | `0014C0E0` | `FxProc_AttachRotatedB` -> `FxProc_InitAttachRotated`, 0 -> 2 | the init of particle procedure 10: the same body as its update FxProc_AttachRotated (the offset param_vec turned by the player's rotation matrix) |
| 2026-12-02 | `00196CB0` | `DbCharProc_Pos` -> `DbCharProc_Place`, 0 -> 2 | the creature page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `00198100` | `DbItemProc_Pos` -> `DbItemProc_Place`, 0 -> 2 | the item page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `00199110` | `DbMapProc_Pos` -> `DbMapProc_Place`, 0 -> 2 | the map page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `0019A6A0` | `EquipProc_Pos` -> `EquipProc_Place`, 0 -> 2 | the equipment menu list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `0019DE90` | `ItemMenuProc_Pos` -> `ItemMenuProc_Place`, 0 -> 2 | the item menu list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `001A2FF0` | `ShopProc_Pos` -> `ShopProc_Place`, 0 -> 2 | the shop lists' place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| 2026-12-02 | `001A3500` | `MerchantProc_Pos` -> `MerchantProc_Place`, 2 -> 2 | the merchant menu list's place callback (UiAnimList.place): the entry's position against the scroll position |
| 2026-12-02 | `00187080` | `Menu_DrawSwingList0` -> `Menu_DrawSwingBottomRight`, 2 -> 2 | draws the res.mnu frame piece by where it sits (list 0, MENU_SWING_BOTTOM_RIGHT) [guess] |
| 2026-12-02 | `00186FD0` | `Menu_DrawSwingList1` -> `Menu_DrawSwingLeft`, 2 -> 2 | draws the res.mnu frame piece by where it sits (list 1, MENU_SWING_LEFT) [guess] |
| 2026-12-02 | `00186F20` | `Menu_DrawSwingList2` -> `Menu_DrawSwingTopLeft`, 2 -> 2 | draws the res.mnu frame piece by where it sits (list 2, MENU_SWING_TOP_LEFT) [guess] |
| 2026-12-02 | `00186E70` | `Menu_DrawSwingList3` -> `Menu_DrawSwingTopRight`, 2 -> 2 | draws the res.mnu frame piece by where it sits (list 3, MENU_SWING_TOP_RIGHT) [guess] |
| 2026-12-02 | `0013BA70` | `Actor_IsFlag1Clear` -> `Actor_IsPartIntact`, 1 -> 2 | returns !part->part_flags.broken; projectiles skip broken parts |
| 2026-12-05 | `00140480` | `EnemyScr_Event2026` -> `EnemyScr_GetTargeting`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_TARGETING (0x2026), Enemy_UpdateAI's hit-angle targeting |
| 2026-12-05 | `00140770` | `EnemyScr_Event2025` -> `EnemyScr_GetActionBias`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_ACTION_BIAS (0x2025), Combat_ChooseAction's per-action bias |
| 2026-12-05 | `001409A0` | `EnemyScr_Event2024GetMove` -> `EnemyScr_GetMoveCmdAlt`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOVE_CMD_ALT (0x2024), Enemy_ExecMoveCmd's alt_events variant |
| 2026-12-05 | `00140CB0` | `EnemyScr_Event2023` -> `EnemyScr_GetGroundHeight`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_GROUND_HEIGHT (0x2023), the height mode, max step and dy of a move |
| 2026-12-05 | `00140DE0` | `EnemyScr_Event2022` -> `EnemyScr_DeathEnd`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_DEATH_END (0x2022), the death fade ended and the actor is removed |
| 2026-12-05 | `00140E50` | `EnemyScr_Event2021` -> `EnemyScr_IsAlwaysActive`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_ALWAYS_ACTIVE (0x2021), nonzero skips Enemy_CheckOutOfRange |
| 2026-12-05 | `00140EF0` | `EnemyScr_Event2020` -> `EnemyScr_IsHidden`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_HIDDEN (0x2020), nonzero keeps the actor hidden |
| 2026-12-05 | `001411F0` | `EnemyScr_Event2018` -> `EnemyScr_CameraFocus`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_CAMERA_FOCUS (0x2018), the actor became the camera's focus |
| 2026-12-05 | `00141260` | `EnemyScr_Event2017OnDeath` -> `EnemyScr_OnDeath`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_DEATH (0x2017), Enemy_Kill's cause of death |
| 2026-12-05 | `001412E0` | `EnemyScr_Event2016` -> `EnemyScr_MotionEndAlt`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOTION_END_ALT (0x2016), Enemy_UpdateMotion while alt_events is set |
| 2026-12-05 | `00141510` | `EnemyScr_Event2015` -> `EnemyScr_Notify`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_NOTIFY (0x2015), MapCmd_NotifyEnemies and the proximity trigger |
| 2026-12-05 | `00141610` | `EnemyScr_Event2014` -> `EnemyScr_Talk`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_TALK (0x2014), the examine trigger: may the actor be talked to |
| 2026-12-05 | `001416B0` | `EnemyScr_Event2013GetMove` -> `EnemyScr_GetMoveCmd`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOVE_CMD (0x2013), Enemy_ExecMoveCmdInt's move command |
| 2026-12-05 | `001419C0` | `EnemyScr_Event2012` -> `EnemyScr_Update`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_UPDATE (0x2012), the actor's per-frame update, before the motion |
| 2026-12-05 | `00141A50` | `EnemyScr_Event2011GetWeights` -> `EnemyScr_GetSightWeights`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_SIGHT_WEIGHTS (0x2011), enemy target sensing's sight weights |
| 2026-12-05 | `00141DA0` | `EnemyScr_Event2010` -> `EnemyScr_MotionSetChanged`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOTION_SET_CHANGED (0x2010), a broken part switched the motion set |
| 2026-12-05 | `00141E10` | `EnemyScr_Event200F` -> `EnemyScr_AIUpdate`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_AI_UPDATE (0x200F), Enemy_UpdateAI's target, distance, angle and dt |
| 2026-12-05 | `00142010` | `EnemyScr_Event200E` -> `EnemyScr_PartBroken`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_PART_BROKEN (0x200E), Enemy_BreakPart's broken part |
| 2026-12-05 | `00142090` | `EnemyScr_Event200DGetStats` -> `EnemyScr_GetStatScale`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_STAT_SCALE (0x200D), Enemy_ScaleStats's physical and magic scale factors |
| 2026-12-05 | `00142320` | `EnemyScr_Event200COnHit` -> `EnemyScr_OnHit`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_HIT_TAKEN (0x200C), the target was hit |
| 2026-12-05 | `001423E0` | `EnemyScr_Event200B` -> `EnemyScr_HitLanded`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_HIT_LANDED (0x200B), the attacker's hit landed |
| 2026-12-05 | `00142470` | `EnemyScr_Event2009Move` -> `EnemyScr_Move`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOVE (0x2009), Enemy_TryStartMoveMotion |
| 2026-12-05 | `00142530` | `EnemyScr_Event2005Turn` -> `EnemyScr_Turn`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_TURN (0x2005), Enemy_TryStartTurnMotion |
| 2026-12-05 | `001425F0` | `EnemyScr_Event2004Attack` -> `EnemyScr_Attack`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_ATTACK (0x2004), Enemy_TryStartAttackMotion |
| 2026-12-05 | `001426C0` | `EnemyScr_Event2003React` -> `EnemyScr_React`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_REACT (0x2003), Enemy_TryStartReactMotion |
| 2026-12-05 | `00142780` | `EnemyScr_Event2002` -> `EnemyScr_MotionEnd`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_MOTION_END (0x2002), Enemy_UpdateMotion's motion ended |
| 2026-12-05 | `00142820` | `EnemyScr_Event2001` -> `EnemyScr_CanHit`, 1 -> 1 | the handler for SCRIPT_EVENT_ENEMY_CAN_HIT (0x2001), Combat_CanHit: may the attacker hit this target |
| 2026-12-06 | `0013EB40` | `Enemy_SetUnk0Bit7` -> `Enemy_SetAltEvents`, 1 -> 1 | stores EnemyState.alt_events, the flag Enemy_ExecMoveCmd's move command and EnemyScr_MotionEndAlt's motion end read |
| 2026-12-06 | `0013EB60` | `Enemy_GetUnk0Bit7` -> `Enemy_GetAltEvents`, 1 -> 1 | returns EnemyState.alt_events |
| 2026-12-06 | `0013EE90` | `Enemy_SetUnk5A1Bit5` -> `Enemy_SetBusy`, 1 -> 1 | stores Actor.busy, one of the three flags Enemy_IsBusy ors |
| 2026-12-06 | `0013EC80` | `Enemy_GetPartFlagS` -> `Enemy_IsPartFatal`, 0 -> 0 | returns ActorPartDef.fatal_when_broken, which Combat_ApplyDamage checks when the part takes a hit |
| 2026-12-06 | `00143BB0` | `EnemyCmd_SetUnk5A1Bit5` -> `EnemyCmd_SetBusy`, 1 -> 1 | script command: Enemy_SetBusy |
| 2026-12-06 | `001450E0` | `EnemyCmd_SetUnk0Bit7` -> `EnemyCmd_SetAltEvents`, 1 -> 1 | script command: Enemy_SetAltEvents |

## Functions

| address | name | certainty | evidence |
| --- | --- | ---: | --- |
| `00128210` | Pool_Compact | 2 |  |
| `00128460` | Pool_PlanCompact | 1 |  |
| `00128580` | Pool_Free | 2 |  |
| `001285C0` | Pool_Realloc | 2 |  |
| `00128830` | Pool_GetBlockUsable | 1 |  |
| `001288C0` | Pool_Alloc | 3 |  |
| `00128A60` | Pool_Init | 2 |  |
| `00128D10` | Game_InitSaveIcon | 1 |  |
| `00128E80` | Mem_LayoutRegions | 1 |  |
| `00128F10` | Mem_Init | 2 |  |
| `00129030` | Snd_InitWrap | 2 |  |
| `00129040` | Gfx_InitDisplay | 2 |  |
| `00129400` | Sys_InitHardware | 3 |  |
| `001294A0` | Mtx_BuildProjection | 2 |  |
| `001296C0` | Camera_UpdateView | 1 |  |
| `00129EE0` | Mdl_InitMaterial | 2 | clears a 0x40 MdlMaterial and gives it the default values (0x1000 in its sixteen halfwords, ALPHA fields 0/1/2/1 with FIX 0x80, no texture, no sprite); Game_StartSession fills mdl_override_material with it |
| `0012A070` | Frame_RenderGame | 1 |  |
| `0012A520` | Frame_UpdateGame | 1 |  |
| `0012AA30` | Game_Shutdown | 0 |  |
| `0012AB40` | Frame_FlushN | 1 |  |
| `0012AC00` | Loading_Loop | 0 |  |
| `0012B120` | Game_StartSession | 0 |  |
| `0012B350` | Game_MainLoop | 2 |  |
| `0012B550` | Frame_Flush | 0 |  |
| `0012B600` | Frame_RenderLoading | 0 |  |
| `0012B8E0` | Game_MenuLoop | 2 | main's loop for the menus (title and the like): opens Menu_Open(the requested menu), then runs frames of input, sound, camera and Frame_RenderLoading with no map or actor update until a request ends it |
| `0012BC80` | Game_Boot | 2 |  |
| `0012BF40` | main | 3 |  |
| `0012C020` | Game_GetBusy | 0 |  |
| `0012C030` | Game_SetBusy | 1 |  |
| `0012C040` | Game_RequestTitle | 0 |  |
| `0012C070` | Game_RequestExit | 0 |  |
| `0012C0A0` | Game_RequestLoadedGame | 2 | the menu calls it after Save_ParseOptions and Save_ParseGameImage of a loaded save: sets game_from_save (Loading_Loop applies the save, Game_StartSession takes the save's location) and skips the menu loop, menu 0x12 |
| `0012C0C0` | Game_RequestNewGame | 1 | the title calls it: clears game_from_save, so Game_StartSession calls Save_StartNewGame, and lets main run the menu loop with menu 0x12 before the game loop |
| `0012C0E0` | Game_IsPaused | 2 | returns !Hud_IsWorldActive(): set while a menu other than the HUD is up; Gfx_BeginFramePacket advances its two VU1 phase counters only while it is clear, as game_main updates the world only while Hud_IsWorldActive |
| `0012C110` | Game_TryRequestEvent | 0 |  |
| `0012C1A0` | Snd_LoadBankWrap | 1 |  |
| `0012C1B0` | Snd_CountActiveVoices | 1 |  |
| `0012C210` | SndCh_StopAllUnlooped | 1 |  |
| `0012C260` | SndCh_ResumePaused | 1 |  |
| `0012C2C0` | SndCh_PauseAll | 1 |  |
| `0012C320` | Snd_StopAll | 1 |  |
| `0012C380` | Snd_Shutdown | 1 |  |
| `0012C400` | Snd_IsBankLoaded | 2 | returns the loaded flag of bank group i (0 to 3), which the bank loader sets when a group's bank is in and the cancel and request paths clear; Snd_PlaySe refuses a sound whose group's flag is clear |
| `0012C430` | Snd_SetBgmBankRequested | 2 | sets the flag that makes Snd_RequestMapBgmBank do nothing until the area group changes (Snd_UpdateArea clears it); it mutes nothing |
| `0012C440` | SndCh_OffsetPositions | 1 |  |
| `0012C4D0` | Snd_UpdateArea | 2 | when the player's area id / 10 changes it unregisters the old area SE set, cancels groups 1 and 2, requests the new map SE file and the area's sfx; when the area id changes it respawns the area's emitters; returns 1 or 2 for those cases |
| `0012C6B0` | Snd_QueuePortVolume | 2 | Sets the flag on which Snd_Update, once Se_GetFlag reports the driver idle, sends se_volume to all four ports and resets se_volume to 0x7F; the options menu calls it right after Snd_SetSeVolume. |
| `0012C6C0` | Snd_SetAllPortVolume | 0 |  |
| `0012C720` | Snd_SetSeVolume | 1 |  |
| `0012C730` | Snd_SetBgmVolume | 1 |  |
| `0012C790` | Snd_SetBankArea | 2 | stores the area id of the map SE file just loaded (MapSe passes the same id to Snd_RequestMapSeBank); Snd_RequestMapBgmBank compares the player's area with it |
| `0012C7A0` | Snd_SetBank2Offset | 2 | stores its argument as snd_bank_load_0022F040[2].offset |
| `0012C7B0` | Snd_SetBank1Offset | 2 | stores its argument as snd_bank_load_0022F040[1].offset (the image loader passes the offset of a bank inside the loaded file) |
| `0012C7C0` | Snd_UpdateBankLoad | 2 | steps the loading of the requested bank groups 3, 1 and 2 in turn (register the set, then SndBank_LoadStep or SndBank_TransferStep until done) and sets each group's loaded flag; the game loop waits on it after an area load |
| `0012D650` | Snd_Update | 1 |  |
| `0012DA60` | Snd_SetOutputMode | 1 |  |
| `0012DA80` | Snd_CancelHandBank | 2 | Snd_CancelBankLoad(3): group 3 is the bank Snd_RequestHandBank takes from the held item's model; the player code calls it when the held item changes |
| `0012DA90` | Snd_RequestHandBank | 1 | finds the SNDa chunk under STSE in the model file of the item object the player holds (ActorCtl + 0x3C0 or + 0x3C4 by the active-hand bit), stores its offset as bank group 3's and requests group 3 |
| `0012DD10` | Snd_RequestMapSeBank | 2 | marks bank group 1 (the area's SE bank, from the map SE file MapSe loads) for loading after cancelling its current load, and records the area id / 10 the bank belongs to; MapSe's step calls it once the file is in |
| `0012DE00` | Snd_RequestMapBgmBank | 2 | marks bank group 2 for loading, once, when the player's area is the one whose map SE file is loaded; Snd_UpdateBankLoad loads group 2 through SndBank_TransferStep, which hands it to Bgm_Play |
| `0012DEE0` | Snd_LoadSystemBank | 1 |  |
| `0012DF90` | Snd_Init | 2 |  |
| `0012E3C0` | Snd_LoadBank | 1 |  |
| `0012E640` | SndBank_RegisterSet | 0 |  |
| `0012E6B0` | SndBank_LoadStam | 1 |  |
| `0012E730` | SndCh_StopGroup | 1 |  |
| `0012E810` | SndBank_UnregisterSet | 2 | sets the SndSeDef of every sound id the block lists back to -1 and clears the group's registered flag: the reverse of SndBank_ParseHeader; it uploads nothing |
| `0012E8F0` | SndBank_ParseHeader | 1 |  |
| `0012EA00` | SndBank_TransferStep | 0 |  |
| `0012ED60` | SndBank_LoadStep | 1 |  |
| `0012EF40` | SndBank_IopTransferA | 0 |  |
| `0012F0F0` | SndBank_IopTransferB | 0 |  |
| `0012F3A0` | SndBank_IopTransferC | 0 |  |
| `0012F550` | Snd_CancelBankLoad | 2 | clears group i's loaded flag and its request and load-in-progress bits in snd_load (resetting the upload when the load had started) and recomputes the pending flag; nothing about streams |
| `0012F640` | SndEmit_StopAllA | 1 |  |
| `0012F6E0` | SndEmit_SetEnabled | 0 |  |
| `0012F6F0` | SndEmit_Update | 1 |  |
| `0012F7E0` | SndEmit_OffsetPositions | 1 |  |
| `0012F880` | SndEmit_StopAllB | 1 |  |
| `0012F920` | SndEmit_KillAll | 1 |  |
| `0012F9D0` | SndEmit_SpawnFromMap | 0 |  |
| `0012FB80` | SndEmit_Init | 1 |  |
| `0012FC20` | SndEmit_Update3D | 1 |  |
| `00130090` | SndEmit_UpdateAmbientRandom | 1 |  |
| `001302A0` | SndEmit_UpdateLooping | 1 |  |
| `001303C0` | Strm_GetVolume | 2 | returns the streamed music's volume (StrmState.volume), the value Strm_SetVolume and the fade in Strm_Update write; the title screen waits for it to reach 0 |
| `001303D0` | Strm_SetVolume | 2 |  |
| `00130440` | Strm_Stop | 2 |  |
| `001304B0` | Strm_SetFadeStep | 1 |  |
| `001304C0` | Strm_Update | 1 |  |
| `00130590` | Strm_PlayFile | 2 |  |
| `00130810` | SndCh_Update3D | 2 |  |
| `00131060` | SndCh_IsPlaying | 1 |  |
| `001310B0` | SndCh_SetVolume | 2 |  |
| `00131130` | SndCh_SetPitch | 1 |  |
| `00131180` | SndCh_SetRadius | 2 |  |
| `001311E0` | SndCh_SetDir | 2 |  |
| `00131250` | SndCh_SetDirPower | 2 |  |
| `001312C0` | SndCh_SetFalloff | 0 |  |
| `00131330` | SndCh_SetPositionStatic | 1 |  |
| `001313A0` | Snd_FadeOutBgm | 2 | sets bgm_fading when the BGM is playing; Snd_Update then lowers bgm_fade_volume by 4 a frame and stops the BGM at 0; it stops nothing else |
| `001313C0` | Snd_StartBgm | 2 | sets the BGM volume, calls Bgm_Resume and marks the BGM playing and not fading; Snd_UpdateBankLoad calls it when the BGM bank (group 2) is in |
| `00131440` | SndCh_Stop | 2 |  |
| `001314A0` | SndCh_StopNow | 1 |  |
| `00131520` | Snd_PlaySeAtHandle | 2 | plays a sound whose position Snd_StartRequest and the channel update read as *handle + offset, a point inside a pool block that can move (map_command passes a map area's handle and a model frame's offset in it); it sets no pan |
| `00131560` | Snd_PlaySeAttached | 1 |  |
| `001315A0` | Snd_PlaySeAt | 2 |  |
| `00131600` | Snd_PlaySe | 3 |  |
| `00131640` | Snd_StartRequest | 2 |  |
| `00131970` | ScreenFx_DrawBlurPasses | 0 |  |
| `00132190` | ScreenFx_DrawCopy | 0 |  |
| `001323C0` | ScreenFx_DrawSprite | 0 |  |
| `001325F0` | ScreenFx_TargetFrame | 2 | sets FRAME, ZBUF and SCISSOR of both contexts back to the frame buffer of this frame and the default blend and test registers; it draws nothing |
| `001327B0` | ScreenFx_TargetOffscreen | 2 | points FRAME, ZBUF and SCISSOR of both contexts at the offscreen buffer ScreenFx_BeginOffscreen set up (offscreen_fbp, offscreen_zbp, its size) |
| `00132930` | ScreenFx_EndOffscreen | 2 | composites the offscreen buffer (ScreenFx_DrawBlurPasses with the colour), restores the default blend and marks the offscreen buffer free |
| `001329D0` | ScreenFx_BeginOffscreen | 2 | lays out an offscreen colour buffer of w x h at FBP n with its depth buffer after it, once, and clears it (ScreenFx_DrawCopy) |
| `00132A70` | ScreenFx_DrawModelOverlay | 0 |  |
| `00132BA0` | Combat_ChooseHomeAction | 1 | mode 1 of Combat_ChooseActionByMode: classes EnemyState.home_extent (<= 0.1, <= 0.5, more) and by the motion set's action flags picks motion 3 variant 0 or 1 or none, then starts it with Enemy_SelectMotion like Combat_ChooseAction; nothing about a hit |
| `00132DB0` | Combat_ChooseAction | 2 | scores seven candidate actions from the distance and angles to the player, the damage taken per hit and EnemyScr_GetActionBias's bias, takes the best and starts its motion with Enemy_SelectMotion; it computes no damage (Combat_ChooseActionByMode's mode 0) |
| `00133D00` | Combat_CalcHitAngle | 0 |  |
| `00133FD0` | Combat_RollStatusEffects | 2 |  |
| `00134180` | Enemy_TurnTowardTarget | 1 |  |
| `00134620` | Enemy_CalcAimOffset | 1 |  |
| `00134960` | Enemy_UpdateMovement | 1 |  |
| `00134D70` | Enemy_ExecMoveCmd | 1 |  |
| `00135240` | Enemy_ExecMoveCmdInt | 1 |  |
| `00135490` | Enemy_SelectTarget | 2 | picks the target by Enemy_GetTargetKind: 0 the player when Enemy_CanSensePlayer holds, 1 the enemy paired with it by area spawn id, 2 the nearest enemy of types 0x33-0x35; stores its position and rotation and returns whether there is one; no attack is chosen |
| `00135990` | Enemy_CanSensePlayer | 2 | returns 1 when the player is within ActorSenses.near_range, within active_range while the player attacks, casts or runs (Player_IsAttacking, Player_IsCasting, Player_IsRunning), or within sight range, height and angle with a clear raycast; then stores the player as the target |
| `00135E30` | Combat_ChooseActionByMode | 2 | zeroes the four outputs and runs mode 0 Combat_ChooseAction (the scored choice) or mode 1 Combat_ChooseHomeAction (by the distance from home); its one caller is the script command EnemyCmd_ChooseActionByMode |
| `00135E90` | Combat_ApplyDamage | 1 |  |
| `00136400` | Enemy_UpdateAI | 1 |  |
| `00136700` | Enemy_InitState | 1 |  |
| `00136DB0` | Actor_BuildLookMatrix | 0 |  |
| `001370A0` | Actor_UpdateBones | 0 |  |
| `001374E0` | Actor_UpdateFog | 2 | takes the MapFog of the part or placed object the actor stands on (Map_FindFog by its fog_id, Map_GetDefaultFog otherwise) and copies its colour, range and intensity into the actor's fog_color / fog_range / fog_intensity, or blends towards them; it spawns nothing |
| `00137730` | Actor_OffsetColliders | 1 |  |
| `00137870` | Actor_CollideCapsules | 0 |  |
| `00137E60` | Actor_CollideCapsulesB | 0 |  |
| `00138460` | Actor_PushApart | 0 |  |
| `00138920` | Actor_CollideSegment | 0 |  |
| `00138CA0` | Combat_TraceWeaponHit | 0 |  |
| `00138FB0` | Combat_ProcessHit | 0 |  |
| `001391B0` | Combat_CheckAttackHits | 0 |  |
| `00139330` | Combat_UpdateAttack | 0 |  |
| `001395A0` | Combat_UpdateProjectile | 0 |  |
| `00139D30` | Combat_DispatchAttack | 0 |  |
| `00139E20` | Actor_UpdateAttachedColliders | 0 |  |
| `00139F30` | Actor_ProcessHitEvents | 0 |  |
| `0013A190` | Actor_ResolveActorCollisionB | 1 |  |
| `0013A2C0` | Actor_ResolveActorCollision | 0 |  |
| `0013A450` | Actor_ResolveWallCollision | 0 |  |
| `0013A720` | Actor_ResolveGround | 0 |  |
| `0013AB00` | Actor_Animate | 2 | runs the actor's motion (Enemy_UpdateMotion, Mdl_AnimateAll), blends each part's own motion, rebuilds the bones (Actor_UpdateBones) and adds the root motion to the position; it attaches nothing |
| `0013ACE0` | Actor_UpdatePhysics | 0 |  |
| `0013B220` | Actor_UpdateCollision | 0 |  |
| `0013B4F0` | Actor_UpdateTransform | 0 |  |
| `0013B950` | Combat_UpdateAttackWrap | 0 |  |
| `0013B960` | Actor_Translate | 1 |  |
| `0013BA60` | Combat_ProcessHitWrap | 0 |  |
| `0013BA70` | Actor_IsPartIntact | 2 | true while the part is not broken (ActorPart.part_flags.broken) |
| `0013BA90` | Actor_CanTarget | 0 |  |
| `0013BB70` | Actor_UpdateAllVisibility | 0 |  |
| `0013BBC0` | Actors_UpdateAll | 1 |  |
| `0013C0D0` | Enemy_PlayMotion | 2 | starts a motion of the actor (Mdl_StartMotion with the motion table's id, speed and blend) or, for ids from 1000, a part's own motion; attaches no effect |
| `0013C360` | Enemy_SetMotion | 2 |  |
| `0013C420` | Enemy_SelectMotion | 0 |  |
| `0013C740` | Enemy_StartIdleMotion | 1 |  |
| `0013C7B0` | Enemy_TryStartMoveMotion | 1 |  |
| `0013C850` | Enemy_TryStartTurnMotion | 1 |  |
| `0013C950` | Enemy_TryStartAttackMotion | 1 |  |
| `0013CA40` | Enemy_TryStartReactMotion | 1 |  |
| `0013CBC0` | Enemy_UpdateMotion | 1 |  |
| `0013D1C0` | Enemy_ClearFlash | 2 | clears EnemyState.flash after Enemy_Draw tinted the lights with it |
| `0013D1E0` | Enemy_IsFlashing | 2 | Enemy_Draw tints the lights with a pulsing colour while it is set |
| `0013D1F0` | Enemy_ResetVectors | 0 |  |
| `0013D250` | Enemy_RaycastMapA | 0 |  |
| `0013D320` | Enemy_RaycastMapB | 0 |  |
| `0013D430` | Enemy_RaycastMapC | 0 |  |
| `0013D500` | Rand_Range | 3 |  |
| `0013D540` | GameFlag_GetWordWrap | 0 |  |
| `0013D560` | GameFlag_GetHalf | 0 |  |
| `0013D5C0` | GameFlag_SetBit | 2 |  |
| `0013D630` | GameFlag_TestBit | 2 |  |
| `0013D680` | Enemy_SetCameraFocused | 2 | Actors_UpdateAll sets it while an actor has the camera and clears it (with Game_SetBusy(0)) after |
| `0013D690` | Enemy_IsCameraFocused | 2 | Actors_UpdateAll releases the busy state only while it is set |
| `0013D6A0` | Enemy_SetAiDisabled | 0 |  |
| `0013D6B0` | Enemy_IsAiDisabled | 0 |  |
| `0013D6C0` | Enemy_CalcAlpha | 2 | Enemy_Draw scales the light alpha by its result and depth-sorts below 1: alpha * fade, times visibility when game_settings.enemy_visibility |
| `0013D760` | Enemy_UpdateFade | 0 |  |
| `0013D8A0` | Enemy_UpdateTimers | 0 |  |
| `0013DA20` | Enemy_UpdateLookBlend | 2 | moves EnemyState.look_blend toward 1 while look_blend_rising is set, toward 0 otherwise |
| `0013DA90` | Enemy_UpdateAlpha | 2 | eases EnemyState.alpha toward alpha_target at 2 per second |
| `0013DB10` | Enemy_UpdateFadeIn | 2 | ramps EnemyState.fade to 1 over fade_in_time while fading_in, then clears it |
| `0013DB80` | Enemy_UpdateDeath | 0 |  |
| `0013DC70` | Enemy_GetPart | 1 |  |
| `0013DCA0` | Enemy_GetPartValue | 1 |  |
| `0013DCC0` | Enemy_GetDamagePart | 2 | returns the part with HP that owns the part's bone (Actor.bone_hp_parts), the part Combat_ApplyDamage and Enemy_InitPart damage or restore |
| `0013DCE0` | Enemy_GetAreaOffset | 3 | returns the address of the offset vector of the actor's area (MapObjArea.offset), or 0 without an area; callers add it to waypoints and spawn positions |
| `0013DD10` | Enemy_GetRoute | 3 | returns the actor's area's waypoint graph (MapObjArea.rout, the ROUT chunk), or 0 without an area; its callers pass it to the Waypoint_* and Enemy_*Waypoint* functions |
| `0013DD40` | Enemy_GetRevealTime | 1 | returns ActorMoveParams.reveal_time, which EnemyScr_OnHit stores as the reveal timer after a hit |
| `0013DD50` | Enemy_GetParamAngles | 0 |  |
| `0013DE20` | Enemy_GetTurnRateRad | 1 |  |
| `0013DE50` | Enemy_GetMoveParams | 2 | returns &def->move (ActorDef + 0x290): the turn rate Enemy_GetTurnRateRad reads, the fade time Enemy_UpdateFade reads, the attachment height offset actor_attachments.c adds |
| `0013DE60` | Enemy_GetSenses | 2 | returns &def->senses (ActorDef + 0x270): the sight range, angle and height and the near and active ranges the player-detection check in combat.c compares against |
| `0013DE70` | Enemy_ScaleStats | 0 |  |
| `0013E060` | Enemy_GetStats | 2 | returns &def->stats (ActorDef + 0x210): the eight defender stats Enemy_ScaleStats scales into the resistance Combat_SumDamage takes, and the status resist bytes Combat_RollStatusEffects reads |
| `0013E070` | Enemy_GetAttacks | 3 | returns def->attacks (ActorDef + 0x10), the eight Attack records Enemy_InitState and the attack-choosing script command read |
| `0013E080` | Enemy_GetHpVariance | 1 | Enemy_InitState takes up to this percent of the max HP off at random |
| `0013E090` | Enemy_GetMotionLength | 2 | returns Mdl_GetMotionLength of the motion (through f0, no return statement); Enemy_UpdateMotion clamps the frame to it; plays nothing |
| `0013E0B0` | Enemy_GetMotion | 2 | returns the motion word of the actor's model instance (MdlInst.motion_w); its one caller passes it to Enemy_GetMotionLength, which takes the motion's length |
| `0013E0C0` | Enemy_GetPartMotionBase | 2 | returns the part def's motion_base (0x40 for none or -1), which Enemy_TryStartAttackMotion and Enemy_TryStartReactMotion add the motion set to as a motion id; no angle |
| `0013E110` | Enemy_GetAreaSpawnId | 2 | returns area id * 100 + spawn id % 100, both chosen like Enemy_GetAreaId and Enemy_GetSpawnId |
| `0013E220` | Ent_GetTypeByte | 1 |  |
| `0013E240` | Enemy_GetTargetKind | 2 | returns EnemyState.target_kind, the case Enemy_SelectTarget switches on (0 player, 1 partner, 2 nearest of types 0x33-0x35) |
| `0013E250` | Enemy_SetTargetKind | 2 | stores EnemyState.target_kind (EnemyCmd_SetTargetKind) |
| `0013E260` | Enemy_GetSplatterKind | 2 | returns EnemyState.splatter_kind, which picks the screen splatter's colour (Hud_AddSplatter) and the variant of hit effects 0x1F2/0x1F3 (Combat_UpdateProjectile) |
| `0013E270` | Enemy_GetLastAttackKind | 2 | returns EnemyState.last_attack_kind, which Combat_ApplyDamage stores and Combat_UpdateProjectile reads to pick the variant of hit effects 0x1F2/0x1F3 |
| `0013E280` | Enemy_SetLastAttackKind | 2 | Combat_ApplyDamage stores the attack kind with it |
| `0013E290` | Enemy_GetFloorType | 2 | returns EnemyState.floor_type, the floor vertex type Actor_ProcessHitEvents stores and Actor_ResolveGround reads |
| `0013E2A0` | Enemy_SetFloorType | 2 | Actor_ProcessHitEvents stores the floor vertex's type (or -1) with it |
| `0013E2B0` | Enemy_CanAct | 0 |  |
| `0013E370` | Enemy_SyncPosition | 0 |  |
| `0013E3C0` | Enemy_GetHeightAboveFloor | 0 |  |
| `0013E3F0` | Enemy_SetActionFlags | 2 | stores a motion set's action flags (EnemyState.action_flags[set]); no part is involved |
| `0013E410` | Enemy_GetActionFlags | 2 | returns the action flags of the current motion set, the mask Combat_SpreadClass and Combat_ThresholdClass choose actions with |
| `0013E430` | Enemy_SetRevealTimer | 2 | stores EnemyState.reveal_timer, during which Enemy_UpdateFade keeps visibility at 1 |
| `0013E440` | Enemy_GetLookBlend | 2 | returns EnemyState.look_blend, the blend Actor_BuildLookMatrix applies |
| `0013E450` | Enemy_SetFadeInTime | 2 | stores the seconds Enemy_UpdateFadeIn ramps fade over |
| `0013E460` | Enemy_GetStatusPulse | 2 | returns EnemyState.status_pulse, the 0-2 phase Enemy_Draw tints a status effect by |
| `0013E470` | Enemy_SetFade | 2 | stores EnemyState.fade, one factor of Enemy_CalcAlpha |
| `0013E480` | Enemy_SetAlphaTarget | 2 | stores the alpha Enemy_UpdateAlpha eases EnemyState.alpha toward |
| `0013E490` | Enemy_SetForceVisible | 2 | stores EnemyState.force_visible, with which Enemy_UpdateFade fades in |
| `0013E4B0` | Enemy_SetAiStopsOnDeath | 2 | stores the flag with which Enemy_UpdateAI returns at once for a dead actor |
| `0013E4D0` | Enemy_GetAiStopsOnDeath | 2 | Enemy_UpdateAI returns at once for a dead actor while it is set |
| `0013E4E0` | Enemy_GetStatusTint | 2 | returns the index of the last status effect, which picks Enemy_Draw's tint colour |
| `0013E4F0` | Enemy_AddStatusFlags | 1 |  |
| `0013E5E0` | Enemy_GetStatus | 2 | returns the status effect flags Enemy_AddStatusFlags sets (bit 0 poisons in Enemy_UpdateTimers) |
| `0013E5F0` | Enemy_SetIgnorePlayer | 2 | stores the flag with which Enemy_CanSensePlayer reports nothing |
| `0013E610` | Enemy_IsIgnoringPlayer | 2 | Enemy_CanSensePlayer clears its result while it is set |
| `0013E620` | Enemy_SetFadingIn | 2 | starts or stops Enemy_UpdateFadeIn's ramp |
| `0013E640` | Enemy_SetSightTick | 2 | Actors_UpdateAll sets it on the actor's frame of eight |
| `0013E660` | Enemy_IsSightTick | 2 | Enemy_CanSensePlayer casts its sight ray only while it is set |
| `0013E670` | Enemy_SetHitWall | 2 | Actor_ResolveWallCollision sets it when pushed out of a wall |
| `0013E690` | Enemy_HasHitWall | 2 | read (and cleared) by Combat_SpreadClass and Enemy_TurnTowardTarget after Actor_ResolveWallCollision set it |
| `0013E6A0` | Enemy_SetHitActor | 2 | Actor_ResolveActorCollision sets it on touching the player |
| `0013E6C0` | Enemy_HasHitActor | 2 | Combat_SpreadClass reads and clears what Actor_ResolveActorCollision set |
| `0013E6D0` | Enemy_SetBonusStats | 2 | stores the flag with which Enemy_ScaleStats adds ActorStats.bonus |
| `0013E6F0` | Enemy_SetNoReward | 2 | Enemy_Kill skips Player_AddBaseStats while it is set |
| `0013E710` | Enemy_SetNoDrops | 2 | Enemy_Kill skips Enemy_DropItems while it is set |
| `0013E730` | Enemy_SetAirState | 2 | stores EnemyState.air_state: 0 ground, 1 falling, 2 jumping, 3 flying |
| `0013E750` | Enemy_GetAirState | 2 | returns EnemyState.air_state (Enemy_UpdateMotion lands at 1 with on_ground, jumps at 2) |
| `0013E760` | Enemy_SetOnGround | 2 | Actor_ResolveGround sets and clears it |
| `0013E780` | Enemy_IsOnGround | 2 | Enemy_UpdateMotion lands a falling actor only while it is set |
| `0013E790` | Enemy_SetOneHitKill | 2 | stores the flag with which Combat_ApplyDamage takes all the HP |
| `0013E7B0` | Enemy_IsOneHitKill | 2 | Combat_ApplyDamage takes all the HP while it is set |
| `0013E7C0` | Enemy_SetRemovePending | 2 | Enemy_UpdateDeath marks the actor removed the frame after it is set |
| `0013E7E0` | Enemy_SetDying | 2 | sets EnemyState.dying and restarts fade at 1, which Enemy_UpdateDeath counts down to the removal |
| `0013E820` | Enemy_IsDying | 2 | returns EnemyState.dying (Enemy_SetDying) |
| `0013E830` | Enemy_IsRemoved | 2 | reads EnemyState.removed: set by Enemy_UpdateDeath, blocks Enemy_CanAct, despawns the enemy in Map_UpdateEnemySpawns and hides it from ActorList_Next |
| `0013E840` | Enemy_SetAlwaysActive | 2 | Enemy_CheckOutOfRange never reports out of range while it is set |
| `0013E860` | Enemy_SetNoWallCollision | 2 | Actor_ResolveWallCollision skips the walls while it is set |
| `0013E880` | Enemy_GetNoWallCollision | 2 | Actor_ResolveWallCollision collides with walls only while it is clear |
| `0013E890` | Enemy_SetNoActorCollision | 2 | Actor_ResolveActorCollision ignores the actor while it is set; Enemy_UpdateMotion sets it when the death motion ends |
| `0013E8B0` | Enemy_GetNoActorCollision | 2 | Actor_ResolveActorCollision(B) skips actors that have it |
| `0013E8C0` | Enemy_SetNoObjectCollision | 2 | Actor_ResolveWallCollision and Actor_ResolveGround leave placed objects out while it is set |
| `0013E8E0` | Enemy_GetNoObjectCollision | 2 | the map ray's object flag (2) is added only while it is clear |
| `0013E8F0` | Enemy_SetImmovable | 2 | Actor_ResolveActorCollision does not push the actor while it is set |
| `0013E910` | Enemy_IsImmovable | 2 | Actor_ResolveActorCollision does nothing for an actor that has it |
| `0013E920` | Enemy_SetInMotion | 2 | every Enemy_TryStart*Motion sets it, Enemy_UpdateMotion clears it when the motion ends |
| `0013E940` | Enemy_IsInMotion | 2 | Enemy_StartIdleMotion and EnemyCmd_ChooseAttack do nothing while a motion runs |
| `0013E950` | Enemy_SetEndMotion | 2 | Enemy_UpdateMotion ends the motion at once while it is set |
| `0013E970` | Enemy_GetEndMotion | 2 | Enemy_UpdateMotion ends the motion at once while it is set |
| `0013E980` | Enemy_SetUnk1Bit4IfIdle | 1 | stores EnemyState.unk_1_4 only while in_motion is clear; Enemy_UpdateMotion ends the motion while it is set unless alt_events |
| `0013E9C0` | Enemy_GetUnk1Bit4 | 1 | returns EnemyState.unk_1_4 (meaning not shown beyond Enemy_UpdateMotion's test) |
| `0013E9D0` | Enemy_SetUnk1Bit3IfIdle | 1 | stores EnemyState.unk_1_3 only while in_motion is clear; Enemy_UpdateMotion ends the motion while it is set |
| `0013EA10` | Enemy_GetUnk1Bit3 | 1 | returns EnemyState.unk_1_3 (meaning not shown beyond Enemy_UpdateMotion's test) |
| `0013EA20` | Enemy_SetCameraFocus | 2 | Actors_UpdateAll points the camera at the actor that has it (EnemyCmd_SetCameraFocus) |
| `0013EA40` | Enemy_HasCameraFocus | 2 | Actors_UpdateAll points the camera at the first actor that has it and sets the game busy |
| `0013EA50` | Enemy_SetTalkable | 2 | stores the flag Event_CheckTrigger needs to start the talk event |
| `0013EA70` | Enemy_IsTalkable | 2 | Event_CheckTrigger starts EnemyScr_Talk for a faced actor only while it is set |
| `0013EA80` | Enemy_SetTargetingPlayer | 2 | Enemy_CanSensePlayer sets it, Enemy_SelectTarget clears it for the other target kinds |
| `0013EAA0` | Enemy_IsTargetingPlayer | 2 | EnemyCmd_ChooseAttack checks the line to the player only while it is set |
| `0013EAB0` | Enemy_SetFrameUnhittable | 2 | motion event 3 (param 0) sets it, Actor_UpdateCollision clears it every frame |
| `0013EAD0` | Enemy_IsFrameUnhittable | 2 | Combat_CanHit refuses the target while it is set |
| `0013EAE0` | Enemy_SetFrameInvulnerable | 2 | motion event 3 (param 1) sets it, Actor_UpdateCollision clears it every frame |
| `0013EB00` | Enemy_IsFrameInvulnerable | 2 | Combat_ApplyDamage returns 0 while it is set |
| `0013EB10` | Enemy_SetInvulnerable | 2 | stores the flag with which Combat_ApplyDamage returns 0 (EnemyCmd_SetInvulnerable) |
| `0013EB30` | Enemy_IsInvulnerable | 2 | Combat_ApplyDamage returns 0 while it is set |
| `0013EB40` | Enemy_SetAltEvents | 1 | stores EnemyState.alt_events (it switches the move command event and the end-of-motion event) |
| `0013EB60` | Enemy_GetAltEvents | 1 | returns EnemyState.alt_events |
| `0013EB70` | Enemy_SetAttackActive | 2 | the attack motion event sets it at the start, Combat_ProcessHit clears it when the attack lands |
| `0013EB90` | Enemy_GetAttackActive | 2 | Combat_UpdateAttack sets it when an attack event starts and checks the attack's hits (Combat_CheckAttackHits) only while it is 1; Combat_ProcessHit clears it |
| `0013EBA0` | Enemy_SetMode | 0 |  |
| `0013EBF0` | Enemy_SetUnk0Bit2 | 1 | stores EnemyState.unk_0_2, which Enemy_SelectMotion ors into the idle slot |
| `0013EC10` | Enemy_SetUnk0Bit1 | 1 | stores EnemyState.unk_0_1, which picks between two slot pairs in Enemy_SelectMotion's kind 3 |
| `0013EC30` | Enemy_SetMotionSet | 2 | stores EnemyState.motion_set, the set of 32 motions every Enemy_SelectMotion id is built from |
| `0013EC50` | Enemy_GetMotionSet | 2 | returns EnemyState.motion_set |
| `0013EC60` | Enemy_PartSwitchesMotionSet | 2 | returns ActorPartDef.switches_motion_set; Combat_ApplyDamage sets motion set 1 when it is set |
| `0013EC80` | Enemy_IsPartFatal | 0 |  |
| `0013ECA0` | Enemy_GetSpawnGroup | 1 | returns the spawn record's spawn_group, the key EnemyScr_BroadcastMessage selects receivers by; no motion frame |
| `0013ED20` | Enemy_GetSpawnId | 2 | returns the actor's spawn id % 100: Actor.spawn_id when own_ids is set, else the id of its MapSpawn (area spawns[spawn_index]), the number scripts and the MapState counters address an enemy by |
| `0013EDE0` | Enemy_GetAreaId | 2 | returns Actor.area_id when own_ids is set, else the id of the actor's MapObjArea, 0 without one |
| `0013EE30` | Actor_IsPlayer | 2 | returns Actor.id == 0: Actor.id is the EnemyData_Alloc id (MapSpawn.enemy_id for map enemies), and the game loop allocates the player with id 0 |
| `0013EE40` | Enemy_IsBusy | 0 |  |
| `0013EE90` | Enemy_SetBusy | 1 | stores Actor.busy, one of the three flags Enemy_IsBusy ors |
| `0013EEB0` | Enemy_SetLookBlendRising | 2 | stores ActorBody.look_blend_rising (not dead, which is bit 0), the flag Enemy_UpdateLookBlend raises the look blend with |
| `0013EEE0` | Enemy_IsDead | 1 |  |
| `0013EF00` | Enemy_GetHitsLanded | 2 | returns the count EnemyScr_HitLanded raises when the actor's attack lands |
| `0013EF10` | Enemy_CountHitLanded | 2 | raises EnemyState.hits_landed up to 0x80 (EnemyScr_HitLanded, after Combat_ProcessHit landed) |
| `0013EF40` | Enemy_GetHitsTaken | 2 | returns the count EnemyScr_OnHit raises |
| `0013EF50` | Enemy_CountHitTaken | 2 | raises EnemyState.hits_taken up to 0x80 (EnemyScr_OnHit) |
| `0013EF80` | Enemy_Kill | 1 |  |
| `0013F030` | Enemy_GetBoneMatrix | 0 |  |
| `0013F0B0` | Enemy_HidePartWrap | 2 | calls Enemy_HidePart with its arguments |
| `0013F0C0` | Enemy_UpdatePartStat | 0 |  |
| `0013F1B0` | Enemy_InitPart | 1 |  |
| `0013F210` | Enemy_BreakPart | 0 |  |
| `0013F5A0` | Enemy_GetPartMaxValue | 2 | returns ActorPartDef.max_value of part i, the bound Enemy_AddPartValue clamps the part's value to; combat.c divides damage by it for a part as it divides by Enemy_GetMaxHp for the whole enemy |
| `0013F5C0` | Enemy_AddPartValue | 0 |  |
| `0013F620` | Enemy_GetHpPercent | 2 |  |
| `0013F700` | Enemy_GetMaxHp | 2 |  |
| `0013F710` | Enemy_AddHp | 2 |  |
| `0013F750` | Enemy_GetHp | 2 |  |
| `0013F760` | Enemy_RecordDefeat | 1 | bumps the map state counter of the actor's area and spawn (MapState_IncCounter) and, when asked, the area's kill count (MapState_AddKill) |
| `0013F8B0` | Enemy_IsOutOfRange | 2 | returns Enemy_CheckOutOfRange's result, with which Actors_UpdateAll skips the actor |
| `0013F8C0` | Enemy_SetOutOfRange | 2 | Actors_UpdateAll stores Enemy_CheckOutOfRange's result with it |
| `0013F8E0` | Enemy_CheckOutOfRange | 2 | returns 1 when the actor is beyond the area's height range from the player or outside a circle ahead of the player, never while dead, airborne, just spawned or always_active |
| `0013FB90` | Enemy_GetCollider | 0 |  |
| `0013FC00` | Enemy_GetColliderCount | 2 | returns Actor.collider_count, the count Enemy_GetCollider checks and the collision loops run to |
| `0013FC10` | Vec_YawAngle | 2 |  |
| `0013FCB0` | Enemy_GetHomeExtent | 2 | returns EnemyState.home_extent, the larger distance-to-size ratio Enemy_IsInHomeArea stores |
| `0013FCC0` | Enemy_IsInHomeArea | 2 | returns 1 while the actor is within its spawn's width and height of home_pos (horizontally and vertically) and stores the larger ratio; nothing about the screen |
| `0013FEB0` | Enemy_GetHomeAreaSize | 2 | returns the spawn's width and height (4000 by default), the box Enemy_IsInHomeArea tests |
| `0013FF90` | Enemy_GetCameraTargetPtr | 2 | returns EnemyState.camera_target, the point Actors_UpdateAll gives Camera_SetLookAt |
| `0013FFA0` | Enemy_GetBodyPosPtr | 2 | returns EnemyState.body_pos, the kind 2 part's bone position (Actor_UpdateBones) that effects aim at |
| `0013FFB0` | Enemy_GetHeadPosPtr | 2 | returns EnemyState.head_pos, the kind 5 part's bone position (Actor_UpdateBones, which builds its look matrix) |
| `0013FFC0` | Enemy_GetAngleToPlayer | 1 |  |
| `00140160` | Enemy_GetYawToPlayer | 1 |  |
| `001402A0` | Enemy_GetDistToPlayer | 2 | returns sqrtf of the squared distance to the player |
| `00140300` | Enemy_CopyTargetRot | 2 | copies EnemyState.target_rot, which Enemy_SelectTarget and Enemy_CanSensePlayer store |
| `00140310` | Enemy_CopyTargetPos | 2 | copies EnemyState.target_pos, which Enemy_SelectTarget and Enemy_CanSensePlayer store |
| `00140320` | Enemy_GetHomeRotPtr | 2 | returns EnemyState.home_rot, the spawn rotation Enemy_UpdateAI returns an unseen actor to |
| `00140330` | Enemy_CopyHomeRot | 2 | copies EnemyState.home_rot |
| `00140340` | Enemy_GetHomePosPtr | 2 | returns EnemyState.home_pos, the spawn position Enemy_UpdateAI returns an unseen actor to and the default move goal (kind 8) |
| `00140350` | Enemy_CopyHomePos | 2 | copies EnemyState.home_pos |
| `00140360` | Enemy_GetRightVector | 1 |  |
| `001403D0` | Enemy_GetForwardVector | 2 |  |
| `00140430` | Enemy_GetRotationPtr | 1 |  |
| `00140440` | Enemy_CopyRotation | 2 |  |
| `00140460` | Enemy_GetPositionPtr | 2 |  |
| `00140470` | Enemy_CopyPosition | 2 |  |
| `00140480` | EnemyScr_GetTargeting | 1 |  |
| `00140770` | EnemyScr_GetActionBias | 1 |  |
| `001409A0` | EnemyScr_GetMoveCmdAlt | 1 |  |
| `00140CB0` | EnemyScr_GetGroundHeight | 1 |  |
| `00140DE0` | EnemyScr_DeathEnd | 1 |  |
| `00140E50` | EnemyScr_IsAlwaysActive | 1 |  |
| `00140EF0` | EnemyScr_IsHidden | 1 |  |
| `00140F90` | EnemyScr_SendMessage | 2 | sends event 0x2019 with the sender's spawn id and a value to the one enemy of the area with the given spawn id |
| `001410C0` | EnemyScr_BroadcastMessage | 2 | sends event 0x2019 with the sender's spawn id and a value to every enemy of the area in the given spawn group |
| `001411F0` | EnemyScr_CameraFocus | 1 |  |
| `00141260` | EnemyScr_OnDeath | 1 |  |
| `001412E0` | EnemyScr_MotionEndAlt | 1 |  |
| `00141380` | EnemyScr_BroadcastQuery | 0 |  |
| `00141510` | EnemyScr_Notify | 1 |  |
| `00141610` | EnemyScr_Talk | 1 |  |
| `001416B0` | EnemyScr_GetMoveCmd | 1 |  |
| `001419C0` | EnemyScr_Update | 1 |  |
| `00141A50` | EnemyScr_GetSightWeights | 1 |  |
| `00141DA0` | EnemyScr_MotionSetChanged | 1 |  |
| `00141E10` | EnemyScr_AIUpdate | 1 |  |
| `00142010` | EnemyScr_PartBroken | 1 |  |
| `00142090` | EnemyScr_GetStatScale | 1 |  |
| `00142320` | EnemyScr_OnHit | 1 |  |
| `001423E0` | EnemyScr_HitLanded | 1 |  |
| `00142470` | EnemyScr_Move | 1 |  |
| `00142530` | EnemyScr_Turn | 1 |  |
| `001425F0` | EnemyScr_Attack | 1 |  |
| `001426C0` | EnemyScr_React | 1 |  |
| `00142780` | EnemyScr_MotionEnd | 1 |  |
| `00142820` | EnemyScr_CanHit | 1 |  |
| `001428C0` | EnemyScr_EventInit | 1 |  |
| `00142930` | EnemyScr_GetScriptPath | 3 |  |
| `00143150` | Enemy_PickWaypointToward | 1 |  |
| `001431A0` | Enemy_PickRandomWaypoint | 1 |  |
| `00143290` | Enemy_PickWaypointDir | 1 |  |
| `001432F0` | Enemy_FindWaypointDir | 0 |  |
| `001434F0` | Enemy_IsWaypointReachable | 0 |  |
| `001435D0` | Enemy_PickNearestWaypointToward | 1 |  |
| `00143610` | Enemy_FindNearestWaypoint | 1 |  |
| `00143810` | Waypoint_GetLink | 0 |  |
| `00143840` | Waypoint_Get | 0 |  |
| `00143890` | EnemyCmd_Nop | 1 |  |
| `001438A0` | EnemyCmd_EndMotion | 2 | script command: sets end_motion, which ends the current motion |
| `001438B0` | EnemyCmd_TestItemBit | 2 | script command: Save_TestItemBit of its argument |
| `001438F0` | EnemyCmd_GetNewGamePlus | 2 | script command: stores Save_GetNewGamePlus (0, 1 or 2) in result arg 0, the same body as MapCmd_GetNewGamePlus |
| `00143920` | EnemyCmd_SetForceVisible | 2 | script command: Enemy_SetForceVisible |
| `00143930` | EnemyCmd_SetAiStopsOnDeath | 2 | script command: Enemy_SetAiStopsOnDeath |
| `00143940` | EnemyCmd_SetAlphaTarget | 2 | script command: Enemy_SetAlphaTarget |
| `00143950` | EnemyCmd_SetTargetKind | 2 | script command: Enemy_SetTargetKind |
| `00143960` | EnemyCmd_SetCameraTarget | 2 | script command: sets camera_target (head position, home plus an offset, or position plus a local offset); returns nothing |
| `00143B20` | EnemyCmd_GetFloorType | 2 | script command: Enemy_GetFloorType |
| `00143B60` | EnemyCmd_IsPlayerRunning | 2 | script command: Player_IsRunning |
| `00143B90` | EnemyCmd_SelectMotion | 1 |  |
| `00143BB0` | EnemyCmd_SetBusy | 1 | script command: Enemy_SetBusy |
| `00143BC0` | EnemyCmd_SetIgnorePlayer | 2 | script command: Enemy_SetIgnorePlayer |
| `00143BD0` | EnemyCmd_StartFadeIn | 2 | script command: restarts fade at 0 and ramps it in over the given seconds |
| `00143C30` | EnemyCmd_GetSpawnGroup | 1 | script command: Enemy_GetSpawnGroup |
| `00143C70` | EnemyCmd_ChooseActionByMode | 2 | script command: Combat_ChooseActionByMode for the owner with mode arg 0 and the four result arguments 1-4 |
| `00143D10` | EnemyCmd_SetActionFlags | 2 | script command: packs six values into a motion set's action flags (Enemy_SetActionFlags) |
| `00143D60` | EnemyCmd_GetHomePos | 2 | script command: returns home_pos |
| `00143DF0` | EnemyCmd_UpdatePartStat | 1 |  |
| `00143E00` | EnemyCmd_HidePart | 2 | script command: Enemy_HidePartWrap; loads nothing |
| `00143E10` | EnemyCmd_InitPart | 1 |  |
| `00143E20` | Enemy_PlaceOtherInFront | 1 | moves the enemy of the given spawn id in the area to a point ahead of the actor (stopped short of the map) and turns it to the actor's yaw plus an angle; not a script command |
| `001441B0` | EnemyCmd_Reposition | 2 | script command: kind 0 places another enemy ahead (Enemy_PlaceOtherInFront), 1 moves the actor, 2 moves home_pos by an offset |
| `001442F0` | EnemyCmd_SendMessage | 2 | script command: EnemyScr_SendMessage from the actor's area and spawn id |
| `00144360` | EnemyCmd_KillWithCause | 2 | script command: Enemy_Kill(owner, arg 0), the cause the death event 0x2017 receives |
| `00144370` | EnemyCmd_DisableRewards | 2 | script command: sets no_drops and no_reward, which make Enemy_Kill skip the drops and the stat gain |
| `001443D0` | EnemyCmd_ReturnToTitle | 1 |  |
| `001443E0` | EnemyCmd_SetAirState | 2 | script command: Enemy_SetAirState |
| `001443F0` | EnemyCmd_SetAlwaysActive | 2 | script command: Enemy_SetAlwaysActive |
| `00144400` | EnemyCmd_SetNoWallCollision | 2 | script command: Enemy_SetNoWallCollision |
| `00144410` | EnemyCmd_SetUnk0Bit2 | 1 | script command: Enemy_SetUnk0Bit2 |
| `00144420` | EnemyCmd_ClampHpFromFlag | 1 |  |
| `00144490` | EnemyCmd_StoreHpToFlag | 1 |  |
| `001444E0` | EnemyCmd_SetUnk1Bit4 | 1 | script command: Enemy_SetUnk1Bit4IfIdle(1) |
| `001444F0` | EnemyCmd_ChooseAttack | 2 | picks one of the actor's attacks (Enemy_GetAttacks) whose [min_range, max_range) holds the argument, inside the attack's angle cone, off cooldown and passing its chance, lowest priority first, a random one of ties, and returns 0xFF when the map blocks the line to the player |
| `00144960` | EnemyCmd_SetOneHitKill | 2 | script command: Enemy_SetOneHitKill(1) |
| `00144970` | EnemyCmd_GetPosition | 2 |  |
| `00144A00` | EnemyCmd_RunGiveItem | 3 | script command: steps the player's give (Player_StepGiveItem) and, when none is running, starts one (Player_StartGiveItem) with item arg 0 and count arg 1 in front of, above and beside the actor by args 3-5; result arg 2 is 0 while it runs, 1 when it is done or could not start |
| `00144B80` | EnemyCmd_GetItemCount | 3 | writes the held count of item arg 0 (Inventory_GetEntry(arg)->count), capped at 0x80, to result arg 1, as MapCmd_GetItemCount does |
| `00144BE0` | EnemyCmd_RunReceiveItem | 3 | script command: steps the player's receive (Player_StepReceiveItem) and, when none is running, starts one (Player_StartReceiveItem) with item arg 0 in front of, above and beside the actor by args 2-4; result arg 1 is 0 while it runs, 1 when it is done or could not start |
| `00144D50` | EnemyCmd_StartDying | 2 | script command: Enemy_SetDying(1), the fade-out that ends in the removal |
| `00144D60` | EnemyCmd_Remove | 2 | script command: Enemy_SetRemovePending(1) |
| `00144D70` | EnemyCmd_SetNoActorCollision | 2 | script command: Enemy_SetNoActorCollision |
| `00144D80` | EnemyCmd_BroadcastMessage | 2 | script command: EnemyScr_BroadcastMessage from the actor's area and spawn id |
| `00144DF0` | EnemyCmd_SetNoObjectCollision | 2 | script command: Enemy_SetNoObjectCollision |
| `00144E00` | EnemyCmd_SetImmovable | 2 | script command: Enemy_SetImmovable |
| `00144E10` | EnemyCmd_BreakPart | 1 |  |
| `00144E30` | EnemyCmd_SetMotionSet | 2 | script command: Enemy_SetMotionSet |
| `00144E40` | EnemyCmd_HealPercent | 1 |  |
| `00144EE0` | EnemyCmd_SetInMotion | 2 | script command: Enemy_SetInMotion(1) |
| `00144EF0` | EnemyCmd_SetUnk1Bit3 | 1 | script command: Enemy_SetUnk1Bit3IfIdle(1) |
| `00144F00` | EnemyCmd_SetCameraFocus | 2 | script command: Enemy_SetCameraFocus, closing the message window when the focus starts |
| `00144F60` | EnemyCmd_GetAreaSpawnId | 2 | script command: Enemy_GetAreaSpawnId |
| `00144FA0` | EnemyCmd_SetTalkable | 2 | script command: Enemy_SetTalkable |
| `00144FB0` | EnemyCmd_RecordDefeat | 1 | script command: Enemy_RecordDefeat |
| `00144FC0` | EnemyCmd_RegisterKill | 2 | enemy command 26: Bestiary_MarkFought and Bestiary_MarkKilled for the owner's type; 70 of the 74 creature scripts on the disc run it, all in the handler of the death event 0x2017 (EnemyScr_OnDeath) |
| `00145010` | EnemyCmd_RegisterFight | 2 | enemy command 25: Bestiary_MarkFought for the owner's type; 73 of the 74 creature scripts on the disc run it, all in the handlers of events 0x200B (it lands a hit) and 0x200C (it is hit) |
| `00145060` | EnemyCmd_SetInvulnerable | 2 | script command: Enemy_SetInvulnerable |
| `00145070` | EnemyCmd_SetGameFlag | 2 |  |
| `00145080` | EnemyCmd_TestGameFlag | 2 |  |
| `001450D0` | EnemyCmd_SetLookBlendRising | 2 | script command: Enemy_SetLookBlendRising (ActorBody bit 1, not the dead bit) |
| `001450E0` | EnemyCmd_SetAltEvents | 1 | script command: Enemy_SetAltEvents |
| `001450F0` | EnemyCmd_KillNoCause | 2 | script command: Enemy_Kill(owner, 0xFF), the cause no attacker type uses; EnemyCmd_KillWithCause passes arg 0 instead |
| `00145100` | EnemyCmd_Random | 2 |  |
| `00145140` | EnemyCmd_GetType | 1 |  |
| `00145180` | EnemyCmd_SetUnk0Bit1 | 1 | script command: Enemy_SetUnk0Bit1 |
| `00145190` | EnemyCmd_AddHp | 2 |  |
| `001451A0` | EnemyCmd_GetMotionSet | 2 | script command: Enemy_GetMotionSet |
| `001451E0` | EnemyCmd_SetMovement | 2 | script command: stores move_kind, turn_speed and move_interval and can restart the move timer; touches no part |
| `00145250` | EnemyCmd_GetHpPercent | 2 |  |
| `00145290` | EnemyCmd_SetMode | 1 |  |
| `001452A0` | EnemyCmd_SelectMotionB | 1 |  |
| `001452C0` | EnemyCmd_SetSplatterKind | 2 | script command: stores its argument in the owner's EnemyState.splatter_kind (see Enemy_GetSplatterKind) |
| `001452E0` | EnemyCmd_RestoreHpMp | 3 | bit 0 of its argument sets the player's HP to the maximum, bit 1 the MP, then plays the level-up sound and spawns effects 0x1EA + bit |
| `001453A0` | EnemyCmd_PlaySe | 1 |  |
| `00145410` | EnemyCmd_GetAreaOffset | 2 | script command: returns Enemy_GetAreaOffset (or zero) |
| `001454E0` | EnemyCmd_ShowMessage | 3 | looks up message arg 0 (area = arg / 1000, id = arg % 1000, Map_FindMessage) and shows it with Msg_ShowWrap (arg 2 picks 0 or -1), writing its result to arg 1, or 3 when the message does not exist |
| `001455B0` | EnemyCmd_SetOverlayAlpha | 2 | script command: hands Menu_SetOverlayColor black with alpha 256 times its argument, once; Menu_Draw lays that colour over the whole screen while the alpha is above 0; it does not fade by itself |
| `00145610` | EnemyCmd_ResetVectors | 1 |  |
| `00145620` | Player_IsRunning | 2 | returns the player's ActorCtl.running (the bit MapCmd_IsPlayerRunning reads) |
| `00145640` | Player_GetRightVector | 1 |  |
| `001456B0` | Player_GetForwardVector | 2 |  |
| `00145710` | Player_GetRotationPtr | 1 |  |
| `00145720` | Player_CopyRotation | 1 |  |
| `00145730` | Player_GetPosition | 1 |  |
| `00145760` | Player_CopyPosition | 1 |  |
| `00145770` | Player_GetBody | 1 |  |
| `00145780` | Player_CopyVec | 0 |  |
| `00145790` | Gfx_ResetBlendState | 0 |  |
| `00145840` | Map_RaycastNearest | 0 |  |
| `00145A80` | Map_RaycastSegment | 0 |  |
| `00145D10` | Map_RaycastCapsule | 0 |  |
| `00145ED0` | Vec_Reflect | 2 |  |
| `00145F40` | Actor_GetYawPitch | 1 |  |
| `00145FB0` | Mtx_FromTransform | 0 |  |
| `00146020` | Mtx_LookDir | 1 |  |
| `00146140` | Mtx_RotateToward | 0 |  |
| `001462D0` | Angle_Wrap2Pi | 3 |  |
| `00146310` | Vec_GetYawPitchBetween | 1 |  |
| `001464A0` | Actor_GetBoneWorldMatrix | 0 |  |
| `00146570` | Actor_GetDirNormalized | 0 |  |
| `001465C0` | Actor_GetDir | 1 |  |
| `00146600` | Actor_BuildRotMatrix | 0 |  |
| `001468F0` | Actor_GetBone | 0 |  |
| `00146940` | Vec_Distance | 3 |  |
| `00146980` | Proj_SpawnFromSource | 0 |  |
| `00146A70` | Proj_SpawnAttack | 0 |  |
| `00146B90` | CosTable_Lookup | 3 | wraps the angle to [0, 2pi) and returns cosine_table[100 * angle], the table CosTable_Init fills with cosf(i * 2pi / 629): a cosine lookup |
| `00146C00` | CosTable_Init | 3 |  |
| `00146C70` | Proj_FindTarget | 0 |  |
| `00146EF0` | Proj_FindEnemyInCone | 0 |  |
| `001470F0` | Map_LineTest | 1 |  |
| `001472A0` | Proj_FindBestTarget | 0 |  |
| `00147450` | Proj_FindNearestEnemy | 0 |  |
| `00147510` | Proj_AttachToBone | 0 |  |
| `001475F0` | Proj_InitAttachToBone | 2 | the init of particle procedure 28: the same body as its update Proj_AttachToBone (the particle placed at its node's sample point on the owner's bone params[0]) |
| `001476D0` | Proj_ReleaseEffect | 0 |  |
| `00147710` | Proj_UpdateHoming | 0 |  |
| `00147E90` | Proj_InitHoming | 2 | the init of particle procedure 27 (fx_proc_table): ends the particle unless its owner is valid, takes the start yaw from the owner's bone param_vec.y, sets work.x from params[1] and runs one Proj_UpdateHoming step; Proj_UpdateHoming is the slot's update |
| `00148120` | FxProc_Tumble | 1 | adds gravity (+980 on y) and two forces off the particle's axes to its velocity, moves it and turns its matrix about x by a rate from its tilt; proc 26's update |
| `001484D0` | FxProc_InitTumble | 1 | proc 26's init: picks FxProc_Tumble's three coefficients in FxParticle.work from the parameters with random spread, and optionally a random orientation |
| `001489B0` | FxProc_AimAtEnemyById | 2 | proc 25's init: finds the actor whose id is parameter 0, stores its Enemy_GetAreaSpawnId and turns the particle's matrix toward it |
| `00148B30` | FxProc_SpawnEffectDelayed | 2 | spawns system effect parameter 2 at the particle once, at its start or after a random part of the emitter's period (parameter 1) |
| `00148D00` | FxProc_ChaseEnemy | 0 |  |
| `001493E0` | FxProc_InitChase | 0 |  |
| `001494A0` | FxProc_FireAtTarget | 0 |  |
| `00149810` | FxProc_AreaDamage | 0 |  |
| `00149CB0` | FxProc_AreaDamageWrap | 0 |  |
| `00149CC0` | FxProc_InitAreaDamage | 0 |  |
| `00149D20` | FxProc_DropToGround | 0 |  |
| `00149EB0` | FxProc_DeflectOntoGround | 2 | proc 20's init: turns the velocity by a random yaw and pitch within the parameters and puts the particle on the ground below it, ending it when there is none |
| `0014A210` | FxProc_PlaceAroundPlayer | 2 | moves the particle to a random point in a ring around the player, offset along the player's direction, facing a set or the player's yaw |
| `0014A5F0` | FxProc_SplashDamage | 0 |  |
| `0014A860` | FxProc_StopLight | 0 |  |
| `0014A8A0` | FxProc_UpdateLight | 0 |  |
| `0014A9C0` | FxProc_InitLight | 0 |  |
| `0014AAF0` | FxProc_FollowPlayer | 0 |  |
| `0014AB80` | FxProc_InitAtNearestEnemy | 2 | proc 16's init: moves the particle to the nearest enemy (Proj_FindNearestEnemy) or the player, scaled by its definition's size |
| `0014AD90` | FxProc_RandomRingPos | 0 |  |
| `0014AF10` | FxProc_PlaceAheadOfPlayer | 2 | moves the particle to an offset turned by the player's yaw, ending it when the line from the player to there is blocked |
| `0014B170` | FxProc_ReleaseChild | 0 |  |
| `0014B1B0` | FxProc_UpdateBeam | 2 | keeps the particle at the player, turns it toward an enemy in the cone at a limited rate, ray-tests the beam and hits the first enemy or wall, stretching scale.y to the hit |
| `0014B9E0` | FxProc_InitBeam | 2 | FxProc_UpdateBeam's init: start length, the player's yaw and no hit effect |
| `0014BA10` | FxProc_HomeOnEnemy | 2 | steers the velocity toward the enemy found by FxProc_InitHomeOnEnemy with a weakening pull and raises its event when close |
| `0014BC90` | FxProc_InitHomeOnEnemy | 2 | proc 12's init: finds the actor whose id is parameter 1, stores its Enemy_GetAreaSpawnId and the pull strength from its distance |
| `0014BE70` | FxProc_SpawnOnLanding | 2 | ends the particle once it is below the ground point FxProc_FindGround stored and spawns effect parameter 0 there |
| `0014BF60` | FxProc_FindGround | 2 | proc 11's init: line-tests down from the particle and stores the ground point and whether there is one in FxParticle.work; it does not move the particle |
| `0014C060` | FxProc_AttachRotated | 0 |  |
| `0014C0E0` | FxProc_InitAttachRotated | 2 | the init of particle procedure 10: the same body as its update FxProc_AttachRotated (the offset param_vec turned by the player's rotation matrix) |
| `0014C160` | FxProc_RandomWander | 0 |  |
| `0014C6F0` | FxProc_FadeByDistance | 2 | sets the particle's alpha from its distance to the player between two ranges; nothing is scaled |
| `0014C870` | FxProc_InitFadeByDistance | 2 | proc 8's init: sets the bit that makes Fx_UpdateParticle rebuild the colour every frame, for FxProc_FadeByDistance |
| `0014C890` | FxProc_RandomJitter | 0 |  |
| `0014CAC0` | FxProc_PlaceAtEnemyOnGround | 2 | moves the particle to the ground under an enemy in the player's cone, or under an offset ahead of the player, facing the player's direction |
| `0014CDC0` | FxProc_FollowGround | 2 | proc 5's update: keeps the particle on the ground within parameter 1, ending it when there is none |
| `0014CEC0` | FxProc_InitOnGround | 2 | proc 5's init: puts the particle on the ground within parameter 0 and flattens its velocity, ending it when there is no ground |
| `0014D020` | FxProc_PlaceAtBestTarget | 2 | moves the particle to Proj_FindBestTarget's actor or an offset ahead of the player, ending it when the line from the player is blocked |
| `0014D310` | FxProc_HomeOnPlayer | 2 | steers the velocity toward the player with a weakening pull |
| `0014D410` | FxProc_InitHomeOnPlayer | 2 | proc 3's init: the pull strength from the distance to the player's Enemy_GetBodyPosPtr point |
| `0014D4A0` | FxProc_SeekEnemyInCone | 0 |  |
| `0014D700` | FxProc_InitSeekCone | 0 |  |
| `0014D8A0` | FxTable_GetFlags | 2 |  |
| `0014D8E0` | FxTable_CallEnd | 2 |  |
| `0014D940` | FxTable_CallUpdate | 2 |  |
| `0014D9A0` | FxTable_CallInit | 2 |  |
| `0014DA00` | FxProc_NopA | 2 |  |
| `0014DA10` | FxProc_NopB | 2 |  |
| `0014DA20` | FxProc_NopC | 2 |  |
| `0014DA30` | FxProc_ClearState | 2 | clears FxParticle.work (the union with hit_ids) and state.w; nothing is placed |
| `0014DA70` | Res_GetPackedOffset | 2 | returns Lz_GetPackedOffset of the task's stream; the streamers store it as the byte count already in the buffer before they start copying chunks, so the packed file lands at that offset |
| `0014DA80` | Res_LzStep | 2 | returns Lz_StreamStep(&handle->lz, steps): unpacks up to steps chunks of the handle's file |
| `0014DA90` | Res_LzInit | 2 | returns Lz_StreamInit(&handle->lz, dst, src): starts unpacking the handle's file from src into dst |
| `0014DAA0` | Res_Update | 2 | calls Task_Update: once per frame from the packet flip (GsPkt), and in the map's loop that waits for an area |
| `0014DAB0` | Res_Free | 2 | calls Task_Free: the streamers (map, map SE, enemies, item models, images) call it on a task whose state is 0 before they drop it, Game_Shutdown with NULL (runs after the old Res_Free became Res_Close) |
| `0014DAC0` | Res_SetContinuous | 2 | calls Task_SetContinuous; every streamer calls it with 0 right after Res_StartRead, so its reads pause after each chunk of load_buf |
| `0014DAD0` | Res_Release | 2 | calls Task_Release |
| `0014DAE0` | Res_Resume | 2 | calls Task_Resume |
| `0014DAF0` | Res_GetState | 2 | returns Task_GetState(handle): the read request's state (the queue's when the handle is NULL); it kills nothing |
| `0014DB00` | Res_StartRead | 2 | returns Task_Request(name, priority, buf): a free ResTask of the read queue, opened on the file and set to request 2 (read), as the handle; it sets no priority of a task |
| `0014DB10` | Res_RegisterPoller | 2 | stores a function in the next free res_pollers slot (Res_Init hands the table to Task_SetPollers); the image loader, item models, map SE, enemy manager and map stream register their per-frame steps with it |
| `0014DB60` | Res_Init | 2 | the game's set-up of the resource queue (Game_Boot): clears res_pollers and calls Task_Init with res_tasks and the ResIo of Res_Open, Res_Read, Res_Close and Res_WaitRead |
| `0014DC00` | Res_WaitRead | 2 | returns File_WaitRead(task->file, 0): polls whether the task's file read is still running; releases nothing |
| `0014DC10` | Res_Close | 2 | the close operation of the ResIo (ResIo.close): closes the task's file (File_Close) and clears ResTask.file; frees the name for the wrapper below |
| `0014DC50` | Res_Read | 1 |  |
| `0014DC70` | Res_Open | 0 |  |
| `0014DCD0` | Stam_FindChunk | 2 |  |
| `0014DDE0` | Coll_RayVsMesh | 1 |  |
| `0014E230` | Coll_CapsuleVsMesh | 1 |  |
| `0014E680` | Coll_SphereVsMesh | 1 |  |
| `0014EC00` | Coll_CylinderVsSegment | 0 |  |
| `0014EE10` | Coll_SphereVsSphere | 0 |  |
| `0014EF40` | Coll_SegmentVsSphere | 1 |  |
| `0014F0C0` | Coll_RayVsAabb | 1 |  |
| `0014F210` | Coll_SphereVsTriangle | 1 |  |
| `0014F520` | Coll_SweptVsTriangle | 1 |  |
| `0014F8C0` | Coll_BoxOverlap | 0 |  |
| `0014FA30` | Coll_RayVsModel | 1 |  |
| `00150020` | Coll_ClosestPointA | 0 |  |
| `00150160` | Coll_ClosestPointB | 0 |  |
| `001502A0` | Seg_Init | 1 |  |
| `00150350` | Coll_SweepSegments | 1 |  |
| `00150730` | Coll_SweepRecursive | 0 |  |
| `00150C00` | Coll_SphereVsPlane | 1 |  |
| `001511C0` | Coll_CapsuleVsRay | 1 |  |
| `00151900` | Coll_SweepCapsules | 0 |  |
| `00151B20` | Seg_ClosestPoints | 3 |  |
| `00151E50` | Coll_SweepSegmentsInit | 1 |  |
| `001520E0` | Coll_QueryMapCells | 0 |  |
| `00152700` | Coll_TestCellTriangles | 1 |  |
| `00152D90` | Coll_TestTriangle | 1 |  |
| `001531A0` | Pool_ListRemove | 2 | removes an element from a pool list: kind 1 closes the gap in the array (memcpy or Dma_SprCopy), kind 2 unlinks the block from the ring and frees it (Pool_Free); count drops by one |
| `00153360` | Pool_ListInsertAfter | 2 | inserts its third argument after its second in a pool list: kind 1 opens a gap in the array after that position and copies the record in, kind 2 links the block in after the given one |
| `001535B0` | Pool_ListAppend | 2 | adds an element at the end of a pool list: kind 1 copies elem_size bytes after the last record (growing the array with Pool_Realloc when full), kind 2 links the block in through Pool_ListInsertAfter |
| `001536F0` | Pool_InitList | 2 | sets a list block's list words to an empty ring (kind 2, count 0, next and prev the block itself) on a pool; Mdl_InitPool calls it for MdlPool's model and instance lists |
| `00153740` | GsPkt_BeginFrame | 1 |  |
| `00153770` | GsPkt_ResetFrame | 1 |  |
| `00153B50` | GsPkt_DrawFadeRect | 0 |  |
| `00153D80` | GsPkt_DrawClearRect | 0 |  |
| `00153FA0` | Gfx_SphereInFrustum | 1 |  |
| `001541E0` | Gfx_SetCullFar | 2 | sets the far distance Gfx_SphereInFrustum culls beyond (game_main.c passes 20000) |
| `001541F0` | GsPkt_AddRegData | 1 |  |
| `00154230` | GsPkt_EndADDirect | 1 |  |
| `001542D0` | GsPkt_BeginADDirect | 1 |  |
| `00154310` | GsPkt_PushTag | 1 |  |
| `00154390` | GsPkt_Nop | 2 |  |
| `001543A0` | GsPkt_AllocDirect | 1 |  |
| `001543E0` | GsPkt_SetReg | 3 |  |
| `00154420` | GsPkt_EndAD | 3 |  |
| `001544C0` | GsPkt_Flush | 1 |  |
| `001545D0` | GsPkt_BeginAD | 3 |  |
| `00154610` | GsPkt_SetLayerB | 0 |  |
| `00154700` | GsPkt_SetLayer | 1 |  |
| `001547F0` | GsPkt_SetLayerRange | 0 |  |
| `001548F0` | GsPkt_SetLayerTop | 0 |  |
| `001549D0` | GsPkt_CloseChain | 1 |  |
| `00154A70` | GsPkt_Commit | 1 |  |
| `00154A80` | GsPkt_Alloc | 3 |  |
| `00154AC0` | GsPkt_GetUsedQw | 1 |  |
| `00154AF0` | GsPkt_ResetLayer | 0 |  |
| `00154B00` | GsPkt_UploadMatrices | 2 | adds a DMA ref of 16 quadwords with VIF UNPACK to VU1 address 0: the four matrices at the argument (game_main.c passes matrix blocks) |
| `00154B70` | Gfx_BeginFramePacket | 2 | starts the frame's packet: copies the layer table in from scratchpad, opens layers, uploads the matrices and the VU1 constants, builds the frustum |
| `00155090` | Gfx_BuildViewMatrices | 0 |  |
| `001552A0` | Gfx_SendPacket | 2 | waits for the previous transfer, starts DMA channel 1 (VIF1) on the frame's packet chain and swaps the two packet buffers |
| `00155370` | Gfx_FlipBuffers | 2 |  |
| `00155460` | Gfx_UploadVu1Program | 0 |  |
| `001558F0` | Gfx_Nop | 2 |  |
| `00155900` | GsPkt_EndLayer | 1 |  |
| `001559C0` | GsPkt_PushLayer | 2 | pushes packet layer entry n on the layer stack and makes it current; it ends nothing (GsPkt_EndLayer pops) |
| `00155A90` | GsPkt_GetLayerCount | 0 |  |
| `00155AC0` | Draw_Rect | 1 |  |
| `00155BD0` | Draw_Sprite | 1 |  |
| `00155DB0` | Draw_Prim | 1 |  |
| `00156450` | Draw_CapsuleWire | 1 | Draw_DebugCapsule calls it with the capsule matrix and length / radius: it projects rings of a unit circle and two arcs per segment, raised by that height |
| `00156920` | Draw_DebugCapsule | 2 | its only callers draw collider and weapon capsules under game_settings.debug_lines; it scales a unit ring by the radius (pos.w), aims it along dir and passes the length (dir.w) to Draw_CapsuleWire |
| `00156AF0` | ScreenFx_DrawFlash | 0 |  |
| `00156CE0` | ScreenFx_DrawDistort | 0 |  |
| `00156F60` | ScreenFx_DrawLetterbox | 2 | draws the black bars at the top and bottom of the screen while game_settings.screen_ratio is 2 |
| `00157110` | ScreenFx_DrawFade | 2 | draws a full-screen fade: alpha |level - 0x80| with a blend that darkens below 0x80 and brightens above |
| `00157320` | ScreenFx_ClearDepth | 2 | draws full-screen strips with z = the argument, the alpha test failing with AFAIL ZB_ONLY and the depth test ALWAYS: only the depth buffer is written |
| `00157620` | WaterWarp_GetColor | 2 | returns screen_effects.water_warp.color, the tint WaterWarp_Draw multiplies by 128 into its vertex colour |
| `00157630` | WaterWarp_Draw | 2 | draws the frame back over itself through a 7x10 grid of quads whose texture coordinates are displaced by the blended grid points, tinted by WaterWarp.color; ScreenFx_DrawAll calls it while flags.water_warp is set |
| `00157D50` | WaterWarp_Update | 2 | moves each inner point of both 8x11 grids toward the mean of its four neighbours (a spring mesh), advances the blend t and, past 1, copies grid 1 into grid 0 and resets grid 1 |
| `00157FE0` | WaterWarp_ResetGrid | 2 | zeroes the velocities of one 8x11 grid of the water warp and scatters its inner points randomly, the border at 0 |
| `001580E0` | ScreenFx_DrawRadialBlur | 0 |  |
| `00158900` | ScreenFx_DrawMotionBlur | 0 |  |
| `00158BF0` | ScreenFx_DrawShift | 0 |  |
| `00158EE0` | ScreenFx_DrawColorFilter | 0 |  |
| `00159160` | ScreenFx_ProjectPoint | 0 |  |
| `00159310` | ScreenFx_SetEnabled | 0 |  |
| `00159340` | ScreenFx_SetRadialBlur | 2 | fills blur[0], the first radial blur: tint, alpha, ring radius and angle step, two copies (PointLight_Update passes its blend) |
| `00159400` | ScreenFx_SetFilterTarget | 2 | starts blending ScreenFx.filter, the colour filter, from its value to the given colour over the duration |
| `00159460` | ScreenFx_SetFadeColor | 0 |  |
| `00159480` | ScreenFx_InitRadialBlur | 2 | sets a ScreenFxBlur's defaults (small buffer at FBP 0x182, 256x128, two copies, tint and angles) |
| `00159500` | ScreenFx_EnableWaterWarp | 2 | sets flags.water_warp (resetting both grids when it turns on) and returns the warp's colour; its only caller, PlayerProc_UpdateMove, passes 1 while Player_CheckInWater holds and 0 otherwise |
| `00159590` | ScreenFx_EnableRadialBlur2 | 2 | sets flags.radial_blur2 and returns blur[1] |
| `001595C0` | ScreenFx_EnableRadialBlur | 2 | sets flags.radial_blur and returns blur[0] |
| `001595F0` | ScreenFx_EnableShift | 2 | sets flags.shift, the screen shift that follows the camera's motion (ScreenFx_DrawShift) |
| `00159620` | ScreenFx_EnableMotionBlur2 | 2 | sets flags.motion_blur2 and returns echo[1] |
| `00159650` | ScreenFx_EnableMotionBlur | 2 | sets flags.motion_blur and returns echo[0] |
| `00159680` | ScreenFx_DrawAll | 2 |  |
| `00159970` | ScreenFx_Update | 1 |  |
| `00159A60` | ScreenFx_Init | 1 |  |
| `00159D10` | File_HashName | 3 |  |
| `00159DD0` | Arc_LoadFile | 2 |  |
| `0015A080` | Arc_LoadFileTo | 1 |  |
| `0015A2F0` | File_GetEntry | 2 | stores the handle's directory entry (FileHandle.entry) in *out; ResTask keeps it as its entry |
| `0015A300` | File_GetBufSize | 2 | returns the buffer the file needs, ArcEntry.buf_size (Arc_LoadFileTo unpacks in place inside it), or FileHandle.size when flags bit 0 is set; Iop_LoadModulesFromArc memaligns that much before Arc_LoadFileTo |
| `0015A350` | File_GetSize | 2 | returns the file's unpacked size, ArcEntry.size, or FileHandle.size when flags bit 0 is set; ResTask stores it as its size |
| `0015A3A0` | File_WaitRead | 1 |  |
| `0015A470` | File_Read | 2 |  |
| `0015AB80` | File_Close | 2 |  |
| `0015ABD0` | Arc_FindByHash | 2 |  |
| `0015AD00` | Arc_Mount | 2 |  |
| `0015B040` | Cd_Init | 2 |  |
| `0015B110` | Light_OffsetAll | 0 |  |
| `0015B1C0` | Fog_SetReg | 0 |  |
| `0015B270` | Fog_ApplyDefault | 0 |  |
| `0015B360` | Light_UpdateFog | 2 | blends the colour and fog range of the lights in view by their intensity into this buffer's fog registers (VU1 fog parameters and FOGCOL), smoothed |
| `0015B6B0` | Fog_RangeToParams | 2 | turns a fog range (near, far, the fade at each) into the VU1 fog parameters, as Light_UpdateFog does |
| `0015B720` | Light_CalcIntensity | 0 |  |
| `0015B890` | LightGroup_Clear | 0 |  |
| `0015B900` | LightGroup_Get | 0 |  |
| `0015B980` | Light_Add | 0 |  |
| `0015BB40` | Light_SetAmbient | 0 |  |
| `0015BCA0` | Light_Init | 1 |  |
| `0015BDE0` | PointLight_CalcIntensity | 0 |  |
| `0015C0C0` | PointLight_Update | 0 |  |
| `0015C620` | PointLight_OffsetAll | 0 |  |
| `0015C6D0` | PointLightGroup_Clear | 0 |  |
| `0015C730` | PointLight_Add | 0 |  |
| `0015C8D0` | PointLight_Init | 0 |  |
| `0015C9E0` | Frame_IncCounter | 1 |  |
| `0015C9F0` | Iop_LoadModulesFromArc | 2 |  |
| `0015CB50` | Iop_Reboot | 3 |  |
| `0015CC40` | Mdl_ScaleLightAlpha | 2 | multiplies the alpha (w) of the five colours of an MdlLights (col[0..3], extra_col) by a factor; every caller passes a light set, no matrix |
| `0015CC80` | Mdl_LerpLightColors | 2 | lerps the five colours of an MdlLights (col[0..3], extra_col) towards a colour, keeping each alpha |
| `0015CD30` | Light_BuildModelLights | 2 | fills an MdlLights: four light directions from yaw/pitch angles in degrees with their intensities, the colours and the ambient; nothing about fog |
| `0015D300` | Light_UpdateDefaultLights | 2 | fills default_lights, the MdlLights models fall back on, from the default angle, colour and ambient tables |
| `0015D580` | Glow_Get | 2 | returns &glows[i], an entry of the 256 glows Glow_Add fills; its one caller (model.c) reads the radius and frame position and colour of a glow Glow_FindNear returned |
| `0015D5A0` | Glow_OffsetAll | 0 |  |
| `0015D650` | Glow_Reset | 0 |  |
| `0015D760` | Glow_GetParams | 0 |  |
| `0015D800` | Glow_SetParams | 0 |  |
| `0015D900` | Glow_UploadList | 2 | adds a DMA ref per glow id that unpacks its registers of this buffer to VU1 address 0x3C + 2n, for the models' lighting; it draws nothing |
| `0015DA00` | Glow_FindNear | 0 |  |
| `0015DB60` | Glow_Release | 2 | marks the glow released and unused and puts its index back on the free list |
| `0015DBF0` | Glow_Add | 0 |  |
| `0015DD90` | Glow_Init | 0 |  |
| `0015DEB0` | Vec_DistSqXZ | 2 |  |
| `0015DEE0` | Vec_DistXZ | 2 |  |
| `0015DF20` | Vec_DistSq | 3 |  |
| `0015DF50` | Vec_DistB | 3 |  |
| `0015DF90` | Lerpf | 3 |  |
| `0015DFA0` | Quat_Slerp | 2 |  |
| `0015E180` | Quat_ToMatrix | 2 |  |
| `0015E290` | Mtx_ToQuat | 2 |  |
| `0015E500` | Quat_FromAxisAngle | 2 |  |
| `0015E580` | Quat_ToMatrixB | 2 |  |
| `0015E690` | Mtx_LerpNormalize | 1 |  |
| `0015E730` | Mtx_LerpScaled | 1 |  |
| `0015E8C0` | Mtx_LerpNormalizeB | 1 |  |
| `0015E970` | Mtx_LerpScaledB | 1 |  |
| `0015EB20` | Mtx_Lerp | 2 |  |
| `0015EBB0` | Mtx_AxisAngle | 2 |  |
| `0015ED20` | Rand_Next | 3 |  |
| `0015ED70` | Noise_InitWrap | 2 |  |
| `0015ED80` | Noise_Eval | 1 |  |
| `0015F040` | Noise_Fbm | 1 |  |
| `0015F250` | Noise_Init | 2 |  |
| `0015F540` | Input_Update | 2 |  |
| `0015FC10` | Input_Poll | 2 |  |
| `0015FC60` | Input_Init | 2 |  |
| `0015FD90` | Vibe_StartLarge | 2 | starts a rumble on motor 1, which Vibe_Update sums, scales to 0-255 and hands to Pad_SetRumble for act[1], the graded large motor; the callers give it the larger amplitudes (50 against 5 or 10) |
| `0015FE20` | Vibe_StartSmall | 2 | starts a rumble on motor 0, which Vibe_Update hands to Pad_SetRumbleSmall for act[0], the on/off small motor |
| `0015FEB0` | Vibe_Update | 1 |  |
| `001601C0` | Vibe_Enable | 1 |  |
| `00160300` | Vibe_StopAll | 1 |  |
| `00160350` | Vibe_Clear | 1 |  |
| `00160370` | Fx_UpdateParticle | 2 | steps one FxParticle a frame (life, curves, its proc's update, motion, the draw record, child emission) and returns 1 when it ends; Sfx_UpdateAll calls it per particle |
| `00161030` | DegToRad | 3 |  |
| `00161060` | Fx_SpawnParticle | 1 |  |
| `00162490` | Fx_EvalShapeCurves | 2 | evaluates the effect header's curves into the FxShape where particles start (six vectors, five values) for the bits of curveMask |
| `00162700` | Fx_EmitNodes | 2 | spawns the particles due this frame from an instance's emitter node and its next siblings (Fx_SpawnBurst with no parent), counting them in FxNode.emitted |
| `001629E0` | Fx_EmitChildNodes | 2 | the same for the child nodes of a particle: Fx_SpawnBurst with the particle as parent, counting in FxParticle.emitted[depth] |
| `00162CE0` | Fx_EvalEmitterCurves | 2 | evaluates an emitter's curves (rate, start position, life, start velocity, spread, its exponent, inherited velocity) into an FxSample for the bits of curveMask |
| `00162F30` | Fx_SpawnBurst | 1 |  |
| `001631E0` | Fx_EvalCurveVec | 1 |  |
| `00163700` | Fx_EvalCurve | 1 |  |
| `00163A10` | Fx_RandomInSphere | 0 |  |
| `00163C40` | Fx_GetParent | 3 |  |
| `00163C80` | Fx_GetWorldMatrix | 1 |  |
| `00163D90` | Fx_GetWorldVel | 2 | returns the particle's velocity in world space (its vel through the matrices of up to three local parents); Fx_SpawnParticle adds a share of the parent's to the new particle's velocity |
| `00163FF0` | LightTex_Bind | 2 | finds this frame's 16x16 light texture for the TXFN digits, the model's light block and colour by LightTex_HashKey, builds it (LightTex_Build) when missing and calls its upload packet |
| `00164320` | LightTex_ResetBound | 2 | forgets the light texture bound last, so the next LightTex_Bind sends its packet again |
| `00164330` | LightTex_ReleaseVram | 2 | releases the resident texture whose VRAM the light textures are uploaded to |
| `00164350` | LightTex_BeginFrame | 2 | empties this frame's light texture cache and takes a resident texture's VRAM (Tex_Resident) as the upload address |
| `001643B0` | LightTex_InitAll | 2 | lays out the packets of both frames' 64 light textures and the 16x16 normals |
| `00164440` | LightTex_Build | 2 | lights 256 sphere normals with two directional lights (camera space, diffuse plus highlight) and writes the 16x16 texels |
| `00164940` | LightTex_InitNormals | 2 | fills the 16x16 table of sphere normals the light texture's texels are lit from |
| `00164A60` | LightTex_HashKey | 2 | hashes the light block (0xA0 bytes) and the colour into the key LightTex_Bind caches light textures by |
| `00164BB0` | LightTex_InitPacket | 2 | writes a light texture's DMA and GIF tags: a BITBLTBUF/TRXDIR image upload of 0x40 quadwords and the TEX0 that binds it |
| `00164CC0` | ScrCmd_GetArg0 | 2 |  |
| `00164CD0` | ScrCmd_Nop | 2 |  |
| `00164CE0` | ScrCmd_GetVar | 1 |  |
| `00164DC0` | ScrCmd_SetVar | 1 |  |
| `00164E80` | ScrCmd_ResetAllSlots | 0 |  |
| `00164EC0` | ScrCmd_NopB | 2 |  |
| `00164ED0` | ScrCmd_NopC | 2 |  |
| `00164EE0` | ScrCmd_SendEvent | 1 |  |
| `00164EF0` | ScrCmd_NopD | 2 |  |
| `00164F00` | ScrCmd_NopE | 2 |  |
| `00164F10` | Script_ResetSlot | 1 |  |
| `00164F60` | Script_GetResultF32 | 1 |  |
| `00164F90` | Script_GetResultS8 | 1 |  |
| `00164FC0` | Script_GetResultU8 | 1 |  |
| `00164FF0` | Script_SetArgF32 | 1 |  |
| `00165030` | Script_SetArgS8 | 1 |  |
| `00165070` | Script_SetArgU8 | 1 |  |
| `001650B0` | Script_SetArgS16 | 1 |  |
| `001650F0` | Script_SetArgU16 | 1 |  |
| `00165130` | Script_GetArgPtr | 2 |  |
| `00165150` | Script_ResolveOperand | 1 |  |
| `00165260` | Script_StoreStack | 3 | writes the value at off in the slot's stack window (stack_base + 0x158), the mirror of Script_LoadStack; Script_OpArith calls it for destination kind 2 |
| `00165340` | Script_StoreGlobal | 0 |  |
| `00165400` | Script_StoreTable | 3 | writes the value into variable table key & 0xFF (script_local_ptrs, the enemy and map tables) at off; Script_OpArith calls it for destination kind 1, it loads nothing |
| `001655C0` | Script_LoadStack | 0 |  |
| `001656B0` | Script_LoadGlobal | 0 |  |
| `00165770` | Script_LoadTable | 3 | reads variable table key & 0xFF at off into the operand; Script_FetchOperand calls it for kind 1 beside Script_LoadStack (2) and Script_LoadGlobal (3) |
| `00165940` | Script_FetchOperand | 2 |  |
| `00165A30` | Script_OpArith | 1 |  |
| `00165DF0` | Script_OpCompare | 1 |  |
| `00166170` | Script_Exec | 2 |  |
| `00166970` | Script_FindLabel | 1 |  |
| `00166C10` | Script_RunEvent | 2 |  |
| `00166CC0` | Script_RunAll | 1 |  |
| `00166DA0` | Script_SendEventImpl | 1 |  |
| `00166F80` | Script_SendEvent | 2 |  |
| `00166F90` | Script_InitContext | 1 |  |
| `00167030` | Sfx_Release | 1 |  |
| `001670E0` | Sfx_Free | 1 |  |
| `00167240` | Sfx_RequestStop | 1 |  |
| `00167260` | Sfx_GetScale | 2 |  |
| `00167270` | Sfx_SetScale | 2 |  |
| `00167280` | Sfx_GetAlpha | 2 |  |
| `00167290` | Sfx_SetAlpha | 2 |  |
| `001672A0` | Sfx_GetAttack | 1 |  |
| `001672B0` | Sfx_SetAttack | 1 |  |
| `00167310` | Sfx_AimMatrix | 0 |  |
| `00167580` | Sfx_ReleaseOwned | 0 |  |
| `001675D0` | Sfx_GetOwner | 1 |  |
| `00167600` | Sfx_SetOwner | 1 |  |
| `00167640` | Sfx_SetEnabled | 2 | sets FxInstance.enabled: emission and time run only while it is set, billboards draw with alpha 0 and model particles not at all while it is clear |
| `00167670` | Sfx_SetLine | 1 |  |
| `001676E0` | Sfx_GetMatrix | 1 |  |
| `00167710` | Sfx_SetPosition | 1 |  |
| `00167740` | Sfx_SetMatrixOrAim | 0 |  |
| `001677C0` | Sfx_SetTransform | 1 |  |
| `00167850` | Sfx_OffsetAll | 1 |  |
| `001679E0` | Sfx_SortByDepth | 0 |  |
| `00167C90` | Sfx_DrawMesh | 0 |  |
| `00168480` | Sfx_DrawBillboard | 0 |  |
| `00168A40` | Sfx_DrawAll | 1 |  |
| `00168D70` | Fx_EndParticle | 2 | ends a particle: the first call runs its proc's end, stops its sound, raises event 1 and marks it dead; the next returns it to the free list (Fx_FreeParticle) |
| `00169030` | Sfx_UpdateInstances | 2 | per live instance: range check against the fog distance, camera-fixed matrix, frees it when stopped and empty, else Sfx_StepInstance; returns the number of live instances |
| `00169400` | Sfx_UpdateAll | 1 |  |
| `00169630` | Fx_CopyLastFramePrims | 2 | copies every active particle's draw record of the other buffer into the current one; nothing is culled |
| `00169780` | Sfx_CompactPool | 3 |  |
| `00169790` | Sfx_PlanCompactPool | 3 |  |
| `001697A0` | Sfx_StepInstance | 2 | advances an instance's time (looping or stopping at the header's period) and emits from its nodes (Fx_EmitNodes) while enabled |
| `001698E0` | Sfx_ResetTree | 0 |  |
| `00169B50` | Sfx_Spawn | 2 |  |
| `00169BB0` | Sfx_IsLoaded | 2 |  |
| `00169BD0` | Sfx_SpawnFromStam | 2 |  |
| `00169D00` | Sfx_FreeStam | 2 | calls Mdl_Free on each non-null entry of the list Sfx_LoadStam fills (MapObjArea.sfx_list, Actor.sfx_list) and clears it; its callers are the area and enemy release paths |
| `00169D70` | Sfx_LoadStam | 1 |  |
| `00169F40` | Sfx_Create | 2 |  |
| `0016A9D0` | Sfx_BuildNodeTree | 0 |  |
| `0016AB50` | Sfx_ClearAll | 1 |  |
| `0016AD10` | Sfx_InitSystem | 1 |  |
| `0016AE30` | Sfx_LoadSystemStam | 1 |  |
| `0016AF40` | Fx_FreeParticle | 2 | unlinks a particle from its live list and its node's sibling chain, pushes it on the free list and counts it free |
| `0016B0F0` | Fx_AllocParticle | 2 | pops a particle off the free list onto the live list (1: depth sorted), links it before the node's head and marks it active |
| `0016B200` | Sfx_SetDrawLayer | 1 | sets FxHeader.b3, which makes Sfx_DrawAll open the instance with GsPkt_SetLayer instead of GsPkt_SetLayerB; no owner is involved |
| `0016B230` | Sfx_GetFreeSlots | 1 |  |
| `0016B280` | Mdl_FlushLayer | 0 |  |
| `0016B2D0` | Mdl_SetLayerSlot | 2 | opens packet layer mode.layer + base at slot n (GsPkt_SetLayer), unless that layer and slot are open already; nothing about textures |
| `0016B360` | Mdl_SetLayer | 2 | opens the packet layer of an instance: by the depth of the model's centre when mode.depth_sort is set (Mdl_SetLayerByDepth), else layer mode.layer + base at the top |
| `0016B480` | Mdl_SetLayerFixed | 2 | opens packet layer mode.layer + base at the top unless it is open already: Mdl_SetLayer's fixed case without an instance |
| `0016B500` | Mdl_SetLayerByDepth | 2 | opens packet layer mode.layer + base at a slot from the screen depth of a point (0..32000 to 511..0, GsPkt_SetLayerB) |
| `0016B600` | Mdl_DecodeMorphKey | 2 | decodes a packed morph key of Mdl_Animate (formats 2 and 3): per value two bits of the key's kinds pick 0, 1 or an entry of the value table; no vertices |
| `0016B730` | Mdl_DecodeBoneKey | 2 | decodes a packed bone key of Mdl_Animate (formats 2 and 3): the seven vectors of a key (position, rotation, scale and tangents), 0, 1, a repeat of the previous or an entry of the value table, positions scaled |
| `0016B960` | Mdl_UploadLightsCopy | 2 | Mdl_UploadLights with the copy flag set; draws nothing |
| `0016B970` | Mdl_UploadLights | 2 | sends the frame header and a light set to VU1 (0x2A, 0x2B; copied into the packet or referenced), first turning the nearest glows into point lights (Glow_UploadList) or into the last directional lights; draws nothing |
| `0016BD00` | Mdl_ClipFrustum | 0 |  |
| `0016C350` | Mdl_DrawWithOverlay | 0 |  |
| `0016C7E0` | Mdl_DrawMeshes | 1 |  |
| `0016CD80` | Mdl_DrawMeshesB | 1 |  |
| `0016D380` | Mdl_DrawMesh | 2 | draws one mesh of the model, the one its index argument names (callers loop over the meshes), with the translucent flag the last argument gives |
| `0016D830` | Mdl_DrawBoneMesh | 2 | draws the mesh of one bone of the frame (MdlBone.index, nothing for the root's 0xFF) with that bone's matrix (Mdl_UploadBone) |
| `0016DC70` | Mdl_UploadBone | 2 | sends one bone's matrix, its morph weights, the mode quadword and a vector of the bone to VU1 and runs the setup program; no strip |
| `0016DED0` | Mdl_UploadMeshBones | 2 | sends a mesh's bone matrix (and, for a skinned instance, the matrices of the bones it blends), its morph weights and the mode quadword to VU1 and runs the setup program; no strip |
| `0016E760` | Mdl_EmitBatchesPerMaterial | 2 | for a mesh without a material: per batch binds the batch's own material (Mdl_BindMaterial), then sends its GIF tag and vertex data and runs the mesh program |
| `0016EB70` | Mdl_EmitBatchesCulled | 2 | sends a mesh's batches one packet each, culling each batch by its bounds when the mesh is partly outside, and runs the clipping program for those that need it |
| `0016EF70` | Mdl_EmitBatches | 2 | sends all batches of a mesh inside the guard band in one packet (GIF tag, vertex data, the mesh program), or only game_settings.only_strip |
| `0016F280` | Mdl_SetTestMode | 2 | sets the GS TEST_1 register (alpha test reference, ZTST always or GEQUAL, AFAIL to the frame buffer only) and PABE 0 from the draw mode; no blend register |
| `0016F410` | Mdl_SetTextures | 2 | stores the texture archive a model binds from (MdlRes.textures, which Mdl_BindMaterial searches) and the flag Mdl_Free tests before freeing that archive |
| `0016F440` | Mdl_BindMaterial | 2 | sends a material to VU1, sets ALPHA_1 and PABE from it and binds its texture and its sprite's light texture, filling the draw flags |
| `0016F950` | Mdl_Load | 2 | makes a MdlRes from a model file (STAM root chunk) in a model pool and relocates it (Mdl_Relocate); the pool frees the file with the model |
| `0016FB80` | Mdl_LoadAnimModels | 2 | makes a MdlRes of every STAM chunk under the STOI chunks of an area's file and returns each with its TANI motion table (count and offset), which map_object_all.c stores in MapObjArea.animations |
| `0016FF80` | Mdl_FindMotionTable | 2 | returns the offset in the model's file of its TANI chunk, the animation-to-motion table item_object.c reads motion ids from |
| `00170000` | Mdl_LoadChunk | 0 |  |
| `00170250` | Mdl_Free | 0 |  |
| `00170380` | Mdl_Relocate | 1 |  |
| `00170E90` | Mdl_ReleaseTexAnims | 0 |  |
| `00170F40` | Mdl_RegisterTexAnims | 0 |  |
| `00171050` | Mdl_GetSectionPtrs | 1 |  |
| `001710D0` | Mdl_StartMotion | 2 | sets the instance's motion, speed and blend times and starts its frame below 0 by the blend, copying the current pose into both frames' blend_pose; Enemy_PlayMotion calls it with the motion table's id, speed and blend |
| `00171260` | Mdl_Nop | 2 |  |
| `00171270` | Mdl_UpdateBoneMatrices | 0 |  |
| `00171540` | Mdl_UpdateBoneMatricesCur | 0 |  |
| `00171550` | Mtx_MaxAxisScale | 2 |  |
| `001715B0` | Mdl_GetFrameData | 0 |  |
| `00171610` | Mdl_CopyOtherFrame | 2 | copies the matrix and base matrix of every bone of the instance's other frame into the current one; resets nothing |
| `001717A0` | Mdl_RunMotionEvents | 0 |  |
| `00171980` | Mdl_BlendMotion | 0 |  |
| `00171AF0` | Mdl_AnimateBones | 2 | Mdl_Animate of a range of bones (start, count) into the current frame |
| `00171B30` | Mdl_AnimateIntoFrame | 2 | Mdl_Animate of all bones into the frame the argument selects |
| `00171B70` | Mdl_AnimateAll | 2 | Mdl_Animate of all bones into the current frame |
| `00171BB0` | Mdl_Animate | 2 |  |
| `00173F70` | Mdl_GetMotionLength | 0 |  |
| `00173FD0` | Mtx_Compose | 2 |  |
| `001741D0` | Gfx_EndScene | 0 |  |
| `00174230` | Mdl_CreateInstance | 0 |  |
| `001745D0` | Mdl_DestroyInstance | 0 |  |
| `00174620` | Mdl_InitPool | 0 |  |
| `001746A0` | Gfx_InitGifTagTables | 2 | fills the GIFtag tables model_emit uses: per vertex count and PRIM bit combination (IIP, TME, FGE, ABE, AA1) the tags for triangle lists and strips; nothing about animated textures |
| `00174980` | TexAnim_DrawFrame | 0 |  |
| `00175150` | TexAnim_Draw | 0 |  |
| `001752A0` | TexAnim_Update | 0 |  |
| `001754C0` | TexAnim_Build | 0 |  |
| `001757C0` | TexAnim_SetScroll | 0 |  |
| `00175850` | TexAnim_GetFrame | 0 |  |
| `001758B0` | TexAnim_Release | 0 |  |
| `001759D0` | TexAnim_Register | 0 |  |
| `00175B10` | TexAnim_Tick | 0 |  |
| `00175B40` | TexAnim_FreeAll | 0 |  |
| `00175BB0` | TexAnim_DrawAll | 0 |  |
| `00175C80` | TexAnim_Init | 0 |  |
| `00175CD0` | Tex_Upload | 0 |  |
| `00176350` | Tex_UploadQueued | 1 |  |
| `00176440` | Tex_QueueUpload | 2 | queues the texture for upload at the current packet layer (one entry per texture and layer, with the DMA tag the layer continues from); Tex_Bind calls it, Tex_UploadQueued sends the queue |
| `00176550` | Tex_SetTex0 | 1 |  |
| `00176710` | Tex_CalcVramSize | 0 |  |
| `001769C0` | Vram_Reset | 0 |  |
| `00176A40` | Tex_UploadQueuedWrap | 0 |  |
| `00176A60` | Tex_BeginFrame | 0 |  |
| `00176AE0` | Tex_FlushAll | 1 |  |
| `00176B10` | Tex_Bind | 1 |  |
| `00176BC0` | Tex_BindFlush | 1 |  |
| `00176BF0` | Vram_AllocForTex | 0 |  |
| `00176FB0` | Vram_ReleaseBlock | 3 | its body takes the block off the busy ring, merges its space into a free neighbour or puts it on the hole ring, and sets the owner texture's block to -1; Tex_Release, Vram_AllocForTex (evicting non-resident textures), Vram_Init and Vram_Reset call it to give blocks back |
| `00177380` | Vram_FreeBlock | 0 |  |
| `00177570` | Tex_Release | 1 |  |
| `001777C0` | Tex_Resident | 0 |  |
| `00177AF0` | Tex_Find | 1 |  |
| `00177B20` | Tex_FindByHash | 1 |  |
| `00177BB0` | Tex_Lookup | 1 |  |
| `00177F80` | Tex_HashName | 2 |  |
| `00178030` | Tex_ReleaseList | 0 |  |
| `00178080` | Tex_RegisterTtix | 0 |  |
| `001781A0` | Vram_Init | 0 |  |
| `00178760` | Timer_Update | 3 |  |
| `001787A0` | Timer_GetTicks | 3 |  |
| `001787C0` | Timer_IntrHandler | 2 |  |
| `001787F0` | Timer_Init | 3 |  |
| `00178870` | Display_BuildProjection | 3 | builds a perspective matrix: unit matrix, x/y scale = screen_scale / 1024, z = (f+n)/(f-n), w = -2fn/(f-n); game_main calls it with (640, 1, 65536) |
| `00178910` | Vram_Clear | 1 |  |
| `001789E0` | Dma_SprCopy | 1 |  |
| `00178C00` | Dma_SprClear | 1 |  |
| `00178D20` | Dma_SprInit | 1 |  |
| `00178DB0` | Dma_ClearBuffer | 1 |  |
| `00178DD0` | Lz_StreamStep | 1 |  |
| `00178F50` | Lz_StreamInit | 0 |  |
| `00178FD0` | Lz_GetPackedOffset | 2 | returns (buf_size - (packed_size + 1)) & ~15 of the stream's ArcEntry for a compressed file, 0 for a stored one: the offset in the buffer where the packed data goes so it unpacks in place (the same sum Lz_StreamInit and Arc_LoadFile make); it tests nothing |
| `00179040` | Lz_Decompress | 2 |  |
| `00179720` | Bits_Read | 2 |  |
| `001797E0` | Lz_DecompressB | 1 |  |
| `00179DB0` | Map_FindMessage | 2 | looks up a message by id in the message table (MapObjArea.msg) of the loaded area with the given id and returns it; both callers hand the result to Msg_ShowWrap |
| `00179E50` | Event_FindEnemyBySpawn | 2 | returns the first actor that is not the player whose Enemy_GetSpawnId and Enemy_GetAreaId match its two arguments (MapCmd_GetEnemyPosition / Rotation pass args 0 and 1); no motion is compared |
| `00179F10` | Event_CheckTalk | 0 |  |
| `00179F80` | Event_CheckTrigger | 0 |  |
| `0017A480` | Event_IsPlayerFacing | 0 |  |
| `0017A640` | MapCmd_SetUnusedByte | 2 | script command (the last of map_cmd_table): stores byte arg 0 in map_cmd_unused_byte, which no code reads |
| `0017A650` | MapCmd_FadeTo | 1 |  |
| `0017A790` | MapCmd_NotifyEnemies | 0 |  |
| `0017A850` | MapCmd_SetGroupOverride | 2 | calls Map_SetGroupOverride(arg 0, arg 1) for areas below 201 |
| `0017A890` | MapCmd_GetFlagByte | 2 | returns byte arg 1 of map state arg 0's flag words (MapState_GetWord(map, byte / 4) >> byte % 4 * 8) as a u8 |
| `0017A920` | MapCmd_SetFlagByte | 2 | replaces byte arg 1 of map state arg 0's flag words with arg 2 (mask and shift by byte % 4) |
| `0017AA40` | MapCmd_GetButtonPressed | 3 | returns input_ports[0].pressed masked with one of twelve button bits picked by arg 0; no player stat is read |
| `0017ABB0` | MapCmd_NopA | 2 |  |
| `0017ABC0` | MapCmd_NopB | 2 |  |
| `0017ABD0` | MapCmd_GetLight | 0 |  |
| `0017ADE0` | MapCmd_SetLight | 0 |  |
| `0017AF20` | MapCmd_GetGlow | 0 |  |
| `0017B060` | MapCmd_SetGlow | 0 |  |
| `0017B0F0` | MapCmd_LerpLightDef | 3 | sets light definition arg 1 of the area to the blend of definitions arg 2 and arg 3 by arg 4 (Map_GetLightDef), the rows chosen by the flag bits of arg 5, then rebuilds the area's lights (Map_BuildLights); no object is moved |
| `0017B410` | MapCmd_SetLightDefB | 2 | writes args 2-5 into row 4 of light definition arg 1 (Map_GetLightDef) and arg 6 into row 5's x unless it is -100, then rebuilds the area's lights (Map_BuildLights); a second, shorter setter beside MapCmd_SetLightDef |
| `0017B4D0` | MapCmd_SetLightDef | 3 | writes args 2-15 into rows 1, 3, 4 and 5 (x, y) of light definition arg 1 (Map_GetLightDef), then rebuilds the area's lights (Map_BuildLights) |
| `0017B5A0` | MapCmd_GetLightDef | 3 | copies rows 1, 3, 4 and 5 (x, y) of light definition arg 1 (Map_GetLightDef) to result args 2-15, the same fields MapCmd_SetLightDef writes |
| `0017B730` | MapCmd_GetObjectLight | 2 | stores MapObj_GetLight(arg 0, arg 1): the object's MapObjState.light_index (MapCmd_GetLight is the one for Light records) |
| `0017B780` | MapCmd_SetObjectLight | 2 | calls MapObj_SetLight(arg 0, arg 1, arg 2), which stores the light set in the object's MapObjState.light_index |
| `0017B7A0` | MapCmd_GetPlayerAreaId | 3 | stores the id of player_map_area's area, 0 when the player stands in none |
| `0017B800` | MapCmd_SetObjectAnimLoop | 2 | stores arg 2 in MapObjState.anim_loop of the area's object whose entry id is arg 1; visibility is not touched |
| `0017B8A0` | MapCmd_SetObjectIdleAnim | 2 | stores arg 2 in MapObjState.idle_anim of the area's object whose entry id is arg 1; visibility is not touched |
| `0017B930` | MapCmd_FindPartState | 2 | returns the MapPartState (MapObjArea.part_states) parallel to the area's MapPart whose id matches, NULL for none; no object node is read |
| `0017B9E0` | MapCmd_SetPartFlag | 1 | sets bit 0 of MapPartState.flags of part arg 1 in area arg 0 (MapCmd_FindPartState) to arg 2; what the bit means is not known |
| `0017BA30` | MapCmd_RequestMapBgmBank | 2 | calls Snd_RequestMapBgmBank(), which requests the area's BGM bank (bank group 2); no stream is started |
| `0017BA40` | MapCmd_StopSe | 1 |  |
| `0017BA50` | MapCmd_PlaySeAt | 1 |  |
| `0017BAC0` | MapCmd_PlaySeOnObject | 0 |  |
| `0017BC00` | MapCmd_PlaySeAtXYZ | 1 |  |
| `0017BC50` | MapCmd_PlaySeOnObjectB | 0 |  |
| `0017BD70` | MapCmd_LerpFog | 2 | finds three fog records of an area by id (Map_FindFog) and sets the first to the blend of the other two |
| `0017BF50` | MapCmd_GetFog | 2 | finds a fog record of an area by id (Map_FindFog) and copies its fields into the script's arguments |
| `0017C150` | MapCmd_SetFog | 2 | finds a fog record of an area by id (Map_FindFog) and writes the script's arguments into its fields |
| `0017C270` | MapCmd_GetTimer | 0 |  |
| `0017C2A0` | MapCmd_AdjustBusy | 2 | moves map_busy_count down (mode 0) or up (mode 1) within limits picked by arg 1, reports in arg 2 whether it moved, and calls Game_SetBusy(count > 0) |
| `0017C490` | MapCmd_SetBgColor | 2 | passes its five arguments to MapObj_SetBgColor |
| `0017C4B0` | MapCmd_GetBgColor | 2 | calls MapObj_GetBgColor(arg 0, &arg 1..4) |
| `0017C540` | MapCmd_GetEnemyRotation | 1 |  |
| `0017C620` | MapCmd_GetEnemyPosition | 1 |  |
| `0017C6D0` | MapCmd_SetPartLight | 2 | calls MapObj_SetPartLight(arg 0, arg 1, arg 2), which sets MapPart.light_index of the area's part with that id; no node flag is set |
| `0017C6F0` | MapCmd_LerpLight | 3 | sets light arg 1 to light arg 2 * (1 - t) + light arg 3 * t (colour, range, intensity, exponent), as MapCmd_LerpFog does for fogs |
| `0017C890` | MapCmd_RequestEvent | 0 |  |
| `0017C930` | MapCmd_SetRespawn | 3 | sets or clears the spawn's bit in MapObjArea.respawn_enabled (clearing respawn_held when set) for spawn id arg 1 of area arg 0 |
| `0017CA10` | MapCmd_IsBusy | 0 |  |
| `0017CA60` | MapCmd_Sqrt | 3 | writes sqrtf(arg 0) to result arg 1 |
| `0017CAA0` | MapCmd_SetTexScroll | 1 |  |
| `0017CAC0` | MapCmd_SpawnItem | 2 | calls MapObj_SpawnItem(item arg 0, position args 1-3, rotation args 4-6, ..., area arg 11, ground arg 12); no effect is positioned (the old MapCmd_SpawnItem is now MapCmd_TestOrMoveItem) |
| `0017CB50` | MapCmd_Random | 2 |  |
| `0017CBA0` | MapCmd_AccessWaterWarpColor | 2 | map script command: mode 0 writes the three arguments into the water warp's colour (WaterWarp_GetColor), any other mode reads it into the three output arguments |
| `0017CC80` | MapCmd_DropItem | 2 | calls MapObj_DropItem(arg 0, arg 1) |
| `0017CC90` | MapCmd_GetMaxHp | 3 | writes PlayerData_Get()->summary.hp_max to result arg 0 |
| `0017CCE0` | MapCmd_DamagePlayer | 3 | calls Player_ApplyDamage with its four arguments |
| `0017CD00` | MapCmd_AddPlayerStatus | 3 | calls Player_AddStatus with its three arguments |
| `0017CD10` | MapCmd_GetStatusLevel | 3 | writes PlayerData_GetStatusLevel(arg 0) to result arg 1 |
| `0017CD50` | MapCmd_RollStatusEffect | 2 | fills a seven-entry rate array with arg 1 (or 1000000 when arg 2 is 1) at status arg 0 and passes it to Player_RollStatusEffect |
| `0017CE20` | MapCmd_PushPlayer | 2 | builds a vector from its three float arguments and hands it to Player_Push, which only stores an impulse that the next player update adds to the velocity once |
| `0017CE60` | MapCmd_RemoveItem | 0 |  |
| `0017CE70` | MapCmd_AddItem | 0 |  |
| `0017CE80` | MapCmd_GetPlayerRotation | 3 | stores the player body's rot x, y, z in degrees; the position is MapCmd_GetPlayerPos's |
| `0017CF40` | MapCmd_SetPlayerRotation | 3 | sets the player body's rot x, y, z from three angles in degrees |
| `0017CFB0` | MapCmd_SetPlayerPos | 3 | sets the player position to (arg 0, arg 1, arg 2) with Player_SetPosAndYaw |
| `0017D000` | MapCmd_GetDistToObject | 0 |  |
| `0017D0E0` | MapCmd_IsPlayerRunning | 3 | stores ActorCtl.running of Player_GetCtl, 0 without one |
| `0017D130` | MapCmd_GetEquip | 0 |  |
| `0017D170` | MapCmd_GetItemCount | 3 | writes Inventory_GetEntry(argument 0)->count, the held count of that item, to the result argument (0 for a bad id) |
| `0017D1C0` | MapCmd_ConvertIntFloat | 2 | mode 0 stores the float arg 1 as an int in arg 0, mode 1 the int arg 0 as a float in arg 1 |
| `0017D240` | MapCmd_GetPlayerYaw | 3 | stores the player body's rot y, wrapped to -180..180 degrees |
| `0017D300` | MapCmd_GetHp | 3 | stores PlayerData summary.hp, beside MapCmd_GetMaxHp's hp_max |
| `0017D350` | MapCmd_GetPlayerPos | 3 | stores Player_GetHeadPos's x, y, z |
| `0017D3D0` | MapCmd_SetObjectAlpha | 0 |  |
| `0017D480` | MapCmd_SetObjectsAlpha | 0 |  |
| `0017D5B0` | MapCmd_RotateObject | 2 | replaces the rotation of the object's transform (MapObj_GetTransform/SetTransform) by Mtx_AxisAngle(axis args 2-4, angle arg 5), keeping its translation |
| `0017D6E0` | MapCmd_RotateObjectRel | 2 | multiplies the object's transform (MapObj_GetTransform/SetTransform) by Mtx_AxisAngle(axis args 2-4, angle arg 5) |
| `0017D810` | MapCmd_MoveObject | 2 | adds args 2-4 to the translation of the object's transform (MapObj_GetTransform/SetTransform): the relative move, while the old ...Rel one sets the position |
| `0017D930` | MapCmd_GetNewGamePlus | 3 | stores Save_GetNewGamePlus() |
| `0017D960` | MapCmd_SetObjectPos | 2 | sets the translation of the object's transform (MapObj_GetTransform/SetTransform) to args 2-4: an absolute position, not a relative move |
| `0017DA60` | MapCmd_GetObjectPos | 2 | stores the translation row of MapObj_GetTransform(arg 0, arg 1), the object's MapObjState.transform (runs after MapCmd_GetObjectPos became MapCmd_GetBonePos) |
| `0017DB40` | MapCmd_ShakeCamera | 2 | passes its four float arguments to Camera_StartShake (amplitudes x and y, decay, frames) |
| `0017DB60` | MapCmd_Vibrate | 1 |  |
| `0017DC00` | MapCmd_SpawnSfx | 2 | calls MapObj_SpawnSfx(arg 0, arg 1, &pos, &dir) with two vectors from args 2-7 |
| `0017DC70` | MapCmd_GetFloorPart | 2 | stores MapObj_GetFloorPart(&area_id), the part the player stands on, or -1 when the player's area is not arg 1 |
| `0017DCD0` | MapCmd_GetFloorEntry | 2 | stores MapObj_GetFloorEntry(), the object the player stands on (-1 for none) |
| `0017DD10` | MapCmd_SetObjectFlag | 0 |  |
| `0017DD90` | MapCmd_GetBonePos | 2 | stores the translation row of MapObj_GetBoneMatrix(arg 0, arg 1, arg 2): the world position of mesh arg 2 of the object's model, not the object's own transform |
| `0017DE40` | MapCmd_SetObjectAnimFrame | 2 | calls MapObj_SetAnimFrame on the node with anim, flags, frame and speed from args 2-5 |
| `0017DEA0` | MapCmd_TriggerObject | 2 | calls MapObj_TriggerById(arg 0, arg 1) |
| `0017DEB0` | MapCmd_ResetObject | 2 | calls MapObj_ResetById(arg 0, arg 1) |
| `0017DEC0` | MapCmd_GetObjectAnimLength | 2 | stores MapObj_GetAnimLengthById(arg 0, arg 1, arg 2): the length of the object's motion, not its current frame |
| `0017DF20` | MapCmd_TestOrMoveItem | 2 | mode arg 0: 0 stores Save_TestItemBit(arg 1), the found bit the databook reads; 1 offsets map item arg 2 of area arg 1 (ItemObj_OffsetAll) by args 4, 9, 10 and sets it with ItemMdl_SetTransform, storing the result in arg 5 |
| `0017E050` | MapCmd_RunAction | 2 | runs one of eight actions picked by arg 0 (clear a status, add an item, clear an item's new flag, close the message, set a part's light, play or stop a sound, open the map sheet); no music |
| `0017E150` | Script_SetPartsLight | 2 | a static helper, not a command (MapCmd_RunAction's mode 6 calls it): sets MapPart.light_index to the light (-1..31) on every part of the area whose id matches; frees the command name for the handler that calls MapObj_SetPartLight |
| `0017E220` | MapCmd_QueryEnemies | 0 |  |
| `0017E260` | MapCmd_SetSfxPos | 2 | reads the sfx matrix, puts its translation at args 3-5 (mode 1) or at a node's matrix (mode 2) and writes it back with MapObj_SetSfxMatrix |
| `0017E370` | MapCmd_SetSfxVisible | 2 | calls MapObj_SetSfxVisible(arg 0, arg 1, arg 2), which shows or hides the area effect by hand |
| `0017E390` | MapCmd_SetSfxTransform | 0 |  |
| `0017E5B0` | MapCmd_SetSfxAlpha | 2 | calls Sfx_SetAlpha on the effect of the area's sfx entry arg 1 |
| `0017E760` | MapCmd_GetSfxAlpha | 2 | stores Sfx_GetAlpha of the area's sfx entry arg 1, -1 when there is none |
| `0017E940` | MapCmd_SetSfxScale | 2 | calls Sfx_SetScale on the effect of the area's sfx entry arg 1 |
| `0017EAF0` | MapCmd_GetSfxScale | 2 | stores Sfx_GetScale of the area's sfx entry arg 1, -1 when there is none |
| `0017ECD0` | MapCmd_ShowMessage | 2 | shows Msg_GetText(arg 0) with Msg_ShowWrap and stores its result in arg 1 |
| `0017ED20` | MapCmd_ShowMapMessage | 2 | shows the area's message Map_FindMessage(id / 1000, id % 1000) with Msg_ShowWrap and stores its result in arg 1 |
| `0017EDB0` | MapCmd_NopC | 2 |  |
| `0017EDC0` | Ui_DrawScrollFrameEx | 2 | the same frame at y 166 with its own slide and track, the arrows shown on the caller's flag (the save menu's slot list) |
| `0017F0D0` | Ui_DrawScrollFrame | 2 | draws layout 5's list 4 sliding in by 80 px (with UiProc_DrawIcon's swinging arrows) and its scroll bar; the option pages call it; no item icon |
| `0017F3D0` | UiAnim_IsDone | 1 |  |
| `0017F470` | UiAnim_SetTarget | 1 |  |
| `0017F5C0` | UiAnim_UpdateAll | 1 |  |
| `0017F650` | UiAnim_Bind | 1 |  |
| `0017F7C0` | UiAnim_SetVisible | 1 |  |
| `0017F840` | UiAnim_Get | 1 |  |
| `0017F890` | UiAnim_Set | 2 |  |
| `0017F990` | UiAnim_Draw | 0 |  |
| `0017FF70` | Movie_Play | 2 |  |
| `00180110` | Title_GetCardKinds | 2 | returns SaveSys_GetCurCardKind of port 0 and of port 1 coded in two nibbles (kind 0: 3, kind 2: 1, kind 1: 0); the title's card check reads it; nothing about movies |
| `001801F0` | Title_ScanCard | 2 | scans the card in the given port (SaveSys_SetPort, SaveSys_StartScan) and returns 1 (no save files), 2 (save files), +4 when system file 3 is there, 0 while busy; the title's card check calls it per port |
| `001803B0` | UiProc_SetRedTable | 2 | stores the table UiProc_DrawText looks entries up in to draw their text red (0x80404080); the shop clears it |
| `001803C0` | UiProc_SetBadgeTable | 2 | stores the table UiProc_DrawText looks entries up in to draw sprite group 24 over them; the shop passes its table |
| `001803D0` | UiProc_SetMarkedKeys | 2 | stores the two keys UiProc_DrawText marks with sprite group 19 (the shop the equipped item, the databook the current area) |
| `001803E0` | UiProc_DrawIcon | 0 |  |
| `001805D0` | Ui_DrawScrollBar | 2 | draws the three sprites of layout 0's group 13 as a scroll bar thumb in the track rectangle, placed by row between first and last |
| `00180810` | UiAnim_Step | 0 |  |
| `00180CA0` | UiProc_DrawText | 0 |  |
| `00180F10` | Pad_AnyButtonPressed | 1 |  |
| `00180F40` | Ui_Nop | 2 |  |
| `00180F50` | Ui_SetScrollSpeed | 0 |  |
| `00180F80` | Font_DrawDebugText | 0 |  |
| `00181240` | Font_UploadTexture | 0 |  |
| `00181310` | Font_EmitGlyph | 0 |  |
| `00181420` | Ui_FlushSprites | 2 | sends the queued sprites (ui_sprite_count, 9 quadwords each) as one GIF packet and empties the queue; Ui_DrawSprite calls it when the texture changes or 16 are queued |
| `00181680` | Ui_DrawSprite | 2 |  |
| `00182050` | Ui_SetAlphaClamped | 0 |  |
| `00182080` | Ui_DrawSpriteRotated | 1 |  |
| `00182860` | Mtx2_Rotate | 1 |  |
| `001828F0` | Mtx2_Mul | 1 |  |
| `00182990` | Ui_SetPool | 2 | stores the menus' MemPool (Menu_LoadGameRes passes it) in ui_pool; it sets no flag |
| `001829A0` | Ui_DrawElemWrap | 1 |  |
| `001829B0` | Ui_DrawList | 1 |  |
| `00182C10` | Ui_DrawElem | 1 |  |
| `00182EF0` | Ui_DrawSideArrows | 2 | draws layout 0's group 16 sprite at (x0, y0) and mirrored at (x1, y1), swinging 6 px; the shop's quantity dialogs put it either side of the count |
| `00183090` | Ui_DrawScrollBarB | 2 | the float copy of Ui_DrawScrollBar that Menu_DrawFrame uses |
| `001832D0` | Ui_DrawItemImageSmall | 2 | draws small item image slot i (item_image_small_sprites, loaded by Ui_LoadItemImageSmall), fading it in through ui_elem_colors |
| `001833E0` | Ui_LoadItemImageSmall | 3 |  |
| `00183650` | Ui_DrawImage | 2 | draws the large image (ui_image_sprite: the map sheet, area, creature or item image of the Ui_Load* functions), fading it in |
| `00183750` | Ui_LoadMapSheet | 3 |  |
| `00183970` | Ui_LoadAreaImage | 3 |  |
| `00183B90` | Ui_LoadCharImage | 3 |  |
| `00183DC0` | Ui_LoadItemImage | 3 |  |
| `00183FF0` | Ui_IsImageLoading | 0 |  |
| `00184040` | Menu_DrawItemStatsRing | 2 | draws layout 2's list 5 turned by an angle about (735, 129) with MenuProc_DrawItemStats for the item given |
| `00184280` | MenuProc_DrawItemStats | 0 |  |
| `001848A0` | Item_GetMaxDurability | 2 | returns ItemDefinition.max_durability of armour and weapons, 0 for bracelets and amulets (types 5 and 6) and consumables |
| `00184960` | Menu_DrawItemImageRing | 2 | draws layout 2's list 4 turned about (108, 72) with MenuProc_DrawItemImage (the small item images) |
| `00184CF0` | MenuProc_DrawItemImage | 2 | for sprites 500 and up draws small item image slot n - 500 (or n - 1500) with Ui_DrawItemImageSmall; nothing scrolls |
| `00184DF0` | Menu_DrawSlotCursorRing | 2 | draws layout 2's list 4 turned about (108, 72) with MenuProc_DrawSlotCursor for the slot given |
| `00185030` | MenuProc_DrawSlotCursor | 2 | draws the pulsing highlight (layout 0's group 15) over the element of the selected slot and keeps its position for the cursor; no gauge |
| `00185390` | Menu_DrawFrame | 0 |  |
| `00185510` | Menu_DrawHpMpRing | 2 | draws layout 0's list 6 turned about (-70, 276) with MenuProc_DrawHpMp |
| `00185740` | MenuProc_DrawHpMp | 1 |  |
| `00185B30` | Menu_SetHpMpDiff | 2 | stores the two values MenuProc_DrawHpMp shows after the HP and MP lines (+n, red when negative) |
| `00185B40` | Menu_DrawWeightRing | 2 | draws layout 0's list 8 turned about (-70, 276) with MenuProc_DrawWeight |
| `00185D70` | MenuProc_DrawWeight | 0 |  |
| `00186440` | Menu_DrawStatRing | 0 |  |
| `001866B0` | Menu_PackStatValue | 2 | packs the value and the difference of stat ring element id (the eight stats, then the six damage values) into one word for MenuProc_DrawStatValue |
| `00186990` | MenuProc_DrawStatValue | 0 |  |
| `00186E70` | Menu_DrawSwingTopRight | 2 | sets the angle of every element of layout 0's list 3 to its argument and draws it; nothing fades |
| `00186F20` | Menu_DrawSwingTopLeft | 2 | sets the angle of every element of layout 0's list 2 to its argument and draws it |
| `00186FD0` | Menu_DrawSwingLeft | 2 | sets the angle of every element of layout 0's list 1 to its argument and draws it |
| `00187080` | Menu_DrawSwingBottomRight | 2 | sets the angle of every element of layout 0's list 0 to its argument and draws it |
| `00187130` | Item_IsDurabilityLow | 2 | returns 1 when the item's durability, in the inventory (flag 0) or in storage (Inventory_GetSlot), is at most 20% of max_durability or below 5; the shop and the equipment screens test it per item |
| `00187460` | Vec2_Angle | 1 |  |
| `001874F0` | Text_DrawSpaced | 2 | draws a string with the given extra spacing per glyph (TextParam.spacing); the argument is the spacing, not a height |
| `001875C0` | Text_Draw | 2 |  |
| `00187680` | Text_DrawFixedPitch | 2 | draws a string with TextParam.fixed_pitch set and the given spacing; the alignment is the caller's, nothing is centred |
| `00187770` | Approachf | 3 |  |
| `001878A0` | Color_Double | 0 |  |
| `00187960` | Color_Pulse | 1 |  |
| `00187A20` | Color_PulseB | 1 |  |
| `00187A90` | TextParam_Init | 1 |  |
| `00187B20` | Text_DrawGlyphs | 2 | draws the glyphs Text_Render queued in text_glyphs (modes 1 and 2 add trailing or spread copies), then empties the queue; every text drawer calls it after its text, and it draws no background |
| `00188010` | Text_Render | 2 |  |
| `00188830` | Font_Load | 3 |  |
| `00188910` | Font_FindGlyph | 2 |  |
| `001889E0` | Text_MeasureWidth | 2 |  |
| `00188AF0` | Text_ParseEscape | 1 |  |
| `00188D30` | Text_ParseColorCode | 0 |  |
| `00188F70` | Menu_DrawWrap | 1 |  |
| `00188F80` | Menu_Update | 2 | the menus' per-frame step game_main calls each frame: sets the clock rate to 60, advances the UI clock by 60 / fps and runs Menu_RunHandlers; it resets nothing |
| `00188FF0` | Save_GetSlotInfo | 0 |  |
| `00189000` | Menu_GetStateBuf | 0 |  |
| `00189020` | MenuLayout_GetGroups | 3 | returns menu_layouts[i].groups, the sprite groups array of layout i |
| `00189050` | MenuLayout_Get | 1 |  |
| `00189080` | Menu_FreeSystemRes | 0 |  |
| `001891C0` | Menu_LoadSystemRes | 0 |  |
| `00189270` | Menu_FreeTitleRes | 2 | releases the textures and frees the texture files of layouts 2, 1 and 6, the three Menu_LoadTitleRes loads |
| `00189580` | Menu_LoadTitleRes | 0 |  |
| `00189740` | Menu_LoadLayout | 0 |  |
| `00189AD0` | Menu_LoadGameRes | 0 |  |
| `00189D50` | MenuLayout_BindTextures | 0 |  |
| `00189E90` | MenuStack_Clear | 1 |  |
| `00189EA0` | MenuStack_Pop | 1 |  |
| `00189ED0` | MenuStack_Push | 1 |  |
| `00189F00` | Menu_SetOverlayColor | 2 | copies four floats into the colour Menu_Draw halves into a full-screen sprite drawn over the frame while the fourth (alpha) is positive; its one caller passes black with an alpha |
| `00189F40` | Menu_Draw | 1 |  |
| `0018A200` | Menu_RunHandlers | 2 | reads the input (Menu_ReadInput), calls the current menu's update handler unless a modal dialog is open and the dialog's handler while one is, then advances the event (Menu_HandleEvent); Menu_Update calls it once per frame |
| `0018A310` | Menu_ShowSwingLists | 2 | ORs bits into menu_swing_mask, which Menu_UpdateSwingLists reads and clears every frame: each bit swings one list of layout 0 in (angle to -0.01) instead of out (-2.89) |
| `0018A320` | Menu_GetId | 2 | returns MenuEvent.menu, the menu id the handlers set to switch menus (Hud_IsWorldActive compares it with 0x12, the HUD) |
| `0018A330` | Menu_Request | 2 | stores a menu id in MenuEvent.request while the HUD (menu 0x12) is current; Hud_Update switches to that menu (the map sheet asks for 0x11, game_main for its requests) |
| `0018A350` | Menu_Open | 1 |  |
| `0018A410` | Menu_SetPool | 2 | stores its argument in MenuEvent.pool; Menu_LoadGameRes passes it the menus' MemPool (menu_sbss_002020DC), the one it loads the layouts from |
| `0018A420` | Menu_HandleEvent | 0 |  |
| `0018A580` | Menu_DrawDim | 2 | steps an alpha toward max while its flag is set and toward min otherwise, and draws a black full-screen sprite with that alpha |
| `0018A650` | Menu_UpdateExitFade | 2 | while one of three MenuEvent flags is set (b2 load the save: Save_ParseOptions, Save_ParseGameImage, Game_RequestLoadedGame; b0 and b1 Game_RequestExit 0 and 1) fades the screen to black by 4 a frame and carries the request out once the alpha passes 128; nothing pauses |
| `0018A910` | Menu_UpdateSwingLists | 2 | moves the four angles of menu_swing_angles toward -0.01 (bit set in menu_swing_mask) or -2.89 and draws each list of layout 0 that is not all the way out, turned by its angle (Menu_DrawSwingTopLeft, TopRight, BottomRight, Left) |
| `0018AAD0` | Menu_ReadInput | 2 | fills MenuEvent.buttons from pad 0 (pressed and repeated) with the left stick as a d-pad repeating every 4 frames after 12; at event 0x1F it first waits for Ui_IsImageLoading and makes the requested menu current |
| `0018AC90` | Msg_ShowWrap | 1 |  |
| `0018ACA0` | Msg_Draw | 0 |  |
| `0018AEA0` | Msg_SetPool | 2 | stores the MemPool it is handed; Menu_LoadGameRes passes it the menus' pool (menu_sbss_002020DC) |
| `0018AEB0` | Msg_Show | 1 |  |
| `0018B0C0` | Msg_Close | 1 |  |
| `0018B0E0` | Msg_ShowById | 1 |  |
| `0018B110` | MenuDialog_GetAlpha | 2 | returns menu_dialog.alpha, 0 below 0x40; the dialogs' on_draw callbacks draw their text with it |
| `0018B150` | MenuDialog_Init | 2 | fills a MenuDialog: message, prompt, the on_ready and on_draw callbacks and the text scale; alpha and offset 0 |
| `0018B180` | MenuDialog_Draw | 2 | the dialog's draw handler (slot 0 of the draw table): fades the dialog in, or out while MenuEvent.dialog is 2 (then clears dialog and modal), draws layout 0's list 10 with MenuDialog_DrawSprite and calls on_draw |
| `0018B2E0` | MenuDialog_Update | 2 | the dialog's update handler (slot 0 of the update table): calls on_ready once the dialog's alpha passes 0x74 |
| `0018B320` | MenuDialog_Open | 2 | copies a MenuDialog into menu_dialog, the dialog the menus run while MenuEvent.dialog is set |
| `0018B380` | MenuDialog_DrawSprite | 2 | the dialog's sprite proc: sprites below 500 with the dialog's alpha; 500 the message, 501 to 503 the button lines (Msg_GetText 100 to 0x68) chosen by MenuDialog.prompt |
| `0018B820` | Menu_GetCursor | 1 |  |
| `0018B840` | Menu_SetCursor | 1 |  |
| `0018B860` | LoadMenu_DrawSlotList | 2 | the draw handler of menu 11, the load menu's slot list: scrolls the seven slots' rows (LoadMenu_LerpSlotRow) and draws each with LoadMenu_DrawSlotText |
| `0018BCC0` | LoadMenu_DrawSlotText | 2 | the load slot list's element callback: draws a slot's "SAVEDATA %d", HP, MP, LOCATION and TIME texts from card_options' PlayerSummary (kinds 2002-2007), "EMPTY" or help.txm 105 "corrupt file" |
| `0018C140` | LoadMenu_LerpSlotRow | 2 | interpolates the position and colour of the load slot list between two rows of layout 4's list 1 (the fraction of the scroll position) |
| `0018C4C0` | LoadMenu_UpdateSlotList | 2 | the update handler of menu 11, the load slot list: on opening (event 0x19) puts the cursor on the port's remembered slot (menu_cursors), then runs LoadMenu_HandleSlotInput while the list is idle |
| `0018C590` | LoadMenu_HandleSlotInput | 2 | the load slot list's input: up and down move the slot (scrolling past the ends), OK on a slot holding a save opens 113 "load this data?" (a buzzer otherwise), cancel goes back |
| `0018C8B0` | LoadMenu_ConfirmLoad | 2 | the handler of help.txm 113 "load this data?": OK opens 107 "loading" with LoadMenu_ReadSlot and resets the step, cancel closes the dialog; nothing is overwritten |
| `0018CA20` | LoadMenu_ReadSlot | 2 | the load's steps: scans the card, reads the options file and the slot's SaveData into the menu's state buffers (SaveSys_StartReadFile), then shows 109 "load complete", or 108 "data corrupt" when the file is broken or its PlayerSummary differs from the options file's; it saves nothing |
| `0018D000` | LoadMenu_LeaveOnOk | 2 | the handler of the load menu's "card removed" dialog (help.txm 121): OK (pad bit 0x2000) closes the dialog and pops the menu stack; cancel is not handled |
| `0018D060` | LoadMenu_ReturnToList | 2 | the handler of help.txm 108 "data corrupt": opens 121 when the card was removed, OK closes the dialog and gives the input back to the slot list; it confirms no load |
| `0018D140` | LoadMenu_FinishLoad | 2 | the handler of help.txm 109 "load complete": OK closes the dialog, sets the MenuEvent flag b2, fades the stream out (Strm_SetFadeStep) and remembers the slot as the port's cursor (menu_cursors) |
| `0018D1F0` | LoadMenu_DrawCardSelect | 2 | the draw handler of menu 9, the load menu's card select: fades the two memory card ports in or out and draws them with LoadMenu_DrawPort |
| `0018D360` | LoadMenu_UpdateCardSelect | 2 | the update handler of menu 9, the load menu's card select: polls both ports, resets the screen on opening, runs LoadMenu_HandlePortInput while shown |
| `0018D420` | LoadMenu_DrawPort | 2 | the load card select's element callback: the port's card icon (pulsing on the selected port, drawn when a card is in) and its "SLOT %d" label (the memory card slot) |
| `0018D7B0` | LoadMenu_HandlePortInput | 2 | the load card select's input: left and right pick the port, OK sets it (SaveSys_SetPort) and opens 122 "checking the card" (LoadMenu_ScanCard), 120 "no data" or 129/130 "no card in slot N"; cancel goes back |
| `0018DA20` | LoadMenu_ScanCard | 2 | the load menu's card check under help.txm 122: scans the card, reads the options file and the slot-info file (SaveSys_StartReadFile) when a slot holds a save and opens menu 11, the slot list, else 120 "no data"; it loads no save |
| `0018DFB0` | LoadMenu_CloseNoticeCheckCard | 2 | the handler of help.txm 120 "no data": opens 121 when the card was removed, else OK closes the dialog |
| `0018E0B0` | LoadMenu_CloseNotice | 2 | the handler of the load card select's notices (121 card removed, 129/130 no card): polls the ports, OK closes the dialog; it retries nothing |
| `0018E120` | LoadMenu_UpdatePortFlags | 2 | stores a port's card state in its SaveMenuCard flags from SaveSys_GetCardKind: b0 a card is in, b1 it is formatted (kind 0 both, 2 only b0, 1 neither) |
| `0018E270` | Loading_DrawFrame | 0 |  |
| `0018E320` | Loading_DrawText | 2 |  |
| `0018E440` | Loading_Nop | 0 |  |
| `0018E450` | Menu_RestoreOptions | 1 |  |
| `0018E460` | Menu_SaveOptions | 1 |  |
| `0018E470` | Option_SetFirstSetup | 2 | only sets option_first_setup (the option screen then hides its last entry); the title calls it with 1, the pause menu and game over with 0; nothing about loading |
| `0018E480` | Option_Draw | 2 | the draw handler of menu 13, the option screen (Option_Update is its update handler): draws the page's rows, the help line of the selected row (help.txm 40 + cursor, 50 + sound row, 60 + screen row, 70 + controller row) and the frame; nothing of the HUD |
| `0018E980` | Option_DrawSetupBackground | 1 | a background handler of the title's menus: while the options are the first-boot setup (option_first_setup) draws layout 3's list 1 with PressStartProc_DrawBg and a dim fading in, out while menu 6 is shown |
| `0018EAE0` | Option_Update | 2 |  |
| `0018EC40` | Option_UpdateQuitDialog | 2 | the handler of page 4, help.txm 43 "quit the game and return to the title": OK stops the sound and closes the screen with the quit flag (page 5), cancel goes back to the main list |
| `0018EDA0` | Option_UpdateControllerPage | 2 | page 3's input, the controller settings: row 0 toggles the vibration, row 1 steps the control type (0-5); the rows are help.txm 70 and 71, "VIBRATION" and "KEY ASSIGN"; it sets nothing of the screen |
| `0018F0D0` | Option_UpdateScreenPage | 2 | page 2's input, the screen settings: row 0 toggles the move effect, row 1 steps the screen ratio (4:3, 16:9, 16:9 letterboxed), row 2 the brightness (0-0x40); the rows are help.txm 60-62 |
| `0018F490` | Option_UpdateSoundPage | 2 | page 1's input, the sound settings: row 0 the output mode (Snd_SetOutputMode), row 1 the BGM level (Snd_SetBgmVolume), row 2 the SE level (Snd_SetSeVolume); waits for the voices to stop first |
| `0018F940` | Option_UpdateMainMenu | 2 | the main list's input: up and down pick an entry, OK opens the sound, screen or controller page (setting their lists up) or the quit dialog, cancel closes the screen |
| `0018FFE0` | Option_HandleEvent | 2 | runs first every frame from Option_Update: on opening (event 0x19) resets the screen, sets up the main list and in the first-boot setup opens help.txm 44 "set up the play environment"; stops the stream on 0x1E; advances the page time and the arrows' swing |
| `00190340` | Option_SetupControllerPage | 2 | sets up the controller page: list 11 with the rows "VIBRATION" and "KEY ASSIGN" and list 12 with the key assignment panel (OptionProc_DrawKeyAssign) |
| `00190490` | Option_SetupScreenPage | 2 | sets up the screen page: list 11 with the rows "MOVE EFFECT", "SCREEN RATIO", "BRIGHTNESS" and list 12, its second panel |
| `001905E0` | Option_ScreenRowElem | 2 | the screen list's element per row: 4 for the two choice rows, 0 for the brightness slider; it maps no key |
| `00190630` | Option_SoundRowElem | 2 | the sound list's element per row: 0 for the output mode, 8 for the two volume sliders; it maps no key |
| `00190680` | Option_GetControllerLabel | 2 | the controller list's row label: "VIBRATION", "KEY ASSIGN" |
| `001906D0` | Option_GetScreenLabel | 2 | the screen list's row label: "MOVE EFFECT", "SCREEN RATIO", "BRIGHTNESS" |
| `00190720` | Option_GetSoundLabel | 2 | the sound list's row label: "SOUND", "BGM VOLUME", "SE VOLUME" |
| `00190770` | Option_GetMainLabel | 2 | the main list's label: "SOUND SETTING", "SCREEN SETTING", "CONTROLLER SETTING", "QUIT GAME" |
| `001907D0` | OptionProc_DrawKeyAssign | 1 |  |
| `00190A50` | OptionProc_DrawControllerRow | 2 | the controller list's proc (option_controller_draw, set up for page 3): the row label, "ON" / "OFF" for the vibration and the control type's name, the side arrows; it draws no sound setting |
| `00190DC0` | OptionProc_DrawScreenRow | 2 | the screen list's proc: the row label, "ON" / "OFF" for the move effect, the screen ratio and the brightness slider, the side arrows |
| `00191110` | OptionProc_DrawSoundRow | 2 | the sound list's proc (option_sound_draw, set up for page 1): the row label, the output mode ("MONO", "STEREO", "Dolby ProLogic II") and the two volume sliders, the side arrows |
| `00191420` | OptionProc_DrawMainRow | 2 | the main list's proc: the entry's sprite (greyed while a page is open) and its label |
| `00191580` | Option_DrawSliderValue | 1 |  |
| `00191820` | Option_LerpLayout | 0 |  |
| `00191C40` | Option_CloseSetupNotice | 2 | the handler of help.txm 44 "set up the play environment", opened by the first-boot setup: OK closes the dialog and lets the main list take input |
| `00191CB0` | SaveMenu_DrawSlotList | 2 | the draw handler of menu 12, the save menu's slot list: scrolls the seven slots' rows (SaveMenu_LerpSlotRow) and draws each with SaveMenu_DrawSlotText |
| `00192110` | SaveMenu_DrawSlotText | 2 | the save slot list's element callback: draws a slot's "SAVEDATA%d", HP, MP, LOCATION and TIME texts from card_options' PlayerSummary (kinds 2002-2007), "EMPTY" or help.txm 105 "corrupt file" |
| `00192580` | SaveMenu_LerpSlotRow | 2 | interpolates the position and colour of the save slot list between two rows of layout 4's list 1 (the fraction of the scroll position) |
| `00192900` | SaveMenu_UpdateSlotList | 2 | the update handler of menu 12, the save slot list: on opening (event 25) puts the cursor on the port's remembered slot, then runs SaveMenu_HandleSlotInput while the list is idle |
| `001929C0` | SaveMenu_HandleSlotInput | 2 | the save slot list's input: up and down move the slot (scrolling past the ends), OK checks the card's free space (help.txm 124 / 137) and opens "overwrite?" (114) or "save?" (115), cancel goes back |
| `00192E90` | SaveMenu_CheckCardRemoved | 2 | opens help.txm 121 "card removed" (0) or 123 "removed while saving" (1) with SaveMenu_LeaveOnOk when SaveSys_GetCurCardKind says the card is no longer there; it checks nothing else |
| `00192F70` | SaveMenu_ConfirmSave | 2 | the handler of the save menu's "overwrite this data?" / "save this data?" dialog (help.txm 114 / 115): OK opens 110 "saving" with SaveMenu_WriteSlot and resets the step, cancel closes the dialog; it loads nothing |
| `00193070` | SaveMenu_WriteSlot | 2 | the save's steps: scans the card, marks the slot in the slot-info file (card file 7), writes SaveData to the slot (SaveSys_StartWriteFile), writes the options file with the slot's PlayerSummary, clears the mark, then shows 112 "save complete" |
| `00193780` | SaveMenu_LeaveOnOk | 2 | the handler of the save menu's "card removed" dialogs: OK closes the dialog and pops the menu stack (back to the menu before) |
| `001937E0` | SaveMenu_ReturnToList | 2 | the handler of the save menu's notices (no space, save failed, save complete): OK closes the dialog and gives the input back to the slot list; it retries nothing |
| `00193850` | SaveMenu_SetClearData | 2 | sets whether the save menu saves the clear data: the ending calls it with 1 (the card select then opens help.txm 46 "save the clear data" and cancel asks 45 "return to the title?"), the HUD's save point with 0; the title never calls it |
| `00193880` | SaveMenu_DrawCardSelect | 2 | the draw handler of menu 10, the save menu's card select: fades the two memory card ports in or out and draws them with SaveMenu_DrawPort |
| `001939B0` | SaveMenu_UpdateCardSelect | 2 | the update handler of menu 10, the save menu's card select: polls both ports, resets the screen on opening (and opens the clear-data notice when the ending asked for it), runs SaveMenu_HandlePortInput while shown |
| `00193AF0` | SaveMenu_DrawPort | 2 | the save card select's element callback: the port's card icon (pulsing on the selected port, drawn when a card is in) and its "SLOT %d" label (the memory card slot) |
| `00193E80` | SaveMenu_HandlePortInput | 2 | the save card select's input: left and right pick the port, OK sets it (SaveSys_SetPort) and opens 122 "checking the card" (SaveMenu_ScanCard), 118 "not formatted" or 129/130 "no card in slot N"; cancel asks 45 or goes back |
| `00194150` | SaveMenu_FinishFormat | 2 | the handler of help.txm 116 "format complete": OK sets up empty options for the card, clears the slot-info buffer and opens menu 12, the save slot list; it selects no slot |
| `001942E0` | SaveMenu_Format | 2 | formats the selected card (SaveSys_StartFormat) under help.txm 117 "formatting", then opens 116 "format complete" or 121 "card removed" |
| `00194440` | SaveMenu_ConfirmFormat | 2 | the handler of help.txm 118 "not formatted, format it?": OK opens 117 "formatting" with SaveMenu_Format, cancel closes the dialog |
| `001945B0` | SaveMenu_ScanCard | 2 | the save menu's card check under help.txm 122: scans the card, reports 133/134 "not enough space in slot N" for a card without game files, reads the options file and the slot-info file (SaveSys_StartReadFile) and opens menu 12, the slot list |
| `00194B90` | SaveMenu_ConfirmQuit | 2 | the handler of help.txm 45 "return to the title?" (cancel on the card select after the ending): OK pops the menu stack, cancel closes the dialog |
| `00194C20` | SaveMenu_CloseNoticeCheckCard | 2 | the handler of help.txm 133/134 "not enough space": opens 121 when the card was removed, else OK closes the dialog |
| `00194D20` | SaveMenu_CloseNotice | 2 | the handler of the save card select's notices (121 card removed, 129/130 no card, 46 clear data): polls the ports, OK closes the dialog; it retries nothing |
| `00194D90` | SaveMenu_UpdatePortFlags | 2 | stores a port's card state in its SaveMenuCard flags from SaveSys_GetCardKind: b0 a card is in, b1 it is formatted (kind 0 both, 2 only b0, 1 neither) |
| `00194EE0` | Ending_PlayMovie | 2 |  |
| `00194F60` | Ending_OpenSaveMenu | 2 | menu 41's update handler: opens menu 10, the save menu's card select (SaveMenu_UpdateCardSelect), with the clear-data flag set (SaveMenu_SetClearData(1)) |
| `00194FC0` | Ending_PlayStaffRoll | 2 | loads the staff roll file, runs Credits_Step over it with STA_SR.ADX playing until it ends, then fades the stream out |
| `001952B0` | Databook_Draw | 0 |  |
| `00195410` | Databook_UpdateWrap | 0 |  |
| `00195420` | Databook_GetTab | 0 |  |
| `00195460` | Databook_Update | 0 |  |
| `00195770` | DbChar_Find | 0 |  |
| `001957E0` | DbTable_GetText | 2 | returns the string at the entry's third word of a text table (menu/db*.txm); DbItem_GetText's callers show it as the item's description, DbMap_GetText's on the help line |
| `00195840` | DbTable_GetName | 2 | returns the string at the entry's second word of a text table, the word DbChar_GetName and DbMap_GetLocationName (the place a save slot shows) read |
| `001958A0` | DbItem_GetTable | 2 | returns the data of the loaded menu/dbitem.txm, which its callers pass to DbTable_GetText / DbTable_GetName; it counts nothing |
| `001958C0` | DbChar_GetTable | 2 | returns the data of the loaded menu/dbchar.txm, which its callers walk as a text table; it counts nothing |
| `001958E0` | DbMap_GetTable | 2 | returns the data of the loaded menu/dbmap.txm, whose header count its callers read; it counts nothing |
| `00195900` | DbChar_GetText | 1 | returns the text string of an id in menu/dbchar.txm (the same lookup as DbMap_GetText on the creature table) |
| `00195970` | DbChar_GetName | 0 |  |
| `001959E0` | DbMap_GetEnemyCount | 2 | returns a map's value from menu/dbmap.sta, which DbMapProc_DrawInfo divides the map's kill count by for the enemy annihilation rate it prints |
| `00195A30` | DbMap_GetText | 2 | returns the text string of a map in menu/dbmap.txm (not its name: DbMap_GetLocationName reads that), drawn on the help line by DbMap_Draw |
| `00195AA0` | DbMap_GetLocationName | 1 |  |
| `00195B10` | Msg_GetText | 2 |  |
| `00195B80` | ItemSort_GetEntry | 0 |  |
| `00195BE0` | ItemSort_GetItem | 2 | returns the i-th s16 of menu/itemsort.tbl, which every caller uses as an item id (Inventory_GetEntry, the item definitions) |
| `00195C00` | Databook_LoadRes | 3 |  |
| `00195D80` | DatabookProc_PlaceTab | 2 | the place proc of the databook's tab list (UiAnim 3, "MAP", "CREATURE", "ITEM"; Databook_Update): puts the tabs within three of the cursor on the list position and the others away (-5) |
| `00195E30` | DbChar_Draw | 0 |  |
| `00195F70` | DbChar_DrawStats | 1 |  |
| `00196070` | DbChar_DrawRing | 0 |  |
| `00196330` | DbCharProc_DrawInfo | 0 |  |
| `00196930` | DbChar_UpdateWrap | 0 |  |
| `00196940` | DbChar_Update | 0 |  |
| `00196C50` | DbChar_GetListName | 1 |  |
| `00196CB0` | DbCharProc_Place | 2 | the creature page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `00196D10` | DbChar_CalcStatBars | 0 |  |
| `00196E20` | DbItem_Draw | 0 |  |
| `00196F90` | DbItem_DrawStats | 0 |  |
| `00197130` | DbItem_DrawRing | 0 |  |
| `001973F0` | DbItemProc_DrawInfo | 0 |  |
| `001979C0` | DbItem_Update | 2 | the update handler of menu 0x1B, the databook's item page: once the delay has run out switches to the next category's list (state 1), fades the page in and runs DbItem_UpdateList; it opens nothing |
| `00197B80` | DbItem_UpdateList | 2 | the databook item list's input: on opening builds the category 6 list (DbItem_BuildList, DbItem_SetupList), up and down move the cursor, the shoulder buttons switch the category (ItemSort_GetEntry(7, ...)), cancel goes back to the databook; loads the item's image |
| `00197DD0` | DbItem_SetupList | 2 | computes the share of the items (ids from 100) the player has found (Save_TestItemBit, the "%d %" the info proc prints) and sets up the list animation of the current category |
| `00197F30` | DbItem_GetListName | 1 |  |
| `00197F90` | DbItem_BuildList | 2 | fills the item list of a category (equipment slot 0-8 by ItemDefinition category and type, 9 consumables, in itemsort.tbl order) with each found item's id or -1; it loads no entry |
| `00198100` | DbItemProc_Place | 2 | the item page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `00198160` | DbMap_Draw | 0 |  |
| `001982A0` | DbMap_DrawRing | 0 |  |
| `00198570` | DbMapProc_DrawInfo | 1 |  |
| `00198BD0` | DbMap_UpdateWrap | 0 |  |
| `00198BE0` | DbMap_Update | 0 |  |
| `00198D80` | DbMap_SetupList | 2 | computes the share of the areas visited (MapState_IsVisited over each area's ten maps, the "%d %" the info proc prints) and sets up the area list animation |
| `00198F30` | DbMap_GetListName | 1 |  |
| `00199000` | DbMap_BuildList | 1 |  |
| `00199110` | DbMapProc_Place | 2 | the map page list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `00199170` | Equip_Reset | 0 |  |
| `00199190` | Equip_Draw | 0 |  |
| `00199260` | Equip_DrawStatus | 0 |  |
| `001997A0` | Equip_Open | 0 |  |
| `00199AD0` | Equip_Update | 0 |  |
| `0019A0D0` | Equip_MarkWornItems | 2 | sets a flag per item id (100-1023) where Item_IsDurabilityLow holds and hands the table to UiProc_SetRedTable, so the menus draw worn items in red; it selects nothing |
| `0019A1D0` | Equip_BuildList | 0 |  |
| `0019A370` | Equip_CalcStatBars | 0 |  |
| `0019A500` | Player_CalcStats | 0 |  |
| `0019A6A0` | EquipProc_Place | 2 | the equipment menu list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `0019A790` | Hud_IsWorldActive | 2 | returns hud_world_active, which Hud_Update sets while the HUD menu idles (event 0x16) and clears whenever it switches to another menu (pausing the sound channels); after Hud_Reset, whether the HUD menu 0x12 is current; game_main updates and draws the world only while it is set, and Game_IsPaused is its negation |
| `0019A7E0` | Hud_Reset | 0 |  |
| `0019A840` | Hud_ClearPipFades | 2 | zeroes the fade alpha of the 64 attack and 64 magic gauge pips Hud_DrawStatus steps; there is no timer |
| `0019A8B0` | Hud_DrawMain | 0 |  |
| `0019A920` | Hud_DrawStatus | 1 |  |
| `0019B560` | Hud_Update | 1 |  |
| `0019B590` | Hud_HandleInput | 0 |  |
| `0019B8D0` | Hud_UpdateGauges | 0 |  |
| `0019BBE0` | Hud_DrawEquipSlot | 2 | draws a HUD element when its id is one of the seven equipment slots' sprite ids (hud_equip_slots), dimmed for an empty slot, pulsing for a worn item, the active hand's weapon brighter |
| `0019BFF0` | Hud_UpdateEquipSprites | 2 | picks the sprite ids of the HUD's equipment slots from the types of the weapons in the right and left hands (equipment slots 0 and 1) |
| `0019C560` | Hud_UpdateEquipWear | 2 | sets each of the seven HUD equipment slots' draw mode from its equipped item (hud_equip_slot_ids): 2 empty, 1 below 20% or 5 points of durability, 0 otherwise; all seven slots, not only the weapons |
| `0019C6D0` | ItemMenu_Draw | 0 |  |
| `0019C9B0` | ItemMenu_DrawSoulPot | 2 | draws the Soul Pot panel at its slide position: layout 2's list 1 with ItemMenuProc_DrawSoulPot (the cursor and the points left) and layout 0's list 11, the eight stats with the points added (MenuProc_DrawStatValue) |
| `0019CB90` | ItemMenuProc_DrawSoulPot | 2 | the Soul Pot panel's element proc: the side arrows on the selected stat's row (Ui_DrawSideArrows) and the points left ("+%d"); it draws no gauge |
| `0019CCF0` | ItemMenu_DrawRing | 0 |  |
| `0019CEF0` | ItemMenuProc_DrawInfo | 0 |  |
| `0019D290` | ItemMenu_Update | 2 | the update handler of menu 0x15, the item menu: builds the list and its animation on opening, loads the item's image, runs the list or the Soul Pot after the delay, then switches mode as the state asks; it opens nothing |
| `0019D4A0` | DbItem_GetText | 2 | DbTable_GetText of menu/dbitem.txm: the item description the shop and the databook item page show |
| `0019D510` | DbItem_GetName | 2 | DbTable_GetName of menu/dbitem.txm: the label of the item lists (UiAnimList.lookup) and the item named in shop notices |
| `0019D580` | ItemMenu_UpdateSoulPot | 2 | the Soul Pot's input: up and down pick one of the eight stats, right adds a point from those left, left takes one back, OK with no point left adds them (Player_AddBaseStats), uses up the pot and rebuilds the list, cancel goes back to the list |
| `0019DA70` | ItemMenu_UpdateList | 2 | the item list's input: up and down move the cursor, OK on a Soul Pot (items 2 and 80) opens the stat distribution with 5 or 20 points, on another item uses it (Player_UseItem) and returns to the game, cancel goes back to the pause menu |
| `0019DCF0` | ItemMenu_BuildList | 1 |  |
| `0019DE30` | ItemMenu_IsAmmo | 2 | tests an item for category 0 with use type 5, ammunition (GAME.md; the item list shows its rounds loaded as "(+%d)"); the equipment screen leaves those out |
| `0019DE90` | ItemMenuProc_Place | 2 | the item menu list's place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `0019DF80` | PauseMenu_Reset | 2 | sets pause_menu_state.cursor to 0; Menu_Open calls it with the other screens' resets (Hud_Reset, GameOver_Reset, Equip_Reset); it touches no item menu state |
| `0019DF90` | Status_Draw | 0 |  |
| `0019E090` | Status_DrawStats | 0 |  |
| `0019E2F0` | PauseMenu_Update | 2 | the update handler of menu 0x14, the pause menu: sets up its list on opening (event 0x19), then runs PauseMenu_HandleInput once the delay has run out; it opens nothing |
| `0019E400` | PauseMenu_HandleInput | 2 | the pause menu's input: up and down pick an entry, OK opens the item menu (0x15), equipment (0x16), databook (0x18), load menu (9) or options (13), cancel returns to the game |
| `0019E780` | PauseMenu_GetEntry | 0 |  |
| `0019E7C0` | Pause_DrawText | 2 |  |
| `0019E810` | Pause_HandleEvent | 0 |  |
| `0019E8A0` | GameOver_Reset | 0 |  |
| `0019E8B0` | GameOver_DrawFrame | 0 |  |
| `0019EA60` | GameOverProc_DrawText | 0 |  |
| `0019EDC0` | GameOver_Update | 2 |  |
| `0019EF60` | ShopDialog_DrawBackground | 2 | draws the shop's notice background with ShopScreen.alpha and starts closing the dialog when the screen asks (flags b2) |
| `0019F050` | ShopDialog_DrawRepair | 2 | Shop_ConfirmRepair's on_draw: message 0x92, the item and the repair cost (repair_cost / 5 per missing point of durability, doubled at 0) |
| `0019F310` | ShopDialog_DrawHeal | 2 | Shop_ConfirmHeal's on_draw: message 0x91 and the item given at the heal point |
| `0019F410` | ShopDialog_DrawWithdraw | 2 | Shop_WithdrawQuantity's on_draw: the count deposited, the count held and the count chosen |
| `0019F690` | ShopDialog_DrawDeposit | 2 | Shop_DepositQuantity's on_draw: the count held and the count chosen |
| `0019F890` | ShopDialog_DrawSell | 2 | Shop_ConfirmSell's on_draw: the item and its sell price (5 in state 2, 1 when broken) |
| `0019FA00` | ShopDialog_DrawBuy | 2 | Shop_BuyQuantity's on_draw: the stock, the count held, the count chosen and count * price |
| `0019FD00` | Shop_ApplyTransaction | 2 | applies the shop action pending in shop_bss_004A3318 and clears it: 1 buy (pays Cunes, moves stock to held), 2 sell, 3 deposit, 4 withdraw, 5 the heal point (takes the item, refills HP and MP), 6 repair (pays HP, restores durability) |
| `001A03C0` | Shop_ConfirmRepair | 2 | prices the repair from the durability lost (doubled for a broken item) and checks it against the player's HP; message 164 (not enough HP) |
| `001A06B0` | Shop_ConfirmHeal | 2 | the heal point's confirm: refuses with sound 0x6B while HP and MP are both full, otherwise queues the pending shop action (Shop_ApplyTransaction case 5 refills them) |
| `001A0850` | Shop_WithdrawQuantity | 2 | quantity up to the stored count; refuses with message 162 (cannot receive more) past 99 held |
| `001A0B00` | Shop_DepositQuantity | 2 | quantity up to the held count; refuses with message 161 (cannot deposit more) past 99 stored |
| `001A0DB0` | Shop_ConfirmSell | 2 | prices the sale (ItemDefinition + 7 per unit, 5 or 1 in special cases) and refuses with message 165 (too many Cunes) past 99 |
| `001A1000` | Shop_BuyQuantity | 2 | quantity up to the stock and 99; refuses with message 160 (cannot buy more) past 99 held and 163 (not enough Cunes) |
| `001A1380` | Shop_CloseDealOnOk | 2 | the handler of the repair's help.txm 164 "not enough HP": OK closes the dialog and sets ShopScreen flag b2, which ends the deal (ShopDialog_DrawBackground clears ShopDeal.mode) |
| `001A13F0` | Shop_ReopenDealOnOk | 2 | the handler of the quantity and sell refusals (help.txm 160, 161, 162, 163, 165): OK closes the dialog and sets ShopScreen flag b4, which reopens the deal's dialog |
| `001A1460` | Shop_Draw | 0 |  |
| `001A1550` | Shop_DrawStatus | 0 |  |
| `001A1B40` | Shop_Update | 2 | the shop's update handler (menu 0x22): loads the small images of the equipped items and the selected item's image, waits out the delay, then runs the list (Shop_UpdateList) or the deal handler of ShopDeal.mode (Shop_BuyQuantity .. Shop_ConfirmRepair); it opens nothing |
| `001A1C80` | Shop_UpdateList | 2 | the shop list's input while no deal is open: on opening builds the list of the first category (Shop_BuildList), up and down move the cursor, the shoulder buttons change the category, triangle shows the item text, square the stat comparison, OK opens the deal for the item (refused for a repair at full durability), cancel leaves |
| `001A2C00` | Shop_BuildList | 0 |  |
| `001A2DE0` | Shop_ClearNewMarksIfShown | 2 | when the buy page marked the items just stocked (ShopList flag b6), clears the mark table and turns each StockEntry.state 3 (just stocked) into 1 (shown); the storage screen calls it when the merchant is left; it touches no price |
| `001A2EA0` | Shop_ClearNewMarks | 2 | clears the mark table and turns each StockEntry.state 3 (just stocked) into 1 (shown), unconditionally; called right after Shop_ClearNewMarksIfShown; it computes no price |
| `001A2F20` | Shop_LoadIcons | 0 |  |
| `001A2FF0` | ShopProc_Place | 2 | the shop lists' place callback (UiAnimList.place), like DatabookProc_PlaceTab |
| `001A30E0` | Merchant_Draw | 2 | menu 0x1F's draw handler: the merchant menu (labels BUY ITEM, SELL ITEM, PUT ITEM, DRAW ITEM, help text 0x8C + cursor) and the status rings |
| `001A31E0` | Merchant_DrawStatus | 2 | draws the stat, HP/MP and weight rings and the frame of the merchant menu |
| `001A32A0` | Merchant_Update | 2 | menu 0x1F's update handler: sets up the entry list on event 0x19, then handles input (Merchant_HandleInput) on 0x16; it does more than open |
| `001A3380` | Merchant_HandleInput | 2 | moves the merchant menu's cursor over its four entries (BUY, SELL, PUT, DRAW ITEM) and opens the shop screen (menu 0x22) at page cursor + 1, or closes back to the HUD |
| `001A3500` | MerchantProc_Place | 2 | the merchant menu list's place callback (UiAnimList.place): the entry's position against the scroll position |
| `001A3560` | Merchant_GetLabel | 2 | returns the label string of merchant menu entry i (merchant_menu_labels: BUY, SELL, PUT, DRAW ITEM), the list's lookup callback |
| `001A35A0` | Title_DrawCardCheck | 2 | the draw handler of menu 1, the card check at boot (Title_UpdateCardCheck); it draws nothing |
| `001A35B0` | Title_UpdateCardCheck | 2 | the update handler of menu 1, the card check at boot (game_menu starts at 1): reads both ports' card kinds and scans them (Title_ScanCard), picks the port with the options file, opens help.txm 125 / 131 / 132 / 135 "start without saving?" when no card can take a save, then opens menu 3; it loads no game |
| `001A3B60` | Title_ConfirmStartAnyway | 2 | the handler of the card check's help.txm 125 / 131 / 132 / 135 dialog "start the game anyway?": OK closes it and moves the check to its end (menu 3), cancel closes it and starts the check again |
| `001A3C10` | Title_PlayOpening | 2 |  |
| `001A3C70` | Title_UpdateOpening | 2 | the update handler of menu 4, whose draw handler plays the opening movie: on the first frame resets the title menu (Title_Reset) and opens menu 5 |
| `001A3CC0` | Title_DrawLogo | 1 | the draw handler of menu 3: draws layout 3's list 2 over a dark full-screen rectangle, fading in over 30 frames and out from frame 120 to 150; that the list is a logo is not shown by the code |
| `001A3EB0` | Title_UpdateLogo | 2 | the update handler of menu 3, the logo Title_DrawLogo draws; calls Title_StepLogo |
| `001A3EC0` | Title_StepLogo | 2 | menu 3's frame: restarts the logo clock on entry, counts it up and opens menu 4 (the opening) after 150 frames or when start is pressed |
| `001A3F80` | Title_Reset | 2 | puts the title menu's cursor on NEW GAME and sets the flag that makes it check the card for a save first; menu 4 calls it before the title |
| `001A3FB0` | TitleMenu_Draw | 2 | the draw handler of menu 6, the title menu (TitleMenu_Update its update handler): shows its swing lists unless it leaves to the options, then runs the list animations and draws the text |
| `001A4010` | TitleMenu_Update | 2 | the update handler of menu 6, the title menu: TitleMenu_Open on entry, TitleMenu_Select every frame |
| `001A4050` | TitleMenu_GetLabel | 2 |  |
| `001A40A0` | TitleMenu_Select | 2 | the title menu's frame: checks the card for a save (the cursor starts on LOAD GAME when there is one), moves the cursor between NEW GAME and LOAD GAME, and on OK leaves to the options as the first setup and then the prologue (menu 7) or to the load menu (menu 9) |
| `001A4420` | TitleMenu_Open | 2 | on the title menu's entry event only: resets its state, sets up the NEW GAME / LOAD GAME list animation (TitleMenu_GetLabel) and starts the title music STA_TI.ADX |
| `001A4570` | Title_CheckSaveData | 2 | scans the cards in port 0, then port 1 (SaveSys_SetPort, SaveSys_StartScan, SaveSys_GetFileStates) and returns 2 when one has a save file, 1 when neither has, 0 while busy; the title menu uses it to start on LOAD GAME |
| `001A4890` | Title_PlayPrologue | 2 |  |
| `001A4930` | Title_StartNewGame | 2 | the update handler of menu 7: on entry arms the prologue (Title_PlayPrologue plays it), afterwards calls Game_RequestNewGame and opens menu 18, the HUD |
| `001A4990` | EnemyMgr_Update | 0 |  |
| `001A5070` | EnemyMgr_ReleaseData | 2 | drops the actor's reference to its data table entry and frees the entry (and a load in progress) at zero |
| `001A51E0` | EnemyMgr_RequestData | 2 | finds or claims the data table entry for the actor's id and marks the actor awaiting_data; releases nothing (EnemyData_Alloc) |
| `001A5340` | EnemyMgr_Init | 0 |  |
| `001A5430` | ActorList_GetCurrent | 2 | returns ActorList.current, the actor Actors_UpdateAll is updating (motion event 3 reads it); no count |
| `001A5440` | ActorList_SetCurrent | 2 | stores ActorList.current and returns the previous one |
| `001A5460` | ActorList_Next | 2 |  |
| `001A5530` | ActorList_NextAllocated | 2 | continues the actor_list_cursor walk over handles whose actor is spawned or awaiting data; allocates nothing |
| `001A55E0` | ActorList_FirstAllocated | 2 | starts the actor_list_cursor walk at 0 and returns the first handle whose actor is spawned or awaiting data; nothing free is found |
| `001A5660` | ActorList_NextActive | 2 | continues the actor_list_cursor walk over spawned, active actors |
| `001A5710` | ActorList_FirstActive | 2 | starts the actor_list_cursor walk at 0 and returns the first spawned, active actor |
| `001A5790` | Actor_TransformRay | 0 |  |
| `001A58A0` | Actor_SegmentToRay | 2 | turns two points into a ray: the start with w = radius, and the unit direction with w = the length (Combat_UpdateAttack feeds it to Actor_TransformRay) |
| `001A5970` | Actor_GetHandle | 2 | returns the actor list's handle for the actor's slot (enemy_list_bss_004A4570.handles[a->slot]); Enemy_Destroy and the effect owner fields take that handle |
| `001A5990` | Enemy_DropItems | 0 |  |
| `001A5AA0` | Enemy_GetAttachMatrix | 0 |  |
| `001A5CD0` | ActorList_TranslateAll | 1 |  |
| `001A5DE0` | Enemy_Draw | 1 |  |
| `001A6770` | Enemies_DrawAll | 1 |  |
| `001A6950` | Enemies_RebindData | 2 | recomputes every spawned actor's def, motion and part-def pointers from the offsets into its model file, and its body and part pointers; resets no flag |
| `001A6A10` | Enemy_Destroy | 0 |  |
| `001A6C10` | Enemy_Despawn | 0 |  |
| `001A6C90` | Enemy_Respawn | 1 |  |
| `001A6DC0` | Enemy_InitBody | 1 |  |
| `001A6FF0` | Enemy_SetSpawn | 2 | stores the area, the spawn index and the spawn's light index override (Map_UpdateArea calls it per spawn); no model |
| `001A7030` | Enemy_SetVisible | 1 |  |
| `001A71B0` | Enemy_LoadSfx | 0 |  |
| `001A7420` | Enemy_Spawn | 0 |  |
| `001A7810` | EnemyData_Parse | 0 |  |
| `001A7C60` | EnemyData_ParseWrap | 0 |  |
| `001A7C70` | EnemyData_LoadTextures | 0 |  |
| `001A7D00` | EnemyData_GetFile | 2 |  |
| `001A7D90` | EnemyData_Alloc | 0 |  |
| `001A7E60` | Enemy_UpdateModelMatrix | 0 |  |
| `001A82B0` | ActorList_Init | 1 |  |
| `001A8360` | EnemyType_Get | 0 |  |
| `001A83A0` | EnemyType_LoadTable | 0 |  |
| `001A83E0` | Enemy_UpdateSfxTransform | 0 |  |
| `001A8510` | Enemy_ReattachPart | 2 | clears the detached flag of the part's bone in both frame buffers and removes the part from Actor.detached_parts |
| `001A8670` | Enemy_ShowPart | 2 | clears hide_tree on the part's bone in both frames of the instance, the bit Enemy_HidePart sets |
| `001A8700` | Enemy_ScatterPart | 0 |  |
| `001A8B10` | Enemy_HidePart | 1 |  |
| `001A8B90` | Save_ParseOptions | 1 |  |
| `001A8CA0` | Save_WriteOptions | 1 |  |
| `001A8E30` | Save_ApplyLoaded | 0 |  |
| `001A8F00` | Save_ParseGameImage | 2 | walks the save image's chunks until END_ and copies PCSa, MAPa, ENEa, ITMa and SCHa into the game's save data |
| `001A9080` | Save_StoreGame | 2 | copies the player data, with the play time, into the save image and writes its six chunk headers: the image to be written |
| `001A9400` | Save_GetData | 1 |  |
| `001A9410` | Game_IsSplatterEnabled | 2 | returns GameSettings.splatter_enabled, which only Game_Boot sets (to 1); while it is clear Hud_AddSplatter and Hud_DrawSplatter do nothing and Combat_UpdateProjectile skips effects 0x1F2-0x24B, the two splatter triggers and their 9 x 10 variants (0x1F4-0x1FB + splatter kind * 10) |
| `001A9430` | Option_GetBrightness | 2 | returns GameOptions byte 0, which the option screen shows as BRIGHTNESS (0..0x40, default 0x20) and menu.c passes to ScreenFx_DrawFade as (v - 0x20) * 2 + 0x80, a full-screen add or subtract around 0x80 |
| `001A9440` | Option_GetMoveEffect | 2 |  |
| `001A9450` | Option_GetControlType | 1 |  |
| `001A9460` | Option_GetOutputMode | 0 |  |
| `001A9470` | Option_GetSeLevel | 2 | returns the options' SE level (0-0x40): the row "SE VOLUME" edits it and feeds it to Snd_SetSeVolume; the session start gives it to Snd_SetAllPortVolume |
| `001A9480` | Option_GetBgmLevel | 2 | returns the options' BGM level (0-0x40): the row "BGM VOLUME" edits it and feeds it to Snd_SetBgmVolume, as Game_StartSession and the title do with this value |
| `001A9490` | Option_GetVibration | 2 | returns GameOptions byte 3, which the option screen shows as VIBRATION on/off; game_main passes it to Vibe_Update as its on flag |
| `001A94A0` | Option_GetScreenRatio | 2 | returns GameOptions byte 2, which the option screen shows as SCREEN RATIO with the labels 4:3, 16:9, 16:9(LB); hud_warning moves the HUD by 0x2C when it is 2 |
| `001A94B0` | Option_Load | 1 |  |
| `001A94E0` | Option_Store | 1 |  |
| `001A9510` | Item_ClearNewFlag | 0 |  |
| `001A95A0` | Inventory_AddItem | 1 |  |
| `001A97D0` | Inventory_GetSlot | 1 |  |
| `001A9810` | MapState_ClearItems | 2 | sets the map's 16 lying-item ids to -1 and their positions to zero; it offsets nothing |
| `001A9900` | MapState_GetObjectPos | 0 |  |
| `001A9A20` | MapState_SetObjectPos | 0 |  |
| `001A9B40` | Save_TestItemBit | 1 |  |
| `001A9B90` | Save_SetItemBit | 1 |  |
| `001A9BE0` | MapState_TestBit | 0 |  |
| `001A9CA0` | MapState_SetBit | 0 |  |
| `001A9D50` | MapState_GetField | 0 |  |
| `001A9E10` | MapState_SetField | 0 |  |
| `001A9EC0` | Bestiary_WasKilled | 2 | tests bit 1 of the creature's BestiaryEntry, which only EnemyCmd_RegisterKill sets, and the creature scripts on the disc run that command only in the death event 0x2017 (Enemy_Kill); the databook lists, names, shows the stats of and counts only these creatures |
| `001A9F10` | Bestiary_MarkKilled | 2 | sets bit 1 of the creature's BestiaryEntry; its one caller, EnemyCmd_RegisterKill, runs only in the creature scripts' death event 0x2017 (EnemyScr_OnDeath, from Enemy_Kill) |
| `001A9F60` | Bestiary_WasFought | 2 | tests bit 0 of the creature's BestiaryEntry, which EnemyCmd_RegisterFight sets in the scripts' hit events and EnemyCmd_RegisterKill on death; only EnemyCmd_RegisterFight calls it, and it discards the result |
| `001A9FA0` | Bestiary_MarkFought | 2 | sets bit 0 of the creature's BestiaryEntry; EnemyCmd_RegisterFight runs it in the creature scripts' events 0x200B (the creature lands a hit, EnemyScr_HitLanded) and 0x200C (it is hit, EnemyScr_OnHit), EnemyCmd_RegisterKill on death |
| `001A9FF0` | MapState_GetBestKills | 2 | returns the area's area_best_kills entry (0 for an area with no slot) |
| `001AA090` | MapState_GetKills | 2 | returns the area's area_kills entry, the current count MapState_AddKill increments (0 for an area with no slot) |
| `001AA130` | MapState_AddKill | 2 | increments the area's area_kills and raises area_best_kills to it (Enemy_RecordDefeat calls it for the actor's area when its second argument is set) |
| `001AA1E0` | MapState_GetCounter | 0 |  |
| `001AA2A0` | MapState_IncCounter | 0 |  |
| `001AA440` | MapState_IsVisited | 1 |  |
| `001AA4C0` | MapState_SetVisited | 0 |  |
| `001AA540` | MapState_GetWord | 1 |  |
| `001AA5D0` | MapState_SetWord | 1 |  |
| `001AA650` | MapState_CountItem | 2 | counts the lying-item ids equal to the item id over the 42 map states; Inventory_CanObtain adds it to the count, stock and deposit |
| `001AA6B0` | Inventory_GetDeposit | 2 | returns StockEntry.deposit of the item, the count the player stored with the merchant |
| `001AA6D0` | Inventory_GetStock | 2 | returns StockEntry.stock of the item while it is listed (state nonzero), else 0 |
| `001AA700` | Player_SetNewGamePlus | 2 | stores its argument in PlayerSummary.new_game_plus of the player data and of the save image; the game loop sets 2 after placing the player at the start of a New Game+ |
| `001AA740` | Save_GetNewGamePlus | 2 | returns PlayerSummary.new_game_plus of the save image: 1 after Save_InitNewGamePlus, 2 once the start position was loaded; map items with flag b0 are only placed while it is set (GAME.md: items only in the second run) |
| `001AA750` | Save_GetLocation | 3 | returns save_data->player.summary.location |
| `001AA760` | Save_InitNewGamePlus | 2 | clears the map states and the key items 31-49 but keeps the rest of the player's items, stats and equipment, stocks the shop, sets new_game_plus to 1 and the location to 10 |
| `001AAAE0` | Save_BuildGame | 1 |  |
| `001AB0A0` | Save_BuildOptions | 1 |  |
| `001AB280` | Save_InitOptions | 1 |  |
| `001AB290` | Save_StartNewGame | 0 |  |
| `001AB2C0` | Combat_CalcDamage | 3 | sums damage * (200 - resist) / 200 over the three physical and the three magic types, scales the off side by 0.3 and physical damage by AttackDamage.scale, and applies the x1.5 critical of special effect 14; the only random part is that roll (runs after the old Combat_CalcDamage became Combat_ChooseAction) |
| `001AB500` | Combat_SumDamage | 2 | sums damage * (200 - resist) / 200 over the six damage types, without the off-side, scale and critical of Combat_CalcDamage; it returns damage, not a resistance |
| `001AB690` | ItemMdl_Update | 0 |  |
| `001ABB20` | ItemMdl_NextRequest | 0 |  |
| `001ABCC0` | ItemMdl_Spawn | 0 |  |
| `001ABF70` | ItemMdl_SetTransform | 0 |  |
| `001AC0F0` | ItemObj_OffsetAll | 0 |  |
| `001AC200` | ItemObj_TestPickRay | 0 |  |
| `001AC3E0` | ItemObj_FindPickTarget | 0 |  |
| `001AC4A0` | ItemObj_UpdateTransforms | 0 |  |
| `001AC820` | ItemObj_DrawAll | 0 |  |
| `001ACD90` | ItemObj_TestVisible | 0 |  |
| `001ACEB0` | ItemObj_DrawPass | 1 |  |
| `001ACFE0` | ItemObj_FilterOpaque | 0 |  |
| `001AD030` | ItemObj_FilterTranslucent | 0 |  |
| `001AD080` | ItemObj_Draw | 0 |  |
| `001AD0C0` | ItemObj_SetRotation | 0 |  |
| `001AD1C0` | ItemObj_SetAnim | 0 |  |
| `001AD2C0` | ItemObj_SpawnProjectile | 0 |  |
| `001AD390` | ItemObj_ResetAll | 0 |  |
| `001AD4E0` | ItemObj_Animate | 0 |  |
| `001ADA30` | ItemObj_UpdateAll | 1 |  |
| `001ADBA0` | ItemObj_GetScale | 0 |  |
| `001ADC60` | ItemObj_GetMatrix | 0 |  |
| `001ADD30` | ItemObj_BindCaps | 1 |  |
| `001AE0E0` | ItemObj_DropToGround | 0 |  |
| `001AE250` | ItemObj_FindGround | 0 |  |
| `001AE360` | ItemObj_AllocSlot | 1 |  |
| `001AE510` | ItemObj_SaveState | 1 |  |
| `001AE620` | ItemObj_SpawnAt | 0 |  |
| `001AE7C0` | ItemObj_Spawn | 0 |  |
| `001AE900` | ItemObj_Drop | 0 |  |
| `001AEC00` | ItemObj_SpawnThrown | 0 |  |
| `001AEE80` | ItemObj_SpawnFromMap | 0 |  |
| `001AF150` | ItemObj_SpawnFromSource | 0 |  |
| `001AF3F0` | ItemObj_PickUp | 0 |  |
| `001AF4A0` | ItemObj_Free | 1 |  |
| `001AF740` | ItemObj_FreeOwned | 0 |  |
| `001AF840` | ItemObj_FreeAll | 0 |  |
| `001AF970` | ItemObj_SetPools | 0 |  |
| `001AF980` | ItemObj_Init | 0 |  |
| `001AFA20` | ItemObj_ClearTables | 1 |  |
| `001AFBD0` | Item_GetCategory | 0 |  |
| `001AFC40` | Item_GetData | 1 |  |
| `001AFC90` | Item_GetTable | 1 |  |
| `001AFCA0` | Item_LoadTables | 0 |  |
| `001AFFA0` | Item_LoadTableB | 0 |  |
| `001B0020` | Map_StreamUpdate | 0 |  |
| `001B03E0` | Map_StreamFlush | 1 |  |
| `001B0450` | Map_StreamStart | 0 |  |
| `001B0660` | Map_StreamGetResult | 1 |  |
| `001B06E0` | Map_RequestArea | 1 |  |
| `001B07B0` | Map_StreamInit | 0 |  |
| `001B0880` | MapObj_DropItem | 0 |  |
| `001B0990` | MapObj_SpawnItem | 0 |  |
| `001B0A80` | MapObj_SendEvent | 1 |  |
| `001B0AE0` | Map_FindLoaded | 0 |  |
| `001B0B30` | Map_SetGroupOverride | 2 | stores its second argument in the group override (MapObjArea + 0x8E) of the active loaded area with the given id; Map_DrawArea, Map_UpdateSfxVisibility and the item and enemy visibility tests use it instead of the stood-on group unless it is -2 |
| `001B0BC0` | Map_GetLightIndex | 0 |  |
| `001B0C70` | Map_GetGlowIndex | 0 |  |
| `001B0D60` | MapObj_SpawnSfx | 0 |  |
| `001B0EB0` | MapObj_SetSfxMatrix | 0 |  |
| `001B1050` | MapObj_GetSfxMatrix | 0 |  |
| `001B11F0` | MapObj_SetSfxVisible | 2 | marks the area effect as visibility set by hand (Map_UpdateSfxVisibility then leaves it) and passes its argument to Sfx_SetEnabled, the flag MapObj_DrawAll and Map_UpdateSfxVisibility clear and set to hide and show effects |
| `001B13B0` | MapObj_SetBgColor | 2 | writes its four arguments into the area's SYS colour bytes (MapSys.bg_color), the ones MapObj_GetBgColor returns |
| `001B1560` | MapObj_GetBgColor | 2 | returns the four SYS colour bytes Player_UpdateArea fades the screen clear colour (gs_packet_sdata_00201C5C, drawn by Draw_Rect over the screen) to |
| `001B16E0` | MapObj_SetPartLight | 2 | stores its third argument in MapPart.light_index of the part with the given id in the given area: the light set Map_DrawArea draws the part with |
| `001B17E0` | MapObj_GetFloorPart | 2 | returns the id of the part the player stands on (MapObjArea.floor_part of player_map_area), -1 for none, and writes that area's id to the out pointer |
| `001B18D0` | MapObj_GetFloorEntry | 2 | returns the id of the object the player stands on (MapObjArea.floor_entry of player_map_area), -1 for none, and writes that area's id to the out pointer |
| `001B19A0` | MapObj_Find | 1 |  |
| `001B1A20` | MapObj_CheckActivate | 0 |  |
| `001B1CB0` | MapObj_GetSection | 0 |  |
| `001B1D00` | MapObj_FindCollider | 0 |  |
| `001B1DF0` | MapObj_QueryColliders | 0 |  |
| `001B2160` | MapColl_QueryHit | 2 | clamps the mode to -1 and up and runs MapObj_QueryColliders with no result list: only the CollHit is filled |
| `001B2180` | MapColl_RayVsObjects | 0 |  |
| `001B23E0` | MapColl_RayCast | 0 |  |
| `001B2800` | MapColl_CapsuleCast | 1 |  |
| `001B2B90` | MapColl_SphereCast | 0 |  |
| `001B2F30` | MapColl_RayCastAll | 0 |  |
| `001B3240` | MapColl_CapsuleCastAll | 1 |  |
| `001B34B0` | MapColl_SphereCastAll | 0 |  |
| `001B3710` | Map_GetNodeTransform | 0 |  |
| `001B37F0` | Map_DrawArea | 0 |  |
| `001B3F30` | Map_FilterOpaque | 0 |  |
| `001B3F80` | Map_FilterTranslucent | 0 |  |
| `001B3FD0` | Map_Draw | 1 |  |
| `001B40B0` | Map_ApplyCullFar | 2 | passes the area's MapSys.cull_far to Gfx_SetCullFar (the distance beyond which the GsPkt sphere test rejects a model), as Map_Draw does, and does nothing else |
| `001B40F0` | Map_GetLightDef | 2 | returns &area->ltd[i], the area's i-th MapLightDef (the record Map_BuildLights hands to Light_BuildModelLights); the script commands that edit a light definition take it from here |
| `001B4100` | Map_BuildLights | 2 | rebuilds area->lights[i] from each of the area's light definitions (ltd[i]) with Light_BuildModelLights; the light-definition script commands call it after an edit, and game_main for both areas; nothing in it is fog |
| `001B41C0` | Map_UpdateSfxVisibility | 0 |  |
| `001B43A0` | Map_UpdateEnemySpawns | 0 |  |
| `001B4AF0` | Map_UpdateBones | 0 |  |
| `001B4B50` | Map_UpdateArea | 0 |  |
| `001B4BD0` | Map_SetOrigin | 1 |  |
| `001B4CB0` | Map_RecenterWorld | 1 |  |
| `001B4F20` | Map_ResetArea | 1 |  |
| `001B51E0` | Map_CopyOrigin | 0 |  |
| `001B51F0` | Map_LoadArea | 1 |  |
| `001B5640` | Map_FreeArea | 1 |  |
| `001B5940` | Map_FreeAll | 1 |  |
| `001B59E0` | Map_DecodeTransform | 0 |  |
| `001B5B30` | Map_BuildNodeMatrix | 0 |  |
| `001B5CA0` | Map_SpawnSfx | 0 |  |
| `001B5FB0` | Map_SpawnItems | 0 |  |
| `001B6130` | Map_InitObjects | 0 |  |
| `001B6190` | Map_FindChunk | 0 |  |
| `001B6800` | Map_OnAreaLoaded | 0 |  |
| `001B6FB0` | Map_OnAreaLoadedWrap | 1 |  |
| `001B6FC0` | Map_LoadTextures | 0 |  |
| `001B7050` | Map_GetFile | 2 |  |
| `001B70E0` | Map_AllocAreaBuf | 1 |  |
| `001B7190` | Map_SetupPointLights | 0 |  |
| `001B7290` | Map_SetupAmbient | 0 |  |
| `001B72F0` | Map_GetDefaultFog | 2 | returns the fog record callers use when Map_FindFog finds none (Actor_UpdateFog), whose colour and range Map_SetupAmbient writes |
| `001B7300` | Map_FindFog | 2 | returns the area's FOG chunk record of kind 1 with the given id, whose range and colour its callers pass to Fog_RangeToParams and Fog_SetReg |
| `001B7380` | Map_SetupLights | 0 |  |
| `001B7470` | Map_SetPools | 0 |  |
| `001B7480` | MapObj_GetAnimLength | 2 | returns 30 times Mdl_GetMotionLength of the object's motion n (through MapObjArea.animations), 0 when it has none: a length, not the current frame |
| `001B7610` | MapObj_GetAnimLengthById | 2 | finds the object whose id % 100 is the key and returns MapObj_GetAnimLength of its motion n |
| `001B76C0` | MapObj_FindNode | 2 | returns &area->nodes[entry->node_index] for the entry of area a whose id % 100 is k (NULL when there is none): the node, not flags |
| `001B77A0` | MapObj_FindEntry | 2 | returns the MapObjEntry of area a whose id % 100 is k (NULL when there is none); it searches MapObjArea.entries, not the nodes |
| `001B7840` | MapObj_FindEntryIndex | 2 | returns the index in MapObjArea.entries of the entry whose id % 100 is the key, -1 for none; it never reads a node |
| `001B78D0` | MapObj_GetBoneMatrix | 2 | copies the world matrix of mesh n of the object's model (bones[n + 1].m) into the caller's matrix; it writes nothing into the object |
| `001B7A30` | MapObj_SetTransform | 2 | copies the caller's matrix into MapObjState.transform and marks the bones for a refresh |
| `001B7B30` | MapObj_GetTransform | 2 | copies MapObjState.transform of the object into the caller's matrix |
| `001B7C10` | MapObj_ResetById | 2 | MapObj_Reset on the entry whose id % 100 is the script's object id |
| `001B7CC0` | MapObj_Trigger | 2 | MapObj_TriggerEx(area, index, 0); the fx procs call it for each object at rest within an effect's radius |
| `001B7CD0` | MapObj_TriggerById | 2 | MapObj_TriggerEx on the entry whose id % 100 is the script's object id |
| `001B7D80` | MapObj_GetLight | 2 | returns MapObjState.light_index of the object whose id % 100 is the key, the light set MapObj_DrawAll uses instead of the entry's when it is not 0xFF |
| `001B7E80` | MapObj_SetLight | 2 | stores its third argument in MapObjState.light_index of the object whose id % 100 is the key: the light set MapObj_DrawAll draws it with |
| `001B7F90` | MapObj_CheckProximity | 0 |  |
| `001B80B0` | MapObj_Reset | 2 | undoes MapObj_TriggerEx on a type-2 object: status 0, visible, alpha 1, clears MapState bit 0 and restores its rest frame or idle motion |
| `001B8350` | MapObj_TriggerEx | 2 | starts a type-2 object at rest (status 0 -> 1): plays motion 1 forward or reversed or starts its fade, spawns its contained item the first time and records it in MapState; MapObj_Hit calls it when a hit reaches the node's threshold, as MapObj_TriggerBySwing does for type 4 |
| `001B85B0` | MapObj_Hit | 0 |  |
| `001B87C0` | MapObj_SetAnimFrame | 0 |  |
| `001B8A60` | MapObj_DrawAll | 0 |  |
| `001B8F30` | MapObj_GetMaterial | 2 | returns the low three bits of the entry's node byte 0x13; Player_OnHitObject passes it to Equip_WearWeaponOnHit (wear x1 for 1, x2 for 0, x4 otherwise) and Player_PlayHitObjectSe (SE 0x952 + it; 2 for the area's own mesh), so it is the object's material |
| `001B8F70` | MapObj_UseItem | 2 | Player_UseItem calls it with the item id before using the item: for each object the player faces it stores the id where a map script command reads it and sends event 3, and a nonzero result means the item went to the object; nothing in it is about doors |
| `001B90F0` | MapObj_Interact | 2 | the action button calls it when Player_TryPickup took nothing: on each faced object it opens a type-1 object with open mode 1 (motion 11), opens a type-3 object (motion 10) and drops its item, and sends event 7 |
| `001B9360` | MapObj_SearchFacingCorpse | 1 | for the type-5 object the player faces: plays its motion 10 the first time, shows message 0xCA (help.txm 202, that it is dead) once it was emptied or its item cannot be obtained and 0xCC when it cannot be carried, else spawns its item at the object and returns it as Player_TryPickup's target; nothing opens |
| `001B9610` | MapObj_CheckFacing | 0 |  |
| `001B9E00` | MapObj_IsActorNear | 0 |  |
| `001B9F10` | MapObj_TriggerBySwing | 2 | the player's attack step calls it with the player's position raised by 220 and the body's rotation: it starts (status 1, motion 1) each type-4 object within reach in front of that position, about 80 degrees either side, and marks it struck; it moves nothing to the ground |
| `001BA3F0` | MapObj_UpdateNearTrigger | 2 | MapObj_UpdateAll's step for type-4 objects: plays motion 11 once when the player or an enemy comes within the node's reach (MapObj_IsActorNear), clears the flag when none is, and hands over to MapObj_UpdateStatus once MapObj_TriggerBySwing struck it |
| `001BA680` | MapObj_UpdateStatus | 2 | MapObj_UpdateAll's step for type-2 objects: advances MapObjState.status from 1 (motion playing) to 2 (fading out by timer, then hidden) or 3 (finished); in status 0 it runs the idle motion |
| `001BA850` | MapObj_UpdateIdleAnim | 2 | counts the object's timer down and restarts motion 0 when it runs out, with a random new timer of 1 to 3, for objects whose entry mode is 2; it sets no state |
| `001BAA10` | MapObj_OnMotionEvent | 2 | the callback MapObj_UpdateAll passes to Mdl_RunMotionEvents: event kind 0 plays a sound (Attack_PlaySe), kind 1 spawns an effect from the area's sfx_list (Attack_SpawnSfx) |
| `001BAAA0` | MapObj_ResetBones | 0 |  |
| `001BAB70` | MapObj_UpdateAll | 0 |  |
| `001BB320` | MapObj_RestoreState | 2 | MapObj_UpdateAll runs it for every object on the area's first update: starts the entry's idle motion and puts each object type back in the state its MapState field records (opened, broken), dropping a contained item not yet taken |
| `001BB760` | MapObj_SpawnContainedItem | 0 |  |
| `001BB8A0` | MapObj_Create | 0 |  |
| `001BBCC0` | Hud_DrawSplatter | 2 | draws the two hud_splats as quads of the player's textures DM_09 and DM_10 at their random offsets, scales and flips, fading them out, and for the first frames tints the whole screen in their colour |
| `001BC0E0` | Hud_UpdateSplatter | 2 | counts each splat's delay, then its life down, sinking it on screen by life / drift_start a frame; game_main calls it every frame |
| `001BC170` | Hud_StartSplatter | 2 | starts both splats (life 60, staggered delay) at random offsets near the screen centre with random scales of 1.5 to 3 and random flips, in the colour given |
| `001BC320` | Hud_AddSplatter | 2 | Combat_ApplyDamage (by a damage-based chance) and Enemy_BreakPart (at the severed bone) call it with the creature's splatter_kind; starts the splatter in hud_splatter_colors[kind] when the point is within 400 units and 40 degrees of the view and the player is not in water; kinds 6 and 8 have none |
| `001BC610` | Hud_DrawQuad | 1 |  |
| `001BC7A0` | Hud_DrawStatusTint | 2 | Hud_DrawOverlay passes the worst status and its level; each status (0 Poison, 1 Paralyze, 3 Gravity, 4 Curse, 5 Seal, 7 overweight) picks a colour drawn over the whole screen, pulsing every 60 or 20 frames by level |
| `001BCB60` | Hud_DrawOverlay | 0 |  |
| `001BCFF0` | Player_DrawArms | 2 | draws the player actor's own model (the first-person arms) with the player's lights, its meshes by part draw mode, and places the parts' sfx; the weapons are item objects drawn elsewhere |
| `001BD350` | Player_IsArmMeshShown | 2 | PlayerProc_Update hides each bone of the arm model where it returns 0: the arms armour in slot 4 (300-311, 340-343, 331/332, 338/339) covers those meshes |
| `001BD4E0` | Player_UpdateArea | 0 |  |
| `001BE050` | Player_CheckInWater | 2 | casts a segment from y = -29000 (y points down) to the player's head position against colliders of kind 0x80, so it holds while such a surface is above the head, and plays the splash on entry; its result sets ActorCtl.in_water, which halves the speed without the water-affinity effect (16), spawns bubbles and picks the water step sounds |
| `001BE390` | Player_CheckCeiling | 0 |  |
| `001BE510` | Player_OnLand | 2 | on touching the ground after more than 8 frames in the air plays the landing sfx and sound of the surface, and after 20 or more applies fall damage from the vertical speed |
| `001BE7B0` | PlayerProc_UpdateMove | 0 |  |
| `001BEFA0` | PlayerProc_Update | 0 |  |
| `001BF940` | Player_UpdateHandObjects | 1 | sets the draw flags of the hand objects (the idle hand's hidden, the active one shown while the arm moves, the arms armour shown), requests the hand sound bank, updates weapon_type and the gun's gauge from rounds loaded |
| `001BFB70` | Player_SpawnHandObjects | 2 | respawns the item objects of the right and left weapon (an empty hand is item 0x3FF) and of the arms armour when the item in slot 0, 1 or 4 changed; two-handed weapons drop the left object |
| `001C0020` | Player_CastSpell | 3 | spawns the ring's spell (armour_ex.spell) when the magic gauge and MP allow, spends mp_cost, wears the ring, starts cast_delay and gives the sfx a magic Attack from the player's attack values |
| `001C0550` | Player_TryPickup | 0 |  |
| `001C0660` | Player_GetHandMatrix | 1 |  |
| `001C0860` | Player_BlendHandMatrix | 0 |  |
| `001C0A10` | Player_UpdatePickup | 0 |  |
| `001C0E60` | Player_HandleAction | 0 |  |
| `001C1140` | Player_CheckFrontWall | 0 |  |
| `001C13B0` | Player_CheckLedge | 0 |  |
| `001C1900` | Player_UpdateWeaponInput | 2 | while no hand switch is pending and the hand object is ready, dispatches to the gun, bow or melee input by the weapon's ranged kind |
| `001C1A00` | Player_HandleGunInput | 2 | the input of guns: raises, fires (held for full-auto), reloads from the ammunition item (weapon_ex.ammo_id) and lowers the gun; only called for ranged weapons that are not bows |
| `001C2190` | Player_HandleBowInput | 2 | the input of bows and crossbows: draws while the button is held, releases and consumes an arrow (item 0x12) or bolt (0x13) |
| `001C23E0` | Player_HandleMeleeInput | 2 | the input of melee weapons: picks the attack direction 1-4 from the attack axes, spends a pip of the attack gauge and starts that swing (Player_StartMeleeMotion); it switches nothing |
| `001C2640` | Player_CalcMoveSpeed | 1 |  |
| `001C27C0` | Player_UpdatePitch | 2 | moves the view pitch (body rot.x) by the look axes, or recentres it while the look button of control types 2 and up is held |
| `001C2A50` | Player_UpdateHeadBob | 1 |  |
| `001C2DB0` | Player_UpdateWalk | 1 |  |
| `001C34F0` | Player_UpdateAir | 2 | the step while not on the ground: counts air_time, steers a little during the first frames, turns, damps the horizontal speed and tilts the view down while falling (fall_pitch) |
| `001C39D0` | Player_UpdateFreeMove | 1 | runs while ActorCtl.free_move, which no code sets: damped movement in all directions with two button pairs moving up and down; no falling in it |
| `001C3EF0` | Player_UpdateClimb | 2 | runs while ActorCtl.climb_time: forward and back move the player up and down against the climbable surface (types 12 and 13, Player_CheckFrontWall and Player_CheckLedge start it), with step sounds every 10000 units climbed |
| `001C4760` | Player_MapControls | 0 |  |
| `001C5150` | PlayerProc_Collide | 0 |  |
| `001C55A0` | PlayerProc_MotionEvent | 2 | the player actor's motion-event callback (Actor.attack): kind 0 plays a sound at a bone, 1 spawns an sfx, 2 runs the attack hit and the swing trigger of map objects, 3 nothing |
| `001C5750` | PlayerProc_Animate | 0 |  |
| `001C5DE0` | Player_UpdateArmBones | 0 |  |
| `001C5FB0` | Player_UpdateGunState | 2 | the arm-state machine of guns (PlayerProc_Animate calls it for ranged weapons that are not bows): the follow-up motions of raise, aim, fire, reload, lower |
| `001C6250` | Player_UpdateBowState | 2 | the arm-state machine of bows (PlayerProc_Animate calls it for bows): the follow-up motions of draw, hold, release |
| `001C6470` | Player_UpdateMeleeState | 2 | the arm-state machine of melee weapons: the end of a swing, or the recoil swing after hitting a wall (ActorCtl.bounced) |
| `001C6590` | Player_StartGunMotion | 2 | starts gun arm motion n (0 idle, 1 raise, 3 aim, 4 fire, 5 reload, 6 lower, 7 and 8 interrupted) and the hand object's animation |
| `001C69A0` | Player_StartBowMotion | 2 | starts bow arm motion n (draw, hold, release, lower), slowed by the bow's weight |
| `001C6D40` | Player_StartMeleeMotion | 2 | starts melee arm motion n: 1-4 the swing of that direction (attack kind by the active hand), 5 the recoil, 0 idle; slowed by the weapon's weight |
| `001C7020` | Player_SetArmMotion | 1 |  |
| `001C7320` | Player_IsHitTarget | 0 |  |
| `001C73B0` | Player_Nop | 2 |  |
| `001C73C0` | Player_OnHitEnemy | 0 |  |
| `001C7730` | Player_OnHitObject | 0 |  |
| `001C7850` | Player_TraceAttack | 0 |  |
| `001C79B0` | Player_InitAttack | 0 |  |
| `001C7A70` | Player_GetWeaponSegment | 0 |  |
| `001C7CA0` | Player_ScaleByPitch | 2 | returns its value times 1 + |pitch| / 60 degrees (the pitch capped at 60); the entity code widens the weapon segment's radius with it, as Player_GetWeaponSegment does; it clamps nothing |
| `001C7DC0` | Player_TakeMagicHit | 2 | the hit Combat_ProcessHit sends when the attack's flag is set: no attacker, reduced by special effect 18 (magic damage taken) |
| `001C8070` | Player_TakePhysicalHit | 2 | the other hit of Combat_ProcessHit: takes the attacker, reduced by special effect 17 (physical damage taken), armour wear scaled by the attacker |
| `001C8320` | Player_ApplyDamage | 2 |  |
| `001C8570` | Player_RollStatusEffect | 1 |  |
| `001C88E0` | Player_AddStatus | 1 |  |
| `001C89E0` | Camera_LookAt | 0 |  |
| `001C8EA0` | Camera_SetLookAt | 2 | stores a point and a speed for Camera_LookAt, which turns the player's view toward it on the next update; the camera is not moved |
| `001C8F30` | Camera_StartShake | 2 | stores the shake amplitudes x and y, the decay per frame and the frame count PlayerProc_Update turns into the view offsets; Player_ApplyDamage uses 10, 30, 0.9, 10 for a heavy hit |
| `001C8F90` | Camera_Update | 1 |  |
| `001C92C0` | Player_Push | 2 | stores the vector in ActorCtl.impulse, which PlayerProc_Update adds to the velocity once and clears; the player is pushed, not moved there |
| `001C9320` | Player_GetPrevFootPos | 2 | writes ActorBody.prev_pos (the move's start position) plus 220 on y into its argument; it sets nothing |
| `001C93A0` | Player_GetPrevHeadPos | 2 | copies ActorBody.prev_pos, the position the frame's move started from (PlayerProc_Collide sweeps from it to ActorCtl.pos), without the 220 to the feet; frees the name for the next row |
| `001C9410` | Player_GetFootPos | 2 | copies ActorCtl.pos plus 220 on y (y points down), the point on the ground under the player: the landing sfx and the bottom of the player's segment in the entity code use it |
| `001C9490` | Player_GetHeadPos | 2 | copies ActorCtl.pos, which sits 220 above the ground (y points down: the ground contact minus 220 when the player stands); the entity code uses it as the top of the player |
| `001C94F0` | Player_SetPosAndYaw | 2 | sets the body's position and previous position from x, y, z and both rotations to yaw w (pitch and roll 0), clears velocity; no ground test |
| `001C9630` | Player_SetStartPos | 0 |  |
| `001C96F0` | Player_LoadStartPos | 0 |  |
| `001C9830` | Player_StorePosition | 2 | stores the area id, the position from the area origin and 4096 * pitch and yaw in PlayerData (location, pos, rot) for the save; game_main calls it every frame |
| `001C99A0` | Player_IsBusy | 0 |  |
| `001C99C0` | Player_GetHp | 3 | returns the player's status summary hp (0 without a player) |
| `001C9A20` | Player_IsAttacking | 2 | returns ActorCtl.attacking, which the gun, bow and melee states set while the shot or swing is out; there is no crouch |
| `001C9A80` | Player_IsCasting | 2 | returns ActorCtl.spell_cast, set by Player_CastSpell in the frame the spell spawns |
| `001C9AE0` | Player_IsActionLocked | 0 |  |
| `001C9B40` | Player_GetLights | 3 | returns the address of player_lights, the MdlLights the player is drawn with (Player_UpdateArea eases it towards the area light set under the player, Player_DrawArms copies it into the weapon model's frame); ItemObj_DrawAll uses it for a held item |
| `001C9B50` | Player_GetAreaSlot | 2 | returns which of the two loaded map areas (0 or 1) the player stands in (PlayerProc_Collide); game_main turns it into the fog mask |
| `001C9B60` | Player_GetCtl | 2 | returns &player_actor->body->ctl, the player's ActorCtl, or NULL; the static inline copy in actor.h that carried this name is now Player_GetCtlInline |
| `001C9BA0` | PlayerData_Get | 2 |  |
| `001C9BB0` | PlayerData_Load | 1 |  |
| `001C9BF0` | Player_Exists | 3 |  |
| `001C9C00` | Player_CopyLightPos | 0 |  |
| `001C9C30` | Player_Destroy | 1 |  |
| `001C9CD0` | Player_InitActor | 2 | the type-0 init of the actor table: stores the actor as the player, installs the five PlayerProc callbacks, ties ActorCtl to PlayerData and loads the HUD textures (RIFLE01, JYO, DM_09, DM_10, TEN) |
| `001C9E30` | Player_Respawn | 1 |  |
| `001C9EA0` | PlayerData_InitNew | 0 |  |
| `001C9FB0` | Player_PlayLevelUpSe | 0 |  |
| `001C9FF0` | Player_UpdateStatusSounds | 2 | plays the Dark sound and the shown status effect's sound every 90 or 45 frames by level, and the low-HP heartbeat (sound 300 with a vibration) under 30% HP; it changes no status |
| `001CA1C0` | Player_PlayStatusSe | 0 |  |
| `001CA2B0` | Player_PlayHurtSe | 0 |  |
| `001CA2C0` | Player_PlayFallSe | 2 | plays sound 0x118; its one caller is Player_UpdateAir at the tenth frame in the air |
| `001CA2D0` | Player_PlayLandingSe | 2 | plays the landing sound of a surface (ActorCtl.surface, 16 water); Player_OnLand and the water splash call it |
| `001CA4A0` | Player_PlayFootstepSe | 2 | plays one of four step sounds of a surface (16 water), loud while running; Player_UpdateHeadBob calls it at each step of the bob and Player_UpdateClimb while climbing |
| `001CA6F0` | Player_PlayReloadSe | 2 | plays 0x94A when Player_HandleGunInput reloads the magazine from the inventory (motion 5) |
| `001CA700` | Player_PlayHitObjectSe | 0 |  |
| `001CA7B0` | Player_PlayHitEnemySe | 0 |  |
| `001CA860` | Player_PlayGunshotSe | 2 | plays 0x91B when Player_HandleGunInput fires a round (motion 4) |
| `001CA870` | Player_PlayBowReleaseSe | 2 | plays 0x940 when Player_HandleBowInput releases the arrow or bolt (motion 4) and consumes one |
| `001CA880` | Player_PlayMeleeSwingSe | 2 | plays the swing sound of a melee attack direction (1-4) when Player_HandleMeleeInput starts that attack |
| `001CA930` | Player_PlayRaiseGunSe | 2 | plays 0x91A when Player_HandleGunInput raises the gun (motion 1); the same sound as Player_PlayDrawBowSe |
| `001CA940` | Player_PlayDrawBowSe | 2 | plays 0x91A when Player_HandleBowInput starts drawing the bow (motion 1) |
| `001CA950` | Player_PlayNullSe | 0 |  |
| `001CA960` | Player_StepGiveItem | 2 | the step of Player_StartGiveItem: waits for the item object to settle, moves it to the hand over 15 frames, then to the target position and rotation and frees it; -1 when no item is held, 1 when done |
| `001CAB20` | Player_StartGiveItem | 2 | spawns the item at the position given (an NPC's, from the enemy script), removes count from the inventory and starts the hand animation Player_StepGiveItem plays: the player hands an item over |
| `001CAC30` | Player_StepReceiveItem | 2 | the step of Player_StartReceiveItem: moves the offered item toward the hand, adds it to the inventory (Inventory_Give) when the player presses the button 0x2000, then brings it to the hand and frees it; 1 when done |
| `001CADF0` | Player_StartReceiveItem | 2 | spawns the item an NPC offers at the position given (enemy script) and starts Player_StepReceiveItem; nothing is given until the player accepts |
| `001CAE90` | Player_ReleaseHeldItem | 0 |  |
| `001CAEF0` | Player_UseItem | 1 |  |
| `001CB980` | Player_AddBaseStats | 3 | adds eight u16 to the base stats at PlayerData + 0x20 (clamped 0-999) and recalculates; called on an enemy's death and by the Soul Pot in the item menu |
| `001CBA30` | PlayerData_GetCunes | 3 | returns the count of inventory entry 1 (PlayerData + 0xA6), item 1 being the Cune; the shop compares it with prices |
| `001CBA60` | Inventory_AddCunes | 2 | calls Inventory_ChangeCount(1, amount, 0): changes the count of item 1, the Cunes; the shop passes -price * quantity when buying and the sell price when selling |
| `001CBA80` | Inventory_Consume | 0 |  |
| `001CBC20` | Inventory_CountRounds | 2 | returns rounds + count * rounds_per_unit for an item of use type 5 (ammunition), else 0; Inventory_Consume subtracts from the same sum |
| `001CBCD0` | Inventory_Give | 0 |  |
| `001CBE40` | Inventory_CanCarry | 0 |  |
| `001CBED0` | Inventory_ChangeCount | 1 |  |
| `001CC060` | Inventory_GetCount | 2 | returns the item's inventory entry count |
| `001CC0C0` | Inventory_CanObtain | 2 | 1 while the player's held, stocked and deposited count (with the flag also MapState_CountItem's lying copies) is under the item's max_count, or for an item without max_count while none is held anywhere; enemy drops, map items and chests test it |
| `001CC250` | Equip_GetMainDamageType | 3 | returns the index (Slash, Break, Pierce, Element, Solvent, Spirit) of the largest of the weapon's six attack values, 0 for an item that is not a weapon |
| `001CC390` | Item_GetWeight | 3 | returns ItemDefinition.weight of the item (0 outside 0-0x3FF); the player's arm-motion setup subtracts 0.01 per unit from the swing speed (25 more above 3), it is no motion index |
| `001CC3F0` | Inventory_GetEntry | 1 |  |
| `001CC450` | Equip_WearRing | 2 | wears the item in slot 6 (the ring) by + 0x3F * (1 - 0.0007 * Concentration) and unequips broken items |
| `001CC5E0` | Equip_WearActiveWeapon | 2 | wears the weapon in the active hand (slot by bit 0 of PlayerData + 0x94) by 1 and unequips broken items |
| `001CC6F0` | Equip_WearWeaponOnHit | 2 | adds the hit's wear (times 1, 2 or 4 by its second argument) to the weapon in the active hand with Equip_AddWear and unequips broken items; Player_OnHitEnemy and Player_OnHitObject call it |
| `001CC830` | Equip_WearArmor | 2 | adds wear to the head, body, arms and legs pieces with Equip_AddWear, three times as much to the part the attack hit (Attack.part, 4 = random), and unequips broken items |
| `001CCC10` | Equip_AddWear | 3 | adds wear to an item, takes one durability point per ItemDefinition + 0x3E of it, keeps the remainder, returns whether the item broke |
| `001CCD30` | Equip_GetSlotEntry | 0 |  |
| `001CCD90` | Equip_GetSlotItem | 1 |  |
| `001CCDE0` | Item_GetType | 0 |  |
| `001CCE30` | Inventory_Recount | 0 |  |
| `001CCF00` | Equip_SetSlot | 0 |  |
| `001CCF50` | Equip_Assign | 1 |  |
| `001CD2D0` | Equip_IsStatusImmune | 2 | true when an equipped armour piece (slots 2-8) has a resist byte of 100 or more for the status (item order, hence the 3/4 swap); Player_AddStatus checks it before applying a status |
| `001CD450` | Player_GetEquipEffect | 2 | scans the equipped items' special effect ids (ItemDefinition + 0x22/0x23) for an id and returns the largest or smallest value (+ 0x24/0x25) |
| `001CD6C0` | Player_UpdateEquipEffects | 2 | per frame, applies the equipped special effects 8, 9, 11, 12 (HP/MP regen and loss every N frames) and 1-6 (inflict a status on the wearer) |
| `001CD980` | Player_GetWorstStatus | 2 | returns the status index and level to show, level 2 effects first, then level 1; 7 is the overweight stage |
| `001CDEC0` | Player_GetOverweightStage | 3 | compares the weight carried (ctl + 0x418) with the limit (+ 0x41A): 0 under, 1 over, 2 at least 10% over |
| `001CDF80` | Player_UpdateStatusDamage | 2 | every 30 frames: Poison (status 0) costs 3 or 6 HP by level, Curse level 2 (status 4) 1 HP and 1 MP, overweight stage 2 at least 5 HP |
| `001CE200` | PlayerData_GetStatusLevel | 3 | returns the level (the top byte of the status word) of a status, 0 while the status's immunity timer runs |
| `001CE270` | PlayerData_ClearStatus | 0 |  |
| `001CE2D0` | PlayerData_TickStatus | 0 |  |
| `001CE370` | Player_FillMagicGauge | 2 | adds one to ActorCtl.magic_gauge (up to magic_gauge_max) each time magic_gauge_timer passes 30 * (0.03 * mp_cost - 0.00003 * Concentration * mp_cost) frames of the ring in slot 6; draws nothing |
| `001CE4B0` | Player_FillAttackGauge | 2 | for a melee weapon (ranged kind 0) adds one to ActorCtl.attack_gauge each time attack_gauge_timer passes (0.3 + 0.05 * weight - 0.00004 * Dexterity * weight) * 30 frames; draws nothing |
| `001CE660` | Player_SetupMagicGauge | 2 | sets magic_gauge_max from the ring's MP cost (1 at 100 or more, 2 at 50, else 3) plus Mind / 300, capped at 6, and clears or clamps the gauge (the flag clears it); no ring or no spell empties it |
| `001CE7D0` | Player_SetupAttackGauge | 2 | sets attack_gauge_max from the weapon weight (1 at 30 or more, 2 at 15, else 3) plus Vitality / 300, capped at 6, or the magazine size for a gun (gauge = rounds loaded) and a bow (gauge 0); the flag clears the gauge |
| `001CEA50` | Player_SetupGauges | 2 | calls Player_SetupAttackGauge and Player_SetupMagicGauge on the player's ActorCtl with its flag; the equipment menu passes 1 after a change |
| `001CEAA0` | Player_AddHp | 3 | adds to PlayerData + 4 (HP), clamped to 0 and to + 0 (max HP); at 0 starts the death sequence; the game has no experience |
| `001CEBA0` | PlayerData_TickBuffs | 2 | counts down the six u16 timers at PlayerData + 0x70, which Player_CalcAttack and Player_RecalcStats read as +50% attack and defense per damage type |
| `001CEBF0` | Player_CalcAttack | 1 |  |
| `001CEDC0` | Player_RecalcStats | 1 |  |
| `001CF480` | Player_CalcStatsFor | 0 |  |
| `001CF510` | Stats_CalcAttack | 0 |  |
| `001D0000` | Stats_CalcHandsAttack | 2 | fills the six attack values (and the inflicted status) of the weapons in the hands of the mask (bit 0 right, bit 1 left; a two-handed weapon replaces them), adds the ring's six values and the stat bonus of Stats_AddWeighted: Player_RecalcStats stores it in ActorCtl.attack; no defense is computed |
| `001D0610` | Stats_AddWeighted | 1 |  |
| `001D08E0` | Stats_CalcBase | 0 |  |
| `001D10B0` | Stats_CalcMaxMp | 3 | swapped with 001D1110: 500 + 4*s4 + 2*(s5+s6+s7) capped at 9999, the max MP formula Player_RecalcStats stores at PlayerData + 2 |
| `001D1110` | Stats_CalcMaxHp | 3 | swapped with 001D10B0: 500 + 4*s0 + 2*(s1+s2+s3) capped at 9999, the max HP formula Player_RecalcStats stores at PlayerData + 0 |
| `001D1170` | Stats_CalcWeight | 0 |  |
| `001D1240` | Item_GetStatBlock | 0 |  |
| `001D1CB0` | ItemType_IsTwoHanded | 2 | true for weapon types 2, 4, 6, 9, 11-13, 15-19: the two-handed swords, hammers and axes, bows, crossbows and long guns |
| `001D1D50` | ItemType_GetRangedKind | 2 | 1 for the gun types 7, 8, 10-18, 2 for the bow and crossbow (9, 19), 0 for melee weapons |
| `001D1DA0` | ItemType_IsBow | 2 | true for weapon types 9 (bow) and 19 (crossbow); the game has no shields |
| `001D1DD0` | ItemType_IsFullAuto | 2 | true for weapon types 15 (submachine gun) and 16 (machine gun) |
| `001D1E00` | ItemType_IsSniperRifle | 2 | true for weapon type 12, the sniper rifle |
| `001D1E10` | PlayerData_GetEquipEntry | 0 |  |
| `001D1E80` | Attack_PlaySe | 0 |  |
| `001D1F20` | Attack_SpawnSfx | 0 |  |
| `001D21E0` | Attack_TriggerSfxEvent | 0 |  |
| `001D22E0` | Attack_TraceProjectile | 0 |  |
| `001D2890` | Attack_FindHitPart | 2 | returns the index of the nearest of the actor's targetable parts (ActorPartDef bit, kinds 1 and 2 skipped for enemies) that the particle's segment crosses, and that hit, or -1 |
| `001D2A20` | Attack_IsEnemy3Class | 1 | returns the def's move.unk_1D.b2, the actor class that hit-rule bit enemy_3 (mask 8) selects in Attack_TraceProjectile and Attack_SpawnHitEffect; the bit is clear in every creature def on the disc, so the data does not say what the class is |
| `001D2A40` | Attack_IsEnemy1Class | 1 | a non-player actor (id != 0) whose def's move.unk_1D.b2 is clear: the actors Attack_TraceProjectile lets a particle hit only when one of its hit rules has enemy_1 (mask 2); nothing tests activity |
| `001D2A70` | Attack_IsPlayer | 2 | returns whether the actor's id (its first u16) is 0, the player; Attack_TraceProjectile skips the player with it unless the hit rules allow the player |
| `001D2A80` | Attack_GetActorMask | 2 | ors the actor kinds the particle's four hit rules hit (1 player, 2 4 8 the enemy kinds); Attack_TraceProjectile tests the actors against it |
| `001D2B80` | Attack_GetCollFlags | 0 |  |
| `001D2C60` | Attack_GetHitRules | 2 | returns the particle's emitter's four FxHitRule records (the same address every hit-rule loop computes) |
| `001D2CB0` | Attack_SpawnHitEffect | 1 |  |
| `001D31E0` | Attack_Ricochet | 0 |  |
| `001D3810` | Attack_HandleSfxEvent | 1 |  |
| `001D3A90` | Attack_ApplyHit | 0 |  |
| `001D3BF0` | Mc_PollGetInfo | 2 | one step of sceMcGetInfo + sceMcSync for a port/slot on the caller's step counter (a second try after a failed call), storing the result in McState.res; Mc_StepWriteChecked and Mc_StepReadChecked call it, Mc_Update never runs it as a command |
| `001D3CE0` | Mc_GetInfoStatus | 2 |  |
| `001D3DA8` | Mc_SetErrorStatus | 2 | maps an sceMcSync result to an error code in McState (0x4B6450 is McState + 0x98, the field the step functions set); called by the read and write steps after a failed sync |
| `001D3E30` | Mc_StepGetInfo | 3 | command 3 of Mc_Update (started by Mc_StartGetInfo): sceMcGetInfo + sceMcSync into McState's type, free, format and res slots of the port/slot |
| `001D3FE8` | Mc_StepGetDir | 3 | state machine over sceMcGetDir + sceMcSync; command 4 of Mc_Update |
| `001D4170` | Mc_StepWriteChecked | 3 |  |
| `001D4A78` | Mc_StepReadChecked | 3 |  |
| `001D5280` | Mc_StepWrite | 3 | sceMcOpen (create/write), sceMcWrite of the caller's buffer in 0x400-byte pieces, sceMcClose; command 7 of Mc_Update, started by Mc_StartWrite |
| `001D58C0` | Mc_StepCopyFile | 3 | sceRead of an sceOpen'ed file in 0x400-byte pieces, each written to the card with sceMcWrite, then sceClose/sceMcClose; command 8 of Mc_Update |
| `001D5F88` | Mc_StepRead | 3 | sceMcOpen, sceMcRead, sceMcClose; command 12 of Mc_Update |
| `001D6428` | Mc_StepFormat | 3 | sceMcFormat + sceMcSync; command 9 of Mc_Update |
| `001D6550` | Mc_StepChdir | 3 | sceMcChdir + sceMcSync; command 10 of Mc_Update |
| `001D6688` | Mc_StepMkdir | 3 | sceMcMkdir + sceMcSync; command 11 of Mc_Update |
| `001D67A8` | Mc_StepFindFile | 3 | sceMcGetDir of the name with at most one entry; a result above 0 sets status 0x2E (found), 0 sets 0x2D; command 13 of Mc_Update |
| `001D6910` | Mc_StartGetInfo | 3 | sets cmd 3, which Mc_Update runs as Mc_StepGetInfo (sceMcGetInfo); every SaveSys step starts with it before reading the card state |
| `001D6958` | Mc_StartGetDir | 3 | sets cmd 4, which Mc_Update runs as Mc_StepGetDir (sceMcGetDir with name, mode, maxent and the table); the save code lists the game directory through it |
| `001D69B0` | Mc_StartWriteChecked | 3 | sets cmd 5 with the name, buffer and size, which Mc_Update runs as Mc_StepWriteChecked (Mc_PollGetInfo, sceMcGetDir, sceMcOpen for create/write) |
| `001D6A18` | Mc_StartReadChecked | 3 | sets cmd 6 with the name, buffer and size, which Mc_Update runs as Mc_StepReadChecked (Mc_PollGetInfo, sceMcOpen for read) |
| `001D6A80` | Mc_StartWrite | 3 | sets cmd 7 with the name, buffer and size, which Mc_Update runs as Mc_StepWrite (sceMcOpen for create/write, sceMcWrite, sceMcClose) |
| `001D6AE8` | Mc_StartCopyFile | 3 | sets cmd 8 with the card name and the host path, which Mc_Update runs as Mc_StepCopyFile (sceRead of the host file, sceMcWrite to the card) |
| `001D6B50` | Mc_StartRead | 3 | sets cmd 12, which Mc_Update runs as Mc_StepRead (sceMcOpen for reading, sceMcRead in 0x400-byte blocks into buf) |
| `001D6BB8` | Mc_StartFormat | 3 | sets cmd 9, which Mc_Update runs as Mc_StepFormat (sceMcFormat); SaveSys_StartFormat's request runs it |
| `001D6C10` | Mc_StartChdir | 3 | sets cmd 10, which Mc_Update runs as Mc_StepChdir (sceMcChdir of name with path2 as the current-directory buffer) |
| `001D6C60` | Mc_StartMkdir | 3 | sets cmd 11, which Mc_Update runs as Mc_StepMkdir (sceMcMkdir); SaveSys_StepSave calls it with the game directory's name when the directory is absent |
| `001D6CB0` | Mc_StartFindFile | 2 | sets cmd 13, which Mc_Update runs as Mc_StepFindFile (sceMcGetDir of the name, one entry) |
| `001D6D00` | Mc_Update | 3 | dispatches McState's command to its step function and clears the command when the step ends |
| `001D6E48` | Mc_GetCardStatus | 2 | turns the card type and sceMcGetInfo result Mc_StepGetInfo stored for a port/slot into an error code; SaveSys_StepSave and SaveSys_StepLoad call it before their card operations |
| `001D6F80` | Mc_Init | 3 |  |
| `001D6FE8` | Mc_GetInfoResult | 2 | returns McState.res[port][slot], the sceMcGetInfo result Mc_StepGetInfo (command 3) and Mc_PollGetInfo store; not the card type |
| `001D7008` | Mc_GetFreeClusters | 3 |  |
| `001D7078` | Mc_GetCardType | 2 | returns McState.type[port][slot], the card type sceMcGetInfo reports (2 PS2 card, 3 PocketStation in Mc_GetCardStatus); not the format |
| `001D7098` | Mc_GetResult | 1 |  |
| `001D70A8` | Mc_GetError | 2 | returns McState.err, the error code each Mc_Step* sets (100 on a failed SDK call); SaveSys compares it with 100 |
| `001D70B8` | Mc_CheckRoom | 2 | compares the free clusters from sceMcGetInfo (less 2) with the size asked for; error 30 when full, 31 when too small |
| `001D7110` | Pad_Read | 3 | scePadRead into a local buffer; on a good read checks the terminal id and stores the data with the button word inverted |
| `001D71E0` | Pad_StepRepeat | 3 |  |
| `001D7290` | Pad_Init | 3 |  |
| `001D72F8` | Pad_PortOpen | 3 |  |
| `001D7350` | Pad_UpdateAll | 3 |  |
| `001D7AF0` | Pad_GetState | 3 | returns the slot's scePadGetState result (Pad_UpdateAll stores it; Input_Update compares it with 6, scePadStateStable) |
| `001D7B18` | Pad_GetMode | 0 |  |
| `001D7B40` | Pad_GetReqState | 3 | returns the slot's scePadGetReqState result, stored by Pad_UpdateAll |
| `001D7B68` | Pad_GetRecord | 1 |  |
| `001D7B90` | Pad_GetHeld | 2 | returns the button word of the slot's read record (inverted to active high by Pad_Read) |
| `001D7BB8` | Pad_GetPressed | 2 | returns the buttons that went down this frame (Pad_UpdateAll: buttons & ~previous) |
| `001D7BE0` | Pad_GetRepeated | 2 | returns the auto-repeat edges Pad_StepRepeat computes |
| `001D7C08` | Pad_SetRepeat | 3 |  |
| `001D7C80` | Pad_ClearRepeat | 3 |  |
| `001D7CB8` | Pad_SetActBuffer | 1 |  |
| `001D7D08` | Pad_SetRumble | 3 |  |
| `001D7D58` | Pad_SetRumbleSmall | 2 | writes the level to act[0] while the port's small_rumble_enabled is set (Input_Poll sets it every frame); act[0] is the actuator Pad_SetRumble switches only on or off (and leaves alone while small_rumble_enabled is set), the DualShock's small motor |
| `001D7D90` | Pad_SetEnabled | 0 |  |
| `001D7DB8` | Pad_RequestDigital | 3 |  |
| `001D7DE8` | Pad_RequestAnalog | 3 |  |
| `001D7E38` | Pad_RequestPressure | 2 | asks Pad_UpdateAll for mode 2 (pressure) like Pad_RequestAnalog asks for 1, refusing when the pad is analog without pressure mode |
| `001D7E90` | Pad_GetConnected | 1 |  |
| `001D7EC0` | SndDrv_RestoreState | 2 | waits for the RPC client, copies the save buffer SndDrv_SaveState filled into the uncached RPC buffer and sends it with driver command 0x80000; Strm_Stop and the movie path call it when they hand the driver back |
| `001D7FD0` | SndDrv_SaveState | 2 | waits for the RPC client, calls driver command 0x70000 receiving 0x200 bytes and copies them into a save buffer; Strm_PlayFile and the movie path call it before they take the driver over, Snd_Init at its end |
| `001D80C0` | SndDrv_SetParam | 0 |  |
| `001D80E0` | SndDrv_AllocIopBuffer | 1 |  |
| `001D8210` | SndDrv_StartThread | 1 |  |
| `001D8320` | SndDrv_SetCallback | 1 |  |
| `001D8340` | SndDrv_GetRecvBuffer | 1 |  |
| `001D8350` | SndDrv_CallWithData | 1 |  |
| `001D84F0` | SndDrv_Call1 | 1 |  |
| `001D85D0` | SndDrv_Call | 2 |  |
| `001D8680` | SndDrv_CallArgs | 2 |  |
| `001D87F0` | SndDrv_SetPan | 0 |  |
| `001D8810` | SndDrv_IsInitialized | 1 |  |
| `001D8820` | SndDrv_Shutdown | 1 |  |
| `001D8890` | SndDrv_Bind | 2 |  |
| `001D8960` | SndDrv_CallRpc | 2 |  |
| `001D8AB0` | SndDrv_RpcServerFunc | 1 |  |
| `001D8BE0` | SndDrv_RpcServerThread | 1 |  |
| `001D8C50` | Strm_DrvGetStatus | 1 |  |
| `001D8C60` | Strm_DrvCloseFile | 1 | sends stream command 0x03040000 for a channel: Strm_Stop sends it after Strm_DrvStop, and Strm_DrvOpenFile sends the same command when an open fails |
| `001D8C80` | Strm_DrvStop | 0 |  |
| `001D8CA0` | Strm_DrvSetVolume | 1 |  |
| `001D8CC0` | Strm_DrvSetMode | 1 |  |
| `001D8CE0` | Strm_DrvOpen | 0 |  |
| `001D8D20` | Strm_DrvOpenFile | 1 |  |
| `001D8DF0` | Strm_DrvClose | 1 |  |
| `001D8E30` | Strm_DrvInit | 0 |  |
| `001D8E70` | SndDrv_FlushEffects | 0 |  |
| `001D8EC0` | SndDrv_SetPortParam | 0 |  |
| `001D8F10` | SndDrv_SetReverb | 0 |  |
| `001D8F30` | SndDrv_AllocBuffer | 1 |  |
| `001D8FA0` | Bgm_DrvGetStatus | 0 |  |
| `001D8FB0` | Bgm_GetState | 0 |  |
| `001D8FC0` | Bgm_Play | 0 |  |
| `001D9470` | Bgm_FindTrack | 0 |  |
| `001D95E0` | Bgm_Poll | 0 |  |
| `001D9650` | Bgm_SetVolume | 1 |  |
| `001D9680` | Bgm_StopAfterFade | 2 | ends the BGM like Bgm_Stop (driver command 0x020E instead of 0x0206, waits for the DMA, state 0); Snd_Update calls it when the fade-out volume reaches 0; it updates nothing |
| `001D9710` | Bgm_Stop | 0 |  |
| `001D97A0` | Bgm_Resume | 0 |  |
| `001D9820` | Bgm_ApplyVolume | 0 |  |
| `001D98D0` | Bgm_SetTrackParam | 0 |  |
| `001D9990` | Bgm_TickWrap | 1 | its body is a call of Bgm_Tick |
| `001D99A0` | Bgm_Init | 0 |  |
| `001D9A80` | Bgm_Tick | 0 |  |
| `001D9BC0` | Bgm_DmaChunk | 0 |  |
| `001D9DC0` | Bgm_RpcCallback | 0 |  |
| `001D9E30` | Se_FlushQueue | 0 |  |
| `001D9EA0` | Se_SetSpuBase | 2 | stores its argument as both the start and the next free address of the sound RAM allocation (SeSpuHeap); Snd_Init passes 0xD010 after Se_Init has set 0x5010 |
| `001D9EC0` | Se_SetMasterVolume | 0 |  |
| `001D9EE0` | Se_StopGroup | 0 |  |
| `001D9F00` | Se_GetFlag | 0 |  |
| `001D9F10` | Se_ReadStatus | 0 |  |
| `001D9FC0` | Se_UpdateStatus | 0 |  |
| `001DA1D0` | Se_SendVoiceParams | 0 |  |
| `001DA340` | Se_CalcVoiceParam | 0 |  |
| `001DA4F0` | Se_IsVoiceActive | 1 |  |
| `001DA530` | Se_StopVoice | 0 |  |
| `001DA620` | Se_SetVoiceParams | 0 |  |
| `001DA720` | Se_ApplyEffect | 2 | copies SeState.effects[i] (the SPU effect settings Se_RegisterEffect stored from the area's SEEa chunk) into entry 4 and sends entry 4 to the sound driver (command 0x400800); Snd_Update calls it with snd_state.effect while effect_pending; no volume is involved |
| `001DA7D0` | Se_FreeEffect | 2 | marks SeState.effects[i] free (id = -1) and flushes the cache; Snd_LoadBank frees the area's previous settings with it before registering the new ones |
| `001DA840` | Se_RegisterEffect | 2 | stores a map bank's SEEa values in the first free SeState.effects entry as an sceSdEffectAttr-shaped record (mode with 0x100, depth_l, depth_r, delay, feedback) and returns its index, -2 when all four are taken |
| `001DA8F0` | Se_SetPortVolume | 2 | sends the port's channel and a value to the driver (0x20A00); every caller passes a volume (Snd_SetAllPortVolume and Snd_Update with snd_state.se_volume, Snd_UpdateBankLoad with the SE option level x2 capped at 0x7F after a bank load) |
| `001DA920` | Se_FreePort | 2 | frees the IOP memory of SePort i (sceSifFreeSysMemory of iop_addr) and clears it; SndCh_StopGroup passes snd_state.port[group], and Se_UnloadBank is the one for banks |
| `001DA9A0` | Se_BindBank | 0 |  |
| `001DAA50` | Se_PollTransfer | 0 |  |
| `001DAA90` | Se_UploadPort | 2 | the IOP upload state machine for SePort i (0 to 7): allocates the port's IOP heap, then copies the buffer with Se_DmaBegin/Se_DmaStep; the SeBank version is the next row |
| `001DAC30` | Se_FindFreePort | 2 | returns the first of the eight SePorts with no IOP memory (iop_addr 0), -1 when none; its caller stores it in snd_state.port[group] |
| `001DAC70` | Se_SetBankSlot | 0 |  |
| `001DACB0` | Se_UnloadBank | 0 |  |
| `001DAEF0` | Se_SetChannel | 0 |  |
| `001DAF80` | Se_WaitDma | 0 |  |
| `001DB020` | Se_TransferBank | 0 |  |
| `001DB410` | Se_AllocIopHeap | 0 |  |
| `001DB4D0` | Se_PollTransferB | 0 |  |
| `001DB510` | Se_UploadBank | 2 | the same upload state machine for SeBank i (0 to 15) and its own state word: allocates the bank's IOP heap and copies the buffer with Se_DmaBegin/Se_DmaStep |
| `001DB6B0` | Se_FindFreeBank | 2 | returns the first of the sixteen SeBanks with no IOP memory (iop_addr 0), -1 when none; SndBank_IopTransferC stores it in snd_state.bank[group] |
| `001DB700` | Se_SendCommand | 0 |  |
| `001DB780` | Se_Stop | 0 |  |
| `001DB7F0` | Se_Start | 0 |  |
| `001DB830` | Se_DmaStep | 1 |  |
| `001DB9B0` | Se_DmaBegin | 1 |  |
| `001DBAC0` | Se_Init | 1 |  |
| `001DBD20` | Se_ParseVoiceMap | 0 |  |
| `001DBDB0` | Se_QueueCommand | 1 |  |
| `001DBEA0` | Se_Cos | 2 | 0x3FFF * cos of an angle of 0x800 to the turn: Se_Sin of the angle plus a quarter turn (0x200), read from the quarter sine table with linear interpolation; Se_CalcVoiceParam splits a pan with it |
| `001DC0F0` | Se_Sin | 2 | 0x3FFF * sin of an angle of 0x800 to the turn, read from the 128-entry quarter sine table (0x3FFF * sin(i * pi / 256)) by quadrant with linear interpolation |
| `001DC328` | Vu0_CopyQword | 3 |  |
| `001DC338` | Vu0_CopyQwordB | 3 |  |
| `001DC348` | Vu0_LoadMatrixVf1 | 3 |  |
| `001DC360` | Vu0_LoadLightVf5 | 2 |  |
| `001DC370` | Vu0_LoadMatrixVf8 | 3 |  |
| `001DC388` | Vu0_LoadVf12Vf13 | 2 |  |
| `001DC398` | Vu0_ProjectToScreen | 3 | VU0: vector times the matrix in vf1-vf4, divide by w, vftoi4 (GS 12.4 fixed point), store |
| `001DC400` | Vu0_ProjectToScreenFog | 2 | as Vu0_ProjectToScreen, with w = vf12.w + vf13.w / w; that this is the fog value is inferred, nothing in the repo reads it as fog |
| `001DC468` | Vu0_ProjectToScreen3 | 3 | Vu0_ProjectToScreen for three vectors, interleaved |
| `001DC510` | Vu0_ProjectToScreenFog3 | 2 | Vu0_ProjectToScreenFog for three vectors, interleaved; the fog reading is inferred as for Vu0_ProjectToScreenFog |
| `001DC5C0` | Vu0_LightColor | 3 | VU0: normal times the light directions in vf5-vf7, clamped at 0, times the light colours and ambient in vf8-vf11, times the vertex colour, vftoi0 |
| `001DC638` | Vu0_LightColor3 | 2 |  |
| `001DC6F8` | Matrix_Multiply | 3 | VU0: 4x4 matrix product |
| `001DC770` | Vector_WeightedSum4 | 3 | VU0: the four rows of a matrix weighted by x, y, z, w of a vector and summed |
| `001DC7A0` | Vector_Mul | 2 |  |
| `001DC7B8` | Vector_FtoI4 | 3 |  |
| `001DC7C8` | Vector_FtoI0 | 3 |  |
| `001DC7D8` | Vector_ItoF4 | 3 |  |
| `001DC7E8` | Vector_ItoF0 | 3 |  |
| `001DC7F8` | Vector_Add3 | 3 |  |
| `001DC810` | Vector_Add4 | 3 |  |
| `001DC828` | Vector_Sub3 | 3 |  |
| `001DC840` | Vector_Sub4 | 2 |  |
| `001DC858` | Vector_Scale3 | 3 | VU0: xyz times a float |
| `001DC870` | Vector_Scale4 | 3 | VU0: xyzw times a float |
| `001DC888` | Vector_Cross | 3 | VU0: vopmula/vopmsub, the cross product |
| `001DC8A0` | Vector_ApplyMatrix | 3 |  |
| `001DC8D0` | Vector_Normalize | 3 |  |
| `001DC900` | PressStart_Draw | 2 | menu 5's draw handler (between the opening movie, menu 4, and the title menu, 6): fades in the title layout's elements and pulses the glow, drawing the list with PressStartProc_DrawPrompt; no credits |
| `001DCC30` | PressStart_Update | 2 | menu 5's update handler: a button press goes to the title menu 6 (setting the event's flag b5 when it came in the first 100 frames), and after 1800 idle frames fades the title music out and returns to the opening (menu 4) |
| `001DCE70` | PressStart_DrawBg | 1 | draws list 1 of the title layout (3) with PressStartProc_DrawBg after fading in its two alphas; no caller in C (menu 5 draws list 0) |
| `001DCF80` | PressStartProc_DrawBg | 1 | the draw proc of the title layout's background elements: sprites faded by press_start_bg_alpha, kind 0x64 by press_start_sprite_alpha, kind 0x65 text 0x80, kind 0x66 the pulsing glow with additive blend; option.c uses it too |
| `001DD510` | PressStartProc_DrawPrompt | 2 | the draw proc of the press-start list: kind 0xC8 the pulsing prompt sprite and 0xC9 the text PUSH START, both at the prompt's alpha |
| `001DD650` | PressStart_HandleEvent | 2 | on menu 5's entry event (25) resets the press-start fades and timer and starts the title music STA_TI.ADX |
| `001DD700` | Menu_DrawHelpText | 1 |  |
| `001DD7F0` | ShopMenu_DrawItemInfoRing | 2 | draws layout 2's list 10 turned about (735, 129) by the angle with ShopProc_DrawItemInfo for an item: its durability, maximum durability and weight; the shop passes its page, the equipment screen -1 |
| `001DDA20` | ShopProc_DrawItemInfo | 0 |  |
| `001DE0D0` | ShopMenu_DrawItemStatsRing | 2 | draws layout 6's list 1 turned about (735, 129) by the angle with ShopProc_DrawItemStats for an item: durability, maximum durability, weight and price |
| `001DE2D0` | ShopProc_DrawItemStats | 0 |  |
| `001DEB00` | ShopMenu_DrawCategoryRing | 2 | draws layout 6's list 0 turned about (108, 72), fading with the angle, with ShopProc_DrawCategory: the category icons and cursor, the page title and the Cunes held; stores the page and category the procs read |
| `001DED50` | ShopProc_DrawCategory | 2 | the category ring's element proc: hides the icons the page does not offer, draws the cursor on the category (the list Shop_BuildList fills), the page title ("BUY", "SELL", "PUT", "DRAW", "HEALING", "REPAIR") and the Cunes held (PlayerData_GetCunes) |
| `001DF360` | Menu_DrawItemDesc | 1 |  |
| `001DF460` | Menu_ResetItemDescFade | 2 | sets the item text's fade-in alpha that Menu_DrawItemDesc raises 0x10 a frame back to 0; nothing scrolls |
| `001DF470` | Menu_DrawSlotLabel | 2 | draws layout 0's list 9 slid left by 80 * the fraction with MenuProc_DrawLabel: the equipment slot's name, help.txm 80 + slot ("WEAPON R" .. "SHORT CUT"; 100 gives 90 "ITEM", -1 79 "WEAPON") |
| `001DF580` | MenuProc_DrawLabel | 0 |  |
| `001DF670` | PlayTime_Update | 1 |  |
| `001DF790` | PlayTime_Diff | 2 |  |
| `001DF910` | PlayTime_DiffNow | 2 |  |
| `001DF930` | PlayTime_CopyClock | 1 |  |
| `001DF960` | PlayTime_Resume | 1 |  |
| `001DF990` | PlayTime_Pause | 1 |  |
| `001DF9A0` | PlayTime_Tick | 1 |  |
| `001DFAA0` | PlayTime_Load | 1 |  |
| `001DFBB0` | PlayTime_Reset | 1 |  |
| `001DFCB0` | Task_Cancel | 2 | for one task (or all, NULL): turns a pending read request (2) into a stop request (3), waits (Task_Wait) while a read is in progress, then frees the task (state and request 0, owner -1, ResIo close); Task_Init calls it with NULL to clear the queue |
| `001DFEE0` | Task_Free | 2 | for one task (or all, NULL): waits (Task_Wait) while a read is in progress, then frees the task (state and request 0, owner -1, ResIo close); it runs nothing |
| `001E0020` | Task_Wait | 2 | runs Task_Update until res_queue.state (NULL) or the task's state is no longer reading (1 or 4), with only the current poller running meanwhile; it does one thing, wait |
| `001E0160` | Task_SetContinuous | 2 | stores its value in ResTask.continuous, which makes Task_ReadChunk advance through the buffer instead of pausing after each chunk; ResTask.priority is a separate field that Task_Request sets |
| `001E0180` | Task_Release | 2 | sets request 1 on one task (or all, NULL): Task_Schedule then frees the task once any read in progress has finished; the streamers call the wrapper on a task still busy when they drop it |
| `001E01F0` | Task_Resume | 2 | puts a waiting (2) or paused (5) task back to waiting with a read request (2): the streamers call the wrapper in state 5 after they copied the chunk out of load_buf |
| `001E02A0` | Task_GetState | 0 |  |
| `001E02C0` | Task_Request | 2 | takes the first free task, opens the file through ResIo.open and queues its read (state and request 2) with the priority and buffer given, owned by the current poller; NULL when no task is free or the open fails; Res_StartRead wraps it |
| `001E03C0` | Task_Update | 2 | the per-frame step of the resource queue: runs the registered pollers, recomputes res_queue.state from the requests' states and calls Task_Schedule; Res_Update wraps it and the frame code and the map's wait loop call that every frame; it initialises nothing |
| `001E0560` | Task_SetPollers | 2 | stores the poller array and count Task_Update runs (res_queue.pollers, poller_count) and resets the current poller to -1 |
| `001E0590` | Task_Init | 2 | sets up the resource queue once (res_queue_started): copies the ResIo, stores the task array, its stride and count, clears the mode bits and frees every task (Task_Cancel(NULL)); runs after the old Task_Init became Task_Update |
| `001E0680` | Task_Schedule | 1 |  |
| `001E0AB0` | Task_ReadChunk | 2 | reads the next 0x20000 bytes of a reading task through ResIo.read; then advances the buffer (continuous) or rewinds it and asks to pause (state 4, request 3); when the read returns 0 it closes the task as done (3) or failed (6) |
| `001E0C10` | GlowFx_Update | 0 |  |
| `001E0D30` | GlowFx_Stop | 0 |  |
| `001E0E80` | GlowFx_StopAll | 0 |  |
| `001E0F30` | GlowFx_SetParams | 0 |  |
| `001E1050` | GlowFx_Start | 0 |  |
| `001E1200` | GlowFx_Init | 0 |  |
| `001E1250` | ImageLoader_Update | 2 | the task ImageLoader_Init registers: reads the file each ImageLoader_Request slot names into the loader's pool, 0x80000 bytes at a time; nothing in it is a sound |
| `001E1570` | ImageLoader_Request | 1 |  |
| `001E1760` | ImageLoader_SetPool | 2 | stores the MemPool the image loader allocates its files from (Pool_Alloc in its task, Pool_Free in ImageLoader_Request); menu.c passes the menu pool |
| `001E1770` | ImageLoader_Init | 0 |  |
| `001E1810` | MapSe_BindBank | 0 |  |
| `001E19A0` | MapSe_LoadTask | 1 |  |
| `001E1CC0` | MapSe_Flush | 0 |  |
| `001E1D20` | MapSe_IsReady | 2 | returns MapSeLoad.ready, set once the map SE file is in and its banks requested; the game loop's area load waits on it |
| `001E1D30` | MapSe_Request | 0 |  |
| `001E1D70` | MapSe_Init | 0 |  |
| `001E1E08` | GsText_Alloc | 0 |  |
| `001E1E50` | AlignUp | 3 |  |
| `001E1E70` | GsText_SetFont | 3 | stores its argument as the text state's font, the record GsText_FindGlyph searches and GsText_DrawString takes the line height from |
| `001E1E80` | GsText_SetQword | 0 |  |
| `001E1EA8` | GsText_SetFlag | 0 |  |
| `001E1EE0` | GsText_GetPacketSize | 2 | returns 16 * (12 * glyphs + ...) bytes; Credits_Setup allocates that much and hands it to GsText_SetPacketBuf, which divides it back into a glyph capacity |
| `001E1F28` | GsText_SetPacketBuf | 2 | aligns the buffer to 16, stores it as packet_base and packet_bytes and derives the glyph capacity from the size |
| `001E1FC8` | GsText_GetWorkSize | 2 | returns 0x1C8 + 2 * n: the GsTextState and GsTextStyle that GsText_Init allocates plus n wide characters; Credits_Setup allocates that much for GsText_Init |
| `001E1FD8` | GsText_GlyphSize | 0 |  |
| `001E1FF0` | GsText_SetQueue | 2 | stores its arguments as gs_text->queue_base and queue_bytes |
| `001E2008` | GsText_GetCount | 0 |  |
| `001E2018` | GsText_Init | 1 |  |
| `001E2148` | GsText_ResetState | 0 |  |
| `001E21E0` | GsText_FlushPacket | 0 |  |
| `001E23C8` | GsText_Begin | 1 |  |
| `001E2430` | GsText_End | 1 |  |
| `001E24A0` | GsText_Kick | 1 |  |
| `001E2578` | GsText_Printf | 1 |  |
| `001E2610` | GsText_Print | 3 | converts its argument as a Shift-JIS string (Sjis_ToWide) and draws it at the pen |
| `001E2650` | GsText_PrintfAt | 1 |  |
| `001E26F8` | GsText_PrintAt | 3 | converts its second argument as a Shift-JIS string (Sjis_ToWide) and draws it at the position given first |
| `001E2748` | GsText_DrawString | 2 |  |
| `001E2A08` | GsText_SetEscapeChar | 3 | sets the character GsText_ParseEscape takes as the start of an escape (GsText_Init passes '#') |
| `001E2A18` | GsText_SetLineSpacing | 3 | sets the gap GsText_DrawString and GsText_Measure add to the font height for each new line |
| `001E2A28` | GsText_SetScale | 1 |  |
| `001E2A48` | GsText_SetRubyScale | 3 | sets the two factors GsText_EmitGlyph multiplies into the scale only for ruby glyphs (GsText_ResetState: 1/3) |
| `001E2A68` | GsText_SetScaleUniform | 0 |  |
| `001E2AB0` | GsText_SetColor | 3 | sets the current and the default text colour, the 0xAARRGGBB word GsText_SetVertex copies into each vertex (credits passes its RGBA bytes) |
| `001E2AC8` | GsText_SetItalicSlant | 3 | sets the value GsText_EmitGlyph multiplies by the italic flag and the x scale to shift the top of each glyph |
| `001E2AD8` | GsText_SetAlign | 0 |  |
| `001E2AE8` | GsText_SetBold | 3 | sets the attribute the B/b escapes set; GsText_EmitGlyph draws each glyph twice while it is set |
| `001E2AF8` | GsText_SetItalic | 3 | sets the attribute the I/i escapes set; GsText_EmitGlyph shifts the top vertices by it times the slant |
| `001E2B08` | GsText_SetRuby | 3 | sets the attribute the R/r escapes set; GsText_EmitGlyph then draws above the last glyph at the ruby scale without advancing the pen, and GsText_Measure skips the glyph |
| `001E2B18` | GsText_SetPos | 1 |  |
| `001E2B40` | GsText_GetPos | 1 |  |
| `001E2B60` | GsText_SetClip | 3 | stores its four arguments in the clip rectangle GsText_EmitGlyph tests every glyph against (GsText_Init sets it to 0, 0, 640, 448) |
| `001E2B88` | GsText_Measure | 2 |  |
| `001E2D08` | GsText_GetAttr | 3 | returns the four escape attributes (colour, bold, italic, ruby) that GsText_ParseEscape updates |
| `001E2D38` | GsText_SetAttr | 3 | copies the four escape attributes back into the style after GsText_ParseEscape (GsText_DrawString) |
| `001E2D70` | GsText_ParseEscape | 1 |  |
| `001E2E78` | GsText_ParseHex | 0 |  |
| `001E2FF8` | HexDigit | 3 |  |
| `001E3058` | GsText_FindGlyph | 1 |  |
| `001E3178` | GsText_EmitGlyph | 1 |  |
| `001E3688` | GsText_WaitDma | 1 |  |
| `001E3758` | GsText_SetVertex | 0 |  |
| `001E3790` | GsText_EmitQuad | 1 |  |
| `001E39F8` | GsText_EmitTag | 0 |  |
| `001E3AF8` | Credits_GetWorkSize | 2 | it returns the text renderer's two buffer sizes plus 0x80 bytes (one CreditsNode) per entry of the file; Ending_* pass a block of that size to Credits_Load, whose Credits_Alloc carves the nodes and buffers out of it |
| `001E3B48` | Credits_Load | 1 |  |
| `001E3CA0` | Credits_Step | 0 |  |
| `001E3DB8` | Credits_SetSpeed | 0 |  |
| `001E3DD0` | Credits_Nop | 2 |  |
| `001E3DD8` | Credits_Setup | 0 |  |
| `001E3EC0` | Credits_Run | 1 |  |
| `001E3FD8` | Credits_AllocNode | 1 |  |
| `001E4030` | Credits_Alloc | 1 |  |
| `001E4080` | Credits_InitTextNode | 3 | Credits_Run calls it for entries of type 0 and 1 (texts): it sets the text callbacks, the text pointer and the rectangle and colour keys |
| `001E40D0` | Credits_InitImageNode | 3 | Credits_Run calls it for entries of type 2 (images): it sets the image callbacks, the rectangle keys, the TIM pointer and the uv corners from the entry |
| `001E41A8` | CreditsCb_UpdateImage | 3 | Credits_InitImageNode stores it as the image node's update callback; it evaluates the keys into the node's corner positions and colours and draws nothing |
| `001E4318` | CreditsCb_UpdateText | 3 | Credits_InitTextNode stores it as the text node's update callback (CreditsCb_DrawText is the draw one); it sets the text position, fills the trail and the colour, and draws nothing |
| `001E4460` | CreditsCb_DrawImage | 3 | stored as the image node's draw callback; it draws the node's TIM as one sprite through Gs_DrawSpriteDirect |
| `001E4518` | CreditsCb_DrawText | 0 |  |
| `001E48E0` | AlignUpB | 3 |  |
| `001E4900` | Credits_EvalAnim | 1 |  |
| `001E4A18` | Credits_EvalRect | 1 |  |
| `001E4BB8` | Credits_InterpRect | 0 |  |
| `001E4C90` | Credits_EvalColor | 1 |  |
| `001E4D18` | Credits_InterpColor | 0 |  |
| `001E4F20` | Ease_Linear | 2 |  |
| `001E4F98` | Ease_OutQuad | 3 | returns t * (2 - t): fast at the start, slow at the end (quadratic ease-out) |
| `001E5020` | Ease_InQuad | 3 | returns t * t: slow at the start (quadratic ease-in) |
| `001E5098` | Ease_OutCubic | 3 | returns t * (t * (t - 3) + 3) = 1 - (1 - t)^3 (cubic ease-out) |
| `001E5128` | Ease_InCubic | 3 | returns t * t * t (cubic ease-in) |
| `001E51A8` | DmaTag_Set | 3 | writes qwc in bits 0-15 and id in bits 28-30 of a DMA tag; Gs_DrawSpriteDirect passes qwc 10 (the GIF tag, four registers and five vertices that follow) and id 7 (end) |
| `001E51D0` | GifTag_Build | 2 |  |
| `001E52A8` | GifTag_SetReg | 1 |  |
| `001E52B8` | Vec4i_Set | 1 |  |
| `001E52D0` | Gs_DrawSpriteDirect | 0 |  |
| `001E54E8` | Gs_UploadTim | 1 |  |
| `001E5B18` | Sjis_DecodeChar | 2 |  |
| `001E5C60` | Sjis_ToWide | 2 |  |
| `001E5D78` | Sjis_Length | 1 |  |
| `001E5E40` | Sjis_IsLead | 1 |  |
| `001E5E80` | SaveSys_GetFileStates | 2 | fills CardFiles with 0, 1 or 2 per file (absent, present, empty) from the current card's files and empty_files bits |
| `001E5F30` | SaveSys_StartScan | 2 | sets request 2, which SaveSys_Update runs as SaveSys_StepScan (reads the game directory); hands out the card's dir and dir_count |
| `001E6040` | SaveSys_GetFreeClusters | 2 | returns save_cards[port].free_clusters (Mc_GetFreeClusters' result), not a slot state |
| `001E6060` | SaveSys_GetCurFreeClusters | 2 | returns save_cards[current port].free_clusters |
| `001E6080` | SaveSys_GetRequest | 1 | returns the current card's request and its status through the argument: 2 scan, 3 format, 5 write, 6 read (what SaveSys_StartScan, StartFormat, StartWriteFile and StartReadFile set), 1 the card poll and 4 unformat (SaveSys_Update's other cases) |
| `001E60C0` | SaveSys_GetCardKind | 0 |  |
| `001E6110` | SaveSys_GetCurCardKind | 2 | the body of SaveSys_GetCardKind for the current port: 1 no card, 2 unformatted, 0 ready (the name read the other way round) |
| `001E6170` | SaveSys_StartReadFile | 2 | sets request 6, which SaveSys_Update runs as SaveSys_StepLoad (Mc_StartReadChecked); returns -2 when the file is not on the card |
| `001E62A0` | SaveSys_StartWriteFile | 2 | sets request 5, which SaveSys_Update runs as SaveSys_StepSave (Mc_StartWriteChecked of SYSTEMDATA or GAMEDATAn); when the file is absent it first checks the free clusters |
| `001E6410` | SaveSys_StartFormat | 0 |  |
| `001E64E0` | SaveSys_StepSave | 2 |  |
| `001E72A0` | SaveSys_StepLoad | 2 |  |
| `001E7880` | SaveSys_StepScan | 1 |  |
| `001E7C10` | SaveSys_StepPollCards | 2 | request 1, what SaveSys_Update runs when idle: refreshes present, formatted and free_clusters of one port and switches to the other port for the next call |
| `001E7DF0` | SaveSys_StepUnformat | 1 |  |
| `001E7FA0` | SaveSys_StepFormat | 2 | the step of request 3 (SaveSys_StartFormat): it starts Mc_StartFormat, cmd 9, which runs Mc_StepFormat (sceMcFormat), and marks the card formatted when that succeeds |
| `001E8290` | SaveSys_GetPort | 1 |  |
| `001E82A0` | SaveSys_SetPort | 1 |  |
| `001E8310` | SaveSys_ClassifyEntry | 2 |  |
| `001E8500` | SaveSys_Update | 2 |  |
| `001E85E0` | SaveSys_Init | 1 |  |
| `001E8710` | MovieFile_Read | 3 |  |
| `001E88C0` | MovieFile_Open | 3 |  |
| `001E8C50` | Movie_EndImageHandler | 3 | Movie_Init installs it with AddDmacHandler(2, ...) (GIF DMA end) as video_dec.hid_endimage, and it counts the decoded-picture ring (vo_buf.count) down once a picture has gone out |
| `001E8CB0` | Movie_VblankHandler | 3 | Movie_Init installs it with AddIntcHandler(2, ...) (INTC vblank start) as video_dec.hid_vblank; it reads the field from GS_CSR, rewrites the fade colour registers and flips the display to the next picture |
| `001E9020` | Movie_BuildFadePacket | 2 | builds a sprite over the rectangle (PRIM 0x44, alpha blended) in the movie_fade colour and records the colour register's address in movie_fade.colour_regs[j][i] so the vblank handler can raise the fade; nothing is uploaded |
| `001E9190` | Movie_BuildClearPacket | 0 |  |
| `001E92C0` | Movie_BuildCopyPacket | 0 |  |
| `001E9420` | Movie_ClearScreen | 1 |  |
| `001E95B0` | Movie_SetupDisplayPackets | 1 |  |
| `001E9AA0` | Movie_InitDisplay | 1 |  |
| `001E9DC0` | MovieCb_TimeStamp | 2 | libmpeg callback 5 (sceMpegCbTimeStamp): fills the decoder's time stamp request from MovieVideo_GetTs |
| `001E9E10` | MovieCb_Background | 2 | libmpeg callback 4 (sceMpegCbBackground): sends the audio ring to the IOP (MovieAudio_Send) |
| `001E9E40` | MovieCb_RestartDma | 2 | libmpeg callback 3 (sceMpegCbRestartDMA): calls MovieVideo_RestartDma; frees the name for callback 1 |
| `001E9E70` | MovieCb_StopDma | 2 | libmpeg callback 2 (sceMpegCbStopDMA in the SDK's order, as the ezmpeg sample registers it): calls MovieVideo_StopDma; frees the name for callback 0 |
| `001E9EA0` | MovieCb_Nodata | 2 | libmpeg callback 1 (sceMpegCbNodata), the ezmpeg sample's mpegNodata: sends audio to the IOP, yields the thread and feeds newly read blocks to the IPU DMA (MovieVideo_AddDma) |
| `001E9EE0` | MovieCb_Error | 2 | libmpeg callback 0 (sceMpegCbError): returns 1 and does nothing else (runs after the old MovieCb_Error became MovieCb_StopDma) |
| `001E9EF0` | Movie_Decode | 2 | decodes pictures until sceMpegIsEnd (or a stop request, state 1), each into the next free VoBuf picture marked ready for the vblank handler, then sceMpegReset: all the pictures of the movie, not one frame |
| `001EA060` | Movie_DecodeMain | 2 | the decode thread's entry: resets the video ring and the VoBuf, runs Movie_Decode, waits for the shown pictures to drain and sets the decoder's state to 3 (the ezmpeg sample's videoDecMain) |
| `001EA0D0` | MovieVideo_Flush | 2 | writes the MPEG sequence end code (00 00 01 B7) into the ring and rounds read_bytes up to a whole block so the IPU gets the tail: the ezmpeg sample's videoDecFlush |
| `001EA2E0` | MovieVideo_GetTs | 2 | finds the time stamp of the stream position the IPU is decoding (D4_MADR minus the FIFO) among the ring's MovieTimeStamps, returns its pts / dts and releases the older ones: viBufGetTs |
| `001EA4D0` | MovieVideo_ModifyTs | 2 | before a new stamp is stored, trims or releases the older stamps whose regions it overlaps: viBufModifyTs; it returns 0 and finds nothing |
| `001EA690` | MovieVideo_CheckTs | 0 |  |
| `001EA750` | MovieVideo_RestartDma | 2 | restarts the IPU DMA from the registers MovieVideo_StopDma saved, rewinding by the bytes still in the IPU FIFO and re-issuing the IPU command: viBufRestartDMA; it is no handler |
| `001EAB10` | MovieVideo_StopDma | 2 | stops the IPU input DMA (ch 4) and the output DMA (ch 3), saves their registers and IPU_BP / IPU_CTRL into the ring's env and clears is_active: the ezmpeg sample's viBufStopDMA |
| `001EAC70` | MovieVideo_AddDma | 2 | drops the blocks the IPU DMA consumed and appends the blocks read since (read_bytes / 2048) to the DMA tag chain, then restarts channel 4: viBufAddDMA |
| `001EAF60` | MovieVideo_GetSpace | 0 |  |
| `001EB060` | MovieVideo_Reset | 2 | resets the ring's counters and DMA state and rebuilds its tag chain (one tag per 0x800 block, then a jump back): viBufReset (runs after the old MovieVideo_Reset became MovieVideo_StopDma) |
| `001EB1A0` | MovieVideo_Create | 0 |  |
| `001EB540` | MovieAudio_Transfer | 0 |  |
| `001EB8B0` | MovieAudio_Send | 0 |  |
| `001EBAB0` | MovieAudio_GetSpace | 0 |  |
| `001EBB70` | MovieAudio_Reset | 3 |  |
| `001EBCC0` | MovieAudio_Create | 1 |  |
| `001EBE10` | MovieCb_AudioStream | 0 |  |
| `001EC070` | MovieCb_VideoStream | 0 |  |
| `001EC3C0` | Movie_IdleThread | 1 |  |
| `001EC3E0` | Movie_Shutdown | 1 |  |
| `001EC5E0` | Movie_Init | 1 |  |
| `001ECAB0` | Movie_ReadLoop | 1 |  |
| `001ED070` | Movie_PlayFile | 2 |  |
| `001ED0C0` | Movie_Start | 2 |  |
| `001ED5D0` | Movie_SetParams | 0 |  |
| `001ED620` | MapSheet_Open | 0 |  |
| `001ED630` | MapSheet_Draw | 0 |  |
| `001ED740` | MapSheet_Update | 0 |  |
| `001ED850` | DemoNotice_Draw | 2 | menu 36's draw handler: draws layout list 14 and text 0x190 (help.txm 400, the demo version's disclaimer) at demo_notice_alpha |
| `001ED9A0` | DemoNotice_Update | 2 | menu 36's update handler, the pair of DemoNotice_Draw: fades text 0x190 (the demo disclaimer) in, holds it 450 frames, fades it out and goes to menu 4 |
| `001EDAD0` | DemoEnd_Draw | 2 | menu 37's draw handler: a black overlay at demo_end_fade_alpha, then layout list 15 and text 0x191 (help.txm 401, which says the game continues in the retail version) |
| `001EDCC0` | DemoEnd_Update | 2 | menu 37's update handler, the pair of DemoEnd_Draw: stops the sound, plays STA_GO.ADX, fades to black, fades text 0x191 in, holds it 450 frames, fades it out, stops the stream and sets the event's exit_demo flag |
