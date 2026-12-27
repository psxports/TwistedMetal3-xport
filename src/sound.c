#include "game.h"
#include "psx_spu.h"

static uint32 sound_upload_bank(const uint8 *bank, uint32 bytes, uint32 first_sample)
{
    FUNCTION_MARKER(0x800408DC, "SCUS_942.49");
    /* terminal ADPCM patterns at 0x80088210 and 0x80088220 */
    static const char end_repeat[15] = {7, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77};
    static const char end_zero[15] = {7};
    if (bytes < 24 || memcmp(bank, "pBAV", 4))
        game_fail("Invalid VAB header");
    uint16 programs, count;
    memcpy(&programs, bank + 18, 2);
    memcpy(&count, bank + 22, 2);
    uint32 data_offset = programs * 512 + 0xA20;
    if (data_offset > bytes || !count || count > (first_sample ? 1 : 34u) || first_sample > (uint32)SOUND_SAMPLE_CAPACITY - count || 0x824 + (count - 1) * 512u >= bytes)
        game_fail("Invalid VAB sample directory");

    const uint8 *data = bank + data_offset;
    uint16 units[34];
    memcpy(units, data - 510, count * sizeof(*units));
    uint32 total = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        if (units[i] < 2)
            game_fail("Missing VAB sample tail");
        total += units[i] * 8;
    }
    if (total > bytes - data_offset)
        game_fail("Truncated VAB samples");
    uint32 start = 0x1010;
    if (first_sample)
    {
        const SOUND_SAMPLE *last = &assets.samples[first_sample - 1];
        start = last->address + last->units * 8;
    }
    SpuSetTransferStartAddr(start);
    SpuWrite(data, total > 0x7EFF0 ? 0x7EFF0 : total);
    uint32 offset = 0;
    for (uint32 i = 0; i < count; ++i)
    {
        SOUND_SAMPLE *sample = &assets.samples[first_sample + i];
        sample->address = start + offset;
        sample->units = units[i];
        offset += units[i] * 8;
        /* the original pitch lookup uses the sample index even past the last program */
        uint8 rate = bank[0x824 + i * 512];
        sample->pitch = rate == 0x30 ? 981 : rate == 0x3C ? 1962 : 1308;
        const char *tail = (const char *)(data + offset - 15);
        sample->looping = strncmp(tail, end_repeat, 15) && strncmp(tail, end_zero, 15);
    }
    do
    {
        VSync(0);
    } while (!SpuIsTransferCompleted(0));
    return count;
}

uint32 sound_reset_vehicle_samples(void)
{
    FUNCTION_MARKER(0x80040AD8, "SCUS_942.49");
    assets.sample_count = assets.base_sample_count;
    return assets.sample_count;
}

uint32 sound_append_vehicle_bank(const uint8 *bank, uint32 bytes)
{
    FUNCTION_MARKER(0x80040AEC, "SCUS_942.49");
    uint32 first_sample = assets.sample_count;
    if (bank)
        assets.sample_count += sound_upload_bank(bank, bytes, first_sample);
    return first_sample;
}

static uint32 sound_initialize_bank(const uint8 *bank, uint32 bytes)
{
    FUNCTION_MARKER(0x80040B30, "SCUS_942.49");
    SpuVoiceAttr attr = {0};
    SpuInit();
    SpuCommonAttr common = {0};
    common.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
    common.mvol.left = common.mvol.right = 0x3FFF;
    SpuSetCommonAttr(&common);
    common.mask = SPU_COMMON_CDMIX;
    common.cd.mix = 1;
    SpuSetCommonAttr(&common);
    SpuSetTransferMode(0);
    assets.sample_count = bank ? sound_upload_bank(bank, bytes, 0) : 0;
    attr.voice = 0xFFFFFF;
    attr.mask = 0xFF93;
    attr.volume.left = 0x1FFF;
    attr.volume.right = 0x1FFF;
    attr.pitch = 0xF00;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.sl = 15;
    assets.base_sample_count = assets.sample_count;
    SpuSetVoiceAttr(&attr);
    return assets.sample_count;
}

uint32 assets_load_sound(const uint8 *bank, uint32 bytes)
{
    FUNCTION_MARKER(0x80048510, "SCUS_942.49");
    sound_initialize_bank(bank, bytes);
    return 0;
}

void sound_set_effects_volume(uint32 volume)
{
    FUNCTION_MARKER(0x80040898, "SCUS_942.49");
    assets.effects_volume = volume;
}

uint32 sound_sample_pitch(uint32 sample)
{
    FUNCTION_MARKER(0x80040388, "SCUS_942.49");
    if (sample >= SOUND_SAMPLE_CAPACITY)
        game_fail("Invalid pitch sample");
    return assets.samples[sample].pitch;
}

