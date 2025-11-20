# C++20 KVStore Fault Injection Project

This project is a small C++20 key-value store skeleton with a **fault injection system** for testing error handling and reliability.

It demonstrates:

* Layered architecture (KVStore, FileStorage, utilities)
* Exception handling via `KVException`
* Debug-only fault injection to simulate errors
* Unit testing using GoogleTest
* CMake build system

---

## Features

* **KVStore**: In-memory key-value storage with persistence to file.
* **FileStorage**: Simple file-based storage.
* **FaultInjector**: Allows injecting failures at specific points to test error handling.
* **Debug-only faults**: Fault injection is compiled only in Debug builds.
* **Unit tests**: GoogleTest framework for basic operations and fault-injection scenarios.

---

## Getting Started

### Requirements

* C++20 compatible compiler (GCC, Clang, MSVC)
* CMake >= 3.20
* Internet connection to fetch GoogleTest

### Build

```sh
mkdir build
cd build
cmake -S .. -DCMAKE_BUILD_TYPE=Debug -DFI_ENABLED=ON
cmake --build .
```

### Run the application

```sh
./kvstore_app
```

### Run tests

```sh
ctest --output-on-failure
```

---

## Fault Injection

* Use the `FaultInjector` to simulate failures for testing.
* Example:

```cpp
FaultInjector::instance().setFailure("KV_SET", 9999);
EXPECT_THROW(store->set("key", "value"), KVException);
```

* Only active when `ENABLE_FAULT_INJECTION` is defined (Debug builds).

---

## CMake Options

* `CMAKE_BUILD_TYPE`: `Debug` or `Release`
* `FI_ENABLED`: Enable or disable fault injection explicitly

Example:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DFI_ENABLED=ON
```

---

## License

This project is MIT licensed.
