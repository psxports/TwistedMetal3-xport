#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include "vid_reflection.h"
#include "vid_shadow.h"
#include "game.h"
#include "hd.h"
#include "psx_gpu.h"
#include "vid_psx_sampling.h"

typedef struct
{
    float rows[3][4];
    float projection[4];
} HD_VIEW;

typedef struct
{
    const SVECTOR *vertices;
    uint32 first;
    uint16 source;
    uint8 corners;
} HD_FACE;

typedef struct
{
    float center[3], radius;
    uint32 first, end;
} HD_CELL;

typedef struct
{
    VID_INDEX *indices;
    uint32 used;
    uint8 visible[64 * 64];
    sint32 dirty;
} HD_SELECTION;

typedef struct
{
    VID_GEOMETRY *mesh;
    HD_SELECTION selections[4 + 4 * 6];
    HD_CELL cells[64 * 64];
    HD_FACE faces[sizeof(terrain.faces) / sizeof(terrain.faces[0])];
    uint32 count, cell_count;
    uint8 visibility[sizeof(terrain.faces) / sizeof(terrain.faces[0])];

} HD_TERRAIN;

static HD_TERRAIN ground;
static VID_TEXTURE *vram;
static uint32 vram_version;
static VID_SHADER *ground_shader;
static VID_MATERIAL *ground_material;

enum
{
    HD_SHADOW_SIZE = 1024,
    HD_CUBE_SIZE = 256,
    HD_BATCH = 16,
    HD_VECTORS = 11 + 3 * HD_BATCH
};

typedef struct
{
    VID_TARGET *cube;
    VID_MATERIAL *paint;
    MATRIXF car, previous;
    float origin[3];
    float lighting[4][4];
    uintptr owner;
    uint32 layer;
} HD_LIGHTING;

static HD_LIGHTING lights[4];
static HD_LIGHTING *active_light;
static VID_TARGET *shadows;
static VID_SHADER *shadow_shader, *paint_shader;
static VID_MATERIAL *shadow_material;
static sint32 capturing;
static float render_phase = 1;

static const char ground_vertex[] = "layout(location=0) in vec4 aPos; layout(location=1) in vec2 aUV;\n"
                                    "layout(location=2) in vec4 aColor; layout(location=5) in uvec4 aTex;\n"
                                    "layout(location=3) in vec4 aPrev; layout(location=4) in vec4 aExtra; layout(location=6) in uvec2 aRect; uniform vec4 uDraw[59];\n"
                                    "out vec2 vUV; out vec4 vColor; out float vDepth; out vec2 vFog;\n"
                                    "out vec3 worldPoint; out vec3 eyePoint;\n"
                                    "flat out uvec4 page; flat out uvec2 extent; flat out vec2 anim;\n"
                                    "void main(){\n"
                                    " vec4 p=vec4(aPrev.w>0.0?mix(aPrev.xyz,aPos.xyz,uDraw[10].w):aPos.xyz,1.0); vec4 proj=uDraw[3];\n"
                                    " int k=aPos.w<0.0?4:11+3*int(aPos.w);vec4 local=p;p.xyz=vec3(dot(local,uDraw[k]),dot(local,uDraw[k+1]),dot(local,uDraw[k+2]));\n"
                                    " vec3 eye=vec3(dot(p,uDraw[0]),dot(p,uDraw[1]),dot(p,uDraw[2]));\n"
                                    " worldPoint=p.xyz; eyePoint=eye;\n"
                                    " float nearZ=1.0,farZ=proj.w;\n"
                                    " float z=((farZ+nearZ)*eye.z-2.0*nearZ*farZ)/(farZ-nearZ);\n"
                                    " if(aExtra.w==0.0 && aExtra.x>0.0 && eye.z>nearZ){\n"
                                    "  float front=max(nearZ,eye.z-aExtra.x);\n"
                                    "  z=((farZ+nearZ)-2.0*nearZ*farZ/front)*eye.z/(farZ-nearZ);}\n"
                                    " gl_Position=vec4(eye.xy*proj.xy+vec2(0.0,proj.z*eye.z),z,eye.z);\n"
                                    " if(aExtra.w!=0.0){vec4 b=vec4(p.xyz+aExtra.x*vec3(uDraw[k].x,uDraw[k+1].x,uDraw[k+2].x),1);vec3 other=vec3(dot(b,uDraw[0]),dot(b,uDraw[1]),dot(b,uDraw[2]));\n"
                                    " vec2 dir=other.xy*eye.z-eye.xy*other.z;vec2 side=vec2(-dir.y,dir.x)/max(length(dir),0.00001);\n"
                                    " gl_Position.xy+=side*proj.xy*aExtra.w*eye.z/600.0;}\n"
                                    " vUV=aUV-vec2(aTex.zw); vColor=aColor*(uDraw[10].z/128.0); vDepth=eye.z; vFog=vec2(0.0);\n"
                                    " page=aTex; extent=aRect;anim=aExtra.yz;\n"
                                    "}\n";

static const char shadow_vertex[] = "layout(location=0) in vec4 aPos; layout(location=1) in vec2 aUV;\n"
                                    "layout(location=5) in uvec4 aTex; uniform vec4 uDraw[49];\n"
                                    "out vec2 vUV; out vec4 vColor; out float vDepth; out vec2 vFog; flat out uvec2 page;\n"
                                    "void main(){vec4 p=vec4(aPos.xyz,1);\n"
                                    " int k=1+3*int(aPos.w);vec3 w=vec3(dot(uDraw[k],p),dot(uDraw[k+1],p),dot(uDraw[k+2],p));\n"
                                    " gl_Position=vec4((w.xz-uDraw[0].xy)*uDraw[0].z,w.y/65536.0,1.0);\n"
                                    " vUV=aUV;page=aTex.xy;vColor=vec4(1);vDepth=0.0;vFog=vec2(0);}\n";

#define HD_DECODE \
    VID_PSX_SAMPLING_GLSL \
    "ivec3 previousTile=ivec3(0);\n" \
    "uint vidPsxWord(ivec2 p){\n" \
    " if(previousTile.z>0){ivec2 q=p-previousTile.xy;if(all(lessThan(uvec2(q),uvec2(32,64))))p=q+ivec2((previousTile.z-1)*32,textureSize(HD_VRAM,0).y-64);}\n" \
    " uvec4 c=uvec4(round(texelFetch(HD_VRAM,p,0)*vec4(31,31,31,1)));\n" \
    " return c.r|(c.g<<5u)|(c.b<<10u)|(c.a<<15u);\n" \
    "}\n"

static const char shadow_fragment[] = "#define HD_VRAM uTex\n" HD_DECODE "flat in uvec2 page;\n"
                                      "void main(){if(vidPsxDecode(page.x,page.y,ivec2(floor(vUV)))==0u)discard;outColor=vec4(1);}\n";

/* shift the filter along the normal where the vertical light makes the receiver plane singular */
#define HD_SURFACE \
    "uniform vec4 uDraw[59]; uniform highp sampler2DArrayShadow uAux0;\n" \
    "flat in uvec4 page; flat in uvec2 extent; flat in vec2 anim; in vec3 worldPoint; in vec3 eyePoint;\n" HD_DECODE VID_SHADOW_SAMPLING_GLSL "float cascade(vec4 layer,vec3 p,vec3 dx,vec3 dy,vec3 normal){\n" \
    " vec2 texel=vec2(1.0/1024.0);\n" \
    " float wall=1.0-smoothstep(0.015,0.12,abs(normal.y));\n" \
    " p.xz+=normal.xz*(4.0*texel/layer.z)*wall;\n" \
    " vec2 offset=(p.xz-layer.xy)*layer.z; float edge=max(abs(offset.x),abs(offset.y));\n" \
    " if(edge>=0.994||abs(p.y)>=65535.0)return 1.0;\n" \
    " vec3 scale=vec3(0.5*layer.z,0.5*layer.z,1.0/131072.0);\n" \
    " vec2 slope=(1.0-wall)*vidShadowGradient(dx.xzy*scale,dy.xzy*scale);\n" \
    " float bias=0.75*scale.z+1.55*dot(abs(slope),texel);\n" \
    " vec3 coord=vec3(0.5*offset+0.5,0.5+p.y*scale.z-bias);\n" \
    " return vidShadowTent3Array(uAux0,coord,layer.w,texel,slope);}\n" \
    "void main(){\n" \
    " vec3 dx=dFdx(worldPoint),dy=dFdy(worldPoint);\n" \
    " vec3 normal=cross(dx,dy); normal*=inversesqrt(max(dot(normal,normal),1e-14));\n" \
    " vec3 rgb=vColor.rgb*(128.0/255.0);\n" \
    " if(extent.x!=0u){uint word;ivec4 region=ivec4(page.zw,extent);\n" \
    " vec4 color=vidPsxSample(vUV,page.x,page.y,region,0u,uint(uParams[0].x),true,false,word);\n" \
    " if(anim.y>0.0){\n" \
    "  previousTile=ivec3(int(page.x&15u)*64+region.x/2,int(page.x&16u)*16+region.y,int(anim.x)/16);\n" \
    "  vec4 old=vidPsxSample(vUV,page.x,page.y,region,0u,uint(uParams[0].x),true,false,word);\n" \
    "  color=mix(old,color,(mod(anim.x,16.0)+uDraw[10].w)*anim.y);}\n" \
    " if(color.a==0.0)discard;rgb=min(color.rgb*vColor.rgb,vec3(1));}\n" \
    " if(uDraw[10].x>0.0){\n" \
    "  vec2 nearOffset=abs((worldPoint.xz-uDraw[7].xy)*uDraw[7].z);\n" \
    "  float edge=max(nearOffset.x,nearOffset.y);float light=1.0;\n" \
    "  if(edge<0.98)light=cascade(uDraw[7],worldPoint,dx,dy,normal);\n" \
    "  if(edge>0.8)light=mix(light,cascade(uDraw[8],worldPoint,dx,dy,normal),smoothstep(0.8,0.98,edge));\n" \
    "  rgb*=mix(0.48,1.0,light);\n" \
    " }\n" \
    "#ifdef HD_PAINT\n" \
    " if(dot(normal,normal)>0.1){\n" \
    "  vec3 n=vec3(dot(uDraw[0].xyz,normal),dot(uDraw[1].xyz,normal),dot(uDraw[2].xyz,normal));\n" \
    "  mat3 inv=mat3(uDraw[0].xyz,uDraw[1].xyz,uDraw[2].xyz);\n" \
    "  vec3 ray=vidCubeRay(eyePoint,n,vec3(inv[0].x,inv[1].x,inv[2].x),\n" \
    "    vec3(inv[0].y,inv[1].y,inv[2].y),vec3(inv[0].z,inv[1].z,inv[2].z));\n" \
    "  float facing=dot(normalize(eyePoint),n);\n" \
    "  vec3 reflected=vidCubeSurface(uTex,ray,0.0,0.0,0.0,facing,0.04);\n" \
    "  rgb=mix(rgb,reflected,0.12+0.19*vidCubeFresnel(facing,0.04));}\n" \
    "#endif\n" \
    " float fog=smoothstep(4096.0,32768.0,length(eyePoint))*uDraw[9].w;\n" \
    " rgb=mix(rgb,uDraw[10].y>0.0?vec3(0):uDraw[9].rgb,fog);\n" \
    " outColor=vec4(rgb,uParams[0].y);}\n"

static const char ground_fragment[] = "#define HD_VRAM uTex\n" HD_SURFACE;
static const char paint_fragment[] = "#define HD_PAINT\n#define HD_VRAM uAux1\nuniform highp sampler2D uAux1;\n" VID_CUBE_REFLECTION_GLSL HD_SURFACE;

static void hd_lighting_uniforms(float *values)
{
    memcpy(values + 28, active_light->lighting, sizeof(active_light->lighting));
    values[42] = 1;
    values[43] = render_phase;
}

static void hd_projection(HD_VIEW *view, const SCREEN_LAYOUT *layout, VID_RECT viewport, sint32 centered)
{
    float scale = 2.0f * layout->projection / layout->height;
    view->projection[0] = scale * viewport.h / viewport.w;
    view->projection[1] = -scale;
    view->projection[2] = centered ? 0.0f : 1.0f - 2.0f * (layout->height * 4 / 5) / layout->height;
    view->projection[3] = 131072.0f;
}

static uint16 hd_pixel(uint32 word)
{
    return (uint16)((word & 31) << 11 | (word & 992) << 1 | (word & 31744) >> 9 | word >> 15);
}

