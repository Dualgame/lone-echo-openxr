// Android twin of csysuuid_win_xb1.cpp
#include "os/csysuuid.h"
#include <stdlib.h>

namespace NRadEngine {
int CSysUuid::Generate(SUuid &uuid) {
    ::arc4random_buf(&uuid, sizeof(uuid));
    uuid.data3 = (unsigned short)((uuid.data3 & 0x0fff) | 0x4000);
    uuid.data4[0] = (unsigned char)((uuid.data4[0] & 0x3f) | 0x80);
    return 0;
}
}  // namespace NRadEngine
