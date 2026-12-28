#include <stdlib.h>

#include "game.h"
#include "hd.h"

ASSET_STATE assets = {.displayed_vehicle = 0xFFFFFFFF};

typedef struct
{
    uint32 size;
    PSX_RECT rect;
} TIM_BLOCK;

_Static_assert(sizeof(TIM_BLOCK) == 12, "TIM block header");

void tim_position(TIM_VIEW image, sint16 x, sint16 y, sint16 clut_x, sint16 clut_y)
{
    FUNCTION_MARKER(0x8004840C, "SCUS_942.49");
    if (image.bytes < 8 || image.data[0] != 16)
        game_fail("Invalid TIM header");
    uint32 offset = 8;
    uint32 palette = image.data[4] & 8;
    for (;;)
    {
        if (image.bytes - offset < sizeof(TIM_BLOCK))
            game_fail("Missing TIM block");
        TIM_BLOCK block;
        memcpy(&block, image.data + offset, sizeof(block));
        if (block.size < sizeof(block) || block.size > image.bytes - offset || block.size & 3)
            game_fail("Invalid TIM block length");
        block.rect.x = palette ? clut_x : x;
        block.rect.y = palette ? clut_y : y;
        memcpy(image.data + offset, &block, sizeof(block));
        if (!palette)
            break;
        offset += block.size;
        palette = 0;
    }
}

uint32 tim_upload(TIM_VIEW image)
{
    FUNCTION_MARKER(0x80048448, "SCUS_942.49");
    if (image.bytes < 8 || image.data[0] != 16 || ((uintptr)image.data & 3))
        game_fail("Invalid TIM upload");
    uint32 offset = 8;
    uint32 blocks = (image.data[4] & 8) ? 2 : 1;
    for (uint32 i = 0; i < blocks; ++i)
    {
        if (image.bytes - offset < sizeof(TIM_BLOCK))
            game_fail("Truncated TIM block");
        TIM_BLOCK block;
        memcpy(&block, image.data + offset, sizeof(block));
        if (block.rect.w <= 0 || block.rect.h <= 0 || block.size > image.bytes - offset || block.size != sizeof(block) + 2u * block.rect.w * block.rect.h || block.size & 3)
            game_fail("Invalid TIM pixel span");
        uint32 *pixels = (uint32 *)(image.data + offset + sizeof(block));
        if (LoadImagePSX(&block.rect, pixels) >= 0)
            sdk_gpu_submission_complete();
        if (i + 1 < blocks)
            DrawSync(0);
        offset += block.size;
    }
    return DrawSync(0);
}

