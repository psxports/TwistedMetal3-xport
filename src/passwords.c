#include "game.h"
#include "psx_spu.h"

uint32 cheat_matches(const uint16 *input, const uint16 *expected);
uint32 password_is_cheat(const uint16 *input);
void password_generate_buttons(uint16 *output, uint32 seed);

uint32 password_matches(const uint16 *first, const uint16 *second)
{
    FUNCTION_MARKER(0x80047F90, "SCUS_942.49");
    while (*first && *first == *second)
    {
        ++first;
        ++second;
    }
    return !*first && !*second;
}

uint32 cheat_matches(const uint16 *input, const uint16 *expected)
{
    FUNCTION_MARKER(0x80047FF8, "SCUS_942.49");
    while (*input && *expected)
    {
        uint32 value = *input++;
        uint32 swapped = (value & 0xAAAA) >> 1 | (value & 0x5555) << 1;
        if (swapped != *expected++)
            return 0;
    }
    return !*input && !*expected;
}

uint32 cheat_enabled(uint32 index)
{
    FUNCTION_MARKER(0x80048078, "SCUS_942.49");
    return cheat_flags[index];
}

void cheat_disable(uint32 index)
{
    FUNCTION_MARKER(0x80048094, "SCUS_942.49");
    cheat_flags[index] = 0;
}

void cheat_enable(uint32 index)
{
    FUNCTION_MARKER(0x800480AC, "SCUS_942.49");
    cheat_flags[index] = 1;
}

uint32 cheat_activate(const uint16 *text)
{
    FUNCTION_MARKER(0x800480C8, "SCUS_942.49");
    for (uint32 index = 0; index < CHEAT_COUNT; ++index)
    {
        if (cheat_matches(text, cheat_codes[index]))
        {
            cheat_flags[index] = 1;
            return index;
        }
    }
    return 0xFFFFFFFF;
}

uint32 password_is_cheat(const uint16 *input)
{
    FUNCTION_MARKER(0x80048140, "SCUS_942.49");
    for (uint32 index = 0; index < CHEAT_COUNT; ++index)
    {
        if (cheat_matches(input, cheat_codes[index]))
            return 1;
    }
    return 0;
}

/* Generate five button masks while preserving the gameplay RNG state */
void password_generate_buttons(uint16 *output, uint32 seed)
{
    FUNCTION_MARKER(0x800511CC, "SCUS_942.49");
    uint32 saved_state = match_random_state();
    match_seed_random(seed);
    uint32 index = 0;
    while (index < 5)
    {
        uint32 button = 1 << (match_random() & 15);
        if (button == 0x200 || button == 0x400)
            continue;
        output[index] = (uint16)button;
        ++index;
    }
    output[5] = 0;
    match_seed_random(saved_state);
}

uint32 password_generate(uint32 seed, uint32 level, uint32 vehicle, uint16 *output)
{
    FUNCTION_MARKER(0x800512BC, "SCUS_942.49");
    uint32 result;
    seed += 3 * level + 24 * vehicle;
    do
    {
        password_generate_buttons(output, seed);
        seed += 384;
        result = password_is_cheat(output);
    } while (result != 0);
    return result;
}
