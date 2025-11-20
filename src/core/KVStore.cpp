#include "KVStore.h"
#include "storage/FileStorage.h"
#include "util/FaultInjector.h"
#include "core/KVException.h"
#include <sstream>

KVStore::KVStore(FileStorage& fs) : storage_(fs) {}

void KVStore::set(const std::string& key, const std::string& value) {
    INJECT_FAULT("KV_SET");
    map_[key] = value;
}

std::optional<std::string> KVStore::get(const std::string& key) const {
    INJECT_FAULT("KV_GET");
    if (auto it = map_.find(key); it != map_.end()) return it->second;
    return std::nullopt;
}

void KVStore::load() {
    INJECT_FAULT("KV_LOAD");

    if (!storage_.exists()) return;

    std::istringstream ss(storage_.load());
    std::string line;

    while (std::getline(ss, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) throw KVException(2001);
        map_[line.substr(0, pos)] = line.substr(pos + 1);
    }
}

void KVStore::save() {
    INJECT_FAULT("KV_SAVE");

    std::ostringstream ss;
    for (auto& [k, v] : map_) ss << k << "=" << v << "\n";

    storage_.save(ss.str());
}