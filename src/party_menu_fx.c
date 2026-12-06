#include "../include/global.h"
#include "../include/task.h"
#include "../include/sprite.h"
#include "../include/gpu_regs.h"
#include "../include/pokemon.h"
#include "../include/pokemon_icon.h"
#include "../include/party_menu.h"
#include "../include/main.h"
#include "../include/palette.h"
#include "../include/trig.h"
#include "../include/window.h"
#include "../include/constants/species.h"
#include "../include/new/Vanilla_functions.h"
#include "../include/party_menu_fx_assets.h"

#define FX_ENABLE_RAYS    0
#define FX_ENABLE_FLOAT   0
#define FX_CARD_BREATHE   0
#define FX_PULSE          0
#define FX_GHOST_PULSE    0
#define FX_ICON_STATES    0

struct PartyMenuBoxInfoRects;
struct PartyMenuBox
{
    const struct PartyMenuBoxInfoRects *infoRects;
    const u8 *spriteCoords;
    u8 windowId;
    u8 monSpriteId;
    u8 itemSpriteId;
    u8 pokeballSpriteId;
    u8 statusSpriteId;
};
extern struct PartyMenuBox *sPartyMenuBoxes;
#define SpriteCB_UpdatePartyMonIcon ((void (*)(struct Sprite *))(0x08122428 | 1))
#define SpriteCB_BouncePartyMonIcon ((void (*)(struct Sprite *))(0x081223FC | 1))

#define FX_UNFADED       ((u16 *)0x020371F8)
#define FX_FADED         ((u16 *)0x020375F8)
#define FX_BG1_TILEMAP   (*(u16 **)0x0203B0BC)
#define FX_BG_VRAM       0x06000000
#define FX_CHEV_TILE     66
#define FX_TITLE_TILE    68
#define FX_GRID_TILE     62
#define FX_MULTI_PARTY_SIZE 3
#define FX_INTRO_END     48

#define FX_TAG_RAY       0x7F10
#define FX_TAG_RAY_PAL   0x7F11
#define FX_MARKER        0x5A3C

#define FXF_SEEN         (1 << 0)
#define FXF_SEL          (1 << 1)
#define FX_STATE_SHIFT   2
#define FX_ANIM_SHIFT    4

enum { FX_HP_OK, FX_HP_LOW, FX_HP_FAINT, FX_HP_UNSET };

enum
{
    ANIM_INTRO_UNSEL,
    ANIM_IDLE,
    ANIM_SELECT,
    ANIM_DESELECT,
    ANIM_INTRO_SEL,
    ANIM_THROB,
    ANIM_FAINT,
};

