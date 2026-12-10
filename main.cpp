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
#include <utility>

struct Task {
    int startRow;
    int endRow;
};

struct Result {
    int startRow;
    std::vector<unsigned char> pixels;
};

void invert(const unsigned char* image, unsigned char* result,
            int width, Task task) {
    for (int y = task.startRow; y < task.endRow; y++) {
        for (int x = 0; x < width * 3; x++) {
            int i = y * width * 3 + x;
            result[(y - task.startRow) * width * 3 + x] = 255 - image[i];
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

                result[((y - task.startRow) * width + x) * 3 + c] = sum / count;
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
              BlockingQueue<Result>& results,
              const unsigned char* image,
              int width, int height,
              int mode, int radius) {
    Task task;

    while (queue.pop(task)) {
        Result result;
        result.startRow = task.startRow;
        result.pixels.resize(
            (task.endRow - task.startRow) * width * 3
        );

        if (mode == 1) {
            invert(image, result.pixels.data(), width, task);
        } else {
            blur(image, result.pixels.data(),
                 width, height, radius, task);
        }

        results.push(std::move(result));
    }
}

void writer(BlockingQueue<Result>& results,
            unsigned char* image, int width) {
    Result result;

    while (results.pop(result)) {
        std::copy(
            result.pixels.begin(),
            result.pixels.end(),
            image + result.startRow * width * 3
        );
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
BlockingQueue<Result> results;

std::vector<std::thread> workers;

std::thread writerThread(
    writer, std::ref(results), result.data(), width
);

for (int i = 0; i < threadCount; i++) {
    workers.emplace_back(
        consumer, std::ref(queue), std::ref(results),
        image, width, height, mode, radius
    );
}

std::thread producerThread(
    producer, std::ref(queue), height
);

producerThread.join();

for (auto& worker : workers) {
    worker.join();
}

results.close();
writerThread.join();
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