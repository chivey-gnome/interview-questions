//
// Created by Ernest on 2/8/2026.
//

#include "all_functions.h"
#include <atomic>
#include <thread>

namespace iq {
struct data_share {
    std::atomic_uint64_t mData;
};
constexpr size_t NUM_ITERATIONS = 10e7;

void process_data(data_share& data) {
    do {
        auto val = data.mData.load(std::memory_order_relaxed);
        data.mData.store(val + 1, std::memory_order_seq_cst);
    } while (data.mData.load(std::memory_order_relaxed) < NUM_ITERATIONS);
}

void run_atomic_pass_data() {
    data_share data {0};

    std::thread t1([&data]() {
        process_data(data);
    });
    std::thread t2([&data]() {
        process_data(data);
    });
    t1.join();
    t2.join();
}
}
