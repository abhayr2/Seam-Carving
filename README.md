# C++ Seam Carving Implementation

This is a C++ project that implements the seam carving algorithm for content-aware image resizing. The program can reduce the dimensions of an image by intelligently finding and removing the "least important" vertical or horizontal seams (paths of low-energy pixels).

This implementation uses the OpenCV library for image processing and includes a custom `DynamicArray` template class for managing data structures.

## Features

  * **Content-Aware Resizing:** Reduces image size without distorting important objects.
  * **Vertical Seam Removal:** Intelligently shortens the width of an image.
  * **Horizontal Seam Removal:** Intelligently shortens the height of an image.
  * **Dynamic Programming:** Uses a dynamic programming approach to find the optimal low-energy seams.
  * **Gradient-Based Energy:** Calculates pixel energy using a dual-gradient energy function.

## Dependencies

To compile and run this project, you will need:

  * A C++ compiler (e.g., `g++`)
  * **OpenCV** (Open Source Computer Vision Library)

## Compilation

You must link against the OpenCV libraries during compilation. A typical compilation command using `g++` and `pkg-config` is:

```bash
g++ Seam_Carving.cpp -o seam_carver $(pkg-config --cflags --libs opencv4)
```

*Note: If you have a different version of OpenCV, you might need to adjust `opencv4` to `opencv` or the specific version you have installed.*

## Usage

After compiling, run the executable from your terminal:

```bash
./seam_carver
```

The program will then prompt you to provide four inputs:

1.  **Input Image Path:** The file path to the image you want to resize (e.g., `images/my_photo.jpg`).
2.  **Target Height:** The desired final height in pixels.
3.  **Target Width:** The desired final width in pixels.
4.  **Output Image Path:** The file path to save the resized image (e.g., `output/resized_photo.png`).

### Example

```
Enter input image path: input.jpg
Enter target height: 600
Enter target width: 800
Enter output image path: output.jpg

Original dimensions: 1080x1920
Final dimensions: 600x800
Seam carving completed
```

## Algorithm Overview

1.  **Energy Calculation:** An energy value is computed for each pixel. This value represents the pixel's "importance" or "contrast" with its neighbors. This implementation uses a dual-gradient energy function, which sums the squared color differences in both the X and Y directions.

2.  **Dynamic Programming:**

      * **For Vertical Seams:** A 2D DP table is built from the top row to the bottom row. Each cell `dp[i][j]` stores the minimum cumulative energy of any seam ending at pixel `(i, j)`.
      * **For Horizontal Seams:** A similar DP table is built, but it progresses from the left column to the right column.

3.  **Seam Identification:** The algorithm finds the minimum energy value in the last row (for vertical seams) or last column (for horizontal seams). It then backtracks using a `parent` matrix to reconstruct the complete low-energy seam.

4.  **Seam Removal:** A new image is constructed with the reduced dimensions (`width - 1` or `height - 1`). All pixels from the original image are copied over, *except* for the pixels belonging to the identified seam.

5.  **Iteration:** This process of finding and removing seams is repeated in a loop until the image's dimensions match the target height and width.
 
 
## Implementation Details

  * **`DynamicArray<T>`:** A custom template-based dynamic array is implemented to manage the seam paths. It provides `push_back`, an `operator[]`, and `getSize` methods, similar to `std::vector`.
  * **Memory Management:** The 2D arrays for energy, DP values, and parent pointers are manually allocated on the heap using `new[]`. They are explicitly deallocated using `delete[]` at the end of each seam-finding function to prevent memory leaks.
