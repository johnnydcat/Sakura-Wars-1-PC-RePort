/* 1 function from 0x00465570 to 0x004670F0: one original object (its .data from 0x5429F8: the screen's size, its .bss from 0x89A478). */
#include "common.h"
#include "layout.h"

/* Draws a quadrangle of a 16-bit texture onto a 16-bit surface, its texels of the colour key left
 * out (BltRotated draws a rotated or scaled sprite with it; DrawQuad is the same without a key). */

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
LAYOUT_CHECK(QuadEdge, sizeof(QuadEdge) == 0x20 && OFFSET_IS(QuadEdge, dv, 0x14));

/* Its data, in the order the game has it. */
int g_quadKeyClipRight = 640;   /* the clip rectangle's right (exclusive) */
int g_quadKeyClipBottom = 480;   /* and bottom (exclusive) */

int g_quadKeyTexBits = 0;     /* the texture's pixels */
int g_quadKeyDestBits = 0;     /* the destination's pixels */
int g_quadKeyRows1 = 0;     /* the scanlines left of the quad's first part (down to its second-highest corner) */
int g_quadKeyRows2 = 0;     /* of its second part */
int g_quadKeyRows3 = 0;     /* of its third part */
int g_quadKeySpanLeft = 0;     /* the pixels left on the current span */
int D_0089A490[4] = {0};  /* (nothing refers to it by its address) */
QuadVertex g_quadKeyVerts[4] = {0};   /* the quad's corners, in drawing order */
int g_quadKeyTexPitch = 0;     /* the texture's pitch, in bytes */
int g_quadKeyColorKey = 0;     /* the colour key (its low 16 bits) */
QuadEdge g_quadKeyEdges[4] = {0};     /* the edges being walked: [0] and [1] leave the top corner; [2] and [3] follow
                                   * them below the next corners (which depends on the corners' order) */
int g_quadKeyLine = 0;     /* the current scanline's first pixel */
int g_quadKeyDestPitch = 0;     /* the destination's pitch, in bytes */
int g_quadKeyClipLeft = 0;     /* the clip rectangle's left */
int g_quadKeyClipTop = 0;     /* and top */

/* Inline assembly indexes an array in bytes: these name its elements. */
#define VERTEX(i) g_quadKeyVerts[(i) * TYPE QuadVertex]
#define EDGE(i) g_quadKeyEdges[(i) * TYPE QuadEdge]

/* The rasterizer (hand-written assembly in the game; its code as an __asm body). Its parameters, on the stack:
 * +0x08 the destination's pixels, +0x0C its pitch, +0x10 ... +0x2C the corners x0, y0 ... x3, y3, +0x30 the
 * texture's pixels, +0x34 its pitch, +0x38 ... +0x54 the corners' texels u0, v0 ... u3, v3, +0x58 the colour key.
 * It sorts the corners from the highest, rejects a quad that is off the clip rectangle or has no area, then draws
 * it in three parts, from one corner's scanline to the next one's below it, walking the two edges on either side
 * and drawing the span between them on each scanline: each pixel the texel at (u, v), or left as it is where the
 * texel is the colour key. */
__declspec(naked) void DrawQuadKeyed()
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
  mov dword ptr [g_quadKeyTexBits], eax
  mov eax, dword ptr [ebp + 0xc]   ; the destination's pitch
  mov dword ptr [g_quadKeyDestBits], ecx
  mov cx, word ptr [ebp + 0x58]   ; the colour key
  mov dword ptr [g_quadKeyTexPitch], edx
  mov edx, dword ptr [ebp + 0x10]   ; x0
  mov dword ptr [g_quadKeyDestPitch], eax
  mov eax, dword ptr [ebp + 0x14]   ; y0
  mov word ptr [g_quadKeyColorKey], cx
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
  push offset L4670dc
  mov ebx, offset VERTEX(0)
  mov ecx, offset VERTEX(1)
  mov esi, offset VERTEX(2)
  mov edi, offset VERTEX(3)
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L465674
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L46569e
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [ecx]QuadVertex.y
  js L46569e
  xchg ebx, ecx
  xchg ecx, esi
  xchg esi, edi
  jmp L46569e
L465674:
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L46569e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L46569e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
  mov eax, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  js L46569e
  xchg ebx, edi
  xchg edi, esi
  xchg esi, ecx