uint32 sound_sample_loops(uint32 sample)
{
    FUNCTION_MARKER(0x800403A4, "SCUS_942.49");
    if (sample >= SOUND_SAMPLE_CAPACITY)
        game_fail("Invalid loop sample");
    return assets.samples[sample].looping;
}

uint32 sound_sample_units(uint32 sample)
{
    FUNCTION_MARKER(0x800403C0, "SCUS_942.49");
    if (sample >= SOUND_SAMPLE_CAPACITY)
        game_fail("Invalid length sample");
    return assets.samples[sample].units;
}

uint32 sound_play_at_offset(uint32 sample, uint32 position, uint32 channel, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x800403DC, "SCUS_942.49");
    SpuVoiceAttr attr = {0};
    uint32 voice = (uint32)1 << (channel & 31);
    if (sample >= SOUND_SAMPLE_CAPACITY)
        game_fail("Invalid voice sample");
    const SOUND_SAMPLE *descriptor = &assets.samples[sample];
    uint32 volume;

    spu_set_key(0, voice);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
    attr.voice = voice;
    attr.pitch = pitch;
    volume = assets.effects_volume;
    attr.addr = descriptor->address + ((uint32)((sint32)(descriptor->units * position + 2048) >> 12) << 3);
    attr.volume.left = (sint32)(left * volume) / 16;
    attr.volume.right = (sint32)(right * volume) / 16;
    SpuSetVoiceAttr(&attr);
    return spu_set_key(1, attr.voice);
}

uint32 sound_play_with_pitch(uint32 sample, uint32 channel, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x800404CC, "SCUS_942.49");
    return sound_play_at_offset(sample, 0, channel, pitch, left, right);
}

uint32 sound_play_sample(uint32 sample, uint32 channel, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x80040508, "SCUS_942.49");
    if (sample >= SOUND_SAMPLE_CAPACITY)
        game_fail("Invalid playback sample");
    return sound_play_with_pitch(sample, channel, assets.samples[sample].pitch, left, right);
}

uint32 sound_set_voice_pitch(uint32 voice, uint32 pitch)
{
    FUNCTION_MARKER(0x800406F0, "SCUS_942.49");
    SpuSetVoicePitch(voice, pitch);
    /* original SDK delay loop leaves V0 zero */
    return 0;
}

uint32 sound_set_voice_volume(uint32 voice, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x80040710, "SCUS_942.49");
    uint32 volume = assets.effects_volume;
    SpuSetVoiceVolume(voice, (sint16)((sint32)(left * volume) / 16) & 0x7FFF, (sint16)((sint32)(right * volume) / 16) & 0x7FFF);
    /* original SDK delay loop leaves V0 zero */
    return 0;
}

uint32 sound_play_pair_with_pitch(sint32 sample, uint32 channel, uint16 pitch, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second)
{
    FUNCTION_MARKER(0x80040544, "SCUS_942.49");
    if ((uint32)sample >= assets.sample_count || sample + 1 >= SOUND_SAMPLE_CAPACITY)
        return 0;
    uint32 first_voice = (uint32)1 << (channel << 1 & 31);
    uint32 second_voice = (uint32)1 << ((channel << 1) + 1 & 31);
    uint32 voices = first_voice | second_voice;
    spu_set_key(0, voices);
    SpuVoiceAttr attr = {0};
    uint32 volume = assets.effects_volume;
    attr.mask = 147;
    attr.voice = first_voice;
    attr.pitch = pitch;
    attr.addr = assets.samples[sample].address;
    attr.volume.left = (sint32)(left_first * volume) / 16;
    attr.volume.right = (sint32)(right_first * volume) / 16;
    SpuSetVoiceAttr(&attr);
    volume = assets.effects_volume;
    attr.voice = second_voice;
    attr.addr = assets.samples[sample + 1].address;
    attr.volume.left = (sint32)(left_second * volume) / 16;
    attr.volume.right = (sint32)(right_second * volume) / 16;
    SpuSetVoiceAttr(&attr);
    return spu_set_key(1, voices);
}

uint32 sound_play_pair(sint32 sample, uint32 channel, sint32 left_first, sint32 right_first, sint32 left_second, sint32 right_second)
{
    FUNCTION_MARKER(0x800406A4, "SCUS_942.49");
    if ((uint32)sample >= SOUND_SAMPLE_CAPACITY)
        return 0;
    return sound_play_pair_with_pitch(sample, channel, assets.samples[sample].pitch, left_first, right_first, left_second, right_second);
}