static sint32 hd_sync_vram(sint32 world)
{
    uint32 version = gpu_vram_version();
    if (vram && version == vram_version)
        return 1;
    if (!vram)
        vram = vid_tex_create_fmt(GPU_VRAM_WIDTH, GPU_VRAM_HEIGHT + 64, VID_RGBA5551);
    if (!vram)
        return 0;
    uint16 *pixels = (uint16 *)vid_tex_data(vram);
    for (uint32 i = 0; i < GPU_VRAM_WIDTH * GPU_VRAM_HEIGHT; ++i)
    {
        pixels[i] = hd_pixel(VRAM[i]);
    }
    /* keep the previous indexed portal images outside the emulated VRAM */
    for (uint32 i = 0; world && i < terrain.animation_count; ++i)
    {
        const WORLD_TEXTURE_ANIMATION *a = &terrain.animations[i];
        if (a->rectangle.w != 32 || a->rectangle.h != 64 || !terrain.frames[i] || a->frame_count < 2)
            continue;
        uint32 prior = (terrain.frames[i] + a->frame_count - 2) % a->frame_count;
        const uint16 *src = (const uint16 *)a->pixels[prior];
        for (uint32 y = 0; y < 64; ++y)
        {
            for (uint32 x = 0; x < 32; ++x)
            {
                pixels[(GPU_VRAM_HEIGHT + y) * GPU_VRAM_WIDTH + i * 32 + x] = hd_pixel(src[y * 32 + x]);
            }
        }
    }
    vid_tex_commit(vram);
    vram_version = version;
    return 1;
}

static void hd_face(VID_VERTEX16 *out, const SVECTOR *vertices, const uint8 *indices, const uint32 *colors, sint32 gouraud, const WORLD_UV *uv, uint32 count)
{
    static const WORLD_UV blank;
    if (!uv)
        uv = &blank;
    uint16 coords[4] = {uv->first, uv->second, uv->third, uv->fourth};
    uint16 left = 255, top = 255, right = 0, bottom = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        uint16 x = coords[i] & 255, y = coords[i] >> 8;
        if (x < left)
            left = x;
        if (x > right)
            right = x;
        if (y < top)
            top = y;
        if (y > bottom)
            bottom = y;
    }
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *p = &vertices[indices ? indices[i] : i];
        uint32 color = colors[gouraud ? i : 0];
        out[i] = (VID_VERTEX16){
            .pos = {p->vx, p->vy, p->vz, -1},
              .uv = {(sint16)(coords[i] & 255), (sint16)(coords[i] >> 8)},
              .color = {(uint8)color, (uint8)(color >> 8), (uint8)(color >> 16), 255},
              .tex = {uv->page, uv->clut, left, top},
              .rect = {(uint16)(uv == &blank ? 0 : right - left + 1), (uint16)(bottom - top + 1)}
        };
    }
}

static sint32 hd_build_terrain(void)
{
    uint32 vertices = 0;
    uint8 seen[sizeof(ground.visibility)] = {0};
    for (uint32 z = 0; z < 64; ++z)
    {
        for (uint32 x = 0; x < 64; ++x)
        {
            const WORLD_CELL *cell = terrain.grid[z][x];
            if (!cell)
                continue;
            const CELL_MESH *mesh = &cell->meshes[cell->meshes[0].face_count ? 0 : 1];
            uint32 start = ground.count;
            for (uint32 i = 0; i < mesh->face_count; ++i)
            {
                const WORLD_FACE *face = mesh->faces + i;
                uint16 source = (uint16)(face - terrain.faces);
                if (seen[source])
                    continue;
                seen[source] = 1;
                uint8 corners = face->colors[0] & 0x08000000 ? 4 : 3;
                ground.faces[ground.count++] = (HD_FACE){mesh->vertices, vertices, source, corners};
                vertices += corners;
            }
            if (start != ground.count)
                ground.cells[ground.cell_count++] = (HD_CELL){.first = start, .end = ground.count};
        }
    }
    if (!vertices)
        return 0;
    ground.mesh = vid_mesh_create_16(vertices);
    if (!ground.mesh)
        return 0;
    VID_VERTEX16 *out = vid_mesh_data_16(ground.mesh);
    for (uint32 i = 0; i < ground.cell_count; ++i)
    {
        HD_CELL *cell = &ground.cells[i];
        float low[3] = {32768, 32768, 32768}, high[3] = {-32768, -32768, -32768};
        for (uint32 f = cell->first; f < cell->end; ++f)
        {
            HD_FACE *entry = &ground.faces[f];
            const WORLD_FACE *face = &terrain.faces[entry->source];
            hd_face(out, entry->vertices, face->vertex, face->colors, face->colors[0] & 0x10000000, face->uv, entry->corners);
            for (uint32 v = 0; v < entry->corners; ++v)
            {
                for (uint32 a = 0; a < 3; ++a)
                {
                    float value = out[v].pos[a];
                    low[a] = fminf(low[a], value);
                    high[a] = fmaxf(high[a], value);
                }
            }
            out += entry->corners;
        }
        for (uint32 a = 0; a < 3; ++a)
        {
            cell->center[a] = (high[a] + low[a]) * 0.5f;
            float extent = high[a] - cell->center[a];
            cell->radius += extent * extent;
        }
        cell->radius = sqrtf(cell->radius);
    }
    vid_mesh_commit(ground.mesh);
    vid_mesh_static(ground.mesh);
    return 1;
}

static void hd_capture_visibility(void)
{
    sint32 changed = 0;
    for (uint32 i = 0; i < ground.count; ++i)
    {
        uint8 visible = terrain.faces[ground.faces[i].source].visible;
        changed |= ground.visibility[i] != visible;
        ground.visibility[i] = visible;
    }
    if (changed)
    {
        for (uint32 i = 0; i < 4 + 4 * 6; ++i)
        {
            ground.selections[i].dirty = 1;
        }
    }
}

static sint32 hd_in_view(const HD_VIEW *view, const float *position, float radius);

static sint32 hd_select_cells(HD_SELECTION *selection, const HD_VIEW *view)
{
    if (!selection->indices)
    {
        selection->indices = vid_index_create(ground.count * 6);
        if (!selection->indices)
            return 0;
        selection->dirty = 1;
    }
    for (uint32 i = 0; i < ground.cell_count; ++i)
    {
        HD_CELL *cell = &ground.cells[i];
        uint8 visible = (uint8)hd_in_view(view, cell->center, cell->radius);
        selection->dirty |= selection->visible[i] != visible;
        selection->visible[i] = visible;
    }
    if (!selection->dirty)
        return 1;
    uint32 *indices = vid_index_data(selection->indices);
    uint32 n = 0;
    for (uint32 c = 0; c < ground.cell_count; ++c)
    {
        if (!selection->visible[c])
            continue;
        HD_CELL *cell = &ground.cells[c];
        for (uint32 i = cell->first; i < cell->end; ++i)
        {
            if (!ground.visibility[i])
                continue;
            const HD_FACE *face = &ground.faces[i];
            uint32 first = face->first;
            indices[n++] = first;
            indices[n++] = first + 1;
            indices[n++] = first + 2;
            if (face->corners == 4)
            {
                indices[n++] = first + 2;
                indices[n++] = first + 1;
                indices[n++] = first + 3;
            }
        }
    }
    if (n)
        vid_index_commit(selection->indices, n);
    selection->used = n;
    selection->dirty = 0;
    return 1;
}

static sint32 hd_prepare_terrain(void)
{
    if (!ground.mesh && !hd_build_terrain())
        return 0;
    if (!hd_sync_vram(1))
        return 0;
    if (!shadows)
        shadows = vid_target_create_depth_array(HD_SHADOW_SIZE, 8);
    if (!shadows)
        return 0;
    if (!ground_shader)
        ground_shader = vid_shader_create(ground_vertex, ground_fragment);
    if (!ground_shader)
        return 0;
    if (!ground_material)
    {
        ground_material = vid_mat_create();
        if (!ground_material)
            return 0;
        VID_MATERIAL_DATA *data = vid_mat_data(ground_material);
        data->texture = vram;
        data->aux[0] = vid_target_texture(shadows);
        data->shader = ground_shader;
        data->params[1] = 1;
        data->depth_test = data->depth_write = 1;
        vid_mat_commit(ground_material);
    }
    hd_capture_visibility();
    return 1;
}

static sint32 hd_draw_terrain(const HD_VIEW *view, uint32 slot)
{
    HD_SELECTION *selection = &ground.selections[slot];
    if (!hd_select_cells(selection, view))
        return 0;
    if (!selection->used)
        return 1;
    _Static_assert(sizeof(HD_VIEW) == 16 * sizeof(float), "camera uniforms");
    float uniforms[HD_VECTORS * 4] = {0};
    memcpy(uniforms, view, sizeof(*view));
    uniforms[16] = uniforms[21] = uniforms[26] = 1;
    hd_lighting_uniforms(uniforms);
    vid_uniforms(uniforms, 11);
    vid_pass(ground_material);
    return vid_submit(ground.mesh, selection->indices, 0, selection->used);
}

void hd_release_terrain(void)
{
    hd_reset();
    for (uint32 i = 0; i < 4 + 4 * 6; ++i)
    {
        vid_index_free(ground.selections[i].indices);
    }
    vid_mesh_free(ground.mesh);
    memset(&ground, 0, sizeof(ground));
}

static void hd_ui_free(void);
static void hd_scene_free(void);

void hd_free(void)
{
    hd_scene_free();
    hd_ui_free();
    hd_release_terrain();
    hd_release_models();
    vid_mat_free(ground_material);
    for (uint32 i = 0; i < 4; ++i)
    {
        vid_mat_free(lights[i].paint);
        vid_target_free(lights[i].cube);
        lights[i] = (HD_LIGHTING){0};
    }
    vid_mat_free(shadow_material);
    vid_shader_free(shadow_shader);
    vid_shader_free(paint_shader);
    vid_target_free(shadows);
    shadows = NULL;
    shadow_material = NULL;
    shadow_shader = paint_shader = NULL;
    vid_shader_free(ground_shader);
    vid_tex_free(vram);
    ground_material = NULL;
    ground_shader = NULL;
    vram = NULL;
}

typedef struct
{
    uint32 first, count, blend;
} HD_UI_RUN;

typedef struct
{
    VID_GEOMETRY *mesh;
    HD_UI_RUN *runs;
    uint32 capacity, count, run_count, icons;
} HD_UI;

static HD_UI ui, second_ui, pending_ui;
static float preview[100][4][2];

void hd_preview_face(uint32 index, const MATRIX *matrix, const SVECTOR *vertices, const uint8 *indices, uint32 count)
{
    float scale = frame_current_layout()->projection;
    for (uint32 i = 0; i < count; ++i)
    {
        const SVECTOR *v = vertices + indices[i];
        float camera[3];
        for (uint32 j = 0; j < 3; ++j)
        {
            const sint16 *row = matrix->m[j];
            camera[j] = matrix->t[j] + (row[0] * (float)v->vx + row[1] * (float)v->vy + row[2] * (float)v->vz) / 4096;
        }
        float factor = scale / fmaxf(camera[2], 1);
        preview[index][i][0] = 160 + camera[0] * factor;
        preview[index][i][1] = 120 + camera[1] * factor;
    }
}

static VID_SHADER *ui_shader;

enum
{
    HD_ICON = 4
};

static VID_MATERIAL *ui_materials[HD_ICON + 1];
static sint32 icon_angle, icon_step;

static const char ui_vertex[] = "layout(location=0) in vec4 aPos; layout(location=1) in vec2 aUV;\n"
                                "layout(location=2) in vec4 aColor; layout(location=4) in float aAlpha;\n"
                                "layout(location=5) in uvec4 aTex; layout(location=6) in uvec2 aRect;\n"
                                "uniform vec4 uDraw[1]; out vec2 vUV; out vec4 vColor; out float vDepth; out vec2 vFog;\n"
                                "flat out uvec4 meta; flat out vec4 bounds; out vec2 coord;\n"
                                "void main(){\n"
                                " vec2 pos=aPos.xy-vec2(160,120);\n"
                                " float depth=0.0;bool icon=(aTex.z&32768u)!=0u;\n"
                                " if(icon){pos+=vec2(dot(aUV,uDraw[0].zw),aAlpha);depth=dot(aUV,vec2(-uDraw[0].w,uDraw[0].z))/128.0;}\n"
                                " vec2 clip=pos*uDraw[0].xy;\n"
                                " if((aTex.z&128u)!=0u)clip.x=pos.x/160.0;\n"
                                " else if((aTex.z&64u)!=0u)clip.x+=(aPos.z+float(aRect.x)-320.0)*0.5*(1.0/160.0-uDraw[0].x);\n"
                                " else if((aTex.z&12288u)!=0u)clip.x+=((aTex.z&4096u)!=0u?-80.0:80.0)*(1.0/160.0-uDraw[0].x);\n"
                                " gl_Position=vec4(clip,depth,1);\n"
                                " coord=pos+vec2(160,120); bounds=vec4(aPos.zw,vec2(aRect)); meta=aTex;\n"
                                " vUV=aUV; vColor=vec4(aColor.rgb,icon?1.0:aAlpha); vDepth=0.0; vFog=vec2(0);\n"
                                "}\n";

