#include "batch.h"

/* canonical SCUS_942.49 0x80054720..0x800547A0; four menu packet links */
uint32 sub_80054720(uint32 frame)
{
    FUNCTION_MARKER(0x80054720, "SCUS_942.49");
    uint32 head_address = frame + 0x20BC8;
    for (uint32 index = 0; index != 4; ++index)
    {
        uint32 packet = frame + 0x20DBC + 20 * index;
        uint32 tag = r_u32(packet);
        uint32 head = r_u32(head_address);
        w_u32(packet, (tag & 0xFF000000) | (head & 0x00FFFFFF));
        head = r_u32(head_address);
        w_u32(head_address, (head & 0xFF000000) | (packet & 0x00FFFFFF));
    }
    return 0;
}
