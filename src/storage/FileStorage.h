#pragma once
#include <string>

class FileStorage {
public:
    explicit FileStorage(const std::string& path);
    bool exists() const;
    std::string load();    // May throw
    void save(const std::string& data);

private:
    std::string path_;
};