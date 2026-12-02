#include "types.h"
#include "sdk/string.h"
#include "game/effect.h"

void LightTex_InitPacket(LightTex *tex) {
    memset(tex, 0, sizeof(LightTex));
    tex->unk_0 = 0;
    tex->id = 0;
    tex->dma_tag[0] = 0x6000004B;
    tex->dma_tag[3] = 0x5100004B;
    tex->upload_tag.lo = 5;
    tex->upload_tag.hi = 0x10000000;
    tex->upload_tag.regs = 0xE;
    tex->texflush.reg = 0x3F;
    tex->bitbltbuf.reg = 0x50;
    tex->trxpos.reg = 0x51;
    tex->trxreg.reg = 0x52;
    tex->trxdir.reg = 0x53;
    tex->image_tag.lo = 0x40;
    tex->image_tag.hi = 0x08000000;
    tex->image_tag.regs = 0;
    tex->bind_tag.lo = 0x8003;
    tex->bind_tag.hi = 0x10000000;
    tex->bind_tag.regs = 0xE;
    tex->bind_texflush.reg = 0x3F;
    tex->tex0.reg = 7;
    tex->tex1.reg = 0x15;
    memset(tex->texels, 0xFF, sizeof(tex->texels));
    tex->texflush.data = -1;
    tex->bitbltbuf.data = 0;
    tex->trxpos.data = 0;
    tex->trxreg.data = 0x0000001000000010ULL;
    tex->trxdir.data = 0;
    tex->tex0.data = 0;
    tex->tex1.data = 0x60;
    tex->bind_texflush.data = -1;
}
