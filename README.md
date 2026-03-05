# Ray Tracer

A simple ray tracer written in C++ for a college computer graphics class. It renders a sphere illuminated by one or two point light sources and outputs a raw grayscale image.

## How It Works

The program casts a ray from the viewer through each pixel of a 256x256 image plane and checks for intersection with a sphere of radius 3 centered at the origin. For each ray that hits the sphere:

1. The intersection point is computed by solving the quadratic ray-sphere intersection equation.
2. The surface normal at the intersection point is calculated.
3. Diffuse lighting (Lambertian shading) is applied using the dot product of the surface normal and the light direction vector.
4. The resulting intensity is written as a grayscale pixel value.

Two light sources are supported. Their contributions are summed together. Pixels that miss the sphere receive a low ambient value (32).

## Usage

Compile and run:

```sh
g++ rt.cpp -o rt
./rt
```

The program prompts for five inputs:

- `p1`, `q1` — x and y direction components of the first light source
- `p2`, `q2` — x and y direction components of the second light source
- `z0` — z position of the camera/viewer

Output is written to `sphere.raw`, a 256x256 raw 8-bit grayscale binary image.

## Viewing the Output

The `.raw` file can be opened with image tools that support raw formats. For example, with ImageMagick:

```sh
display -size 256x256 -depth 8 gray:sphere.raw
```

Or convert to PNG:

```sh
convert -size 256x256 -depth 8 gray:sphere.raw sphere.png
```

## Files

| File | Description |
|------|-------------|
| `rt.cpp` | Main source file |
| `sphere.data` | Sample output (raw grayscale image) |
| `a.out` | Compiled binary |
