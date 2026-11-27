/* Difficulty Tweaks 1.0: harder Burnout 3, in World Tour, Single Events and split screen.
 *
 * Covered events: Races (Face-Offs included), Eliminators, Burning Laps and Road Rage, for one player, and the split
 * screen Race and Road Rage for two (CB3Offline2PRaceLogic, CB3Offline2PRoadRageLogic). Each player has their own
 * count, damage, HUD and signs. Crash events, online play and Time Attack's own logic aside, nothing else changes.
 *
 * Wreck Limit (Off, Wreckless, 1, 2, 3; default 2): how many wrecks a player survives; the next one takes them out.
 * With 1 or more, the wreck that leaves the player on the last life sets the car to Damage Critical.
 *   - Road Rage: health is the game's own until the last life; then Damage Critical (5 %), set after the game's own
 *     crash handling. Out: health 0 just before the game's kill check (OnPreCrashReset 0x0038CA60), so the game's
 *     own wrecked ending runs. Medals never touched.
 *   - Eliminator: out is the game's own elimination (func_0038BB70(logic, car)). Medals never touched.
 *   - Race, Burning Lap: out is CB3RaceCar::SetFinished 0x00151780(car, 2), no place, no lap time; in a one-player
 *     event no medal either (the results page's handlers write the medal to +0xC4 / +0xC8, 3 none; the mod writes 3
 *     after them).
 * Counting: CB3OfflineSingleRaceLogic::OnCrashStart 0x00389AB0 (Races, Eliminators), CB3PlayerCar::StartCrashing
 * 0x001507D0 (Burning Laps), OnPreCrashReset (Road Rage). Split screen: the same functions, if the two-player logics
 * use them (they derive from the one-player ones); being taken down is a wreck too.
 *
 * Visual/Functional Damage (Off, Visual, Functional) and Damage Severity (Light, Vanilla, Heavy, Severe), in Races,
 * Eliminators and Burning Laps; health never changed before a player's first wreck (Functional hits aside).
 *   Off: untouched. Visual: health set after each wreck:
 *     Light   untouched until the last life; then 94 % (cracked glass) and the DAMAGE CRITICAL sign.
 *     Vanilla the first wreck 94 %, the ones after it 89 % (a panel off); the last life 50 % and the sign.
 *     Heavy   by lives left: 94 % first, the last life 5 % (the game's Damage Critical), evenly in between.
 *     Severe  as Heavy, the first wreck 85 %.
 *     No Wreck Limit: Light none, Vanilla 94 / 89 %, Heavy / Severe 30 points less a wreck, down to 5 %.
 *     The bodywork follows health through func_00395A40 (Road Rage's damage looks), every VBlank, in the event the
 *     damage happened in, once its race clock has started.
 *   Functional (Races and Eliminators; Burning Laps use Visual): the game's own Road Rage damage
 *   (CB3StageLogic::DamageRaceCar 0x00395FC0) at wrecks and rival hits (the logic's OnRaceCarCollision,
 *   func_00389830, its type turned into a damage type as Road Rage's handler does). By severity: Light rival hits at
 *   half; Vanilla the game's; Heavy the mod's (slams 6 %, wrecks 20 %, wall grinding 0.5 %/s); Severe Heavy plus bumps
 *   2 %, contact 0.5 %/s, wall grinding 1 %/s. Health stays at 5 % or more while wrecks are left; Damage Critical
 *   reached by damage puts the player on the last life; the last life sets 5 %. No Wreck Limit: a crash at Damage
 *   Critical takes the player out.
 * Severity Apply to Road Rage (Off / On): Road Rage's own damage to players follows Damage Severity (the game's wreck
 *   rules kept: under 10 % a wreck takes all that is left; one that would take more leaves 1 %).
 * Wall Grind Drains Boost (Off, Light, Standard): riding a wall (contact on every frame for 0.25 s, at 50 mph or more)
 *   costs boost at half or all of the bar's own boost rate. Wall contact: CB3RaceCarPhysics::DoDrivingWorldCollision
 *   0x001C5430; the drains once a frame in CB3Burn::Update 0x0014E3A0.
 * Health HUD (Off, Simple, Detailed): health, and wrecks left with a Wreck Limit set, at the upper right of each
 *   player's view; Detailed adds the damage numbers. Debug Mode (Off, Log Only, Log + HUD).
 * The DAMAGE CRITICAL sign: the game's sign system, SHUNT!'s victim style (event 0x59), on the player's own bonus,
 *   its text the mod's only while the waiting event carries the stamp the mod's raise left.
 *
 * Determinism: guest memory and the game's own functions from hooks on the game's thread; replays play back exactly. */
#include "b3mod_api.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ---- the game ---- */
#define CRASH_START          0x00389AB0u
#define RR_PRE_CRASH_RESET   0x0038CA60u
#define ELIMINATE_CAR        0x0038BB70u
#define SET_FINISHED         0x00151780u
#define BURN_PREPARE         0x0014E500u
#define PLAYER_START_CRASH   0x001507D0u
#define APPLY_DAMAGE_LOOKS   0x00395A40u
#define ON_CAR_COLLISION     0x00389830u
#define RR_CAR_COLLISION     0x0038C6B0u
#define DAMAGE_RACE_CAR      0x00395FC0u
#define WALL_COLLISION       0x001C5430u
#define BURN_UPDATE          0x0014E3A0u
#define ON_EVENT             0x00368EF0u
#define UPDATE_MESSAGE       0x003D8280u
#define GET_STRING           0x00271A00u
#define G_GAME_STATE         0x0051BA88u
#define OFF_STAGE_LOGIC      0x1B4u
#define G_PLAYERS            0x0064D3A0u
#define G_FRAME_TIME         0x0052267Cu
#define VT_RACE              0x004DE980u
#define VT_ELIMINATOR        0x004DECE0u
#define VT_ROAD_RAGE         0x004DEE00u
#define VT_BURNING_LAP       0x004DEBC0u
#define VT_RACE_2P           0x004DFB80u
#define VT_ROAD_RAGE_2P      0x004DF660u
#define CARS_BASE            0x00522660u
#define PLAYER_STRIDE        0x27D0u
#define PLAYER_CAR_OFF       0x12AD50u
#define PHYS_CAR             0x13F4u
#define CAR_SPEED            0x54u
#define CAR_RACE_TIME        0x10CCu
#define CAR_SCORE            0x10C0u
#define CAR_BURN             0x118Cu
#define CAR_HEALTH           0x16B4u
#define CAR_LIVES            0x16B8u
#define CAR_CRASHING         0x18EAu
#define BURN_BOOST           0x38u
#define BURN_RATE            0x40u
#define SCORE_BONUS          0x124u
#define SCORE_PENDING_EVENT  0x254u
#define SCORE_SIGN_STAMP     0x25Cu
#define MESSAGE_SCORE        0x24u
#define FINISH_OUT           2
#define RESULT_MEDAL         0xC4u
#define RESULT_MEDAL_2       0xC8u
#define RESULT_NONE          3
#define DAMAGE_CRASH         8
#define SIGN_EVENT           0x59u      /* SHUNT! done to you: the victim style (kind 9) */
static const uint32_t kResultHandlers[] = {0x00430ED0u, 0x00430C10u, 0x00430E30u, 0x00430A40u, 0x00430840u, 0x00430720u,
                                           0x00430570u, 0x0042FDC0u, 0x00430210u, 0x0042FCE0u, 0x00430000u, 0x0042FE90u};

