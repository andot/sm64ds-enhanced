// The Chinese (iQue / 神游) edition: the text of the Chinese cartridge (ASMC)
// on the European game.
//
// The Chinese font is the same 1bpp format as the Korean one: 32 bytes a code,
// codes below 0x64 use one 8x16 glyph (left half), 0x64 and up use two halves
// (a 16x16 character). The difference: 1431 codes instead of 866, full-width
// CJK (16 px) instead of Hangul (12 px), and no custom object-message-id table
// (the Chinese bank keeps the European message count of 711).
//
// chinese.bin (built by the builder's Chinese.cs):
//   0x00  "SM64DS-CHINESE\0\0\0"
//   0x10  u32 version (1), u32 total size
//   0x20  the font: 1431 codes x 32 bytes
//         then the glyph widths (256), the big font's widths (256),
//         the codes the big font has (42 u16, drawn from slot 0x90 up),
//         the digits' glyphs (10 u16), the button icons (8 bytes)
//
// With that file in the asset root this file switches the game to Chinese.
// The core rendering functions (AddChar, measure, line, numbers, icons, choice
// marks) are dispatched from korean.cpp's __wrap_ wrappers when game3ds_chinese
// is set. The screen functions (pause, question, course name, etc.) are NOT
// reimplemented: the European ones run, calling the wrapped core functions.
// Hardcoded symbols (stars, arrows) on those screens may show wrong glyphs
// until the Chinese digit/icon codes are refined after hardware testing.
//
// GAME3DS_CHINESE=0 (env.txt) keeps a Chinese .cia's game in its European text.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

namespace {

constexpr int kCodes = 1431;          // the Chinese font's character codes
constexpr int kFontBytes = kCodes * 32;
constexpr int kBigFontCodes = 42;     // the CJK the big font has (0x90.. in it)

struct ChineseData {
    u8 font[kFontBytes];       // 0x0208F360
    u8 width[256];             // 0x0209A640, by code (< 0x64)
    u8 big_width[256];         // 0x0209A740, by big-font index
    u16 big_codes[kBigFontCodes];  // 0x0209A464
    u16 digits[10];            // digit glyph codes
    u8 icons[8];               // button icon glyph codes
    u8 logo_pal[556];          // the title logo's palette (overlay 7's PALT)
    u8 logo_chr[33392];        // the title logo's character tiles (its CHAR)
};

ChineseData *g_zh;

}  // namespace

extern "C" {

// The title screen's logo sits in ov007's embedded data; the port's overlay
// dispatch fills it with the European logo. The Chinese and Korean editions
// carry their own logo blocks in chinese.bin / korean.bin, so overwrite the
// European ones here at boot, before the title scene uploads them to VRAM.
extern u8 data_ov007_020d9568[556];
extern u8 data_ov007_020ea6ec[15984];
extern u8 data_ov007_020ee55c[2758];
extern u8 data_ov007_020ef022[3830];
extern u8 data_ov007_020eff18[232];
extern u8 data_ov007_020f0000[526];
extern u8 data_ov007_020f020e[3570];
extern u8 data_ov007_020f1000[504];
extern u8 data_ov007_020f11f8[5988];

void zh_copy_title_logo(const u8 *pal, const u8 *chr)
{
    memcpy(data_ov007_020d9568, pal, 556);
    u8 *dst[8] = { data_ov007_020ea6ec, data_ov007_020ee55c, data_ov007_020ef022,
                   data_ov007_020eff18, data_ov007_020f0000, data_ov007_020f020e,
                   data_ov007_020f1000, data_ov007_020f11f8 };
    static const int sizes[8] = { 15984, 2758, 3830, 232, 526, 3570, 504, 5988 };
    int at = 0;
    for (int i = 0; i < 8; i++) {
        memcpy(dst[i], chr + at, sizes[i]);
        at += sizes[i];
    }
}

int game3ds_chinese;   // 1: the Chinese edition is running

// ---- the European globals the message code keeps its state in -------------
extern u8 data_0209d65c;   // the line's starting pixel
extern u8 data_0209d678;   // the pen's pixel within its tile
extern u8 data_0209d688;
extern u8 data_0209d68c;
extern u8 data_0209d694;
extern u8 data_0209d69c;
extern u8 data_0209d6a0;
extern u8 data_0209d6a4;   // characters on the line
extern u8 data_0209d6b0;   // the line's width in pixels
extern u8 data_0209d6b4;
extern u8 data_0209d6b8;
extern u8 data_0209d6bc;   // the text state
extern u8 data_0209d6c4;   // the colour
extern s16 data_0209d6d4;  // the message
extern u8 data_0209d6e4[];
extern u8 *data_0209d6f0;  // the message's info entry
extern u8 *data_0209d6f4;  // the text cursor
extern s32 data_0209d6fc;  // the bank
extern s32 data_0209d700;
extern s32 data_0209d704;  // words in the glyph buffer
extern u8 *data_0209d708;  // the bank's entries
extern s32 *data_0209d70c; // the bank's info section
extern u8 data_0209d710[]; // each character's width
extern s32 data_0209d74c[]; // the glyph buffer
extern u32 data_0208eecc[]; // the colour masks
extern void (*MSG_GEN_TEXT_FUNCS[])(void);
extern u8 data_0209d660;
extern u8 data_0209d668;
extern u8 data_0209d674;
extern u8 data_0209d6a8;
extern u8 data_0209d6c0;
extern u8 data_0209f20c;   // the VS mode
extern u8 data_0209f220;   // gCurrentStarId
extern u8 data_0209f228;   // gCollectedStarId

void MultiStore_Int(int val, void *dst, int len);
void MultiStore16(u16 val, void *dst, int nbytes);
void func_0201eaac(void);
void func_0201b388(int n);
void SetBg3Offset(int x, int y);
void SetSubBg1Offset(int x, int y);
int func_02054d88(void);   // G2_GetBG3CharPtr
void *_ZN2G212GetBG3ScrPtrEv(void);
int IsStarCollected(u32 course, u8 star);

int NumStars(void);
int func_020138dc(void);
int _ZN8SaveData22NumGlowingRabbitsFoundEv(void);

}  // extern "C"

