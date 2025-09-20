# Morphosis Commands Reference

## Quick Commands

```bash
# Build the project
make clean && make

# Launch GUI (recommended)
./morphosis -gui

# Direct visualization
./morphosis -d

# Custom fractal parameters
./morphosis <step_size> <qx> <qy> <qz> <qw>
```

## GUI Controls

| Button | Color | Action |
|--------|-------|--------|
| 1 | Red | Launch 3D Visualization |
| 2 | Green | Regenerate Fractal |
| 3 | Blue | Export OBJ File |
| 4 | Magenta | Reset Parameters |
| ESC | - | Exit |

## 3D Visualization Controls

| Key/Input | Action |
|-----------|--------|
| Mouse Drag | Rotate camera |
| Mouse Wheel | Zoom in/out |
| R | Reset camera |
| ESC | Exit |

## Example Commands

```bash
# High detail fractal
./morphosis 0.01 -0.2 0.8 0.0 0.0

# Fast generation
./morphosis 0.1 -0.2 0.8 0.0 0.0

# Different shape
./morphosis 0.05 0.1 -0.3 0.7 0.1
```

## Troubleshooting

- If GUI crashes: Use `./morphosis -d` for direct visualization
- If compilation fails: Run `brew install glfw glew`
- If visualization is black: Try different parameters or reset with R key
