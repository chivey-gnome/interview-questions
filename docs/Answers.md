# Interview Answer Pool

## Low water-mark questions

### A1

See `../solutions/fizzbuzz.cpp`

#### Rubric

| condition                      | point value |
|--------------------------------|-------------|
| compiles                       | 1           |
| 1 for loop                     | 1           |
| use % operator                 | 1           |
| use only 3 cases               | 1           |
| newline between every printout | 1           |

### A2

See `../solutions/threadsafe_deque.h`, `../solutions/threadsafe_deque.cpp`

#### Rubric

| condition                                  | point value |
|--------------------------------------------|-------------|
| compiles                                   | 1           |
| meets API requirements                     | 2           |
| use a blocking mutex                       | 1           |
| use a non-blocking thread safety mechanism | 2           |
| does not use std::deque                    | 1           |

### A3

| condition                                  | point value |
|--------------------------------------------|-------------|
| compiles                                   | 1           |
| meets API requirements                     | 2           |
| use a blocking mutex                       | 1           |
| use a non-blocking thread safety mechanism | 2           |

### A4

| condition                                         | point value |
|---------------------------------------------------|-------------|
| compiles                                          | 1           |
| no STL mutex used                                 | 2           |
| atomic loop                                       | 1           |
| atomic Compare-and-Exchange or condition variable | 2           |

## C++ domain knowledge

For this section's rubric, it is a count up of each table's rows.  That is to say, if an answer discusses a topic 
mentioned in the table, then the answer scores that point. A complete answer will mention every entry in the table.

### A1

| information                                       | point value |
|---------------------------------------------------|-------------|
| implement a compilable example of diamond problem | 1           |
| explains syntax for virtual inheritance           | 1           |
| explains why the diamond problem exists           | 2           |

### A2

| information                                                | point value |
|------------------------------------------------------------|-------------|
| Identify the issues with mixing cst_seq ordering           | 1           |
| Identify the race condition between read and write in loop | 1           |
| Identify correct ordering                                  | 2           |
| Explain                                                    | 2           |

### A3

| information                                                                         | point value |
|-------------------------------------------------------------------------------------|-------------|
| Each type instantiation of a template type requires its own distinct type in the TU | 1           |
| Difficulty in reasoning around fully generic types                                  | 1           |
| Can cause drastic library and binary size increases if not carefully managed        | 1           |

Templated types required their own separated type compiled into a Translation Unit - For example `TemplateClass<A>` and `TemplateClass<B>` have two separate types that are compiled.  This can cause a size explosion is not properly managed, in non-trivially sized programs.  Additionally, Generics of any type require extra verification, as it is difficult to reason around a truly generic type, without careful planning and implementation.

### A4

| information                | point value |
|----------------------------|-------------|
| Introduce global state     | 1           |
| blurs ownership boundaries | 1           |
| encourages tight coupling  | 1           |
| enables suboptimal designs | 1           |
| static destruction fiasco  | 1           |

Singletons introduce a global state to a program, and as such cause the invalidation of ownership boundaries and enable less than optimal design patterns due to the ease of implementation.  This is especially problematic when library boundaries are involved.   Additionally, in C++ static destruction and initialization order are not guaranteed.

### A5

| information                                 | point value |
|---------------------------------------------|-------------|
| stateless use                               | 1           |
| provide case from code                      | 1           |
| explain when free functions are better      | 1           |
| provide code of a stateful implementation   | 1           |
| provide code of a stateless implementation  | 1           | 

Stateless, or free, functions are used when there is a “one-shot” task to be done, in this case simple addition that does not rely on previous state.  This has wide applications and most of the time, static functions are better off as free functions.

### A6

| information                            | point value |
|----------------------------------------|-------------|
| ODR violation                          | 1           |
| real impact on binary and library size | 1           | 

Functions with bodies in the header will violate ODR, without careful management.  Additionally, these functions are built as copies into each Translation Unit that include them, which can cause an exponential increase in compilation effort as each TU needs to recompile every one.

### A7

| information                                | point value |
|--------------------------------------------|-------------|
| type size smaller or equal to pointer size | 1           |
| need a copy for some reason                | 1           |
| copy elision                               | 1           |
| refcount optimization on smart pointers    | 1           |
| non-ownership use cases                    | 1           |

passing by copy is acceptable when 1. The address size of the type is lequal to the size of the type. 2. You need to process on the type without side effects, but also wish to discard the value at function end 3. In cases where the copy elision can be leveraged.  Smart pointers can be passed by reference, and it is appropriate to do so when we don’t need to increase ref counts, for instance a short lived task that does not live beyond the pointer’s lifetime.

### A8

| information                                    | point value |
|------------------------------------------------|-------------|
| Non-standard ABI                               | 1           |
| compilers implement different ABIs per version | 1           |
| C functions allow stable ABI interactions      | 1           |
| extern "C" mention                             | 1           |
| C++ types can't be passed through C functions  | 1           |
| Careful management of pointers required        | 1           |
| Strong API contracts required for ABI          | 1           |

The C++ ABI is considered unstable due to the non-standardization of the ABI, and the many valid implementations of the ABI, even between different versions of the same compiler, present the ABI as unstable.
With C functions.  C has a stable ABI and C++ compilers allow for C style linkage through the extern “C” keyword.
Using the C-ABI presents issues, as passing non-C types across this ABI is fundamentally unstable. Additionally, care management of pointers is required, and strong contracts between library and user needs to be established.