// ---- loading chinese.bin ---------------------------------------------------

extern "C" void game3ds_chinese_init(void)
{
    const char *off = getenv("GAME3DS_CHINESE");
    if (off && off[0] == '0')
        return;   // the European text
    const char *root = getenv("SM64DS_ASSET_ROOT");
    char path[256];
    snprintf(path, sizeof path, "%s/build/assets/chinese.bin", root ? root : "romfs:");
    FILE *f = fopen(path, "rb");
    if (!f)
        return;   // not the Chinese edition
    u8 head[0x20];
    const size_t want = 0x20 + sizeof(ChineseData);
    u32 size = 0;
    if (fread(head, 1, sizeof head, f) == sizeof head && memcmp(head, "SM64DS-CHINESE", 14) == 0) {
        memcpy(&size, head + 0x14, 4);
        u32 version;
        memcpy(&version, head + 0x10, 4);
        if (version != 1)
            size = 0;
    }
    if (size != want) {
        printf("[chinese] %s is not a chinese.bin this game reads (%u bytes, want %u)\n",
               path, (unsigned)size, (unsigned)want);
        fclose(f);
        return;
    }
    ChineseData *d = (ChineseData *)malloc(sizeof(ChineseData));
    if (!d || fread(d, 1, sizeof(ChineseData), f) != sizeof(ChineseData)) {
        printf("[chinese] could not read %s\n", path);
        free(d);
        fclose(f);
        return;
    }
    fclose(f);
    g_zh = d;
    game3ds_chinese = 1;
    zh_copy_title_logo(d->logo_pal, d->logo_chr);
}

// ---- the character: Message::AddChar equivalent ----------------------------
// g is a glyph index: code*2 for the left half, code*2+1 for the right.
// Bit 15 marks the space's narrower advance.

