#include <stdio.h>
#include "online.h"
#if USE_NET
    #ifdef AP_WEB
        #include <emscripten.h>
    #endif

NET_SESSION *room;
const NET_SESSION_VIEW *lobby;
uint32 online_match, online_slot;
sint32 online_menu;
const char *const rules[RULES] = {"DEATHMATCH", "TEAMS", "LAST CAR", "CO-OP TOUR", "JUGGERNAUT", "RANDOM ARMS"};

enum
{
    BROWSE = 1,
    OPTIONS,
    LOBBY,
    RESULTS,
    LEAVING,
    CHARACTER
};

enum
{
    NAME = 1,
    TITLE,
    PASSWORD,
    MESSAGE,
    JOIN_KEY
};

static NET_SESSION_SETTINGS draft;
static char nickname[17] = "DRIVER", title[33] = "TM3 ARENA", password[33], note[65];
static char code[37], entry[33];

typedef struct
{
    char id[37], key[33];
    uint32 token, choice;
    sint32 nearby;
} MEMBERSHIP;

static MEMBERSHIP memberships[NET_SESSION_ROOMS], *member;
static uint32 next_member, preview;
static sint32 returning, changing_car, preview_active;

static MEMBERSHIP *lookup(const char *id, sint32 local)
{
    for (uint32 i = 0; i < NET_SESSION_ROOMS; ++i)
    {
        MEMBERSHIP *m = &memberships[i];
        if (m->token && m->nearby == local && !strcmp(m->id, id))
            return m;
    }
    return NULL;
}

static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -!?";
static uint32 cursor, choice, editing, letter, text_action, announced, chat_sequence, acknowledged, roster_page;
static sint32 ready, lobby_host, changing, creating, joining;
static NET_SESSION *directory, *nearby, *selection;
static uint64 request_start, discover_at;
static char selected_id[37];
static uint64 note_until;
static FILE *trace;

void online_trace(const char *format, ...)
{
    if (!trace)
        return;
    va_list args;
    va_start(args, format);
    vfprintf(trace, format, args);
    va_end(args);
    fputc('\n', trace);
    fflush(trace);
}

void online_note(const char *text)
{
    snprintf(note, sizeof(note), "%s", text);
    note_until = xport_frame() + 150;
    online_trace("notice %s", note);
}

static void preview_layout(sint32 active)
{
    if (preview_active == active)
        return;
    preview_active = active;
    match_settings.layouts[0] = active;
    DrawSync(0);
    frame_configure_views();
    frame_init_hud_packets(&frame_packets[0]);
    frame_init_hud_packets(&frame_packets[1]);
    assets.displayed_vehicle = 0xffffffff;
    frame_render.cameras[0].vehicle = NULL;
    frame_render.cameras[0].mode = 3;
    frame_render.cameras[0].reset = 1;
}

static void page(sint32 next)
{
    if (online_menu == CHARACTER && next != CHARACTER)
        preview_layout(0);
    if (editing)
    {
        xport_text_receiver(NULL);
        xport_text_capture(0);
    }
    editing = cursor = roster_page = 0;
    if (next == LOBBY && online_menu == OPTIONS && lobby->token == lobby->room.directory.host)
        cursor = 3;
    if (next == LOBBY && online_menu == CHARACTER && changing_car)
        cursor = 1;
    online_menu = next;
    if (next == BROWSE)
        discover_at = xport_frame() + 120;
    note_until = 0;
    online_trace("page %d", next);
}

static void choose_character(sint32 change)
{
    changing_car = change;
    preview = choice;
    menu_controller = 0;
    page(CHARACTER);
    if (match_settings.flow.display_mode != 2)
        match_settings.flow.requested_mode = 4;
}

static void open_multiplayer(void)
{
    if (!(pad_inputs[menu_controller].released & PADRdown))
        return;
    pad_inputs[menu_controller].released &= ~PADRdown;
    object_create(22, &(const SOUND_SPAWN){.sample = 17});
    online_open();
}

void online_menu_init(void)
{
    MENU_PAGE *root = &menu_pages[PAGE_ROOT];
    if (root->items[1].action.run == open_multiplayer)
        return;
    memmove(&root->items[2], &root->items[1], (root->count - 1) * sizeof(MENU_ITEM));
    root->count++;
    root->items[1] = (MENU_ITEM){"MULTIPLAYER", root, &menu_help[HELP_SELECT], {.run = open_multiplayer}};
}

static void activate(NET_SESSION *session)
{
    room = session;
    lobby = room ? net_session_view(room) : NULL;
}

typedef struct
{
    NET_SESSION *source;
    const NET_SESSION_ROOM *room;
} ROOM_ROW;

static ROOM_ROW rows[2 * NET_SESSION_ROOMS];

