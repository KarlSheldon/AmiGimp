# AmiGimp 3.2 User Manual

## 1. Overview & System Requirements

**AmiGimp 3.2** is a native Motorola **MC68060/FPU** image editor for **AmigaOS 3.1+** modeled on the **GIMP 3.2** single-window workspace and non-destructive layer workflow.

- **CPU**: Motorola 68060 (compiled with `-m68060 -m68881 -O2 -noixemul`)
- **OS**: AmigaOS 3.1 / 3.2+ (`intuition.library` v39+, `graphics.library` v39+, `gadtools.library` v39+)
- **Display**: CyberGraphX v40+ / Picasso96 RTG (16/24/32-bit) or native AGA/Workbench fallback
- **Optional Libraries**:
  - `toolbar.library` v47.1+ (window-attached menus and docked icon+text ribbon toolbar)
  - `asl.library` v38+ (native file requesters)
  - `iffparse.library` v37+ (IFF Clipboard units 0–9)
  - `datatypes.library` v39+ (DataTypes picture import)

## 2. Interface Layout

1. **Window Menu Bar**: `File`, `Edit`, `Select`, `View`, `Image`, `Layer`, `Colors`, `Filters`, `Ribbon`.
2. **Icon/Text Ribbon Toolbar**: 5 tabbed ribbons across the top with 16×16 icons and text labels.
3. **Left Dock**:
   - **Toolbox**: 19 classic GIMP tools + FG/BG swatches + Swap/Default buttons.
   - **Tool Options**: Paint Mode (including GIMP 3.2 *Overwrite*), Opacity, Brush Size, Hardness, Tolerance, and Brush Tip selector.
4. **Center Canvas**: Document tab bar, pixel rulers, checkerboard transparency, zoom/pan viewport, and marching-ants selection.
5. **Right Dock**:
   - Upper tabs: **Layers**, **Channels**, **Paths**, **History**.
   - Lower tabs: **Colors** (with GIMP 3.2 CMYK Total Ink Coverage %), **Brushes**, **Swatches**, **Histogram**.
6. **Status Bar**: Live `(X,Y)` coordinates, image dimensions, active layer index, status text, and interactive zoom buttons (`-`, `100%`, `+`, `Fit`).

## 3. GIMP 3.2 Non-Destructive Layers & Filters

- **Vector Layers (`[V]`)** and **Text Layers (`[T]`)** are protected from accidental destructive painting.
- To paint directly onto a Vector or Text layer, choose `Layer → Rasterize Layer`.
- To undo destructive edits and restore the original procedural layer, choose `Layer → Revert Rasterize`.
- Applying a filter (Blur, Sharpen, Emboss, Edge, Posterize, Pixelize, Vibrance, Sepia, Invert, Desaturate, Vignette) to a non-destructive layer attaches it as a live **Non-Destructive Filter (`[fx]`)** that can be toggled on/off or cleared at any time.

## 4. Keyboard Shortcuts

| Key | Action |
|---|---|
| `M` | Move Tool |
| `R` / `E` / `F` / `U` | Rect / Ellipse / Free / Fuzzy Wand Select |
| `P` / `N` / `A` | Paintbrush / Pencil / Airbrush |
| `G` / `O` / `B` / `T` / `C` | Gradient / Eyedropper / Paths / Text / Clone |
| `[` / `]` | Decrease / Increase Brush Size |
| `X` / `D` | Swap FG/BG Colors / Reset Black & White |
| `+` / `-` / `1` | Zoom In / Zoom Out / 100% |
| `Tab` | Hide / Show Docks |
| `Esc` | Clear Selection |
| `Del` | Clear Active Selection / Layer |
| `Amiga+Z` / `Amiga+Y` | Undo / Redo |
| `Amiga+S` / `Amiga+Q` | Save `.xcf` / Quit |