extern "C" void zh_addchar(unsigned g)
{
    const u8 *src = g_zh->font + (g & 0x7fff) * 16;
    const u32 mask = data_0208eecc[data_0209d6c4];
    const int sh = data_0209d678;
    for (int i = 0; i < 16; i++) {
        const u8 b = src[i];
        u32 w = 0;
        if (b & 0x80) w |= 0xf;
        if (b & 0x40) w |= 0xf0;
        if (b & 0x20) w |= 0xf00;
        if (b & 0x10) w |= 0xf000;
        if (b & 0x08) w |= 0xf0000;
        if (b & 0x04) w |= 0xf00000;
        if (b & 0x02) w |= 0xf000000;
        if (b & 0x01) w |= 0xf0000000;
        u32 m = w & mask;
        if (sh != 0)
            m = (m >> ((8 - sh) << 2)) | (m << (sh << 2));
        data_0209d74c[data_0209d704] = (s32)m;
        data_0209d704 = data_0209d704 + 1;
    }
    u8 width;
    if (g & 0x8000)
        width = 6;
    else if (g < 0xc8)
        width = g_zh->width[g >> 1];
    else
        width = (g & 1) ? 4 : 8;   // CJK: left half 8 px, right half 4 px (total 12);
                                   // the ink only fills ~11 px, so 16 left a 5 px gap
    data_0209d710[data_0209d6a4] = width;
    data_0209d678 = (u8)((sh + width) & 7);
    data_0209d6b0 = (u8)(data_0209d6b0 + width);
    data_0209d6a4 = (u8)(data_0209d6a4 + 1);
}

// ---- the big font's index for a code ---------------------------------------
// A code below 0x64 is its own slot (the Latin glyphs sit where the small
// font's codes put them); a CJK code is 0x90 + its place among the codes the
// big font has (0xba when it has not).

extern "C" int zh_big_index(unsigned code)
{
    if (code < 0x64)
        return code & 0xff;
    int j = 0;
    while (j < kBigFontCodes && g_zh->big_codes[j] != code)
        j++;
    return (j + 0x90) & 0xff;
}

// the Korean cartridge's big-font line algorithm (korean.cpp), drawing the
// Chinese big font: its tiles are the c2d.narc one LoadFont already put at
// BG3's +0x8000, and its widths and code table are chinese.bin's
extern "C" void ko_big_line(int mode, const unsigned char *big_width, int (*big_index)(unsigned));

extern "C" void zh_big_line(int mode)
{
    ko_big_line(mode, g_zh->big_width, zh_big_index);
}

// ---- the line's width: Message::func_0201b6f8 equivalent -------------------

extern "C" void zh_measure(int mode)
{
    const u8 *p = data_0209d6f4;
    int i = 0;
    data_0209d6a4 = 0;
    data_0209d6b0 = 0;
    for (;;) {
        const u8 b = p[i++];
        switch (b) {
        case 0xfc:
            data_0209d6b0 = (u8)(data_0209d6b0 + (mode == 0 ? 6 : 8));
            data_0209d6a4 = (u8)(data_0209d6a4 + 1);
            break;
        case 0xfd:
            data_0209d6bc = 2;
            return;
        case 0xfe:
            break;
        case 0xff:
            data_0209d6bc = 8;
            return;
        default: {
            const unsigned code = (unsigned)b << 8 | p[i++];
            if (mode == 0)
                data_0209d6b0 = (u8)(data_0209d6b0 + (code < 0x64 ? g_zh->width[code] : 12));
            else
                data_0209d6b0 = (u8)(data_0209d6b0 + g_zh->big_width[zh_big_index(code)]);
            data_0209d6a4 = (u8)(data_0209d6a4 + 1);
            break;
        }
        }
    }
}

// ---- the line: Message::LayoutLine equivalent ------------------------------

static void zh_end_of_message_state(void)
{
    const u8 m = data_0209d694;
    if (m == 1) { data_0209d6bc = 4; data_0209d68c = 0; }
    else if (m == 2) { data_0209d6bc = 6; data_0209d68c = 0; }
    else if (m == 3) { data_0209d6bc = 5; data_0209d68c = 0; }
    else data_0209d6bc = 8;
}