static const union AffineAnimCmd sAffineAnim_Idle[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd sAffineAnim_Select[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(6, 6, 0, 8),
    AFFINEANIMCMD_FRAME(-2, -2, 0, 12),
    AFFINEANIMCMD_FRAME(2, 2, 0, 12),
    AFFINEANIMCMD_JUMP(2),
};
static const union AffineAnimCmd sAffineAnim_Deselect[] =
{
    AFFINEANIMCMD_FRAME(0x130, 0x130, 0, 0),
    AFFINEANIMCMD_FRAME(-6, -6, 0, 8),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd sAffineAnim_Throb[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(8, 8, 0, 3),
    AFFINEANIMCMD_FRAME(-8, -8, 0, 3),
    AFFINEANIMCMD_FRAME(5, 5, 0, 2),
    AFFINEANIMCMD_FRAME(-5, -5, 0, 2),
    AFFINEANIMCMD_FRAME(0, 0, 0, 24),
    AFFINEANIMCMD_JUMP(1),
};
static const union AffineAnimCmd sAffineAnim_Faint[] =
{
    AFFINEANIMCMD_FRAME(0xE8, 0xE8, 0, 0),
    AFFINEANIMCMD_END,
};

#define DEFINE_INTRO(n, delay)                                                        \
static const union AffineAnimCmd sAffineAnim_IntroUnsel##n[] =                        \
{                                                                                     \
    AFFINEANIMCMD_FRAME(0x08, 0x08, 0, 0),                                            \
    AFFINEANIMCMD_FRAME(0, 0, 0, delay),                                              \
    AFFINEANIMCMD_FRAME(0x1F, 0x1F, 0, 8),                                            \
    AFFINEANIMCMD_END,                                                                \
};                                                                                    \
static const union AffineAnimCmd sAffineAnim_IntroSel##n[] =                          \
{                                                                                     \
    AFFINEANIMCMD_FRAME(0x08, 0x08, 0, 0),                                            \
    AFFINEANIMCMD_FRAME(0, 0, 0, delay),                                              \
    AFFINEANIMCMD_FRAME(0x1F, 0x1F, 0, 8),                                            \
    AFFINEANIMCMD_FRAME(6, 6, 0, 8),                                                  \
    AFFINEANIMCMD_FRAME(-2, -2, 0, 12),                                               \
    AFFINEANIMCMD_FRAME(2, 2, 0, 12),                                                 \
    AFFINEANIMCMD_JUMP(4),                                                            \
};                                                                                    \
static const union AffineAnimCmd *const sIconAffineAnims##n[] =                       \
{                                                                                     \
    [ANIM_INTRO_UNSEL] = sAffineAnim_IntroUnsel##n,                                   \
    [ANIM_IDLE]        = sAffineAnim_Idle,                                            \
    [ANIM_SELECT]      = sAffineAnim_Select,                                          \
    [ANIM_DESELECT]    = sAffineAnim_Deselect,                                        \
    [ANIM_INTRO_SEL]   = sAffineAnim_IntroSel##n,                                     \
    [ANIM_THROB]       = sAffineAnim_Throb,                                           \
    [ANIM_FAINT]       = sAffineAnim_Faint,                                           \
}

DEFINE_INTRO(0, 6);
DEFINE_INTRO(1, 11);
DEFINE_INTRO(2, 16);
DEFINE_INTRO(3, 21);
DEFINE_INTRO(4, 26);
DEFINE_INTRO(5, 31);

static const union AffineAnimCmd *const *const sIconAffineAnimTables[PARTY_SIZE] =
{
    sIconAffineAnims0, sIconAffineAnims1, sIconAffineAnims2,
    sIconAffineAnims3, sIconAffineAnims4, sIconAffineAnims5,
};

static const union AffineAnimCmd sRayAffineAnim_Spin[] =
{
    AFFINEANIMCMD_FRAME(0x1E0, 0x1E0, 0, 0),
    AFFINEANIMCMD_FRAME(0, 0, 1, 1),
    AFFINEANIMCMD_FRAME(0, 0, 0, 1),
    AFFINEANIMCMD_JUMP(1),
};
static const union AffineAnimCmd *const sRayAffineAnims[] = { sRayAffineAnim_Spin };

static const struct SpriteSheet sRaySheet = { (const u8 *)fxRayTiles, sizeof(fxRayTiles), FX_TAG_RAY };

static const struct SpritePalette sRayPals[3] =
{
    { fxRayHealthyPal, FX_TAG_RAY_PAL + 0 },
    { fxRayLowPal,     FX_TAG_RAY_PAL + 1 },
    { fxRayFaintPal,   FX_TAG_RAY_PAL + 2 },
};

static const struct OamData sOamData_Rays =
{
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_BLEND,
    .shape = SPRITE_SHAPE(64x64),
    .size = ST_OAM_SIZE_3,
    .priority = 2,
};
static const struct OamData sOamData_Ctrl =
{
    .shape = SPRITE_SHAPE(8x8),
    .size = ST_OAM_SIZE_0,
    .priority = 3,
};

static void SpriteCB_PartyFxRays(struct Sprite *sprite);
static void SpriteCB_FxCtrl(struct Sprite *sprite);

static const struct SpriteTemplate sSpriteTemplate_Rays =
{
    .tileTag = FX_TAG_RAY,
    .paletteTag = FX_TAG_RAY_PAL,
    .oam = &sOamData_Rays,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sRayAffineAnims,
    .callback = SpriteCB_PartyFxRays,
};
static const struct SpriteTemplate sSpriteTemplate_Ctrl =
{
    .tileTag = FX_TAG_RAY,
    .paletteTag = FX_TAG_RAY_PAL,
    .oam = &sOamData_Ctrl,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_FxCtrl,
};

static s16 FxSin(u8 index, s16 amplitude)
{
    return (amplitude * gSineTable[index]) >> 8;
}

static u16 FxLerp(u16 a, u16 b, u8 w)
{
    u16 r = ((a & 31) * (16 - w) + (b & 31) * w) >> 4;
    u16 g = (((a >> 5) & 31) * (16 - w) + ((b >> 5) & 31) * w) >> 4;
    u16 bl = (((a >> 10) & 31) * (16 - w) + ((b >> 10) & 31) * w) >> 4;

    return r | (g << 5) | (bl << 10);
}

static u16 FxFadeToBlack(u16 c, u8 y)
{
    s16 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;

    r += (-r * y) >> 4;
    g += (-g * y) >> 4;
    b += (-b * y) >> 4;
    return r | (g << 5) | (b << 10);
}

static u16 FxTint(s16 level)
{
    s16 r = level * FX_TINT_R / 8, g = level * FX_TINT_G / 8, b = level * FX_TINT_B / 8;

    if (r > 31) r = 31;
    if (g > 31) g = 31;
    if (b > 31) b = 31;
    return r | (g << 5) | (b << 10);
}

static bool8 FxIsIcon(struct Sprite *s)
{
    return s->inUse
        && s->data[4] == FX_MARKER
        && s->data[7] >= 0 && s->data[7] < PARTY_SIZE
        && s->affineAnims == sIconAffineAnimTables[s->data[7]];
}

static u8 FxGetState(struct Sprite *s)  { return (s->data[6] >> FX_STATE_SHIFT) & 3; }
static void FxSetState(struct Sprite *s, u8 state)
{
    s->data[6] = (s->data[6] & ~(3 << FX_STATE_SHIFT)) | (state << FX_STATE_SHIFT);
}
static u8 FxGetAnimMark(struct Sprite *s) { return (s->data[6] >> FX_ANIM_SHIFT) & 15; }
static void FxSetAnimMark(struct Sprite *s, u8 mark)
{
    s->data[6] = (s->data[6] & ~(15 << FX_ANIM_SHIFT)) | (mark << FX_ANIM_SHIFT);
}

static bool8 FxSlotIsOurs(u8 slot)
{
    return !(gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= FX_MULTI_PARTY_SIZE);
}

static u8 FxHpState(u8 slot)
{
    struct Pokemon *mon;
    u16 hp, maxHp;

    if (!FX_ICON_STATES || !FxSlotIsOurs(slot))
        return FX_HP_OK;
    mon = &gPlayerParty[slot];
    if (GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG, NULL))
        return FX_HP_OK;
    hp = GetMonData(mon, MON_DATA_HP, NULL);
    maxHp = GetMonData(mon, MON_DATA_MAX_HP, NULL);
    if (hp == 0)
        return FX_HP_FAINT;
    if (hp * 5 <= maxHp)
        return FX_HP_LOW;
    return FX_HP_OK;
}

static u8 FxRayPalNum(u8 state)
{
    if (state > FX_HP_FAINT)
        state = FX_HP_OK;
    return IndexOfSpritePaletteTag(FX_TAG_RAY_PAL + state);
}

static void FxDestroy(struct Sprite *sprite)
{
    FreeSpriteOamMatrix(sprite);
    DestroySprite(sprite);
}

static void SpriteCB_FxCtrl(struct Sprite *sprite)
{
    if (sprite->data[0] < 255)
        sprite->data[0]++;
}

static void FxLoadRaySheet(void)
{
    u8 i;

    if (GetSpriteTileStartByTag(FX_TAG_RAY) == 0xFFFF)
        LoadSpriteSheet(&sRaySheet);
    for (i = 0; i < 3; i++)
        if (IndexOfSpritePaletteTag(FX_TAG_RAY_PAL + i) == 0xFF)
            LoadSpritePalette(&sRayPals[i]);
}

static void FxSpawnCtrlOnce(void)
{
    u8 i, id;

    for (i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_FxCtrl)
            return;
    FxLoadRaySheet();
    id = CreateSprite(&sSpriteTemplate_Ctrl, 0, 0, 0);
    if (id != MAX_SPRITES)
    {
        gSprites[id].invisible = TRUE;
        gSprites[id].data[0] = 0;
    }
}

static u8 FxFrames(void)
{
    u8 i;

    for (i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse && gSprites[i].callback == SpriteCB_FxCtrl)
            return gSprites[i].data[0];
    return 255;
}

static void FxCardCenter(u8 slot, s16 *x, s16 *y)
{
    u8 win = sPartyMenuBoxes[slot].windowId;

    *x = GetWindowAttribute(win, WINDOW_TILEMAP_LEFT) * 8 + GetWindowAttribute(win, WINDOW_WIDTH) * 4;
    *y = GetWindowAttribute(win, WINDOW_TILEMAP_TOP) * 8 + GetWindowAttribute(win, WINDOW_HEIGHT) * 4;
}

static void SpriteCB_PartyFxRays(struct Sprite *sprite)
{
    struct Sprite *icon = &gSprites[sprite->data[0]];
    s16 x, y;
    u8 state;

    if (!FxIsIcon(icon) || !(icon->data[6] & FXF_SEL))
    {
        if (FxIsIcon(icon) && icon->data[5] == (sprite - gSprites) + 1)
            icon->data[5] = 0;
        FxDestroy(sprite);
        return;
    }
    FxCardCenter(icon->data[7], &x, &y);
    sprite->pos1.x = x;
    sprite->pos1.y = y;
    sprite->invisible = icon->invisible;

    state = FxGetState(icon);
    if (sprite->data[1] != state)
    {
        sprite->data[1] = state;
        sprite->oam.paletteNum = FxRayPalNum(state);
    }
}

static void CreateRaysFor(u8 iconSpriteId)
{
    struct Sprite *icon = &gSprites[iconSpriteId];
    u8 id, state;
    s16 x, y;

    if (icon->data[5] != 0)
    {
        struct Sprite *old = &gSprites[icon->data[5] - 1];

        if (old->inUse && old->callback == SpriteCB_PartyFxRays && old->data[0] == iconSpriteId)
            return;
        icon->data[5] = 0;
    }

    FxLoadRaySheet();
    FxCardCenter(icon->data[7], &x, &y);
    id = CreateSprite(&sSpriteTemplate_Rays, x, y, 31);
    if (id == MAX_SPRITES)
        return;

    state = FxGetState(icon);
    gSprites[id].oam.paletteNum = FxRayPalNum(state);
    gSprites[id].data[0] = iconSpriteId;
    gSprites[id].data[1] = state;
    icon->data[5] = id + 1;
}

static const u8 sBgBanks[4] = { 1, 9, 10, 11 };

static void FxUpdateGrid(void)
{
    volatile u32 *dst = (volatile u32 *)(FX_BG_VRAM + FX_GRID_TILE * 32);
    const u32 *src = &fxGridTiles[((gMain.vblankCounter2 >> 3) & 15) * 32];
    volatile u32 *cdst = (volatile u32 *)(FX_BG_VRAM + FX_CHEV_TILE * 32);
    const u32 *csrc = &fxChevronTiles[((gMain.vblankCounter2 >> 2) & 15) * 16];
    u8 i;

    for (i = 0; i < 32; i++)
        dst[i] = src[i];
    for (i = 0; i < 16; i++)
        cdst[i] = csrc[i];
}

static const u16 sChevronTones[3] = { 0x434C, 0x2E68, 0x1D85 };

static void FxWriteBackground(void)
{
    u16 *unf = FX_UNFADED;
    u16 *fad = FX_FADED;
    s16 sheen = (s16)(gMain.vblankCounter2 % 500) - 120;
    u8 b;

    for (b = 1; b < 4; b++)
    {
        u16 *u = &unf[sBgBanks[b] * 16], *f = &fad[sBgBanks[b] * 16];

        u[1] = f[1] = 0x7FFF;
        u[2] = f[2] = 0x0CE1;
        u[7] = f[7] = sChevronTones[b - 1];
    }
    for (b = 0; b < 4; b++)
    {
        s16 level = FX_BG_LO + ((FX_BG_HI - FX_BG_LO) * b) / 3;
        s16 d = b * 64 + 32 - sheen;
        u8 c;

        if (d < 0)
            d = -d;
        d = 7 - d / 12;
        if (d > 0)
            level += d;
        for (c = 0; c < 3; c++)
        {
            u16 color = FxTint(level + c * 4);
            u16 idx = sBgBanks[b] * 16 + 4 + c;

            unf[idx] = color;
            fad[idx] = color;
        }
    }
}

static void FxApplyTheme(void)
{
    u16 *unf = FX_UNFADED;
    u16 *fad = FX_FADED;
    u16 *buf = NULL;
    u16 *tm = FX_BG1_TILEMAP;
    u32 i, x, y;

    if (sPartyMenuInternal != NULL)
        buf = sPartyMenuInternal->palBuffer;

    for (i = 0; i < ARRAY_COUNT(sFxTheme); i++)
    {
        u16 idx = sFxTheme[i].idx;
        u16 row = idx >> 4;

        if (buf != NULL && row <= 10)
            buf[idx] = sFxTheme[i].color;
        if (row <= 3 || row == 11)
        {
            unf[idx] = sFxTheme[i].color;
            fad[idx] = sFxTheme[i].color;
        }
    }

    if (tm != NULL)
    {
        for (y = 0; y < 32; y++)
        {
            u16 bank = sBgBanks[y >= 20 ? 3 : y / 5];

            for (x = 0; x < 32; x++)
                if (tm[y * 32 + x] == 0x100E)
                    tm[y * 32 + x] = (bank << 12) | (FX_GRID_TILE + ((y & 1) << 1) + (x & 1));
        }
    }
    {
        volatile u32 *tdst = (volatile u32 *)(FX_BG_VRAM + FX_TITLE_TILE * 32);

        for (i = 0; i < 88; i++)
            tdst[i] = fxTitleTiles[i];
    }
    if (tm != NULL)
    {
        for (x = 0; x < 30; x++)
        {
            if (x >= 10 && x < 21)
            {
                tm[x] = (9 << 12) | (FX_TITLE_TILE + x - 10);
            }
            else
            {
                u32 xr = (x < 10) ? 29 - x : x;
                u32 bank = xr < 24 ? 9 : xr < 27 ? 10 : 11;

                tm[x] = ((x < 10) ? (1 << 10) : 0) | (bank << 12) | (FX_CHEV_TILE + (xr & 1));
            }
        }
    }
    unf[3 * 16 + 11] = fad[3 * 16 + 11] = 0x2A28;
    unf[3 * 16 + 12] = fad[3 * 16 + 12] = 0x1944;
    FxUpdateGrid();
    FxWriteBackground();
}

void PartyFx_PartyPaletteBufferCopy(u8 offset)
{
    u16 *unf = FX_UNFADED;
    u16 *fad = FX_FADED;
    u8 i;

    if (offset == 4)
        FxApplyTheme();

    offset <<= 4;
    for (i = 0; i < 16; i++)
    {
        unf[offset + i] = unf[48 + i];
        fad[offset + i] = unf[48 + i];
    }
}

void PartyFx_CreatePartyMonIconSpriteParameterized(u16 species, u32 pid, struct PartyMenuBox *menuBox, u8 priority, bool32 handleDeoxys)
{
    if (species != SPECIES_NONE)
    {
        struct Sprite *sprite;
        u8 slot = 0;

        menuBox->monSpriteId = CreateMonIcon(species, SpriteCB_PokeIcon, menuBox->spriteCoords[0], menuBox->spriteCoords[1], 4, pid, handleDeoxys);
        sprite = &gSprites[menuBox->monSpriteId];
        sprite->oam.priority = priority;

        if (menuBox >= sPartyMenuBoxes && menuBox < sPartyMenuBoxes + PARTY_SIZE)
            slot = menuBox - sPartyMenuBoxes;

        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->affineAnims = sIconAffineAnimTables[slot];
        InitSpriteAffineAnim(sprite);
        StartSpriteAffineAnim(sprite, ANIM_INTRO_UNSEL);

        sprite->data[4] = FX_MARKER;
        sprite->data[5] = 0;
        sprite->data[6] = FX_HP_UNSET << FX_STATE_SHIFT;
        sprite->data[7] = slot;

        FxSpawnCtrlOnce();
    }
}

static void FxOnSelectionChange(struct Sprite *sprite, u8 spriteId, u8 animNum)
{
    bool8 first;

    if (!FxIsIcon(sprite))
        return;

    first = !(sprite->data[6] & FXF_SEEN);
    sprite->data[6] |= FXF_SEEN;

    if (animNum != 0)
    {
        if (sprite->data[6] & FXF_SEL)
            return;
        sprite->data[6] |= FXF_SEL;
        FxSetAnimMark(sprite, 0);
        StartSpriteAffineAnim(sprite, first ? ANIM_INTRO_SEL : ANIM_SELECT);
        if (FX_ENABLE_RAYS)
            CreateRaysFor(spriteId);
    }
    else
    {
        if (first)
            return;
        if (sprite->data[6] & FXF_SEL)
        {
            sprite->data[6] &= ~FXF_SEL;
            FxSetAnimMark(sprite, 0);
            StartSpriteAffineAnim(sprite, ANIM_DESELECT);
        }
    }
}

void PartyFx_AnimateSelectedPartyIcon(u8 spriteId, u8 animNum)
{
    struct Sprite *sprite = &gSprites[spriteId];

    if (!sprite->inUse)
        return;

    sprite->data[0] = 0;
    if (animNum == 0)
    {
        if (sprite->pos1.x == 16)
        {
            sprite->pos2.x = 0;
            sprite->pos2.y = -4;
        }
        else
        {
            sprite->pos2.x = -4;
            sprite->pos2.y = 0;
        }
        sprite->callback = SpriteCB_UpdatePartyMonIcon;
    }
    else
    {
        sprite->pos2.x = 0;
        sprite->pos2.y = 0;
        sprite->callback = SpriteCB_BouncePartyMonIcon;
    }

    FxOnSelectionChange(sprite, spriteId, animNum);
}

static void FxUpdateIcon(struct Sprite *icon)
{
    u8 state = FxHpState(icon->data[7]);

    if (FxGetState(icon) != state)
    {
        FxSetState(icon, state);
        icon->oam.objMode = (state == FX_HP_FAINT) ? ST_OAM_OBJ_BLEND : ST_OAM_OBJ_NORMAL;
    }

    if (!(icon->data[6] & FXF_SEL))
    {
        u8 want = (state == FX_HP_LOW) ? ANIM_THROB : (state == FX_HP_FAINT) ? ANIM_FAINT : ANIM_IDLE;
        u8 cur = FxGetAnimMark(icon);

        if (cur != want + 1 && (icon->affineAnimEnded || cur == ANIM_THROB + 1))
        {
            StartSpriteAffineAnim(icon, want);
            FxSetAnimMark(icon, want + 1);
        }
    }
}

static void FxUpdateIcons(void)
{
    u8 i;

    if (gMain.vblankCounter2 & 3)
        return;
    for (i = 0; i < MAX_SPRITES; i++)
        if (FxIsIcon(&gSprites[i]))
            FxUpdateIcon(&gSprites[i]);
}

static void FxIconFloat(void)
{
    u8 i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *icon = &gSprites[i];

        if (FxIsIcon(icon) && !(icon->data[6] & FXF_SEL) && icon->callback == SpriteCB_UpdatePartyMonIcon)
            icon->pos2.y = ((icon->pos1.x == 16) ? -4 : 0) + FxSin((u8)(gMain.vblankCounter2 * 3 + icon->data[7] * 43), 2);
    }
}

