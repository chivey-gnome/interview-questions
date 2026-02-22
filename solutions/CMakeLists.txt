cmake_minimum_required(VERSION 3.21)
project(interview_questions)

set(CMAKE_CXX_STANDARD 17)

add_executable(${PROJECT_NAME} main.cpp
        solutions/fizzbuzz.cpp
        include/all_functions.h
        solutions/threadsafe_deque.cpp
        solutions/threadsafe_deque.h
        bad-code/bad_atomic_pass.cpp
        review-questions/thread_pass_review.cpp
        review-questions/graph_based_processing.cpp
)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)