extern "C" void zh_line(void)
{
    int added = 0;
    data_0209d678 = data_0209d65c & 7;
    if (data_0209d6b8 == 0) {
        data_0209d704 = 0;
        data_0209d6a4 = 0;
        data_0209d6b0 = 0;
        MultiStore_Int(0, data_0209d74c, 0xf00);
    }
    for (;;) {
        u8 *cur = data_0209d6f4;
        const u8 c = *cur;
        if (c == 0xff) {
            if (added) {
                if (data_0209d69c == 0) {
                    data_0209d6bc = 2;
                } else {
                    data_0209d6bc = 3;
                    data_0209d6a0 = 0;
                }
                data_0209d6b4 = (u8)(data_0209d6b4 + 1);
            } else if (data_0209d69c != 0) {
                const u8 v = data_0209d6b4;
                if (v < data_0209d6f0[6]) {
                    data_0209d6b4 = (u8)(v + 1);
                    data_0209d6a0 = 0;
                    data_0209d6bc = 3;
                } else {
                    zh_end_of_message_state();
                }
            } else {
                zh_end_of_message_state();
            }
            return;
        }
        if (c == 0xfe) {
            const u8 idx = cur[2];
            data_0209d700 = idx;
            (MSG_GEN_TEXT_FUNCS + idx)[-1]();
            data_0209d6f4 = data_0209d6f4 + data_0209d6f4[1];
            continue;
        }
        if (c == 0xfd) {
            const u8 *p = data_0209d6f0;
            const u8 v = data_0209d6b4;
            if (v == p[6]) {
                data_0209d6bc = 7;
                return;
            }
            data_0209d6b4 = (u8)(v + 1);
            if (data_0209d69c != 0) {
                data_0209d6bc = 3;
                data_0209d6a0 = 0;
                if (data_0209d6b4 != p[6])
                    data_0209d6f4 = cur + 1;
            } else {
                if (data_0209d6b4 != p[6])
                    data_0209d6f4 = cur + 1;
                data_0209d6bc = 2;
            }
            return;
        }
        if (c == 0xfc) {
            zh_addchar(0x80a2);   // space: glyph 0xa2 with the narrow bit set
            added = 1;
            data_0209d6f4 = data_0209d6f4 + 1;
            continue;
        }
        const unsigned code = (unsigned)c << 8 | cur[1];
        zh_addchar((code << 1) & 0xffff);
        if (code >= 0x64)
            zh_addchar(((code << 1) + 1) & 0xffff);
        added = 1;
        data_0209d6f4 = data_0209d6f4 + 2;
    }
}

// ---- the text's embedded functions (MSG_GEN_TEXT_FUNCS) -----------------------

// the choice marks: two spaces where the European drew one
extern "C" void zh_choice_marks(void)
{
    const u8 *p = data_0209d6f4;
    const u16 v = (u16)(p[4] | p[3] << 8);
    u8 idx;
    switch (v) {
    case 0:
        data_0209d688 = data_0209d6b4;
        break;
    case 1:
    case 2:
    case 3:
        idx = data_0209d68c;
        data_0209d68c = (u8)(idx + 1);
        data_0209d6e4[idx] = v == 1 ? data_0209d6b0 : data_0209d6b4;
        zh_addchar(0xa2);
        zh_addchar(0xa2);
        data_0209d694 = (u8)v;
        break;
    }
}

// a number: the digits' glyphs
extern "C" void zh_numbers(void)
{
    static const u16 divisors[3] = {100, 10, 1};
    const u8 *p = data_0209d6f4;
    const u16 v = (u16)(p[4] | p[3] << 8);
    if (v != 0)
        return;
    const u8 mode = p[5], base = p[6];
    u8 num = 0;
    switch (mode) {
    case 0: num = (u8)(base - NumStars()); break;
    case 1: num = (u8)func_020138dc(); break;
    case 2: num = (u8)(base - _ZN8SaveData22NumGlowingRabbitsFoundEv()); break;
    }
    int leading = 0;
    for (int i = 0; i < 3; i++) {
        const int q = num / divisors[i];
        if (q != 0 || leading || i == 2) {
            zh_addchar((u16)(g_zh->digits[q] << 1));   // the digit's code, as a half index
            leading = 1;
        }
        num = (u8)(num % divisors[i]);
    }
}

// a button's icon: a code's two halves
extern "C" void zh_icons(void)
{
    const u8 *p = data_0209d6f4;
    const u16 idx = (u16)(p[4] | p[3] << 8);
    zh_addchar((u16)(g_zh->icons[idx] << 1));
    zh_addchar((u16)((g_zh->icons[idx] << 1) + 1));
}

// ---- the pause screen's top screen: func_0201d850 --------------------------
// The European body, drawn with the Chinese font. The European one calls
// AddChar with raw European glyph codes (0x4d the space, 0xf0/0xf1 the stars,
// the digits' codes from data_0208ee74); here they become Chinese glyphs:
// the space is the narrow one zh_line uses, the digits are codes 0..9, and
// the stars are the font's 0x54 (collected ★) and 0x55 (not ☆).