static const char ui_fragment[] = "flat in uvec4 meta; flat in vec4 bounds; in vec2 coord;\n" VID_PSX_SAMPLING_GLSL "uint vidPsxWord(ivec2 p){\n"
                                  " uvec4 c=uvec4(round(texelFetch(uTex,p,0)*vec4(31,31,31,1)));\n"
                                  " return c.r|(c.g<<5u)|(c.b<<10u)|(c.a<<15u);\n"
                                  "}\n"
                                  "void main(){\n"
                                  " if(any(lessThan(coord,bounds.xy))||any(greaterThanEqual(coord,bounds.zw)))discard;\n"
                                  " vec3 rgb=vColor.rgb/255.0;\n"
                                  " if((meta.z&8u)!=0u)rgb=texelFetch(uTex,ivec2(coord),0).rgb;\n"
                                  " else if((meta.z&4u)!=0u){\n"
                                  "  uint tw=meta.w; uvec2 mask=uvec2(tw,tw>>5u)&31u;\n"
                                  "  uvec2 offset=uvec2(tw>>10u,(tw>>15u)|((meta.z>>8u)<<1u));\n"
                                  "  uvec2 uv=(uvec2(ivec2(floor(vUV)))&255u&~(mask<<3u))|((offset&mask)<<3u);\n"
                                  "  uint word=vidPsxDecode(meta.x,meta.y,ivec2(uv));\n"
                                  "  vec4 c=vidPsxColor(word,(meta.z>>4u)&3u,false); if(c.a==0.0)discard;\n"
                                  "  rgb=(meta.z&1u)!=0u?c.rgb:min(vec3(1),c.rgb*vColor.rgb/128.0);\n"
                                  " }\n"
                                  " outColor=vec4(rgb,vColor.a);\n"
                                  "}\n";

static void hd_ui_reserve(uint32 count)
{
    if (count <= ui.capacity)
        return;
    uint32 capacity = ui.capacity ? ui.capacity * 2 : 4096;
    VID_GEOMETRY *mesh = vid_mesh_create_2d(capacity);
    HD_UI_RUN *runs = realloc(ui.runs, capacity * sizeof(*runs));
    if (!mesh || !runs)
        game_fail("HD interface allocation");
    if (ui.count)
        memcpy(vid_mesh_data_2d(mesh), vid_mesh_data_2d(ui.mesh), ui.count * sizeof(VID_VERTEX2D));
    vid_mesh_free(ui.mesh);
    ui.mesh = mesh;
    ui.capacity = capacity;
    ui.runs = runs;
}

static void hd_ui_emit(const GpuDrawPrimitive *draw, uint32 blend, uint32 stp, float alpha, uint32 layout)
{
    uint32 count = draw->count == 3 ? 3 : 6;
    hd_ui_reserve(ui.count + count);
    if (!ui.run_count || ui.runs[ui.run_count - 1].blend != blend)
        ui.runs[ui.run_count++] = (HD_UI_RUN){ui.count, 0, blend};
    ui.runs[ui.run_count - 1].count += count;
    sint32 base = draw->clip[0] >= 320 ? 320 : 0;
    VID_VERTEX2D *vertices = vid_mesh_data_2d(ui.mesh) + ui.count;
    ui.count += count;
    const GpuDrawVertex *a = draw->vertex;
    const GpuDrawVertex *b = a + 1;
    for (uint32 i = 0; i < count; ++i)
    {
        static const uint8 order[6] = {0, 1, 2, 2, 1, 3};
        uint32 corner = order[i];
        const GpuDrawVertex *v = a + (draw->count == 2 ? corner & 1 : corner);
        float x = (float)v->x - base, y = (float)v->y;
        if (draw->count == 2)
        {
            sint32 horizontal = abs(b->x - a->x) >= abs(b->y - a->y);
            x += horizontal ? (v->x >= (v == a ? b->x : a->x)) : (corner >> 1);
            y += horizontal ? (corner >> 1) : (v->y >= (v == a ? b->y : a->y));
        }
        uint32 window = draw->texture_window;
        uint32 flags = layout | (draw->flags & 7) | (stp << 4) | ((window >> 16 & 15) << 8);
        if (match_settings.local_players > 1 && draw->clip[2] - draw->clip[0] < 320)
            flags |= 64;
        else if (match_settings.pause_player && frame_render.view_width == 160 && !layout)
        {
            const PLAYER_VIEW *view = &frame_current_layout()->views[match_settings.pause_player - 1];
            flags |= view->x ? 8192 : 4096;
        }
        vertices[i] = (VID_VERTEX2D){
            .pos = {x, y, (float)(draw->clip[0] - base), (float)draw->clip[1]},
              .uv = {(float)v->u, (float)v->v},
              .color = {(uint8)(v->rgb >> 16), (uint8)(v->rgb >> 8), (uint8)v->rgb, 255},
              .alpha = alpha, .tex = {draw->page, draw->clut, (uint16)flags, (uint16)window},
              .rect = {(uint16)(draw->clip[2] - base), (uint16)draw->clip[3]}
        };
    }
}

/* keep the original HUD ordering but submit all faces before projection */
static void hd_ui_icon(const GpuDrawPrimitive *draw, const PICKUP_MESH *mesh)
{
    if (!mesh->face_count)
        return;
    hd_ui_reserve(ui.count + 6 * mesh->face_count);
    sint32 base = draw->clip[0] >= 320 ? 320 : 0;
    sint32 right = draw->clip[2] - base, bottom = draw->clip[3];
    uint16 flags = 32768;
    if (match_settings.local_players > 1 && draw->clip[2] - draw->clip[0] < 320)
        flags |= 64;
    HD_UI_RUN *run = &ui.runs[ui.run_count++];
    *run = (HD_UI_RUN){ui.count, 0, HD_ICON};
    VID_VERTEX2D *vertices = vid_mesh_data_2d(ui.mesh);
    const float scale = 2.0f * 230.0f / 4096.0f;
    for (uint32 i = 0; i < mesh->face_count; ++i)
    {
        const PICKUP_FACE *face = &mesh->faces[i];
        uint32 count = face->color & 0x08000000 ? 6 : 3;
        for (uint32 j = 0; j < count; ++j)
        {
            static const uint8 order[] = {0, 1, 2, 2, 1, 3};
            uint32 k = order[j];
            const SVECTOR *v = mesh->vertices + face->indices[k];
            uint32 color = k ? face->other_colors[k - 1] : face->color;
            vertices[ui.count++] = (VID_VERTEX2D){
                .pos = {right - 35.0f, bottom - 39.0f, (float)(draw->clip[0] - base), (float)draw->clip[1]},
                  .uv = {scale * v->vx, scale * v->vz},
                  .alpha = scale * v->vy, .color = {(uint8)color, (uint8)(color >> 8), (uint8)(color >> 16), 255},
                  .tex = {0, 0, flags},
                  .rect = {(uint16)right, (uint16)bottom}
            };
        }
        run->count += count;
    }
}

static void hd_ui_capture(void *context, const GpuDrawPrimitive *draw)
{
    if (!draw)
        return;
    const FRAME_PACKETS *packets = context;
    uintptr offset = (uintptr)gpu_draw_observer_source(NULL) - (uintptr)packets;
    if (offset >= sizeof(*packets) || (offset >= offsetof(FRAME_PACKETS, commands) && offset < offsetof(FRAME_PACKETS, pause) + offsetof(PAUSE_PACKETS, title)))
        return;
    if (offset < sizeof(packets->players))
    {
        uintptr field = offset % sizeof(PLAYER_HUD);
        if (field < sizeof(packets->players[0].icon))
        {
            uint32 player = (uint32)(offset / sizeof(PLAYER_HUD));
            if (!(ui.icons & (1u << player)))
            {
                ui.icons |= 1u << player;
                hd_ui_icon(draw, &terrain.pickup_meshes[packets->players[player].icon_mesh]);
            }
            return;
        }
    }
    if (offset >= offsetof(FRAME_PACKETS, preview) && offset < offsetof(FRAME_PACKETS, commands))
    {
        uint32 face = (uint32)(offset - offsetof(FRAME_PACKETS, preview)) / sizeof(POLY_G4);
        uint32 start = ui.count;
        hd_ui_emit(draw, VID_BLEND_NONE, 0, 1, 0);
        VID_VERTEX2D *vertices = vid_mesh_data_2d(ui.mesh);
        for (uint32 i = start; i < ui.count; ++i)
        {
            static const uint8 order[6] = {0, 1, 2, 2, 1, 3};
            memcpy(vertices[i].pos, preview[face][order[i - start]], sizeof(float) * 2);
        }
        return;
    }
    uint32 layout = offset >= offsetof(FRAME_PACKETS, borders) && offset < offsetof(FRAME_PACKETS, flash_mode) ? 128 : 0;
    if (!(draw->flags & GPU_DRAW_BLEND))
    {
        hd_ui_emit(draw, VID_BLEND_NONE, 0, 1, layout);
        return;
    }
    static const uint8 modes[4] = {VID_BLEND_ALPHA, VID_BLEND_ADD, VID_BLEND_SUBTRACT, VID_BLEND_ADD};
    static const float intensity[4] = {0.5f, 1, 1, 0.25f};
    uint32 mode = draw->page >> 5 & 3;
    if (draw->flags & GPU_DRAW_TEXTURE)
        hd_ui_emit(draw, VID_BLEND_NONE, 1, 1, layout);
    hd_ui_emit(draw, modes[mode], 2, intensity[mode], layout);
}

static void hd_swap_ui(void)
{
    HD_UI temporary = ui;
    ui = second_ui;
    second_ui = temporary;
}

static void hd_swap_pending(void)
{
    HD_UI temporary = ui;
    ui = pending_ui;
    pending_ui = temporary;
}

void hd_ui_begin(FRAME_PACKETS *packets)
{
    if (!frame_render.first_player && match_settings.local_players > 2)
        hd_swap_pending();
    if (frame_render.first_player)
        hd_swap_ui();
    ui.count = ui.run_count = ui.icons = 0;
    gpu_set_draw_observer(hd_ui_capture, packets);
}

void hd_ui_end(void)
{
    gpu_set_draw_observer(NULL, NULL);
    if (ui.count)
        vid_mesh_commit_range(ui.mesh, 0, ui.count);
    if (frame_render.first_player)
    {
        hd_swap_ui();
        hd_swap_pending();
    }
    else if (match_settings.local_players > 2)
        hd_swap_pending();
}

static sint32 hd_draw_ui(VID_RECT viewport)
{
    if (!ui.count)
        return 1;
    if (!ui_shader)
        ui_shader = vid_shader_create(ui_vertex, ui_fragment);
    if (!ui_shader)
        return 0;
    float angle = (icon_angle - icon_step * (1.0f - render_phase)) * RAD12;
    float scale[4] = {viewport.h / (120.0f * viewport.w), -1.0f / 120.0f, cosf(angle), sinf(angle)};
    vid_viewport(viewport);
    vid_uniforms(scale, 1);
    for (uint32 i = 0; i < ui.run_count; ++i)
    {
        HD_UI_RUN run = ui.runs[i];
        VID_MATERIAL *material = ui_materials[run.blend];
        if (!material)
        {
            material = vid_mat_create();
            if (!material)
                return 0;
            ui_materials[run.blend] = material;
            VID_MATERIAL_DATA *data = vid_mat_data(material);
            data->shader = ui_shader;
            data->texture = vram;
            data->depth_test = data->depth_write = run.blend == HD_ICON;
            data->blend = run.blend == HD_ICON ? VID_BLEND_NONE : run.blend;
            vid_mat_commit(material);
        }
        if (run.blend == HD_ICON && !vid_clear_depth())
            return 0;
        if (!vid_draw(ui.mesh, run.first, run.count, material))
            return 0;
    }
    return 1;
}

void hd_page_begin(FRAME_PACKETS *packets)
{
    hd_ui_begin(packets);
    hd_ui_reserve(6);
    ui.runs[0] = (HD_UI_RUN){0, 6, VID_BLEND_NONE};
    ui.run_count = 1;
    ui.count = 6;
    VID_VERTEX2D *out = vid_mesh_data_2d(ui.mesh);
    for (uint32 i = 0; i < 6; ++i)
    {
        static const uint8 order[6] = {0, 1, 2, 2, 1, 3};
        out[i] = (VID_VERTEX2D){
            .pos = {order[i] & 1 ? 320 : 0, order[i] & 2 ? 240 : 0},
              .alpha = 1, .tex = {0, 0, 8},
              .rect = {320, 240}
        };
    }
}

