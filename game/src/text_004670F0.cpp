/* 1 function from 0x004670F0 to 0x00468C30: one original object (its .data from 0x542A00: the screen's size, its .bss from 0x89A578). */
#include "common.h"
#include "layout.h"

/* Draws a quadrangle of a 16-bit texture onto a 16-bit surface (BltRotated draws a rotated or scaled
 * sprite with it; DrawQuadKeyed is the same with a colour key). */

/* A corner of the quad, in pixels: where it is drawn, and the texel it shows. */
struct QuadVertex {
    int x;              /* +0x00 */
    int y;              /* +0x04 */
    int u;              /* +0x08 the texture's column */
    int v;              /* +0x0C the texture's row */
};
LAYOUT_CHECK(QuadVertex, sizeof(QuadVertex) == 0x10 && OFFSET_IS(QuadVertex, v, 0x0C));

/* An edge being walked down a scanline at a time, all 16.16: x, u and v where it crosses the current line, and
 * what each changes by from one line to the next. */
struct QuadEdge {
    int x;              /* +0x00 */
    int dx;             /* +0x04 */
    int u;              /* +0x08 */
    int du;             /* +0x0C */
    int v;              /* +0x10 */
    int dv;             /* +0x14 */
    int pad_18[2];      /* +0x18 (never used) */
};
LAYOUT_CHECK(QuadEdge, sizeof(QuadEdge) == 0x20 && OFFSET_IS(QuadEdge, dx, 0x04) && OFFSET_IS(QuadEdge, u, 0x08) &&
             OFFSET_IS(QuadEdge, du, 0x0C) && OFFSET_IS(QuadEdge, v, 0x10) && OFFSET_IS(QuadEdge, dv, 0x14));

/* Its data, in the order the game has it. */
int g_quadClipRight = 640;   /* the clip rectangle's right (exclusive) */
int g_quadClipBottom = 480;   /* and bottom (exclusive) */

int g_quadTexBits = 0;     /* the texture's pixels */
int g_quadDestBits = 0;     /* the destination's pixels */
int g_quadRows1 = 0;     /* the scanlines left of the quad's first part (down to its second-highest corner) */
int g_quadRows2 = 0;     /* of its second part */
int g_quadRows3 = 0;     /* of its third part */
int g_quadSpanLeft = 0;     /* the pixels left on the current span */
int D_0089A590[4] = {0};  /* (nothing refers to it by its address) */
QuadVertex g_quadVerts[4] = {0};   /* the quad's corners, in drawing order */
int g_quadTexPitch = 0;     /* the texture's pitch, in bytes */
int g_quadEdges[32] = {0};   /* the edges being walked, four QuadEdges: [0] and [1] leave the top corner; [2]
                            * and [3] follow them below the next corners (which depends on the corners' order).
                            * (ints, not QuadEdge[4]: VC6 would align a struct array to 8, and the game has it at
                            * 0x89A5E4) */
int g_quadLine = 0;     /* the current scanline's first pixel */
int g_quadDestPitch = 0;     /* the destination's pitch, in bytes */
int g_quadClipLeft = 0;     /* the clip rectangle's left */
int g_quadClipTop = 0;     /* and top */
int D_0089A674 = 0;     /* (nothing refers to it by its address) */

/* Inline assembly indexes an array in bytes: these name its elements. */
#define VERTEX(i) g_quadVerts[(i) * TYPE QuadVertex]
/* (the edges are ints: their members' offsets spelled out, checked against QuadEdge below) */
#define EDGE_x 0x00
#define EDGE_dx 0x04
#define EDGE_u 0x08
#define EDGE_du 0x0C
#define EDGE_v 0x10
#define EDGE_dv 0x14
#define EDGE(i, m) g_quadEdges[(i) * TYPE QuadEdge + EDGE_##m]

