//
// Created by Ernest on 2/7/2026.
//

#ifndef THREADSAFE_DEQUE_H
#define THREADSAFE_DEQUE_H

#include <vector>
#include <mutex>

namespace iq {
template <typename T>
class threadsafe_deque {
public:
    // Simple interator implementation - rely on std::vector for implmentation
    class iterator : public std::iterator<
                                std::forward_iterator_tag,
                                T,
                                std::ptrdiff_t,
                                T*,
                                T&> {
    public:
        using backing_iter_type = typename std::vector<T>::iterator;
        explicit iterator(backing_iter_type& data) : mCurr(&data) { }
        ~iterator() = default;
        iterator& operator++() { ++mCurr; return *this; }
        iterator operator++(int) {mCurr++; return *this; }
        bool operator==(const iterator& other) {return mCurr == other.mCurr; }
        bool operator!=(const iterator& other) {return mCurr != other.mCurr; };
        T& operator*() { return *mCurr; }

    private:
         backing_iter_type mCurr;
    };

    // Rule of 5
    threadsafe_deque() = default;
    ~threadsafe_deque() = default;
    threadsafe_deque(threadsafe_deque const&) = default;
    threadsafe_deque(threadsafe_deque&&) = default;
    threadsafe_deque& operator=(threadsafe_deque const&) = default;
    threadsafe_deque& operator=(threadsafe_deque&&) = default;

    // STL defined API
    // Accesor API
    T& operator[](size_t);
    const T& operator[](size_t) const;
    const T& front() const;
    T& front();
    const T& back() const;
    T& back();
    const T& at(size_t) const;
    T& at(size_t);

    // Iterator API
    // to implement

    // Capacity API
    bool empty() const;
    size_t size() const;
    size_t max_size() const;
    void shrink_to_fit();

    // Modifiers API
    void clear();

private:
    mutable std::mutex mMutex;
    std::vector<T> mData;
};

} // iq

#endif //THREADSAFE_DEQUE_H
