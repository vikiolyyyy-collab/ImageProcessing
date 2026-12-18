#include <iostream>
#include <vector>
#include <thread>
#include <string>
#include <initializer_list>
#include "filters.h"
#include "processing.h"
#include "blocking_queue.h"

bool testInvert() {
    unsigned char image[] = {255, 100, 0};
    unsigned char result[3];
    invert(image, result, 1, {0, 1});
    return result[0] == 0 && result[1] == 155 && result[2] == 255;
}

bool testDoubleInvert() {
    std::vector<unsigned char> image = {10, 20, 30, 40, 50, 60};
    std::vector<unsigned char> first(6), second(6);
    invert(image.data(), first.data(), 2, {0, 1});
    invert(first.data(), second.data(), 2, {0, 1});
    return image == second;
}

bool testBlur() {
    std::vector<unsigned char> image = {
        0, 0, 0, 30, 60, 90, 90, 120, 150
    };
    std::vector<unsigned char> result(9);
    blur(image.data(), result.data(), 3, 1, 1, {0, 1});
    return result == std::vector<unsigned char>{15, 30, 45, 40, 60, 80, 60, 90, 120};
}

bool testEdges() {
    std::vector<unsigned char> image = {12, 34, 56};
    std::vector<unsigned char> result(3);
    blur(image.data(), result.data(), 1, 1, 20, {0, 1});
    return image == result;
}

bool testQueue() {
    BlockingQueue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.close();
    int value;
    return queue.pop(value) && value == 10 &&
           queue.pop(value) && value == 20 && !queue.pop(value);
}

bool testClose() {
    BlockingQueue<int> queue;
    bool popped = true;
    std::thread worker([&] {
        int value;
        popped = queue.pop(value);
    });
    queue.close();
    worker.join();
    return !popped;
}

bool testParallel(int mode) {
    int width = 17, height = 99;
    std::vector<unsigned char> image(width * height * 3);
    for (std::size_t i = 0; i < image.size(); i++) {
        image[i] = static_cast<unsigned char>((i * 13 + i / 7) % 256);
    }
    std::vector<unsigned char> expected(image.size());
    processSequential(image.data(), expected.data(), width, height, mode, 3);

    for (int count : {1, 2, 4, 8}) {
        std::vector<unsigned char> result(image.size());
        processParallel(image.data(), result.data(), width, height, mode, 3, count);
        if (result != expected) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 2) return 1;
    std::string name = argv[1];
    bool passed = false;

    if (name == "invert") passed = testInvert();
    else if (name == "double_invert") passed = testDoubleInvert();
    else if (name == "blur") passed = testBlur();
    else if (name == "edges") passed = testEdges();
    else if (name == "queue") passed = testQueue();
    else if (name == "close") passed = testClose();
    else if (name == "parallel_invert") passed = testParallel(1);
    else if (name == "parallel_blur") passed = testParallel(2);

    std::cout << name << (passed ? ": OK\n" : ": FAIL\n");
    return passed ? 0 : 1;
}
