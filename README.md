# HUST PGM Processor — Raw PGM Image Processor & Matrix Manipulator

A modular C application for loading, manipulating, and saving grayscale Portable Graymap (`.pgm`) images in both **P2 (ASCII)** and **P5 (Binary)** formats, built with a focus on dynamic 2D matrix allocation using double pointers (`unsigned char **`), strict boundary checking, and leak-free memory management.

## Team Members

| Name | Student ID | Responsibilities |
| :--- | :--- | :--- |
| Đào Hải Nam | 202616195 | Dynamic 2D memory management (`src/memory.c`), `Makefile`, repository management, CLI integration (`src/main.c`), bug fixes & testing |
| Phan Văn Thịnh | 202620045 | PGM P2/P5 file parser & writer (`src/io.c`), testing |
| Hoàng Trung Hiếu | 202611669 | Image transformation & filter algorithms (`src/transform.c`), testing |
| Đỗ Văn Hải | 202614770 | Interactive menu UI (`src/main.c`), sample generator (`tools/gen_samples.c`), sample assets & documentation |

## Alignment with Project Requirements & Grading Rubric

| Rubric Criteria | Weight | Implementation Details |
| :--- | :---: | :--- |
| **2D Allocation & Memory Cleanup** | 35% | Implemented in `src/memory.c` using an array of row pointers (`unsigned char **`), `malloc` + per-row `calloc`, `SIZE_MAX` overflow guard, rollback cleanup on partial allocation failure, dynamic reallocation during 90° rotations, and complete row-by-row deallocation (`pgm_free_pixels`, `pgm_free`). |
| **Image Manipulation Algorithms** | 25% | Implemented in `src/transform.c`: inversion, horizontal flip, $O(H)$ row-pointer swap vertical flip, 90° CW/CCW rotations with grid reallocation, overflow-safe brightness adjustment, contrast scaling around midpoint, plus 2 bonus convolution filters (3×3 box blur and Sobel edge detection). |
| **PGM File I/O Parsing** | 20% | Implemented in `src/io.c`: supports reading/writing both `P2` (ASCII) and `P5` (binary via `"rb"`/`"wb"`), skips `#` comments in headers and `P2` pixel streams, preserves the exact single whitespace delimiter before `P5` binary bytes (`ungetc`), validates dimensions and `max_val` (`1..255`), and checks all `fprintf`/`fwrite`/`fclose` return values. |
| **CLI & Error Handling** | 10% | Implemented in `src/main.c`: supports both interactive menu mode and CLI mode, validates argument counts, corrupt headers, missing files, EOF, and numeric inputs via strict `strtol`/`strtod` parsing (`errno`, trailing characters, `INT_MIN`/`INT_MAX`, `isfinite`). Preserves the previously loaded image if loading a new file fails. |
| **Code Quality & Structuring** | 10% | Modular separation across `include/` (`pgm.h`, `transform.h`), `src/` (`memory.c`, `io.c`, `transform.c`, `main.c`), `samples/`, and `tools/`; compiles cleanly with `-Wall -Wextra -g -lm` and zero warnings. |

## Key Technical Design

* **Data Representation (`include/pgm.h`):** Stores image metadata (`magic[3]`, `width`, `height`, `max_val`) and a dynamically allocated 2D pixel grid (`unsigned char **pixels`) for 8-bit grayscale images (`max_val` in `[1, 255]`).
* **Memory Safety:**
  * Guards against `size_t` multiplication overflow before allocating row pointers.
  * Automatically frees previously allocated rows `0..i-1` if any `calloc` call fails midway.
  * Rotation (`rotate_90`), box blur, and Sobel allocate a fresh destination grid and free the old matrix using the original `height` before updating image dimensions.
  * Uses single-direction `goto cleanup` / `goto done` paths in `src/main.c` to prevent leaks on error returns.
* **Stream Handling:** Uses binary mode (`"rb"` / `"wb"`) for `P5` files to prevent Windows newline translation (`\n` ↔ `\r\n`) from corrupting raw pixel bytes. Interactive format conversion (`P2` ↔ `P5`) modifies a shallow stack copy (`PGMImage tmp = *img`) so the loaded image remains intact without double-free risk.
* **Return-Value Convention:** `pgm_load()` returns `PGMImage*` on success or `NULL` on failure. `pgm_save()` and all transformation functions return `0` on success or `-1` on failure.

## Project Structure