; ecx made the corner left of the top one, edi the one right of it (by the slopes from the top)
L46569e:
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
  js L4656c8
  xchg ecx, edi
; the first scanline: the top corner's, or the clip rectangle's top
L4656c8:
  mov eax, dword ptr [ebx]QuadVertex.y
  mov edx, dword ptr [g_quadKeyClipTop]
  imul eax, dword ptr [g_quadKeyDestPitch]
  imul edx, dword ptr [g_quadKeyDestPitch]
  cmp eax, edx
  jns L4656e5
  mov eax, edx
L4656e5:
  add eax, dword ptr [g_quadKeyDestBits]
  mov dword ptr [g_quadKeyLine], eax
; nothing to draw: the quad is below, above, right or left of the clip rectangle, or has no height or width
  mov edx, dword ptr [ebx]QuadVertex.y
  cmp edx, dword ptr [g_quadKeyClipBottom]
  jns L465753
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L465706
  mov eax, dword ptr [esi]QuadVertex.y
L465706:
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L46570e
  mov eax, dword ptr [edi]QuadVertex.y
L46570e:
  cmp eax, dword ptr [g_quadKeyClipTop]
  js L465753
  cmp eax, edx
  je L465753
  mov eax, dword ptr [ebx]QuadVertex.x
  mov edx, dword ptr [ecx]QuadVertex.x
  cmp eax, edx
  js L465723
  xchg eax, edx
L465723:
  mov ebp, dword ptr [esi]QuadVertex.x
  cmp eax, ebp
  js L46572b
  mov eax, ebp
L46572b:
  cmp edx, ebp
  jns L465731
  mov edx, ebp
L465731:
  mov ebp, dword ptr [edi]QuadVertex.x
  cmp eax, ebp
  js L465739
  mov eax, ebp
L465739:
  cmp edx, ebp
  jns L46573f
  mov edx, ebp
L46573f:
  cmp eax, dword ptr [g_quadKeyClipRight]
  jns L465753
  cmp edx, dword ptr [g_quadKeyClipLeft]
  js L465753
  cmp eax, edx
  jne L465754
L465753:
  ret
; four cases, by the order of the other corners from the top: ecx, esi, edi (here); ecx, edi, esi (L465dc5);
; edi, ecx, esi (L46641e); edi, esi, ecx (L466a83)
L465754:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L46641e
  mov eax, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [edi]QuadVertex.y
  jns L465dc5
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L46577f
  mov eax, dword ptr [g_quadKeyClipBottom]
L46577f:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L46578d
  mov ebp, dword ptr [g_quadKeyClipTop]
L46578d:
  sub eax, ebp
  jns L465793
  xor eax, eax
L465793:
  mov dword ptr [g_quadKeyRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L4657ab
  mov eax, dword ptr [g_quadKeyClipBottom]
L4657ab:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L4657b9
  mov ebp, dword ptr [g_quadKeyClipTop]
L4657b9:
  sub eax, ebp
  jns L4657bf
  xor eax, eax
L4657bf:
  mov dword ptr [g_quadKeyRows2], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L4657d7
  mov eax, dword ptr [g_quadKeyClipBottom]
L4657d7:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L4657e5
  mov ebp, dword ptr [g_quadKeyClipTop]
L4657e5:
  sub eax, ebp
  jns L4657eb
  xor eax, eax
L4657eb:
  mov dword ptr [g_quadKeyRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46587e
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46587e
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L46587e:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46590c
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46590c
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L46590c:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L46599a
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L46599a
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L46599a:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L465a28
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L465a28
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
; the first part's scanlines, then the second's and the third's: the edges stepped, the span clipped and drawn
L465a28:
  cmp dword ptr [g_quadKeyRows1], 0
  jle L465b5c
L465a35:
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
  jle L465b45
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L465aed
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L465aed:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L465afb
  mov ecx, dword ptr [g_quadKeyClipRight]
L465afb:
  sub ecx, edi
  jle L465b45
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L465b0d:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L465b3b
  mov ax, word ptr [edi]
L465b3b:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L465b0d
L465b45:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows1]
  jne L465a35
L465b5c:
  cmp dword ptr [g_quadKeyRows2], 0
  jle L465c90
L465b69:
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
  jle L465c79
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L465c21
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L465c21:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L465c2f
  mov ecx, dword ptr [g_quadKeyClipRight]
L465c2f:
  sub ecx, edi
  jle L465c79
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L465c41:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L465c6f
  mov ax, word ptr [edi]
L465c6f:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L465c41
L465c79:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows2]
  jne L465b69