/* ---- the mod's values ---- */
#define MAX_PLAYERS          2
#define HEALTH_CRITICAL      0.05f
#define HEALTH_LIGHT         0.94f
#define HEALTH_MEDIUM_MORE   0.89f
#define HEALTH_MEDIUM_LAST   0.50f
#define HEALTH_SEVERE_FIRST  0.85f
#define CRITICAL_THRESHOLD   0.10f
#define VISUAL_STEP_NO_LIMIT 0.30f
#define OWN_WRECK_DAMAGE     0.20f
#define RR_DAMAGE_LOW        0.10f
#define RR_DAMAGE_LEAVE      0.01f
#define WALL_GRIND_SECONDS   0.25f
#define WALL_MIN_MPH         50.0f
#define MPS_TO_MPH           2.236936331f
#define NEW_EVENT_GAP        120u
static const float kOwnDamage[2][7] = {
    {0.06f, 0.06f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},          /* Heavy */
    {0.06f, 0.06f, 0.02f, 0.02f, 0.005f, 0.005f, 0.0f},    /* Severe */
};
static const float kWallHealthPerS[2] = {0.005f, 0.01f};   /* Heavy, Severe */
static const int kDamageType[7] = {-1, 5, 4, 2, 3, 0, 1};  /* collision type -> damage type, as Road Rage's handler */

enum { MODE_OTHER, MODE_RACE, MODE_ELIMINATOR, MODE_ROAD_RAGE, MODE_BURNING_LAP };
static const char* const kModeName[] = {"", "Race", "Eliminator", "Road Rage", "Burning Lap"};
enum { SHOW_LIGHT, SHOW_MEDIUM, SHOW_HEAVY, SHOW_SEVERE };      /* Visual: the severity as a level */
enum { DMG_OFF, DMG_VISUAL, DMG_FUNCTIONAL };
enum { SEV_LIGHT, SEV_VANILLA, SEV_HEAVY, SEV_SEVERE };
enum { BOOST_DRAIN_OFF, BOOST_DRAIN_LIGHT, BOOST_DRAIN_STANDARD };
enum { HUD_OFF, HUD_SIMPLE, HUD_DETAILED };
enum { WRECK_LIVES_LEFT, WRECK_LAST_LIFE, WRECK_OUT };
#define LIMIT_OFF -1

/* ---- state, per player ---- */
#define TOAST_STALE_SECONDS  3
#define TOAST_QUEUE          4
#define TOAST_BUFFERS        2
#define TOAST_CHARS          23
#define NUMBERS_MAX          6
#define NUMBER_LIFE          120u
#define NUMBER_FADE          40u
#define NUMBER_JOIN          24u
typedef struct {
    int wrecks, out, warn_pending, wall_touch;
    float wall_time, track_h;
    struct { char label[12]; float points; uint64_t last; } numbers[NUMBERS_MAX];
    int numbers_count;
    struct { char text[TOAST_CHARS + 1]; uint64_t vblank; } toast_queue[TOAST_QUEUE];
    int toast_queued, toast_current, toast_current_drawn, toast_next_buffer;
    uint32_t toast_current_text, toast_current_stamp;
    char toast_current_words[TOAST_CHARS + 1];
    uint64_t toast_current_vblank;
} Player;

static const B3ModApi* api;
static B3ModSelf* self;
static Player pl[MAX_PLAYERS];
static int no_medal_pending;           /* one player went out of a Race / Burning Lap: no medal on its results */
static uint32_t looks_logic;           /* the event whose damage the bodywork shows; 0 none */
static uint64_t last_prepare;
static uint32_t toast_buffers;         /* MAX_PLAYERS x TOAST_BUFFERS UTF-16 texts, the mod's guest memory */
static int toast_drawing = -1;         /* the player whose sign UpdateMessage is drawing; -1 none */
static int in_own_call;

/* ---- helpers ---- */
static int rd(uint32_t a, void* v) { return api->read(self, a, v, 4); }
static int wr(uint32_t a, const void* v) { return api->write(self, a, v, 4); }

static uint64_t call2(uint32_t fn, uint32_t a0, uint32_t a1, int* ok) {
    B3ModRegs r;
    B3ModResult res;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = a0;
    r.gpr[1] = a1;
    *ok = api->call(self, fn, &r, &res);
    return res.v0;
}

static uint32_t car_of(int p) { return CARS_BASE + (uint32_t)p * PLAYER_STRIDE + PLAYER_CAR_OFF; }

static int players(void) {
    int32_t n = 0;
    if (!rd(G_PLAYERS, &n) || n < 1 || n > MAX_PLAYERS) return 0;
    return n;
}

/* the human player a car is, or -1 */
static int player_of(uint32_t car) {
    int p, n = players();
    for (p = 0; p < n; ++p) if (car == car_of(p)) return p;
    return -1;
}

static int player_of_burn(uint32_t burn) {
    int p, n = players();
    for (p = 0; p < n; ++p) if (burn == car_of(p) + CAR_BURN) return p;
    return -1;
}

static float health_of(int p) { float h = 1.0f; rd(car_of(p) + CAR_HEALTH, &h); return h; }
static void set_health(int p, float h) { wr(car_of(p) + CAR_HEALTH, &h); }

static int allowed(void) {
    int i = api->get_setting(self, "wreck_limit_v2");
    if (i <= 0 || i > 4) return LIMIT_OFF;
    return i - 1;
}

static int severity(void) {
    int v = api->get_setting(self, "damage_severity");
    return v >= SEV_LIGHT && v <= SEV_SEVERE ? v : SEV_VANILLA;
}

static int damage_mode(int mode) {
    int d = api->get_setting(self, "damage_mode");
    if (d < DMG_OFF || d > DMG_FUNCTIONAL) d = DMG_VISUAL;
    if (d == DMG_FUNCTIONAL && mode == MODE_BURNING_LAP) d = DMG_VISUAL;   /* no rivals there */
    return d;
}

