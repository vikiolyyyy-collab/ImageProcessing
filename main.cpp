#include <iostream>
#include <vector>
#include <chrono>
#include <cstddef>
#include "processing.h"

#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h"

int main() {
    int width, height, channels;
    unsigned char* image = stbi_load("input.jpg", &width, &height, &channels, 3);

    if (image == nullptr) {
        std::cout << "Error loading image\n";
        return 1;
    }

    std::cout << "Width: " << width << "\n";
    std::cout << "Height: " << height << "\n";

    int mode, radius = 1, threadCount;
    std::cout << "1. Invert\n2. Blur\nChoose filter: ";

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
    if (!(std::cin >> threadCount) || threadCount < 1 || threadCount > 32) {
        stbi_image_free(image);
        return 1;
    }

    std::vector<unsigned char> result(static_cast<std::size_t>(width) * height * 3);
    std::vector<unsigned char> sequentialResult(result.size());

    auto start = std::chrono::steady_clock::now();
    processParallel(image, result.data(), width, height, mode, radius, threadCount);
    auto end = std::chrono::steady_clock::now();
    double parallelTime = std::chrono::duration<double>(end - start).count();

    auto seqStart = std::chrono::steady_clock::now();
    processSequential(image, sequentialResult.data(), width, height, mode, radius);
    auto seqEnd = std::chrono::steady_clock::now();
    double sequentialTime = std::chrono::duration<double>(seqEnd - seqStart).count();

    std::cout << "\nTime with threads: " << parallelTime << " sec\n";
    std::cout << "Time without threads: " << sequentialTime << " sec\n";

    if (parallelTime > 0) {
        std::cout << "Time ratio: " << sequentialTime / parallelTime << "x\n";
    }

    if (result == sequentialResult) {
        std::cout << "Same results\n";
    } else {
        std::cout << "Different results\n";
    }

    int saved = stbi_write_png("result.png", width, height, 3,
                               result.data(), width * 3);
    stbi_image_free(image);

    if (saved == 0) {
        std::cout << "Error saving image\n";
        return 1;
    }

    std::cout << "Image saved\n";
    return 0;
}
