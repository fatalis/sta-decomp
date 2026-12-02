/* Declarations src/game/ee/ owns (or that only it uses so far). */
#ifndef GAME_EE_H
#define GAME_EE_H

#include "common.h"
#include "sdk/libmc.h"

/* The memory-card driver state. Mc_Start* fill the request fields and set cmd,
 * Mc_Step* advance step. */
typedef union {
    u32 w;
    u8 b[4];
} ColorWord;

typedef struct {
    s32 type[2][4]; /* 0x00 [port][slot] */
    s32 free[2][4]; /* 0x20 */
    s32 format[2][4]; /* 0x40 */
    s32 res[2][4]; /* 0x60 */
    s32 port; /* 0x80 */
    s32 slot; /* 0x84 */
    s32 cmd; /* 0x88 */
    s32 step; /* 0x8C */
    s32 status; /* 0x90 */
    s32 result; /* 0x94 */
    s32 err; /* 0x98 */
    s32 retry; /* 0x9C */
    char *name; /* 0xA0 path or file name */
    char *path2; /* 0xA4 sceMcChdir's current-directory buffer, the host file a copy reads */
    u32 size; /* 0xA8 the byte count, or sceMcGetDir's mode */
    s32 count; /* 0xAC sceMcGetDir's maxent, the copy's byte count (0: the whole file) */
    sceMcTblGetDir *dir_table; /* 0xB0 */
    u8 *buf; /* 0xB4 where a read goes */
    u8 *data; /* 0xB8 what a write sends */
} McState;

/* Codes lo..hi map to glyphs base + (code - lo). */
typedef struct {
    u16 lo, hi, base;
} GsFontRange;

typedef struct {
    f32 u0, v0, u1, v1;
    s16 bearing, width, advance, tag;
} GsGlyph;

/* A font file: header, code ranges, glyph table (offsets from the header). */
typedef struct {
    s32 format; /* 0x200: glyphs name a texture (GsText_EmitGlyph) */
    u8 pad04[4];
    u16 height;
    u8 pad0A[6];
    u16 range_count;
    s32 ranges;
    s32 glyphs;
} GsFont;

/* The GS TEX0_1 / TEX1_1 values for one glyph texture (GsText_EmitQuad, GsText_SetQword). */
typedef struct {
    u64 tex0;
    u64 tex1;
} GsTexRegs;

/* GsText_EmitGlyph constructs one packet per glyph. Each vertex occupies two
 * 16-byte vectors: the position, then the texture coordinates and the packed
 * color. GsText_SetVertex needs the two float arrays: ee-gcc keeps a constant
 * array index in the variable part of the address, so each store gets its own
 * address sum, which combine and reload then leave apart. */
typedef struct {
    f32 pos[4];
    union {
        f32 f[2];
        u32 w[2]; /* GsText_EmitTag copies them into the packet as words */
    } uv;
    ColorWord color; /* 0xAARRGGBB, GsTextStyle.attr.color */
    u8 pad1C[4];
} __attribute__((aligned(8))) GsTextVertex;
typedef struct {
    GsTextVertex vertices[4];
    s32 tag;
    s32 clip;
    s32 pad88[2];
} GsTextPacket;
/* *gs_text_00201E5C, the text renderer's packet state (src/game/ee/gs_text_*.c,
 * 0x138 bytes from GsText_Init). Units that reach the font or packet through
 * their own pointee types keep their own view. */
/* *gs_text_00201E5C, the text renderer's packet state (src/game/ee/gs_text_*.c). */
typedef struct {
    union {
        u64 flags;
        struct {
            s32 depth; /* GsText_Begin / GsText_End nesting */
            u16 count; /* glyphs in the packet */
            u16 bits;
        } h;
        struct {
            u64 : 48;
            u64 auto_flush : 1;
            u64 b49 : 1;
            u64 b50 : 1;
            u64 half_y : 1;
            u64 : 12;
        } f;
    } u;
    s32 packet_base;
    union {
        s32 *w;
        Qword *q;
    } cursor;
    u32 packet_bytes;
    u32 capacity;
    u32 queue_base;
    GsTextPacket *queue_cursor;
    u32 queue_bytes;
    s32 queued;
    GsFont *font;
    u16 tag;
    u8 pad2E[2];
    GsTexRegs tex[16];
    u16 wide_len;
    u16 *wide_buf;
} GsTextState;
extern s32 gs_text_alloc_sdata_00201E58;
extern GsTextState *gs_text_00201E5C;
/* The attributes the text escapes set (GsText_ParseEscape; the escape character is '#'):
 * #C colour, #c default colour, #B/#b bold, #I/#i italic, #R/#r ruby (small text above the
 * line that does not advance the pen). */
