#pragma once

struct FxThemeEntry { u16 idx; u16 color; };
static const struct FxThemeEntry sFxTheme[] =
{
    {   0, 0x0880 },
    {  17, 0x0440 },
    {  18, 0x10E2 },
    {  19, 0x21C4 },
    {  31, 0x31BA },
    {  33, 0x0440 },
    {  34, 0x10E2 },
    {  35, 0x21C4 },
    {  47, 0x469F },
    {  49, 0x43D5 },
    {  50, 0x08A1 },
    {  52, 0x276D },
    {  53, 0x1AA8 },
    {  54, 0x11C4 },
    {  55, 0x276D },
    {  56, 0x11C4 },
    {  65, 0x6BD4 },
    {  68, 0x574B },
    {  69, 0x3E66 },
    {  70, 0x2983 },
    {  71, 0x574B },
    {  72, 0x2983 },
    {  81, 0x5B1F },
    {  84, 0x3A1C },
    {  85, 0x2536 },
    {  86, 0x148F },
    {  87, 0x3A1C },
    {  88, 0x148F },
    {  97, 0x7FFF },
    { 100, 0x2B9E },
    { 101, 0x16BA },
    { 102, 0x0DD4 },
    { 103, 0x7FFF },
    { 104, 0x7FFF },
    { 116, 0x37F3 },
    { 117, 0x236D },
    { 118, 0x1687 },
    { 132, 0x6BF1 },
    { 133, 0x534A },
    { 134, 0x3A65 },
    { 148, 0x52DF },
    { 149, 0x35DD },
    { 150, 0x2117 },
    { 161, 0x4BFF },
    { 167, 0x4BFF },
    { 168, 0x4BFF },
    { 177, 0x7FFF },
    { 178, 0x0CE1 },
    { 183, 0x2A67 },
};

#define FX_ACCENT 0x7FFF
#define FX_ACCENT_LO 0x4F93
#define FX_BG_LO 3
#define FX_BG_HI 9
#define FX_TINT_R 2
#define FX_TINT_G 8
#define FX_TINT_B 4

extern const u32 fxRayTiles[512];
extern const u32 fxTitleTiles[88];
extern const u32 fxChevronTiles[256];
extern const u32 fxGridTiles[512];
extern const u16 fxRayHealthyPal[16];
extern const u16 fxRayLowPal[16];
extern const u16 fxRayFaintPal[16];