/* The rasterizer (hand-written assembly in the game; its code as an __asm body). Its parameters, on the stack:
 * +0x08 the destination's pixels, +0x0C its pitch, +0x10 ... +0x2C the corners x0, y0 ... x3, y3, +0x30 the
 * texture's pixels, +0x34 its pitch, +0x38 ... +0x54 the corners' texels u0, v0 ... u3, v3. It
 * sorts the corners from the highest, rejects a quad that is off the clip rectangle or has no area, then draws
 * it in three parts, from one corner's scanline to the next one's below it, walking the two edges on either side
 * and drawing the span between them on each scanline, each pixel the texel at (u, v). */
__declspec(naked) void DrawQuad()
{
__asm {
  push ebp
  mov ebp, esp
  push ebx
  push esi
  push edi
  mov eax, dword ptr [ebp + 0x30]   ; the texture's pixels
  mov ecx, dword ptr [ebp + 8]   ; the destination's pixels
  mov edx, dword ptr [ebp + 0x34]   ; the texture's pitch
  mov dword ptr [g_quadTexBits], eax
  mov eax, dword ptr [ebp + 0xc]   ; the destination's pitch
  mov dword ptr [g_quadDestBits], ecx
  mov ecx, dword ptr [ebp + 0x10]   ; x0
  mov dword ptr [g_quadTexPitch], edx
  mov edx, dword ptr [ebp + 0x14]   ; y0
  mov dword ptr [g_quadDestPitch], eax
  mov eax, dword ptr [ebp + 0x38]   ; u0
  mov dword ptr VERTEX(0).x, ecx
  mov ecx, dword ptr [ebp + 0x3c]   ; v0
  mov dword ptr VERTEX(0).y, edx
  mov edx, dword ptr [ebp + 0x18]   ; x1
  mov dword ptr VERTEX(0).u, eax
  mov eax, dword ptr [ebp + 0x1c]   ; y1
  mov dword ptr VERTEX(0).v, ecx
  mov ecx, dword ptr [ebp + 0x40]   ; u1
  mov dword ptr VERTEX(1).x, edx
  mov edx, dword ptr [ebp + 0x44]   ; v1
  mov dword ptr VERTEX(1).y, eax
  mov eax, dword ptr [ebp + 0x20]   ; x2
  mov dword ptr VERTEX(1).u, ecx
  mov ecx, dword ptr [ebp + 0x24]   ; y2
  mov dword ptr VERTEX(1).v, edx
  mov edx, dword ptr [ebp + 0x48]   ; u2
  mov dword ptr VERTEX(2).x, eax
  mov eax, dword ptr [ebp + 0x4c]   ; v2
  mov dword ptr VERTEX(2).y, ecx
  mov ecx, dword ptr [ebp + 0x28]   ; x3
  mov dword ptr VERTEX(2).u, edx
  mov edx, dword ptr [ebp + 0x2c]   ; y3
  mov dword ptr VERTEX(2).v, eax
  mov eax, dword ptr [ebp + 0x50]   ; u3
  mov dword ptr VERTEX(3).x, ecx
  mov ecx, dword ptr [ebp + 0x54]   ; v3
  mov dword ptr VERTEX(3).y, edx
  mov dword ptr VERTEX(3).u, eax
  mov dword ptr VERTEX(3).v, ecx
; the corners turned until ebx is the highest; ecx, esi, edi the others in order round the quad
  pushad
  push offset L468bc1
  mov ebx, offset VERTEX(0)
  mov ecx, offset VERTEX(1)
  mov esi, offset VERTEX(2)
  mov edi, offset VERTEX(3)
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L4671e9
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L467213
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L467213
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  jmp L467213
L4671e9:
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L467213
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L467213
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L467213
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
; ecx made the corner left of the top one, edi the one right of it (by the slopes from the top)
L467213:
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub ebp, dword ptr [ebx]QuadVertex.y
  mov eax, dword ptr [ecx]QuadVertex.x
  sub eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  inc ebp
  cdq
  idiv ebp
  push eax
  mov ebp, dword ptr [edi]QuadVertex.y
  sub ebp, dword ptr [ebx]QuadVertex.y
  mov eax, dword ptr [edi]QuadVertex.x
  sub eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  inc ebp
  cdq
  idiv ebp
  pop ebp
  cmp ebp, eax
  js L46723d
  xchg ecx, edi
; the first scanline: the top corner's, or the clip rectangle's top
L46723d:
  mov eax, dword ptr [ebx]QuadVertex.y
  mov edx, dword ptr [g_quadClipTop]
  imul eax, dword ptr [g_quadDestPitch]
  imul edx, dword ptr [g_quadDestPitch]
  cmp eax, edx
  jns L46725a
  mov eax, edx
L46725a:
  add eax, dword ptr [g_quadDestBits]
  mov dword ptr [g_quadLine], eax
; nothing to draw: the quad is below, above, right or left of the clip rectangle, or has no height or width
  mov edx, dword ptr [ebx]QuadVertex.y
  cmp edx, dword ptr [g_quadClipBottom]
  jns L4672c8
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L46727b
  mov eax, dword ptr [esi]QuadVertex.y
L46727b:
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L467283
  mov eax, dword ptr [edi]QuadVertex.y
L467283:
  cmp eax, dword ptr [g_quadClipTop]
  js L4672c8
  cmp eax, edx
  je L4672c8
  mov eax, dword ptr [ebx]QuadVertex.x
  mov edx, dword ptr [ecx]QuadVertex.x
  cmp eax, edx
  js L467298
  xchg eax, edx
L467298:
  mov ebp, dword ptr [esi]QuadVertex.x
  cmp eax, ebp
  js L4672a0
  mov eax, ebp
L4672a0:
  cmp edx, ebp
  jns L4672a6
  mov edx, ebp
L4672a6:
  mov ebp, dword ptr [edi]QuadVertex.x
  cmp eax, ebp
  js L4672ae
  mov eax, ebp
L4672ae:
  cmp edx, ebp
  jns L4672b4
  mov edx, ebp
L4672b4:
  cmp eax, dword ptr [g_quadClipRight]
  jns L4672c8
  cmp edx, dword ptr [g_quadClipLeft]
  js L4672c8
  cmp eax, edx
  jne L4672c9
L4672c8:
  ret
; four cases, by the order of the other corners from the top: ecx, esi, edi (here); ecx, edi, esi (L467916);
; edi, ecx, esi (L467f4b); edi, esi, ecx (L46858c)
L4672c9:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L467f4b
  mov eax, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L467916
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L4672f4
  mov eax, dword ptr [g_quadClipBottom]
L4672f4:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467302
  mov ebp, dword ptr [g_quadClipTop]
L467302:
  sub eax, ebp
  jns L467308
  xor eax, eax
L467308:
  mov dword ptr [g_quadRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467320
  mov eax, dword ptr [g_quadClipBottom]
L467320:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L46732e
  mov ebp, dword ptr [g_quadClipTop]
L46732e:
  sub eax, ebp
  jns L467334
  xor eax, eax
L467334:
  mov dword ptr [g_quadRows2], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L46734c
  mov eax, dword ptr [g_quadClipBottom]
L46734c:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L46735a
  mov ebp, dword ptr [g_quadClipTop]
L46735a:
  sub eax, ebp
  jns L467360
  xor eax, eax
L467360:
  mov dword ptr [g_quadRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0, x), eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L4673f3
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0, u), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0, v), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L4673f3
  mov eax, dword ptr EDGE(0, dx)
  imul eax, ebp
  add dword ptr EDGE(0, x), eax
  mov eax, dword ptr EDGE(0, du)
  imul eax, ebp
  add dword ptr EDGE(0, u), eax
  mov eax, dword ptr EDGE(0, dv)
  imul eax, ebp
  add dword ptr EDGE(0, v), eax
L4673f3:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1, x), eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L467481
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1, u), eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1, v), eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L467481
  mov eax, dword ptr EDGE(1, dx)
  imul eax, ebp
  add dword ptr EDGE(1, x), eax
  mov eax, dword ptr EDGE(1, du)
  imul eax, ebp
  add dword ptr EDGE(1, u), eax
  mov eax, dword ptr EDGE(1, dv)
  imul eax, ebp
  add dword ptr EDGE(1, v), eax