typedef struct {
    u32 color; /* 0xAARRGGBB */
    s32 bold;
    s32 italic;
    s32 ruby;
} GsTextAttr;
/* *gs_text_style_00201E60, the text renderer's pen and style (0x90 bytes from GsText_Init). */
typedef struct {
    f32 line_x; /* where a new line starts */
    u8 pad04[0xC];
    Vec pos;
    Vec ruby_pos; /* above the last glyph drawn outside ruby */
    f32 scale_x;
    f32 scale_y;
    u8 pad38[8];
    f32 ruby_scale_x; /* relative to scale */
    f32 ruby_scale_y;
    u32 default_color; /* what %c restores */
    GsTextAttr attr;
    s32 align; /* 1 right, 2 centre, 4 centre vertically */
    f32 italic_slant;
    f32 line_spacing;
    u8 pad68[8];
    f32 clip_left;
    f32 clip_top;
    f32 clip_right;
    f32 clip_bottom;
    u16 escape_char;
    u8 pad82[0xE];
} GsTextStyle;
extern GsTextStyle *gs_text_style_00201E60;
void *GsText_Alloc(s32 size, s32 align);
void GsText_Init(s32 arg0, u8 auto_flush, u16 wide_len);
void GsText_ResetState(void);
void GsText_SetFont(GsFont *font);
void GsText_SetQword(s32, s64, s64);
void GsText_SetVram(s32 arg0, u32 arg1);
s32 GsText_GetVramOffset(s32);
s32 GsText_PackColor(s32, s32);
void GsText_SetFlag(s32);
void GsText_SetRange(s32 arg0, s32 arg1);
s32 GsText_GetCount(void);
int GsText_GlyphSize(u16 x);
s32 GsText_Begin(void);
s32 GsText_End(void);
void GsText_FlushPacket(void);
void GsText_Kick(void);
void GsText_WaitDma(void);
s32 GsText_DrawString(f32 *pos, u16 *text);
void GsText_Printf(const char *fmt, ...);
void GsText_PrintfAt(f32 *pos, const char *fmt, ...);
void GsText_Print(u8 *sjis);
void GsText_PrintAt(f32 *pos, u8 *sjis);
s32 GsText_Measure(u16 *text, f32 *width, f32 *height, s32 single_line);
GsGlyph *GsText_FindGlyph(u16 code);
s32 GsText_EmitGlyph(GsGlyph *glyph);
s32 GsText_EmitQuad(GsTextPacket *packet);
void GsText_EmitTag(GsTextVertex *v);
void GsText_SetVertex(GsTextPacket *packet, s32 index, f32 x, f32 y, f32 u, f32 v);
u16 *GsText_ParseEscape(u16 *p, GsTextAttr *attr);
u16 *GsText_ParseHex(u16 *p, u32 *out);
GsTextAttr GsText_GetAttr(void);
void GsText_SetAttr(GsTextAttr *attr);
void GsText_SetColor(u32 color);
void GsText_SetBold(s32 on);
void GsText_SetItalic(s32 on);
void GsText_SetRuby(s32 on);
void GsText_SetEscapeChar(s16 c);
void GsText_SetAlign(s32 align);
void GsText_SetLineSpacing(f32 spacing);
void GsText_SetItalicSlant(f32 slant);
void GsText_SetPos(f32 *pos);
void GsText_GetPos(f32 *pos);
void GsText_SetScale(Vec2 *scale);
void GsText_SetScaleUniform(f32 height);
void GsText_SetRubyScale(Vec2 *scale);
void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom);
/* The credits file: this header, entry_count entries from 0x20, then the keys, texts, fonts
 * and font textures the entries and the resource table point to. */
typedef struct {
    u8 pad_0[4];
    u32 length; /* the time the credits end at */
    u16 entry_count; /* Credits_GetWorkSize: one CreditsNode each */
    u8 unk_A;
    u8 unk_B; /* Credits_Load: 0-3 picks CreditsState.step */
    u32 res_offset; /* a table of three font texture offsets, a word, three font offsets */
    u8 pad_10[0x10];
} CreditsFile;
/* One animation key of an entry. From `time` the entry moves towards the next key's value,
 * eased by credits_ease_funcs[ease]. The rectangle keys and the colour keys hold their value
 * in different places. */
