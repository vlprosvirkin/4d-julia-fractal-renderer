# Morphosis - 4D Julia Set Fractal Renderer

A powerful OpenGL-based application for generating and visualizing 4D Julia set fractals with interactive controls and export capabilities.

## Features

- **4D Julia Set Generation**: Create complex mathematical fractals using quaternion mathematics
- **Interactive 3D Visualization**: Real-time OpenGL rendering with mouse controls
- **GUI Interface**: Simple graphical interface with colored buttons for easy operation
- **OBJ Export**: Export generated fractals as 3D models for use in other applications
- **Custom Parameters**: Adjust fractal parameters including quaternion components, step size, and iterations

## Quick Start

### Prerequisites

- macOS with Xcode Command Line Tools
- OpenGL support
- GLFW and GLEW libraries (installed via Homebrew)

### Installation

1. Clone the repository:
```bash
git clone <repository-url>
cd cursor-reverse-hackathon
```

2. Install dependencies:
```bash
brew install glfw glew
```

3. Compile the project:
```bash
make clean && make
```

## Usage

### Command Line Options

```bash
# Launch GUI interface
./morphosis -gui

# Direct visualization with default parameters
./morphosis -d

# Custom parameters (step_size qx qy qz qw)
./morphosis 0.05 -0.2 0.8 0.0 0.0

# Matrix-based generation
./morphosis -m matrix_file.txt

# Export OBJ file
./morphosis -o output.obj
```

### GUI Controls

The GUI provides a simple interface with colored buttons:

- **Red Button (1)**: Launch 3D Visualization
- **Green Button (2)**: Regenerate Fractal with current parameters
- **Blue Button (3)**: Export OBJ File
- **Magenta Button (4)**: Reset Parameters to defaults
- **ESC**: Exit application

### 3D Visualization Controls

When in visualization mode:

- **Mouse**: Rotate camera around the fractal
- **Mouse Wheel**: Zoom in/out
- **R**: Reset camera position
- **ESC**: Exit visualization

## Technical Details

### Architecture

- **Language**: C with OpenGL
- **Graphics**: OpenGL 3.3+ with GLFW for window management
- **Mathematics**: Custom quaternion and complex number libraries
- **Rendering**: Real-time 3D visualization with shader-based rendering

### Key Components

- `main.c`: Application entry point and command-line parsing
- `gui_app.c`: GUI interface implementation
- `gl_draw.c`: OpenGL rendering and visualization
- `build_fractal.c`: Fractal generation algorithms
- `lib_complex.c`: Mathematical computation library

### Fractal Parameters

- **Quaternion Components (qx, qy, qz, qw)**: Define the Julia set shape
- **Step Size**: Controls resolution and detail level
- **Iterations**: Maximum number of iterations for convergence

## Examples

### Basic Usage
```bash
# Start with GUI
./morphosis -gui

# Generate a specific fractal
./morphosis 0.05 -0.2 0.8 0.0 0.0

# Export to OBJ
./morphosis -o my_fractal.obj
```

### Parameter Examples
```bash
# High detail fractal
./morphosis 0.01 -0.2 0.8 0.0 0.0

# Different quaternion values
./morphosis 0.05 0.1 -0.3 0.7 0.1

# Low iteration count for faster generation
./morphosis 0.1 -0.2 0.8 0.0 0.0
```

## File Structure

```
├── srcs/           # Source code
├── includes/       # Header files
├── shaders/        # OpenGL shaders
├── libft/          # Custom C library
├── obj/            # Compiled objects
├── Makefile        # Build configuration
└── README.md       # This file
```

## Troubleshooting

### Common Issues

1. **Compilation Errors**: Ensure all dependencies are installed
2. **OpenGL Issues**: Check graphics driver compatibility
3. **GUI Not Responding**: Try the direct visualization mode (`-d`)

### Performance Tips

- Use larger step sizes for faster generation
- Reduce iteration count for quicker results
- Close other graphics-intensive applications

## Contributing

This project is part of a hackathon submission. For improvements or bug reports, please create an issue or submit a pull request.

## License

This project is open source. Please check the license file for details.

---

**Note**: This application is designed for educational and research purposes in fractal mathematics and computer graphics.