static u8 FxSlotBank(u8 slot)
{
    return GetWindowAttribute(sPartyMenuBoxes[slot].windowId, WINDOW_PALETTE_NUM);
}

static void FxCardIntro(u8 t)
{
    u16 *unf = FX_UNFADED;
    u16 *fad = FX_FADED;
    u8 engineY = gPaletteFade.y;
    u8 slot, c;

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        u8 bank = FxSlotBank(slot);
        s16 start = 4 + 5 * slot;
        s16 w = (t <= start) ? 0 : ((t - start) * 16) / 12;
        u8 y;

        if (w > 16)
            w = 16;
        y = 16 - w;
        if (engineY > y)
            y = engineY;
        for (c = 1; c < 16; c++)
            fad[bank * 16 + c] = FxFadeToBlack(unf[bank * 16 + c], y);
    }
}

static void FxCardEffects(void)
{
    u16 *unf = FX_UNFADED;
    u16 *fad = FX_FADED;
    u8 slot, c;
    u8 pulse = 8 + FxSin((u8)(gMain.vblankCounter2 * 5), 8);
    u8 ghost = FX_GHOST_PULSE ? 6 + FxSin((u8)(gMain.vblankCounter2 * 3), 5) : 6;
    static const u8 outline[3] = { 1, 7, 8 };
    static const u8 fill[3] = { 4, 5, 6 };

    if (FX_PULSE && gPartyMenu.slotId >= 0 && gPartyMenu.slotId < PARTY_SIZE)
    {
        u8 bank = FxSlotBank(gPartyMenu.slotId);

        if (unf[bank * 16 + 1] == FX_ACCENT)
        {
            for (c = 0; c < 3; c++)
            {
                fad[bank * 16 + outline[c]] = FxLerp(FX_ACCENT_LO, FX_ACCENT, pulse);
                if (FX_CARD_BREATHE)
                    fad[bank * 16 + fill[c]] = FxLerp(unf[bank * 16 + fill[c]], 0x7FFF, pulse >> 2);
            }
        }
    }

    for (slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (FxSlotIsOurs(slot) && GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES, NULL) == SPECIES_NONE)
        {
            u8 bank = FxSlotBank(slot);
            u16 target = FxTint(FX_BG_LO + 2);

            for (c = 0; c < 3; c++)
            {
                fad[bank * 16 + fill[c]] = FxLerp(unf[bank * 16 + fill[c]], target, ghost + 4);
                fad[bank * 16 + outline[c]] = FxLerp(unf[bank * 16 + outline[c]], target, ghost + 4);
            }
        }
    }

    if (FX_PULSE)
        fad[2 * 16 + 15] = FxLerp(FX_ACCENT_LO, FX_ACCENT, pulse);
}

#define FX_CB2_SELF ((MainCallback)(0x0811EBA0 | 1))

void PartyFx_CB2_UpdatePartyMenu(void)
{
    u8 eva, t;

    FxUpdateGrid();
    t = FxFrames();
    RunTasks();

    if (gMain.callback2 != FX_CB2_SELF)
    {
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        AnimateSprites();
        BuildOamBuffer();
        DoScheduledBgTilemapCopiesToVram();
        UpdatePaletteFade();
        return;
    }

    FxUpdateIcons();
    if (FX_ENABLE_FLOAT && t >= FX_INTRO_END)
        FxIconFloat();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();

    if (!gPaletteFade.active && gPaletteFade.y == 0)
        FxWriteBackground();
    if (t < FX_INTRO_END)
        FxCardIntro(t);
    else if (!gPaletteFade.active && gPaletteFade.y == 0)
        FxCardEffects();

    eva = 9 + FxSin((u8)(gMain.vblankCounter2 * 2), 4);
    SetGpuReg(REG_OFFSET_BLDCNT, 0x0100 | 0x0200 | 0x0400 | 0x2000);
    SetGpuReg(REG_OFFSET_BLDALPHA, eva | ((16 - eva) << 8));
}
