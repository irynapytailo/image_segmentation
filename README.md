# Fast Image Segmentation

Fast connected-component segmentation algorithm for large binary images written in C++17.

## Features

- Run-length encoding (RLE) based segmentation
- Connected component extraction
- Color assignment for each detected object
- PNG input/output using stb_image
- Optimized for high-resolution images

## Performance

Test image size:

3840 × 2160 pixels

Execution time:

| Stage | Time |
|-------|------:|
| Building segments | 117 ms |
| Building connected components | 211 ms |
| Color detection | 58 ms |
| **Total** | **385 ms** |

## Build

```bash
mkdir build
cd build

cmake ..
make
```

## Project structure

```
include/
    Image.h
    Segmentation.h

src/
    main.cpp
    Image.cpp
    Segmentation.cpp

third_party/
    stb_image.h
    stb_image_write.h

images/
    mask.png
    color_mask.png

result/
    result.png
```

## Example

Input binary mask:

(images/mask.png)

Input color mask:

(images/color_mask.png)


Output image:

(result/result.png)