L467481:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L46750f
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dx), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, du), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L46750f
  mov eax, dword ptr EDGE(2, dx)
  imul eax, ebp
  add dword ptr EDGE(2, x), eax
  mov eax, dword ptr EDGE(2, du)
  imul eax, ebp
  add dword ptr EDGE(2, u), eax
  mov eax, dword ptr EDGE(2, dv)
  imul eax, ebp
  add dword ptr EDGE(2, v), eax
L46750f:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3, x), eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L46759d
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dx), eax
  mov eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3, u), eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, du), eax
  mov eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3, v), eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L46759d
  mov eax, dword ptr EDGE(3, dx)
  imul eax, ebp
  add dword ptr EDGE(3, x), eax
  mov eax, dword ptr EDGE(3, du)
  imul eax, ebp
  add dword ptr EDGE(3, u), eax
  mov eax, dword ptr EDGE(3, dv)
  imul eax, ebp
  add dword ptr EDGE(3, v), eax
; the first part's scanlines, then the second's and the third's: the edges stepped, the span clipped and drawn
L46759d:
  cmp dword ptr [g_quadRows1], 0
  jle L4676c5
L4675aa:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L4676ae
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L467662
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L467662:
  cmp ecx, dword ptr [g_quadClipRight]
  js L467670
  mov ecx, dword ptr [g_quadClipRight]
