# Ray Tracer in C++

A simple ray tracer written in C++ from scratch. It renders 3D scenes using rays, sphere intersections, camera projection, and diffuse shading.

Rendered images are saved in PPM format. Multiple rendered images can also be combined into an MP4 video using FFmpeg.

![Ray Tracer Preview](image.png)

## Features

- 3D vector mathematics (Vec3)
- RGB color representation
- PPM image generation
- Ray generation
- Ray-sphere intersection
- Camera implementation
- Diffuse shading
- Rendering multiple frames
- MP4 video generation using FFmpeg

## Requirements

- C++ compiler (g++)
- FFmpeg (for video generation)

## How to Compile

```bash
g++ -std=c++17 main.cpp -o raytracer
```

## How to Run

```bash
./raytracer
```

The program renders the scene and saves the resulting images in PPM format.

## Generating an MP4 Video

You can use FFmpeg to combine the rendered PPM images into an MP4 video.

```bash
ffmpeg -framerate 30 -i image%d.ppm \
       -c:v libx264 -pix_fmt yuv420p output.mp4
```

### Command Explanation

- `-framerate 30` — Sets the video to 30 frames per second.
- `-i image%d.ppm` — Reads sequentially numbered PPM images (image1.ppm, image2.ppm, etc.).
- `-c:v libx264` — Encodes the video using the H.264 codec.
- `-pix_fmt yuv420p` — Uses a widely compatible pixel format.
- `output.mp4` — Sets the output video filename.

## Playing the Video

To play the generated video in an infinite loop:

```bash
ffplay -loop 0 output.mp4
```

- `-loop 0` — Repeats playback indefinitely.

## Image Format

The renderer uses the PPM (Portable Pixmap) format to write images directly without external image libraries.

## License

This project is intended for learning and experimentation with ray tracing and computer graphics.