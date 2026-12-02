/* Declarations src/game/core/ owns (or that only it uses so far). */
#ifndef GAME_CORE_H
#define GAME_CORE_H

#include "common.h"
#include "sdk/libipu.h"
#include "sdk/libmpeg.h"
#include "sdk/libgraph.h"
#include "sdk/libcdvd.h"

/* The list words of a pool block (MemPoolBlock.list). A block used as a list head (MdlPool's
   lists) is either an array of elem_size records kept in its own data, grown by Pool_Realloc
   (kind 1), or a ring of other blocks linked through their own list words (kind 2). */
typedef struct {
    u32 kind : 8; /* 0x00 1 array, 2 ring */
    u32 count : 24;
    struct MemPool *pool; /* 0x04 the pool the elements come from */
    struct MemPoolBlock *next; /* 0x08 kind 2 */
    struct MemPoolBlock *prev; /* 0x0C kind 2 */
    s32 unk_10;
    u32 elem_size; /* 0x14 kind 1 */
} PoolList;

/* A block of a MemPool (0x30, Pool_Init's stride). addr is the data a handle (a pointer to the
   block) reaches; dest is where Pool_PlanCompact moves it and Pool_Compact copies it. state: 0 in
   use, 1 freed (Pool_Free), 2 dropped at the next compaction. */
typedef struct MemPoolBlock {
    u8 *addr;
    u8 *dest;
    u32 size;
    struct MemPoolBlock *next;
    s32 unk_10;
    union {
        u8 state : 2;
        s32 word_14;
    };
    PoolList list; /* 0x18 */
} MemPoolBlock;

/* A memory pool (Pool_Init): an array of block_count blocks, then the data area. free_block
   covers the unallocated rest; freed blocks wait on the list for Pool_PlanCompact and
   Pool_Compact, which only run by themselves (Pool_Alloc) when compactable is set. */
/* A memory pool (Pool_Init): an array of block_count blocks, then the data area. free_block
   covers the unallocated rest; freed blocks wait on the list for Pool_PlanCompact and
   Pool_Compact, which only run by themselves (Pool_Alloc) when compactable is set. */
typedef struct MemPool {
    MemPoolBlock *blocks;
    s32 size;
    s32 free;
    s32 block_count;
    s32 free_count;
    s32 dead_count;
    union {
        u8 flags;
        struct {
            u8 compactable : 1;
            u8 planned : 1;
            u8 plan_done : 1;
            u8 unk_18_3 : 1;
            u8 unk_18_4 : 1;
        };
    };
    MemPoolBlock *head;
    MemPoolBlock *tail;
    MemPoolBlock *dead;
    MemPoolBlock *free_block;
} MemPool;

/* The movie's clear colour and fade-out (Movie_SetParams): once the cancel callback fires at
   movie frame start_frame, alpha rises to 127 over frames frames; colour_regs are the packets'
   RGBA register words Movie_VblankHandler rewrites. */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 alpha;
    s32 frames;
    s32 start_frame;
    Qword *colour_regs[5][2];
    u8 pad_34[0x3C];
} MovieFade;

extern MovieFade movie_fade;

/* A picture's time stamps and where its data sits in the video ring (the SDK's ezmpeg sample
   calls it TimeStamp); -1 / 0 while the slot is free. */