L465c90:
  cmp dword ptr [g_quadKeyRows3], 0
  jle L465dc4
L465c9d:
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
  jle L465dad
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L465d55
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L465d55:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L465d63
  mov ecx, dword ptr [g_quadKeyClipRight]
L465d63:
  sub ecx, edi
  jle L465dad
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L465d75:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L465da3
  mov ax, word ptr [edi]
L465da3:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L465d75
L465dad:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows3]
  jne L465c9d
L465dc4:
  ret
L465dc5:
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L465dd8
  mov eax, dword ptr [g_quadKeyClipBottom]
L465dd8:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L465de6
  mov ebp, dword ptr [g_quadKeyClipTop]
L465de6:
  sub eax, ebp
  jns L465dec
  xor eax, eax
L465dec:
  mov dword ptr [g_quadKeyRows1], eax
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L465e04
  mov eax, dword ptr [g_quadKeyClipBottom]
L465e04:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L465e12
  mov ebp, dword ptr [g_quadKeyClipTop]
L465e12:
  sub eax, ebp
  jns L465e18
  xor eax, eax
L465e18:
  mov dword ptr [g_quadKeyRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L465e30
  mov eax, dword ptr [g_quadKeyClipBottom]
L465e30:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L465e3e
  mov ebp, dword ptr [g_quadKeyClipTop]
L465e3e:
  sub eax, ebp
  jns L465e44
  xor eax, eax
L465e44:
  mov dword ptr [g_quadKeyRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L465ed7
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L465ed7
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L465ed7:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L465f65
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L465f65
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L465f65:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L465ff3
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L465ff3
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L465ff3:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L466081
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L466081
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L466081:
  cmp dword ptr [g_quadKeyRows1], 0
  jle L4661b5
L46608e:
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
  jle L46619e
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L466146
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L466146:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L466154
  mov ecx, dword ptr [g_quadKeyClipRight]
L466154:
  sub ecx, edi
  jle L46619e
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L466166:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L466194
  mov ax, word ptr [edi]
L466194:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L466166
L46619e:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows1]
  jne L46608e
L4661b5:
  cmp dword ptr [g_quadKeyRows2], 0
  jle L4662e9
L4661c2:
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
  jle L4662d2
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L46627a
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L46627a:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L466288
  mov ecx, dword ptr [g_quadKeyClipRight]
L466288:
  sub ecx, edi
  jle L4662d2
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L46629a:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L4662c8
  mov ax, word ptr [edi]
L4662c8:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L46629a
L4662d2:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows2]
  jne L4661c2
L4662e9:
  cmp dword ptr [g_quadKeyRows3], 0
  jle L46641d
L4662f6:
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
  jle L466406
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L4663ae
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L4663ae:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L4663bc
  mov ecx, dword ptr [g_quadKeyClipRight]
L4663bc:
  sub ecx, edi
  jle L466406
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L4663ce:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L4663fc
  mov ax, word ptr [edi]
L4663fc:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L4663ce
L466406:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows3]
  jne L4662f6
L46641d:
  ret
L46641e:
  mov eax, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [esi]QuadVertex.y
  jns L466a83
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L46643d
  mov eax, dword ptr [g_quadKeyClipBottom]
L46643d:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L46644b
  mov ebp, dword ptr [g_quadKeyClipTop]
L46644b:
  sub eax, ebp
  jns L466451
  xor eax, eax
L466451:
  mov dword ptr [g_quadKeyRows1], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L466469
  mov eax, dword ptr [g_quadKeyClipBottom]
L466469:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L466477
  mov ebp, dword ptr [g_quadKeyClipTop]
L466477:
  sub eax, ebp
  jns L46647d
  xor eax, eax