static int rr_severity(void) { return api->get_setting(self, "severity_rr") == 1; }

/* ---- the log, and its HUD copy ---- */
#define HUD_LINES 6
#define HUD_CHARS 72
static char hud_text[HUD_LINES][HUD_CHARS + 1];
static uint64_t hud_when[HUD_LINES];
static int hud_next;

static int debug_mode(void) { return api->get_setting(self, "debug_mode_v3"); }

static void hud_push(const char* text) {
    char* o = hud_text[hud_next];
    int n = 0;
    for (; *text && n < HUD_CHARS; ++text) {
        char c = *text;
        if (c >= 'a' && c <= 'z') c = (char)(c - 32);
        else if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '+' || c == '-' || c == '/' || c == '.' ||
                   c == ':' || c == ';')) c = c == ',' ? ';' : ' ';
        o[n++] = c;
    }
    o[n] = 0;
    hud_when[hud_next] = api->vblank();
    hud_next = (hud_next + 1) % HUD_LINES;
}

static void say(const char* text) {
    int d = debug_mode();
    if (d == 1 || d == 2) api->log(self, B3MOD_LOG_INFO, text);
    if (d == 2) hud_push(text);
}

static void log_draw(void* user) {
    uint64_t now = api->vblank();
    int k, shown = 0;
    float y = 60.0f;
    (void)user;
    if (debug_mode() != 2) return;
    for (k = 0; k < HUD_LINES; ++k) if (hud_when[k] && now - hud_when[k] < 480u) shown++;
    if (!shown) return;
    api->quad(self, 0.0f, y - 4.0f, 452.0f, 9.0f * (float)shown + 6.0f, B3MOD_RGBA(0, 0, 0, 110), 0);
    for (k = 0; k < HUD_LINES; ++k) {
        int i = (hud_next + k) % HUD_LINES;
        if (!hud_when[i] || now - hud_when[i] >= 480u) continue;
        api->text(self, 4.0f, y, 6.0f, B3MOD_RGBA(255, 255, 255, 235), hud_text[i]);
        y += 9.0f;
    }
}

/* "P2: " in split screen, nothing for one player */
static const char* who(int p) { return players() > 1 ? (p ? "P2: " : "P1: ") : ""; }

/* ---- the event, found once it runs, kept until the next set-up ---- */
static int cache_ok, cache_mode;
static uint32_t cache_logic;

static int event_mode_uncached(uint32_t* logic) {
    uint32_t state = 0, vt = 0;
    int n = players();
    *logic = 0;
    if (n == 0) return MODE_OTHER;
    if (!rd(G_GAME_STATE, &state) || !state || !rd(state + OFF_STAGE_LOGIC, logic) || !*logic || !rd(*logic, &vt))
        return MODE_OTHER;
    if (n == 1) {
        if (vt == VT_RACE) return MODE_RACE;
        if (vt == VT_ELIMINATOR) return MODE_ELIMINATOR;
        if (vt == VT_ROAD_RAGE) return MODE_ROAD_RAGE;
        if (vt == VT_BURNING_LAP) return MODE_BURNING_LAP;
    } else {
        if (vt == VT_RACE_2P) return MODE_RACE;
        if (vt == VT_ROAD_RAGE_2P) return MODE_ROAD_RAGE;
    }
    return MODE_OTHER;
}

static int event_mode(uint32_t* logic) {
    float t = 0.0f;
    if (cache_ok) {                                /* still the same stage logic? (two reads; else found again) */
        uint32_t state = 0, now = 0;
        if (rd(G_GAME_STATE, &state) && state && rd(state + OFF_STAGE_LOGIC, &now) && now == cache_logic) {
            *logic = cache_logic;
            return cache_mode;
        }
        cache_ok = 0;
    }
    cache_mode = event_mode_uncached(&cache_logic);
    *logic = cache_logic;
    if (rd(car_of(0) + CAR_RACE_TIME, &t) && t > 0.0f) cache_ok = 1;
    return cache_mode;
}

/* ---- wrecks ---- */
static int count_wreck(int p) {
    int n = allowed();
    pl[p].wrecks++;
    if (n == LIMIT_OFF) return WRECK_LIVES_LEFT;
    if (pl[p].wrecks > n) { pl[p].out = 1; return WRECK_OUT; }
    return pl[p].wrecks == n ? WRECK_LAST_LIFE : WRECK_LIVES_LEFT;
}

static void say_wreck(int p, int mode, int what) {
    char line[160];
    int n = allowed();
    if (what == WRECK_OUT)
        snprintf(line, sizeof line, "%sWreck %d in a %s (%d survivable): out", who(p), pl[p].wrecks, kModeName[mode], n);
    else if (what == WRECK_LAST_LIFE)
        snprintf(line, sizeof line, "%sWreck %d in a %s: last life, Damage Critical%s", who(p), pl[p].wrecks,
                 kModeName[mode], mode == MODE_ROAD_RAGE ? "" : damage_mode(mode) == DMG_OFF ? " (not shown: damage Off)"
                 : damage_mode(mode) == DMG_FUNCTIONAL ? " (the game's own)" : " (shown)");
    else if (n == LIMIT_OFF)
        snprintf(line, sizeof line, "%sWreck %d in a %s (no Wreck Limit)", who(p), pl[p].wrecks, kModeName[mode]);
    else
        snprintf(line, sizeof line, "%sWreck %d in a %s: %d more survivable", who(p), pl[p].wrecks, kModeName[mode],
                 n - pl[p].wrecks);
    say(line);
}

/* ---- damage numbers ---- */
static void note_damage(int p, const char* label, float points) {
    Player* q = &pl[p];
    uint64_t now = api->vblank();
    int k;
    if (points < 0.05f) return;
    for (k = 0; k < q->numbers_count; ++k)
        if (strcmp(q->numbers[k].label, label) == 0 && now - q->numbers[k].last <= NUMBER_JOIN) {
            q->numbers[k].points += points;
            q->numbers[k].last = now;
            return;
        }
    if (q->numbers_count == NUMBERS_MAX) {
        for (k = 1; k < NUMBERS_MAX; ++k) q->numbers[k - 1] = q->numbers[k];
        q->numbers_count--;
    }
    snprintf(q->numbers[q->numbers_count].label, sizeof q->numbers[0].label, "%s", label);
    q->numbers[q->numbers_count].points = points;
    q->numbers[q->numbers_count].last = now;
    q->numbers_count++;
}