typedef struct {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovieTimeStamp;

/* The video stream ring the IPU decodes from (ezmpeg's ViBuf): n blocks of 0x800 bytes at data,
   fed by a DMA tag chain at tag; env is the IPU DMA state MovieVideo_Reset saves, ts the time
   stamps of the pictures in the ring. */
typedef struct {
    u32 data;
    u32 tag;
    s32 n;
    s32 dma_start;
    s32 dma_n;
    s32 read_bytes;
    s32 buff_size;
    sceIpuDmaEnv env;
    s32 sema;
    s32 is_active;
    s64 total_bytes;
    MovieTimeStamp *ts;
    s32 n_ts;
    s32 count_ts;
    s32 wt_ts;
} MovieViBuf;

/* The movie's video decoder (ezmpeg's VideoDec): the libmpeg decoder, its stream ring, the
   decode state (0 idle, 1 decoding, 2 stream ended, 3 stop) and the ids of the end-of-image DMA
   handler and the vblank handler Movie_Init installs. */
typedef struct {
    sceMpeg mpeg;
    MovieViBuf vibuf;
    s32 state;
    s32 unk_AC;
    s32 hid_endimage;
    s32 hid_vblank;
} MovieVideoDec;

/* The movie's audio decoder (ezmpeg's AudioDec): the stream header is gathered into hdr first
   (hdr_count bytes so far, state 0), then the ADPCM data goes to the ring at data (put, count,
   size) and from there to the IOP ring at iop_buf (iop_buf_size bytes, iop_pos the next byte
   sent), from which the SPU2 plays; iop_zero is a 0x800-byte block of silence. */
typedef struct {
    s32 state;
    u8 hdr[0x28];
    s32 hdr_count;
    s32 data;
    s32 put;
    s32 count;
    s32 size;
    s32 total_bytes;
    s32 iop_buf;
    s32 iop_buf_size;
    s32 iop_pos;
    s32 iop_pause_pos;
    s32 total_sent;
    s32 iop_zero;
} MovieAudioDec;

/* The movie's display: the display environment, the frame buffer page of each half of the double
   buffer (fbp[0] / fbp[1], swapped by the vblank handler), the displayed rectangle and the size
   of the decoded picture (Movie_InitDisplay). */
typedef struct {
    sceGsDispEnv disp;
    u32 fbp[2];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 img_w;
    s32 img_h;
} MovieDisplay;

/* The ring the movie file is read into and demultiplexed from (ezmpeg's ReadBuf). */
typedef struct {
    u8 data[0x50000];
    s32 put;
    s32 count;
    s32 size;
} MovieReadBuf;

/* The movie file (ezmpeg's StrFile): on the disc it is streamed (sceCdSt*) into iop_buf from
   fp.lsn, from the host it is read through fd; size is its length in bytes. */
typedef struct {
    s32 is_on_cd;
    s32 size;
    sceCdlFILE fp;
    s32 iop_buf;
    s32 fd;
} MovieStrFile;

/* A decoded picture's DMA packets (ezmpeg's VoTag): status 2 while the vblank handler may show
   it; v0 / v1 the packets that upload the picture's two fields. */
typedef struct {
    s32 status;
    u8 pad_4[0x3C];
    u8 v0[0x1AB00];
    u8 v1[0x1AB00];
} VoTag;

/* The ring of decoded pictures (ezmpeg's VoBuf): size pictures at data, their packets at tag;
   the decoder writes picture write, the end-of-image handler counts them down. */
typedef struct {
    u8 *data;
    VoTag *tag;
    volatile s32 write;
    volatile s32 count;
    s32 size;
} VoBuf;

/* The buffer Movie_Start is given: the buffers below are cut from it, 64-aligned, from cur up to
   end. */
typedef struct {
    u8 *base;
    u8 *cur;
    u8 *end;
    u32 unk_C;
} MovieArena;

/* The buffers Movie_Start cuts from the arena. */
typedef struct {
    s32 idle_stack; /* Movie_IdleThread's stack */
    s32 decode_stack; /* Movie_DecodeWrap's stack */
    s32 mpeg_work; /* sceMpegCreate's work area */
    s32 audio_data; /* the audio decoder's ring */
    s32 video_data; /* the video ring's blocks */
    s32 video_tags; /* their DMA tags */
    s32 images; /* the decoded pictures */
    VoTag *vo_tags; /* their packets */
    s32 timestamps; /* the video ring's time stamps */
    s32 unk_24;
    MovieReadBuf *read_buf; /* the file read ring */
    s32 unk_2C;
} MovieBufs;

/* The player's threads (Movie_IdleThread, Movie_DecodeWrap) and the file it plays. */
typedef struct {
    s32 decode_thread;
    s32 idle_thread;
    s32 unk_08;
    MovieStrFile file;
} MovieStream;

/* Movie_Start's sound volume (0..0x3FFF) and video mode: the output mode sceGsResetGraph is given
   and the display offset sceGsSetDefDispEnv is given. */
typedef struct {
    s32 volume;
    s16 omode;
    s16 dx;
    s16 dy;
    u8 pad_A[6];
} MovieParams;

/* An entry of the archive directory (ArcDir). The file is stored packed_size bytes long at sector
   (2048-byte sectors from the archive start); tag[3] is its compression as a digit ('0' none, '1'
   Lz_DecompressB, '2' Lz_Decompress); size is the unpacked size, buf_size the buffer it needs
   (Arc_LoadFileTo puts the packed data at the end of it and unpacks in place). */
typedef struct ArcEntry {
    s8 tag[4];
    u32 size;
    u32 packed_size;
    u32 buf_size;
    s32 unk_10;
    s32 hash;
    s32 sector;
    s32 unk_1C;
} ArcEntry;

/* The archive directory Arc_Mount reads from the start of the archive (count entries). */
typedef struct ArcDir {
    s32 unk_00;
    s32 size;
    s32 count;
    s32 unk_0C;
    ArcEntry entries[0xC00];
} ArcDir;

/* An open file (Arc_FindByHash, Arc_Mount; sixteen in file_bss_0030A0D0, a free one has size 0).
   start and pos are byte offsets on the disc or in the host archive file. flags bit 0: the
   archive is read through the host file system (fd), else through sceCd; 0x300: the CD mode. */
typedef struct FileHandle {
    s32 start;
    volatile u32 pos;
    s32 hash;
    ArcEntry *entry;
    volatile u16 flags;
    u16 compression;
    s32 fd;
    s32 size;
} FileHandle;

/* Unpacking a loaded archive file in steps (Lz_StreamInit, Lz_StreamStep): total bytes of output,
   pos of them written so far; src walks the packed chunks (a u16 output length and a u16 packed
   length each, LzChunk). */
typedef struct {
    u16 size;
    u16 packed_size;
} LzChunk;

typedef struct {
    ArcEntry *entry;
    u8 *dst;
    LzChunk *src;
    u32 total;
    u32 pos;
} LzStream;

/* A request of the resource queue: one archive file streamed into buf (Res_Open, Res_Read,
   Res_WaitRead, Res_Free through ResIo), then unpacked by lz (Res_StartRead). state and request take the values 0 (free) to 6; the waiting
   request with the lowest priority is read first (Task_Schedule). */
typedef struct ResTask {
    u8 state;
    u8 request;
    u8 pad_02[2];
    s32 size;
    s32 remaining;
    u16 priority;
    u16 unk_0E;
    u8 *buf_start;
    u8 *buf;
    s32 owner;
    FileHandle *file;
    LzStream lz;
    s32 unk_34;
} ResTask;

/* The file operations of the resource queue (Task_InitAll: Res_Open, Res_Read, Res_Free,
   Res_WaitRead). */
typedef struct {
    s32 (*open)(ResTask *task, const char *name);
    s32 (*read)(ResTask *task, s32 size);
    s32 (*close)(ResTask *task);
    s32 (*wait)(ResTask *task);
} ResIo;

/* The resource queue: count requests of stride bytes from tasks (Task_Start), the state of the
   queue (the most urgent request state), and the pollers called once per Task_Init (Task_Register;
   current is the one running, -1 between them). */
typedef struct {
    u8 *tasks;
    s32 stride;
    u32 count;
    s32 state;
    void (**pollers)(s32);
    u32 poller_count;
    s32 poller_current;
    u16 no_schedule : 1;
    u16 unk_1C_1 : 8;
    u16 current_only : 1;
    u16 unk_1C_10 : 6;
} ResQueue;

extern s32 _gp; /* the small data base the linker sets, for a thread's gpReg */
extern u8 _end
        []; /* the end of the program image the linker sets (Iop_Reboot measures the free memory above it) */
extern u32 frame_counter; /* frames run since boot (Game_MainLoop, Loading_Loop) */
extern ResQueue res_queue;
extern ResIo res_io;
extern s32 res_queue_started;
extern ResTask res_tasks[8];

extern void (*res_pollers[8])(s32);

extern u8 load_buf[0x80000];
extern s32 res_poller_count;

s32 Lz_StreamStep(LzStream *c, s32 n);
s32 Lz_StreamInit(LzStream *a, u8 *dst, u8 *src);
s32 Lz_StreamDone(LzStream *p);
s32 Res_LzDone(ResTask *task);
s32 Res_LzStep(ResTask *task, s32 steps);
s32 Res_LzInit(ResTask *task, void *dst, void *src, s32 unused);
s32 Res_WaitRead(ResTask *o);
s32 Res_Free(ResTask *o);
s32 Res_Read(ResTask *o, s32 size);
s32 Res_Open(ResTask *o, const char *name);
void Task_InitAll(void);
void Task_Init(void);
void Task_SetCallback(void (**pollers)(s32), s32 count);
void Task_Start(ResTask *tasks, s32 stride, u32 count, ResIo *io);
ResTask *Task_Find(const char *name, s16 priority, u8 *buf);
void Task_InitWrap(void);
void Task_RunWrap(ResTask *task);
void Task_FlushWrap(ResTask *task, s32 value);
void Task_AddWrap(ResTask *task);
void Task_RemoveWrap(ResTask *task);
s32 Res_GetState(ResTask *task);
ResTask *Res_StartRead(const char *name, s16 priority, void *buf);
void Task_Register(void (*poller)(s32));
s32 Task_RunAll(ResTask *a);
s32 Task_Run(ResTask *a);
void Task_SetPriority(ResTask *task, s32 value);
void Task_Add(ResTask *a);
void Task_Remove(ResTask *a);
s32 Task_GetState(ResTask *p);

/* The data block of a STAM chunk: the payload follows it after header_size bytes rounded up to
   16 (Stam_GetData). next is the offset of a second block (GEOM, HITG); count the payload's
   record count (Map_FindChunk), an id in some chunks. */
typedef struct {
    s32 next;
    s32 size;
    s32 count;
    s32 header_size;
} StamBlock;

/* A chunk of a STAM file: a four-character tag, size the step to the next sibling, child_offset
   the offset of the first of child_count children; leaf chunks carry a data block. */
typedef struct {
    s32 tag;
    s32 size;
    u32 flags : 8;
    u32 child_offset : 24;
    u16 unk_0C;
    u16 child_count;
    StamBlock block;
} StamChunk;

static inline u8 *Stam_GetData(StamBlock *b) {
    return (u8 *)((s32)(b + 1) + ((b->header_size + 15) & ~15));
}

static inline u8 *Stam_GetChunkData(StamChunk *c) {
    StamBlock *b = &c->block;

    return Stam_GetData(b);
}

/* The SDK's struct ThreadParam (eekernel.h). */
typedef struct {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

/* The game's settings (game_settings, Game_Init sets them): the screen ratio and field of view
 * the projections are built from, the camera, and switches the drawers and the collision tests
 * read. Several are only ever set by Game_Init: what is left of a debug menu. */
typedef struct {
    s8 screen_ratio; /* 0x00 Option_GetScreenRatio, each frame; 1 and 2 change the projections */
    s8 camera_mode; /* 0x01 0: the fixed camera of game_main's tables, 1: Camera_Update */
    s16 draw_map; /* 0x02 the map areas are drawn only while set */
    s16 unk_4;
    s16 only_triangle; /* 0x06 -1, or the one triangle the collision tests try */
    s16 only_strip; /* 0x08 -1, or the one strip the collision tests and mesh drawers use */
    s16 tex_lod_k; /* 0x0A -1, or the TEX1 K Tex_Upload gives mipmapped textures */
    s32 unk_C; /* 0x0C to 0x18 cleared before the map is drawn */
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 packet_used_qw; /* 0x1C GsPkt_GetUsedQw at the top of each frame */
    struct ScreenFxEcho *echo[2]; /* 0x20 ScreenFx_GetParamsD / C */
    struct ScreenFxBlur *blur[2]; /* 0x28 ScreenFx_GetParamsB / A */
    f32 fov; /* 0x30 degrees */
    f32 unk_34; /* set with the second projection, by screen ratio */
    f32 fog_blend; /* 0x38 how far an actor's fog moves toward its area's each frame */
    u8 pad_3C[4];
    u8 unk_40_0 : 1; /* 0x40 */
    u8 unk_40_1 : 1;
    u8 drawing_effects : 1; /* Sfx_DrawAll sets it while it draws */
    u8 unk_40_3 : 1;
    u8 unk_40_4 : 1;
    u8 unk_40_5 : 1;
    u8 unk_40_6 : 1;
    u8 unk_40_7 : 1;
    u8 unk_41_0 : 1; /* 0x41 */
    u8 unk_41_1 : 1;
    u8 unk_41_2 : 1;
    u8 unk_41_3 : 1;
    u8 unk_41_4 : 1;
    u8 unk_41_5 : 1;
    u8 use_override_material : 1;
    u8 debug_lines : 1; /* colliders and attack rays are drawn as lines */
    u8 unk_42_0 : 1; /* 0x42 */
    u8 unk_42_1 : 1;
    u8 unk_42_2 : 1;
    u8 unk_42_3 : 1;
    u8 unk_42_4 : 1;
    u8 unk_42_5 : 1;
    u8 unk_42_6 : 1;
    u8 unk_42_7 : 1;
    u8 unk_43_0 : 1; /* 0x43 */
    u8 unk_43_1 : 1;
    u8 unk_43_2 : 1;
    u8 unk_43_3 : 1;
    u8 unk_43_4 : 1;
    u8 unk_43_5 : 1;
    u8 unk_43_6 : 1;
    u8 unk_43_7 : 1;
    u8 unk_44_0 : 1; /* 0x44 skips the overweight penalty and the worst-status checks */
    u8 unk_44_1 : 1;
    u8 unk_44_2 : 1;
    u8 loading
            : 3; /* the streamer reading this frame: 1 map, 2 enemies, 3 item objects, 4 images */
    u8 unk_44_6 : 1;
    u8 unk_44_7 : 1;
    u8 pad_45[0xB];
} GameSettings;

/* The memory regions Mem_Init sizes and Mem_LayoutRegions lays out back to back from mem_heap:
   0 the resident pool (game_main_bss_00222700), 1 the map sound bank stream, 2
   Gfx_UploadVu1Program's buffer, 3 the game pool (game_main_bss_00222AF0), 4 Sfx_InitSystem's
   file, 5 the effect pool, 6 the menu pool (sound_bank_load_bss_00222B20). */
typedef struct {
    u8 *base[8];
    s32 size[8];
    u8 pad_40[0x30];
} MemRegions;

/* Timer_GetTicks spans of the main loop's last frame. */
typedef struct {
    s32 frame; /* the whole frame, through the buffer flip */
    s32 work; /* the frame up to SaveSys_Update */
    s32 map; /* the map areas' update */
    s32 actors; /* Actors_UpdateAll */
    s32 items; /* the item objects' update */
    s32 sfx; /* Sfx_UpdateAll */
    s32 render; /* Frame_RenderGame */
} FrameTimes;

/* The DISPLAY and DISPFB values of both halves of the double buffer, as Gfx_InitDisplay set them. */
typedef struct {
    u64 display[2];
    u64 dispfb[2];
} DispRegs;

/* Below: generated by tools/headers.py from the units' own declarations. */

extern Mtx view_matrix;
extern Mtx game_main_bss_002229D0;
extern GameSettings game_settings;

void Cd_Init(s32, s32);
void Dma_SprClear(void *dst, u32 size);
void Dma_SprCopy(void *dst, const void *src, u32 qwc);
void Dma_SprInit(void);
s32 Frame_IncCounter(void);
s32 Game_IsHudShown(void);
void Game_RequestExit(int out);
void Game_RequestMode12A(void);
void Game_RequestMode12B(void);
s32 Game_SetBusy(s32);
s32 Game_TryRequestEvent(s32);

struct MenuEvent;

void MapSheet_Draw(struct MenuEvent *ev);
void MapSheet_Open(s32 arg0);
void PlayTime_Pause(void);
void PlayTime_Resume(void);
s32 PlayTime_Tick(void);
s32 Timer_GetTicks(void);

extern volatile s32 timer_ticks_sbss_00202020; /* timer 0 interrupts since the last Timer_Update */
extern s32 timer_init_sbss_0020201C;
extern s32 timer_init_sbss_00202024;

void Timer_Update(void);
void func_00100000(void);
/* Declared here by their owner, for the units that call them (the definition's spelling). */
void Dma_ClearBuffer(void);
s32 File_GetSize(FileHandle *f);
void File_GetEntry(FileHandle *f, ArcEntry **out);
s32 File_Read(FileHandle *f, void *buf, u32 n, s32 mode);
s32 File_WaitRead(FileHandle *f, s32 wait);
void File_Close(FileHandle *f);
FileHandle *Arc_FindByHash(s32 hash);
void Arc_LoadFile(s32 hash, MemPool *pool, void *handle_out, u32 *size_out);
void Arc_LoadFileTo(s32 hash, void *dst, s32 size);
u16 GameFlag_GetHalf(s32 a, u8 b);
void GameFlag_GetWordWrap(u8 a, u8 b, u16 unused2);
void GameFlag_SetBit(u8 a, u8 b);
s32 GameFlag_TestBit(u8 a, u8 b);
u64 Game_GetFlag54b6(void);
void Game_InitSaveIcon(void);
s32 Lz_DecompressB(u8 *out, u8 *hdr, s32 compressedSize, u32 size);
s32 Lz_Decompress(u8 *dst0, u8 *in, s32 a2, u32 size);
void MapSheet_Update(struct MenuEvent *a);
void Mem_LayoutRegions(s32 *unused0);

extern MemRegions mem_regions;
extern void *
        mem_heap; /* the game heap Mem_Init allocates; Mem_LayoutRegions lays the regions out from it */

s32 MovieFile_Read(MovieStrFile *f, void *buf, s32 size, u32 lsn);
void Movie_SetParams(s8 arg0, s8 arg1, s8 arg2, s32 arg3);
s32 Movie_Start(const char *path, s32 buf, s32 size, s32 (*cancel)(void), s32 volume, s16 omode,
        s16 dx, s16 dy);
void Arc_Mount(s8 *path, s32 mode, s32 arg2);
void Iop_LoadModulesFromArc(s32 hash);
void Iop_Reboot(void);
void Game_RequestTitle(void);
void PlayTime_Reset(void);
s32 Rand_Next(void);
void PlayTime_CopyClock(sceCdCLOCK *out);
void PlayTime_Load(sceCdCLOCK *t);
void Pool_ListAppend(MemPoolBlock *list, void *elem);
void Pool_ListRemove(MemPoolBlock *list, void *elem);
s32 Pool_Compact(MemPool *p);
void Pool_InitList(MemPool *pool, MemPoolBlock *list);
u32 Rand_Range(s32 arg0);
void Timer_Init(void);

extern MemPool game_main_bss_00222AF0;

/* Functions the game's units call across files. */
void Pool_PlanCompact(MemPool *o, u32 limit);
u32 Pool_GetBlockUsable(MemPool *pool);
/* A handle is the block Pool_Alloc returns; its owner holds it as T ** (the block's first member
   is the data pointer, which Pool_Compact and Pool_Realloc keep current). */
void *Pool_Alloc(MemPool *pool, s32 size);
void Pool_Free(MemPool *pool, void *handle);

/* A slot of the image loader: the image file it streamed into the pool. */
typedef struct {
    MemPoolBlock *image;
    s32 unk_04;
    u8 ready : 1; /* the whole file is in image */
    u8 loading : 1; /* requested, not finished */
    u8 used : 1; /* the UI made its texture from the image */
    u8 freed : 1; /* a previous image was freed by the request */
    u8 unk_08_4 : 4;
} ImageSlot;

/* The image loader's job per slot: the file it streams, 0x80000 bytes per step. */
typedef struct {
    s32 done;
    ResTask *task;
    s32 size;
    s32 loaded;
    MemPoolBlock *block;
    s32 unk_14;
    s32 requested;
    char name[0x100];
} ImageLoadJob;

void ImageLoader_Init(void);
void ImageLoader_SetPool(MemPool *pool);
ImageSlot *ImageLoader_Request(const char *name, s32 idx);
s32 Pool_Realloc(MemPool *pool, void *handle, u32 size);
void Pool_Init(MemPool *pool, void *area, s32 size, u32 block_count);
s32 Game_GetBusy(void);
u32 File_HashName(const char *s);
StamChunk *Stam_FindChunk(StamChunk *n, s32 tag);
s32 File_GetBufSize(FileHandle *f);

extern struct MdlPool game_mdl_pool;
/* game_main.c's objects that other units read, or that it uses above their definitions. */
extern s32 mem_heap_size;
extern s32 game_main_sdata_00201C10;
extern f32 game_main_sdata_00201C14;
extern f32 game_main_sdata_00201C18;
extern f32 game_main_sdata_00201C1C;
extern u32 game_main_sdata_00201C20;
extern u32 game_main_sdata_00201C24;
extern s32 game_request_sdata_00201C28;
extern f32 game_main_sdata_00201C2C;
extern s32 game_main_sdata_00201C30;
extern s32 game_main_sdata_00201C34;
extern f32 game_main_sbss_00201E90;
extern s32 player_sbss_00201EB0;
extern s32 mem_free_size;
/* The fixed camera: its eye; Camera_UpdateView's fog record; the forward and up vectors
   sceVu0CameraMatrix is given (BD0/BE0 Camera_UpdateView's, BF0/C00 those of the three
   loops' copies of the same code). The vector pairs are the templates of local initialisers
   (each is copied whole into a local before use), declared as objects because the unit's .data
   order puts them after the named objects. */
extern Vec game_main_data_001F1BB0;
extern f32 game_main_data_001F1BC0[4];
extern Rec10C game_main_data_001F1BD0;
extern Rec10C game_main_data_001F1BE0;
extern Rec10C game_main_data_001F1BF0;
extern Rec10C game_main_data_001F1C00;
extern s32 cd_sbss_00201F84;
extern struct FileHandle *file_sbss_00201F80;
extern s32 file_sbss_00201F88;
extern s32 file_sbss_00201F8C;
extern s32 file_sdata_00201C7C;
extern s32 frame_inc_sdata_00201C80;
extern u8 lz_decompress_b_sbss_00202028;
extern u32 lz_decompress_b_sbss_0020202C;
extern f32 map_sheet_sbss_00202404;
extern s32 map_sheet_sdata_00201E78;
extern u8 mdl_create_instance_bss_00486900[];
extern u8 mdl_create_instance_bss_00486940[];
extern s32 movie_sbss_002023EC;
extern s32 movie_sbss_002023F0;
extern s32 movie_sbss_002023F4;
extern s32 movie_sbss_002023F8;
extern s32 movie_sbss_002023FC;
extern s32 movie_sbss_00202400;
extern s32 movie_sdata_00201E70;
extern int play_time_paused;
extern s32 random_next_sdata_00201C84;
extern s32 random_next_sdata_00201C88;
extern s32 timer_init_sdata_00201CC0[2];
#endif