sint32 hd_page_present(void)
{
    sint32 w, h;
    vid_resize(&w, &h);
    if (w <= 0 || h <= 0)
        return 1;
    if (!hd_sync_vram(0) || !vid_begin(0, 0, 0))
        return 0;
    if (!hd_draw_ui((VID_RECT){0, 0, w, h}))
    {
        vid_cancel();
        return 0;
    }
    return vid_end();
}

static void hd_ui_free(void)
{
    for (uint32 i = 0; i <= HD_ICON; ++i)
    {
        vid_mat_free(ui_materials[i]);
        ui_materials[i] = NULL;
    }
    vid_shader_free(ui_shader);
    ui_shader = NULL;
    vid_mesh_free(ui.mesh);
    free(ui.runs);
    ui = (HD_UI){0};
    vid_mesh_free(pending_ui.mesh);
    free(pending_ui.runs);
    pending_ui = (HD_UI){0};
    vid_mesh_free(second_ui.mesh);
    free(second_ui.runs);
    second_ui = (HD_UI){0};
}

typedef struct
{
    MATRIXF transform, previous, rendered;
    uintptr identity, owner;
    VID_GEOMETRY *mesh;
    uint32 brightness;
    sint32 trail;
    uint32 section, kind, parent, mesh_group;
    float radius;
    uint32 first, count, blend;
    sint32 billboard, sky, invisible, textured;
} HD_PART;

typedef struct
{
    VID_GEOMETRY *mesh;
    HD_PART *parts;
    uint32 capacity, used, part_capacity, count;
    VID_MATERIAL *materials[7];
    SVECTOR *samples;
    uint32 sample_capacity;
} HD_SCENE;

static HD_SCENE scene;
static HD_PART *history;
static uint32 history_capacity;

static void hd_interpolate(MATRIXF *out, const MATRIXF *a, const MATRIXF *b, float phase)
{
    if (phase <= 0)
    {
        *out = *a;
        return;
    }
    if (phase >= 1 || !memcmp(a, b, sizeof(*a)))
    {
        *out = *b;
        return;
    }
    QUATF qa, qb, result;
    MATRIXF left = *a, right = *b;
    float scale[3];
    for (uint32 row = 0; row < 3; ++row)
    {
        float x = 0, y = 0;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            x += a->m[row][axis] * a->m[row][axis];
            y += b->m[row][axis] * b->m[row][axis];
        }
        x = sqrtf(x);
        y = sqrtf(y);
        scale[row] = x + (y - x) * phase;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            left.m[row][axis] = x ? a->m[row][axis] / x : y ? b->m[row][axis] / y : row == axis;
            right.m[row][axis] = y ? b->m[row][axis] / y : left.m[row][axis];
        }
    }
    MatrixQuatf(&left, &qa);
    MatrixQuatf(&right, &qb);
    SlerpQuatf(&qa, &qb, phase, &result);
    QuatMatrixf(&result, out);
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            out->m[row][axis] *= scale[row];
        }
        out->t[row] = a->t[row] + (b->t[row] - a->t[row]) * phase;
    }
}

static uint32 camera_cuts;

void hd_camera_cut(uint32 player)
{
    camera_cuts |= 1u << player;
}

void hd_forget_object(const void *object)
{
    for (uint32 i = 0; i < 4; ++i)
    {
        if (lights[i].owner == (uintptr)object)
            hd_camera_cut(i);
    }
    for (uint32 i = 0; i < scene.count; ++i)
    {
        if (scene.parts[i].identity == (uintptr)object)
            scene.parts[i].identity = 0;
    }
}

static void hd_scene_free(void)
{
    for (uint32 i = 0; i < 7; ++i)
    {
        vid_mat_free(scene.materials[i]);
    }
    vid_mesh_free(scene.mesh);
    free(history);
    history = NULL;
    history_capacity = 0;
    free(scene.samples);
    free(scene.parts);
    scene = (HD_SCENE){0};
}

static void hd_matrix(MATRIXF *out, const MATRIX *matrix)
{
    for (uint32 i = 0; i < 3; ++i)
    {
        out->t[i] = (float)matrix->t[i];
        for (uint32 j = 0; j < 3; ++j)
        {
            out->m[i][j] = matrix->m[i][j] / 4096.0f;
        }
    }
}

static HD_PART *hd_part(const MATRIXF *transform, uint32 blend)
{
    if (scene.count == scene.part_capacity)
    {
        uint32 capacity = scene.part_capacity ? scene.part_capacity * 2 : 128;
        HD_PART *parts = realloc(scene.parts, capacity * sizeof(*parts));
        if (!parts)
            game_fail("HD scene allocation");
        scene.parts = parts;
        scene.part_capacity = capacity;
    }
    HD_PART *part = &scene.parts[scene.count++];
    *part = (HD_PART){.first = scene.used, .blend = blend};
    if (transform)
        part->transform = *transform;
    else
        IdentityMatrixf(&part->transform);
    return part;
}

static uint32 hd_expand(HD_PART *part, VID_VERTEX16 *out, uint32 slot, const SVECTOR *vertices, const uint8 *indices, const uint32 *colors, sint32 gouraud, const WORLD_UV *uv, uint32 corners)
{
    hd_face(out, vertices, indices, colors, gouraud, uv, corners);
    if (corners == 4)
    {
        out[5] = out[3];
        out[4] = out[1];
        out[3] = out[2];
    }
    uint32 count = corners == 4 ? 6 : 3;
    for (uint32 i = 0; i < count; ++i)
    {
        out[i].pos[3] = (sint16)(slot);
        float x = out[i].pos[0], y = out[i].pos[1], z = out[i].pos[2];
        float radius = x * x + y * y + z * z;
        if (radius > part->radius)
            part->radius = radius;
    }
    part->textured = uv != NULL;
    part->count += count;
    return count;
}

static void hd_polygon(HD_PART *part, const SVECTOR *vertices, const uint8 *indices, const uint32 *colors, sint32 gouraud, const WORLD_UV *uv, uint32 corners)
{
    if (scene.used + 6 > scene.capacity)
    {
        uint32 capacity = scene.capacity ? scene.capacity * 2 : 8192;
        VID_GEOMETRY *mesh = vid_mesh_create_16(capacity);
        if (!mesh)
            game_fail("HD mesh allocation");
        if (scene.used)
            memcpy(vid_mesh_data_16(mesh), vid_mesh_data_16(scene.mesh), scene.used * sizeof(VID_VERTEX16));
        vid_mesh_free(scene.mesh);
        scene.mesh = mesh;
        scene.capacity = capacity;
    }
    VID_VERTEX16 *out = vid_mesh_data_16(scene.mesh) + scene.used;
    scene.used += hd_expand(part, out, (scene.count - 1) % HD_BATCH, vertices, indices, colors, gouraud, uv, corners);
}

static void hd_backdrop(void)
{
    const WORLD_BACKDROP *sky = &terrain.backdrop;
    HD_PART *part = hd_part(NULL, 0);
    part->sky = 1;
    for (uint32 i = sky->flat_count; i; --i)
    {
        const BACKDROP_QUAD *quad = &sky->flat[i - 1];
        hd_polygon(part, quad->vertices, NULL, &quad->flat[0].rgbc.rgbc, 0, NULL, 4);
    }
    part = hd_part(NULL, 0);
    part->sky = 2;
    for (uint32 i = sky->shaded_count; i; --i)
    {
        const BACKDROP_QUAD *quad = &sky->shaded[i - 1];
        uint32 colors[4];
        for (uint32 k = 0; k < 4; ++k)
        {
            colors[k] = quad->shaded[0].p[k].rgbc.rgbc;
        }
        hd_polygon(part, quad->vertices, NULL, colors, 1, NULL, 4);
    }
    part = hd_part(NULL, 0);
    part->sky = 1;
    for (uint32 i = sky->textured_count; i; --i)
    {
        const BACKDROP_QUAD *quad = &sky->textured[i - 1];
        const POLY_FT4 *face = &quad->textured[0];
        const POINT_T *p = face->p;
        WORLD_UV uv = {(uint16)p[0].uv_attr, p[0].attr, (uint16)p[1].uv_attr, p[1].attr, (uint16)p[2].uv_attr, (uint16)p[3].uv_attr};
        uint32 color = face->rgbc.code & 1 ? 0x808080 : face->rgbc.rgbc;
        hd_polygon(part, quad->vertices, NULL, &color, 0, &uv, 4);
    }
}

static void hd_sprite(const SVECTOR *center, sint32 w, sint32 h, uint32 color, const WORLD_UV *texture, uint32 blend, sint32 angle)
{
    HD_PART *part = hd_part(NULL, blend);
    part->billboard = 1;
    part->transform.t[0] = (float)center->vx;
    part->transform.t[1] = (float)center->vy;
    part->transform.t[2] = (float)center->vz;
    if (angle)
        RotMatrixZf(angle * RAD12, &part->transform);
    sint16 x = (sint16)(w / 2), y = (sint16)(h / 2);
    SVECTOR vertices[4] = {
        {-x, -y},
        {x,  -y},
        {-x, y },
        {x,  y },
    };
    hd_polygon(part, vertices, NULL, &color, 0, texture, 4);
}

static void hd_animate_billboard(const WORLD_UV *uv)
{
    if (((uv->page >> 7) & 3) != 1)
        return;
    VID_VERTEX16 *v = vid_mesh_data_16(scene.mesh) + scene.used - 6;
    uint32 x = (uv->page & 15) * 64 + v->tex[2] / 2;
    uint32 y = gpu_texture_page_y(uv->page) + v->tex[3];
    for (uint32 i = 0; i < terrain.animation_count; ++i)
    {
        const WORLD_TEXTURE_ANIMATION *a = &terrain.animations[i];
        const PSX_RECT *r = &a->rectangle;
        if (x != (uint32)r->x || y != (uint32)r->y || r->w != 32 || r->h != 64 || a->frame_count < 2 || !terrain.frames[i])
            continue;
        /* the game uploads one animation per step in round-robin order */
        uint32 age = (terrain.next_animation + terrain.animation_count - 1 - i) % terrain.animation_count;
        for (uint32 j = 0; j < 6; ++j)
        {
            v[j].extra[1] = (float)((i + 1) * 16 + age);
            v[j].extra[2] = 1.0f / terrain.animation_count;
        }
        break;
    }
}

static sint32 hd_attachment(MATRIXF *local, const VEHICLE_GROUP *group, const VEHICLE_STATE *car)
{
    sint32 kind = group->kind;
    VECTORF angles = {0};
    IdentityMatrixf(local);
    if (kind < 0 || (kind >= 4 && !car->transform))
        return 1;
    if (kind >= 4 && car->type == 8)
        return (uint32)kind == car->lights.frame + 4;
    for (uint32 i = 0; i < 3; ++i)
    {
        local->t[i] = (float)group->center[i];
    }
    if (kind < 4 || car->type == 7 || car->type == 14)
    {
        static const uint8 wheels[] = {0, 1, 3, 2};
        uint32 index = kind < 4 ? wheels[kind] : kind == 4 ? 3 : 2;
        const VEHICLE_WHEEL *wheel = &car->wheels[index];
        /* center axel's wheels in the two units of clearance between the brackets */
        if (car->type == 1 && (kind == 2 || kind == 3))
            local->t[0] += kind == 2 ? 1.0f : -1.0f;
        local->t[1] += wheel->compression;
        angles.vx = (sint16)wheel->phase * RAD12;
        if (kind == 1 || kind == 3)
            angles.vx = -angles.vx;
        if (kind == 0 || kind == 1)
            angles.vy = wheel->steering * RAD12;
        if (kind == 1 || kind == 3)
            angles.vy += 2048 * RAD12;
    }
    else if (!car->type)
        angles.vz = car->drill.phase * RAD12;
    else if (car->type == 11)
    {
        if ((uint32)kind != car->beacon.frame + 4)
            return 0;
        angles.vy = car->beacon.angle * RAD12;
    }
    else
        angles.vy = car->steering_angle * RAD12;
    RotMatrixYXZf(&angles, local);
    return 1;
}

static void hd_model_group(HD_PART *part, const VEHICLE_MODEL *model, const VEHICLE_MESH_RANGE *range, uint32 color)
{
    for (sint32 j = 0; j < range->face_count; ++j)
    {
        const VEHICLE_FACE *face = &model->faces[range->first_face + j];
        uint32 code = face->color >> 24 & 127;
        if (code != 36 && code != 44)
            continue;
        WORLD_UV texture;
        memcpy(&texture, &face->u0, sizeof(texture));
        hd_polygon(part, model->vertices + range->first_vertex, face->vertices, &color, 0, &texture, code == 36 ? 3 : 4);
    }
}

