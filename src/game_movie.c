#include "game_movie.h"
#include "game_draft_signatures.h"
#include <stdio.h>
#include <stdlib.h>

/* Original movie selection order from the BCD table at 8007EF84 */
static const char *const movie_paths[16] = {
    "DATA/MOVIES/989STUDI.STR", "DATA/MOVIES/INTRO.STR", "DATA/MOVIES/AUGER.STR", "DATA/MOVIES/AXEL.STR", "DATA/MOVIES/CLUBKID.STR", "DATA/MOVIES/FIRE.STR", "DATA/MOVIES/FPOWER.STR", "DATA/MOVIES/GRIMM.STR", "DATA/MOVIES/HAMMER.STR", "DATA/MOVIES/MINION.STR", "DATA/MOVIES/OUTLAW.STR", "DATA/MOVIES/RDKILL.STR", "DATA/MOVIES/SPECTRE.STR", "DATA/MOVIES/SWEET.STR", "DATA/MOVIES/THUMPER.STR", "DATA/MOVIES/WARTHOG.STR",
};

GDB_DATA volatile uint32 g_movie_id;
GDB_DATA volatile uint32 g_movie_active;

uint32 movie_play(uint32 movie, uint32 skippable)
{
    DISPENV display;
    sint32 result;
    if (movie >= 16u)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 movie: invalid selection %u\n", movie);
#endif
        abort();
    }
    /* use the shared Cross/Start policy for every fullscreen movie */
    g_movie_id = movie;
    g_movie_active = 1u;
    result = xport_fmv_play(movie_paths[movie]);
    g_movie_active = 0u;
    if (result != 1 && result != 2)
    {
#if defined(_DEBUG)
        fprintf(stderr, "TM3 movie: playback failed for %s\n", movie_paths[movie]);
#endif
        abort();
    }
    SetDefDispEnv(&display, 0, 0, 320, 240);
    PutDispEnv(&display);
    return 0u;
}
