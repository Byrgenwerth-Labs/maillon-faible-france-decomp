// extra.c -- cameras, objects, materials and rectangles: the layer between the game and Traveller's Tales'
// library nu2. Angles are 65536 for a whole turn

#include "common.h"

int alpha_fade;
int fade_speed;
int FE_fade_speed;

/*
================
SS_InitCamera

Gives the camera its nu2 camera. Reports an error if there is none left.
================
*/
void SS_InitCamera(SS_CAMERA_TYPE *ss_camera)
{
    ss_camera->nu_camera = NuCameraCreate();
    if (!ss_camera->nu_camera) {
        NuErrorProlog("code\\extra.c", 18)("unable to allocate nu_camera");
    }
}

/*
================
SS_SetWorldCamera

Turns and moves the nu2 camera as pos and rot say, and makes it the current one
================
*/
void SS_SetWorldCamera(SS_CAMERA_TYPE *ss_camera)
{
    ss_camera->nu_camera->mtx = numtx_identity;

    NuMtxRotateZ(&ss_camera->nu_camera->mtx, ss_camera->rot.z);
    NuMtxRotateX(&ss_camera->nu_camera->mtx, ss_camera->rot.x);
    NuMtxRotateY(&ss_camera->nu_camera->mtx, ss_camera->rot.y);

    NuMtxTranslate(&ss_camera->nu_camera->mtx, &ss_camera->pos);

    NuCameraSet(ss_camera->nu_camera);
}

/*
================
SS_InitObject

Loads the model of an object
================
*/
void SS_InitObject(char *file_name, SS_OBJECT_TYPE *ss_object)
{
    ss_object->nu_object = NuHGobjLoad(file_name);
    if (!ss_object->nu_object) {
        NuErrorProlog("code\\extra.c", 45)("unable to load hgo");
    }
}

NUCOLOUR3 light_cols[3] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f }
};

NUVEC light_dirs[3] = { { 0.0f } };

NUVEC light_amb = { 0.5f, 0.5f, 0.5f };

/*
================
SS_DrawObject

Draws an object with the lights in light_dirs, light_cols and light_amb. animdata may be NULL; time is the
place in the animation, in keyframes.
================
*/
void SS_DrawObject(SS_OBJECT_TYPE *ss_object, NUANIMDATA *animdata, float time)
{
    NUMTX mtx_array[256];
    NUMTX temp_mtx;
    short layerlist[] = { 0 };

    NuRndrSetDirectionalLights(light_dirs, light_cols, &light_dirs[1], &light_cols[1], &light_dirs[2], &light_cols[2]);
    NuRndrSetAmbientLight(&light_amb);

    temp_mtx = numtx_identity;
    NuMtxSetScale(&temp_mtx, &ss_object->scale);
    NuMtxRotateZ(&temp_mtx, ss_object->rot.z);
    NuMtxRotateX(&temp_mtx, ss_object->rot.x);
    NuMtxRotateY(&temp_mtx, ss_object->rot.y);
    NuMtxTranslate(&temp_mtx, &ss_object->pos);

    if (animdata) {
        NuHGobjEvalAnim(ss_object->nu_object, animdata, time, 0, NULL, mtx_array);
        NuHGobjRndrMtxDwa(ss_object->nu_object, &temp_mtx, 1, layerlist, mtx_array, NULL);
    } else {
        NuHGobjEval(ss_object->nu_object, 0, NULL, mtx_array);
        NuHGobjRndrMtxDwa(ss_object->nu_object, &temp_mtx, 1, layerlist, mtx_array, NULL);
    }
}

/*
================
SS_DrawObject_NoLight

Draws an object like SS_DrawObject, with the lights that are set already
================
*/
void SS_DrawObject_NoLight(SS_OBJECT_TYPE *ss_object, NUANIMDATA *animdata, float time)
{
    NUMTX mtx_array[256];
    NUMTX temp_mtx;
    short layerlist[] = { 0 };

    temp_mtx = numtx_identity;
    NuMtxSetScale(&temp_mtx, &ss_object->scale);
    NuMtxRotateZ(&temp_mtx, ss_object->rot.z);
    NuMtxRotateX(&temp_mtx, ss_object->rot.x);
    NuMtxRotateY(&temp_mtx, ss_object->rot.y);
    NuMtxTranslate(&temp_mtx, &ss_object->pos);

    if (animdata) {
        NuHGobjEvalAnim(ss_object->nu_object, animdata, time, 0, NULL, mtx_array);
        NuHGobjRndrMtxDwa(ss_object->nu_object, &temp_mtx, 1, layerlist, mtx_array, NULL);
    } else {
        NuHGobjEval(ss_object->nu_object, 0, NULL, mtx_array);
        NuHGobjRndrMtxDwa(ss_object->nu_object, &temp_mtx, 1, layerlist, mtx_array, NULL);
    }
}

