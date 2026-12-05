#include "openosc/measurement/dmm/trace.hpp"
#include <cassert>
int main() {
    using T=openosc::dmm::Trace;
    auto &t=T::instance();
    T::Entry e{};
    assert(t.next()==0 && t.oldest()==0 && !t.get(0,e));
    const uint8_t bytes[]={0xff,0x04};
    t.add(T::TxQueued,42,3,7,bytes,2);
    assert(t.get(0,e) && e.sequence==0 && e.ms==42 && e.a==3 && e.b==7 && e.event==T::TxQueued && e.length==2 && e.bytes[0]==0xff && e.bytes[1]==4);
    for (unsigned i=1;i<=T::Capacity;++i) t.add(T::Rx,i);
    assert(t.next()==T::Capacity+1 && t.oldest()==1 && !t.get(0,e) && t.get(T::Capacity,e) && e.ms==T::Capacity && e.length==0);
    assert(!t.get(T::Capacity+1,e));
}
