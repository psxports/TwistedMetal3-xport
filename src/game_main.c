#include "game_draft_signatures.h"
#include <stdlib.h>
#include "game_file_catalog.h"
#include "psx_spu.h"
#include "xport_trace.h"
#include "game_disc_toc.h"
#include "game_serial_control.h"

/* Original ResetGraph byte storage, verified at 0x80057480 */
const uint32 xport_gpu_graph_type_address = 0x80080e88u;
void bind_native_bios_callback(void);

void xport_main(void)
{
    PSX_EXE executable = {"../orig/SCUS_942.49", 0x80010000u, 0x80089c90u, 0x800d8ea0u, 0x80087cecu, 0x800d8ea0u, 0x0071f158u};
    if (!xport_psx_exe_load(&executable))
    {
        executable.path = "orig/SCUS_942.49";
        if (!xport_psx_exe_load(&executable))
        {
            xport_message_error("Twisted Metal 3", "Cannot load orig/SCUS_942.49");
            xport_set_exit_code(2);
            return;
        }
    }
    serial_reset_session();
    match_reset_timing_and_rng();
    pad_reset_storage();
    settings_reset();
    frame_render = (FRAME_RENDER_STATE){0};
    object_lists = (OBJECT_LISTS){0};
    music = (MUSIC_STATE){.tracks = -1};
    assets = (ASSET_STATE){.staging_base = 0x800D8EA0, .effects_volume = 16};
    memset(&terrain, 0, sizeof(terrain));
    frame_clock = (FRAME_CLOCK){0, 0, 1};
    if (CdSetToc(disc_toc, DISC_TRACK_COUNT) != DISC_TRACK_COUNT)
    {
        xport_message_error("Twisted Metal 3", "Cannot configure the original disc TOC");
        xport_set_exit_code(2);
        return;
    }
    bind_native_bios_callback();
    /* route original voice register reads to the shared SPU owner */
    xport_memory_bind_mmio(0x1F801C00u, 0x200u, spu_mmio_read, spu_mmio_write, NULL);
    /* Fullscreen startup movies require initialized shared SPU state */
    SpuInit();
    sub_8003A070();
    heap_reset(0);
    free(terrain.data);
    terrain.data = NULL;
    for (uint32 slot = 0; slot < 16; ++slot)
    {
        free(assets.vehicles[slot].data);
        assets.vehicles[slot] = (VEHICLE_RESOURCE){.kind = 0xFFFFFFFFu};
    }
    assets.vehicle_count = 0;
    free(assets.menu.data);
    assets.menu = (MENU_RESOURCE){0};
}
