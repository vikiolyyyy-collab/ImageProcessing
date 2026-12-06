#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h"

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