#pragma once

struct Task {
    int startRow;
    int endRow;
};

void invert(const unsigned char* image, unsigned char* result,
            int width, Task task);
void blur(const unsigned char* image, unsigned char* result,
          int width, int height, int radius, Task task);
