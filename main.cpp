#include <iostream>
#include <vector>
#include <algorithm>
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"
#include <thread>
#include "blocking_queue.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h"
#include <functional>

struct Task {
    int startRow;
    int endRow;
};

void invert(const unsigned char* image, unsigned char* result,
            int width, Task task) {
    for (int y = task.startRow; y < task.endRow; y++) {
        for (int x = 0; x < width * 3; x++) {
            int i = y * width * 3 + x;
            result[i] = 255 - image[i];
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
                            sum += image[(ny * width + nx) * 3 + c];
                            count++;
                        }
                    }
                }

                result[(y * width + x) * 3 + c] = sum / count;
            }
        }
    }
}

void producer(BlockingQueue<Task>& queue, int height) {
    int blockSize = 32;

    for (int y = 0; y < height; y += blockSize) {
        queue.push({y, std::min(y + blockSize, height)});
    }

    queue.close();
}

void consumer(BlockingQueue<Task>& queue,
              const unsigned char* image,
              unsigned char* result,
              int width, int height,
              int mode, int radius) {
    Task task;

    while (queue.pop(task)) {
        if (mode == 1) {
            invert(image, result, width, task);
        } else {
            blur(image, result, width, height, radius, task);
        }
    }
}

int main() {
    int width, height, channels;

    unsigned char* image = stbi_load(
        "input.jpg", &width, &height, &channels, 3
    );

    if (image == nullptr) {
        std::cout << "Error loading image\n";
        return 1;
    }

    std::cout << "Width: " << width << "\n";
    std::cout << "Height: " << height << "\n";

    int mode, radius = 1, threadCount;

    std::cout << "1. Invert\n";
    std::cout << "2. Blur\n";
    std::cout << "Choose filter: ";

    if (!(std::cin >> mode) || (mode != 1 && mode != 2)) {
        stbi_image_free(image);
        return 1;
    }

    if (mode == 2) {
        std::cout << "Enter blur radius (1-20): ";

        if (!(std::cin >> radius) || radius < 1 || radius > 20) {
            stbi_image_free(image);
            return 1;
        }
    }

    std::cout << "Enter number of threads (1-32): ";

    if (!(std::cin >> threadCount) ||
        threadCount < 1 || threadCount > 32) {
        stbi_image_free(image);
        return 1;
    }

    std::vector<unsigned char> result(
        static_cast<size_t>(width) * height * 3
    );

    BlockingQueue<Task> queue;
    std::vector<std::thread> workers;

    for (int i = 0; i < threadCount; i++) {
        workers.emplace_back(
            consumer, std::ref(queue), image,
            result.data(), width, height, mode, radius
        );
    }

    std::thread producerThread(
        producer, std::ref(queue), height
    );

    producerThread.join();

    for (auto& worker : workers) {
        worker.join();
    }

    int saved = stbi_write_png(
        "result.png", width, height, 3,
        result.data(), width * 3
    );

    stbi_image_free(image);

    if (saved == 0) {
        std::cout << "Error saving image\n";
        return 1;
    }

    std::cout << "Image saved\n";

    return 0;
}