L46647d:
  mov dword ptr [g_quadKeyRows2], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [ecx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L466495
  mov eax, dword ptr [g_quadKeyClipBottom]
L466495:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L4664a3
  mov ebp, dword ptr [g_quadKeyClipTop]
L4664a3:
  sub eax, ebp
  jns L4664a9
  xor eax, eax
L4664a9:
  mov dword ptr [g_quadKeyRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L46653c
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L46653c
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L46653c:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L4665ca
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L4665ca
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L4665ca:
  mov eax, dword ptr [ecx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [ecx]QuadVertex.x
  sub ebp, dword ptr [ecx]QuadVertex.y
  je L466658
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ecx]QuadVertex.y
  jle L466658
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L466658:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L4666e6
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L4666e6
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L4666e6:
  cmp dword ptr [g_quadKeyRows1], 0
  jle L46681a
L4666f3:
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
  jle L466803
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L4667ab
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L4667ab:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L4667b9
  mov ecx, dword ptr [g_quadKeyClipRight]
L4667b9:
  sub ecx, edi
  jle L466803
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L4667cb:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L4667f9
  mov ax, word ptr [edi]
L4667f9:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L4667cb
L466803:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows1]
  jne L4666f3
L46681a:
  cmp dword ptr [g_quadKeyRows2], 0
  jle L46694e
L466827:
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
  jle L466937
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L4668df
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L4668df:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L4668ed
  mov ecx, dword ptr [g_quadKeyClipRight]
L4668ed:
  sub ecx, edi
  jle L466937
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L4668ff:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L46692d
  mov ax, word ptr [edi]
L46692d:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L4668ff
L466937:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows2]
  jne L466827
L46694e:
  cmp dword ptr [g_quadKeyRows3], 0
  jle L466a82
L46695b:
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
  jle L466a6b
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L466a13
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L466a13:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L466a21
  mov ecx, dword ptr [g_quadKeyClipRight]
L466a21:
  sub ecx, edi
  jle L466a6b
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L466a33:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L466a61
  mov ax, word ptr [edi]
L466a61:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L466a33
L466a6b:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows3]
  jne L46695b
L466a82:
  ret
L466a83:
  mov eax, dword ptr [edi]QuadVertex.y
  mov ebp, dword ptr [ebx]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L466a96
  mov eax, dword ptr [g_quadKeyClipBottom]
L466a96:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L466aa4
  mov ebp, dword ptr [g_quadKeyClipTop]
L466aa4:
  sub eax, ebp
  jns L466aaa
  xor eax, eax
L466aaa:
  mov dword ptr [g_quadKeyRows1], eax
  mov eax, dword ptr [esi]QuadVertex.y
  mov ebp, dword ptr [edi]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L466ac2
  mov eax, dword ptr [g_quadKeyClipBottom]
L466ac2:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L466ad0
  mov ebp, dword ptr [g_quadKeyClipTop]
L466ad0:
  sub eax, ebp
  jns L466ad6
  xor eax, eax
L466ad6:
  mov dword ptr [g_quadKeyRows2], eax
  mov eax, dword ptr [ecx]QuadVertex.y
  mov ebp, dword ptr [esi]QuadVertex.y
  cmp eax, dword ptr [g_quadKeyClipBottom]
  js L466aee
  mov eax, dword ptr [g_quadKeyClipBottom]
L466aee:
  cmp ebp, dword ptr [g_quadKeyClipTop]
  jns L466afc
  mov ebp, dword ptr [g_quadKeyClipTop]
L466afc:
  sub eax, ebp
  jns L466b02
  xor eax, eax
L466b02:
  mov dword ptr [g_quadKeyRows3], eax
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(0).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L466b95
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L466b95
  mov eax, dword ptr EDGE(0).dx
  imul eax, ebp
  add dword ptr EDGE(0).x, eax
  mov eax, dword ptr EDGE(0).du
  imul eax, ebp
  add dword ptr EDGE(0).u, eax
  mov eax, dword ptr EDGE(0).dv
  imul eax, ebp
  add dword ptr EDGE(0).v, eax
L466b95:
  mov eax, dword ptr [ebx]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(1).x, eax
  mov eax, dword ptr [edi]QuadVertex.x
  mov ebp, dword ptr [edi]QuadVertex.y
  sub eax, dword ptr [ebx]QuadVertex.x
  sub ebp, dword ptr [ebx]QuadVertex.y
  je L466c23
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [ebx]QuadVertex.y
  jle L466c23
  mov eax, dword ptr EDGE(1).dx
  imul eax, ebp
  add dword ptr EDGE(1).x, eax
  mov eax, dword ptr EDGE(1).du
  imul eax, ebp
  add dword ptr EDGE(1).u, eax
  mov eax, dword ptr EDGE(1).dv
  imul eax, ebp
  add dword ptr EDGE(1).v, eax
