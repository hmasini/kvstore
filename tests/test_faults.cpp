#include "storage/FileStorage.h"
#include "core/KVStore.h"
#include "util/FaultInjector.h"
#include "core/KVException.h"
#include <iostream>

int main() {
    FileStorage fs("test.txt");
    KVStore store(fs);

    FaultInjector::instance().setFailure("KV_SET", 9999);

    try {
        store.set("x", "y");
    } catch (const KVException& e) {
        std::cout << "Injected failure caught: " << e.code() << "\n";
    }
}