/* 2 functions from 0x00468BD0 to 0x0046A5A0: one original object (its .data from 0x542A08: the screen's size, its .bss from 0x89A678). */
#include "common.h"
#include "layout.h"

/* Fills a quadrangle of a 16-bit surface with one colour (DrawPoly draws an effect's quad with it).
 * The game's rasterizer is hand-written assembly (FillQuadRaster), the textured one's code (DrawQuad) with the
 * texel read replaced by the colour: it still steps the texture coordinates, which nothing reads. */

/* A corner of the quad, in pixels: where it is drawn, and (for the textured rasterizers) the texel it shows. */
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
LAYOUT_CHECK(QuadEdge, sizeof(QuadEdge) == 0x20 && OFFSET_IS(QuadEdge, dv, 0x14));

/* Its data, in the order the game has it. */
int g_quadFillClipRight = 640;   /* the clip rectangle's right (exclusive) */
int g_quadFillClipBottom = 480;   /* and bottom (exclusive) */

int g_quadFillTexBits = 0;     /* the texture's pixels (the destination's: never read) */
int g_quadFillDestBits = 0;     /* the destination's pixels */
int g_quadFillRows1 = 0;     /* the scanlines left of the quad's first part (down to its second-highest corner) */
int g_quadFillRows2 = 0;     /* of its second part */
int g_quadFillRows3 = 0;     /* of its third part */
int g_quadFillSpanLeft = 0;     /* the pixels left on the current span */
int D_0089A690[4] = {0};  /* (nothing refers to it by its address) */
QuadVertex g_quadFillVerts[4] = {0};   /* the quad's corners, in drawing order */
int g_quadFillTexPitch = 0;     /* the texture's pitch, in bytes (never read) */
int g_quadFillColor = 0;     /* the colour (its low 16 bits) */
QuadEdge g_quadFillEdges[4] = {0};     /* the edges being walked: [0] and [1] leave the top corner; [2] and [3] follow
                                   * them below the next corners (which depends on the corners' order) */
int g_quadFillLine = 0;     /* the current scanline's first pixel */
int g_quadFillDestPitch = 0;     /* the destination's pitch, in bytes */
int g_quadFillClipLeft = 0;     /* the clip rectangle's left */
int g_quadFillClipTop = 0;     /* and top */

/* Inline assembly indexes an array in bytes: these name its elements. */
#define VERTEX(i) g_quadFillVerts[(i) * TYPE QuadVertex]
#define EDGE(i) g_quadFillEdges[(i) * TYPE QuadEdge]

/* Fills the quad (x0,y0)-(x1,y1)-(x2,y2)-(x3,y3) of the 16-bit surface at bits (pitch bytes a row) with color,
 * clipped to the screen. The rasterizer takes a texture as well: this passes the surface and the corners again. */
void FillQuad(char* bits, int pitch, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int color)
{
    void FillQuadRaster(...);
    FillQuadRaster(bits, pitch, x0, y0, x1, y1, x2, y2, x3, y3,
                  bits, pitch, x0, y0, x1, y1, x2, y2, x3, y3,
                  color);
}

/* The game's rasterizer (hand-written assembly; its code as an __asm body). Its parameters, on the stack:
 * +0x08 the destination's pixels, +0x0C its pitch, +0x10 ... +0x2C the corners x0, y0 ... x3, y3, +0x30 the
 * texture's pixels, +0x34 its pitch, +0x38 ... +0x54 the corners' texels u0, v0 ... u3, v3, +0x58 the colour.
 * It sorts the corners from the highest, rejects a quad that is off the clip rectangle or has no area, then fills
 * it in three parts, from one corner's scanline to the next one's below it, walking the two edges on either side and filling
 * the span between them on each scanline. */
