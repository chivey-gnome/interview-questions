# Interview Question Pool

## TODO
1. [ ] Provide code for Q3 in advance design section
2. [ ] Implement PR review questions

## Low water-mark questions

Q1. Please implement a FizzBuzz solution with the following requirements:
1. Fizz must be printed every 12 iterations
2. Buzz must be printed every 7 iterations
3. FizzBuzz must be printed only when the two iteration timings coincide
4. Each print must include a newline
5. Must work on 10e7 iterations minimum
6. C++ 17, compilable on CLANG 18, given a linux environment

Q2: Implement a performant, thread-safe deque. The following requirements must be met:
1. std::deque may not be used as the backbone, however, other STL containers may.
2. Calling code must not spuriously wait on the functions implemented.
3. C++ 17, compilable on CLANG 18, given a linux environment
4. Full STL API not necessary, however at a minimum the following API shall be implemented:
   - pop_front
   - push_back
   - begin, end
   - empty
   - size

Q3: Implement an MRU cache, which is thread-safe. The following requirements must be met:
1. Any STL container(s) may be used.
2. Calling code must not spuriously wait on the functions implemented.
3. C++ 17, compilable on CLANG 18, given a linux environment

Q4: Using std::atomics, implement a Software defined spin lock/mutex
1. No STL mutexes may be used
2. C++ 17, compilable on CLANG 18, given a linux environment

## C++ domain knowledge

Q1: Implement a class hierarchy that requires virtual inheritance and explain what problem is solved by it. Requirements are:
1. C++ 17, compilable on CLANG 18, given a linux environment

Q2: See `../bad-code/bad_atomic_pass.cpp` In this code, we see an atomic variable being used to pass data between threads.  Both threads load with relaxed and store with sequential.  Are there issues with this ordering?  If so, implement a fix to it.

Q3: Templated classes and functions are essential to modern C++ programming and meta-programming.  Please explain the cost, if any, of using these tools, in terms of development time, compilation, runtime and on disk artifacts.

Q4: Singletons are a widely used, yet widely disparaged Design pattern, especially in C++ programs.  Implement a singleton and explain the use and drawbacks.

Q5. Stateless functions are often a good alternative over needless abstraction, in certain cases.  Please explain and implement both the needless abstraction and a stateless global function that meet the same requirements:
1. C++ 17, compilable on CLANG 18, given a linux environment
2. A simple addition of two 8 bit integers that handles overflow by not rolling over.

Q6: Explain how functions defined in the header incorrectly might cause problems when compiling translation units that include them.  Explain in what cases this can happen and how to avoid these cases.

Q7. Passing by const ref is seen as the de facto for most arguments.  List 3 cases where it is not appropriate to pass by const ref.  Additionally, is it possible to pass smart pointer types by reference, and if so, when would it be appropriate to do so? 

Q8: The C++ ABI is considered to be unstable.  Given this, answer the following questions:
1. Why is it considered unstable?
2. How is it possible to integrate C++ code with non-C++ code, if the ABI is unstable?
3. What are some common pitfalls with working around the C++ ABI?

Q9: std::string_view and std::string can represent the same data, but are fundamentally different.  In what ways are they different?

Q10: std::variant, std::any and other similar C++17 constructs accept many to all types, yet retain type safety.  How?

Q11: Discuss why or why not to throw in a constructor.  Additionally, discuss why noexcept can sometimes be misleading.

Q12: RAII is a foundational concept to the C++ Programming language.  Are mutexes RAII objects?  If not, how do we limit locking lifetimes?

## Advanced Design Questions (Implementation is likely to be partial, will grade on following design)

Q1. Design and implement, off the written design, a self-balancing tree.  Please meet the following requirements:
1. Even numbers end up on the left and odd numbers end up on the right
2. Value order (operator<) is respected by the tree.
3. C++ 17, compilable on CLANG 18, given a linux environment
4. Any STL containers may be used for the base of the data structure, but the bespoke logic of the tree must be implemented by you.
5. Upperbound of search must remain O(log n)
6. Size cannot be any more than linear size

Q2: Given the following requirements:
1. System will read bytes off of an I/O port
2. System will parse bytes for a message header of 0xFF001234
3. Message length is the next byte in the stream, and System will pass the data bytes to a higher layer
4. System must be responsive and not drop bytes due to busy with parsing (bytes dropped outside of System purview are not to be considered)
5. System will take any bytes handed from a higher layer, wrap them in the same envelope and send across I/O port
6. Design and begin implementation of the system based on design.  The following is also true:
7. I/O port specifics may be implemented as reading and writing to std::cout
8. Thread safety must be maintained, and each step must not wait on the next step to complete.
9. C++ 17, compilable on CLANG 18, given a linux environment
10. “Higher layer” may be some simple layer that pretty prints bytes or some other trivial implementation.

Q3: Given a System has 2 existing services that consume and produce data, implement a service that will transform the data, so that new requirements can be met.  The 2 services cannot be changed, since these are longstanding services that meet other requirements.
The requirements are as follows:
1. Service one has a simple observer interface, over which it sends events.  The Event carries 3 things, a flag, a string and an enum representing the operation on the string.
2. Service 2 used to implement an observer on Service one and processed every single operation, this new service must do mapping of events so that Service 2 does not do every operation. 
3. There are 4 operations, SEND: sends data to the target id’d by the string, with the flag indicating delay, REMOVE: remove the target id’d by the string, with the flag indicating re-add, PING: send a heartbeat message to the target id’d by the string, flag is meaningless, ADD: add a target by name of string, flag indicates whether or not to replace the target. 
4. New requirements have added meaning to flag in PING, the flag is whether an error should be propagated on failure. 
5. The New Service should take in from std::cout a target string id and ensure that the flag is set to high for these targets. 
6. C++ 17, compilable on CLANG 18, given a linux environment 
7. Design and begin the implementation following the design of this system.

Q4: Please implement a system that utilizes the pImpl paradigm.  The interface shall:
1. Be an accumulator mathematics interface
2. Provide addition, subtraction, multiplication and division
3. Provide a getter for the value, which shall be a double
4. Three different implementations are expected, based on cdef switching:
5. Single Thread (No thread safety) - 0
6. Multi Reader, Multi Writer (thread safe) - 1
7. Producer, consumer (thread safe) - 2