L467670:
  sub ecx, edi
  jle L4676ae
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L467682:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L467682
L4676ae:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows1]
  jne L4675aa
L4676c5:
  cmp dword ptr [g_quadRows2], 0
  jle L4677ed
L4676d2:
  mov edi, dword ptr EDGE(2, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(2, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(2, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(2, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(2, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(2, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(2, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(2, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L4677d6
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L46778a
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L46778a:
  cmp ecx, dword ptr [g_quadClipRight]
  js L467798
  mov ecx, dword ptr [g_quadClipRight]
L467798:
  sub ecx, edi
  jle L4677d6
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L4677aa:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L4677aa
L4677d6:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows2]
  jne L4676d2
L4677ed:
  cmp dword ptr [g_quadRows3], 0
  jle L467915
L4677fa:
  mov edi, dword ptr EDGE(3, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(3, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(3, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(3, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(3, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(3, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(3, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(3, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(3, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L4678fe
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L4678b2
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L4678b2:
  cmp ecx, dword ptr [g_quadClipRight]
  js L4678c0
  mov ecx, dword ptr [g_quadClipRight]
L4678c0:
  sub ecx, edi
  jle L4678fe
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L4678d2:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L4678d2
L4678fe:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows3]
  jne L4677fa
L467915:
  ret
L467916:
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467929
  mov eax, dword ptr [g_quadClipBottom]
L467929:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467937
  mov ebp, dword ptr [g_quadClipTop]
L467937:
  sub eax, ebp
  jns L46793d
  xor eax, eax
L46793d:
  mov dword ptr [g_quadRows1], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467955
  mov eax, dword ptr [g_quadClipBottom]
L467955:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467963
  mov ebp, dword ptr [g_quadClipTop]
L467963:
  sub eax, ebp
  jns L467969
  xor eax, eax
L467969:
  mov dword ptr [g_quadRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467981
  mov eax, dword ptr [g_quadClipBottom]
L467981:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L46798f
  mov ebp, dword ptr [g_quadClipTop]
L46798f:
  sub eax, ebp
  jns L467995
  xor eax, eax
L467995:
  mov dword ptr [g_quadRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0, x), eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L467a28
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0, u), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0, v), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L467a28
  mov eax, dword ptr EDGE(0, dx)
  imul eax, ebp
  add dword ptr EDGE(0, x), eax
  mov eax, dword ptr EDGE(0, du)
  imul eax, ebp
  add dword ptr EDGE(0, u), eax
  mov eax, dword ptr EDGE(0, dv)
  imul eax, ebp
  add dword ptr EDGE(0, v), eax
L467a28:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1, x), eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L467ab6
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1, u), eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1, v), eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L467ab6
  mov eax, dword ptr EDGE(1, dx)
  imul eax, ebp
  add dword ptr EDGE(1, x), eax
  mov eax, dword ptr EDGE(1, du)
  imul eax, ebp
  add dword ptr EDGE(1, u), eax
  mov eax, dword ptr EDGE(1, dv)
  imul eax, ebp
  add dword ptr EDGE(1, v), eax
L467ab6:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L467b44
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dx), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, du), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L467b44
  mov eax, dword ptr EDGE(2, dx)
  imul eax, ebp
  add dword ptr EDGE(2, x), eax
  mov eax, dword ptr EDGE(2, du)
  imul eax, ebp
  add dword ptr EDGE(2, u), eax
  mov eax, dword ptr EDGE(2, dv)
  imul eax, ebp
  add dword ptr EDGE(2, v), eax
L467b44:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L467bd2
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dx), eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, du), eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L467bd2
  mov eax, dword ptr EDGE(3, dx)
  imul eax, ebp
  add dword ptr EDGE(3, x), eax
  mov eax, dword ptr EDGE(3, du)
  imul eax, ebp
  add dword ptr EDGE(3, u), eax
  mov eax, dword ptr EDGE(3, dv)
  imul eax, ebp
  add dword ptr EDGE(3, v), eax
L467bd2:
  cmp dword ptr [g_quadRows1], 0
  jle L467cfa
L467bdf:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L467ce3
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L467c97
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L467c97:
  cmp ecx, dword ptr [g_quadClipRight]
  js L467ca5
  mov ecx, dword ptr [g_quadClipRight]
L467ca5:
  sub ecx, edi
  jle L467ce3
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L467cb7:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L467cb7
L467ce3:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows1]
  jne L467bdf
L467cfa:
  cmp dword ptr [g_quadRows2], 0
  jle L467e22
L467d07:
  mov edi, dword ptr EDGE(2, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(2, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(2, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(2, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(2, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(2, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(2, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(2, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L467e0b
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L467dbf
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L467dbf:
  cmp ecx, dword ptr [g_quadClipRight]
  js L467dcd
  mov ecx, dword ptr [g_quadClipRight]
L467dcd:
  sub ecx, edi
  jle L467e0b
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L467ddf:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L467ddf
L467e0b:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows2]
  jne L467d07
L467e22:
  cmp dword ptr [g_quadRows3], 0
  jle L467f4a
L467e2f:
  mov edi, dword ptr EDGE(2, dx)
  mov ecx, dword ptr EDGE(3, dx)
  add dword ptr EDGE(2, x), edi
  add dword ptr EDGE(3, x), ecx
  mov edi, dword ptr EDGE(2, x)
  mov ecx, dword ptr EDGE(3, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2, du)
  mov esi, dword ptr EDGE(3, du)
  mov edx, dword ptr EDGE(2, dv)
  mov ebp, dword ptr EDGE(3, dv)
  add dword ptr EDGE(2, u), ebx
  add dword ptr EDGE(3, u), esi
  add dword ptr EDGE(2, v), edx
  add dword ptr EDGE(3, v), ebp
  mov ebx, dword ptr EDGE(2, u)
  mov esi, dword ptr EDGE(3, u)
  mov edx, dword ptr EDGE(2, v)
  mov ebp, dword ptr EDGE(3, v)
  sub ecx, edi
  jle L467f33
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(3, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L467ee7
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L467ee7:
  cmp ecx, dword ptr [g_quadClipRight]
  js L467ef5
  mov ecx, dword ptr [g_quadClipRight]
L467ef5:
  sub ecx, edi
  jle L467f33
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L467f07:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L467f07
L467f33:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows3]
  jne L467e2f
L467f4a:
  ret
L467f4b:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L46858c
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467f6a
  mov eax, dword ptr [g_quadClipBottom]
L467f6a:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467f78
  mov ebp, dword ptr [g_quadClipTop]
L467f78:
  sub eax, ebp
  jns L467f7e
  xor eax, eax
L467f7e:
  mov dword ptr [g_quadRows1], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467f96
  mov eax, dword ptr [g_quadClipBottom]
L467f96:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467fa4
  mov ebp, dword ptr [g_quadClipTop]
L467fa4:
  sub eax, ebp
  jns L467faa
  xor eax, eax
L467faa:
  mov dword ptr [g_quadRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L467fc2
  mov eax, dword ptr [g_quadClipBottom]
L467fc2:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L467fd0
  mov ebp, dword ptr [g_quadClipTop]
L467fd0:
  sub eax, ebp
  jns L467fd6
  xor eax, eax
L467fd6:
  mov dword ptr [g_quadRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0, x), eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L468069
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0, u), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0, v), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L468069
  mov eax, dword ptr EDGE(0, dx)
  imul eax, ebp
  add dword ptr EDGE(0, x), eax
  mov eax, dword ptr EDGE(0, du)
  imul eax, ebp
  add dword ptr EDGE(0, u), eax
  mov eax, dword ptr EDGE(0, dv)
  imul eax, ebp
  add dword ptr EDGE(0, v), eax
L468069:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1, x), eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L4680f7
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1, u), eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1, v), eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L4680f7
  mov eax, dword ptr EDGE(1, dx)
  imul eax, ebp
  add dword ptr EDGE(1, x), eax
  mov eax, dword ptr EDGE(1, du)
  imul eax, ebp
  add dword ptr EDGE(1, u), eax
  mov eax, dword ptr EDGE(1, dv)
  imul eax, ebp
  add dword ptr EDGE(1, v), eax
L4680f7:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L468185
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dx), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, du), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L468185
  mov eax, dword ptr EDGE(2, dx)
  imul eax, ebp
  add dword ptr EDGE(2, x), eax
  mov eax, dword ptr EDGE(2, du)
  imul eax, ebp
  add dword ptr EDGE(2, u), eax
  mov eax, dword ptr EDGE(2, dv)
  imul eax, ebp
  add dword ptr EDGE(2, v), eax
L468185:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L468213
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dx), eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, du), eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L468213
  mov eax, dword ptr EDGE(3, dx)
  imul eax, ebp
  add dword ptr EDGE(3, x), eax
  mov eax, dword ptr EDGE(3, du)
  imul eax, ebp
  add dword ptr EDGE(3, u), eax
  mov eax, dword ptr EDGE(3, dv)
  imul eax, ebp
  add dword ptr EDGE(3, v), eax
L468213:
  cmp dword ptr [g_quadRows1], 0
  jle L46833b
L468220:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L468324
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L4682d8
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L4682d8:
  cmp ecx, dword ptr [g_quadClipRight]
  js L4682e6
  mov ecx, dword ptr [g_quadClipRight]
L4682e6:
  sub ecx, edi
  jle L468324
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L4682f8:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L4682f8
L468324:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows1]
  jne L468220
L46833b:
  cmp dword ptr [g_quadRows2], 0
  jle L468463
L468348:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(3, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(3, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(3, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(3, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(3, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(3, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(3, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(3, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(3, v)
  sub ecx, edi
  jle L46844c
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(3, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L468400
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L468400:
  cmp ecx, dword ptr [g_quadClipRight]
  js L46840e
  mov ecx, dword ptr [g_quadClipRight]
L46840e:
  sub ecx, edi
  jle L46844c
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L468420:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L468420
L46844c:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows2]
  jne L468348
L468463:
  cmp dword ptr [g_quadRows3], 0
  jle L46858b
L468470:
  mov edi, dword ptr EDGE(2, dx)
  mov ecx, dword ptr EDGE(3, dx)
  add dword ptr EDGE(2, x), edi
  add dword ptr EDGE(3, x), ecx
  mov edi, dword ptr EDGE(2, x)
  mov ecx, dword ptr EDGE(3, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2, du)
  mov esi, dword ptr EDGE(3, du)
  mov edx, dword ptr EDGE(2, dv)
  mov ebp, dword ptr EDGE(3, dv)
  add dword ptr EDGE(2, u), ebx
  add dword ptr EDGE(3, u), esi
  add dword ptr EDGE(2, v), edx
  add dword ptr EDGE(3, v), ebp
  mov ebx, dword ptr EDGE(2, u)
  mov esi, dword ptr EDGE(3, u)
  mov edx, dword ptr EDGE(2, v)
  mov ebp, dword ptr EDGE(3, v)
  sub ecx, edi
  jle L468574
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(3, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L468528
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L468528:
  cmp ecx, dword ptr [g_quadClipRight]
  js L468536
  mov ecx, dword ptr [g_quadClipRight]
L468536:
  sub ecx, edi
  jle L468574
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L468548:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L468548
L468574:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows3]
  jne L468470
L46858b:
  ret
L46858c:
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L46859f
  mov eax, dword ptr [g_quadClipBottom]
L46859f:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L4685ad
  mov ebp, dword ptr [g_quadClipTop]
L4685ad:
  sub eax, ebp
  jns L4685b3
  xor eax, eax
L4685b3:
  mov dword ptr [g_quadRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L4685cb
  mov eax, dword ptr [g_quadClipBottom]
L4685cb:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L4685d9
  mov ebp, dword ptr [g_quadClipTop]
L4685d9:
  sub eax, ebp
  jns L4685df
  xor eax, eax
L4685df:
  mov dword ptr [g_quadRows2], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadClipBottom]
  js L4685f7
  mov eax, dword ptr [g_quadClipBottom]
L4685f7:
  cmp ebp, dword ptr [g_quadClipTop]
  jns L468605
  mov ebp, dword ptr [g_quadClipTop]
L468605:
  sub eax, ebp
  jns L46860b
  xor eax, eax
L46860b:
  mov dword ptr [g_quadRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0, x), eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46869e
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0, u), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0, v), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46869e
  mov eax, dword ptr EDGE(0, dx)
  imul eax, ebp
  add dword ptr EDGE(0, x), eax
  mov eax, dword ptr EDGE(0, du)
  imul eax, ebp
  add dword ptr EDGE(0, u), eax
  mov eax, dword ptr EDGE(0, dv)
  imul eax, ebp
  add dword ptr EDGE(0, v), eax
L46869e:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1, x), eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46872c
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dx), eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1, u), eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, du), eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1, v), eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46872c
  mov eax, dword ptr EDGE(1, dx)
  imul eax, ebp
  add dword ptr EDGE(1, x), eax
  mov eax, dword ptr EDGE(1, du)
  imul eax, ebp
  add dword ptr EDGE(1, u), eax
  mov eax, dword ptr EDGE(1, dv)
  imul eax, ebp
  add dword ptr EDGE(1, v), eax
L46872c:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2, x), eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L4687ba
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dx), eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2, u), eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, du), eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2, v), eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L4687ba
  mov eax, dword ptr EDGE(2, dx)
  imul eax, ebp
  add dword ptr EDGE(2, x), eax
  mov eax, dword ptr EDGE(2, du)
  imul eax, ebp
  add dword ptr EDGE(2, u), eax
  mov eax, dword ptr EDGE(2, dv)
  imul eax, ebp
  add dword ptr EDGE(2, v), eax