__declspec(naked) void FillQuadRaster()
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
  mov dword ptr [g_quadFillTexBits], eax
  mov eax, dword ptr [ebp + 0xc]   ; the destination's pitch
  mov dword ptr [g_quadFillDestBits], ecx
  mov cx, word ptr [ebp + 0x58]   ; the colour
  mov dword ptr [g_quadFillTexPitch], edx
  mov edx, dword ptr [ebp + 0x10]   ; x0
  mov dword ptr [g_quadFillDestPitch], eax
  mov eax, dword ptr [ebp + 0x14]   ; y0
  mov word ptr [g_quadFillColor], cx
  mov ecx, dword ptr [ebp + 0x38]   ; u0
  mov dword ptr VERTEX(0).x, edx
  mov edx, dword ptr [ebp + 0x3c]   ; v0
  mov dword ptr VERTEX(0).y, eax
  mov eax, dword ptr [ebp + 0x18]   ; x1
  mov dword ptr VERTEX(0).u, ecx
  mov ecx, dword ptr [ebp + 0x1c]   ; y1
  mov dword ptr VERTEX(0).v, edx
  mov edx, dword ptr [ebp + 0x40]   ; u1
  mov dword ptr VERTEX(1).x, eax
  mov eax, dword ptr [ebp + 0x44]   ; v1
  mov dword ptr VERTEX(1).y, ecx
  mov ecx, dword ptr [ebp + 0x20]   ; x2
  mov dword ptr VERTEX(1).u, edx
  mov edx, dword ptr [ebp + 0x24]   ; y2
  mov dword ptr VERTEX(1).v, eax
  mov eax, dword ptr [ebp + 0x48]   ; u2
  mov dword ptr VERTEX(2).x, ecx
  mov ecx, dword ptr [ebp + 0x4c]   ; v2
  mov dword ptr VERTEX(2).y, edx
  mov edx, dword ptr [ebp + 0x28]   ; x3
  mov dword ptr VERTEX(2).u, eax
  mov eax, dword ptr [ebp + 0x2c]   ; y3
  mov dword ptr VERTEX(2).v, ecx
  mov ecx, dword ptr [ebp + 0x50]   ; u3
  mov dword ptr VERTEX(3).x, edx
  mov edx, dword ptr [ebp + 0x54]   ; v3
  mov dword ptr VERTEX(3).y, eax
  mov dword ptr VERTEX(3).u, ecx
  mov dword ptr VERTEX(3).v, edx
; the corners turned until ebx is the highest; ecx, esi, edi the others in order round the quad
  pushad
  push offset L46a58c
  mov ebx, offset VERTEX(0)
  mov ecx, offset VERTEX(1)
  mov esi, offset VERTEX(2)
  mov edi, offset VERTEX(3)
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L468d34
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L468d5e
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L468d5e
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  jmp L468d5e
L468d34:
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L468d5e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L468d5e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L468d5e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
; ecx made the corner left of the top one, edi the one right of it (by the slopes from the top)
L468d5e:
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
  js L468d88
  xchg ecx, edi
; the first scanline: the top corner's, or the clip rectangle's top
L468d88:
  mov eax, dword ptr [ebx]QuadVertex.y
  mov edx, dword ptr [g_quadFillClipTop]
  imul eax, dword ptr [g_quadFillDestPitch]
  imul edx, dword ptr [g_quadFillDestPitch]
  cmp eax, edx
  jns L468da5
  mov eax, edx
L468da5:
  add eax, dword ptr [g_quadFillDestBits]
  mov dword ptr [g_quadFillLine], eax
; nothing to draw: the quad is below, above, right or left of the clip rectangle, or has no height or width
  mov edx, dword ptr [ebx]QuadVertex.y
  cmp edx, dword ptr [g_quadFillClipBottom]
  jns L468e13
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L468dc6
  mov eax, dword ptr [esi]QuadVertex.y
L468dc6:
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L468dce
  mov eax, dword ptr [edi]QuadVertex.y
L468dce:
  cmp eax, dword ptr [g_quadFillClipTop]
  js L468e13
  cmp eax, edx
  je L468e13
  mov eax, dword ptr [ebx]QuadVertex.x
  mov edx, dword ptr [ecx]QuadVertex.x
  cmp eax, edx
  js L468de3
  xchg eax, edx
L468de3:
  mov ebp, dword ptr [esi]QuadVertex.x
  cmp eax, ebp
  js L468deb
  mov eax, ebp
L468deb:
  cmp edx, ebp
  jns L468df1
  mov edx, ebp
