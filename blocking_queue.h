#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class BlockingQueue {
private:
    std::queue<T> tasks;
    std::mutex mtx;
    std::condition_variable cv;
    bool closed = false;

public:
    void push(T task) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (closed) return;
            tasks.push(task);
        }
        cv.notify_one();
    }

    bool pop(T& task) {
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock, [this] {
            return !tasks.empty() || closed;
        });

        if (tasks.empty())
            return false;

        task = tasks.front();
        tasks.pop();

        return true;
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            closed = true;
        }
        cv.notify_all();
    }
};