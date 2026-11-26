# List implementation

`src.hpp` provides `sjtu::list<T>` using a circular doubly linked list.
The embedded sentinel stores links only; each allocated element node stores
one copy of T. Iterators retain a node pointer and a sentinel pointer, allowing
constant-time rejection of default, foreign, and end iterators where invalid.
As with standard containers, iterators to erased elements must not be reused.

Insertion, erasure, push/pop, size, and element access take O(1) time.
Copying and clearing take O(n) time; storage is O(n). Copy assignment first
constructs a temporary copy, preserving the original list if copying throws.

The supplied attachment requests exceptions for invalid operations, whereas
the README's newer skeleton marks some of these operations noexcept. This
implementation follows the attachment's exception behavior. Valid operations
have the same semantics in both versions.

## Local validation

- All supplied programs (`1.cpp`, `2.cpp`, `3.cpp`) passed with GCC 13 and -O2.
- `tests/list_test.cpp` checks 20,000 deterministic randomized operations
  against std::list, forward/reverse traversal, deep copies, self assignment,
  iterator comparisons, non-default-constructible elements, object lifetimes,
  copy exception safety, and invalid iterator rejection.
- The custom test passed with AddressSanitizer and UndefinedBehaviorSanitizer.
- CMake builds the local test executable `code`; CTest runs it. The judge
  can include `src.hpp` directly in its assignment test harness.

## Judge result

Submission **879450**: **Accepted, 100/100**, using the source in commit
`2c577bba36a083f1423bdac4c51cba8f56aa10ac`. One valid submission was used.
All six correctness/leak-detection groups and four performance groups passed.
No repository changes were made while evaluation was running.

| Benchmark | sjtu::list | std::list |
| --- | ---: | ---: |
| Traversal | 185 ms | 188 ms |
| Random erase | 161 ms | 150 ms |
| Random insert | 181 ms | 195 ms |
| Mixed operations | 764 ms | 707 ms |

The live problem metadata accepts only `cpp`, so the Git request was rejected
with HTTP 400 and no submission ID. The supplied client's CLI referenced an
absent `submit_code` method; that method has been restored to submit `src.hpp`
as C++ source. HTTP error response bodies are now printed for diagnosis.
