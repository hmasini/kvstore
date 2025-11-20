#pragma once
#include <string>
#include <unordered_map>

#if ENABLE_FAULT_INJECTION

class FaultInjector {
public:
    static FaultInjector& instance();

    void setFailure(const std::string& id, int errorCode, int count = -1);
    void clearFailure(const std::string& id);
    bool shouldFail(const std::string& id, int& outError);

private:
    struct FaultInfo {
        int errorCode;
        int remaining; // -1 = infinite
    };

    std::unordered_map<std::string, FaultInfo> faults_;
};

#define INJECT_FAULT(ID) \
    do { int _e; if (FaultInjector::instance().shouldFail(ID, _e)) { \
        throw KVException(_e); \
    }} while (0)

#else

// Release build stub (does nothing)
class FaultInjector {
public:
    static FaultInjector& instance() {
        static FaultInjector dummy;
        return dummy;
    }
    void setFailure(const std::string&, int, int = -1) {}
    void clearFailure(const std::string&) {}
    bool shouldFail(const std::string&, int&) { return false; }
};

#define INJECT_FAULT(ID) /* nothing */

#endif