L466c23:
  mov eax, dword ptr [edi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(2).x, eax
  mov eax, dword ptr [esi]QuadVertex.x
  mov ebp, dword ptr [esi]QuadVertex.y
  sub eax, dword ptr [edi]QuadVertex.x
  sub ebp, dword ptr [edi]QuadVertex.y
  je L466cb1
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [edi]QuadVertex.y
  jle L466cb1
  mov eax, dword ptr EDGE(2).dx
  imul eax, ebp
  add dword ptr EDGE(2).x, eax
  mov eax, dword ptr EDGE(2).du
  imul eax, ebp
  add dword ptr EDGE(2).u, eax
  mov eax, dword ptr EDGE(2).dv
  imul eax, ebp
  add dword ptr EDGE(2).v, eax
L466cb1:
  mov eax, dword ptr [esi]QuadVertex.x
  shl eax, 0x10
  mov dword ptr EDGE(3).x, eax
  mov eax, dword ptr [ecx]QuadVertex.x
  mov ebp, dword ptr [ecx]QuadVertex.y
  sub eax, dword ptr [esi]QuadVertex.x
  sub ebp, dword ptr [esi]QuadVertex.y
  je L466d3f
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
  mov ebp, dword ptr [g_quadKeyClipTop]
  sub ebp, dword ptr [esi]QuadVertex.y
  jle L466d3f
  mov eax, dword ptr EDGE(3).dx
  imul eax, ebp
  add dword ptr EDGE(3).x, eax
  mov eax, dword ptr EDGE(3).du
  imul eax, ebp
  add dword ptr EDGE(3).u, eax
  mov eax, dword ptr EDGE(3).dv
  imul eax, ebp
  add dword ptr EDGE(3).v, eax
L466d3f:
  cmp dword ptr [g_quadKeyRows1], 0
  jle L466e73
L466d4c:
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
  jle L466e5c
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L466e04
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L466e04:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L466e12
  mov ecx, dword ptr [g_quadKeyClipRight]
L466e12:
  sub ecx, edi
  jle L466e5c
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L466e24:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L466e52
  mov ax, word ptr [edi]
L466e52:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L466e24
L466e5c:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows1]
  jne L466d4c
L466e73:
  cmp dword ptr [g_quadKeyRows2], 0
  jle L466fa7
L466e80:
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
  jle L466f90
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L466f38
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L466f38:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L466f46
  mov ecx, dword ptr [g_quadKeyClipRight]
L466f46:
  sub ecx, edi
  jle L466f90
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L466f58:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L466f86
  mov ax, word ptr [edi]
L466f86:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L466f58
L466f90:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows2]
  jne L466e80
L466fa7:
  cmp dword ptr [g_quadKeyRows3], 0
  jle L4670db
L466fb4:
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
  jle L4670c4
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
  cmp edi, dword ptr [g_quadKeyClipLeft]
  jns L46706c
  mov eax, dword ptr [g_quadKeyClipLeft]
  sub eax, edi
  mov edi, eax
  imul eax, esi
  imul edi, ebp
  add ebx, eax
  add edx, edi
  mov edi, dword ptr [g_quadKeyClipLeft]
L46706c:
  cmp ecx, dword ptr [g_quadKeyClipRight]
  js L46707a
  mov ecx, dword ptr [g_quadKeyClipRight]
L46707a:
  sub ecx, edi
  jle L4670c4
  add edi, edi
  add edi, dword ptr [g_quadKeyLine]
  mov dword ptr [g_quadKeySpanLeft], ecx
L46708c:
  mov eax, ebx
  mov ecx, edx
  shr eax, 0x10
  shr ecx, 0x10
  add eax, eax
  imul ecx, dword ptr [g_quadKeyTexPitch]
  add eax, ecx
  add ebx, esi
  add eax, dword ptr [g_quadKeyTexBits]
  add edx, ebp
  mov ax, word ptr [eax]
  cmp ax, word ptr [g_quadKeyColorKey]
  jne L4670ba
  mov ax, word ptr [edi]
L4670ba:
  dec dword ptr [g_quadKeySpanLeft]
  stosw
  jne L46708c
L4670c4:
  mov eax, dword ptr [g_quadKeyDestPitch]
  add dword ptr [g_quadKeyLine], eax
  dec dword ptr [g_quadKeyRows3]
  jne L466fb4
L4670db:
  ret
; (the return address pushed at the start: every ret above comes here)
L4670dc:
  popad
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
}
}
