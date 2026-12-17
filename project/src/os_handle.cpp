#include "os_handle.h"

#include <utility>

namespace nano_edr {

std::expected<OsHandle, OsError> OsHandle::Open(const std::string& path) {
    os_handle* ptr = nullptr;
    const auto code = os_init(path.c_str(), &ptr);
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_init(" + path + ")"));
    return OsHandle(ptr);
}

OsHandle::~OsHandle() {
    os_free(handle_);
}

OsHandle::OsHandle(OsHandle&& other) noexcept
    : handle_(std::exchange(other.handle_, nullptr)) {}

OsHandle& OsHandle::operator=(OsHandle&& other) noexcept {
    if (this != &other) {
        os_free(handle_);
        handle_ = std::exchange(other.handle_, nullptr);
    }
    return *this;
}

std::expected<void, OsError> OsHandle::Subscribe(os_event_cb cb, void* ctx) {
    const auto code = os_event_subscribe(handle_, cb, ctx);
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_event_subscribe"));
    return {};
}

std::expected<void, OsError> OsHandle::Start() {
    const auto code = os_start(handle_);
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_start"));
    return {};
}

std::expected<WaitOutcome, OsError> OsHandle::Wait(uint32_t ms) {
    const auto code = os_wait(handle_, ms);
    if (code == OS_TIMEOUT) return WaitOutcome::kTimeout;
    if (code == OS_OK || code == OS_STOPPED) return WaitOutcome::kFinished;
    return std::unexpected(MakeOsError(code, "os_wait"));
}

std::expected<void, OsError> OsHandle::Kill(uint32_t pid, uint64_t start) {
    const auto code = os_process_kill(handle_, pid, start);
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_process_kill(" + std::to_string(pid) + ")"));
    return {};
}

std::expected<void, OsError> OsHandle::MoveFile(const std::string& from, const std::string& to) {
    const auto code = os_file_move(handle_, from.c_str(), to.c_str());
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_file_move(" + from + ", " + to + ")"));
    return {};
}

std::expected<void, OsError> OsHandle::DeleteFile(const std::string& path) {
    const auto code = os_file_delete(handle_, path.c_str());
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_file_delete(" + path + ")"));
    return {};
}

std::expected<ProcessInfo, OsError> OsHandle::QueryProcess(uint32_t pid) {
    os_process_info info{};
    const auto code = os_process_get_info(handle_, pid, &info);
    if (code != OS_OK) return std::unexpected(MakeOsError(code, "os_process_get_info(" + std::to_string(pid) + ")"));
    return ProcessInfo{info.pid, info.ppid, info.image, info.cmdline, info.user, info.start_time};
}

void OsHandle::Stop() {
    os_stop(handle_);
}
}  // namespace nano_edr
