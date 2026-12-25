#include "batch.h"

MUSIC_STATE music = {.tracks = -1};

sint32 music_read_toc(void)
{
    FUNCTION_MARKER(0x80043584, "SCUS_942.49");
    sint32 tracks = music.tracks;
    if (tracks < 0)
    {
        CdControl(8, NULL, NULL);
        CdReadyCallbackPSX(0);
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

static uint32 music_intro_volume(uint32 use_setting)
{
    FUNCTION_MARKER(0x8003A014, "SCUS_942.49");
    uint32 volume = use_setting ? match_settings.options.music_volume : 16;
    return sub_800408A4(volume);
}

static uint32 music_stage_volume(uint32 index)
{
    FUNCTION_MARKER(0x8003A048, "SCUS_942.49");
    (void)index;
    return sub_800408A4(match_settings.options.music_volume);
}

static uint32 music_start_track(uint32 sector)
{
    FUNCTION_MARKER(0x800438F4u, "SCUS_942.49");
    /* use the selected playlist identity instead of its CD seek preroll */
    uint32 selected = music.selected;
    uint32 count = music.count;
    sint32 track;
    if (!count || selected >= count)
        return 0xFFFFFFFFu;
    track = (sint32)music.entries[selected].track;
    if (track < 2 || track > 37)
        return 0xFFFFFFFFu;
    music.demute_pending = 0u;
    if (!CdPlay(selected + 1u >= count, &track, 0))
    {
        CdControl(CdlDemute, NULL, NULL);
        return 0xFFFFFFFFu;
    }
    music.current_sector = sector;
    CdControl(CdlDemute, NULL, NULL);
    return 0u;
}

static uint32 music_handle_event(uint32 event, const uint8 *report)
{
    FUNCTION_MARKER(0x80043974, "SCUS_942.49");
    uint8 code = event;
    uint32 (*callback)(uint32);
    uint32 index;
    uint32 track;
    /* events 1 and 4 require a readable report through byte 4 */
    if (code != 1 && code != 4)
    {
        callback = music.apply_volume;
        if (callback)
            callback(music.selected);
        /* report WAV start failure instead of retrying forever inside a callback */
        return music_start_track(music.start_sector);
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
        index = music.selected;
        track = music.entries[index].track;
    }
    else
    {
        CdlLOC position;
        uint32 packed_track = report[1];
        position.minute = report[3];
        position.second = report[4];
        position.sector = 0;
        track = 10 * (packed_track >> 4) + (packed_track & 15);
        music.current_sector = CdPosToInt(&position);
    }
    index = music.selected;
    uint32 expected = music.entries[index].track;
    if (track == expected || track == expected - 1)
    {
        sint32 current = (sint32)music.current_sector;
        sint32 end = (sint32)music.end_sector;
        if (end >= current)
        {
            sint32 start = (sint32)music.start_sector;
            if (current >= start)
                return 0x800D0000;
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
    start = (sint32)music.start_sector;
    callback = music.apply_volume;
    music.end_sector = end;
    music.current_sector = start;
    if (callback)
        callback(music.selected);
    return music_start_track(music.start_sector);
}

static void music_ready(uint8 event, uint8 *report)
{
    if (event == CdlDataEnd)
        music_handle_event(event, NULL);
}

static uint32 music_start_range(uint32 start_sector, uint32 end_sector)
{
    FUNCTION_MARKER(0x80043B74u, "SCUS_942.49");
    /* playback omits seeking and position reports but retains track completion */
    music.end_sector = end_sector;
    music.start_sector = start_sector;
    music.current_sector = start_sector;
    CdControl(CdlMute, NULL, NULL);
    VSync(4);
    sub_8005D4BC(0u);
    CdReadyCallback(music_ready);
    return music_start_track(music.start_sector);
}

uint32 music_play(uint32 count, MUSIC_MODE mode, const uint32 *themes)
{
    FUNCTION_MARKER(0x800435FC, "SCUS_942.49");
    uint32 (*callback)(uint32);
    uint32 result;
    uint32 index = 0;
    music.apply_volume = mode == MUSIC_WITH_INTRO ? music_intro_volume : music_stage_volume;
    CdControl(8, NULL, NULL);
    CdReadyCallbackPSX(0);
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
            uint32 packed = entry->start.second;
            sint32 seconds = 10 * (packed >> 4) + (packed & 15) - 1;
            if (seconds == -1)
            {
                packed = entry->start.minute;
                sint32 minutes = 10 * (packed >> 4) + (packed & 15) - 1;
                entry->start.minute = (uint8)((minutes / 10) * 16 + minutes % 10);
                seconds = 59;
            }
            ++index;
            entry->start.second = (uint8)((seconds / 10) * 16 + seconds % 10);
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
