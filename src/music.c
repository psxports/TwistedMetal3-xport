#include "game.h"
#include "psx_spu.h"

uint32 disc_retry_command(uint32 command);

uint32 disc_initialize(void)
{
    FUNCTION_MARKER(0x80040028, "SCUS_942.49");
    uint32 frame;
    CdInit();
    for (frame = 0; frame < 4; ++frame)
    {
        VSync(0);
    }
    CdSync(0, NULL);
    for (frame = 0; frame < 4; ++frame)
    {
        VSync(0);
    }
    return 0;
}

void music_set_volume(uint32 level)
{
    FUNCTION_MARKER(0x800408A4, "SCUS_942.49");
    sint16 volume = (sint32)((level << 14) - level) / 16;
    SpuCommonAttr attr = {0};
    attr.mask = SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR;
    attr.cd.volume.left = volume;
    attr.cd.volume.right = volume;
    SpuSetCommonAttr(&attr);
}

uint32 disc_retry_command(uint32 command)
{
    FUNCTION_MARKER(0x80043858, "SCUS_942.49");
    for (;;)
    {
        uint32 result = CdControl((uint8)command, NULL, NULL);
        if (result)
            return result;
        CdInit();
        CdSync(0, NULL);
        VSync(30);
    }
}

uint32 disc_play(void)
{
    FUNCTION_MARKER(0x800438B4, "SCUS_942.49");
    return disc_retry_command(3);
}

uint32 disc_pause(void)
{
    FUNCTION_MARKER(0x800438D4, "SCUS_942.49");
    return disc_retry_command(9);
}

MUSIC_STATE music = {.tracks = -1};

sint32 music_read_toc(void)
{
    FUNCTION_MARKER(0x80043584, "SCUS_942.49");
    sint32 tracks = music.tracks;
    if (tracks < 0)
    {
        CdControl(8, NULL, NULL);
        CdReadyCallback(NULL);
        for (;;)
        {
            tracks = CdGetToc(music.toc);
            music.tracks = tracks;
            if (tracks >= 0)
                break;
            CdInit();
            VSync(30);
        }
    }
    return tracks;
}

uint32 music_track_count(void)
{
    FUNCTION_MARKER(0x800435F0, "SCUS_942.49");
    return (uint32)music.tracks - 1;
}

static void music_intro_volume(uint32 use_setting)
{
    FUNCTION_MARKER(0x8003A014, "SCUS_942.49");
    music_set_volume((use_setting ? match_settings.options.music_volume : 16));
}

static void music_stage_volume(uint32 index)
{
    FUNCTION_MARKER(0x8003A048, "SCUS_942.49");
    music_set_volume(match_settings.options.music_volume);
}

static uint32 music_start_track(uint32 sector)
{
    FUNCTION_MARKER(0x800438F4, "SCUS_942.49");
    /* use the selected playlist identity instead of its CD seek preroll */
    uint32 selected = music.selected;
    uint32 count = music.count;
    sint32 track;
    if (!count || selected >= count)
        return 0xFFFFFFFF;
    track = music.entries[selected].track;
    if (track < 2 || track > 37)
        return 0xFFFFFFFF;
    music.demute_pending = 0;
    if (!CdPlay(selected + 1 >= count, &track, 0))
    {
        CdControl(CdlDemute, NULL, NULL);
        return 0xFFFFFFFF;
    }
    music.current_sector = sector;
    CdControl(CdlDemute, NULL, NULL);
    return 0;
}

