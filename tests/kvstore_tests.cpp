#include "core/KVStore.h"
#include "storage/FileStorage.h"
#include "util/FaultInjector.h"
#include "core/KVException.h"
#include <gtest/gtest.h>
#include <filesystem>

class KVStoreTest : public ::testing::Test {
protected:
    std::string filename = "test_kvstore.txt";

    void SetUp() override {
        std::filesystem::remove(filename);
        storage = std::make_unique<FileStorage>(filename);
        store = std::make_unique<KVStore>(*storage);
    }

    void TearDown() override {
        std::filesystem::remove(filename);
    }

    std::unique_ptr<FileStorage> storage;
    std::unique_ptr<KVStore> store;
};

// ------------------- Basic operations -------------------

TEST_F(KVStoreTest, SetAndGet) {
    store->set("name", "Alice");
    auto val = store->get("name");
    ASSERT_TRUE(val.has_value());
    EXPECT_EQ(*val, "Alice");
}

TEST_F(KVStoreTest, GetMissingKey) {
    auto val = store->get("missing");
    EXPECT_FALSE(val.has_value());
}

// ------------------- Save/Load -------------------

TEST_F(KVStoreTest, SaveAndLoad) {
    store->set("foo", "bar");
    store->save();

    KVStore loadedStore(*storage);
    loadedStore.load();
    auto val = loadedStore.get("foo");
    ASSERT_TRUE(val.has_value());
    EXPECT_EQ(*val, "bar");
}

// ------------------- Fault injection -------------------

TEST_F(KVStoreTest, InjectKVSetFailure) {
#if ENABLE_FAULT_INJECTION
    FaultInjector::instance().setFailure("KV_SET", 9999);
    EXPECT_THROW(store->set("x", "y"), KVException);
#endif
}

TEST_F(KVStoreTest, InjectFileSaveFailure) {
#if ENABLE_FAULT_INJECTION
    FaultInjector::instance().setFailure("FILE_SAVE", 8888);
    store->set("x", "y");
    EXPECT_THROW(store->save(), KVException);
#endif
}