static void track_begin(int p) { pl[p].track_h = health_of(p); }
static void track_end(int p, const char* label) {
    float now = health_of(p);
    if (pl[p].track_h > now) note_damage(p, label, (pl[p].track_h - now) * 100.0f);
}

static const char* hit_label(int d) { return d <= 1 ? "SLAM" : d <= 3 ? "BUMP" : d <= 6 ? "CONTACT" : "WRECK"; }

/* ---- the DAMAGE CRITICAL sign ---- */
static uint32_t player_score(int p) { return car_of(p) + CAR_SCORE; }

static void toast_show(int p, const char* words) {
    Player* q = &pl[p];
    int k;
    if (!toast_buffers) return;
    if (q->toast_queued == TOAST_QUEUE) {
        for (k = 1; k < TOAST_QUEUE; ++k) q->toast_queue[k - 1] = q->toast_queue[k];
        q->toast_queued--;
    }
    snprintf(q->toast_queue[q->toast_queued].text, sizeof q->toast_queue[0].text, "%s", words);
    q->toast_queue[q->toast_queued].vblank = api->vblank();
    q->toast_queued++;
}

static void toast_pop(Player* q) {
    int k;
    for (k = 1; k < q->toast_queued; ++k) q->toast_queue[k - 1] = q->toast_queue[k];
    if (q->toast_queued) q->toast_queued--;
}

static int toast_raise(int p) {
    B3ModRegs r;
    B3ModResult res;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = player_score(p) + SCORE_BONUS;
    r.gpr[1] = SIGN_EVENT;
    return api->call(self, ON_EVENT, &r, &res) && (res.v0 & 0xFF) != 0;
}

static int toast_is_ours(int p) {
    uint32_t event = 0, stamp = 0;
    return pl[p].toast_current && rd(player_score(p) + SCORE_PENDING_EVENT, &event) && event == SIGN_EVENT &&
           rd(player_score(p) + SCORE_SIGN_STAMP, &stamp) && stamp == pl[p].toast_current_stamp;
}

static void toast_pump_player(int p) {
    Player* q = &pl[p];
    uint64_t now = api->vblank();
    if (q->toast_current && !toast_is_ours(p)) {
        if (!q->toast_current_drawn && now - q->toast_current_vblank <= (uint64_t)TOAST_STALE_SECONDS * 60u &&
            q->toast_queued < TOAST_QUEUE) {       /* pushed aside before it was drawn: again, first */
            int k;
            for (k = q->toast_queued; k > 0; --k) q->toast_queue[k] = q->toast_queue[k - 1];
            snprintf(q->toast_queue[0].text, sizeof q->toast_queue[0].text, "%s", q->toast_current_words);
            q->toast_queue[0].vblank = q->toast_current_vblank;
            q->toast_queued++;
        }
        q->toast_current = 0;
    }
    while (q->toast_queued && now - q->toast_queue[0].vblank > (uint64_t)TOAST_STALE_SECONDS * 60u) toast_pop(q);
    if (q->toast_current || !q->toast_queued || !toast_buffers) return;
    {
        uint32_t text = toast_buffers + ((uint32_t)p * TOAST_BUFFERS + (uint32_t)q->toast_next_buffer) *
                                        (TOAST_CHARS + 1) * 2u;
        uint16_t utf16[TOAST_CHARS + 1];
        uint32_t waiting = 0;
        int i;
        for (i = 0; i < TOAST_CHARS && q->toast_queue[0].text[i]; ++i)
            utf16[i] = (uint16_t)(unsigned char)q->toast_queue[0].text[i];
        utf16[i] = 0;
        if (rd(player_score(p) + SCORE_PENDING_EVENT, &waiting) && waiting != 0) return;   /* never over another */
        if (!toast_raise(p)) return;
        api->write(self, text, utf16, (uint32_t)(i + 1) * 2u);
        q->toast_next_buffer = (q->toast_next_buffer + 1) % TOAST_BUFFERS;
        q->toast_current = 1;
        q->toast_current_text = text;
        q->toast_current_drawn = 0;
        q->toast_current_vblank = q->toast_queue[0].vblank;
        snprintf(q->toast_current_words, sizeof q->toast_current_words, "%s", q->toast_queue[0].text);
        rd(player_score(p) + SCORE_SIGN_STAMP, &q->toast_current_stamp);
        toast_pop(q);
    }
}

static void toast_pump(void* user) {
    int p, n = players();
    (void)user;
    for (p = 0; p < n; ++p) toast_pump_player(p);
}

/* CB3HUDPrimaryMessage::UpdateMessage: a player's sign drawn with the mod's text */
static void update_message(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t score = 0;
    int p, n = players();
    (void)user;
    if (rd((uint32_t)regs->gpr[0] + MESSAGE_SCORE, &score))
        for (p = 0; p < n; ++p)
            if (score == player_score(p) && toast_is_ours(p)) {
                toast_drawing = p;
                api->next(ctx, regs, result);
                toast_drawing = -1;
                if (!toast_is_ours(p)) pl[p].toast_current_drawn = 1;
                return;
            }
    api->next(ctx, regs, result);
}

static void get_string(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    (void)user;
    if (toast_drawing >= 0) { result->v0 = pl[toast_drawing].toast_current_text; return; }
    api->next(ctx, regs, result);
}

/* ---- health ---- */

/* damage brought a player to Damage Critical while wrecks were left: the last life now */
static void critical_to_last_life(int p) {
    int n = allowed();
    char line[128];
    if (pl[p].out || n == LIMIT_OFF || pl[p].wrecks >= n || health_of(p) >= CRITICAL_THRESHOLD) return;
    snprintf(line, sizeof line, "%sDamage Critical from damage at wreck %d of %d survivable: %d wreck%s taken away, "
             "last life", who(p), pl[p].wrecks, n, n - pl[p].wrecks, n - pl[p].wrecks == 1 ? "" : "s");
    say(line);
    pl[p].wrecks = n;
}

/* the game's own damage to a player (Light / Vanilla Functional), floored at 5 % unless out */
static void game_damage(int p, uint32_t logic, uint32_t other, int type, float times) {
    B3ModRegs r;
    B3ModResult res;
    float before = health_of(p), h;
    memset(&r, 0, sizeof r);
    memset(&res, 0, sizeof res);
    r.gpr[0] = logic;
    r.gpr[1] = car_of(p);
    r.gpr[2] = other;
    r.gpr[3] = (uint64_t)type;
    in_own_call = 1;
    api->call(self, DAMAGE_RACE_CAR, &r, &res);
    in_own_call = 0;
    h = health_of(p);
    if (times != 1.0f && h < before) h = before - (before - h) * times;
    if (h < HEALTH_CRITICAL && !pl[p].out) h = HEALTH_CRITICAL;
    if (h < 0.0f) h = 0.0f;
    set_health(p, h);
    looks_logic = logic;
    critical_to_last_life(p);
}

