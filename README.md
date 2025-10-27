# assex

**assex** is an asset exporter for Raylib. It allows you to export `Font`, `Image`, `Wave` as a C header file.

---

## Quickstart

### 1. Requirements

- g++ with C++26 support
- Make

---

### 2️. Building

1. Compile the build tool:

   ```bash
   gcc nob.c -o nob
   ```

2. Run the build tool:

   ```bash
   ./nob
   ```

3. Run the generated executable to export assets:

   ```bash
   ./assex <asset_file>
   ```

### 3. File Formats Supported

- Font: `.ttf`, `.otf`, `.fnt`, `.bdf`
- Image: `.png`, `.bmp`, `.tga`, `.jpg`, `.gif`, `.pic`, `.hdr`, `.pnm`, `.psd`
- Wave: `.wav`
