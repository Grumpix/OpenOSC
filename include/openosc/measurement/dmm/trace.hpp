#pragma once
#include <cstdint>
#include <cstddef>
namespace openosc::dmm {
// Foreground-only flight recorder. No allocation, no I/O, no IRQ instrumentation.
// One writer context: DataAccess poll / UART foreground / SCPI foreground.
struct Trace {
    enum Event : uint8_t { Rx=1, TxQueued, UartStart, UartStop, TxTimeout,
        Watchdog, Power, RxErrors, Rejected, TxComplete };
    struct Entry {
        uint32_t sequence, ms, a, b;
        uint8_t event, length, bytes[18];
    };
    static constexpr uint32_t Capacity=128;
    static Trace &instance() { alignas(8) static Trace value __attribute__((section(".dmm_trace"))); return value; }
    void add(Event event, uint32_t ms, uint32_t a=0, uint32_t b=0,
             const uint8_t *data=nullptr, size_t length=0) {
        Entry &e=entries_[next_%Capacity];
        e={}; e.sequence=next_; e.ms=ms; e.a=a; e.b=b; e.event=event;
        e.length=uint8_t(length>18?18:length);
        for (unsigned i=0; i<e.length; ++i) e.bytes[i]=data[i];
        ++next_;
    }
    uint32_t next() const { return next_; }
    uint32_t oldest() const { return next_>Capacity ? next_-Capacity : 0; }
    bool get(uint32_t sequence, Entry &out) const {
        if (sequence<oldest() || sequence>=next_) return false;
        out=entries_[sequence%Capacity]; return true;
    }
private:
    Entry entries_[Capacity]{};
    uint32_t next_=0;
};
}