static uint32 browser_rows(void)
{
    NET_SESSION *sources[] = {nearby, directory};
    uint32 count = 0;
    for (uint32 i = 0; i < 2; ++i)
    {
        if (!sources[i])
            continue;
        const NET_SESSION_VIEW *view = net_session_view(sources[i]);
        for (uint32 j = 0; j < view->room_count; ++j)
        {
            const NET_SESSION_ROOM *r = &view->rooms[j];
            const char *id = r->directory.id;
            uint32 row = 0;
            while (row < count && strcmp(rows[row].room->directory.id, id))
            {
                ++row;
            }
            // prefer a known membership over a second advertisement
            if (row < count)
            {
                if (rows[row].room->compatible && (!r->compatible || !lookup(id, sources[i] == nearby)))
                    continue;
            }
            else
                ++count;
            rows[row] = (ROOM_ROW){sources[i], r};
        }
    }
    return count;
}

static void refresh(void)
{
    if (directory)
        net_session_refresh(directory);
    if (nearby)
        net_session_refresh(nearby);
}

static sint32 create_room(void)
{
    NET_SESSION *session = directory;
    if (nearby && (!directory || *net_session_view(directory)->error))
        session = nearby;
    activate(session);
    sint32 result = net_session_create(room, title, password, &draft);
    if (result != NET_OK && nearby && room != nearby && result != NET_ERROR_ARGUMENT)
    {
        activate(nearby);
        result = net_session_create(room, title, password, &draft);
    }
    creating = result == NET_OK;
    request_start = xport_frame();
    return result;
}

void online_close(void)
{
    if (directory)
        net_session_close(directory);
    if (nearby)
        net_session_close(nearby);
    directory = nearby = selection = NULL;
    activate(NULL);
    creating = joining = returning = 0;
    member = NULL;
    online_match = 0;
    page(0);
    if (trace)
        fclose(trace);
    trace = NULL;
    online_reset();
}

static const NET_SESSION_CONFIG config = {"tm3", "T3RM", "T3NP", "T3LN", 4, 8 * RULES, 14, 0x334D5458, 37850, xport_frame, 0, 1};

static void open_directory(void)
{
    const char *endpoint = getenv("TM3_DIRECTORY");
    #ifdef AP_WEB
    endpoint = emscripten_run_script_string("new URLSearchParams(location.search).get('directory') || ''");
    #endif
    directory = net_session_open(&config, endpoint && *endpoint ? endpoint : "https://xport-net.xproger.workers.dev");
    if (directory)
        net_session_command_receiver(directory, online_echo);
}

static void open_nearby(void)
{
    #ifdef _WIN32
    nearby = net_session_open(&config, "lan");
    if (nearby)
        net_session_command_receiver(nearby, online_echo);
    #endif
}

static void reset_connection(void)
{
    // keep the membership but discard the previous generation's links and world
    sint32 local = room == nearby;
    net_session_close(room);
    selection = NULL;
    if (local)
        open_nearby();
    else
        open_directory();
    activate(directory ? directory : nearby);
    page(BROWSE);
    refresh();
}

void online_open(void)
{
    online_close();
    #ifndef AP_WEB
    const char *log = getenv("TM3_ONLINE_TRACE");
    if (log && *log)
        trace = fopen(log, "w");
    #endif
    open_directory();
    open_nearby();
    activate(directory ? directory : nearby);
    selected_id[0] = 0;
    page(BROWSE);
    if (!room)
        return;
    ready = 0;
    announced = chat_sequence = acknowledged = 0;
    net_session_defaults(&draft);
    draft.maximum = 4;
    draft.score_limit = 5;
    draft.minutes = 0;
    draft.fill_bots = 1;
    draft.join_in_progress = 1;
    password[0] = 0;
}

void online_leave(void)
{
    if (online_match)
        match_settings.flow.requested_mode = 4;
    if (room && lobby->admitted)
    {
        net_session_leave(room);
        page(LEAVING);
    }
    else
        online_close();
    online_match = 0;
}

void online_result(void)
{
    online_match = 0;
    match_settings.flow.requested_mode = 4;
    page(RESULTS);
}

static sint32 is_owner(void)
{
    return lobby->token == lobby->room.directory.host;
}

static sint32 select_car(uint32 vehicle, sint32 confirmed)
{
    if (net_session_select(room, vehicle, nickname, confirmed) != NET_OK)
    {
        online_note("SELECTION LOCKED");
        return 0;
    }
    choice = vehicle;
    ready = confirmed;
    if (member)
        member->choice = choice;
    online_trace("select %u ready %d", choice, ready);
    return 1;
}