// Skip a leading run of spaces and digits, two bytes a code: the 0xfc space
// control, the 0x0051 blank, and the digit codes 0x0000..0x0009. The European
// entries are one byte a code, so their " N " prefixes are three bytes and the
// game skips them with a fixed +3; the Chinese two-byte codes need whole codes
// skipped instead, or the decode slides out of the entry and reads the next
// one's text (the garbled line over the star select and the map pause). A
// name's own codes are all 0x0100 and up, so this never eats into the name.
static u8 *zh_skip_prefix(u8 *p)
{
    for (;;) {
        if (*p == 0xfc)
            p += 1;
        else if (*p == 0x00 && (p[1] <= 0x09 || p[1] == 0x51))
            p += 2;
        else
            return p;
    }
}

// The course name's text, past its " N " prefix (entries 0x196+course, shared
// by the pause screen and the star select). The prefix's shape follows the
// course (dumped from the cartridge):
//   courses 0-8:   0051 <digit> 0051   (space, digit, space)
//   courses 9-14:  fc 0001 <digit> 0051  (space control, "1", digit, space)
//   courses 15+:   0051 0051 0051        (three spaces, no number)
static u8 *zh_course_name(u32 course)
{
    const s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
    return zh_skip_prefix((u8 *)(base + ((s32 *)data_0209d708)[(course + 0x196) * 2]));
}