typedef struct {
    u32 time;
    u32 unk_4;
    u8 unk_8; /* 1: the entry is not drawn until the next key */
    u8 ease;
    u8 pad_A[6];
    union {
        Vec rect; /* x, y, width, height */
        struct {
            u8 pad_10[0xC];
            Color color;
        } c;
    } value;
} CreditsKey;
/* One entry of the credits file: a text (type 0 or 1) or an image (type 2). */
typedef struct {
    u16 key_count[2]; /* the rectangle keys, the colour keys */
    u8 type;
    u8 align; /* low nibble: 0 centre, 1 left, 2 right; high nibble: 0 centre vertically */
    u8 pad_6[2];
    u8 *keys[2]; /* the rectangle and the colour keys, relative to the entry */
    s32 data_offset; /* the text or the image, from the entry */
    u32 start; /* the time the entry appears at */
    u8 pad_18[8];
    union {
        struct {
            u16 x, y, width, height; /* thousandths */
        } image_uv;
        struct {
            u32 font;
            u8 pad_24[4];
            f32 line_spacing;
            s8 key_pos; /* nonzero: the position comes from the keys, else it follows the pen */
        } text;
    } u;
    u8 pad_30[0x10];
} CreditsEntry;
typedef struct {
    f32 x, y;
} CreditsPoint;
/* A CreditsPoint copied as 8 bytes: the text nodes' position copies are unaligned (ldl/sdl). */
typedef struct {
    u8 b[8];
} CreditsPointBytes;
/* A text position: copied as doublewords (ld/sd). */
typedef struct {
    f32 x, y;
    s32 end[0];
} __attribute__((aligned(8))) CreditsPen;
/* One corner Credits_EvalAnim writes (four per entry). */
typedef struct {
    CreditsPoint pos;
    f32 z, w;
    u32 color; /* 0xAARRGGBB */
    u8 pad_14[8];
} CreditsVertex;
typedef struct CreditsNode {
    struct CreditsNode *next;
    CreditsEntry *entry;
    void (*update)(struct CreditsNode *);
    void (*draw)(struct CreditsNode *);
    u8 *rect_keys;
    u8 *color_keys;
    union {
        u16 *text;
        u8 *tim;
    } data;
    s32 hidden;
    union {
        struct {
            CreditsPoint position[4];
            u8 color[4][4];
            CreditsPoint uv[4];
        } image;
        struct {
            union {
                CreditsPoint pt;
                CreditsPointBytes bytes;
            } pos;
            u8 pad_28[8];
            u8 color[4];
            u8 flags; /* 1: trail filled */
            u8 pad_35[0xB];
            CreditsPointBytes trail[8]; /* the positions of the last frames, newest first */
        } text;
    } u;
} CreditsNode;
/* credits_load_bss_004BC2F0, the credits player. */
typedef struct {
    f32 time;
    f32 step; /* added to time by each Credits_Step */
    CreditsFile *file;
    CreditsEntry *entries;
    s32 unk_10;
    s32 heap; /* Credits_Alloc's cursor in the work area */
    CreditsNode *nodes;
    GsFont *fonts[3];
    void *tims[3]; /* the font textures */
    u8 pad_34[4];
    u64 tex0[3];
    u64 tex1[3];
    u8 pad_68[8];
    CreditsPen pen; /* where the last text ended */
    u32 speed; /* Credits_SetSpeed (0-8): the trail drawn behind the texts */
    u8 pad_7C[4];
} CreditsState;
extern CreditsState credits_load_bss_004BC2F0;
extern u16 credits_cb_draw_text_sdata_00201E68[];
typedef f32 (*CreditsEaseFunc)(CreditsKey *key, u32 time);
extern CreditsEaseFunc credits_ease_funcs[6];
typedef struct {
    s32 x0, y0, x1, y1;
} Rect;
void Gs_DrawSpriteDirect(Rect *, u32 *, CreditsNode *);
void *Credits_Alloc(s32 size, s32 align);
void Credits_BindCallbacks(CreditsNode *);
void Credits_ParseHeader(CreditsNode *);
s32 Credits_EvalAnim(u32 time, CreditsEntry *entry, CreditsVertex *v);
void Credits_EvalColor(u32 time, CreditsKey *key, CreditsVertex *v);
Color Credits_InterpColor(u32 time, CreditsKey *key);
Vec Credits_InterpRect(u32 time, CreditsKey *key);
void Credits_Nop(void);
/* Below: generated by tools/headers.py from the units' own declarations. */

