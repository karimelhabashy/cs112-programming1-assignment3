# CS112 — Programming 1: Assignment 3

A photo editing console application in C++ that applies filters to BMP images, implemented in two versions: grayscale and full RGB.

---

## Programs

### 1. Grayscale Photo Editor
**File**: `grayscale_filters.cpp`  
**Language**: C++ (with custom BMP library)

Applies 12 filters to 256×256 grayscale BMP images.

**How it works:**
- Loads a BMP image into a `unsigned char image[256][256]` array via a custom `bmplib`
- User selects filters from a numbered menu in a loop
- Each filter directly manipulates pixel values in-place
- After editing, the image can be saved or another photo loaded

**Available filters:**
| # | Filter | Description |
|---|--------|-------------|
| 1 | Black & White | Threshold-based conversion |
| 2 | Invert | Negates each pixel (`255 - value`) |
| 3 | Merge | Averages two images pixel-by-pixel |
| 4 | Flip | Diagonal swap across pixels |
| 5 | Darken/Lighten | Decrements or increments pixel values by 50 |
| 6 | Rotate | 90°/180°/270° rotation via matrix transposition |
| 7 | Edge Detection | Highlights pixel boundaries |
| 8 | Enlarge | Scales up a selected quarter to fill the image |
| 9 | Shrink | Down-samples by a user-specified factor |
| 10 | Mirror | Mirrors chosen half (vertical or horizontal) |
| 11 | Shuffle | Rearranges the 4 image quadrants in a custom order |
| 12 | Blur | 3×3 neighborhood averaging |

**Compile & Run:**
```bash
g++ grayscale_filters.cpp -o grayscale_editor
./grayscale_editor
```

---

### 2. RGB Photo Editor (Bonus)
**File**: `rgb_filters.cpp`  

Same 12 filters applied to full-color RGB BMP images using a `unsigned char image[256][256][3]` array.

**Compile & Run:**
```bash
g++ rgb_filters.cpp -o rgb_editor
./rgb_editor
```

---

## BMP Library
The `bmplib.cpp` / `bmplib.h` files provide low-level BMP read/write functions used by both programs. Both source files must be compiled together or `bmplib.cpp` must be present in the same directory (it is `#include`d directly).

---

## Task
See `task.pdf` for the original assignment specification.
