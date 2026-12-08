#include <iostream>
#include <vector>
#include <algorithm>
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h"

void invert(unsigned char* image, int width, int height) {
    for (int i = 0; i < width * height * 3; i++) {
        image[i] = 255 - image[i];
    }
}

void blur(unsigned char* image, int width, int height, int radius) {
    std::vector<unsigned char> result(width * height * 3);

    for (int y = 0; y < height; y++) {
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

    std::copy(result.begin(), result.end(), image);
}

int main() {
    int width, height, channels;

    unsigned char* image = stbi_load(
        "input.jpg", &width, &height, &channels, 3
    );

    if (image == nullptr) {
        std::cout << "Error loading image" << std::endl;
        return 1;
    }

    std::cout << "Width: " << width << std::endl;
    std::cout << "Height: " << height << std::endl;

    int mode;

std::cout << "1. Invert\n";
std::cout << "2. Blur\n";
std::cout << "Choose filter: ";
std::cin >> mode;

if (mode == 1) {
    invert(image, width, height);
} else if (mode == 2) {
    int radius;
    std::cout << "Enter blur radius (1-20): ";

    if (!(std::cin >> radius) || radius < 1 || radius > 20) {
        stbi_image_free(image);
        return 1;
    }

    blur(image, width, height, radius);
} else {
    std::cout << "Invalid mode\n";
    stbi_image_free(image);
    return 1;
}
    
    int result = stbi_write_png(
        "result.png", width, height, 3, image, width * 3
    );

    stbi_image_free(image);

    if (result == 0) {
        std::cout << "Error saving image" << std::endl;
        return 1;
    }

    std::cout << "Image saved" << std::endl;

    return 0;
}