#include "util/FaultInjector.h"

#if ENABLE_FAULT_INJECTION

FaultInjector& FaultInjector::instance() {
    static FaultInjector fi;
    return fi;
}

void FaultInjector::setFailure(const std::string& id, int errorCode, int count) {
    faults_[id] = FaultInfo{errorCode, count};
}

void FaultInjector::clearFailure(const std::string& id) {
    faults_.erase(id);
}

bool FaultInjector::shouldFail(const std::string& id, int& outError) {
    auto it = faults_.find(id);
    if (it == faults_.end()) return false;

    auto& info = it->second;
    outError = info.errorCode;

    if (info.remaining == -1) return true;
    if (info.remaining > 0) {
        info.remaining--;
        return true;
    }
    return false;
}

#endif
