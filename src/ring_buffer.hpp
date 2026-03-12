#ifndef RING_BUFFER_HPP
#define RING_BUFFER_HPP

#include <cstddef>

template <typename T, std::size_t Capacity>
class RingBuffer {
public:
    RingBuffer() : head_(0), tail_(0), size_(0) {}

    bool push(const T& item) {
        if (size_ == Capacity) {
            return false;
        }

        data_[tail_] = item;
        tail_ = (tail_ + 1) % Capacity;
        ++size_;
        return true;
    }

    bool pop(T& out) {
        if (size_ == 0) {
            return false;
        }

        out = data_[head_];
        head_ = (head_ + 1) % Capacity;
        --size_;
        return true;
    }

    std::size_t size() const {
        return size_;
    }

    constexpr std::size_t capacity() const {
        return Capacity;
    }

private:
    T data_[Capacity];
    std::size_t head_;
    std::size_t tail_;
    std::size_t size_;
};

#endif