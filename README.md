gcc main.c -o main && ./main

ffmpeg -i out-%02d.ppm -r 60 out.mp4