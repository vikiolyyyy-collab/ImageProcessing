#include "filters.h"
#include <cstddef>

void invert(const unsigned char* image, unsigned char* result,
            int width, Task task) {
    for (int y = task.startRow; y < task.endRow; y++) {
        for (int x = 0; x < width * 3; x++) {
            std::size_t i = static_cast<std::size_t>(y) * width * 3 + x;
            result[static_cast<std::size_t>(y - task.startRow) * width * 3 + x] =
                255 - image[i];
        }
    }
}

void blur(const unsigned char* image, unsigned char* result,
          int width, int height, int radius, Task task) {
    for (int y = task.startRow; y < task.endRow; y++) {
        for (int x = 0; x < width; x++) {
            for (int c = 0; c < 3; c++) {
                int sum = 0;
                int count = 0;

                for (int dy = -radius; dy <= radius; dy++) {
                    for (int dx = -radius; dx <= radius; dx++) {
                        int ny = y + dy;
                        int nx = x + dx;

                        if (nx >= 0 && nx < width &&
                            ny >= 0 && ny < height) {
                            sum += image[(static_cast<std::size_t>(ny) * width + nx) * 3 + c];
                            count++;
                        }
                    }
                }

                result[(static_cast<std::size_t>(y - task.startRow) * width + x) * 3 + c] = sum / count;
            }
        }
    }
}