L4687ba:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3, x), eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L468848
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dx), eax
  mov eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3, u), eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, du), eax
  mov eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3, v), eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3, dv), eax
  mov ebp, dword ptr [g_quadClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L468848
  mov eax, dword ptr EDGE(3, dx)
  imul eax, ebp
  add dword ptr EDGE(3, x), eax
  mov eax, dword ptr EDGE(3, du)
  imul eax, ebp
  add dword ptr EDGE(3, u), eax
  mov eax, dword ptr EDGE(3, dv)
  imul eax, ebp
  add dword ptr EDGE(3, v), eax
L468848:
  cmp dword ptr [g_quadRows1], 0
  jle L468970
L468855:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(1, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(1, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(1, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(1, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(1, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(1, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(1, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(1, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(1, v)
  sub ecx, edi
  jle L468959
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(1, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L46890d
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L46890d:
  cmp ecx, dword ptr [g_quadClipRight]
  js L46891b
  mov ecx, dword ptr [g_quadClipRight]
L46891b:
  sub ecx, edi
  jle L468959
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L46892d:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L46892d
L468959:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows1]
  jne L468855
L468970:
  cmp dword ptr [g_quadRows2], 0
  jle L468a98
L46897d:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(2, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(2, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(2, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(2, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(2, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(2, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(2, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(2, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(2, v)
  sub ecx, edi
  jle L468a81
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(2, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L468a35
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L468a35:
  cmp ecx, dword ptr [g_quadClipRight]
  js L468a43
  mov ecx, dword ptr [g_quadClipRight]
L468a43:
  sub ecx, edi
  jle L468a81
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L468a55:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L468a55
L468a81:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows2]
  jne L46897d
L468a98:
  cmp dword ptr [g_quadRows3], 0
  jle L468bc0
L468aa5:
  mov edi, dword ptr EDGE(0, dx)
  mov ecx, dword ptr EDGE(3, dx)
  add dword ptr EDGE(0, x), edi
  add dword ptr EDGE(3, x), ecx
  mov edi, dword ptr EDGE(0, x)
  mov ecx, dword ptr EDGE(3, x)
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0, du)
  mov esi, dword ptr EDGE(3, du)
  mov edx, dword ptr EDGE(0, dv)
  mov ebp, dword ptr EDGE(3, dv)
  add dword ptr EDGE(0, u), ebx
  add dword ptr EDGE(3, u), esi
  add dword ptr EDGE(0, v), edx
  add dword ptr EDGE(3, v), ebp
  mov ebx, dword ptr EDGE(0, u)
  mov esi, dword ptr EDGE(3, u)
  mov edx, dword ptr EDGE(0, v)
  mov ebp, dword ptr EDGE(3, v)
  sub ecx, edi
  jle L468ba9
  push edx
  sub esi, ebx
  sub ebp, edx
  mov eax, esi
  cdq
  idiv ecx
  mov esi, eax
  mov eax, ebp
  cdq
  idiv ecx
  mov ebp, eax
  pop edx
  mov ecx, dword ptr EDGE(3, x)
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadClipLeft]
  jns L468b5d
  mov eax, dword ptr [g_quadClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadClipLeft]
L468b5d:
  cmp ecx, dword ptr [g_quadClipRight]
  js L468b6b
  mov ecx, dword ptr [g_quadClipRight]
L468b6b:
  sub ecx, edi
  jle L468ba9
  add edi, edi
  add edi, dword ptr [g_quadLine]
  mov dword ptr [g_quadSpanLeft], ecx
L468b7d:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  dec dword ptr [g_quadSpanLeft]
  stosw
  jne L468b7d
L468ba9:
  mov eax, dword ptr [g_quadDestPitch]
  add dword ptr [g_quadLine], eax
  dec dword ptr [g_quadRows3]
  jne L468aa5
L468bc0:
  ret
; (the return address pushed at the start: every ret above comes here)
L468bc1:
  popad
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}