typedef struct HD_MODEL
{
    struct HD_MODEL *next;
    const VEHICLE_MODEL *model;
    uint32 damage;
    VID_GEOMETRY *mesh;
    HD_PART groups[];
} HD_MODEL;

static HD_MODEL *models;

void hd_release_models(void)
{
    while (models)
    {
        HD_MODEL *next = models->next;
        vid_mesh_free(models->mesh);
        free(models);
        models = next;
    }
}

static HD_MODEL *hd_model(const VEHICLE_MODEL *model, uint32 damage, uint32 type)
{
    for (HD_MODEL *item = models; item; item = item->next)
    {
        if (item->model == model && item->damage == damage)
            return item;
    }
    uint32 count = model->geometry->group_count;
    HD_MODEL *item = calloc(1, sizeof(*item) + count * sizeof(HD_PART));
    if (!item)
        game_fail("HD model cache");
    item->model = model;
    item->damage = damage;
    item->next = models;
    models = item;
    uint32 capacity = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        const VEHICLE_MESH_RANGE *range = &model->groups[i].ranges[damage];
        for (sint32 j = 0; j < range->face_count; ++j)
        {
            uint32 code = model->faces[range->first_face + j].color >> 24 & 127;
            capacity += code == 36 ? 3 : code == 44 ? 6 : 0;
        }
    }
    if (!capacity)
        return item;
    item->mesh = vid_mesh_create_16(capacity);
    if (!item->mesh)
        game_fail("HD vehicle mesh");
    VID_VERTEX16 *vertices = vid_mesh_data_16(item->mesh);
    uint32 used = 0, white = 0x808080;
    for (uint32 i = 0; i < count; ++i)
    {
        const VEHICLE_MESH_RANGE *range = &model->groups[i].ranges[damage];
        HD_PART *part = &item->groups[i];
        part->first = used;
        for (sint32 j = 0; j < range->face_count; ++j)
        {
            const VEHICLE_FACE *face = &model->faces[range->first_face + j];
            uint32 code = face->color >> 24 & 127;
            if (code != 36 && code != 44)
                continue;
            WORLD_UV texture;
            memcpy(&texture, &face->u0, sizeof(texture));
            uint32 added = hd_expand(part, vertices + used, i % HD_BATCH, model->vertices + range->first_vertex, face->vertices, &white, 0, &texture, code == 36 ? 3 : 4);
            /* spectre maps a 32 pixel wheel to 0..30, offsetting the hub from the axle */
            if (type == 10 && model->groups[i].kind >= 0 && model->groups[i].kind < 4)
            {
                for (uint32 k = used; k < used + added; ++k)
                {
                    VID_VERTEX16 *v = vertices + k;
                    if (!v->tex[2] && !v->tex[3] && v->rect[0] == 31 && v->rect[1] == 31)
                    {
                        v->uv[0] = v->uv[0] ? 32 : 0;
                        v->uv[1] = v->uv[1] ? 32 : 0;
                        v->rect[0] = v->rect[1] = 32;
                    }
                }
            }
            used += added;
        }
    }
    vid_mesh_commit(item->mesh);
    vid_mesh_static(item->mesh);
    return item;
}

static void hd_vehicle(const GAME_OBJECT *object)
{
    const VEHICLE_STATE *car = &object->vehicle;
    const VEHICLE_MODEL *model = car->models[0];
    MATRIXF pose;
    hd_matrix(&pose, &car->pose);
    if (car->flip_timer)
    {
        float s = abs((sint32)car->flip_timer - 6) / 6.0f;
        VECTORF scale = {s, s, s};
        ScaleMatrixf(&pose, &scale);
    }
    uint32 sum = 0;
    for (uint32 i = 0; i < 4; ++i)
    {
        const VEHICLE_PARTICLE *point = &car->particles[i];
        sum += world_sample_light(point->position[0], point->position[2]);
    }
    uint32 light = (sum * 255 / 60 + 1) / 2;
    light += (car->damage_brightness * light + 2048) >> 12;
    light = light < 32 ? 32 : light > 140 ? 140 : light;
    /* keep attachments in local space until the body pose has been interpolated */
    HD_MODEL *cache = hd_model(model, car->damaged, car->type);
    HD_PART *body = hd_part(&pose, 0);
    body->owner = (uintptr)object;
    body->section = 0xFFFFFFFF;
    uint32 parent = scene.count;
    if (car->gun_position.pad)
    {
        const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[6];
        hd_sprite(&car->gun_position, sprite->width / 4, sprite->height / 4, 0x404040, sprite->frames[0], 1, 0);
        scene.parts[scene.count - 1].owner = (uintptr)object;
        scene.parts[scene.count - 1].section = 2 * model->geometry->group_count;
    }
    for (uint32 i = 0; i < model->geometry->group_count; ++i)
    {
        const VEHICLE_GROUP *group = &model->groups[i];
        const VEHICLE_MESH_RANGE *range = &group->ranges[car->damaged];
        MATRIXF local;
        if (!range->face_count || !hd_attachment(&local, group, car))
            continue;
        /* alternate head meshes share a single rotating joint */
        uint32 joint = group->kind >= 4 && (car->type == 11 || car->type == 8) ? model->geometry->group_count * 2 + 1 : i;
        HD_PART *part = hd_part(&local, car->invisibility ? 3 : 0);
        part->parent = parent;
        part->mesh_group = i;
        part->owner = (uintptr)object;
        part->section = joint;
        part->invisible = car->invisibility && !car->freeze_timer;
        part->mesh = cache->mesh;
        part->first = cache->groups[i].first;
        part->count = cache->groups[i].count;
        part->radius = cache->groups[i].radius;
        part->textured = 1;
        part->brightness = light;
        if (car->freeze_timer)
        {
            HD_PART *ice = hd_part(&local, 1);
            ice->parent = parent;
            ice->owner = (uintptr)object;
            ice->section = joint + model->geometry->group_count;
            uint32 tint = (light < 127 ? light : 127) * 2;
            uint32 white = tint * 0x010101, cyan = tint * 0x010100, blue = tint << 16;
            for (sint32 j = 0; j < range->face_count; ++j)
            {
                const VEHICLE_FACE *face = model->faces + range->first_face + j;
                uint32 code = face->color >> 24 & 127;
                uint32 tri[3] = {white, cyan, blue}, quad[4] = {cyan, blue, cyan, white};
                if (code == 36 || code == 44)
                    hd_polygon(ice, model->vertices + range->first_vertex, face->vertices, code == 36 ? tri : quad, 1, NULL, code == 36 ? 3 : 4);
            }
        }
    }
}

static void hd_effect_mesh(const MATRIXF *pose, uint32 index, const uint32 *tint)
{
    const EFFECT_MESH *mesh = &terrain.effect_meshes[index];
    HD_PART *part = NULL;
    for (uint32 i = 0; i < mesh->face_count; ++i)
    {
        const EFFECT_FACE *face = &mesh->faces[i];
        uint32 mode = face->uv->page >> 5 & 3;
        uint32 blend = face->opcode & 2 ? (mode ? mode : 4) : 0;
        if (!part || part->blend != blend)
            part = hd_part(pose, blend);
        uint32 color = tint ? *tint : face->gray * 0x010101;
        hd_polygon(part, mesh->vertices, face->indices, &color, 0, face->uv, face->opcode & 8 ? 4 : 3);
    }
}

static void hd_trail(const GAME_OBJECT *object)
{
    uint32 count = object->projectile.trail_count;
    if (count < 2)
        return;
    uint32 step = object->projectile.trail_blue << 16 | object->projectile.trail_green << 8 | object->projectile.trail_red;
    uint32 index = object->projectile.trail_index + 1;
    if (index >= count)
        index = 0;
    HD_PART *part = hd_part(NULL, 1);
    part->trail = 1;
    for (uint32 i = 1; i < count; ++i)
    {
        uint32 next = (index + 1) % count;
        uint32 colors[4] = {step * (i - 1), step * i, step * (i - 1), step * i};
        const SVECTOR(*points)[8] = object->projectile.trail;
        SVECTOR a[4] = {points[0][index], points[0][next], points[2][index], points[2][next]};
        SVECTOR b[4] = {points[2][index], points[2][next], points[1][index], points[1][next]};
        hd_polygon(part, b, NULL, colors, 1, NULL, 4);
        hd_polygon(part, a, NULL, colors, 1, NULL, 4);
        index = next;
    }
}

static void hd_streak(const MATRIXF *pose, const SVECTOR *center, uint32 frame, uint32 color, sint32 crossed)
{
    const EFFECT_ANIMATION *sprite = &terrain.effect_sprites[0];
    hd_sprite(center, sprite->width, sprite->height, color, sprite->frames[0], 1, 0);
    const WORLD_UV *uv = terrain.effect_animations[3].frames[frame];
    SVECTOR horizontal[4] = {
        {-70, 0, -400},
        {70,  0, -400},
        {-70, 0, 0   },
        {70,  0, 0   },
    };
    HD_PART *part = hd_part(pose, 1);
    hd_polygon(part, horizontal, NULL, &color, 0, uv, 4);
    if (crossed)
    {
        SVECTOR vertical[4] = {
            {0, 70,  -400},
            {0, -70, -400},
            {0, 70,  0   },
            {0, -70, 0   },
        };
        hd_polygon(part, vertical, NULL, &color, 0, uv, 4);
    }
}

static void hd_projectile(const GAME_OBJECT *object)
{
    const PROJECTILE_BEHAVIOR *behavior = object->projectile.behavior;
    sint32 streak = behavior->draw == projectile_draw_freeze || behavior->draw == projectile_draw_napalm;
    if (object->projectile.trail_type == 1 && (streak || behavior->draw == projectile_draw_standard || behavior->draw == projectile_draw_mortar))
        hd_trail(object);
    if (object->projectile.fade_timer && behavior->draw != projectile_draw_ricochet && behavior->draw != projectile_draw_flower_power)
        return;
    MATRIXF pose;
    hd_matrix(&pose, &object->projectile.transform);
    if (streak)
        hd_streak(&pose, &object->projectile.current, object->projectile.frame, behavior->draw == projectile_draw_freeze ? 0xA00000 : 0x808080, 1);
    else if (behavior->draw == projectile_draw_sweet_tooth)
    {
        const VEHICLE_MODEL *model = object->projectile.model;
        hd_model_group(hd_part(&pose, 0), model, &model->groups[object->projectile.model_group].ranges[0], 0x808080);
    }
    else
    {
        uint32 mesh;
        if (behavior->draw == projectile_draw_standard)
            mesh = 0;
        else if (behavior->draw == projectile_draw_grimm_and_primeval)
            mesh = 1;
        else if (behavior->draw == projectile_draw_ricochet)
            mesh = 8;
        else if (behavior->draw == projectile_draw_mortar)
            mesh = 4;
        else if (behavior->draw == projectile_draw_roadkill_and_primeval || behavior->draw == projectile_draw_flower_power)
        {
            float angle = (object->projectile.age & 31) * (128 * RAD12);
            RotMatrixYf(angle, &pose);
            mesh = behavior->draw == projectile_draw_flower_power ? 6 : 3;
            if (mesh == 3)
                RotMatrixXf(-2 * angle, &pose);
        }
        else
            return;
        hd_effect_mesh(&pose, mesh, NULL);
    }
}

static sint16 hd_ring_coordinate(float value)
{
    return (sint16)(value < 0 ? value - 0.5f : value + 0.5f);
}

static void hd_ring(const SHOCK_RING *ring)
{
    MATRIXF pose;
    hd_matrix(&pose, &ring->transform);
    HD_PART *part = hd_part(&pose, 1);
    part->trail = 1;
    sint32 inner = hd_ring_coordinate(ring->inner_scale * (ring->radius / 4096.0f));
    SVECTOR vertices[4] = {
        {ring->radius, 0, 0},
        {0},
        {inner, -ring->height, 0},
        {0},
    };
    for (uint32 i = 1; i <= 32; ++i)
    {
        float angle = (i & 31) * (128 * RAD12);
        float x = cosf(angle), z = -sinf(angle);
        vertices[1] = (SVECTOR){hd_ring_coordinate(x * ring->radius), 0, hd_ring_coordinate(z * ring->radius)};
        vertices[3] = (SVECTOR){hd_ring_coordinate(x * inner), -ring->height, hd_ring_coordinate(z * inner)};
        hd_polygon(part, vertices, NULL, &ring->color, 0, ring->texture, 4);
        vertices[0] = vertices[1];
        vertices[2] = vertices[3];
    }
}