static void sync_lobby_role(void)
{
    sint32 host = is_owner();
    if (online_menu == OPTIONS && changing && !host)
        page(LOBBY);
    if (online_menu != LOBBY || lobby->room.directory.playing)
        return;
    if (lobby_host != host)
        cursor = 0;
    if (acknowledged || lobby_host != host || (host && !ready))
    {
        if (select_car(choice, host))
        {
            acknowledged = 0;
            lobby_host = host;
        }
    }
}

static void edit(uint32 field, const char *initial);

void online_poll(void)
{
    if (!room)
        return;
    net_session_poll(room);
    if (!lobby->admitted && !creating && !joining && (online_menu == BROWSE || online_menu == OPTIONS))
    {
        NET_SESSION *other = room == directory ? nearby : directory;
        if (other)
            net_session_poll(other);
    }
    if (online_menu == BROWSE && !joining && !creating && !editing && nearby && cursor < 2 && xport_frame() >= discover_at)
    {
        net_session_refresh(nearby);
        discover_at = xport_frame() + 240;
    }
    if (!lobby->admitted && (creating || joining))
    {
        if (lobby->busy && xport_frame() - request_start < 600)
            return;
        const char *error = lobby->error;
        online_trace("request failed %s", error);
        if (joining && !lobby->busy && !strcmp(error, "wrong_password"))
        {
            joining = 0;
            online_note("WRONG PASSWORD");
            edit(JOIN_KEY, "");
            return;
        }
        if (joining && returning && !lobby->busy && !strcmp(error, "member_not_found"))
        {
            member->token = 0;
            returning = 0;
            if (net_session_join(room, code, password, 0) == NET_OK)
            {
                request_start = xport_frame();
                return;
            }
        }
        if (creating && nearby && room == directory)
        {
            if (lobby->busy)
            {
                net_session_close(directory);
                directory = NULL;
            }
            activate(nearby);
            if (net_session_create(room, title, password, &draft) == NET_OK)
            {
                request_start = xport_frame();
                return;
            }
            error = lobby->error;
        }
        online_note(creating ? "COULD NOT CREATE ROOM" : !strcmp(error, "wrong_password") ? "WRONG PASSWORD" : !strcmp(error, "room_full") ? "ROOM FULL" : !strcmp(error, "match_in_progress") ? "MATCH IN PROGRESS" : "ROOM UNAVAILABLE");
        if (lobby->busy)
            net_session_leave(room);
        joining = creating = 0;
    }
    if (!lobby->admitted)
    {
        if (online_match)
        {
            online_match = 0;
            match_settings.flow.requested_mode = 4;
            reset_connection();
            online_note("CONNECTION LOST");
        }
        else if (online_menu == LEAVING && !lobby->busy)
        {
            if (!directory)
                open_directory();
            page(BROWSE);
            refresh();
        }
        else if (online_menu == LOBBY || online_menu == RESULTS || online_menu == CHARACTER)
            reset_connection();
        announced = 0;
        return;
    }
    if (online_menu == LEAVING)
        return;
    if (lobby->chat_count && chat_sequence != lobby->chat[lobby->chat_count - 1].sequence)
    {
        chat_sequence = lobby->chat[lobby->chat_count - 1].sequence;
        online_trace("chat %u", chat_sequence);
    }
    if (!announced)
    {
        creating = joining = 0;
        online_trace("admitted %s", room == nearby ? "nearby" : "directory");
        announced = lobby->token;
        lobby_host = is_owner();
        acknowledged = chat_sequence = 0;
        if (!returning || !member || member->token != lobby->token)
        {
            member = &memberships[next_member++ % NET_SESSION_ROOMS];
            *member = (MEMBERSHIP){.token = lobby->token, .choice = choice, .nearby = room == nearby};
            memcpy(member->id, lobby->room.directory.id, sizeof(member->id));
            memcpy(member->key, password, sizeof(member->key));
            select_car(choice, 0);
            choose_character(0);
        }
        else
        {
            memcpy(member->key, password, sizeof(member->key));
            select_car(member->choice, lobby_host || lobby->room.directory.playing);
            page(LOBBY);
        }
        returning = 0;
    }
    if (trace)
    {
        static uint32 previous_owner, previous_epoch, previous_generation;
        const NET_ROOM_INFO *info = &lobby->room.directory;
        for (uint32 i = 0; i < info->member_count; ++i)
        {
            if (info->members[i] != lobby->token)
                continue;
            if (previous_owner != info->host || previous_epoch != info->epoch || previous_generation != info->connections[i])
            {
                previous_owner = info->host;
                previous_epoch = info->epoch;
                previous_generation = info->connections[i];
                online_trace("authority epoch %u owner %d founder %d generation %u", info->epoch, info->host == lobby->token, info->founder == lobby->token, info->connections[i]);
            }
        }
    }
    if (online_menu == CHARACTER)
        return;
    sync_lobby_role();
    if (online_match || online_menu == RESULTS || !lobby->room.directory.playing || !lobby->match || lobby->finished)
        return;
    for (uint32 i = 0; i < lobby->player_count; i++)
    {
        const NET_SESSION_PLAYER *p = &lobby->players[i];
        if (p->token != lobby->token)
            continue;
        if (!p->ready)
        {
            if (!ready)
                select_car(choice, 1);
            return;
        }
        online_slot = p->slot;
        online_match = lobby->match;
        page(0);
        match_settings.flow.requested_mode = 3;
        online_trace("match %u slot %u", online_match, online_slot);
        return;
    }
}