/*
================
SS_CreateMaterial

Loads a bitmap and makes a material of it. two_d turns the depth test off, for pictures on the screen. The
halves of the loading picture aren't filtered, whether the English or the French one.
================
*/
NUMTL *SS_CreateMaterial(char *filename, int two_d)
{
    NUTEX *texture_ptr = NULL;
    int texture_id = 0;
    NUMTL *temp_material;

    texture_ptr = NuTexReadBitmap(filename);
    if (!texture_ptr) {
        NuErrorProlog("code\\extra.c", 143)("Texture not loaded");
    }
    texture_id = NuTexCreate(texture_ptr);
    if (texture_id == 0) {
        NuErrorProlog("code\\extra.c", 146)("Texture id not created");
    }
    temp_material = NuMtlCreate(1);
    if (!temp_material) {
        NuErrorProlog("code\\extra.c", 149)("Material not created");
    }
    temp_material->tid = texture_id;

    if (!strcmp(filename, "bmp\\load_a.bmp")) {
        temp_material->attrib.filter = 0;
    }
    if (!strcmp(filename, "bmp\\load_b.bmp")) {
        temp_material->attrib.filter = 0;
    }
    if (!strcmp(filename, "bmp\\f_load_a.bmp")) {
        temp_material->attrib.filter = 0;
    }
    if (!strcmp(filename, "bmp\\f_load_b.bmp")) {
        temp_material->attrib.filter = 0;
    }

    if (two_d) {
        temp_material->attrib.zmode = PS2_ZMODE_DISABLED;
    }
    temp_material->attrib.utc = 1;
    temp_material->attrib.vtc = 1;

    NuMtlUpdate(temp_material);
    NuMemFreeFn(texture_ptr->bits, "code\\extra.c", 171);
    NuMemFreeFn(texture_ptr, "code\\extra.c", 172);

    return temp_material;
}

/*
================
CreateAlphaBlendTextureXY

Loads a picture without a header, x by y points of four bytes, and makes a material of it. alpha is the way of
blending, pri the order of drawing. For bit_depth the callers give 24: the texture then has 32 bits with
alpha. With 8 it would be one with a palette, but none is loaded.
================
*/
NUMTL *CreateAlphaBlendTextureXY(int x, int y, char *fname, int uvmode, int alpha, int pri, int zmode,
        int bit_depth)
{
    NUMTL *mtl;
    NUTEX tex;
    char balls[4194304];
    char r;
    char g;
    char b;
    char a;
    int lp;

    NuFileLoadBuffer(fname, balls, sizeof(balls));

    // the file has the four bytes of each point in the opposite order
    for (lp = 0; lp < x * y * 4; lp += 4) {
        r = balls[lp];
        g = balls[lp + 1];
        b = balls[lp + 2];
        a = balls[lp + 3];
        balls[lp] = a;
        balls[lp + 1] = b;
        balls[lp + 2] = g;
        balls[lp + 3] = r;
    }

    if (bit_depth == 24) {
        tex.type = NUTEX_RGBA32;
    }
    if (bit_depth == 8) {
        tex.type = NUTEX_PAL8;
    }

    tex.width = x;
    tex.height = y;
    tex.mmcnt = 1;
    tex.bits = balls;

    mtl = NuMtlCreate(1);
    mtl->diffuse.r = 1.0f;
    mtl->diffuse.g = 1.0f;
    mtl->diffuse.b = 1.0f;
    mtl->attrib.cull = PS2_CULLMODE_CCW;
    mtl->attrib.zmode = zmode;
    mtl->alpha = 0.999f;
    mtl->attrib.alpha = alpha;

    mtl->attrib.utc = 1;
    mtl->attrib.vtc = 1;

    if (!strcmp(fname, "raw\\raw2\\loadps2.raw")) {
        mtl->attrib.filter = 0;
    }
    if (!strcmp(fname, "raw\\raw2\\fr_load.raw")) {
        mtl->attrib.filter = 0;
    }

    if (uvmode) {
        mtl->attrib.uvmode = 1;
    }
    mtl->tid = NuTexCreate(&tex);
    mtl->sort_pri = pri;
    NuMtlUpdate(mtl);
    return mtl;
}

/*
================
SS_Fade

Moves alpha_fade towards ideal_alpha by FE_fade_speed, and covers the screen with that much black. Returns 1
when the screen is dark, 2 when it is clear, and 0 in between.
================
*/
int SS_Fade(void)
{
    if (alpha_fade < ideal_alpha) {
        alpha_fade += FE_fade_speed;
    }
    if (alpha_fade > ideal_alpha) {
        alpha_fade -= FE_fade_speed;
    }
    if (alpha_fade < 0) {
        alpha_fade = 0;
    }
    SS_NuRndrRect2di(0, 0, 10240, 4000, ((alpha_fade & 0xFF) << 24) | 0x808080, toms_material[3]);

    if (alpha_fade >= 126) {
        return 1;
    } else if (alpha_fade < 3) {
        return 2;
    } else {
        return 0;
    }
}

/*
================
SS_Fade_Slow

Does the same as SS_Fade with fade_speed, but lets alpha_fade fall below 0
================
*/
int SS_Fade_Slow(void)
{
    if (alpha_fade < ideal_alpha) {
        alpha_fade += fade_speed;
    }
    if (alpha_fade > ideal_alpha) {
        alpha_fade -= fade_speed;
    }

    SS_NuRndrRect2di(0, 0, 10240, 4000, ((alpha_fade & 0xFF) << 24) | 0x808080, toms_material[3]);

    if (alpha_fade >= 126) {
        return 1;
    } else if (alpha_fade < 3) {
        return 2;
    } else {
        return 0;
    }
}

/*
================
SS_NuRndrRectUV2di

Draws a part of a material on the screen, in sixteenths of a pixel. The part goes from u0, v0 to u1, v1. The
game's heights are for 224 lines.
================
*/
void SS_NuRndrRectUV2di(int x, int y, int w, int h, float u0, float v0, float u1, float v1, NUCOLOUR32 col, NUMTL *mtl)
{
    // from a screen of 224 lines to one of 256
    y = y * 256 / 224;
    h = h * 256 / 224;
    NuRndrRectUV2di(x, y, w, h, u0, v0, u1, v1, col, mtl);
}

/*
================
SS_NuRndrRect2di

Draws a whole material on the screen, in sixteenths of a pixel
================
*/
void SS_NuRndrRect2di(int x, int y, int w, int h, NUCOLOUR32 col, NUMTL *mtl)
{
    SS_NuRndrRectUV2di(x, y, w, h, 0.0f, 0.0f, 1.0f, 1.0f, col, mtl);
}