/* the mod's own health loss (Heavy / Severe, wall grinding), floored at 5 % unless out */
static void own_damage(int p, uint32_t logic, float loss) {
    float h = health_of(p);
    if (loss <= 0.0f) return;
    h -= loss;
    if (h < HEALTH_CRITICAL && !pl[p].out) h = HEALTH_CRITICAL;
    if (h < 0.0f) h = 0.0f;
    set_health(p, h);
    looks_logic = logic;
    critical_to_last_life(p);
}

/* Visual: health after a wreck that is not out, by severity */
static void visual_health(int p, uint32_t logic, int what) {
    int show = severity(), n = allowed(), last = what == WRECK_LAST_LIFE, w = pl[p].wrecks;
    float h;
    if (show == SHOW_LIGHT) {
        if (!last) return;
        h = HEALTH_LIGHT;
    } else if (show == SHOW_MEDIUM) {
        h = last ? HEALTH_MEDIUM_LAST : w == 1 ? HEALTH_LIGHT : HEALTH_MEDIUM_MORE;
    } else {
        float first = show == SHOW_SEVERE ? HEALTH_SEVERE_FIRST : HEALTH_LIGHT;
        if (n == LIMIT_OFF) {
            h = first - VISUAL_STEP_NO_LIMIT * (float)(w - 1);
            if (h < HEALTH_CRITICAL) h = HEALTH_CRITICAL;
        } else {
            h = last || n <= 1 ? HEALTH_CRITICAL : first - (first - HEALTH_CRITICAL) * (float)(w - 1) / (float)(n - 1);
        }
    }
    if (last && show < SHOW_HEAVY) pl[p].warn_pending = 1;   /* the DAMAGE CRITICAL sign, once the car drives */
    set_health(p, h);
    looks_logic = logic;
}

/* a wreck that is not out, in a Race / Eliminator / Burning Lap */
static void wreck_damage(int p, int mode, uint32_t logic, int what) {
    int d = damage_mode(mode);
    if (d == DMG_OFF) return;
    if (d == DMG_VISUAL) { visual_health(p, logic, what); return; }
    if (what == WRECK_LAST_LIFE) { set_health(p, HEALTH_CRITICAL); looks_logic = logic; return; }
    if (severity() >= SEV_HEAVY) own_damage(p, logic, OWN_WRECK_DAMAGE);
    else game_damage(p, logic, 0, DAMAGE_CRASH, 1.0f);
}

/* every VBlank: the bodywork follows health, and the DAMAGE CRITICAL sign once a car drives again */
static void damage_looks(void* user) {
    uint32_t logic = 0;
    float t = 0.0f;
    int mode, ok, p, n = players();
    (void)user;
    if (!looks_logic) return;
    mode = event_mode(&logic);
    if (logic != looks_logic) {                    /* another event now: stop for good */
        looks_logic = 0;
        for (p = 0; p < MAX_PLAYERS; ++p) pl[p].warn_pending = 0;
        return;
    }
    if (mode != MODE_RACE && mode != MODE_ELIMINATOR && mode != MODE_BURNING_LAP) return;
    if (!rd(car_of(0) + CAR_RACE_TIME, &t) || t < 1.0f) return;
    for (p = 0; p < n; ++p)
        if (pl[p].warn_pending) {
            uint8_t crashing = 1;
            if (api->read(self, car_of(p) + CAR_CRASHING, &crashing, 1) && !crashing) {
                toast_show(p, "DAMAGE CRITICAL");
                pl[p].warn_pending = 0;
            }
        }
    call2(APPLY_DAMAGE_LOOKS, logic, 0, &ok);
}

/* ---- the Health HUD ---- */
static float stroke_width(const char* t, float size) {
    static const float kW[26] = {0.68f, 0.56f, 0.6f, 0.6f, 0.52f, 0.5f, 0.64f, 0.6f, 0.0f, 0.48f, 0.6f, 0.48f, 0.76f,
                                 0.62f, 0.7f, 0.56f, 0.7f, 0.6f, 0.58f, 0.6f, 0.6f, 0.66f, 0.9f, 0.62f, 0.64f, 0.58f};
    float w = 0.0f;
    int n = 0;
    for (; *t; ++t, ++n) {
        char c = *t;
        w += (c >= 'A' && c <= 'Z' ? kW[c - 'A'] : c >= '0' && c <= '9' ? 0.56f : c == ' ' ? 0.35f : 0.3f) * size;
        if (n) w += 0.40f * size;
    }
    return w;
}

static int hud_level(void) {
    int v = api->get_setting(self, "health_hud_v2");
    if (debug_mode() == 2) return HUD_DETAILED;
    return v >= HUD_OFF && v <= HUD_DETAILED ? v : HUD_OFF;
}

static void health_hud_player(int p, float top) {
    char l1[32], l2[32];
    const float right = 632.0f, size = 7.0f;
    float h = health_of(p), y;
    int n = allowed(), lines = n == LIMIT_OFF ? 1 : 2, left = 0, k;
    uint64_t vnow = api->vblank();
    snprintf(l1, sizeof l1, "HEALTH %d", (int)(h * 100.0f + 0.5f));
    api->quad(self, right - 96.0f, top, 100.0f, lines == 2 ? 24.0f : 13.0f, B3MOD_RGBA(0, 0, 0, 110), 0);
    api->text(self, right - stroke_width(l1, size), top + 3.0f, size,
              h < CRITICAL_THRESHOLD ? B3MOD_RGBA(255, 70, 60, 240) : B3MOD_RGBA(255, 255, 255, 240), l1);
    if (lines == 2) {                              /* the wrecks line: only with a Wreck Limit set */
        left = n + 1 - pl[p].wrecks;
        if (pl[p].out || left <= 0) snprintf(l2, sizeof l2, "OUT");
        else if (left == 1) snprintf(l2, sizeof l2, "LAST LIFE");
        else snprintf(l2, sizeof l2, "WRECKS LEFT %d", left - 1);
        api->text(self, right - stroke_width(l2, size), top + 14.0f, size,
                  left <= 1 ? B3MOD_RGBA(255, 200, 60, 240) : B3MOD_RGBA(255, 255, 255, 240), l2);
    }
    if (hud_level() != HUD_DETAILED) return;
    y = top + (lines == 2 ? 28.0f : 17.0f);
    for (k = pl[p].numbers_count - 1; k >= 0; --k) {
        char text[32], amount[16];
        uint64_t age = vnow - pl[p].numbers[k].last;
        unsigned alpha = 235;
        if (age >= NUMBER_LIFE) continue;
        if (age > NUMBER_LIFE - NUMBER_FADE) alpha = (unsigned)(235u * (NUMBER_LIFE - age) / NUMBER_FADE);
        if (pl[p].numbers[k].points >= 1.0f) snprintf(amount, sizeof amount, "-%d", (int)(pl[p].numbers[k].points + 0.5f));
        else snprintf(amount, sizeof amount, "-%.1f", (double)pl[p].numbers[k].points);
        snprintf(text, sizeof text, "%s %s", pl[p].numbers[k].label, amount);
        api->text(self, right - stroke_width(text, 6.0f), y, 6.0f, B3MOD_RGBA(255, 120, 95, alpha), text);
        y += 9.0f;
    }
}