/* retain keystrokes across extra platform polls during rendering */
static void typed(const XPORT_TEXT_FRAME *frame)
{
    if (!editing || text_action)
        return;
    uint32 length = (uint32)strlen(entry);
    uint32 limit = editing == NAME ? 16 : 32;
    for (uint32 i = 0; i <= XPORT_TEXT_LIMIT; i++)
    {
        uint32 erase = frame->erase[i];
        length = length > erase ? length - erase : 0;
        char ch = frame->text[i];
        if (!ch)
            break;
        if (ch >= 32 && ch <= 126 && length < limit)
            entry[length++] = ch;
    }
    entry[length] = 0;
    text_action = frame->action;
}

static void edit(uint32 field, const char *initial)
{
    editing = field;
    snprintf(entry, sizeof(entry), "%s", initial);
    letter = 0;
    text_action = 0;
    xport_text_receiver(typed);
    xport_text_capture(1);
}

static void join(uint32 token)
{
    NET_SESSION *source = selection;
    if (!source || net_session_join(source, code, password, token) != NET_OK)
    {
        online_note("CANNOT JOIN");
        return;
    }
    activate(source);
    returning = token != 0;
    joining = 1;
    request_start = xport_frame();
}

static void edit_input(uint32 key)
{
    uint32 length = (uint32)strlen(entry);
    uint32 limit = editing == NAME ? 16 : 32;
    if (text_action & XPORT_TEXT_CANCEL)
        key |= PADRup;
    if (text_action & XPORT_TEXT_ACCEPT)
        key |= PADstart;
    uint32 count = sizeof(alphabet) - 1;
    if (key & PADLleft)
        letter = letter % 10 ? letter - 1 : letter + 9;
    if (key & PADLright)
        letter = letter % 10 == 9 ? letter - 9 : letter + 1;
    if (key & PADLup)
        letter = (letter + count - 10) % count;
    if (key & PADLdown)
        letter = (letter + 10) % count;
    if ((key & PADRdown) && length < limit)
        entry[length++] = alphabet[letter];
    if ((key & PADRleft) && length)
        --length;
    entry[length] = 0;
    if (!(key & (PADRup | PADstart)))
        return;
    uint32 field = editing;
    editing = 0;
    xport_text_receiver(NULL);
    xport_text_capture(0);
    if (key & PADRup)
        return;
    if (field == NAME && length)
    {
        memcpy(nickname, entry, length + 1);
        if (lobby->admitted)
            select_car(choice, ready);
    }
    else if (field == TITLE && length)
        memcpy(title, entry, length + 1);
    else if (field == PASSWORD || field == JOIN_KEY)
    {
        memcpy(password, entry, length + 1);
        if (field == JOIN_KEY)
        {
            member = lookup(code, selection == nearby);
            join(member ? member->token : 0);
        }
    }
    else if (field == MESSAGE && length && net_session_chat(room, entry) != NET_OK)
        online_note("CHAT BUSY");
}

static uint32 change(uint32 value, uint32 first, uint32 last, sint32 delta)
{
    if (!delta)
        return value;
    return delta > 0 ? (value >= last ? first : value + 1) : (value <= first ? last : value - 1);
}

static sint32 fixed_option(uint32 row)
{
    uint32 rule = draft.stage / 8;
    return (rule == CAMPAIGN && (row == 4 || row == 6)) || (row == 5 && (rule == CAMPAIGN || rule == SURVIVAL));
}

