// Generated together with the tileset art (metatile ids depend on it).
struct CableTile
{
    u8 x;
    u8 y;
    u16 metatile;
};

static const struct CableTile sCityCable[] =
{
    {8, 6, 0x3B2},
    {8, 7, 0x3B2},
    {8, 8, 0x3B3},
    {9, 8, 0x3B4},
    {10, 8, 0x3B5},
    {11, 8, 0x3B5},
    {12, 8, 0x3B5},
    {13, 8, 0x3B5},
    {14, 8, 0x3B4},
    {15, 8, 0x3B4},
    {16, 8, 0x3B4},
    {17, 8, 0x3B4},
    {18, 8, 0x3B4},
    {19, 8, 0x3B5},
    {20, 8, 0x3B5},
    {21, 8, 0x3B5},
    {22, 8, 0x3B6},
    {22, 7, 0x3B7},
    {22, 6, 0x3B7},
};

// The last three are the hand cranks.
static const struct CableTile sGymCable[] =
{
    {8, 9, 0x275},
    {7, 9, 0x275},
    {6, 9, 0x275},
    {5, 9, 0x276},
    {5, 10, 0x277},
    {5, 11, 0x277},
    {5, 12, 0x278},
    {5, 13, 0x277},
    {5, 14, 0x277},
    {5, 15, 0x277},
    {5, 16, 0x278},
    {5, 17, 0x277},
    {5, 18, 0x277},
    {5, 19, 0x277},
    {1, 12, 0x275},
    {2, 12, 0x275},
    {3, 12, 0x275},
    {4, 12, 0x275},
    {1, 16, 0x275},
    {2, 16, 0x275},
    {3, 16, 0x275},
    {4, 16, 0x275},
    {5, 8, 0x277},
    {5, 7, 0x277},
    {5, 6, 0x277},
    {5, 5, 0x277},
    {5, 4, 0x277},
    {9, 9, 0x279 | MAPGRID_IMPASSABLE},
    {0, 12, 0x27A | MAPGRID_IMPASSABLE},
    {0, 16, 0x27A | MAPGRID_IMPASSABLE},
};

// Rail, wall with rope, wall, wall, wall with rope, rail: six ids each, one per
// 8 pixels of travel. The second row is the same shaft further from the lamps.
static const u16 sShaftColumns[2][6] =
{
    {0x27B, 0x281, 0x287, 0x28D, 0x293, 0x299},
    {0x29F, 0x2A5, 0x2AB, 0x2B1, 0x2B7, 0x2BD},
};