static void health_hud(void* user) {
    uint32_t logic = 0;
    float t = 0.0f;
    int n;
    (void)user;
    if (hud_level() == HUD_OFF || event_mode(&logic) == MODE_OTHER) return;
    if (!rd(car_of(0) + CAR_RACE_TIME, &t) || t <= 0.0f) return;
    n = players();
    if (n == 1) health_hud_player(0, 52.0f);
    else { health_hud_player(0, 20.0f); health_hud_player(1, 244.0f); }   /* split screen: top and bottom views */
}

/* ---- Debug Mode, once a session: the game's Road Rage damage values ---- */
static int dumped_damage;
static void dump_damage_values(void) {
    static const char* const kType[9] = {"hit (once)", "hit (once)", "hit (once)", "hit (once)", "contact (per s)",
                                          "contact (per s)", "contact (per s)", "wreck: taken down", "wreck: own crash"};
    float table[9], low = 0.0f, floor_left = 0.0f;
    char line[160];
    int k;
    if (dumped_damage || (debug_mode() != 1 && debug_mode() != 2)) return;
    if (!api->read(self, 0x004C98D0u, table, sizeof table)) return;
    rd(0x004E1038u, &low);
    rd(0x004E103Cu, &floor_left);
    dumped_damage = 1;
    api->log(self, B3MOD_LOG_INFO, "the game's Road Rage damage (health 1.00 = full), by damage type:");
    for (k = 0; k < 9; ++k) {
        snprintf(line, sizeof line, "  type %d %-17s %.4f (%.1f %%)", k, kType[k], (double)table[k],
                 (double)(table[k] * 100.0f));
        api->log(self, B3MOD_LOG_INFO, line);
    }
    snprintf(line, sizeof line, "  a wreck below %.4f health (%.1f %%) takes all that is left; one that would take more "
             "than is left leaves %.4f (%.1f %%)", (double)low, (double)(low * 100.0f), (double)floor_left,
             (double)(floor_left * 100.0f));
    api->log(self, B3MOD_LOG_INFO, line);
}

/* ---- hooks ---- */

/* CB3Burn::Prepare: a new event (or a restart) starts everything again */
static void burn_prepare(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint64_t now = api->vblank();
    int p;
    (void)user;
    api->next(ctx, regs, result);
    if ((uint32_t)regs->gpr[0] != car_of(0) + CAR_BURN) return;
    looks_logic = 0;
    cache_ok = 0;
    for (p = 0; p < MAX_PLAYERS; ++p) {
        pl[p].warn_pending = 0;
        pl[p].toast_queued = pl[p].toast_current = 0;
    }
    toast_drawing = -1;
    if (last_prepare == 0 || now - last_prepare > NEW_EVENT_GAP) {
        for (p = 0; p < MAX_PLAYERS; ++p) {
            pl[p].wrecks = pl[p].out = 0;
            pl[p].wall_time = 0.0f;
            pl[p].numbers_count = 0;
        }
        no_medal_pending = 0;
    }
    dump_damage_values();
    last_prepare = now;
}

/* a player goes out of a Race / Eliminator / Burning Lap */
static void go_out(int p, int mode, uint32_t logic) {
    int ok;
    if (mode == MODE_ELIMINATOR) call2(ELIMINATE_CAR, logic, car_of(p), &ok);   /* the game's own elimination */
    else {
        call2(SET_FINISHED, car_of(p), FINISH_OUT, &ok);
        if (players() == 1) no_medal_pending = 1;
    }
}

/* CB3OfflineSingleRaceLogic::OnCrashStart: Races and Eliminators */
static void crash_start(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t car = 0, logic = 0;
    int mode = MODE_OTHER, what = -1, p = -1;
    (void)user;
    if (rd((uint32_t)regs->gpr[1] + PHYS_CAR, &car) && (p = player_of(car)) >= 0 && !pl[p].out &&
        ((mode = event_mode(&logic)) == MODE_RACE || mode == MODE_ELIMINATOR)) {
        if (allowed() == LIMIT_OFF && damage_mode(mode) == DMG_FUNCTIONAL && health_of(p) < CRITICAL_THRESHOLD) {
            pl[p].wrecks++;                        /* no limit, Damage Critical: this crash is out */
            pl[p].out = 1;
            what = WRECK_OUT;
        } else {
            what = count_wreck(p);
        }
    }
    api->next(ctx, regs, result);
    if (what < 0) return;
    if (what == WRECK_OUT) go_out(p, mode, logic);
    else { track_begin(p); wreck_damage(p, mode, logic, what); track_end(p, "WRECK"); }
    say_wreck(p, mode, what);
}

/* CB3PlayerCar::StartCrashing: Burning Laps */
static void player_start_crashing(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t logic = 0;
    int what = -1, p = player_of((uint32_t)regs->gpr[0]);
    (void)user;
    if (p >= 0 && !pl[p].out && event_mode(&logic) == MODE_BURNING_LAP) what = count_wreck(p);
    api->next(ctx, regs, result);
    if (what < 0) return;
    if (what == WRECK_OUT) go_out(p, MODE_BURNING_LAP, logic);
    else { track_begin(p); wreck_damage(p, MODE_BURNING_LAP, logic, what); track_end(p, "WRECK"); }
    say_wreck(p, MODE_BURNING_LAP, what);
}

/* the results page's medal handlers: a one-player Race or Burning Lap the player went out of gets no medal */
static void result_handler(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t page = (uint32_t)regs->gpr[0];
    int32_t none = RESULT_NONE;
    (void)user;
    api->next(ctx, regs, result);
    if (!no_medal_pending) return;
    wr(page + RESULT_MEDAL, &none);
    wr(page + RESULT_MEDAL_2, &none);
    say("Results of a Race or Burning Lap the player went out of: no medal recorded");
    no_medal_pending = 0;
}