static void hd_debris(const DEBRIS *debris)
{
    MATRIXF pose;
    hd_matrix(&pose, &debris->transform);
    const uint32 *words = debris->packet;
    uint32 code = words[1] >> 24;
    uint32 stride = code >= 52 ? 3 : 2;
    uint32 count = code & 8 ? 4 : 3;
    uint32 colors[4] = {words[1]};
    uint16 coords[4] = {0};
    for (uint32 i = 0; i < count; ++i)
    {
        coords[i] = (uint16)words[3 + i * stride];
        if (code >= 52)
            colors[i] = words[1 + i * stride];
    }
    WORLD_UV uv = {coords[0], words[3] >> 16, coords[1], words[3 + stride] >> 16, coords[2], coords[3]};
    hd_polygon(hd_part(&pose, 0), debris->vertices, NULL, colors, code >= 52, &uv, count);
}

static void hd_beam(const BEAM *beam)
{
    SVECTOR corners[4];
    for (uint32 side = 0; side < 2; ++side)
    {
        sint32 scale = side ? 256 : -256;
        for (uint32 endpoint = 0; endpoint < 2; ++endpoint)
        {
            SVECTOR v = endpoint ? beam->current : beam->origin;
            v.vx += (beam->transform.m[0][0] * scale) >> 12;
            v.vy += (beam->transform.m[1][0] * scale) >> 12;
            v.vz += (beam->transform.m[2][0] * scale) >> 12;
            corners[side * 2 + endpoint] = v;
        }
    }
    uint32 color = 0x585858;
    HD_PART *part = hd_part(NULL, 1);
    part->trail = 1;
    hd_polygon(part, corners, NULL, &color, 0, terrain.effect_sprites[7].frames[0], 4);
}

static void hd_capture_object(const GAME_OBJECT *object)
{
    const SVECTOR center = {object->position[0], object->position[1], object->position[2]};
    MATRIXF matrix;
    switch (object->kind)
    {
        case 0:
            hd_vehicle(object);
            break;
        case 1:
        {
            const SVECTOR *a = &object->projectile.current;
            const SVECTOR *b = &object->projectile.previous;
            /* the first matrix column spans the tracer from its head to its tail */
            SVECTOR points[4] = {
                {0},
                {1},
                {0},
                {1},
            };
            IdentityMatrixf(&matrix);
            matrix.t[0] = a->vx;
            matrix.t[1] = a->vy;
            matrix.t[2] = a->vz;
            matrix.m[0][0] = b->vx - a->vx;
            matrix.m[1][0] = b->vy - a->vy;
            matrix.m[2][0] = b->vz - a->vz;
            uint32 colors[4] = {0xFFFF, 255, 0xFFFF, 255};
            HD_PART *part = hd_part(&matrix, 0);
            hd_polygon(part, points, NULL, colors, 1, NULL, 4);
            VID_VERTEX16 *v = vid_mesh_data_16(scene.mesh) + part->first;
            static const uint8 endpoint[] = {0, 1, 0, 0, 1, 1};
            static const sint8 side[] = {-1, -1, 1, 1, -1, 1};
            for (uint32 i = 0; i < 6; ++i)
            {
                v[i].extra[0] = endpoint[i] ? -1.0f : 1.0f;
                v[i].extra[3] = (float)(endpoint[i] ? -side[i] : side[i]);
            }
            break;
        }
        case 2:
        {
            const GAME_PICKUP *pickup = &object->pickup;
            if (pickup->state != PICKUP_ACTIVE)
                break;
            const PICKUP_MESH *mesh = pickup->geometry;
            IdentityMatrixf(&matrix);
            RotMatrixYf(pickup->angle * RAD12, &matrix);
            for (uint32 i = 0; i < 3; ++i)
            {
                matrix.t[i] = (float)pickup->transform.t[i];
            }
            HD_PART *part = hd_part(&matrix, 0);
            for (uint32 i = 0; i < mesh->face_count; ++i)
            {
                const PICKUP_FACE *face = &mesh->faces[i];
                uint32 colors[4] = {face->color, face->other_colors[0], face->other_colors[1], face->other_colors[2]};
                hd_polygon(part, mesh->vertices, face->indices, colors, 1, NULL, face->color & 0x08000000 ? 4 : 3);
            }
            break;
        }
        case 3:
        case 23:
        {
            sint32 moving = object->kind == 3;
            const WORLD_PRIMITIVE *records = moving ? terrain.motion_records + object->motion.stage->first_primitive : object->prop.record->primitives;
            uint32 count = moving ? object->motion.stage->primitive_count : object->prop.record->count;
            hd_matrix(&matrix, moving ? &object->motion.transform : &object->prop.transform);
            HD_PART *part = hd_part(&matrix, 0);
            for (uint32 i = 0; i < count; ++i)
            {
                const WORLD_PRIMITIVE *record = records + i;
                uint32 kind = record->colors[0] >> 24;
                if (kind == 52 || kind == 60)
                    hd_polygon(part, record->vertices, NULL, record->colors, 1, record->uv, kind == 60 ? 4 : 3);
            }
            break;
        }
        case 4:
        {
            const IMPACT *impact = &object->impact;
            if (impact->frame < impact->animation->count)
                hd_sprite(&impact->position, impact->size, impact->size, impact->color, impact->animation->frames[impact->frame], 1, 0);
            break;
        }
        case 5:
        {
            const SPARK_BURST *burst = &object->sparks;
            sint16 half = (sint16)(burst->size / 2);
            SVECTOR vertices[3] = {
                {-half, -half},
                {half,  -half},
                {-half, half },
            };
            for (uint32 i = 0; i < 12; ++i)
            {
                hd_matrix(&matrix, &burst->particles[i].transform);
                hd_polygon(hd_part(&matrix, 0), vertices, NULL, &burst->color, 0, NULL, 3);
            }
            break;
        }
        case 8:
            hd_projectile(object);
            break;
        case 9:
            hd_ring(&object->ring);
            break;
        case 10:
            hd_matrix(&matrix, &object->charge.transform);
            hd_effect_mesh(&matrix, object->charge.mode == 1 ? 7 : 5, NULL);
            break;
        case 13:
            hd_matrix(&matrix, &object->wreck.pose);
            hd_model_group(hd_part(&matrix, 0), object->wreck.model, &object->wreck.group->ranges[1], 0x60707F);
            break;
        case 14:
            hd_debris(&object->debris);
            break;
        case 15:
            hd_matrix(&matrix, &object->vortex.transform);
            hd_effect_mesh(&matrix, 2, &object->vortex.color);
            break;
        case 17:
            hd_matrix(&matrix, &object->rain.transform);
            hd_streak(&matrix, &object->rain.position, object->rain.frame, 0x808080, 0);
            break;
        case 20:
            hd_beam(&object->beam);
            break;
        case 21:
        {
            const SKID_MARK *mark = &object->skid;
            sint32 slot = terrain.first_effect + terrain.materials[mark->surface].trail_texture;
            if ((uint32)slot >= terrain.texture_count)
                game_fail("HD skid texture");
            const WORLD_TEXTURE *t = &terrain.textures[slot];
            WORLD_UV uv = {t->left | t->top << 8, t->clut, t->right | t->top << 8, t->page, t->left | t->bottom << 8, t->right | t->bottom << 8};
            uint32 a = mark->shade[0] * 0x010101, b = mark->shade[1] * 0x010101;
            uint32 colors[4] = {a, a, b, b};
            hd_polygon(hd_part(NULL, 0), mark->vertices, NULL, colors, 1, &uv, 4);
            break;
        }
        case 24:
        {
            const LIGHTNING_BOLT *bolt = &object->bolt;
            hd_matrix(&matrix, &bolt->transform);
            HD_PART *part = hd_part(&matrix, 1);
            part->trail = 1;
            for (uint32 i = 1; i < bolt->count; ++i)
            {
                SVECTOR corners[4] = {bolt->points[i - 1], bolt->points[i - 1], bolt->points[i], bolt->points[i]};
                if (i != 1)
                    corners[1].vx += 32;
                corners[3].vx += 32;
                uint32 color = 0x808080;
                hd_polygon(part, corners, NULL, &color, 0, terrain.effect_sprites[3].frames[0], 4);
            }
            break;
        }
        case 25:
            hd_sprite(&center, 160, 160, 0x808080, terrain.effect_animations[4].frames[object->lightning.frame], 1, object->lightning.phase);
            if (object->lightning.mobile && object->lightning.owner)
            {
                /* test the glow at the front of the owner while preserving its projected size */
                const VEHICLE_BOX *box = &object->lightning.owner->vehicle.bounds;
                float squared = 0;
                for (uint32 axis = 0; axis < 3; ++axis)
                {
                    float extent = fmaxf(fabsf((float)box->minimum[axis]), fabsf((float)box->maximum[axis]));
                    squared += extent * extent;
                }
                float radius = sqrtf(squared);
                const HD_PART *glow = &scene.parts[scene.count - 1];
                VID_VERTEX16 *vertices = vid_mesh_data_16(scene.mesh) + glow->first;
                for (uint32 i = 0; i < glow->count; ++i)
                {
                    vertices[i].extra[0] = radius;
                }
            }
            break;
        case 26:
        case 27:
        case 28:
        {
            const SURFACE_PARTICLE *particle = &object->surface;
            sint16 x = particle->width / (object->kind == 28 ? 2 : 32);
            sint16 h = particle->height / (object->kind == 28 ? 1 : 16);
            SVECTOR corners[4] = {
                {-x, -h},
                {x,  -h},
                {-x, 0 },
                {x,  0 },
            };
            uint32 mode = particle->uv.page >> 5 & 3;
            uint32 blend = object->kind == 27 && (particle->color & 0x02000000) ? (mode ? mode : 4) : 0;
            HD_PART *part = hd_part(NULL, blend);
            part->billboard = object->kind == 26 ? 2 : 1;
            part->transform.t[0] = particle->position.vx;
            part->transform.t[1] = particle->position.vy;
            part->transform.t[2] = particle->position.vz;
            hd_polygon(part, corners, NULL, &particle->color, 0, &particle->uv, 4);
            break;
        }
        case 29:
        {
            const THUMPER_PULSE *pulse = &object->pulse;
            hd_matrix(&matrix, &pulse->transform);
            sint16 x = pulse->width / 2, y = PULSE_HEIGHT / 2;
            SVECTOR corners[4] = {
                {-x, -y},
                {x,  -y},
                {-x, y },
                {x,  y },
            };
            HD_PART *part = hd_part(&matrix, 1);
            part->trail = 1;
            hd_polygon(part, corners, NULL, &pulse->color, 0, pulse->texture, 4);
            break;
        }
        case 6:
        {
            const FIRE_EFFECT *fire = &object->fire;
            SVECTOR point = center;
            point.vy -= fire->height / 2;
            if (fire->frame < fire->animation->count)
                hd_sprite(&point, fire->width, fire->height, 0x303030, fire->animation->frames[fire->frame], 1, 0);
            break;
        }
        case 11:
        {
            const BILLBOARD_RECORD *record = object->billboard.record;
            if (record->mode == 2)
                hd_polygon(hd_part(NULL, record->blend), record->vertices, NULL, &record->color, 0, record->uv, 4);
            else
            {
                hd_sprite(&center, object->billboard.width, object->billboard.height, record->color, record->uv, record->blend, record->mode == 1 ? object->billboard.angle : 0);
                hd_animate_billboard(record->uv);
            }
            break;
        }
        case 18:
        {
            const FLAME *flame = &object->flame;
            const WORLD_UV *texture = terrain.effect_animations[0].frames[flame->frame];
            hd_sprite(&center, flame->size, flame->size, 0x404040, texture, 1, 0);
            hd_sprite(&flame->position, flame->size, flame->size, 0x404040, texture, 1, 0);
            break;
        }
    }
}