extern s32 AlignUpB(s32, s32);
s32 AlignUp(s32 arg0, u32 arg1);
void CreditsCb_DrawImage(CreditsNode *);
void CreditsCb_DrawRect(CreditsNode *);
void CreditsCb_DrawSprites(CreditsNode *);
void CreditsCb_DrawText(CreditsNode *);
s32 Credits_Run(void);
void Credits_SetSpeed(u32);
void Credits_Setup(void);
s32 Credits_Step(void);
void Gs_UploadTim(void *, u64 *, u64 *);
s32 HexDigit(u16 c);
s32 Mc_GetCardStatus(s32, s32);
s32 Mc_GetFreeClusters(s32, s32);
s32 Mc_GetInfoStatus(s32 n);
s32 Mc_GetResult(void);
s32 Mc_GetState(void);
s32 Mc_Init();
void Mc_SetErrorStatus(s32);
s32 Mc_StartReadChecked(u32 a, u32 b, s32 c, s32 d, s32 e);
s32 Mc_StepChdir(void);
s32 Mc_StepCheck(void);
s32 Mc_StepCopyFile(void);
s32 Mc_StepFindFile(void);
s32 Mc_StepFormat(void);
s32 Mc_StepGetDir(void);
s32 Mc_StepGetInfo(s32 a0, s32 a1, s32 *type, s32 *free, s32 *format, u32 st);
s32 Mc_StepMkdir(void);
s32 Mc_StepReadChecked(void);
s32 Mc_StepRead(void);
s32 Mc_StepWrite(void);
s32 Mc_Update(void);
u8 *Sjis_DecodeChar(u16 *c, u8 *s);
void Vu0_CopyQword(void *, void *);
void Vu0_LoadMatrixVf1(Mtx *);
void Vu0_ProjectToScreen(void *, Vec *);
/* Declared here by their owner, for the units that call them (the definition's spelling). */
CreditsNode *Credits_AllocNode(CreditsEntry *a);
void Credits_EvalRect(u32 time, CreditsKey *key, CreditsVertex *v, u8 align);
s32 Credits_GetWorkSize(s32 arg0);
s32 Credits_Load(s32 data_in, s32 size);
f32 Ease_InOut(CreditsKey *key, u32 time);
f32 Ease_In(CreditsKey *key, u32 time);
f32 Ease_Linear(CreditsKey *key, u32 time);
f32 Ease_Out(CreditsKey *key, u32 time);
f32 Ease_Smooth(CreditsKey *key, u32 time);
extern const u16 sjis_table81_001FE998[31][0xBD];
extern u16 sjis_table_e0_001F3AE0[11][0xBD];
u32 *GifTag_Build(void *p, s32 nloop, s32 eop, s32 prim, s32 flg, s32 nreg, u64 regs);
u32 *GifTag_SetAd(u64 *p, u16 a, s32 b);
u64 *GifTag_SetReg(u64 *p, u64 addr, u64 data);
s32 Mc_StartChdir(u32 a, u32 b, char *c);
s32 Mc_StartCheck(u32 a, u32 b);
s32 Mc_StartFormat(u32 a, u32 b);
s32 Mc_StartRead(u32 a, u32 b, const void *c, s32 d, s32 e, const void *f);
s32 Mc_StartWriteChecked(s32 a_in, s32 b_in, char *c_in, s32 d, u32 e_in);
s32 Mc_StartWrite(s32 a_in, s32 b_in, char *c_in, void *d_in, u32 e_in);
s32 Sjis_ToWide(u16 *d, s32 n, const u8 *s, s32 len);
u32 *Vec4i_Set(void *p_in, u32 a, u32 b, u32 c, u32 d);
extern f32 credits_cb_draw_text_sdata_00201B90;
extern volatile f32 credits_load_sdata_00201B88;
extern volatile f32 credits_load_sdata_00201B8C;
extern const f32 gs_text_emit_glyph_sdata_00201B84;
extern const f32 gs_text_reset_state_sdata_00201B80;
s32 Mc_StepWriteChecked(void);
#endif
