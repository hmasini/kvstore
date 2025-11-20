#include "storage/FileStorage.h"
#include "core/KVStore.h"
#include "core/KVException.h"
#include "util/FaultInjector.h"
#include <iostream>

int main() {
    FileStorage fs("data.txt");
    KVStore store(fs);

    FaultInjector::instance().setFailure("KV_SET", 0xDEADBEEF);

    try {
        store.load();
        store.set("name", "Henrique");
        store.save();

        std::cout << "name = " << *store.get("name") << "\n";

        store.set("name", "This will throw");

    } catch (const KVException& e){
        std::cerr << "Error: " << e.what() << " (code " << e.code() << ")\n";
    }
}