static void hd_scene_capture(void)
{
    uint32 old_count = scene.count;
    for (uint32 i = 0; i < old_count; ++i)
    {
        const HD_PART *part = &scene.parts[i];
        if (!part->trail)
            continue;
        if (scene.used > scene.sample_capacity)
        {
            SVECTOR *samples = realloc(scene.samples, scene.capacity * sizeof(*samples));
            if (!samples)
                game_fail("HD trail history");
            scene.samples = samples;
            scene.sample_capacity = scene.capacity;
        }
        const VID_VERTEX16 *data = vid_mesh_data_16(scene.mesh);
        for (uint32 j = part->first; j < part->first + part->count; ++j)
        {
            scene.samples[j] = (SVECTOR){data[j].pos[0], data[j].pos[1], data[j].pos[2], 1};
        }
    }
    if (old_count > history_capacity)
    {
        HD_PART *buffer = realloc(history, scene.part_capacity * sizeof(*buffer));
        if (!buffer)
            game_fail("HD pose history");
        history = buffer;
        history_capacity = scene.part_capacity;
    }
    if (old_count)
        memcpy(history, scene.parts, old_count * sizeof(*history));
    scene.count = scene.used = 0;
    hd_backdrop();
    for (const WORLD_CELL *cell = object_lists.cells; cell; cell = cell->next)
    {
        for (const GAME_OBJECT *object = cell->render_head; object; object = object->render_next)
        {
            uint32 start = scene.count;
            hd_capture_object(object);
            for (uint32 i = start; i < scene.count; ++i)
            {
                HD_PART *part = &scene.parts[i];
                float scale = 1;
                for (uint32 row = 0; row < 3; ++row)
                {
                    const float *v = part->transform.m[row];
                    scale = fmaxf(scale, v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                }
                part->radius = sqrtf(part->radius * scale);
                part->identity = (uintptr)object;
                part->kind = object->kind;
                if (!part->owner)
                    part->section = i - start;
                part->previous = part->transform;
                if (part->kind == 1 && old_count && !match_settings.pause_player)
                {
                    /* a newly spawned tracer grows from the recorded muzzle endpoint */
                    for (uint32 axis = 0; axis < 3; ++axis)
                    {
                        part->previous.t[axis] += part->transform.m[axis][0];
                        part->previous.m[axis][0] = 0;
                    }
                }
                for (uint32 j = 0; j < old_count; ++j)
                {
                    const HD_PART *old = &history[j];
                    if (old->identity != part->identity || old->kind != part->kind || old->section != part->section || old->trail != part->trail)
                        continue;
                    part->previous = old->transform;
                    if (part->trail && old->trail && part->count == old->count)
                    {
                        VID_VERTEX16 *data = vid_mesh_data_16(scene.mesh) + part->first;
                        for (uint32 k = 0; k < part->count; ++k)
                        {
                            memcpy(data[k].n, &scene.samples[old->first + k], sizeof(data[k].n));
                        }
                    }
                    break;
                }
            }
        }
    }
    if (scene.used)
        vid_mesh_commit_range(scene.mesh, 0, scene.used);
}

static VID_MATERIAL *hd_material(uint32 key)
{
    if (key == 0)
        return ground_material;
    if (key > 6)
        game_fail("HD blend mode");
    if (scene.materials[key])
        return scene.materials[key];
    static const uint8 blend[] = {0, VID_BLEND_ADD, VID_BLEND_SUBTRACT, VID_BLEND_ADD, VID_BLEND_ALPHA, 0, 0};
    static const float intensity[] = {1, 1, 1, 0.25f, 0.5f, 1, 1};
    VID_MATERIAL *material = vid_mat_create();
    if (!material)
        game_fail("HD material allocation");
    VID_MATERIAL_DATA *data = vid_mat_data(material);
    data->texture = vram;
    data->aux[0] = vid_target_texture(shadows);
    data->shader = ground_shader;
    data->depth_test = key != 6;
    data->depth_write = key == 5;
    data->blend = blend[key];
    data->params[0] = key == 6 ? 0 : key == 5 ? 1 : 2;
    data->params[1] = intensity[key];
    vid_mat_commit(material);
    scene.materials[key] = material;
    return material;
}

typedef struct
{
    float values[4 * HD_VECTORS];
    uint32 first, count, next, vectors;
    VID_MATERIAL *surface;
    VID_GEOMETRY *mesh;
    uint32 brightness;
    sint32 lit;
} HD_BATCH_STATE;

static sint32 hd_flush(HD_BATCH_STATE *batch)
{
    if (!batch->count)
        return 1;
    vid_uniforms(batch->values, batch->vectors);
    sint32 ok = vid_draw(batch->mesh, batch->first, batch->count, batch->surface);
    batch->count = 0;
    return ok;
}

static float *hd_batch(HD_BATCH_STATE *batch, uint32 index, VID_MATERIAL *surface, sint32 lit, uint32 base)
{
    const HD_PART *part = &scene.parts[index];
    uint32 slot = (part->mesh ? part->mesh_group : index) % HD_BATCH;
    VID_GEOMETRY *mesh = part->mesh ? part->mesh : scene.mesh;
    if (batch->count && (!slot || batch->next != index || batch->mesh != mesh || batch->brightness != part->brightness || batch->first + batch->count != part->first || batch->surface != surface || batch->lit != lit))
    {
        if (!hd_flush(batch))
            return NULL;
    }
    if (!batch->count)
    {
        batch->mesh = mesh;
        batch->brightness = part->brightness;
        batch->first = part->first;
        batch->surface = surface;
        batch->lit = lit;
    }
    batch->count += part->count;
    batch->next = index + 1;
    batch->vectors = base + (slot + 1) * 3;
    return batch->values + 4 * (batch->vectors - 3);
}

static sint32 hd_in_view(const HD_VIEW *view, const float *position, float radius)
{
    float center[3];
    for (uint32 i = 0; i < 3; ++i)
    {
        center[i] = view->rows[i][3];
        for (uint32 j = 0; j < 3; ++j)
        {
            center[i] += view->rows[i][j] * position[j];
        }
    }
    float z = center[2] + radius;
    if (z < 1)
        return 0;
    float x = fabsf(center[0] * view->projection[0]);
    float y = fabsf(center[1] * view->projection[1] + center[2] * view->projection[2]);
    return x <= z + radius * fabsf(view->projection[0]) && y <= z + radius * (fabsf(view->projection[1]) + fabsf(view->projection[2]));
}

static sint32 hd_scene_draw(const HD_VIEW *view, uintptr viewer, sint32 first_person, uint32 slot)
{
    for (uint32 pass = 0; pass < 3; ++pass)
    {
        if (pass == 1 && !hd_draw_terrain(view, slot))
            return 0;
        HD_BATCH_STATE batch = {0};
        float *values = batch.values;
        memcpy(values, view, sizeof(*view));
        hd_lighting_uniforms(values);
        if (!pass)
            values[39] = 0;
        for (uint32 i = 0; i < scene.count; ++i)
        {
            const HD_PART *part = &scene.parts[i];
            if (!part->count || (pass == 0) != (part->sky != 0) || (pass == 2 && !part->blend))
                continue;
            if (pass == 1 && part->blend && !part->textured)
                continue;
            if (part->sky == 2 && view->rows[2][1] < -3199.0f / 4096)
                continue;
            if (part->owner && (viewer == part->owner ? first_person : part->invisible))
                continue;
            /* keep a rotating pickup from crossing the chase camera's near plane */
            if (part->kind == 2 && !capturing)
            {
                const float *z = view->rows[2];
                const float *p = part->rendered.t;
                float depth = z[0] * p[0] + z[1] * p[1] + z[2] * p[2] + z[3];
                if (depth - part->radius < 21)
                    continue;
            }
            if (!part->sky && part->kind != 1 && !hd_in_view(view, part->rendered.t, part->radius))
                continue;
            uint32 material = part->sky ? 6 : pass == 2 ? part->blend : part->blend ? 5 : 0;
            VID_MATERIAL *surface = hd_material(material);
            if (!capturing && part->owner && !material && active_light->owner)
                surface = active_light->paint;
            sint32 lit = !part->sky && !part->billboard;
            float *matrix = hd_batch(&batch, i, surface, lit, 11);
            if (!matrix)
                return 0;
            values[40] = (float)lit;
            values[42] = part->mesh ? part->brightness / 128.0f : 1.0f;
            values[41] = pass == 2 && part->blend != 4 ? 1.0f : 0.0f;
            const MATRIXF pose = part->rendered;
            for (uint32 row = 0; row < 3; ++row)
            {
                if (part->sky)
                    values[4 * row + 3] = 0;
                for (uint32 col = 0; col < 3; ++col)
                {
                    float v = pose.m[row][col];
                    if (part->billboard == 2)
                    {
                        float x = view->rows[0][0], z = view->rows[0][2];
                        float length = sqrtf(x * x + z * z);
                        if (!col && length > 0)
                            v = row == 1 ? 0 : (row == 0 ? x : z) / length;
                    }
                    else if (part->billboard)
                    {
                        v = 0;
                        for (uint32 axis = 0; axis < 3; ++axis)
                        {
                            v += view->rows[axis][row] * pose.m[axis][col];
                        }
                    }
                    matrix[4 * row + col] = v;
                }
                matrix[3 + 4 * row] = pose.t[row];
            }
        }
        if (!hd_flush(&batch))
            return 0;
    }
    return 1;
}

typedef struct
{
    MATRIXF previous, current;
    float focus[3], previous_focus[3], angle, previous_angle;
    sint32 aimed, orbit;
    uintptr target;
    uint32 mode;
} HD_CAMERA;

static struct
{
    HD_CAMERA cameras[4];
    SCREEN_LAYOUT layout;
    WORLD_COLOR clear;
    uint32 players, display;
    sint32 paused, ready;
} snapshot;

void hd_cut_history(void)
{
    icon_step = 0;
    camera_cuts = 15;
    for (uint32 i = 0; i < scene.count; ++i)
    {
        scene.parts[i].identity = 0;
    }
    for (uint32 i = 0; i < snapshot.players; ++i)
    {
        HD_CAMERA *sample = &snapshot.cameras[i];
        sample->previous = sample->current;
        memcpy(sample->previous_focus, sample->focus, sizeof(sample->focus));
        sample->previous_angle = sample->angle;
        lights[i].previous = lights[i].car;
    }
}

void hd_reset(void)
{
    snapshot.ready = 0;
    scene.count = 0;
    ui.count = second_ui.count = pending_ui.count = 0;
}

static float hd_length(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

static void hd_look_at(MATRIXF *matrix, const float *focus)
{
    float x = focus[0] - matrix->t[0], y = focus[1] - matrix->t[1], z = focus[2] - matrix->t[2];
    float distance = hd_length(x, y, z);
    if (distance < 0.0001f)
        return;
    float horizontal = hd_length(x, 0, z);
    float right_x = horizontal > 0.0001f ? z / horizontal : 1;
    float right_z = horizontal > 0.0001f ? -x / horizontal : 0;
    matrix->m[0][0] = right_x;
    matrix->m[0][1] = 0;
    matrix->m[0][2] = right_z;
    matrix->m[1][0] = y * right_z / distance;
    matrix->m[1][1] = horizontal / distance;
    matrix->m[1][2] = -y * right_x / distance;
    matrix->m[2][0] = x / distance;
    matrix->m[2][1] = y / distance;
    matrix->m[2][2] = z / distance;
}

static void hd_orbit(MATRIXF *pose, const float *focus, float angle)
{
    /* intersect the orbit with the vertical walls surrounding the menu floor */
    float x = -sinf(angle), z = -cosf(angle), radius = 768.0f;
    for (uint32 i = 0; i < ground.count; ++i)
    {
        const HD_FACE *face = &ground.faces[i];
        if (face->corners != 4 || !ground.visibility[i])
            continue;
        const uint8 *indices = terrain.faces[face->source].vertex;
        const SVECTOR *a = &face->vertices[indices[0]], *b = &face->vertices[indices[1]], *c = &face->vertices[indices[2]];
        if (a->vy < -560 || b->vy >= -560 || c->vy != a->vy || a->vx != b->vx || a->vz != b->vz)
            continue;
        float dx = c->vx - a->vx, dz = c->vz - a->vz;
        float det = x * dz - z * dx;
        if (fabsf(det) < 0.0001f)
            continue;
        float ax = a->vx - focus[0], az = a->vz - focus[2];
        float t = (ax * dz - az * dx) / det;
        float u = (ax * z - az * x) / det;
        if (t > 0 && u >= 0 && u <= 1)
            radius = fminf(radius, fmaxf(t * 0.25f, t - 64.0f * sqrtf(dx * dx + dz * dz) / fabsf(det)));
    }
    /* lift the eye to preserve the distance and projected size of the vehicle */
    pose->t[1] = focus[1] - sqrtf(560.0f * 560.0f + 768.0f * 768.0f - radius * radius);
    pose->t[0] = focus[0] + radius * x;
    pose->t[2] = focus[2] + radius * z;
}

static sint32 hd_capture_camera(HD_CAMERA *sample, const GAME_CAMERA *camera, sint32 cut)
{
    const GAME_OBJECT *target = camera->vehicle;
    sint32 orbit = target && snapshot.display == 2 && camera->mode == 4;
    /* untargeted menu views are independent static shots */
    cut |= !target && snapshot.display == 2;
    cut |= sample->target != (uintptr)target || sample->mode != camera->mode || sample->orbit != orbit;
    sample->previous = sample->current;
    memcpy(sample->previous_focus, sample->focus, sizeof(sample->focus));
    sample->previous_angle = sample->angle;
    sample->orbit = orbit;
    sample->aimed = !target || camera->mode != 0;
    sample->mode = camera->mode;
    sample->target = (uintptr)target;
    MATRIXF *pose = &sample->current;
    IdentityMatrixf(pose);
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        /* retain the collision-resolved eye and the simulation target */
        pose->t[axis] = (float)(sint32)camera->position[axis];
        sample->focus[axis] = target ? (float)(sint32)target->vehicle.body_center[axis] : 0;
    }
    if (orbit)
    {
        const MATRIX *body = &target->vehicle.pose;
        uint32 axis = abs(body->m[1][2]) < 3547 ? 2 : 1;
        sample->angle = atan2f((float)body->m[0][axis], (float)body->m[2][axis]) + (camera->orbit & 4095) * RAD12;
        hd_orbit(pose, sample->focus, sample->angle);
    }
    if (sample->aimed)
        hd_look_at(pose, sample->focus);
    else
    {
        MATRIXF body;
        hd_matrix(&body, &target->vehicle.pose);
        float sign = body.m[0][2] * camera->forward.vx + body.m[1][2] * camera->forward.vy + body.m[2][2] * camera->forward.vz < 0 ? -1 : 1;
        QUATF rotation;
        MatrixQuatf(&body, &rotation);
        NormalizeQuatf(&rotation, &rotation);
        QuatMatrixf(&rotation, &body);
        for (uint32 row = 0; row < 3; ++row)
        {
            for (uint32 col = 0; col < 3; ++col)
            {
                pose->m[row][col] = body.m[col][row] * (row == 1 ? 1 : sign);
            }
        }
    }
    float dot = 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        dot += pose->m[2][axis] * sample->previous.m[2][axis];
    }
    if (cut || dot < 0)
    {
        sample->previous = *pose;
        memcpy(sample->previous_focus, sample->focus, sizeof(sample->focus));
        sample->previous_angle = sample->angle;
        return 1;
    }
    return 0;
}