static void music_handle_event(uint32 event, const uint8 *report)
{
    FUNCTION_MARKER(0x80043974, "SCUS_942.49");
    uint8 code = event;
    void (*callback)(uint32);
    uint32 index;
    uint32 track;
    /* events 1 and 4 require a readable report through byte 4 */
    if (code != 1 && code != 4)
    {
        callback = music.apply_volume;
        if (callback)
            callback(music.selected);
        /* avoid retrying inside a callback */
        music_start_track(music.start_sector);
        return;
    }
    /* native WAV completion has no position report */
    if (code == CdlDataEnd && !report)
        goto track_finished;
    if (music.demute_pending)
    {
        CdControl(CdlDemute, NULL, NULL);
        music.demute_pending = 0;
    }
    if (report[4] & 128)
    {
        track = music.entries[music.selected].track;
    }
    else
    {
        CdlLOC position;
        position.minute = report[3];
        position.second = report[4];
        position.sector = 0;
        track = 10 * ((uint32)report[1] >> 4) + (report[1] & 15);
        music.current_sector = CdPosToInt(&position);
    }
    uint32 expected = music.entries[music.selected].track;
    if (track == expected || track == expected - 1)
    {
        if (((sint32)music.end_sector) >= (sint32)music.current_sector)
        {
            if ((sint32)music.current_sector >= ((sint32)music.start_sector))
                return;
        }
    }
track_finished:
    index = music.selected;
    uint32 count = music.count;
    ++index;
    music.selected = index;
    if ((sint32)index >= (sint32)count)
        music.selected = count - 1;
    index = music.selected;
    sint32 start = CdPosToInt(&music.entries[index].start);
    index = music.selected;
    music.start_sector = start;
    sint32 end = CdPosToInt(&music.entries[index].end);
    start = music.start_sector;
    callback = music.apply_volume;
    music.end_sector = end;
    music.current_sector = start;
    if (callback)
        callback(music.selected);
    music_start_track(music.start_sector);
}

static void music_ready(uint8 event, uint8 *report)
{
    if (event == CdlDataEnd)
        music_handle_event(event, NULL);
}

static uint32 music_start_range(uint32 start_sector, uint32 end_sector)
{
    FUNCTION_MARKER(0x80043B74, "SCUS_942.49");
    /* playback omits seeking and position reports but retains track completion */
    music.end_sector = end_sector;
    music.start_sector = start_sector;
    music.current_sector = start_sector;
    CdControl(CdlMute, NULL, NULL);
    VSync(4);
    CdReadyCallback(NULL);
    CdReadyCallback(music_ready);
    return music_start_track(music.start_sector);
}

uint32 music_play(uint32 count, MUSIC_MODE mode, const uint32 *themes)
{
    FUNCTION_MARKER(0x800435FC, "SCUS_942.49");
    void (*callback)(uint32);
    uint32 result;
    uint32 index = 0;
    music.apply_volume = mode == MUSIC_WITH_INTRO ? music_intro_volume : music_stage_volume;
    CdControl(8, NULL, NULL);
    CdReadyCallback(NULL);
    result = (uint32)music.tracks - 1;
    if ((sint32)result <= 0)
        return result;
    XASSERT(count == 1 || count == 2);
    music.count = count;
    music.selected = 0;
    if ((sint32)count > 0)
    {
        do
        {
            MUSIC_ENTRY *entry = &music.entries[index];
            uint32 theme = themes[index];
            uint32 track = theme + 2;
            uint32 following = theme + 3;
            sint32 divisor = (uint32)music.tracks + 1;
            uint32 start_index = divisor ? (sint64)(sint32)track % divisor : track;
            divisor = (uint32)music.tracks + 1;
            uint32 end_index = divisor ? (sint64)(sint32)following % divisor : following;
            XASSERT(start_index < 100 && end_index < 100);
            entry->track = track;
            entry->start = music.toc[start_index];
            entry->end = music.toc[end_index];
            sint32 seconds = 10 * ((uint32)entry->start.second >> 4) + (entry->start.second & 15) - 1;
            if (seconds == -1)
            {
                sint32 minutes = 10 * ((uint32)entry->start.minute >> 4) + (entry->start.minute & 15) - 1;
                entry->start.minute = (uint8)(minutes / 10 * 16 + minutes % 10);
                seconds = 59;
            }
            ++index;
            entry->start.second = (uint8)(seconds / 10 * 16 + seconds % 10);
            count = music.count;
        } while ((sint32)index < (sint32)count);
    }
    callback = music.apply_volume;
    if (callback)
        callback(music.selected);
    index = music.selected;
    sint32 start = CdPosToInt(&music.entries[index].start);
    index = music.selected;
    sint32 end = CdPosToInt(&music.entries[index].end);
    return music_start_range(start, end);
}
