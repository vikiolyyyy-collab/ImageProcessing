#include "processing.h"
#include "filters.h"
#include "blocking_queue.h"
#include <algorithm>
#include <vector>
#include <thread>
#include <functional>
#include <utility>
#include <cstddef>

struct Result {
    int startRow;
    std::vector<unsigned char> pixels;
};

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
              int width, int height, int mode, int radius) {
    Task task;

    while (queue.pop(task)) {
        Result result;
        result.startRow = task.startRow;
        result.pixels.resize(
            static_cast<std::size_t>(task.endRow - task.startRow) * width * 3
        );

        if (mode == 1) {
            invert(image, result.pixels.data(), width, task);
        } else {
            blur(image, result.pixels.data(), width, height, radius, task);
        }

        results.push(std::move(result));
    }
}

void writer(BlockingQueue<Result>& results,
            unsigned char* image, int width) {
    Result result;

    while (results.pop(result)) {
        std::copy(result.pixels.begin(), result.pixels.end(),
                  image + static_cast<std::size_t>(result.startRow) * width * 3);
    }
}

void processParallel(const unsigned char* image, unsigned char* result,
                     int width, int height, int mode, int radius,
                     int threadCount) {
    BlockingQueue<Task> queue;
    BlockingQueue<Result> results;
    std::vector<std::thread> workers;

    std::thread writerThread(writer, std::ref(results), result, width);

    for (int i = 0; i < threadCount; i++) {
        workers.emplace_back(consumer, std::ref(queue), std::ref(results),
                             image, width, height, mode, radius);
    }

    std::thread producerThread(producer, std::ref(queue), height);
    producerThread.join();

    for (auto& worker : workers) {
        worker.join();
    }

    results.close();
    writerThread.join();
}

void processSequential(const unsigned char* image, unsigned char* result,
                       int width, int height, int mode, int radius) {
    Task fullImage = {0, height};

    if (mode == 1) {
        invert(image, result, width, fullImage);
    } else {
        blur(image, result, width, height, radius, fullImage);
    }
}
