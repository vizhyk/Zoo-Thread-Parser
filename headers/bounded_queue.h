//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef BOUNDED_QUEUE_H
#define BOUNDED_QUEUE_H

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <queue>
#include <utility>

template <typename T>
class BoundedQueue
{

public:
    explicit BoundedQueue(std::size_t capacity) : capacity_(capacity)
    {
    }

    BoundedQueue(const BoundedQueue&) = delete;
    BoundedQueue& operator=(const BoundedQueue&) = delete;

    bool push(T value)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock,[this]{return queue_.size() < capacity_ || closed_;});
        if (closed_)
        {
            return false;
        }
        queue_.push(std::move(value));
        lock.unlock();
        not_empty_.notify_one();
        return true;
    }

    bool pop(T& value)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock,[this]{return !queue_.empty() || closed_;});
        if (queue_.empty())
        {
            return false;
        }
        value = std::move(queue_.front());
        queue_.pop();
        lock.unlock();
        not_full_.notify_one();
        return true;
    }

    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }
        not_empty_.notify_all();
        not_full_.notify_all();
    }

private:
    std::queue<T> queue_;
    const std::size_t capacity_;
    bool closed_ = false;
    std::mutex mutex_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;

};

#endif //BOUNDED_QUEUE_H
