# 4D Julia Set Fractal Renderer

> Real-time 4D fractal visualization using OpenGL and quaternion mathematics

## 🎯 What It Does

This project renders **4D Julia set fractals** in real-time 3D using:
- **Quaternion mathematics** for 4D complex number calculations
- **Marching Cubes algorithm** for 3D surface extraction
- **OpenGL** for real-time rendering
- **OBJ export** for 3D model saving

## 🚀 Quick Start

```bash
# Build
make

# Run with default parameters
./morphosis -d

# Run with custom parameters
./morphosis 0.1 1.0 0.0 0.0 0.0

# Test everything works
./test_morphosis.sh
```

## 📋 Usage Examples

```bash
# Default mode (quick test)
./morphosis -d

# Custom quaternion parameters
./morphosis <step_size> <q.x> <q.y> <q.z> <q.w>

# Load from matrix file
./morphosis -m matrix.mat

# Load from poem file  
./morphosis -p poem.txt
```

## 🧮 The Math

Computes 4D Julia sets using:
```
z_{n+1} = z_n² + c
```
Where `z` and `c` are quaternions (4D complex numbers).

## 🎮 Controls

- **Mouse**: Rotate camera
- **Keyboard**: Adjust parameters
- **S key**: Export to OBJ file
- **Ctrl+C**: Exit

## 🛠 Dependencies

- OpenGL, GLFW, GLEW, cglm, OpenSSL
- C compiler (GCC/Clang)

## 📊 What You'll See

1. **Progress counter** (1/60 to 60/60) - fractal computation
2. **OpenGL window** - real-time 3D visualization
3. **Interactive 3D model** - rotatable fractal surface
4. **OBJ export** - save 3D model for external use

## 🎯 Key Features

- ✅ **Real-time rendering** of 4D fractals
- ✅ **Interactive 3D exploration**
- ✅ **OBJ model export**
- ✅ **Multiple input methods**
- ✅ **Optimized performance**

---

**This is a sophisticated mathematical visualization tool that creates beautiful 3D representations of 4D fractal structures.**