### A9

| information                                          | point value |
|------------------------------------------------------|-------------|
| string_view is non-owning                            | 1           |
| string_view isn't necessarily ascii data             | 1           |
| no '\0' requirement in string_view                   | 1           |
| string_view statically sized                         | 1           |
| string_view is a light wrapper around unsigned char* | 1           |

std::string_view is a non-owning view on a range of chars.  This is not necessarily a string type, yet can be used for non-owning viewing of the data stored in a std::string.  Because a std::string_view is not a string, it is also not guaranteed to have a nul-char indicating end.  Additionally, this is a statically sized c-like array, meaning it has a pointer and a length.

### A10

| information                                                    | point value |
|----------------------------------------------------------------|-------------|
| Valid types are known at compile time                          | 1           |
| Valid types are part of declaration                            | 1           |
| Types passed to instantiations are checked against declaration | 1           |
| Compilation errors on mismatch                                 | 1           |

Valid types for these types are known at compile time.  This is due to the template instantiation of the these types that gets validated as a compilation rule.  If for instance, an unknown type outside of the declaration is put in these type, this causes compilation errors.

### A11

| information                                                                           | point value |
|---------------------------------------------------------------------------------------|-------------|
| throwing in constructor is valid                                                      | 1           |
| Destruction of partially constructed types only destructs fully constructed sub parts | 1           |
| invalidates RAII, can cause memory leaks on raw memory allocation                     | 1           |
| noexcept does not designate no exceptions                                             | 1           |
| noexcept designates expectation of no thrown exceptions                               | 1           |
| causes std::abort on throw                                                            | 1           |

Exceptions in constructors can be used, however, they should be used sparingly, since handling the destruction of a partially constructed type takes careful management. Destructors are only called on the successfully constructed sub-parts, so if memory is allocated and then an exception occurs, the memory is leaked.  Hence, exceptions in constructors should only be used in cases where a system resource or similar required by the object is in an error state.  Noexcept is misleading as it indicates that the function is expected to not have exceptions.  Any exception thrown in the function causes an abort (typically std::abort)

### A12

| information                         | point value |
|-------------------------------------|-------------|
| Mutexes are not RAII                | 1           |
| std::scoped lock or similar is RAII | 1           |
| explanation for RAII                | 1           |

Mutexes are not inherently RAII types.  Things think std::scoped_lock and std::shared_lock provide RAII semantics for the mutex, providing automatic unlock on scope exit.

## Advanced Design Questions

### A1

| information                                 | point value |
|---------------------------------------------|-------------|
| Asks for clarification on overall ordering  | 1           |
| Designs ordering according to specification | 1           |
| Tree is self balancing                      | 1           |
| Design can be implemented directly          | 5           |

### A2

| information                                                | point value |
|------------------------------------------------------------|-------------|
| Designs multithreaded correctly                            | 2           |
| Designs separate classes to contain different capabilities | 1           |
| Parsing is in spec according to design                     | 1           |
| Design can be implemented directly                         | 5           |

### A3

| information                           | point value |
|---------------------------------------|-------------|
| Designs service to register correctly | 1           |
| Designs all 4 operations              | 1           |
| Designs service to be threadsafe      | 1           |
| Design can be implemented directly    | 5           |

### A4

| information                             | point value |
|-----------------------------------------|-------------|
| Designs all 3 implementations correctly | 3           |
| Design correct cdef switch              | 1           |
| Designs pImpl interface correctly       | 1           |
| Design can be implemented directly      | 5           |

## PR style Questions

### A1

| information                                                                                                                | point value |
|----------------------------------------------------------------------------------------------------------------------------|-------------|
| unsigned char* needs to be replaced with some other construct                                                              | 1           |
| IListener API is incomplete                                                                                                | 1           |
| Router relies on a singular lock for potentially unrelated data                                                            | 2           |
| Propose some other design for the router (eliminate router/rely on direct observation, more granular locks, rw locks, etc) | 2           |
| Router holding raw ptr is bad                                                                                              | 1           |
| Design forces IO to determine events, another class should do some routing level parsing                                   | 1           |
| Single event type for both routing and application is a bad design, IO should be focused on IO                             | 2           |
| IO loop will never exit                                                                                                    | 1           |
| IO is clearly intended to be a threaded object, yet the abstract class does not enforce this                               | 2           |
| IO maintains a vector of unsigned char*, should maintain some statically allocated buffer and size instead                 | 2           |
| Explains these points in a clear and professional manner                                                                   | 10          |

### A2

| information                                                                | point value |
|----------------------------------------------------------------------------|-------------|
| Graph does not detect cycles                                               | 1           |
| Graph is unclear in operator ordering                                      | 1           |
| Graph is not threadsafe                                                    | 1           |
| Graph calculation is not threadsafe                                        | 1           |
| Overuse of shared pointers in build                                        | 1           |
| HasBeenCalculated happens after calculation - task execution state unclear | 1           |
| Graph orphaned leaves are not detected                                     | 1           |
| Internal data structure is too rigid, an not performant                    | 1           |
| Graph run holds the sole responsibility of parallelization, bad API        | 2           |
| Explains these points in a clear and professional manner                   | 10          |