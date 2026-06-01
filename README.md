# Computer Graphics Gallery Wall (2D Rendering)

A performance-accelerated 2D digital art gallery application built with C++ and SDL2. The program generates a realistic brick/mortar background pattern dynamically and applies advanced math-based, multi-layered 3D golden frames around high-resolution texture scenes using a hardware-accelerated rendering pass.

## 🚀 Features
* **Dynamic Geometry Generation:** Renders an alternating brick pattern background on the fly with automatic row-offsets and color variations for structural depth.
* **Realistic 3D Framing (Specular Shading):** Uses floating-point linear interpolation curves to render metallic gradients, bevels, inner shadow contours, miter joints, and crisp ivory highlight rims matching real-world museum moldings.
* **Asynchronous Fallback Loading:** Safely initializes image textures (`PNG`) and automatically deploys a clean colored placeholder if an asset file is corrupt or missing.
* **Hardware VSync Integration:** Configured to run on hardware-accelerated modes tightly bound to the display refresh rate for smooth rendering.

---

## 🛠️ Prerequisites & Dependencies
To compile and run this repository, ensure your environment has the following installed:

* **Compiler:** `GCC / g++` (MinGW-w64 toolchain configured with `C++17` standard or higher)
* **Graphics Library:** `SDL2` (Simple DirectMedia Layer core library)
* **Image Extension Library:** `SDL2_image` (Configured to support `PNG` format decoders)

---

## 📁 Project Structure & Assets
Place all source code and visual resources inside the same working directory:

```text
├── main.cpp                     # Unified C++ Source Code File
├── scene1-destruction.png        # Top-Left Gallery Asset
├── scene2-renewal.png            # Top-Right Gallery Asset
├── dodecahedron.png              # Bottom-Center Geometry Asset
└── SDL2 / MinGW Binaries         # Standard runtime DLL dependencies (.dll)