L468df1:
  mov ebp, dword ptr [edi]QuadVertex.x
  cmp eax, ebp
  js L468df9
  mov eax, ebp
L468df9:
  cmp edx, ebp
  jns L468dff
  mov edx, ebp
L468dff:
  cmp eax, dword ptr [g_quadFillClipRight]
  jns L468e13
  cmp edx, dword ptr [g_quadFillClipLeft]
  js L468e13
  cmp eax, edx
  jne L468e14
L468e13:
  ret
; four cases, by the order of the other corners from the top: ecx, esi, edi (here); ecx, edi, esi (L469401);
; edi, ecx, esi (L4699d6); edi, esi, ecx (L469fb7)
L468e14:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L4699d6
  mov eax, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L469401
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L468e3f
  mov eax, dword ptr [g_quadFillClipBottom]
L468e3f:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L468e4d
  mov ebp, dword ptr [g_quadFillClipTop]
L468e4d:
  sub eax, ebp
  jns L468e53
  xor eax, eax
L468e53:
  mov dword ptr [g_quadFillRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L468e6b
  mov eax, dword ptr [g_quadFillClipBottom]
L468e6b:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L468e79
  mov ebp, dword ptr [g_quadFillClipTop]
L468e79:
  sub eax, ebp
  jns L468e7f
  xor eax, eax
L468e7f:
  mov dword ptr [g_quadFillRows2], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L468e97
  mov eax, dword ptr [g_quadFillClipBottom]
L468e97:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L468ea5
  mov ebp, dword ptr [g_quadFillClipTop]
L468ea5:
  sub eax, ebp
  jns L468eab
  xor eax, eax
L468eab:
  mov dword ptr [g_quadFillRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L468f3e
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0).u, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0).v, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L468f3e
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L468f3e:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L468fcc
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1).u, eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1).v, eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L468fcc
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L468fcc:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L46905a
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dx, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).du, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L46905a
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L46905a:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L4690e8
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dx, eax
  mov eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3).u, eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).du, eax
  mov eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3).v, eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L4690e8
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
; the first part's scanlines, then the second's and the third's: the edges stepped, the span clipped and filled
L4690e8:
  cmp dword ptr [g_quadFillRows1], 0
  jle L4691f0
L4690f5:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L4691d9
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L4691a9
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L4691a9:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L4691b7
  mov ecx, dword ptr [g_quadFillClipRight]
L4691b7:
  sub ecx, edi
  jle L4691d9
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L4691c9:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L4691c9
L4691d9:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows1]
  jne L4690f5
L4691f0:
  cmp dword ptr [g_quadFillRows2], 0
  jle L4692f8
L4691fd:
  mov edi, dword ptr EDGE(2).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(2).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(2).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(2).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(2).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(2).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(2).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(2).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L4692e1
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L4692b1
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L4692b1:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L4692bf
  mov ecx, dword ptr [g_quadFillClipRight]
L4692bf:
  sub ecx, edi
  jle L4692e1
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L4692d1:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L4692d1
L4692e1:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows2]
  jne L4691fd
L4692f8:
  cmp dword ptr [g_quadFillRows3], 0
  jle L469400
L469305:
  mov edi, dword ptr EDGE(3).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(3).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(3).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(3).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(3).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(3).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(3).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(3).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(3).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L4693e9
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L4693b9
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L4693b9:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L4693c7
  mov ecx, dword ptr [g_quadFillClipRight]
L4693c7:
  sub ecx, edi
  jle L4693e9
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L4693d9:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L4693d9
L4693e9:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows3]
  jne L469305
L469400:
  ret
L469401:
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469414
  mov eax, dword ptr [g_quadFillClipBottom]
L469414:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L469422
  mov ebp, dword ptr [g_quadFillClipTop]
L469422:
  sub eax, ebp
  jns L469428
  xor eax, eax
L469428:
  mov dword ptr [g_quadFillRows1], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469440
  mov eax, dword ptr [g_quadFillClipBottom]
L469440:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L46944e
  mov ebp, dword ptr [g_quadFillClipTop]
