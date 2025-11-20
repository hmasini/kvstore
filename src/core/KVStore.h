#pragma once
#include <string>
#include <unordered_map>
#include <optional>

class FileStorage;

class KVStore {
public:
    KVStore(FileStorage& storage);

    void set(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key) const;

    void load();
    void save();

private:
    FileStorage& storage_;
    std::unordered_map<std::string, std::string> map_;
};