static void options(uint32 key, sint32 step)
{
    if (key & PADRup)
    {
        page(changing ? LOBBY : BROWSE);
        return;
    }
    if ((key & PADRdown) && cursor < 2)
        edit(cursor ? PASSWORD : TITLE, cursor ? password : title);
    if (!step && (key & PADRdown) && cursor >= 2 && cursor < 8)
        step = 1;
    uint32 map = draft.stage % 8, rule = draft.stage / 8;
    if (cursor == 2)
        rule = change(rule, 0, RULES - 1, step);
    if (cursor == 3)
        map = change(map, 0, 7, step);
    if (cursor == 4)
        draft.maximum = change(draft.maximum, 2, 8, step);
    if (cursor == 5)
        draft.score_limit = change(draft.score_limit, 1, 30, step);
    if (cursor == 6 && step)
        draft.fill_bots = !draft.fill_bots;
    if (cursor == 7 && step)
        draft.join_in_progress = !draft.join_in_progress;
    if (rule == CAMPAIGN)
    {
        draft.maximum = 2;
        draft.fill_bots = 1;
    }
    draft.stage = map + 8 * rule;
    if ((key & PADstart) || (cursor == 8 && (key & PADRdown)))
    {
        sint32 result = changing ? net_session_configure(room, title, password, &draft) : create_room();
        if (result == NET_OK)
        {
            if (changing)
                memcpy(member->key, password, sizeof(member->key));
            page(changing ? LOBBY : BROWSE);
        }
        else
            online_note("CHECK ROOM SETTINGS");
    }
}

void online_update(void)
{
    uint32 key = pad_inputs[0].pressed;
    pad_inputs[0].idle_frames = 0;
    if (editing)
    {
        if (key & (PADLleft | PADLright | PADLup | PADLdown | PADRdown | PADRup | PADRleft | PADstart))
            object_create(22, &(const SOUND_SPAWN){.sample = (key & (PADRup | PADRleft)) ? 19 : (key & (PADRdown | PADstart)) ? 17 : 18});
        edit_input(key);
        return;
    }
    if (!room)
    {
        if (key & PADRup)
            online_close();
        return;
    }
    sint32 step = (key & PADLright) ? 1 : (key & PADLleft) ? -1 : 0;
    sint32 move = (key & PADLdown) ? 1 : (key & PADLup) ? -1 : 0;
    if (move || step || (key & (PADRdown | PADRup)))
        object_create(22, &(const SOUND_SPAWN){.sample = (key & PADRup) ? 19 : (key & PADRdown) ? 17 : 18});
    if (online_menu == CHARACTER)
    {
        if (match_settings.flow.display_mode != 2 || !assets.menu.data)
            return;
        preview_layout(1);
        preview = change(preview, 0, 13, step);
        if (assets.displayed_vehicle != preview)
        {
            tim_upload(assets.menu.portraits[preview]);
            assets.displayed_vehicle = preview;
        }
        if (key & PADRup)
        {
            if (changing_car)
                page(LOBBY);
            else
                online_leave();
        }
        else if (key & PADRdown)
        {
            if (select_car(preview, is_owner() || lobby->room.directory.playing))
            {
                lobby_host = is_owner();
                page(LOBBY);
            }
        }
        return;
    }
    if (online_menu == OPTIONS)
    {
        do
        {
            cursor = change(cursor, 0, 8, move);
        } while (move && fixed_option(cursor));
        options(key, step);
        return;
    }
    if (online_menu == RESULTS)
    {
        if (key & PADRdown)
        {
            net_session_return(room, lobby->match, lobby->finished);
            ready = 0;
            acknowledged = 1;
            page(LOBBY);
        }
        else if (key & PADRup)
            online_leave();
        return;
    }
    if (online_menu == LEAVING)
        return;
    if (online_menu == BROWSE)
    {
        if (creating || joining)
        {
            if (key & PADRup)
                online_close();
            return;
        }
        uint32 count = browser_rows();
        if (cursor >= 2)
        {
            uint32 i = 0;
            while (i < count && strcmp(rows[i].room->directory.id, selected_id))
            {
                ++i;
            }
            if (i == count)
            {
                cursor = 0;
                return;
            }
            cursor = 2 + i;
        }
        cursor = change(cursor, 0, 1 + count, move);
        if (cursor >= 2)
        {
            selection = rows[cursor - 2].source;
            memcpy(selected_id, rows[cursor - 2].room->directory.id, sizeof(selected_id));
        }
        if (key & PADRup)
            online_close();
        else if (key & PADRleft)
            refresh();
        else if (key & PADRdown)
        {
            if (cursor == 0)
            {
                changing = 0;
                page(OPTIONS);
            }
            else if (cursor == 1)
                edit(NAME, nickname);
            else
            {
                const NET_SESSION_ROOM *r = rows[cursor - 2].room;
                member = lookup(r->directory.id, selection == nearby);
                if (r->compatible && member)
                {
                    memcpy(code, member->id, sizeof(code));
                    memcpy(password, member->key, sizeof(password));
                    join(member->token);
                    return;
                }
                if (!r->compatible || (r->directory.playing && !r->settings.join_in_progress) || r->directory.players >= r->directory.maximum)
                {
                    online_note(!r->compatible ? "VERSION MISMATCH" : r->directory.players >= r->directory.maximum ? "ROOM FULL" : "MATCH IN PROGRESS");
                    return;
                }
                memcpy(code, r->directory.id, sizeof(code));
                password[0] = 0;
                if (r->directory.protected_room)
                    edit(JOIN_KEY, "");
                else
                    join(0);
            }
        }
        return;
    }
    sint32 host = is_owner();
    if (lobby->player_count > 4 && step)
        roster_page ^= 1;
    if (lobby->player_count <= 4)
        roster_page = 0;
    cursor = change(cursor, 0, host ? 3 : 2, move);
    if (key & PADRup)
        online_leave();
    else if (acknowledged)
        online_note("WAIT FOR OTHER PLAYERS");
    else if ((key & PADRleft) || ((key & PADRdown) && cursor == 2))
        edit(MESSAGE, "");
    else if (host && ((key & PADRright) || ((key & PADRdown) && cursor == 3)))
    {
        changing = 1;
        draft = lobby->room.settings;
        snprintf(title, sizeof(title), "%.32s", lobby->room.directory.name);
        page(OPTIONS);
    }
    else if (host && ((key & PADstart) || ((key & PADRdown) && cursor == 0)))
    {
        if (net_session_can_start(room))
            net_session_start(room);
        else
            online_note("WAIT FOR READY");
    }
    else if ((key & PADRdown) && cursor == 1)
    {
        if (select_car(choice, 0))
            choose_character(1);
    }
    else if (!host && (key & PADRdown) && cursor == 0)
        select_car(choice, !ready);
}