/* original file order at 0x8007ED34 */
const ASSET_FILE asset_files[ASSET_COUNT] = {
    [ASSET_TITLE] = {"DATA/TITLE.TIM",           153620},
      {"DATA/LEGAL.TIM",           153620},
      {"DATA/TM3.VAB",             375648},
      {"DATA/TM3LIGHT.VAB",        286352},
      {"DATA/MENU/MENU.DAT",       564060},
      {"DATA/MENU/CREDIT1.TIM",    153620},
      {"DATA/MENU/CREDIT2.TIM",    153620},
      {"DATA/MENU/CREDIT3.TIM",    153620},
      {"DATA/MENU/CREDIT4.TIM",    153620},
      {"DATA/MENU/CREDIT5.TIM",    153620},
      {"DATA/MENU/CREDIT6.TIM",    153620},
      {"DATA/MENU/CREDIT7.TIM",    153620},
      {"DATA/MENU/CREDIT8.TIM",    153620},
      {"DATA/MENU/CREDIT9.TIM",    153620},
      {"DATA/MENU/CREDIT10.TIM",   153620},
      {"DATA/MENU/CREDIT11.TIM",   153620},
      {"DATA/MENU/CREDIT12.TIM",   153620},
      {"DATA/MENU/CREDIT13.TIM",   153620},
      {"DATA/MENU/CREDIT14.TIM",   153620},
      {"DATA/MENU/CREDIT15.TIM",   153620},
      {"DATA/MENU/IAUGER.TIM",     153620},
      {"DATA/MENU/IAXEL.TIM",      153620},
      {"DATA/MENU/ICLUBKID.TIM",   153620},
      {"DATA/MENU/IFIRE.TIM",      153620},
      {"DATA/MENU/IFPOWER.TIM",    153620},
    {"DATA/MENU/IGRIMM.TIM",     153620},
      {"DATA/MENU/IHAMMER.TIM",    153620},
      {"DATA/MENU/IMINION.TIM",    153620},
      {"DATA/MENU/IOUTLAW.TIM",    153620},
      {"DATA/MENU/IRDKILL.TIM",    153620},
      {"DATA/MENU/ISPECTRE.TIM",   153620},
      {"DATA/MENU/ISWEET.TIM",     153620},
      {"DATA/MENU/ITHUMPER.TIM",   153620},
      {"DATA/MENU/IWARTHOG.TIM",   153620},
      {"DATA/MENU/IFPOWER2.TIM",   153620},
      {"DATA/CARS/AUGER.CAR",      46832 },
      {"DATA/CARS/AXEL.CAR",       50044 },
      {"DATA/CARS/CLUBKID.CAR",    56444 },
      {"DATA/CARS/FIRE.CAR",       54248 },
      {"DATA/CARS/FPOWER.CAR",     56648 },
      {"DATA/CARS/GRIMM.CAR",      59428 },
      {"DATA/CARS/HAMMER.CAR",     54984 },
      {"DATA/CARS/MINION.CAR",     58248 },
      {"DATA/CARS/OUTLAW.CAR",     54856 },
      {"DATA/CARS/RDKILL.CAR",     46360 },
      {"DATA/CARS/SPECTRE.CAR",    56644 },
      {"DATA/CARS/SWEET.CAR",      59144 },
      {"DATA/CARS/THUMPER.CAR",    50120 },
      {"DATA/CARS/WARTHOG.CAR",    55632 },
      {"DATA/CARS/DARKSIDE.CAR",   45068 },
    {"DATA/CARS/PRIMEVAL.CAR",   69408 },
      {"DATA/WORLDS/HOLLYWD.IMG",  475436},
      {"DATA/WORLDS/WASH.IMG",     456236},
      {"DATA/WORLDS/HANGAR18.IMG", 434220},
      {"DATA/WORLDS/NPOLE.IMG",    435756},
      {"DATA/WORLDS/LONDON.IMG",   479276},
      {"DATA/WORLDS/TOKYO.IMG",    443948},
      {"DATA/WORLDS/EGYPT.IMG",    417836},
      {"DATA/WORLDS/BLIMP.IMG",    475436},
      {"DATA/WORLDS/MENU.IMG",     268560},
      {"DATA/WORLDS/CKSHOUSE.IMG", 348972},
      {"DATA/WORLDS/WAREHOUS.IMG", 267820},
      {"DATA/WORLDS/HOLLYWD.TER",  507432},
      {"DATA/WORLDS/WASH.TER",     421152},
      {"DATA/WORLDS/HANGAR18.TER", 440072},
      {"DATA/WORLDS/NPOLE.TER",    522844},
      {"DATA/WORLDS/LONDON.TER",   650476},
      {"DATA/WORLDS/TOKYO.TER",    529684},
      {"DATA/WORLDS/EGYPT.TER",    552268},
      {"DATA/WORLDS/BLIMP.TER",    645772},
      {"DATA/WORLDS/MENU.TER",     152476},
      {"DATA/WORLDS/CKSHOUSE.TER", 339152},
      {"DATA/WORLDS/WAREHOUS.TER", 220964},
};

uint32 assets_reset_read(void)
{
    FUNCTION_MARKER(0x80040088, "SCUS_942.49");
    assets.read_state = 0;
    return 2;
}

uint32 assets_ready(void)
{
    FUNCTION_MARKER(0x800400D8, "SCUS_942.49");
    return 1;
}

uint32 assets_read_file(uint32 index, uint8 *output, uint32 available)
{
    FUNCTION_MARKER(0x80040120, "SCUS_942.49");
    assets.read_state = -1;
    if (index < ASSET_TITLE || index >= ASSET_COUNT)
        return 0;
    const ASSET_FILE *file = &asset_files[index];
    uint32 bytes = file->bytes;
    uint32 capacity = bytes + 2048 & ~2047;
    if (!output || capacity > available || bytes > capacity)
        return 0;
    FILE *stream = xport_fopen(file->path, "rb");
    if (!stream)
        return 0;
    if (fseek(stream, 0, SEEK_END) != 0)
    {
        fclose(stream);
        return 0;
    }
    long length = ftell(stream);
    if (length < 0 || (uint32)length != bytes || fseek(stream, 0, SEEK_SET) != 0)
    {
        fclose(stream);
        return 0;
    }
    size_t received = xport_fread(output, 1, bytes, stream);
    int close_result = fclose(stream);
    if (received != bytes || close_result != 0)
        return 0;
    memset(output + bytes, 0, capacity - bytes);
    assets.read_state = 1;
    assets.polls = 0;
    return 1;
}

uint32 assets_poll_read(uint32 index, uint8 *output, uint32 available)
{
    FUNCTION_MARKER(0x800401BC, "SCUS_942.49");
    ++assets.polls;
    if (assets.read_state < 0 || assets.polls >= 481)
    {
        assets_reset_read();
        assets_read_file(index, output, available);
        return 0;
    }
    return assets.read_state == 1;
}

uint32 assets_load_file(uint32 index, uint8 *output, uint32 available, ASSET_PROGRESS progress)
{
    FUNCTION_MARKER(0x80040238, "SCUS_942.49");
    if (!assets_read_file(index, output, available))
        game_fail("Required extracted asset read failed");
    VSync(0);
    if (progress)
        progress(4096);
    return 1;
}