/* CB3OfflineRoadRageLogic::OnPreCrashReset: Road Rage */
static void rr_pre_crash_reset(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t car = 0, logic = 0;
    int32_t lives = 0;
    int what = -1, p = -1;
    (void)user;
    if (!rd((uint32_t)regs->gpr[1] + PHYS_CAR, &car) || (p = player_of(car)) < 0 || event_mode(&logic) != MODE_ROAD_RAGE) {
        api->next(ctx, regs, result);
        return;
    }
    track_begin(p);
    if (allowed() != LIMIT_OFF && !pl[p].out && rd(car + CAR_LIVES, &lives) && lives > 0) {
        what = count_wreck(p);
        if (what == WRECK_OUT) set_health(p, 0.0f);   /* the game's kill check wrecks the car */
    }
    api->next(ctx, regs, result);
    if (what == WRECK_LAST_LIFE && rd(car + CAR_LIVES, &lives) && lives > 0)
        set_health(p, HEALTH_CRITICAL);            /* after the game's own damage: it cannot wreck the car now */
    track_end(p, "WRECK");
    if (what >= 0) say_wreck(p, MODE_ROAD_RAGE, what);
}

/* the race logic's OnRaceCarCollision: Functional rival damage in Races and Eliminators */
static void car_collision(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t logic = 0, victim = 0, other = 0;
    int type = (int)regs->gpr[1], mode, p, d;
    (void)user;
    api->next(ctx, regs, result);
    if ((result->v0 & 0xFF) == 0 || type < 1 || type > 6) return;
    if (!rd((uint32_t)regs->gpr[3] + PHYS_CAR, &victim) || (p = player_of(victim)) < 0 || pl[p].out) return;
    mode = event_mode(&logic);
    if ((mode != MODE_RACE && mode != MODE_ELIMINATOR) || damage_mode(mode) != DMG_FUNCTIONAL) return;
    rd((uint32_t)regs->gpr[2] + PHYS_CAR, &other);
    d = kDamageType[type];
    track_begin(p);
    if (severity() >= SEV_HEAVY) {
        float loss = kOwnDamage[severity() - SEV_HEAVY][d], dt = 0.0f;
        if (d >= 4) { rd(G_FRAME_TIME, &dt); loss *= dt; }
        own_damage(p, logic, loss);
    } else {
        game_damage(p, logic, other, d, severity() == SEV_LIGHT ? 0.5f : 1.0f);
    }
    track_end(p, hit_label(d));
}

/* Road Rage's OnRaceCarCollision: its own hit damage, measured for the damage numbers */
static void rr_car_collision(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t victim = 0;
    int type = (int)regs->gpr[1], p;
    (void)user;
    if (type < 1 || type > 6 || !rd((uint32_t)regs->gpr[3] + PHYS_CAR, &victim) || (p = player_of(victim)) < 0) {
        api->next(ctx, regs, result);
        return;
    }
    track_begin(p);
    api->next(ctx, regs, result);
    track_end(p, hit_label(kDamageType[type]));
}

/* CB3StageLogic::DamageRaceCar: with Severity Apply to Road Rage, Road Rage's damage to players by severity */
static void rr_damage(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t logic = 0;
    int type = (int)regs->gpr[3], sev, p = -1;
    float hp, dmg, dt = 0.0f;
    (void)user;
    if (in_own_call || !rr_severity() || api->get_setting(self, "damage_mode") == DMG_OFF ||
        (p = player_of((uint32_t)regs->gpr[1])) < 0 || event_mode(&logic) != MODE_ROAD_RAGE ||
        (sev = severity()) == SEV_VANILLA || type < 0 || type > 8) {
        api->next(ctx, regs, result);
        return;
    }
    hp = health_of(p);
    if (type >= 7) {                               /* a wreck */
        if (sev == SEV_LIGHT) { api->next(ctx, regs, result); return; }
        dmg = OWN_WRECK_DAMAGE;
        if (hp < RR_DAMAGE_LOW) dmg = hp;          /* the game's wreck rules */
        else if (!(dmg < hp)) dmg = hp - RR_DAMAGE_LEAVE;
    } else if (sev == SEV_LIGHT) {
        float table = 0.0f;
        api->read(self, 0x004C98D0u + 4u * (uint32_t)type, &table, 4);
        dmg = 0.5f * table;
        if (type >= 4) { rd(G_FRAME_TIME, &dt); dmg *= dt; }
    } else {
        dmg = kOwnDamage[sev - SEV_HEAVY][type];
        if (type >= 4) { rd(G_FRAME_TIME, &dt); dmg *= dt; }
    }
    hp -= dmg;
    if (hp < 0.0f) hp = 0.0f;
    set_health(p, hp);                             /* replaced: the game's own not run */
}

/* CB3RaceCarPhysics::DoDrivingWorldCollision: a player's wall contact */
static void wall_collision(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t car = 0;
    int p;
    (void)user;
    api->next(ctx, regs, result);
    if ((int32_t)result->v0 != 0 && rd((uint32_t)regs->gpr[0] + PHYS_CAR, &car) && (p = player_of(car)) >= 0)
        pl[p].wall_touch = 1;
}

/* the Heavy / Severe health drain from a wall applies here */
static int wall_health_drain(int mode) {
    if (severity() < SEV_HEAVY) return 0;
    if (mode == MODE_ROAD_RAGE) return rr_severity() && api->get_setting(self, "damage_mode") != DMG_OFF;
    return (mode == MODE_RACE || mode == MODE_ELIMINATOR) && damage_mode(mode) == DMG_FUNCTIONAL;
}

/* CB3Burn::Update, a player's bar, once a frame: the wall drains */
static void burn_update(B3ModHookCtx* ctx, const B3ModRegs* regs, B3ModResult* result, void* user) {
    uint32_t burn = (uint32_t)regs->gpr[0], logic = 0;
    int p = player_of_burn(burn), bdrain, mode;
    float dt = 0.0f;
    (void)user;
    if (p >= 0 && rd(G_FRAME_TIME, &dt) && dt > 0.0f && dt < 0.5f) {
        uint8_t crashing = 0;
        api->read(self, car_of(p) + CAR_CRASHING, &crashing, 1);
        if (pl[p].wall_touch && !crashing) pl[p].wall_time += dt; else pl[p].wall_time = 0.0f;
        pl[p].wall_touch = 0;
        if (pl[p].wall_time >= WALL_GRIND_SECONDS && !pl[p].out && (mode = event_mode(&logic)) != MODE_OTHER) {
            float speed = 0.0f;
            bdrain = api->get_setting(self, "boost_wall_drain");
            rd(car_of(p) + CAR_SPEED, &speed);
            if ((bdrain == BOOST_DRAIN_LIGHT || bdrain == BOOST_DRAIN_STANDARD) && speed * MPS_TO_MPH >= WALL_MIN_MPH) {
                float boost = 0.0f, rate = 0.0f;
                if (rd(burn + BURN_BOOST, &boost) && rd(burn + BURN_RATE, &rate) && boost > 0.0f) {
                    boost -= rate * dt * (bdrain == BOOST_DRAIN_LIGHT ? 0.5f : 1.0f);
                    if (boost < 0.0f) boost = 0.0f;
                    wr(burn + BURN_BOOST, &boost);
                }
            }
            if (wall_health_drain(mode)) {
                track_begin(p);
                own_damage(p, logic, kWallHealthPerS[severity() - SEV_HEAVY] * dt);
                track_end(p, "WALL");
            }
        }
    }
    api->next(ctx, regs, result);
}

