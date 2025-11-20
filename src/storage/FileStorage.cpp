#include "FileStorage.h"
#include "util/FaultInjector.h"
#include "core/KVException.h"
#include <fstream>
#include <filesystem>

FileStorage::FileStorage(const std::string& path) : path_(path) {}

bool FileStorage::exists() const {
    return std::filesystem::exists(path_);
}

std::string FileStorage::load() {
    INJECT_FAULT("FILE_LOAD");

    std::ifstream in(path_);
    if (!in) throw KVException(1001);

    return std::string(std::istreambuf_iterator<char>(in), {});
}

void FileStorage::save(const std::string& data) {
    INJECT_FAULT("FILE_SAVE");

    std::ofstream out(path_);
    if (!out) throw KVException(1002);

    out << data;
}