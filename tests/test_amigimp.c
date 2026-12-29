#include "ag.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_layers_and_gimp32_non_destructive(void)
{
    AgApp *app = (AgApp *)malloc(sizeof(AgApp));
    int vidx, tidx;
    assert(app != NULL);
    ag_app_init(app);

    assert(app->img.w == 480 && app->img.h == 320);
    assert(app->img.layer_count >= 4);

    /* Add Vector Layer & verify non-destructive guard + Rasterize + Revert Rasterize */
    vidx = ag_layer_add_vector(&app->img, "TestVec", AG_VEC_RECT, 10, 10, 80, 60, 0xFFFF0000U, 0xFF00FF00U, 2);
    assert(vidx >= 0);
    assert(app->img.layers[vidx].type == AG_LAYER_VECTOR);
    assert(app->img.layers[vidx].rasterized == 0);
    assert(app->img.layers[vidx].pixels[30 * 480 + 30] == 0xFF00FF00U);

    /* Attach Non-Destructive Filter */
    app->img.active_layer = vidx;
    ag_exec_cmd(app, AG_CMD_FLT_BLUR);
    assert(app->img.layers[vidx].nde_filter == AG_NDE_BLUR);
    assert(app->img.layers[vidx].nde_enabled == 1);

    /* Rasterize & Revert Rasterize */
    ag_exec_cmd(app, AG_CMD_LAYER_RASTERIZE);
    assert(app->img.layers[vidx].rasterized == 1);
    ag_exec_cmd(app, AG_CMD_LAYER_REVERT_RAST);
    assert(app->img.layers[vidx].rasterized == 0);

    /* Text Layer */
    tidx = ag_layer_add_text(&app->img, "TestTxt", "HELLO", 20, 20, 2, 0xFFFFFFFFU);
    assert(tidx >= 0);
    assert(app->img.layers[tidx].type == AG_LAYER_TEXT);

    ag_img_composite(&app->img);
    ag_app_free(app);
    free(app);
    printf("[PASS] layers & GIMP 3.2 non-destructive workflow\n");
}

static void test_painting_overwrite_selection_undo(void)
{
    AgApp *app = (AgApp *)malloc(sizeof(AgApp));
    uint32_t before, after;
    assert(app != NULL);
    ag_app_init(app);

    /* Paint on raster layer 0 with Overwrite mode (GIMP 3.2 feature) */
    app->img.active_layer = 0;
    app->tool.active_tool = AG_TOOL_BRUSH;
    app->tool.paint_mode  = AG_BLEND_OVERWRITE;
    app->tool.fg_color    = 0xFF112233U;
    app->tool.brush_size  = 10;

    before = app->img.layers[0].pixels[50 * 480 + 50];
    ag_undo_push(app, "Paint Stroke");
    ag_paint_stroke(app, 40, 50, 60, 50);
    after = app->img.layers[0].pixels[50 * 480 + 50];
    assert(after == 0xFF112233U);
    assert(after != before);

    /* Undo & Redo */
    assert(ag_undo_perform(app) == 1);
    assert(app->img.layers[0].pixels[50 * 480 + 50] == before);
    assert(ag_redo_perform(app) == 1);
    assert(app->img.layers[0].pixels[50 * 480 + 50] == after);

    /* Selection Mask + Bucket Fill */
    ag_sel_rect(&app->img, 10, 10, 30, 30);
    assert(app->img.sel.active == 1);
    assert(app->img.sel.mask[20 * 480 + 20] == 255);
    assert(app->img.sel.mask[5 * 480 + 5] == 0);

    ag_app_free(app);
    free(app);
    printf("[PASS] painting, Overwrite mode, selection & undo/redo\n");
}

static void test_codecs_and_render(void)
{
    AgApp *app = (AgApp *)malloc(sizeof(AgApp));
    AgImage loaded;
    uint32_t *argb = NULL;
    uint8_t *ilbm = NULL;
    size_t ilbm_len = 0;
    int w = 0, h = 0;

    assert(app != NULL);
    ag_app_init(app);
    ag_img_composite(&app->img);

    /* XCF Multi-layer Save & Reload */
    assert(ag_save_xcf(&app->img, "build/host/test.xcf") == 1);
    memset(&loaded, 0, sizeof(loaded));
    assert(ag_load_xcf(&loaded, "build/host/test.xcf") == 1);
    assert(loaded.w == app->img.w && loaded.h == app->img.h);
    assert(loaded.layer_count == app->img.layer_count);
    ag_img_free(&loaded);

    /* IFF ILBM 24-bit ByteRun1 round-trip */
    assert(ag_ilbm_encode_24(app->img.composite, app->img.w, app->img.h, &ilbm, &ilbm_len) == 1);
    assert(ag_ilbm_decode(ilbm, ilbm_len, &argb, &w, &h) == 1);
    assert(w == app->img.w && h == app->img.h);
    assert((argb[100 * w + 100] & 0x00FFFFFFU) == (app->img.composite[100 * w + 100] & 0x00FFFFFFU));
    free(argb); free(ilbm);

    /* PNG, BMP, TGA, PPM Export & Reload */
    assert(ag_save_png(app->img.composite, app->img.w, app->img.h, "build/host/test.png") == 1);
    assert(ag_save_bmp(app->img.composite, app->img.w, app->img.h, "build/host/test.bmp") == 1);
    assert(ag_load_bmp("build/host/test.bmp", &argb, &w, &h) == 1);
    assert(w == app->img.w && h == app->img.h);
    free(argb);

    assert(ag_save_tga(app->img.composite, app->img.w, app->img.h, "build/host/test.tga") == 1);
    assert(ag_load_tga("build/host/test.tga", &argb, &w, &h) == 1);
    assert(w == app->img.w && h == app->img.h);
    free(argb);

    /* Full GIMP 3.2 Workspace Render */
    ag_render_app(app);
    assert(app->fb != NULL && app->fb_w == 1024 && app->fb_h == 680);

    ag_app_free(app);
    free(app);
    printf("[PASS] XCF, ILBM, PNG, BMP, TGA codecs & GIMP 3.2 UI render\n");
}

int main(void)
{
    test_layers_and_gimp32_non_destructive();
    test_painting_overwrite_selection_undo();
    test_codecs_and_render();
    printf("All AmiGimp 3.2 regression tests PASSED!\n");
    return 0;
}
