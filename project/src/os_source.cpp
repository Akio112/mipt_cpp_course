#include "os_source.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "event.h"
#include "os.h"

namespace nano_edr {
namespace {

Event ConvertEventFromOs(const os_event& ev) {
    EventParts parts;
    parts.ts = std::to_string(ev.ts);
    parts.type = ev.type ? ev.type : "";
    if (ev.pid != 0) {
        parts.pid = std::to_string(ev.pid);
    }
    for (std::size_t i = 0; i < ev.field_count; ++i) {
        const os_kv& kv = ev.fields[i];
        if (!kv.key) continue;
        parts.fields.push_back({kv.key, kv.value ? kv.value : ""});
    }
    return Event(std::move(parts));
}

}  // namespace

OsSource::OsSource(OsHandle handle) : handle_(std::move(handle)) {}

void OsSource::Run(IEventHandler* handler) {
    auto result = handle_.Subscribe(OsSource::Trampoline, handler);
    if (!result) {
        throw std::runtime_error(result.error().Message());
    }
    result = handle_.Start();
    if (!result) {
        throw std::runtime_error(result.error().Message());
    }
    for (;;) {
        auto outcome = handle_.Wait(100);
        if (!outcome) {
            throw std::runtime_error(outcome.error().Message());
        }
        if (*outcome == WaitOutcome::kFinished) return;
        handler->OnTick();
    }
}

void OsSource::Trampoline(const os_event* ev, void* ctx) noexcept {
    IEventHandler* handler = static_cast<IEventHandler*>(ctx);
    try {
        handler->HandleEvent(ConvertEventFromOs(*ev));
    } catch (...) {
        handler->OnBroken();
    }
}

}  // namespace nano_edr