void hd_snapshot(void)
{
    const SCREEN_LAYOUT *layout = frame_current_layout();
    uint32 players = match_settings.local_players;
    sint32 paused = match_settings.pause_player != 0;
    sint32 reset = !snapshot.ready || players != snapshot.players || snapshot.display != match_settings.flow.display_mode || snapshot.paused != paused || memcmp(layout, &snapshot.layout, sizeof(*layout));
    if (!hd_prepare_terrain())
        game_fail("HD scene preparation");
    if (reset)
        scene.count = 0;
    icon_step = reset || paused ? 0 : (frame_render.icon_angle - icon_angle) & 4095;
    icon_angle = frame_render.icon_angle;
    snapshot.players = players;
    snapshot.display = match_settings.flow.display_mode;
    snapshot.paused = paused;
    snapshot.layout = *layout;
    snapshot.clear = terrain.backdrop.clear;
    if (!snapshot.clear.red && !snapshot.clear.green && !snapshot.clear.blue)
        snapshot.clear = (WORLD_COLOR){50, 54, 55};
    for (uint32 i = 0; i < players; ++i)
    {
        const GAME_CAMERA *camera = &frame_render.cameras[i];
        HD_CAMERA *sample = &snapshot.cameras[i];
        sint32 cut = hd_capture_camera(sample, camera, reset || paused || (camera_cuts & (1u << i)));
        HD_LIGHTING *light = &lights[i];
        light->previous = light->car;
        light->owner = (uintptr)camera->vehicle;
        if (camera->vehicle)
        {
            hd_matrix(&light->car, &camera->vehicle->vehicle.pose);
        }
        else
            light->car = sample->current;
        if (cut)
            light->previous = light->car;
    }
    camera_cuts = 0;
    hd_scene_capture();
    snapshot.ready = 1;
}

static void hd_camera_view(HD_VIEW *view, const HD_CAMERA *sample, VID_RECT viewport)
{
    MATRIXF matrix;
    if (sample->aimed)
    {
        matrix = sample->current;
        float focus[3];
        for (uint32 i = 0; i < 3; ++i)
        {
            matrix.t[i] = sample->previous.t[i] + (sample->current.t[i] - sample->previous.t[i]) * render_phase;
            focus[i] = sample->previous_focus[i] + (sample->focus[i] - sample->previous_focus[i]) * render_phase;
        }
        if (sample->orbit)
        {
            float delta = sample->angle - sample->previous_angle;
            float arc = atan2f(sinf(delta), cosf(delta));
            hd_orbit(&matrix, focus, sample->previous_angle + arc * render_phase);
        }
        hd_look_at(&matrix, focus);
    }
    else
        hd_interpolate(&matrix, &sample->previous, &sample->current, render_phase);
    for (uint32 row = 0; row < 3; ++row)
    {
        float translation = 0;
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            view->rows[row][axis] = matrix.m[row][axis];
            translation -= matrix.m[row][axis] * matrix.t[axis];
        }
        view->rows[row][3] = translation;
    }
    hd_projection(view, &snapshot.layout, viewport, snapshot.display == 2);
}

static sint32 hd_cube_face(void *context, const VID_CUBE_FACE *face)
{
    const HD_LIGHTING *light = context;
    HD_VIEW view = {
        .projection = {1, -1, 0, 131072}
    };
    for (uint32 row = 0; row < 3; ++row)
    {
        for (uint32 axis = 0; axis < 3; ++axis)
        {
            float rotation = face->rotation[row][axis];
            view.rows[row][axis] = rotation;
            view.rows[row][3] -= rotation * light->origin[axis];
        }
    }
    return hd_scene_draw(&view, light->owner, 1, 4 + (light->layer / 2) * 6 + face->index);
}

static sint32 hd_shadow_pass(HD_LIGHTING *light)
{
    if (!shadow_shader)
        shadow_shader = vid_shader_create(shadow_vertex, shadow_fragment);
    if (!shadow_shader)
        return 0;
    if (!shadow_material)
    {
        shadow_material = vid_mat_create();
        if (!shadow_material)
            return 0;
        VID_MATERIAL_DATA *data = vid_mat_data(shadow_material);
        data->texture = vram;
        data->shader = shadow_shader;
        data->depth_test = data->depth_write = 1;
        vid_mat_commit(shadow_material);
    }
    if (!vid_begin(0, 0, 0))
        return 0;
    for (uint32 layer = 0; layer < 2; ++layer)
    {
        uint32 index = light->layer + layer;
        if (!(layer ? vid_target_next_part(index) : vid_target_select_depth_layer(shadows, index)))
            goto failed;
        vid_viewport((VID_RECT){0, 0, HD_SHADOW_SIZE, HD_SHADOW_SIZE});
        HD_BATCH_STATE batch = {0};
        const float *map = light->lighting[layer];
        memcpy(batch.values, map, 4 * sizeof(float));
        for (uint32 i = 0; i < scene.count; ++i)
        {
            const HD_PART *part = &scene.parts[i];
            if (!part->mesh || !part->count || part->invisible)
                continue;
            const MATRIXF pose = part->rendered;
            float extent = 1.0f / map[2] + part->radius;
            if (fabsf(pose.t[0] - map[0]) > extent || fabsf(pose.t[2] - map[1]) > extent)
                continue;
            float *values = hd_batch(&batch, i, shadow_material, 0, 1);
            if (!values)
                goto failed;
            for (uint32 row = 0; row < 3; ++row)
            {
                memcpy(values + row * 4, pose.m[row], sizeof(pose.m[row]));
                values[row * 4 + 3] = pose.t[row];
            }
        }
        if (!hd_flush(&batch))
            goto failed;
    }
    return vid_end();
failed:
    vid_cancel();
    return 0;
}

static sint32 hd_lighting(uint32 player)
{
    HD_LIGHTING *light = &lights[player];
    active_light = light;
    MATRIXF car;
    hd_interpolate(&car, &light->previous, &light->car, render_phase);
    memcpy(light->origin, car.t, sizeof(car.t));
    light->layer = 2 * player;
    for (uint32 layer = 0; layer < 2; ++layer)
    {
        float radius = layer ? 8192.0f : 1024.0f;
        float texel = 2 * radius / HD_SHADOW_SIZE;
        float *map = light->lighting[layer];
        map[0] = floorf(car.t[0] / texel + 0.5f) * texel;
        map[1] = floorf(car.t[2] / texel + 0.5f) * texel;
        map[2] = 1.0f / radius;
        map[3] = (float)(light->layer + layer);
    }
    float *clear = light->lighting[2];
    clear[0] = snapshot.clear.red / 255.0f;
    clear[1] = snapshot.clear.green / 255.0f;
    clear[2] = snapshot.clear.blue / 255.0f;
    clear[3] = snapshot.display == 2 ? 0 : 1;
    light->lighting[3][0] = 1;
    if (!hd_shadow_pass(light))
        return 0;
    if (!light->owner)
        return 1;
    if (!light->cube)
        light->cube = vid_target_create_cube(HD_CUBE_SIZE);
    if (!light->cube)
        return 0;
    capturing = 1;
    sint32 ok = vid_cube_capture(light->cube, clear, hd_cube_face, light);
    capturing = 0;
    if (!ok)
        return 0;
    if (!paint_shader)
        paint_shader = vid_shader_create_cube(ground_vertex, paint_fragment);
    if (!paint_shader)
        return 0;
    if (!light->paint)
    {
        light->paint = vid_mat_create();
        if (!light->paint)
            return 0;
        VID_MATERIAL_DATA *data = vid_mat_data(light->paint);
        data->texture = vid_target_texture(light->cube);
        data->filter = VID_FILTER_LINEAR;
        data->aux[0] = vid_target_texture(shadows);
        data->aux[1] = vram;
        data->shader = paint_shader;
        data->params[1] = 1;
        data->depth_test = data->depth_write = 1;
        vid_mat_commit(light->paint);
    }
    return 1;
}

sint32 hd_present(float phase)
{
    sint32 w, h;
    vid_resize(&w, &h);
    if (!snapshot.ready || w <= 0 || h <= 0)
        return 1;
    render_phase = snapshot.paused ? 1 : phase;
    for (uint32 i = 0; i < scene.count; ++i)
    {
        HD_PART *part = &scene.parts[i];
        if (part->identity && part->kind == 1)
        {
            part->rendered = part->transform;
            for (uint32 axis = 0; axis < 3; ++axis)
            {
                float start = part->previous.t[axis], span = part->previous.m[axis][0];
                part->rendered.t[axis] = start + (part->transform.t[axis] - start) * render_phase;
                part->rendered.m[axis][0] = span + (part->transform.m[axis][0] - span) * render_phase;
            }
        }
        else if (part->identity)
            hd_interpolate(&part->rendered, &part->previous, &part->transform, render_phase);
        else
            part->rendered = part->transform;
        if (part->parent)
        {
            MATRIXF local = part->rendered;
            HD_PART *body = &scene.parts[part->parent - 1];
            CompMatrixf(&body->rendered, &local, &part->rendered);
        }
    }
    for (uint32 i = 0; i < snapshot.players; ++i)
    {
        if (!hd_lighting(i))
            return 0;
    }
    if (!vid_begin(0, 0, 0))
        return 0;
    const SCREEN_LAYOUT *layout = &snapshot.layout;
    for (uint32 i = 0; i < snapshot.players; ++i)
    {
        active_light = &lights[i];
        const PLAYER_VIEW *player = &layout->views[i];
        sint32 x = player->x * w / 320, y = player->y * h / 240;
        VID_RECT viewport = {x, y, (player->x + layout->width) * w / 320 - x, (player->y + layout->height) * h / 240 - y};
        if (viewport.w <= 0 || viewport.h <= 0)
            continue;
        vid_viewport(viewport);
        WORLD_COLOR clear = snapshot.clear;
        if (!vid_clear_viewport(clear.red / 255.0f, clear.green / 255.0f, clear.blue / 255.0f, 0))
            goto failed;
        HD_VIEW view;
        const HD_CAMERA *camera = &snapshot.cameras[i];
        hd_camera_view(&view, camera, viewport);
        if (!hd_scene_draw(&view, camera->target, camera->mode == 0, i))
            goto failed;
    }
    VID_RECT full = {0, 0, w, h};
    if (!hd_draw_ui(full))
        goto failed;
    if (snapshot.players > 2)
    {
        hd_swap_ui();
        sint32 ok = hd_draw_ui(full);
        hd_swap_ui();
        if (!ok)
            goto failed;
    }
    return vid_end();
failed:
    vid_cancel();
    return 0;
}
