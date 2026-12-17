#ifndef NANO_EDR_SYSTEM_SOURCE_H
#define NANO_EDR_SYSTEM_SOURCE_H

#include <string>

#include "event_source.h"
#include "os_handle.h"

namespace nano_edr {

class OsSource : public IEventSource {
 public:
    explicit OsSource(OsHandle handle);

    void Run(IEventHandler* handler) override;
    OsHandle* os() override { return &handle_; }

 private:
    static void Trampoline(const os_event* ev, void* ctx) noexcept;

    OsHandle handle_;
};

}  // namespace nano_edr

#endif  // NANO_EDR_SYSTEM_SOURCE_H
