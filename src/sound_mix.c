#include "game.h"
#include "psx_spu.h"

uint32 sound_listener_pitch(const GAME_CAMERA *listener, const GAME_OBJECT *sound);
uint32 sound_mute_voices(void);
uint32 sound_set_minimum_volume(void);
uint32 sound_spatial_gains(sint32 distance, uint16 scale, sint32 lateral, sint32 forward, sint16 *left_output, sint16 *right_output);
void sound_shutdown(void);

void sound_shutdown(void)
{
    FUNCTION_MARKER(0x80040870, "SCUS_942.49");
    sound_stop_all();
    SpuQuit();
}

uint32 sound_spatial_gains(sint32 distance, uint16 scale, sint32 lateral, sint32 forward, sint16 *left_output, sint16 *right_output)
{
    FUNCTION_MARKER(0x80040C04, "SCUS_942.49");
    uint32 attenuation;
    uint32 gain;
    sint32 magnitude;
    sint32 pan;
    sint32 left;
    sint32 right;
    if (distance < 1024)
        attenuation = (uint32)distance << 3;
    else
    {
        uint32 excess = (uint32)distance - 1023;
        attenuation = excess + excess / 2 + 8184;
    }
    if ((sint32)attenuation >= 24576)
        attenuation = 24575;
    gain = 24575 - attenuation;
    if (scale)
    {
        gain = (sint32)(gain * scale) / 256;
        if ((sint32)gain >= 24576)
            gain = 24575;
    }
    magnitude = forward;
    if (forward < 0)
        magnitude = 0 - (uint32)magnitude;
    pan = ratan2(lateral, magnitude / 8);
    left = (sint32)(gain * (1024 - (uint32)pan)) / 2048;
    right = (sint32)(gain * ((uint32)pan + 1024)) / 2048;
    if (left >= 24576)
        left = 24575;
    if (right >= 24576)
        right = 24575;
    if (forward < 0)
    {
        if (right < left)
            left = -left;
        else
            right = -right;
    }
    *left_output = left;
    *right_output = right;
    return gain;
}

uint32 sound_listener_pitch(const GAME_CAMERA *listener, const GAME_OBJECT *sound)
{
    FUNCTION_MARKER(0x80040DC8, "SCUS_942.49");
    VECTOR relative;
    SVECTOR direction;
    SVECTOR velocity;
    uint32 source_projection;
    uint32 ratio;
    sint32 numerator;
    sint32 denominator;
    sint32 pitch;

    /* shared normalization profile remains an integration dependency */
    relative.vx = sound->sound.position[0] - listener->position[0];
    relative.vz = sound->sound.position[2] - listener->position[2];
    relative.vy = sound->sound.position[1] - listener->position[1];
    relative.pad = 0;
    /* secondary GTE state is overwritten before a supported consumer */
    direction.pad = 0;
    VectorNormalS(&relative, &direction);
    velocity.vx = sound->sound.position[0] - sound->sound.previous[0];
    velocity.vy = sound->sound.position[1] - sound->sound.previous[1];
    velocity.vz = sound->sound.position[2] - sound->sound.previous[2];
    velocity.pad = 0;
    source_projection = gte_dot_q12(&velocity, &direction);
    velocity.vx = listener->position[0] - listener->previous[0];
    velocity.vz = listener->position[2] - listener->previous[2];
    velocity.vy = listener->position[1] - listener->previous[1];
    numerator = (gte_dot_q12(&velocity, &direction) + 546) << 12;
    denominator = source_projection + 546;
    if (!denominator)
        ratio = numerator < 0 ? 1 : 0xFFFFFFFF;
    else if (numerator == -2147483647 - 1 && denominator == -1)
        ratio = 0x80000000;
    else
        ratio = numerator / denominator;
    pitch = sound->sound.pitch;
    if (ratio >= 8193)
        return pitch;
    return (sint32)(pitch * ratio + 2048) >> 12;
}

