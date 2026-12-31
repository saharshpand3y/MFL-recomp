/* vita_d3d9_vitagl.c - vitaGL implementation of the RenderWare D3D9 Im2D & render-state bridge.
 *
 * Replaces the D3D9 stubs from ports/vita/vita_link_stubs.c so RenderWare 2D quads, menus, HUD panels,
 * and render-state calls go straight to vitaGL (OpenGL ES on SGX543MP4+).
 */
#include <stdint.h>
#include <string.h>
#include <vitaGL.h>

/* RwIm2DVertex matches D3DTLVERTEX layout (28 bytes): x, y, z, rhw, ARGB/emissiveColor, u, v */
typedef struct {
    float x, y, z, rhw;
    uint32_t color;
    float u, v;
} mfl_im2d_vert;

static uint32_t g_rs_cache[64];
static int g_alpha_enabled = 0;

int _rwD3D9BeginScene(void)
{
    return 1;
}

int _rwD3D9Im2DRenderOpen(void)
{
    return 1;
}

int _rwD3D9Im2DRenderClose(void)
{
    return 1;
}

int _rwD3D9Im3DRenderOpen(void)
{
    return 1;
}

int _rwD3D9Im3DRenderClose(void)
{
    return 1;
}

int _rwD3D9RenderStateOpen(void)
{
    memset(g_rs_cache, 0, sizeof(g_rs_cache));
    g_alpha_enabled = 0;
    return 1;
}

int _rwD3D9RenderStateReset(void)
{
    return _rwD3D9RenderStateOpen();
}

int _rwD3D9RenderStateFlushCache(void)
{
    return 1;
}

int rwD3D9RenderStateFlushCache(void)
{
    return 1;
}

int _rwD3D9RenderStateVertexAlphaEnable(int enable)
{
    g_alpha_enabled = enable ? 1 : 0;
    if (g_alpha_enabled) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    } else {
        glDisable(GL_BLEND);
    }
    return 1;
}

int _rwD3D9RWGetRenderState(uint32_t state, void *value)
{
    if (!value)
        return 0;
    if (state < 64)
        *(uint32_t *)value = g_rs_cache[state];
    else
        *(uint32_t *)value = 0;
    return 1;
}

int _rwD3D9SetRenderTarget(uint32_t index, void *surface)
{
    (void)index; (void)surface;
    return 1;
}

int RwD3D9SetRenderTarget(uint32_t index, void *surface)
{
    return _rwD3D9SetRenderTarget(index, surface);
}

static GLenum rw_prim_to_gl(int primType)
{
    switch (primType) {
    case 1: return GL_LINES;          /* rwPRIMTYPELINELIST */
    case 2: return GL_LINE_STRIP;     /* rwPRIMTYPEPOLYLINE */
    case 3: return GL_TRIANGLES;      /* rwPRIMTYPETRILIST */
    case 4: return GL_TRIANGLE_STRIP; /* rwPRIMTYPETRISTRIP */
    case 5: return GL_TRIANGLE_FAN;   /* rwPRIMTYPETRIFAN */
    default: return GL_TRIANGLES;
    }
}

/* Draws screen-space RwIm2DVertex primitives in 960x544 ortho projection via vitaGL. */
int _rwD3D9Im2DRenderPrimitive(int primType, const mfl_im2d_vert *verts, int numVerts)
{
    GLenum mode;
    int i;

    if (!verts || numVerts <= 0)
        return 0;

    mode = rw_prim_to_gl(primType);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrthof(0.0f, 960.0f, 544.0f, 0.0f, -1.0f, 1.0f);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glBegin(mode);
    for (i = 0; i < numVerts; i++) {
        uint32_t c = verts[i].color;
        uint8_t a = (uint8_t)((c >> 24) & 0xFF);
        uint8_t r = (uint8_t)((c >> 16) & 0xFF);
        uint8_t g = (uint8_t)((c >>  8) & 0xFF);
        uint8_t b = (uint8_t)((c >>  0) & 0xFF);
        glColor4ub(r, g, b, a);
        glTexCoord2f(verts[i].u, verts[i].v);
        glVertex3f(verts[i].x, verts[i].y, 0.0f);
    }
    glEnd();

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    return 1;
}

int rwD3D9RasterRenderQuad(void *raster, const void *rect, uint32_t flags)
{
    (void)raster; (void)rect; (void)flags;
    return 1;
}

int rwD3D9RasterRenderGeneric(void *raster, const void *rect, uint32_t flags)
{
    (void)raster; (void)rect; (void)flags;
    return 1;
}
