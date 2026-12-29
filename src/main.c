#include "ag.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(void)
{
    printf("AmiGimp %s (Amiga 68060 GIMP 3.2 Port)\n"
           "Usage: AmiGimp [options] [image.xcf|ilbm|bmp|ppm|tga]\n"
           "  --width <px>       Window width (default 1024)\n"
           "  --height <px>      Window height (default 680)\n"
           "  --zoom <25..800>   Initial zoom percentage\n"
           "  --no-toolbar       Disable toolbar.library\n"
           "  --no-ribbon        Hide top icon/text ribbon\n"
           "  --no-docks         Hide left/right docks\n"
           "  --clip-unit <0..9> Amiga IFF clipboard unit\n"
           "  --export <file>    Export composited image (.png/.ilbm/.bmp/.tga/.ppm/.xcf)\n"
           "  --dump <out.ppm>   Render full GIMP 3.2 workspace screenshot to PPM/PNG\n"
           "  --info             Print image info and exit\n"
           "  --version          Print version and exit\n",
           AG_VERSION);
}

int main(int argc, char **argv)
{
    AgApp *app;
    int i, rc = 0;

    app = (AgApp *)malloc(sizeof(AgApp));
    if (!app) return 1;
    ag_app_init(app);

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage();
            ag_app_free(app);
            free(app);
            return 0;
        } else if (strcmp(argv[i], "--version") == 0) {
            printf("AmiGimp %s (%s) Target: %s\n", AG_VERSION, AG_DATE,
#ifdef __AMIGA__
                   "AmigaOS 3.1+ MC68060/FPU (toolbar.library v47 RTG/AGA)"
#else
                   "POSIX Host (CLI / Test)"
#endif
            );
            ag_app_free(app);
            free(app);
            return 0;
        } else if (strcmp(argv[i], "--no-toolbar") == 0) {
            app->opts.use_toolbar = 0;
        } else if (strcmp(argv[i], "--no-ribbon") == 0) {
            app->opts.show_ribbon = 0;
        } else if (strcmp(argv[i], "--no-docks") == 0) {
            app->opts.show_docks = 0;
        } else if (strcmp(argv[i], "--info") == 0) {
            app->opts.info_only = 1;
        } else if (strcmp(argv[i], "--width") == 0 && i + 1 < argc) {
            app->opts.win_w = ag_clamp(atoi(argv[++i]), 480, 1920);
            app->win_w = app->opts.win_w;
        } else if (strcmp(argv[i], "--height") == 0 && i + 1 < argc) {
            app->opts.win_h = ag_clamp(atoi(argv[++i]), 300, 1200);
            app->win_h = app->opts.win_h;
        } else if (strcmp(argv[i], "--zoom") == 0 && i + 1 < argc) {
            app->opts.zoom_pct = ag_clamp(atoi(argv[++i]), 25, 800);
            app->zoom_pct = app->opts.zoom_pct;
        } else if (strcmp(argv[i], "--clip-unit") == 0 && i + 1 < argc) {
            app->opts.clip_unit = ag_clamp(atoi(argv[++i]), 0, 9);
        } else if (strcmp(argv[i], "--dump") == 0 && i + 1 < argc) {
            ag_strlcpy(app->opts.dump_path, argv[++i], sizeof(app->opts.dump_path));
        } else if (strcmp(argv[i], "--export") == 0 && i + 1 < argc) {
            ag_strlcpy(app->opts.export_path, argv[++i], sizeof(app->opts.export_path));
        } else if (argv[i][0] != '-') {
            ag_strlcpy(app->opts.open_path, argv[i], sizeof(app->opts.open_path));
        }
    }

    if (app->opts.open_path[0]) {
        if (!ag_load_any_image(app, app->opts.open_path)) {
            fprintf(stderr, "AmiGimp: could not load '%s'\n", app->opts.open_path);
        }
    }

    if (app->opts.info_only) {
        printf("File: %s\nSize: %dx%d\nLayers: %d\nActive: %s\n",
               app->img.filename, app->img.w, app->img.h, app->img.layer_count,
               app->img.layers[app->img.active_layer].name);
        ag_app_free(app);
        free(app);
        return 0;
    }

    if (app->opts.export_path[0]) {
        ag_img_composite(&app->img);
        if (!ag_export_image(app, app->opts.export_path)) {
            fprintf(stderr, "AmiGimp: export failed for '%s'\n", app->opts.export_path);
            rc = 1;
        } else {
            printf("Exported %s (%dx%d)\n", app->opts.export_path, app->img.w, app->img.h);
        }
        ag_app_free(app);
        free(app);
        return rc;
    }

    if (app->opts.dump_path[0]) {
        ag_render_app(app);
        if (strstr(app->opts.dump_path, ".png")) {
            rc = ag_save_png(app->fb, app->fb_w, app->fb_h, app->opts.dump_path) ? 0 : 1;
        } else {
            rc = ag_save_ppm(app->fb, app->fb_w, app->fb_h, app->opts.dump_path) ? 0 : 1;
        }
        if (rc == 0) printf("Rendered workspace dump: %s (%dx%d)\n", app->opts.dump_path, app->fb_w, app->fb_h);
        ag_app_free(app);
        free(app);
        return rc;
    }

    rc = ag_plat_run(app);
    ag_app_free(app);
    free(app);
    return rc;
}