L46944e:
  sub eax, ebp
  jns L469454
  xor eax, eax
L469454:
  mov dword ptr [g_quadFillRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L46946c
  mov eax, dword ptr [g_quadFillClipBottom]
L46946c:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L46947a
  mov ebp, dword ptr [g_quadFillClipTop]
L46947a:
  sub eax, ebp
  jns L469480
  xor eax, eax
L469480:
  mov dword ptr [g_quadFillRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L469513
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0).u, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0).v, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L469513
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L469513:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L4695a1
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1).u, eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1).v, eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L4695a1
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L4695a1:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L46962f
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dx, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).du, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L46962f
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L46962f:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L4696bd
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dx, eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).du, eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L4696bd
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L4696bd:
  cmp dword ptr [g_quadFillRows1], 0
  jle L4697c5
L4696ca:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L4697ae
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L46977e
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L46977e:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L46978c
  mov ecx, dword ptr [g_quadFillClipRight]
L46978c:
  sub ecx, edi
  jle L4697ae
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L46979e:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L46979e
L4697ae:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows1]
  jne L4696ca
L4697c5:
  cmp dword ptr [g_quadFillRows2], 0
  jle L4698cd
L4697d2:
  mov edi, dword ptr EDGE(2).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(2).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(2).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(2).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(2).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(2).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(2).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(2).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L4698b6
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L469886
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L469886:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L469894
  mov ecx, dword ptr [g_quadFillClipRight]
L469894:
  sub ecx, edi
  jle L4698b6
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L4698a6:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L4698a6
L4698b6:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows2]
  jne L4697d2
L4698cd:
  cmp dword ptr [g_quadFillRows3], 0
  jle L4699d5
L4698da:
  mov edi, dword ptr EDGE(2).dx
  mov ecx, dword ptr EDGE(3).dx
  add dword ptr EDGE(2).x, edi
  add dword ptr EDGE(3).x, ecx
  mov edi, dword ptr EDGE(2).x
  mov ecx, dword ptr EDGE(3).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2).du
  mov esi, dword ptr EDGE(3).du
  mov edx, dword ptr EDGE(2).dv
  mov ebp, dword ptr EDGE(3).dv
  add dword ptr EDGE(2).u, ebx
  add dword ptr EDGE(3).u, esi
  add dword ptr EDGE(2).v, edx
  add dword ptr EDGE(3).v, ebp
  mov ebx, dword ptr EDGE(2).u
  mov esi, dword ptr EDGE(3).u
  mov edx, dword ptr EDGE(2).v
  mov ebp, dword ptr EDGE(3).v
  sub ecx, edi
  jle L4699be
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
  mov ecx, dword ptr EDGE(3).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L46998e
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L46998e:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L46999c
  mov ecx, dword ptr [g_quadFillClipRight]
L46999c:
  sub ecx, edi
  jle L4699be
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L4699ae:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L4699ae
L4699be:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows3]
  jne L4698da
L4699d5:
  ret
L4699d6:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L469fb7
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L4699f5
  mov eax, dword ptr [g_quadFillClipBottom]
L4699f5:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L469a03
  mov ebp, dword ptr [g_quadFillClipTop]
L469a03:
  sub eax, ebp
  jns L469a09
  xor eax, eax
L469a09:
  mov dword ptr [g_quadFillRows1], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469a21
  mov eax, dword ptr [g_quadFillClipBottom]
L469a21:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L469a2f
  mov ebp, dword ptr [g_quadFillClipTop]
L469a2f:
  sub eax, ebp
  jns L469a35
  xor eax, eax
L469a35:
  mov dword ptr [g_quadFillRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469a4d
  mov eax, dword ptr [g_quadFillClipBottom]
L469a4d:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L469a5b
  mov ebp, dword ptr [g_quadFillClipTop]
L469a5b:
  sub eax, ebp
  jns L469a61
  xor eax, eax
L469a61:
  mov dword ptr [g_quadFillRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L469af4
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0).u, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0).v, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L469af4
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L469af4:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L469b82
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1).u, eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1).v, eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L469b82
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L469b82:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L469c10
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dx, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [ecx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).du, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [ecx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L469c10
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L469c10:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L469c9e
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dx, eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).du, eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L469c9e
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L469c9e:
  cmp dword ptr [g_quadFillRows1], 0
  jle L469da6
