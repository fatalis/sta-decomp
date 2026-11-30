/* One 0x60-byte text colour entry.
 * cf. KFIV's Message_GetColor (kfiv-decomp src/game/ui/message.c). */

typedef struct { char data[0x60]; } TextColour;
extern TextColour gTextColourBss_0030D9A0[];

TextColour *TextColour_Get_1_0015D580(int colour)
{
    return &gTextColourBss_0030D9A0[colour];
}
