# C++ Vector and Unique Pointer

A Modern C++ capstone project implementing a resizable vector and an exclusive-ownership smart pointer. The project explores how these types manage memory, object lifetimes, and ownership transfers.

**Status:** In progress.

## Planned scope

- **`UniquePtr<T>`** owns a single object, deletes it when the owner goes out of scope, and supports moving, `get`, `reset`, and `release`.
- **`Vector<T>`** manages raw storage, tracks size and capacity, and supports element access, insertion at the end, reservation, copying, and moving. Growth preserves existing elements, and failed construction cleans up partially constructed elements.

## Planned verification

- Check that moving a smart pointer transfers ownership and that the object is destroyed exactly once.
- Check that vector copies are independent and that reallocation preserves element order and values.
- Use a test type that throws during construction to verify cleanup.
- Build with CMake, run tests with CTest, and check for memory errors and undefined behavior with AddressSanitizer and UndefinedBehaviorSanitizer.