L469cab:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L469d8f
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L469d5f
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L469d5f:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L469d6d
  mov ecx, dword ptr [g_quadFillClipRight]
L469d6d:
  sub ecx, edi
  jle L469d8f
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L469d7f:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L469d7f
L469d8f:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows1]
  jne L469cab
L469da6:
  cmp dword ptr [g_quadFillRows2], 0
  jle L469eae
L469db3:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(3).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(3).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(3).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(3).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(3).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(3).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(3).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(3).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(3).v
  sub ecx, edi
  jle L469e97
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
  mov ecx, dword ptr EDGE(3).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L469e67
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L469e67:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L469e75
  mov ecx, dword ptr [g_quadFillClipRight]
L469e75:
  sub ecx, edi
  jle L469e97
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L469e87:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L469e87
L469e97:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows2]
  jne L469db3
L469eae:
  cmp dword ptr [g_quadFillRows3], 0
  jle L469fb6
L469ebb:
  mov edi, dword ptr EDGE(2).dx
  mov ecx, dword ptr EDGE(3).dx
  add dword ptr EDGE(2).x, edi
  add dword ptr EDGE(3).x, ecx
  mov edi, dword ptr EDGE(2).x
  mov ecx, dword ptr EDGE(3).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(2).du
  mov esi, dword ptr EDGE(3).du
  mov edx, dword ptr EDGE(2).dv
  mov ebp, dword ptr EDGE(3).dv
  add dword ptr EDGE(2).u, ebx
  add dword ptr EDGE(3).u, esi
  add dword ptr EDGE(2).v, edx
  add dword ptr EDGE(3).v, ebp
  mov ebx, dword ptr EDGE(2).u
  mov esi, dword ptr EDGE(3).u
  mov edx, dword ptr EDGE(2).v
  mov ebp, dword ptr EDGE(3).v
  sub ecx, edi
  jle L469f9f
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
  mov ecx, dword ptr EDGE(3).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L469f6f
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L469f6f:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L469f7d
  mov ecx, dword ptr [g_quadFillClipRight]
L469f7d:
  sub ecx, edi
  jle L469f9f
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L469f8f:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L469f8f
L469f9f:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows3]
  jne L469ebb
L469fb6:
  ret
L469fb7:
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469fca
  mov eax, dword ptr [g_quadFillClipBottom]
L469fca:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L469fd8
  mov ebp, dword ptr [g_quadFillClipTop]
L469fd8:
  sub eax, ebp
  jns L469fde
  xor eax, eax
L469fde:
  mov dword ptr [g_quadFillRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L469ff6
  mov eax, dword ptr [g_quadFillClipBottom]
L469ff6:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L46a004
  mov ebp, dword ptr [g_quadFillClipTop]
L46a004:
  sub eax, ebp
  jns L46a00a
  xor eax, eax
L46a00a:
  mov dword ptr [g_quadFillRows2], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadFillClipBottom]
  js L46a022
  mov eax, dword ptr [g_quadFillClipBottom]
L46a022:
  cmp ebp, dword ptr [g_quadFillClipTop]
  jns L46a030
  mov ebp, dword ptr [g_quadFillClipTop]
L46a030:
  sub eax, ebp
  jns L46a036
  xor eax, eax