static void fit_text(char *line, uint32 width)
{
    for (char *p = line; *p; p++)
    {
        if (*p >= 'a' && *p <= 'z')
            *p -= 32;
        if (*p < 32 || *p > 95)
            *p = '?';
    }
    size_t n = strlen(line);
    while (n && hud_text_width(&small_font, line) > width)
    {
        line[--n] = 0;
    }
}

void online_line(uint32 y, sint32 selected, const char *format, ...)
{
    char line[100];
    va_list args;
    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    online_label(line, 160, y, selected);
}

void online_label(const char *text, uint32 x, uint32 y, sint32 selected)
{
    char safe[100];
    snprintf(safe, sizeof(safe), "%s", text);
    fit_text(safe, 304);
    text = safe;
    uint32 left = x - hud_text_width(&small_font, text) / 2;
    uint32 *ordering = online_menu ? &frame_render.draw->layers[1] : frame_render.draw->ordering;
    menu_draw_label_at(ordering, text, left, y, 0, selected ? 0 : 1, PADRdown, online_menu != 0, &small_font);
}

sint32 online_preview(void)
{
    return online_menu == CHARACTER;
}

const char *online_title(void)
{
    static const char *const prompts[] = {"", "DRIVER NAME", "ROOM NAME", "PASSWORD", "CHAT", "PASSWORD"};
    static const char *const pages[] = {"", "MULTIPLAYER", "SERVER SETTINGS", "LOBBY", "RESULTS", "MULTIPLAYER", "DRIVER"};
    return editing ? prompts[editing] : pages[online_menu];
}

static void column(uint32 x, uint32 y, uint32 width, sint32 selected, const char *text)
{
    char line[64];
    snprintf(line, sizeof(line), "%s", text);
    fit_text(line, width);
    menu_draw_label(line, x, y, 0, selected ? 0 : 1, PADRdown, selected, &small_font);
}

static void value_at(uint32 y, uint32 width, const char *text)
{
    char line[64];
    snprintf(line, sizeof(line), "%s", text);
    fit_text(line, width);
    hud_draw_text(line, &small_font, 300, y, &frame_render.draw->layers[1], 24, 1u, 1u);
}

static void recent_messages(uint32 bottom, uint32 limit)
{
    uint32 used = 0;
    for (uint32 i = 0; used < limit && i < lobby->chat_count; ++i)
    {
        const NET_SESSION_CHAT *msg = &lobby->chat[lobby->chat_count - 1 - i];
        char sender[9], first[34];
        snprintf(sender, sizeof(sender), "%.8s", msg->name);
        snprintf(first, sizeof(first), "%.32s", msg->text);
        fit_text(first, 200);
        const char *rest = msg->text + strlen(first);
        if (editing == MESSAGE && *rest && used + 1 < limit)
        {
            column(20, bottom - 12 * used, 280, 0, rest);
            ++used;
        }
        uint32 y = bottom - 12 * used++;
        column(20, y, 72, 0, sender);
        column(100, y, 200, 0, first);
    }
}

