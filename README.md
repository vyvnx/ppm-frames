ppm-frames
==========

video from pure c. no graphics library, just bytes.

```
  for frame in 0..59:
    write "P6 960 540 255" + raw rgb pixels ─▶ frames/out-NN.ppm
                                                     │
                                          ffmpeg ────┘─▶ out.mp4
```

```
  ▓▓▓▓░░░░▓▓▓▓░░░░      ░▓▓▓▓░░░░▓▓▓▓░░░      ░░▓▓▓▓░░░░▓▓▓▓░░
  ▓▓▓▓░░░░▓▓▓▓░░░░  ─▶  ░▓▓▓▓░░░░▓▓▓▓░░░  ─▶  ░░▓▓▓▓░░░░▓▓▓▓░░
  ░░░░▓▓▓▓░░░░▓▓▓▓      ▓░░░░▓▓▓▓░░░░▓▓▓      ▓▓░░░░▓▓▓▓░░░░▓▓
        frame 0              frame 1              frame 2
```

a red/green checkerboard that slides diagonally, one pixel per frame.


run
---

```sh
gcc main.c -o main && ./main
ffmpeg -framerate 60 -i frames/out-%02d.ppm -pix_fmt yuv420p out.mp4
```


why ppm
-------

it is the simplest image format there is: a text header, then width × height
rgb triples. any program that can write bytes can make images, and ffmpeg
turns them into video.