uint32 sound_update_voice(uint32 voice, uint32 pitch, uint32 left, uint32 right)
{
    FUNCTION_MARKER(0x80040764, "SCUS_942.49");
    sound_set_voice_pitch(voice, pitch);
    return sound_set_voice_volume(voice, left, right);
}

uint32 sound_initialize(GAME_OBJECT *object, const SOUND_SPAWN *spawn)
{
    FUNCTION_MARKER(0x800387BC, "SCUS_942.49");
    GAME_SOUND *sound = &object->sound;
    sound->flags = spawn->flags;
    sound->owner = (spawn->flags & 1) ? spawn->owner : NULL;
    if (sound->owner)
        sound->flags |= 32;
    if (sound->flags & 2)
        sound->flags &= ~32;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sint16 position = 0;
        if (sound->flags & 2)
            position = (sint16)spawn->position[axis];
        else if (sound->owner)
            position = sound->owner->position[axis];
        sound->position[axis] = position;
        sound->previous[axis] = position;
    }
    uint32 pitch = (sound->flags & 4) ? spawn->pitch : sound_sample_pitch(spawn->sample);
    if (sound->flags & 16)
    {
        pitch = pitch - 128 + VSync(-1) % 256;
    }
    if ((sint32)pitch <= 0)
        pitch = 4096;
    sound->volume = (sound->flags & 8) ? (uint16)spawn->volume : 256;
    sound->sample = spawn->sample;
    sound->voice = -1;
    sound->age = 0;
    if (sound_sample_loops(sound->sample))
        sound->duration = -1;
    else
    {
        sint32 scaled_length = sound_sample_units(sound->sample) * 5326;
        uint32 duration = scaled_length / (sint32)pitch;
        duration *= match_settings.flow.display_mode == 2 ? 20 : 30;
        sound->duration = (sint32)(duration + 2048) >> 12;
    }
    sound->pitch = (sint16)pitch;
    return 1;
}

uint32 sound_update(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80038A40, "SCUS_942.49");
    GAME_SOUND *sound = &object->sound;
    if (sound->duration > 0)
    {
        ++sound->age;
        if (sound->duration < (sint32)sound->age)
            return object_request_removal(object);
    }
    if (!(sound->flags & 32))
        return 0;
    for (uint32 axis = 0; axis < 3; ++axis)
    {
        sound->previous[axis] = sound->position[axis];
        sound->position[axis] = sound->owner->position[axis];
    }
    return sound->position[0];
}

void sound_release(GAME_OBJECT *object)
{
    FUNCTION_MARKER(0x80038A10, "SCUS_942.49");
    if (object->sound.voice >= 0)
        sound_stop_voice(object->sound.voice);
}

GAME_OBJECT *sound_find_range(GAME_OBJECT *owner, sint32 minimum, sint32 maximum)
{
    FUNCTION_MARKER(0x80040D40, "SCUS_942.49");
    for (GAME_OBJECT *node = object_lists.sounds; node; node = node->next)
    {
        if (node->sound.owner == owner)
        {
            if ((sint32)node->sound.sample >= minimum && (sint32)node->sound.sample <= maximum)
                return node;
        }
    }
    return NULL;
}

GAME_OBJECT *sound_find(GAME_OBJECT *owner, sint32 sample)
{
    FUNCTION_MARKER(0x80040DA8, "SCUS_942.49");
    return sound_find_range(owner, sample, sample);
}

uint32 sound_stop_voice(uint32 voice)
{
    FUNCTION_MARKER(0x80040804, "SCUS_942.49");
    for (GAME_OBJECT *node = object_lists.sounds; node; node = node->next)
    {
        if ((uint32)node->sound.voice == voice)
            node->sound.voice = -1;
    }
    return spu_set_key(0, 1u << (voice & 31));
}

uint32 sound_stop_all(void)
{
    FUNCTION_MARKER(0x800407B0, "SCUS_942.49");
    for (GAME_OBJECT *node = object_lists.sounds; node; node = node->next)
    {
        node->sound.voice = -1;
    }
    return spu_set_key(0, 0xFFFFFF);
}

uint32 sound_set_pitch(GAME_OBJECT *object, uint32 pitch)
{
    FUNCTION_MARKER(0x80038AFC, "SCUS_942.49");
    object->sound.pitch = (sint16)pitch;
    object->sound.flags |= 4;
    return object->sound.flags;
}

uint32 sound_set_volume(GAME_OBJECT *object, uint32 volume)
{
    FUNCTION_MARKER(0x80038AE8, "SCUS_942.49");
    object->sound.volume = (uint16)volume;
    object->sound.flags |= 8;
    return object->sound.flags;
}
