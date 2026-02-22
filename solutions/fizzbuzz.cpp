//
// Created by Ernest on 2/7/2026.
//

#include <cstdint>
#include <iostream>

namespace iq {
constexpr size_t NUM_ITERATIONS = 10e7;

void fizzbuzz(size_t fizz, size_t buzz) {
    for (size_t i = 1; i <= NUM_ITERATIONS; i++) {
        if (i % fizz == 0) {
            std::cout << "Fizz" << std::endl;
        } else if (i % buzz == 0) {
            std::cout << "Buzz" << std::endl;
        } else if (i % (fizz + buzz) == 0) {
            std::cout << "FizzBuzz" << std::endl;
        }
    }
}
}