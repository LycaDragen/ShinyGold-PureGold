#ifndef GUARD_POKEDEX_AREA_MARKERS_H
#define GUARD_POKEDEX_AREA_MARKERS_H

void GetAreaMarkerSubsprite(s32 i, s32 dexArea, struct Subsprite * subsprites);
// Pure Gold: Johto area map markers
#define MARKER_CIRCULAR 0
#define MARKER_SMALL_H  1
#define MARKER_SMALL_V  2
void GetAreaMarkerSubspriteXY(s32 i, s32 shape, s32 x, s32 y, struct Subsprite * subsprites);
void DestroyPokedexAreaMarkers(u8 taskId);
u8 CreatePokedexAreaMarkers(u16 species, u16 tilesTag, u8 palIdx, u8 y);
u8 GetNumPokedexAreaMarkers(u8 taskId);

#endif //GUARD_POKEDEX_AREA_MARKERS_H