B3MOD_DECLARE_VERSION()

B3MOD_EXPORT int b3mod_main(const B3ModApi* a, B3ModSelf* s) {
    static const char* const limit_values[] = {"Off", "Wreckless", "1", "2", "3"};
    static const char* const mode_values[] = {"Off", "Visual", "Functional"};
    static const char* const sev_values[] = {"Light", "Vanilla", "Heavy", "Severe"};
    static const char* const drain_values[] = {"Off", "Light", "Standard"};
    static const char* const hud_values[] = {"Off", "Simple", "Detailed"};
    static const char* const debug_values[] = {"Off", "Log Only", "Log + HUD"};
    B3ModSetting wreck = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "wreck_limit_v2", "Wreck Limit",
                          "How many wrecks you are allowed. Wreckless means you crash and the event ends.",
                          limit_values, 5, 3};
    B3ModSetting dmode = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "damage_mode", "Visual/Functional Damage",
                          "Whether or not damage to your vehicle should be Visual or Functional. Functional Damage means "
                          "Rival hits deal damage, and can push you into Damage Critical.", mode_values, 3, DMG_VISUAL};
    B3ModSetting sev = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "damage_severity", "Damage Severity",
                        "How much damage your vehicle takes. Different behavior based on Visual/Functional setting. "
                        "Light: Half Rival Damage. Heavy: Increased Slam/Crash Damage+Wall Grinding Damage. "
                        "Severe: Heavy+Rival Bumps/Grinding Damage.", sev_values, 4, SEV_VANILLA};
    B3ModSetting sev_rr = {sizeof(B3ModSetting), B3MOD_SETTING_TOGGLE, "severity_rr", "Severity Apply to Road Rage",
                           "Applies Damage Severity tweaks to Road Rage events. Can severely impact the "
                           "balance/difficulty.", 0, 0, 0};
    B3ModSetting wdrain = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "boost_wall_drain", "Wall Grind Drains Boost",
                           "Grinding against walls drains boost. Light: 50% Boost Burn Rate. Standard: 100% Boost "
                           "Burn Rate.", drain_values, 3, BOOST_DRAIN_OFF};
    B3ModSetting hhud = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "health_hud_v2", "Health HUD",
                         "Your car's health and wrecks left at the upper right. Detailed: with the damage taken, "
                         "and its source.", hud_values, 3, HUD_OFF};
    B3ModSetting debug = {sizeof(B3ModSetting), B3MOD_SETTING_CHOICE, "debug_mode_v3", "Debug Mode",
                          "Log Only: the game's log. Log + HUD: the log on screen too, with the Health HUD.",
                          debug_values, 3, 0};
    uint32_t fns[] = {CRASH_START, RR_PRE_CRASH_RESET, ELIMINATE_CAR, SET_FINISHED, BURN_PREPARE, PLAYER_START_CRASH};
    size_t i;
    api = a;
    self = s;
    for (i = 0; i < sizeof fns / sizeof fns[0]; ++i)
        if (!api->has_function(self, fns[i])) {
            api->log(self, B3MOD_LOG_ERROR, "a function this mod needs is not native in this port version");
            return 1;
        }
    if (!api->add_setting(self, &wreck) || !api->add_setting(self, &dmode) || !api->add_setting(self, &sev) ||
        !api->add_setting(self, &sev_rr) || !api->add_setting(self, &wdrain) || !api->add_setting(self, &hhud) ||
        !api->add_setting(self, &debug))
        return 2;
    if (!api->wrap(self, BURN_PREPARE, burn_prepare, 0)) return 3;
    if (!api->wrap(self, CRASH_START, crash_start, 0)) return 4;
    if (!api->wrap(self, RR_PRE_CRASH_RESET, rr_pre_crash_reset, 0)) return 5;
    if (!api->wrap(self, PLAYER_START_CRASH, player_start_crashing, 0)) return 6;
    for (i = 0; i < sizeof kResultHandlers / sizeof kResultHandlers[0]; ++i)
        if (api->has_function(self, kResultHandlers[i])) api->wrap(self, kResultHandlers[i], result_handler, 0);
    if (!api->on_frame(self, log_draw, 0) || !api->on_frame(self, health_hud, 0)) return 7;
    if (api->has_function(self, APPLY_DAMAGE_LOOKS) && !api->on_vblank(self, damage_looks, 0)) return 8;
    if (api->has_function(self, ON_EVENT) && api->has_function(self, UPDATE_MESSAGE) && api->has_function(self, GET_STRING)) {
        toast_buffers = api->alloc(self, (uint32_t)MAX_PLAYERS * TOAST_BUFFERS * (TOAST_CHARS + 1) * 2u, 16);
        if (toast_buffers && (!api->wrap(self, UPDATE_MESSAGE, update_message, 0) ||
                              !api->wrap(self, GET_STRING, get_string, 0) || !api->on_vblank(self, toast_pump, 0)))
            return 9;
    }
    if (api->has_function(self, ON_CAR_COLLISION) && api->has_function(self, DAMAGE_RACE_CAR))
        api->wrap(self, ON_CAR_COLLISION, car_collision, 0);
    if (api->has_function(self, WALL_COLLISION) && api->has_function(self, BURN_UPDATE)) {
        api->wrap(self, WALL_COLLISION, wall_collision, 0);
        api->wrap(self, BURN_UPDATE, burn_update, 0);
    }
    if (api->has_function(self, RR_CAR_COLLISION)) api->wrap(self, RR_CAR_COLLISION, rr_car_collision, 0);
    if (api->has_function(self, DAMAGE_RACE_CAR)) api->wrap(self, DAMAGE_RACE_CAR, rr_damage, 0);
    return 0;
}