uint32 sound_mix_voices(void)
{
    FUNCTION_MARKER(0x80040F1C, "SCUS_942.49");

    typedef struct
    {
        GAME_OBJECT *sound;
        sint32 distance;
        VECTOR relative;
        GAME_CAMERA *listener;
    } SOUND_CANDIDATE;

    SOUND_CANDIDATE selected[24];
    GAME_OBJECT *previous_owners[24] = {0};
    uint8 key_status[24];
    VECTOR nearest_relative;
    VECTOR transformed;
    sint16 volumes[2];
    GAME_OBJECT *node = object_lists.sounds;
    uint32 count = 0;
    uint32 used = 0;
    uint32 index;

    /* todo: reconcile shared ApplyMatrixLV state at final integration */
    while (node)
    {
        GAME_OBJECT *sound = node;
        sint32 voice = sound->sound.voice;
        sint32 nearest_distance;
        GAME_CAMERA *nearest_listener = NULL;
        uint32 slot;
        /* omit invalid voices instead of indexing outside the 24 voice arrays */
        if (voice >= 24)
        {
            node = sound->next;
            continue;
        }
        if (voice >= 0)
            previous_owners[voice] = sound;
        if (sound->sound.flags & 3)
        {
            sint32 player = 0;
            nearest_distance = 0x7FFFFFFF;
            if ((sint32)match_settings.local_players > 0)
            {
                GAME_CAMERA *listener = frame_render.cameras;
                do
                {
                    uint32 dx = sound->sound.position[0] - listener->position[0];
                    uint32 dz = sound->sound.position[2] - listener->position[2];
                    uint32 dy = sound->sound.position[1] - listener->position[1];
                    sint32 distance = approximate_length_3d(dx, dy, dz);
                    if (distance < nearest_distance)
                    {
                        nearest_distance = distance;
                        nearest_listener = listener;
                        nearest_relative.vx = dx;
                        nearest_relative.vy = dy;
                        nearest_relative.vz = dz;
                        nearest_relative.pad = 0;
                    }
                    ++listener;
                    ++player;
                } while (player < (sint32)match_settings.local_players);
            }
            /* a positional candidate needs its own listener and relative position */
            if (!nearest_listener)
            {
                node = sound->next;
                continue;
            }
        }
        else
        {
            nearest_distance = 0;
            nearest_listener = 0;
        }
        if (count < 24)
            slot = count++;
        else
        {
            sint32 farthest_distance = -1;
            uint32 farthest = 24;
            for (index = 0; index < count; ++index)
            {
                if (farthest_distance < selected[index].distance)
                {
                    farthest_distance = selected[index].distance;
                    farthest = index;
                }
            }
            if (nearest_distance >= farthest_distance || farthest == 24)
            {
                node = sound->next;
                continue;
            }
            slot = farthest;
        }
        selected[slot].sound = sound;
        selected[slot].distance = nearest_distance;
        selected[slot].listener = nearest_listener;
        /* nonspatial relative coordinates are never consumed */
        if (nearest_listener)
            selected[slot].relative = nearest_relative;
        node = sound->next;
    }
    /* include pending starts before the native mixer raises their envelope */
    spu_bind_key_status_guest(0, 0);
    SpuGetAllKeysStatus(key_status);
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        GAME_OBJECT *sound = candidate->sound;
        sint32 voice = sound->sound.voice;
        if (voice < 0 || voice >= 24)
            continue;
        if (key_status[voice] == 3 || !key_status[voice])
        {
            spu_set_key(0, 1 << voice);
            if (!sound_sample_loops(sound->sound.sample))
                object_request_removal(sound);
            else
                sound->sound.voice = -1;
            continue;
        }
        if (candidate->listener)
        {
            uint32 pitch;
            ApplyMatrixLV(&candidate->listener->view, &candidate->relative, &transformed);
            sound_spatial_gains(candidate->distance, sound->sound.volume, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            sound_set_voice_volume(sound->sound.voice, volumes[0], volumes[1]);
            if (sound->sound.flags & 3)
                pitch = sound_listener_pitch(candidate->listener, sound);
            else
                pitch = sound->sound.pitch;
            sound_set_voice_pitch(sound->sound.voice, pitch);
        }
        else
            sound_set_voice_volume(voice, 0x3FFF, 0x3FFF);
        used |= 1u << (sound->sound.voice & 31);
    }
    for (index = 0; index < count; ++index)
    {
        SOUND_CANDIDATE *candidate = &selected[index];
        GAME_OBJECT *sound = candidate->sound;
        if (sound->sound.voice < 0)
        {
            uint32 voice = 0;
            GAME_OBJECT *displaced;
            uint32 pitch;
            uint32 position;
            while (voice < 24 && used & 1 << voice)
            {
                ++voice;
            }
            if (voice == 24)
                continue;
            sound->sound.voice = voice;
            displaced = previous_owners[voice];
            if (displaced)
                displaced->sound.voice = -1;
            if (candidate->listener)
            {
                ApplyMatrixLV(&candidate->listener->view, &candidate->relative, &transformed);
                sound_spatial_gains(candidate->distance, sound->sound.volume, transformed.vx, transformed.vz, &volumes[0], &volumes[1]);
            }
            else
            {
                volumes[1] = 0x3FFF;
                volumes[0] = 0x3FFF;
            }
            if (sound->sound.flags & 3)
                pitch = sound_listener_pitch(candidate->listener, sound);
            else
                pitch = sound->sound.pitch;
            if (sound->sound.duration > 0)
                position = (sint32)(sound->sound.age << 12) / sound->sound.duration;
            else
                position = 0;
            voice = sound->sound.voice;
            sound_play_at_offset(sound->sound.sample, position, voice, pitch, volumes[0], volumes[1]);
            used |= 1u << (sound->sound.voice & 31);
        }
    }
    return spu_set_key(0, ~used);
}

uint32 sound_mute_voices(void)
{
    FUNCTION_MARKER(0x80041484, "SCUS_942.49");
    uint8 status[24];
    SpuGetAllKeysStatus(status);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 0;
    attr.volume.right = 0;
    sound_stop_voice(0);
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != SPU_ON_ENV_OFF)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}

uint32 sound_set_minimum_volume(void)
{
    FUNCTION_MARKER(0x80041518, "SCUS_942.49");
    uint8 status[24];
    SpuGetAllKeysStatus(status);
    SpuVoiceAttr attr = {0};
    attr.mask = 3;
    attr.volume.left = 1;
    attr.volume.right = 1;
    for (uint32 voice = 0; voice < 24; ++voice)
    {
        if (status[voice] != SPU_ON_ENV_OFF)
        {
            attr.voice = (uint32)1 << voice;
            SpuSetVoiceAttr(&attr);
        }
    }
    return 0;
}