L46a036:
  mov dword ptr [g_quadFillRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46a0c9
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(0).u, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(0).v, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(0).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46a0c9
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L46a0c9:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46a157
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dx, eax
  mov eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(1).u, eax
  mov eax, dword ptr [edi]QuadVertex.u
  sub eax, dword ptr [ebx]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).du, eax
  mov eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(1).v, eax
  mov eax, dword ptr [edi]QuadVertex.v
  sub eax, dword ptr [ebx]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(1).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46a157
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L46a157:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L46a1e5
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dx, eax
  mov eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(2).u, eax
  mov eax, dword ptr [esi]QuadVertex.u
  sub eax, dword ptr [edi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).du, eax
  mov eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(2).v, eax
  mov eax, dword ptr [esi]QuadVertex.v
  sub eax, dword ptr [edi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(2).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L46a1e5
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L46a1e5:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L46a273
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dx, eax
  mov eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  mov dword ptr EDGE(3).u, eax
  mov eax, dword ptr [ecx]QuadVertex.u
  sub eax, dword ptr [esi]QuadVertex.u
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).du, eax
  mov eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  mov dword ptr EDGE(3).v, eax
  mov eax, dword ptr [ecx]QuadVertex.v
  sub eax, dword ptr [esi]QuadVertex.v
  shl eax, 0x10
  cdq
  idiv ebp
  mov dword ptr EDGE(3).dv, eax
  mov ebp, dword ptr [g_quadFillClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L46a273
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L46a273:
  cmp dword ptr [g_quadFillRows1], 0
  jle L46a37b
L46a280:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(1).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(1).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(1).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(1).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(1).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(1).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(1).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(1).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(1).v
  sub ecx, edi
  jle L46a364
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
  mov ecx, dword ptr EDGE(1).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L46a334
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L46a334:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L46a342
  mov ecx, dword ptr [g_quadFillClipRight]
L46a342:
  sub ecx, edi
  jle L46a364
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L46a354:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L46a354
L46a364:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows1]
  jne L46a280
L46a37b:
  cmp dword ptr [g_quadFillRows2], 0
  jle L46a483
L46a388:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(2).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(2).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(2).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(2).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(2).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(2).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(2).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(2).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(2).v
  sub ecx, edi
  jle L46a46c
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
  mov ecx, dword ptr EDGE(2).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L46a43c
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L46a43c:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L46a44a
  mov ecx, dword ptr [g_quadFillClipRight]
L46a44a:
  sub ecx, edi
  jle L46a46c
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L46a45c:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L46a45c
L46a46c:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows2]
  jne L46a388
L46a483:
  cmp dword ptr [g_quadFillRows3], 0
  jle L46a58b
L46a490:
  mov edi, dword ptr EDGE(0).dx
  mov ecx, dword ptr EDGE(3).dx
  add dword ptr EDGE(0).x, edi
  add dword ptr EDGE(3).x, ecx
  mov edi, dword ptr EDGE(0).x
  mov ecx, dword ptr EDGE(3).x
  sar edi, 0x10
  sar ecx, 0x10
  mov ebx, dword ptr EDGE(0).du
  mov esi, dword ptr EDGE(3).du
  mov edx, dword ptr EDGE(0).dv
  mov ebp, dword ptr EDGE(3).dv
  add dword ptr EDGE(0).u, ebx
  add dword ptr EDGE(3).u, esi
  add dword ptr EDGE(0).v, edx
  add dword ptr EDGE(3).v, ebp
  mov ebx, dword ptr EDGE(0).u
  mov esi, dword ptr EDGE(3).u
  mov edx, dword ptr EDGE(0).v
  mov ebp, dword ptr EDGE(3).v
  sub ecx, edi
  jle L46a574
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
  mov ecx, dword ptr EDGE(3).x
  sar ecx, 0x10
  cmp edi, dword ptr [g_quadFillClipLeft]
  jns L46a544
  mov eax, dword ptr [g_quadFillClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadFillClipLeft]
L46a544:
  cmp ecx, dword ptr [g_quadFillClipRight]
  js L46a552
  mov ecx, dword ptr [g_quadFillClipRight]
L46a552:
  sub ecx, edi
  jle L46a574
  add edi, edi
  add edi, dword ptr [g_quadFillLine]
  mov dword ptr [g_quadFillSpanLeft], ecx
L46a564:
  mov ax, word ptr [g_quadFillColor]
  dec dword ptr [g_quadFillSpanLeft]
  stosw
  jne L46a564
L46a574:
  mov eax, dword ptr [g_quadFillDestPitch]
  add dword ptr [g_quadFillLine], eax
  dec dword ptr [g_quadFillRows3]
  jne L46a490
L46a58b:
  ret
; (the return address pushed at the start: every ret above comes here)
L46a58c:
  popad
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}
