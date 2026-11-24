/* Compile-time checks of a structure's layout, so a struct can't drift from the game's offsets unnoticed. Visual C++
 * 6 has no static_assert: a typedef of an array of -1 chars is an error (C2118, "negative subscript").
 *
 *     LAYOUT_CHECK(CGameTask, sizeof(CGameTask) == 0x1C && OFFSET_IS(CGameTask, data, 0x14));
 *
 * One check per struct (each adds one name, T_layout_check, to the file; the compiler numbers names, and a few of its
 * choices depend on those numbers, so the fewer the better). Macros only: including this adds no names. */
#ifndef LAYOUT_H
#define LAYOUT_H

#define OFFSET_OF(T, m) ((unsigned)&((T*)0)->m)
#define OFFSET_IS(T, m, off) (OFFSET_OF(T, m) == (off))
#define LAYOUT_CHECK(T, cond) typedef char T##_layout_check[(cond) ? 1 : -1]

#endif
