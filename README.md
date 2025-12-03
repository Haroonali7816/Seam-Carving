***Seam Carving — Content-Aware Image Resizing (C)***

A lightweight C implementation of content-aware image resizing using the seam carving algorithm. The program intelligently reduces image width by removing low-importance pixel seams while preserving key visual content.

**What It Does**

Computes pixel energy based on color gradients

Uses dynamic programming to find the lowest-energy seam

Traces and removes seams with deterministic tie-breaking

Outputs resized images in PPM format

Supports printing statistics, visualizing the seam path, or running multiple carving steps

**How to Run**
```
 make
./bin/carve_debug -n 20 input.ppm

```

**Other options:**
```

-s   print image stats  
-p   print the minimal seam path  
-n   remove N seams
```

***Key Highlights***

Efficient DP-based seam detection

Clean memory management and safe pixel handling

Minimal, dependency-free C code

Works well for natural images, graphics, and photos
