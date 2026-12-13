#include "os_error.h"

#include <utility>

namespace nano_edr {

OsErrorKind OsErrorKindOf(os_status code) {
    switch (code) {
        case OS_NO_SUCH_PROCESS: return OsErrorKind::kNoSuchProcess;
        case OS_NO_SUCH_FILE: return OsErrorKind::kNoSuchFile;
        case OS_PID_REUSED: return OsErrorKind::kPidReused;
        case OS_ACCESS_DENIED: return OsErrorKind::kAccessDenied;
        case OS_BUSY: return OsErrorKind::kBusy;
        case OS_INVALID_ARG: return OsErrorKind::kInvalidArg;
        case OS_NOT_STARTED:
        case OS_STOPPED:
        case OS_ALREADY_STARTED: return OsErrorKind::kBadCall;
        case OS_CONFIG_ERROR: return OsErrorKind::kConfigError;
        case OS_IO_ERROR:
        case OS_BUFFER_TOO_SMALL: return OsErrorKind::kIoError;
        case OS_UNSUPPORTED: return OsErrorKind::kUnsupported;
        default: return OsErrorKind::kUnknown;
    }
}

OsError MakeOsError(os_status code, std::string context) {
    return {OsErrorKindOf(code), os_status_str(code), std::move(context)};
}

std::string OsError::Message() const {
    return context.empty() ? std::string(text) : context + ": " + text;
}

const char* OutcomeText(const std::expected<void, OsError>& result) {
    return result ? "OS_OK" : result.error().text;
}
}  // namespace nano_edr
