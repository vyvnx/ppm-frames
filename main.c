#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

static void ensure_directory_exists(const char *dir_path) {
  struct stat st;
  if (stat(dir_path, &st) == 0) {
    if (S_ISDIR(st.st_mode)) {
      return;
    }
    fprintf(stderr, "error: '%s' exists but is not a directory\n", dir_path);
    exit(1);
  }

  if (mkdir(dir_path, 0755) != 0) {
    if (errno == EEXIST) {
      return; // race-safe: someone else created it
    }
    fprintf(stderr, "error: failed to create directory '%s': %s\n", dir_path, strerror(errno));
    exit(1);
  }
}

int main()
{
  const char *out_dir = "frames";
  ensure_directory_exists(out_dir);

  for (int i = 0; i < 60; ++i) {
    char output_path[256];
    int n = snprintf(output_path, sizeof(output_path), "%s/out-%02d.ppm", out_dir, i);
    if (n < 0 || (size_t)n >= sizeof(output_path)) {
      fprintf(stderr, "error: output path was truncated\n");
      return 1;
    }

    FILE *f = fopen(output_path, "wb");
    if (!f) {
      fprintf(stderr, "error: fopen('%s') failed: %s\n", output_path, strerror(errno));
      return 1;
    }

    int w = 16 * 60;
    int h = 9 * 60;

    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");

    for (int y = 0; y < h; ++y) {
      for (int x = 0; x < w; ++x) {
        if (((x + i) / 60 + (y + i) / 60) % 2) {
          fputc(0xFF, f);
          fputc(0x00, f);
          fputc(0x00, f);
        }
        else {
          fputc(0x00, f);
          fputc(0xFF, f);
          fputc(0x00, f);
        }
      }
    }

    if (fclose(f) != 0) {
      fprintf(stderr, "error: fclose('%s') failed: %s\n", output_path, strerror(errno));
      return 1;
    }
    printf("generated %s\n", output_path);
  }
  return 0;
}
