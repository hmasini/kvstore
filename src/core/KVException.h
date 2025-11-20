#pragma once
#include <stdexcept>

class KVException : public std::runtime_error {
public:
    explicit KVException(int code)
        : std::runtime_error("KVException: error code " + std::to_string(code)),
          code_(code) {}

    int code() const { return code_; }

private:
    int code_;
};