static void draw_editor(void)
{
    static const MENU_HELP send = {
        3, {{"i", "DELETE"}, {"p", "SEND"}, {"c", "BACK"}}
    };
    static const MENU_HELP done = {
        3, {{"i", "DELETE"}, {"p", "DONE"}, {"c", "BACK"}}
    };
    if (editing == MESSAGE)
        recent_messages(85, 5);
    char line[35];
    size_t length = strlen(entry);
    if (editing == PASSWORD || editing == JOIN_KEY)
        memset(line, '*', length);
    else
        memcpy(line, entry, length);
    line[length] = '_';
    line[length + 1] = 0;
    fit_text(line, 0xffff);
    const char *tail = line;
    while (*tail && hud_text_width(&small_font, tail) > 276)
    {
        ++tail;
    }
    online_line(editing == MESSAGE ? 103 : 82, 0, "%s", tail);
    for (uint32 i = 0; i < sizeof(alphabet) - 1; ++i)
    {
        char glyph[2] = {alphabet[i] == ' ' ? '_' : alphabet[i], 0};
        uint32 x = 52 + (i % 10) * 24;
        uint32 y = 124 + (i / 10) * 18;
        if (i == letter)
        {
            const char *key = glyph;
            menu_draw_choices_at(x, &frame_render.draw->layers[0], &small_font, y + 4, 1, &key, 0, 3);
        }
        else
            hud_draw_text(glyph, &small_font, x, y, &frame_render.draw->layers[1], 4);
    }
    if (xport_frame() < note_until)
        online_line(208, 0, "%s", note);
    else
        menu_draw_help(editing == MESSAGE ? &send : &done);
}

static void draw_options(void)
{
    static const char *const labels[] = {"ROOM NAME", "PASSWORD", "GAME TYPE", "WORLD", "PLAYERS", "FRAG LIMIT", "BOTS", "LATE JOIN"};
    static const char *const players[] = {"2", "3", "4", "5", "6", "7", "8"};
    char score[12];
    snprintf(score, sizeof(score), "%u", draft.score_limit);
    uint32 player_index = draft.maximum >= 2 && draft.maximum <= 8 ? draft.maximum - 2 : 0;
    const char *values[] = {title, *password ? "SET" : "NONE", rules[draft.stage / 8], stage_names[draft.stage % 8], players[player_index], fixed_option(5) ? "-" : score, menu_switch_labels[!!draft.fill_bots], menu_yes_no_labels[!!draft.join_in_progress]};
    for (uint32 i = 0; i < 8; ++i)
    {
        uint32 y = 42 + i * 17;
        column(20, y, 114, i == cursor, labels[i]);
        if (cursor != i || i < 2 || i == 5)
            value_at(y, 158, values[i]);
    }
    // use the same foreground choice box as new game and settings
    uint32 y = 46 + cursor * 17;
    uint32 *ordering = &frame_render.draw->layers[0];
    if (cursor == 2)
        menu_draw_choices(ordering, &small_font, y, RULES, rules, draft.stage / 8, 2);
    else if (cursor == 3)
        menu_draw_choices(ordering, &small_font, y, 8, stage_names, draft.stage % 8, 2);
    else if (cursor == 4)
        menu_draw_choices(ordering, &small_font, y, 7, players, player_index, 3);
    else if (cursor == 6)
        menu_draw_choices(ordering, &small_font, y, 2, menu_switch_labels, !!draft.fill_bots, 3);
    else if (cursor == 7)
        menu_draw_choices(ordering, &small_font, y, 2, menu_yes_no_labels, !!draft.join_in_progress, 3);
    online_line(183, cursor == 8, changing ? "ACCEPT CHANGES" : "CREATE SERVER");
    if (xport_frame() >= note_until && cursor >= 2 && cursor < 8)
        menu_draw_help(&menu_help[HELP_CHANGE_BACK]);
}

static void draw_browser(void)
{
    static const MENU_HELP browse = {
        2, {{"i", "REFRESH"}, {"c", "BACK"}}
    };
    uint32 count = browser_rows();
    column(20, 40, 260, cursor == 0, "CREATE SERVER");
    column(20, 57, 110, cursor == 1, "NAME");
    value_at(57, 168, nickname);
    uint32 first = cursor > 5 ? cursor - 5 : 0;
    for (uint32 i = first; i < count && i < first + 4; ++i)
    {
        const NET_SESSION_ROOM *r = rows[i].room;
        uint32 y = 82 + 30 * (i - first);
        char detail[56];
        snprintf(detail, sizeof(detail), "%.16s", r->directory.name);
        column(20, y, 188, cursor == i + 2, detail);
        snprintf(detail, sizeof(detail), "%s %u/%u", r->directory.protected_room ? "LOCKED" : "OPEN", r->directory.players, r->directory.maximum);
        value_at(y, 90, detail);
        if (r->compatible && r->settings.stage < 8 * RULES)
        {
            snprintf(detail, sizeof(detail), "%s  %s", rules[r->settings.stage / 8], stage_names[r->settings.stage % 8]);
            column(20, y + 12, 208, 0, detail);
            value_at(y + 12, 68, r->directory.playing ? "PLAYING" : "LOBBY");
        }
        else
            column(20, y + 12, 280, 0, "INCOMPATIBLE");
    }
    if (!count)
        online_line(118, 0, !nearby && *lobby->error ? "CANNOT LOAD ROOMS" : "NO ROOMS FOUND");
    if (xport_frame() >= note_until)
        menu_draw_help(&browse);
}

