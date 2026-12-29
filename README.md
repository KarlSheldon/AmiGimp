# AmiGimp 3.2 (Amiga 68060 Port of GIMP 3.2)

![AmiGimp 3.2 Workspace](docs/screenshot.png)

Native **Motorola 68060** image manipulation and raster/vector studio for **AmigaOS 3.1+**, modeled on **GIMP 3.2** (`https://download.gimp.org/gimp/v3.2/`) and cross-compiled with GCC (`m68k-amigaos-gcc -m68060 -m68881 -O2 -std=c99 -noixemul`).

Uses **`toolbar.library` v47.1** for window-attached menus (`WA_WindowMenu` / `TB_SetWindowMenu`) and a docked **icon + text ribbon toolbar** (`TBF_SHOWLABEL`), with automatic graceful fallback to stock AmigaOS 3.1/3.2 `gadtools.library` pull-down menus and a built-in dark-slate **GIMP 3.2 tabbed icon/text ribbon**. Supports **CyberGraphX v40+ / Picasso96 RTG** and native **AGA / Workbench** displays.

## Highlights

- **GIMP 3.2 Single-Window Dark-Slate Layout**:
  - **Window Menus**: Complete 9-menu bar (`File`, `Edit`, `Select`, `View`, `Image`, `Layer`, `Colors`, `Filters`, `Ribbon`) with Right-Amiga keyboard shortcuts and `toolbar.library` v47 window-attached menu integration.
  - **Tabbed Icon/Text Ribbon Toolbar**: 5 contextual tabs (`File & Edit`, `Paint & Draw`, `Select & Xform`, `Layers & Colors`, `Filters (NDE)`) with procedural 16×16 ARGB32 icons + text labels.
  - **Left Dock**: 19-tool GIMP Toolbox + overlapping FG/BG color swatches (with Swap/Default) + live **Tool Options** panel (Paint Mode, Opacity, Size, Hardness, Tolerance, Brush Tip).
  - **Center Canvas**: Document tab bar, pixel rulers, GIMP checkerboard alpha backdrop, 25%–800% zoom, Fit-to-Window, pixel grid, and marching-ants selection overlay.
  - **Right Dock**:
    - Upper tabs: **Layers** (thumbnails, eye toggle, blend mode, opacity, `[R]`/`[V]`/`[T]`/`[fx]` badges), **Channels** (R/G/B/A toggles), **Paths** (GIMP 3.2 Vector Layers), **History** (clickable multi-level Undo).
    - Lower tabs: **Colors** (RGB sliders, Hex readout, and GIMP 3.2 **CMYK Total Ink Coverage %**), **Brushes** (8 procedural brush tips), **Swatches** (32-color Amiga/GIMP palette), and live **Histogram**.
- **GIMP 3.2 Non-Destructive Workflow**:
  - **Vector Layers** (`AG_LAYER_VECTOR`) and **Text Layers** (`AG_LAYER_TEXT`) with `Layer → Rasterize` and `Layer → Revert Rasterize`.
  - **Non-Destructive Filters (NDE)** stackable on layers (`Gaussian Blur`, `Sharpen`, `Emboss`, `Sobel Edge`, `Posterize`, `Pixelize`, `Vibrance`, `Sepia`, `Invert`, `Desaturate`, `Vignette`) with non-destructive toggle & clear.
  - **GIMP 3.2 Overwrite Paint Mode** alongside `Normal`, `Multiply`, `Screen`, `Overlay`, `Darken`, `Lighten`, `Difference`, `Addition`, and `Subtract`.
  - **GIMP 3.2 Vibrance** selective saturation adjustment.
- **AmigaOS & File Format Support**:
  - Native multi-layer **`.xcf`** save/load preserving layers, vector/text metadata, and NDE filters.
  - Pure-C **PNG** (32-bit RGBA), **Amiga IFF `FORM ILBM` / `PBM`** (24-bit ByteRun1 encoder & 1–24 bitplane decoder), **BMP** (24/32-bit), **TGA** (24/32-bit), and **PPM** (`P6`).
  - Native **AmigaOS DataTypes (`datatypes.library`)** picture import, **ASL FileRequester**, and **IFF Clipboard (`iffparse.library` units 0–9)** copy/paste.

## Building

```sh
# Build host binary + run automated regression suite + generate Workbench icons & support assets
make host-test host icon assets

# Cross-compile Amiga 68060 executable + icons + support assets
# (uses Docker amigadev/crosstools:m68k-amigaos if m68k-amigaos-gcc is not on PATH)
./build-amiga.sh
```

## CLI Usage

```text
AmiGimp [options] [image.xcf|ilbm|bmp|ppm|tga]
  --width <px>       Window width (default 1024)
  --height <px>      Window height (default 680)
  --zoom <25..800>   Initial zoom percentage
  --no-toolbar       Disable toolbar.library
  --no-ribbon        Hide top icon/text ribbon
  --no-docks         Hide left/right docks
  --clip-unit <0..9> Amiga IFF clipboard unit
  --export <file>    Export composited image (.png/.ilbm/.bmp/.tga/.ppm/.xcf)
  --dump <out.png>   Render full GIMP 3.2 workspace screenshot to PNG/PPM
  --info             Print image summary and exit
  --version          Print version and target info
```

## Documentation

- [User Manual](docs/MANUAL.md)
- [AmigaGuide Manual](docs/AmiGimp.guide)

## License

MIT License — see [LICENSE](LICENSE).