extern "C" void zh_pause_course(u32 course)
{
    u16 tile = 0x200;
    u16 mapPos = 0x80;

    data_0209d660 = 0;
    func_0201eaac();
    data_0209d6a8 = 0;
    data_0209d65c = 0;
    MultiStore_Int(0, (char *)func_02054d88() + 0x4000, 0x2000);
    MultiStore16(0x2ff, _ZN2G212GetBG3ScrPtrEv(), 0x800);
    SetBg3Offset(0, 0);

    if (course < 0xf) {
        s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f0 = data_0209d708 + 0x28d * 8;
        data_0209d6f4 = (u8 *)(base + ((s32 *)data_0209d708)[0x28d * 2]);
        zh_line();
        zh_addchar(0x80a2);   // the space (the European 0x4d)
        const s32 num = (course + 1) & 0xff;
        if (num / 10 != 0)
            zh_addchar((u16)((num / 10) << 1));
        zh_addchar((u16)((num % 10) << 1));
        data_0209d6a8 = (u8)((data_0209d6b0 + 7) / 8);
        func_0201b388(data_0209d6a8);
        data_0209d6c0 = 1;
        const int n = data_0209d6a8;
        u16 *p = (u16 *)_ZN2G212GetBG3ScrPtrEv() + (mapPos + ((0x20 - n) >> 1));
        for (int i = 0; i < n; i++) {
            p[i] = (u16)(tile + i);
            (p + i)[0x20] = (u16)(n + (tile + i));
        }
        mapPos += 0x40;
        tile += (u16)(n * 2);
    }

    if ((data_0209f20c != 0 && course < 0x15) || data_0209f20c == 0) {
        if (data_0209f20c != 0 && course >= 0xf)
            mapPos = 0x100;
        else if (course >= 0xf)
            mapPos = 0x140;

        data_0209d65c = 0;
        data_0209d6a4 = 0;
        s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f0 = data_0209d708 + (course + 0x196) * 8;
        data_0209d6f4 = zh_course_name(course);
        zh_line();

        const int n = (u8)((data_0209d6b0 + 7) / 8);
        func_0201b388(n);
        u16 *p = (u16 *)_ZN2G212GetBG3ScrPtrEv() + (mapPos + ((0x20 - n) >> 1));
        for (int i = 0; i < n; i++) {
            p[i] = (u16)(tile + i);
            (p + i)[0x20] = (u16)(n + (tile + i));
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        tile += (u16)(n * 2);
        mapPos += 0x40;
    }

    if (course < 0xf || (data_0209f20c != 0 && (course < 0xf || course >= 0x15))) {
        data_0209d65c = 0;
        data_0209d678 = 0;
        data_0209d704 = 0;
        data_0209d6a4 = 0;
        data_0209d6b0 = 0;
        MultiStore_Int(0, data_0209d74c, 0xf00);
        data_0209d6b8 = 1;
        if (IsStarCollected(course, data_0209f220) != 0 || data_0209f20c != 0)
            zh_addchar(0xa8);   // the collected star ★, the font's 0x54 (the European 0xf0)
        else
            zh_addchar(0xaa);   // the not-collected star ☆, the font's 0x55 (the European 0xf1)
        data_0209d65c = (u8)(data_0209d65c + g_zh->width[0x54]);
        zh_addchar(0x80a2);     // the space
        data_0209d65c = (u8)(data_0209d65c + 6);
        s32 off = course * 7 + 0x1b3;
        s32 entry;
        if (course < 0xf) {
            entry = data_0209f20c != 0 ? off + data_0209f228 : off + data_0209f220;
            mapPos = 0x140;
        } else {
            entry = 0x21d;
            mapPos = 0x100;
        }
        s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f0 = data_0209d708 + entry * 8;
        data_0209d6f4 = (u8 *)(base + ((s32 *)data_0209d708)[entry * 2]);
        zh_line();
        data_0209d65c = 0;

        const int n = (u8)((data_0209d6b0 + 7) / 8);
        func_0201b388(n);
        u16 *p = (u16 *)_ZN2G212GetBG3ScrPtrEv() + (mapPos + ((0x20 - n) >> 1));
        for (int i = 0; i < n; i++) {
            p[i] = (u16)(tile + i);
            (p + i)[0x20] = (u16)(n + (tile + i));
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        tile += (u16)(n * 2);
        mapPos += 0x40;
    }

    if (data_0209f20c != 0) {
        const s32 entry = (course < 0xf || course >= 0x15) ? 0x28c : 0x2b3;
        data_0209d6b8 = 0;
        s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f0 = data_0209d708 + entry * 8;
        data_0209d6f4 = (u8 *)(base + ((s32 *)data_0209d708)[entry * 2]);
        zh_line();

        const int n = (u8)((data_0209d6b0 + 7) / 8);
        func_0201b388(n);
        u16 *p = (u16 *)_ZN2G212GetBG3ScrPtrEv() + (mapPos + ((0x20 - n) >> 1));
        for (int i = 0; i < n; i++) {
            p[i] = (u16)(tile + i);
            (p + i)[0x20] = (u16)(n + (tile + i));
        }
        data_0209d6a8 += n;
        data_0209d6c0 = 1;
        return;
    }

    if (course >= 0xf)
        return;

    data_0209d6b8 = 0;
    {
        s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f0 = data_0209d708 + 0x28e * 8;
        data_0209d6f4 = (u8 *)(base + ((s32 *)data_0209d708)[0x28e * 2]);
        zh_line();

        const int n = (u8)((data_0209d6b0 + 7) / 8);
        func_0201b388(n);
        u16 *p = (u16 *)_ZN2G212GetBG3ScrPtrEv() + ((u16)(mapPos + 0x40) + ((0x20 - n) >> 1));
        for (int i = 0; i < n; i++) {
            p[i] = (u16)(tile + i);
            (p + i)[0x20] = (u16)(n + (tile + i));
        }
    }
}

// ---- the star-select screen's course line: DisplayCourseNameForStarSelect ---
// The European body, drawn with the Chinese font. It skips the course name's
// " N " prefix with a fixed +3, right only for its one-byte codes; the Chinese
// name comes from zh_course_name instead. The rest follows the European body:
// the name centred in 256 px on a strip of tiles, and for the main courses the
// score line (entry 0x28e) centred in 210 px below it. The colour index
// (gMsgBoxStyle, data_0209d6c4) picks the palette the line is drawn in, as in
// the European one.
extern "C" void zh_star_select(u32 course)
{
    data_0209d6d4 = (s16)(course + 0x196);
    data_0209d660 = 0;
    func_0201eaac();
    const int idx = data_0209d6d4;
    data_0209d6f0 = data_0209d708 + idx * 8;
    data_0209d6f4 = zh_course_name(course);
    zh_measure(0);

    data_0209d65c = (u8)((256 - data_0209d6b0) / 2);
    data_0209d6a8 = 0x20;
    MultiStore_Int(0, (char *)func_02054d88() + 0x4000, 0x2000);
    MultiStore16(0x2ff, _ZN2G212GetBG3ScrPtrEv(), 0x800);

    u16 *q;
    if (idx >= 0x1a5) {
        data_0209d6c4 = 0;
        q = (u16 *)((char *)_ZN2G212GetBG3ScrPtrEv() + 0x400);
    } else {
        data_0209d6c4 = 1;
        q = (u16 *)((char *)_ZN2G212GetBG3ScrPtrEv() + 0x4c0);
    }
    for (int i = 0; i < 0x40; i++)
        q[i] = (u16)(i + 0x200);
    SetSubBg1Offset(0, 0);
    zh_line();
    func_0201b388(data_0209d6a8);
    if (idx >= 0x1a5)
        return;

    data_0209d6c0 = 1;
    data_0209d6f0 = data_0209d708 + 0x28e * 8;
    {
        const s32 base = data_0209d6fc + 0x28 + data_0209d70c[1];
        data_0209d6f4 = (u8 *)(base + ((s32 *)data_0209d708)[0x28e * 2]);
    }
    zh_measure(0);
    data_0209d65c = (u8)((210 - data_0209d6b0) / 2);
    data_0209d6a8 = 0x20;
    MultiStore_Int(0, (char *)func_02054d88() + 0x4800, 0x800);
    q = (u16 *)((char *)_ZN2G212GetBG3ScrPtrEv() + 0x240);
    for (int j = 0; j < 0x40; j++)
        q[j] = (u16)(j + 0x240);
    zh_line();
    func_0201b388(data_0209d6a8);
}

// ---- the map pause's name line: Message::DisplayText ------------------------
// The European body, drawn with the Chinese font. It is the name line over the
// map pause (and the course arrows), centred on BG3. Entry 0x1b3 -- the castle
// page's star, "城堡里的隐藏星" -- carries a three-blank prefix, and the
// European code skips it with a fixed +3, right only for its one-byte codes.
// The Chinese prefix is three 0x0051 blanks, six bytes, so +3 misaligns the
// two-byte decode: it reads out of the font and then slides past the entry's
// terminator into the next entry's text (the garbled line over 山顶上的炸弹王).
// zh_skip_prefix drops the blanks as whole codes instead. measure and LayoutLine
// are already the Chinese ones, so the rest follows the European body exactly.
extern "C" void zh_display_text(u16 t)
{
    data_0209d6d4 = (s16)t;
    data_0209d660 = 0;
    func_0201eaac();
    const int idx = data_0209d6d4;
    data_0209d6c4 = 1;   // gMsgBoxStyle, as the European one sets
    data_0209d6c0 = 0;
    data_0209d668 = 0;
    data_0209d6a8 = 0;
    data_0209d6f0 = data_0209d708 + idx * 8;
    data_0209d6f4 = (u8 *)(data_0209d6fc + 0x28 + data_0209d70c[1] +
                           ((s32 *)data_0209d708)[idx * 2]);
    MultiStore_Int(0, (char *)func_02054d88() + 0x4000, 0x2000);
    MultiStore16(0x2ff, _ZN2G212GetBG3ScrPtrEv(), 0x800);

    int mapPos;
    if (idx != 0x1b3) {
        zh_measure(0);
        data_0209d6a8 = (u8)((data_0209d6b0 + 7) / 8);
        data_0209d65c = 0;
        mapPos = 0x107;
    } else {
        data_0209d6f4 = zh_skip_prefix(data_0209d6f4);
        zh_measure(0);
        data_0209d65c = (u8)((176 - data_0209d6b0) >> 1);
        data_0209d6a8 = 0x16;
        data_0209d678 = data_0209d65c & 7;
        mapPos = 0x105;
    }
    u16 *map = (u16 *)((char *)_ZN2G212GetBG3ScrPtrEv() + mapPos * 2);
    const int cnt = data_0209d6a8;
    for (int i = 0; i < cnt; i++) {
        map[i] = (u16)(i + 0x200);
        map[i + 0x20] = (u16)(i + 0x200 + cnt);
    }
    zh_line();
    func_0201b388(data_0209d6a8);
}

// ---- the title menu (ov007): MenuText_DrawString with the Chinese font -----
// The ov007 title menu draws its text one Latin byte at a time (its
// MenuText_DrawGlyph, func_ov007_020b8d48, blits 8x16 glyphs out of the
// European tile font). The Chinese and the Korean banks keep two-byte codes,
// so korean.cpp's wrapper around func_ov007_020b8b80 routes the text here
// instead: it parses the two-byte stream itself and blits the glyphs out of
// chinese.bin's font with the geometry zh_addchar uses -- codes below 0x64
// are one 8x16 half, 0x64 and up are two halves making a 12 px CJK character
// (the left 8 px and the right 4 px of ink).

extern "C" {
extern u32 data_ov007_02102dd8;     // the menu's palette index
extern u32 data_ov007_02103464;     // the cursor's pixel column
extern u32 data_ov007_02103468;     // the line's tile row
extern u32 *data_ov007_02103478[];  // the character planes
extern u32 data_ov007_020d7ac4[];   // the colour masks, per palette
extern u32 data_ov007_020d7aa0[];   // the keep masks, per pixel offset
}

namespace {

// One 8x16 half of a glyph: 16 bytes, a byte a row, bit 7 the leftmost pixel.
// Expanded to 4bpp rows and blitted at the pixel column pos the way
// MenuText_DrawGlyph does it, tile boundary and both tile-row halves included.
void ov007_blit_half(u32 *plane, u32 line, int pos, const u8 *src, u32 palmask)
{
    u32 rows[16];
    for (int i = 0; i < 16; i++) {
        u32 w = 0;
        for (int x = 0; x < 8; x++)
            if ((src[i] >> (7 - x)) & 1)
                w |= 0xFu << (4 * x);   // ink, pixel 0 in the low nibble, like zh_addchar
        rows[i] = w & palmask;          // the mask picks the palette colour
    }
    const int q = pos >> 3;
    const int rem = pos - (q << 3);
    u32 *dst = plane + (q + line * 32) * 8;
    const u32 mask = data_ov007_020d7aa0[rem];
    const int shift = rem * 4;
    for (int i = 0; i < 16; i++) {
        const u32 s = rows[i];
        *dst = (*dst & mask) | (s << shift);
        if (rem != 0) {
            u32 *d2 = (u32 *)(int)(dst + 8);
            *d2 = (*d2 & ~mask) | (s >> (0x20 - shift));
        }
        dst++;
        if (i == 7)
            dst += 0xf8;
    }
}

}  // namespace

// The shared body: parse the two-byte text, align each line the way the
// European MenuText_DrawString does (mode 0 centred, 1 left, 2 right), and
// blit it. font/widths are chinese.bin's or korean.bin's; max_codes guards
// the font read.
extern "C" void ov007_menu_text_run(int plane, const u8 *text, int mode,
                                    const u8 *font, const u8 *widths, int max_codes)
{
    int codes[0x100];
    int n = 0;
    const int x0 = (int)data_ov007_02103464;
    int width = 0;
    int flush = 0;
    int newline = 1;
    int cont = 1;
    const u8 *s = text;
    const u32 palmask = data_ov007_020d7ac4[data_ov007_02102dd8];

    while (cont) {
        const u8 c = *s;
        if (newline) {
            width = 0;
            n = 0;
            newline = 0;
        }
        if (c == 0xFD) {              // a new line
            s += 1;
            newline = 1;
            flush = 1;
        } else if (c == 0xFF) {       // the end of the text
            s += 1;
            cont = 0;
            flush = 1;
        } else if (c == 0xFE) {       // a function: its length follows
            s += 1 + s[1];
            continue;
        } else if (c == 0xFC) {       // a space
            if (n < 0x100)
                codes[n++] = 0xFC;
            width += 6;
            s += 1;
        } else {
            const int code = (c << 8) | s[1];
            if (n < 0x100)
                codes[n++] = code;
            width += code < 0x64 ? widths[code] : 12;
            s += 2;
        }
        if (flush) {
            int x = mode == 0 ? x0 - width / 2 : (mode == 2 ? x0 - width : x0);
            for (int i = 0; i < n; i++) {
                const int code = codes[i];
                if (code == 0xFC) {
                    x += 6;
                    continue;
                }
                if (x >= 0xF0)
                    break;
                if (code < 0x64) {
                    ov007_blit_half(data_ov007_02103478[plane], data_ov007_02103468, x,
                                    font + code * 32, palmask);
                    x += widths[code];
                } else if (code < max_codes) {
                    ov007_blit_half(data_ov007_02103478[plane], data_ov007_02103468, x,
                                    font + code * 32, palmask);
                    ov007_blit_half(data_ov007_02103478[plane], data_ov007_02103468, x + 8,
                                    font + code * 32 + 16, palmask);
                    x += 12;
                } else {
                    x += 12;
                }
            }
            data_ov007_02103464 = (u32)x;
            flush = 0;
        }
        if (newline) {
            data_ov007_02103464 = (u32)x0;
            data_ov007_02103468 += 2;
        }
    }
}

extern "C" void zh_ov007_menu_text(int plane, const u8 *text, int mode)
{
    ov007_menu_text_run(plane, text, mode, g_zh->font, g_zh->width, kCodes);
}