static void draw_lobby(void)
{
    static const MENU_HELP leave = {1, {{"c", "LEAVE ROOM"}}};
    static const MENU_HELP roster = {
        2, {{"j", "PLAYERS"}, {"c", "LEAVE ROOM"}}
    };
    const NET_SESSION_ROOM *r = &lobby->room;
    char text[56];
    uint32 first = roster_page && lobby->player_count > 4 ? 4 : 0;
    snprintf(text, sizeof(text), "%.20s", r->directory.name);
    column(20, 34, 214, 0, text);
    snprintf(text, sizeof(text), "%u/%u", lobby->player_count, r->settings.maximum);
    value_at(34, 60, text);
    column(20, 47, 134, 0, rules[r->settings.stage / 8]);
    value_at(47, 136, stage_names[r->settings.stage % 8]);
    for (uint32 i = first; i < lobby->player_count && i < first + 4; ++i)
    {
        const NET_SESSION_PLAYER *p = &lobby->players[i];
        uint32 y = 65 + 12 * (i - first);
        snprintf(text, sizeof(text), "%s%.9s", p->token == r->directory.host ? "*" : "", p->name);
        column(20, y, 98, 0, text);
        column(126, y, 100, 0, p->choice < 14 ? vehicle_names[p->choice] : "...");
        value_at(y, 68, r->directory.playing && !lobby->finished ? (net_session_player_loaded(room, p->token) ? "LOADED" : "LOADING") : p->ready ? "READY" : "WAIT");
    }
    online_line(149, cursor == 0, is_owner() ? "START GAME" : ready ? "NOT READY" : "READY");
    online_line(162, cursor == 1, "CHANGE DRIVER");
    online_line(175, cursor == 2, "CHAT");
    if (is_owner())
        online_line(188, cursor == 3, "SETTINGS");
    if (xport_frame() < note_until)
        online_line(208, 0, "%s", note);
    else if (*lobby->error)
        online_line(208, 0, "CHECK ROOM CONNECTION");
    else
        menu_draw_help(lobby->player_count > 4 ? &roster : &leave);
    recent_messages(132, 2);
}

void online_draw(void)
{
    if (!room)
    {
        online_line(100, 1, "CONNECTION FAILED");
        return;
    }
    if (online_menu == CHARACTER)
    {
        if (!preview_active || preview >= match_settings.registry.count)
            return;
        FRAME_PACKETS *draw = frame_render.draw;
        MENU_PACKETS *packets = &draw->menu;
        uint32 saved = menu_settings.vehicle_types[menu_controller];
        menu_settings.vehicle_types[menu_controller] = preview;
        menu_draw_player_vehicle(0, 199);
        menu_settings.vehicle_types[menu_controller] = saved;
        AddPrim(draw->ordering, &packets->dividers[0]);
        AddPrim(draw->ordering, &packets->dividers[1]);
        AddPrim(draw->ordering, &packets->divider_mode);
        AddPrim(draw->ordering, &packets->portrait);
        AddPrim(draw->ordering, &packets->portrait_mode);
        return;
    }
    if (editing)
    {
        draw_editor();
        return;
    }
    if (online_menu == BROWSE)
    {
        if (creating || joining)
        {
            online_line(104, 0, creating ? "CREATING ROOM" : "JOINING ROOM");
            return;
        }
        draw_browser();
    }
    else if (online_menu == OPTIONS)
        draw_options();
    else if (online_menu == LOBBY)
    {
        draw_lobby();
        return;
    }
    else if (online_menu == RESULTS)
    {
        const NET_SESSION_STANDINGS *s = &lobby->standings;
        online_line(34, 1, "WINNER   %s", s->names[s->winner]);
        for (uint32 i = 0; i < 8; i++)
        {
            if (s->names[i][0])
                online_line(52 + i * 16, i == s->winner, "%s    %d", s->names[i], s->scores[i]);
        }
        online_line(200, 1, "LOBBY");
    }
    else
        online_line(100, 1, "LEAVING ROOM");
    if (xport_frame() < note_until)
        online_line(208, 0, "%s", note);
}
#endif