```text
hust-pgm-processor/
├── include/
│   ├── pgm.h              # PGMImage struct, memory & I/O declarations
│   └── transform.h        # Image transformation & filter declarations
├── src/
│   ├── main.c             # Interactive menu UI & CLI entry point
│   ├── memory.c           # 2D dynamic allocation & cleanup routines
│   ├── io.c               # P2 (ASCII) / P5 (Binary) parser & writer
│   └── transform.c        # Matrix transformations & spatial filters
├── samples/
│   ├── sample_grayscale.pgm   # 256×256 P2 test image
│   ├── test_p2.pgm            # 3×3 P2 verification grid
│   ├── test_p5.pgm            # 3×3 P5 binary verification grid
│   ├── letter_h_p2.pgm        # 5×5 P2 image with header comment
│   ├── gradient_p2.pgm        # 16×16 P2 horizontal gradient
│   ├── checker_p5.pgm         # 8×8 P5 binary checkerboard
│   └── invalid_header.pgm     # Deliberately malformed header for error testing
├── tools/
│   └── gen_samples.c      # Standalone utility to regenerate core sample files
├── Makefile               # Cross-platform build script (Windows MinGW / Linux / macOS)
├── .gitignore
└── README.md
```

## Build Instructions

### Using Make (Recommended)
* **Windows (MinGW / MSYS2, CMD or PowerShell):**
  ```powershell
  mingw32-make clean && mingw32-make
  ```
  Produces `pgm_tool.exe`.

* **Linux / macOS:**
  ```bash
  make clean && make
  ```
  Produces `pgm_tool`.

### Direct GCC Compilation
```bash
gcc -Wall -Wextra -g -Iinclude src/*.c -o pgm_tool -lm
```
*(Append `.exe` to the output binary name on Windows if desired. Always place `-lm` after the source files for `sqrt()` linking in `src/transform.c`.)*

### Optional: Regenerate Sample Files
```bash
gcc -Wall -Wextra tools/gen_samples.c -o gen_samples
./gen_samples
```
*(Run from the repository root so files are written into `samples/`.)*

## Usage

### 1. Interactive Menu Mode
Run with no arguments to launch the interactive menu (supports loading images, chaining transformations, and exporting to either `P2` or `P5`):

```bash
./pgm_tool          # Linux / macOS
.\pgm_tool.exe      # Windows PowerShell
```

### 2. Command-Line Interface (CLI) Mode
```text
./pgm_tool <input.pgm> <output.pgm> <op> [param]
```

### Supported Operations (`<op>`)

| Operation | Parameter | Category | Description |
| :--- | :--- | :--- | :--- |
| `flip-h` | — | Core | Horizontal flip (in-place element swap per row) |
| `flip-v` | — | Core | Vertical flip (in-place row-pointer swap, $O(H)$) |
| `rot-cw` | — | Core | 90° clockwise rotation (dynamic grid reallocation) |
| `rot-ccw` | — | Core | 90° counter-clockwise rotation (dynamic grid reallocation) |
| `invert` | — | Core | Negative inversion (`max_val - pixel`; equals `255 - pixel` when `max_val = 255`) |
| `bright` | `<delta>` (int) | Core | Brightness adjustment clamped to `[0, max_val]` (overflow-safe via `double`; menu enforces `[-max_val, max_val]`) |
| `contrast` | `<factor>` (double) | Core | Contrast scaling around midpoint `(max_val + 1) / 2.0`, clamped to `[0, max_val]` |
| `blur` | — | Bonus | 3×3 box blur averaging valid neighborhood pixels |
| `sobel` | — | Bonus | Sobel edge detection ($G = \sqrt{G_x^2 + G_y^2}$), border zeroed, clamped to `[0, max_val]` |

## Examples & Verification

```powershell
# Launch interactive menu (supports P5 <-> P2 format conversion on save)
.\pgm_tool.exe

# Apply Sobel edge detection to a 256×256 P2 image
.\pgm_tool.exe samples\sample_grayscale.pgm out_sobel.pgm sobel

# Flip a P2 image horizontally
.\pgm_tool.exe samples\test_p2.pgm out_flip.pgm flip-h

# Invert a P5 binary checkerboard image
.\pgm_tool.exe samples\checker_p5.pgm out_checker_inv.pgm invert

# Adjust brightness and contrast
.\pgm_tool.exe samples\sample_grayscale.pgm out_bright.pgm bright 30
.\pgm_tool.exe samples\sample_grayscale.pgm out_contrast.pgm contrast 1.2

# Error-handling verification (exits cleanly with non-zero status and error message)
.\pgm_tool.exe samples\invalid_header.pgm out_bad.pgm invert
.\pgm_tool.exe samples\test_p2.pgm out_err.pgm bright abc
```

On Linux/macOS, replace `.\pgm_tool.exe` and `\` with `./pgm_tool` and `/`.