uint32 assets_staging_address(void)
{
    FUNCTION_MARKER(0x80049EE8, "SCUS_942.49");
    assets_align_cursor(&assets.staging_base);
    return assets.staging_base;
}

uint32 assets_finish_loading(uint32 cursor)
{
    FUNCTION_MARKER(0x80049F24, "SCUS_942.49");
    assets.heap_start = cursor;
    return assets_align_cursor(&assets.heap_start);
}

uint32 assets_load_stage(void)
{
    FUNCTION_MARKER(0x80048BAC, "SCUS_942.49");
    DRAWENV draw;
    DISPENV display;
    uint32 requests[20];
    uint32 count = 0;

    draw.dr_env.tag = 0;
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    SetDefDispEnv(&display, 0, 0, 320, 240);
    display.screen.w = 256;
    display.screen.h = 256;
    display.screen.x = (sint16)match_settings.options.screen_x;
    display.screen.y = (sint16)match_settings.options.screen_y;
    PutDispEnv(&display);
    if (PutDrawEnv(&draw))
        sdk_gpu_submission_complete();

    uint32 bank = match_settings.flow.display_mode == 2 ? ASSET_LIGHT_SOUND : ASSET_SOUND;
    if (assets.sound_bank != bank)
    {
        assets.sound_bank = bank;
        requests[count++] = bank;
    }
    sound_reset_vehicle_samples();

    uint32 selections = match_settings.participant_count;
    if (selections < 16 && match_settings.vehicle_types[selections] < 16)
        ++selections;
    if (selections > 16)
        game_fail("Invalid vehicle selection count");
    hd_release_models();
    for (uint32 slot = 0; slot < 16; ++slot)
    {
        free(assets.vehicles[slot].data);
        assets.vehicles[slot] = (VEHICLE_RESOURCE){.kind = 0xFFFFFFFF};
    }
    assets.vehicle_count = 0;
    for (uint32 item = 0; item < selections; ++item)
    {
        uint32 kind = match_settings.vehicle_types[item];
        if (kind >= 16)
            game_fail("Invalid vehicle resource");
        uint32 slot = 0;
        while (slot < assets.vehicle_count && assets.vehicles[slot].kind != kind)
        {
            ++slot;
        }
        if (slot == assets.vehicle_count)
        {
            assets.vehicles[assets.vehicle_count++].kind = kind;
            requests[count++] = ASSET_CARS + kind;
        }
    }
    assets.vehicle_count = 0;

    uint32 stage = 8;
    if (match_settings.flow.display_mode != 2)
    {
        stage = match_settings.stage;
        if (match_settings.game_type == 1)
        {
            for (uint32 item = 0; item < 3; ++item)
            {
                if (cheat_enabled(item))
                    stage = item + 8;
            }
        }
    }
    if (stage >= 11)
        game_fail("Invalid stage resource");
    requests[count++] = ASSET_IMAGES + stage;
    requests[count++] = ASSET_TERRAIN + stage;
    if (match_settings.flow.display_mode == 2)
        requests[count++] = ASSET_MENU;

    assets.total_bytes = 0;
    for (uint32 item = 0; item < count; ++item)
    {
        assets.total_bytes += asset_files[requests[item]].bytes;
    }
    assets.completed_bytes = 0;
    assets.current_bytes = 0;
    uint32 position = assets_staging_address();
    free(assets.menu.data);
    assets.menu = (MENU_RESOURCE){0};
    for (uint32 item = 0; item < count; ++item)
    {
        uint32 index = requests[item];
        uint32 bytes = asset_files[index].bytes;
        assets.completed_bytes += assets.current_bytes;
        assets.current_bytes = bytes;
        uint32 capacity = bytes + 2048 & ~2047;
        uint32 stage_images = index >= ASSET_IMAGES && index < ASSET_TERRAIN;
        uint8 *buffer = malloc(capacity);
        if (!buffer)
            game_fail("Cannot allocate stage data");
        assets_load_file(index, buffer, capacity, assets_draw_progress);
        uint32 consumed;
        if (stage_images)
        {
            consumed = assets_load_images(buffer, bytes);
            free(buffer);
        }
        else if (index == ASSET_MENU)
        {
            assets.menu.data = buffer;
            consumed = assets_load_menu(buffer, bytes);
        }
        else if (index >= ASSET_TERRAIN)
        {
            free(terrain.data);
            terrain.data = buffer;
            consumed = assets_load_terrain(position, terrain.data, bytes, stage);
        }
        else if (index >= ASSET_CARS)
            consumed = assets_load_vehicle(buffer, bytes);
        else
        {
            consumed = assets_load_sound(buffer, bytes);
            free(buffer);
        }
        position += consumed;
        assets_align_cursor(&position);
    }
    return assets_finish_loading(position);
}
