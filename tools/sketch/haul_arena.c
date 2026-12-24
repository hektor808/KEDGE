/* haul_arena.c: a 2D sketch of one KEDGE fight.
 *
 * Question  Does hauling iron back through enemies pay, and does choosing where to stand pay more?
 * Method    26 Drudges, with or without 3 Hatches, in a 36 x 28 m room with three pillars. One bot
 *           with human limits fights them under three habits. Bodies are circles and nothing has height.
 * Build     cc -O3 -o haul_arena haul_arena.c -lm
 * Run       ./haul_arena [fights per row, default 2000]
 *
 * This finds out whether a rule pays. It cannot find out whether a rule is fun.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { HZ = 120, TACK_PIECES = 8, GRAPE_PIECES = 20, PIECES = 28, MAX_ENEMIES = 32, MAX_SLAG = 64, PILLARS = 3 };
enum { TACK, GRAPE };
static const float DT = 1.0f / HZ, ROOM_W = 36.0f, ROOM_H = 28.0f, TIME_LIMIT = 150.0f;

/* The rules under test. Same values as docs/BIBLE.md. */
static const float OUT_DAMAGE[2] = {18, 7}, BACK_DAMAGE[2] = {32, 13}, HOT_HEAL[2] = {2, 1}, SHOT_GAP[2] = {0.25f, 0.55f};
static const float HEAL_CAP = 10, LAUNCH = 10, ACCEL = 110, MAX_SPEED = 60, CATCH_RADIUS = 1.2f, PIECE_RADIUS = 0.25f;
static const float SLACK_TIME = 1.0f, GRAPE_SPREAD = 0.087f; /* 5 degrees to each side */

/* The bot's limits. */
static const float RUN = 10, PUSH = 95, REACTION = 0.2f, AIM_ERROR = 0.026f; /* about 1.5 degrees */

typedef struct { float x, y; } Vec;
typedef enum { HELD, IN_WALL, IN_BODY, ON_FLOOR, COMING_HOME, SLACK } State;
typedef struct { State state; int weapon, host, in_plate, hot; Vec pos; float speed, slack_left; uint32_t crossed; } Piece;
typedef enum { DRUDGE, HATCH } Kind;
typedef struct {
    Kind kind; int alive, throwing, plate, plate_pieces;
    float health, melee_wait, throw_wait, windup, stun;
    Vec pos, facing;
} Enemy;
typedef struct { int live; Vec pos, vel; float age; } Slag;
typedef enum { RELOADER, EMPTY_HAULER, LINE_SEEKER } Habit;
typedef struct {
    Habit habit; int hatches;
    Piece piece[PIECES]; Enemy enemy[MAX_ENEMIES]; Slag slag[MAX_SLAG]; int enemies, wave;
    Vec pos, vel, goal; int has_goal; float health, side, side_left;
    int weapon; float shot_wait, swap_wait, haul_wait, seek_left, slack_wait, healed; int hauling;
    float time, damage_taken; int kills_out, kills_back, fouled, launched;
} Fight;

static const Vec PILLAR[PILLARS] = {{9, 8}, {27, 20}, {18, 14}};
static const float PILLAR_R[PILLARS] = {1.1f, 1.1f, 1.5f};

/* ---- small helpers ---- */
static uint64_t seed;
static float uniform(float lo, float hi) {
    seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17;
    return lo + (hi - lo) * (float)((seed >> 16) & 0xffffff) / 16777216.0f;
}
static float gauss(void) { float u = uniform(1e-7f, 1), v = uniform(0, 1); return sqrtf(-2 * logf(u)) * cosf(6.2831853f * v); }
static Vec vec(float x, float y) { Vec v = {x, y}; return v; }
static Vec add(Vec a, Vec b) { return vec(a.x + b.x, a.y + b.y); }
static Vec sub(Vec a, Vec b) { return vec(a.x - b.x, a.y - b.y); }
static Vec mul(Vec a, float k) { return vec(a.x * k, a.y * k); }
static float dot(Vec a, Vec b) { return a.x * b.x + a.y * b.y; }
static float len(Vec a) { return sqrtf(dot(a, a)); }
static Vec unit(Vec a) { float l = len(a); return l > 1e-6f ? mul(a, 1 / l) : vec(1, 0); }
static Vec turn(Vec a, float t) { float c = cosf(t), s = sinf(t); return vec(a.x * c - a.y * s, a.x * s + a.y * c); }
static float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
static float dist_to_segment(Vec a, Vec b, Vec p) {
    Vec d = sub(b, a); float l2 = dot(d, d), t = l2 > 0 ? clampf(dot(sub(p, a), d) / l2, 0, 1) : 0;
    return len(sub(add(a, mul(d, t)), p));
}
static int clear_line(Vec a, Vec b) {
    for (int i = 0; i < PILLARS; i++) if (dist_to_segment(a, b, PILLAR[i]) < PILLAR_R[i]) return 0;
    return 1;
}
static float body_radius(const Enemy *e) { return e->kind == HATCH ? 0.55f : 0.45f; }
static int out_in_world(const Piece *p) { return p->state == IN_WALL || p->state == IN_BODY || p->state == ON_FLOOR; }
static int plate_stops(const Enemy *e, Vec travel) { return e->plate && dot(mul(travel, -1), e->facing) > 0.5f; }

/* ---- enemies ---- */
static void spawn_wave(Fight *f) {
    int drudges = f->wave == 0 ? 14 : 12, hatches = f->hatches ? (f->wave == 0 ? 1 : 2) : 0;
    for (int k = 0; k < drudges + hatches; k++) {
        Enemy *e = &f->enemy[f->enemies++];
        memset(e, 0, sizeof *e);
        e->kind = k >= drudges ? HATCH : DRUDGE;
        e->alive = 1; e->health = e->kind == HATCH ? 90 : 40; e->plate = e->kind == HATCH;
        do e->pos = vec(uniform(1.5f, ROOM_W - 1.5f), uniform(1.5f, ROOM_H - 1.5f)); while (len(sub(e->pos, f->pos)) < 13);
        e->facing = unit(sub(f->pos, e->pos)); e->throw_wait = uniform(0.6f, 2.5f);
    }
    f->wave++;
}
static void kill_enemy(Fight *f, int id, int by_haul) {
    f->enemy[id].alive = 0;
    if (by_haul) f->kills_back++; else f->kills_out++;
    for (int i = 0; i < PIECES; i++) if (f->piece[i].state == IN_BODY && f->piece[i].host == id) {
        f->piece[i].state = ON_FLOOR; f->piece[i].host = -1; f->piece[i].pos = f->enemy[id].pos;
    }
}
static void hurt_player(Fight *f, float amount) { f->health -= amount; f->damage_taken += amount; }
static void throw_slag(Fight *f, Enemy *e, float distance) {
    for (int k = 0; k < MAX_SLAG; k++) if (!f->slag[k].live) {
        Vec lead = mul(f->vel, distance / 14 * 0.6f);
        f->slag[k] = (Slag){1, e->pos, mul(turn(unit(sub(add(f->pos, lead), e->pos)), gauss() * 0.04f), 14), 0};
        return;
    }
}
static void update_enemies(Fight *f) {
    int swinging = 0, throwing = 0;
    for (int i = 0; i < f->enemies; i++) if (f->enemy[i].alive && f->enemy[i].windup > 0) { if (f->enemy[i].throwing) throwing++; else swinging++; }
    for (int i = 0; i < f->enemies; i++) {
        Enemy *e = &f->enemy[i];
        if (!e->alive) continue;
        Vec to = sub(f->pos, e->pos), dir = unit(to); float distance = len(to);
        float limit = (e->kind == HATCH ? 2.1f : 7.0f) * DT;
        float angle = atan2f(e->facing.x * dir.y - e->facing.y * dir.x, dot(e->facing, dir));
        e->facing = unit(turn(e->facing, clampf(angle, -limit, limit)));
        e->melee_wait -= DT; e->throw_wait -= DT;
        if (e->stun > 0) { e->stun -= DT; continue; }
        if (e->windup > 0) {
            e->windup -= DT;
            if (e->windup > 0) continue;
            if (e->throwing) { throw_slag(f, e, distance); e->throw_wait = uniform(1.6f, 2.8f); }
            else { if (distance < 2.0f) hurt_player(f, e->kind == HATCH ? 20 : 12); e->melee_wait = 1.0f; }
            continue;
        }
        if (distance < 1.7f && e->melee_wait <= 0 && swinging < 3) { e->windup = 0.45f; e->throwing = 0; swinging++; continue; }
        if (e->kind == DRUDGE && distance > 6 && distance < 20 && e->throw_wait <= 0 && throwing < 3 && clear_line(e->pos, f->pos)) {
            e->windup = 0.5f; e->throwing = 1; throwing++; continue;
        }
        Vec steer = dir;
        for (int j = 0; j < f->enemies; j++) if (j != i && f->enemy[j].alive) {
            Vec q = sub(e->pos, f->enemy[j].pos); float l = len(q);
            if (l < 1.3f && l > 1e-3f) steer = add(steer, mul(q, (1.3f - l) * 1.4f / l));
        }
        for (int k = 0; k < PILLARS; k++) {
            Vec q = sub(e->pos, PILLAR[k]), n = unit(q), side = vec(-n.y, n.x); float gap = len(q) - PILLAR_R[k];
            if (gap < 1.2f) { if (dot(side, dir) < 0) side = mul(side, -1); steer = add(steer, add(mul(n, (1.2f - gap) * 1.5f), mul(side, 0.9f))); }
        }
        if (distance > 1.3f) e->pos = add(e->pos, mul(unit(steer), (e->kind == HATCH ? 3.0f : 4.5f) * DT));
        for (int k = 0; k < PILLARS; k++) {
            Vec q = sub(e->pos, PILLAR[k]); float keep = PILLAR_R[k] + body_radius(e);
            if (len(q) < keep) e->pos = add(PILLAR[k], mul(unit(q), keep));
        }
        e->pos = vec(clampf(e->pos.x, 0.5f, ROOM_W - 0.5f), clampf(e->pos.y, 0.5f, ROOM_H - 0.5f));
    }
}
static void update_slag(Fight *f) {
    for (int k = 0; k < MAX_SLAG; k++) {
        Slag *s = &f->slag[k];
        if (!s->live) continue;
        s->pos = add(s->pos, mul(s->vel, DT)); s->age += DT;
        if (len(sub(s->pos, f->pos)) < 0.55f) { hurt_player(f, 10); s->live = 0; continue; }
        if (s->pos.x < 0 || s->pos.x > ROOM_W || s->pos.y < 0 || s->pos.y > ROOM_H) s->live = 0;
        for (int i = 0; i < PILLARS; i++) if (len(sub(s->pos, PILLAR[i])) < PILLAR_R[i]) s->live = 0;
    }
}

/* ---- the bot ---- */
static int nearest_enemy(const Fight *f, float *distance) {
    int best = -1; *distance = 1e9f;
    for (int i = 0; i < f->enemies; i++) if (f->enemy[i].alive) {
        float d = len(sub(f->enemy[i].pos, f->pos)) + (clear_line(f->pos, f->enemy[i].pos) ? 0 : 100);
        if (d < *distance) { *distance = d; best = i; }
    }
    return best;
}
static void move_bot(Fight *f, int target) {
    Vec facing = target >= 0 ? unit(sub(f->enemy[target].pos, f->pos)) : vec(1, 0), want = vec(0, 0);
    if ((f->side_left -= DT) < 0) { f->side_left = uniform(0.7f, 1.9f); if (uniform(0, 1) < 0.5f) f->side = -f->side; }
    if (target >= 0) { /* circle the target at 6 to 9 m */
        float d = len(sub(f->enemy[target].pos, f->pos));
        want = add(mul(vec(-facing.y, facing.x), f->side), mul(facing, d > 9 ? 0.7f : d < 6 ? -1.1f : 0));
    }
    for (int i = 0; i < f->enemies; i++) if (f->enemy[i].alive) { /* back off from bodies it can see */
        Vec q = sub(f->pos, f->enemy[i].pos); float l = len(q);
        if (l < 4.5f && dot(mul(unit(q), -1), facing) > 0.5f) want = add(want, mul(unit(q), (4.5f - l) * 0.9f));
    }
    for (int k = 0; k < MAX_SLAG; k++) { /* sidestep slag it has had time to see */
        const Slag *s = &f->slag[k];
        if (!s->live || s->age < REACTION || dot(unit(sub(s->pos, f->pos)), facing) < 0.64f) continue;
        Vec q = sub(f->pos, s->pos), n = unit(s->vel); float along = dot(q, n);
        if (along <= 0 || along > 7) continue;
        Vec off = sub(q, mul(n, along));
        if (len(off) < 1.3f) want = add(want, mul(len(off) > 0.05f ? unit(off) : vec(-n.y, n.x), 1.6f));
    }
    if (f->has_goal && len(sub(f->goal, f->pos)) > 0.3f) want = add(mul(want, 0.45f), mul(unit(sub(f->goal, f->pos)), 1.6f));
    for (int k = 0; k < PILLARS; k++) {
        Vec q = sub(f->pos, PILLAR[k]); float gap = len(q) - PILLAR_R[k];
        if (gap < 1.5f) want = add(want, mul(unit(q), (1.5f - gap) * 1.6f));
    }
    want.x += 1.4f * (fmaxf(2.5f - f->pos.x, 0) - fmaxf(f->pos.x - ROOM_W + 2.5f, 0));
    want.y += 1.4f * (fmaxf(2.5f - f->pos.y, 0) - fmaxf(f->pos.y - ROOM_H + 2.5f, 0));
    Vec change = sub(mul(unit(want), RUN), f->vel);
    if (len(change) > PUSH * DT) change = mul(unit(change), PUSH * DT);
    f->vel = add(f->vel, change); f->pos = add(f->pos, mul(f->vel, DT));
    for (int k = 0; k < PILLARS; k++) {
        Vec q = sub(f->pos, PILLAR[k]);
        if (len(q) < PILLAR_R[k] + 0.4f) f->pos = add(PILLAR[k], mul(unit(q), PILLAR_R[k] + 0.4f));
    }
    f->pos = vec(clampf(f->pos.x, 0.4f, ROOM_W - 0.4f), clampf(f->pos.y, 0.4f, ROOM_H - 0.4f));
}

/* ---- iron going out ---- */
static float distance_to_world(Vec from, Vec dir) {
    float far = fminf(dir.x > 0 ? (ROOM_W - from.x) / dir.x : dir.x < 0 ? -from.x / dir.x : 1e9f,
                      dir.y > 0 ? (ROOM_H - from.y) / dir.y : dir.y < 0 ? -from.y / dir.y : 1e9f);
    for (int k = 0; k < PILLARS; k++) {
        Vec q = sub(PILLAR[k], from); float along = dot(q, dir), miss2 = dot(q, q) - along * along, r2 = PILLAR_R[k] * PILLAR_R[k];
        if (along > 0 && miss2 < r2) { float hit = along - sqrtf(r2 - miss2); if (hit > 0 && hit < far) far = hit; }
    }
    return far;
}
static void shoot_piece(Fight *f, Piece *p, Vec dir) {
    float far = distance_to_world(f->pos, dir); uint32_t passed = 0;
    p->crossed = 0; p->hot = 0; p->host = -1; p->in_plate = 0;
    for (;;) {
        int hit = -1; float nearest = far;
        for (int i = 0; i < f->enemies; i++) if (f->enemy[i].alive && !(passed >> i & 1)) {
            Vec q = sub(f->enemy[i].pos, f->pos); float along = dot(q, dir), miss = fabsf(q.x * dir.y - q.y * dir.x), r = body_radius(&f->enemy[i]) + 0.05f;
            if (along > 0 && miss < r && along - sqrtf(r * r - miss * miss) < nearest) { nearest = along - sqrtf(r * r - miss * miss); hit = i; }
        }
        if (hit < 0) { p->state = IN_WALL; p->pos = add(f->pos, mul(dir, far - 0.05f)); return; }
        Enemy *e = &f->enemy[hit]; passed |= 1u << hit;
        int stopped = plate_stops(e, dir);
        if (stopped) { e->plate_pieces++; p->in_plate = 1; }
        else if ((e->health -= OUT_DAMAGE[p->weapon]) <= 0) { kill_enemy(f, hit, 0); continue; } /* a kill does not stop the piece */
        p->state = IN_BODY; p->host = hit; p->pos = e->pos; return;
    }
}
static void fire(Fight *f, int target, float distance, int held_tack, int held_grape) {
    f->shot_wait -= DT; f->swap_wait -= DT;
    if (target < 0 || distance > 100 || f->shot_wait > 0 || f->swap_wait > 0 || f->hauling) return; /* dead trigger while iron is in the air */
    int pick = distance < 9 && held_grape >= 10 ? GRAPE : held_tack > 0 ? TACK : held_grape >= 10 ? GRAPE : -1;
    if (pick < 0) return;
    if (pick != f->weapon) { f->weapon = pick; f->swap_wait = 0.18f; return; }
    Vec aim = turn(unit(sub(f->enemy[target].pos, f->pos)), gauss() * AIM_ERROR);
    for (int b = 0, count = pick == GRAPE ? 10 : 1; b < count; b++)
        for (int i = 0; i < PIECES; i++) if (f->piece[i].state == HELD && f->piece[i].weapon == pick) {
            shoot_piece(f, &f->piece[i], pick == GRAPE ? turn(aim, (b - 4.5f) / 4.5f * GRAPE_SPREAD) : aim); break;
        }
    f->shot_wait = SHOT_GAP[pick];
}

/* ---- iron coming back ---- */
static float line_value(const Fight *f, Vec stand) { /* damage waiting on the lines to a spot */
    float sum = 0, closest = 1e9f;
    for (int i = 0; i < PIECES; i++) if (out_in_world(&f->piece[i]) && clear_line(f->piece[i].pos, stand))
        for (int j = 0; j < f->enemies; j++) if (f->enemy[j].alive && dist_to_segment(f->piece[i].pos, stand, f->enemy[j].pos) < body_radius(&f->enemy[j]) + PIECE_RADIUS)
            sum += fminf(BACK_DAMAGE[f->piece[i].weapon], f->enemy[j].health);
    for (int j = 0; j < f->enemies; j++) if (f->enemy[j].alive) closest = fminf(closest, len(sub(f->enemy[j].pos, stand)));
    return closest < 2.5f ? sum * 0.5f : sum;
}
static void start_haul(Fight *f) {
    f->has_goal = 0; f->seek_left = 0; f->haul_wait = 0.25f; f->slack_wait = 0.75f; f->healed = 0;
    for (int i = 0; i < PIECES; i++) if (out_in_world(&f->piece[i])) {
        Piece *p = &f->piece[i]; int host = p->host;
        p->state = COMING_HOME; p->speed = LAUNCH; p->crossed = 0; p->host = -1; f->launched++;
        if (host >= 0 && f->enemy[host].alive) {
            Enemy *e = &f->enemy[host];
            if (p->in_plate) { if (e->plate && e->plate_pieces >= 3) { e->plate = 0; e->stun = 0.8f; } if (e->plate_pieces > 0) e->plate_pieces--; }
            else { p->crossed = 1u << host; p->hot = 1; if ((e->health -= BACK_DAMAGE[p->weapon]) <= 0) kill_enemy(f, host, 1); }
        }
        p->in_plate = 0;
    }
}
static void start_slack(Fight *f) {
    f->haul_wait = 0.3f;
    for (int i = 0; i < PIECES; i++) if (out_in_world(&f->piece[i])) {
        Piece *p = &f->piece[i];
        if (p->in_plate && p->host >= 0) f->enemy[p->host].plate_pieces = 0;
        p->state = SLACK; p->slack_left = SLACK_TIME; p->host = -1; p->hot = 0; p->in_plate = 0;
    }
}
static void decide(Fight *f, int held_tack, int held_grape) {
    int out = 0, flying = 0, empty = held_tack == 0 && held_grape < 10;
    for (int i = 0; i < PIECES; i++) { out += out_in_world(&f->piece[i]); flying += f->piece[i].state == COMING_HOME || f->piece[i].state == SLACK; }
    if ((f->haul_wait -= DT) > 0 || !out || flying) return;
    if (f->habit == RELOADER) { if (empty) start_slack(f); return; }
    if (f->habit == EMPTY_HAULER) { if (empty) start_haul(f); return; }
    if (!empty && out < PIECES / 2) { f->has_goal = 0; f->seek_left = 0; return; }
    float here = line_value(f, f->pos), best = here; Vec spot = f->pos;
    for (int k = 0; k < 24; k++) { /* look at two rings of spots, 2 m and 4.5 m away */
        Vec s = add(f->pos, turn(vec(k < 12 ? 2.0f : 4.5f, 0), (k % 12) * 0.5236f));
        if (s.x < 1 || s.x > ROOM_W - 1 || s.y < 1 || s.y > ROOM_H - 1) continue;
        float v = line_value(f, s); if (v > best) { best = v; spot = s; }
    }
    if (f->seek_left <= 0 && !f->has_goal) f->seek_left = empty ? 0.7f : 1.2f;
    if (here > 0 && here >= 0.8f * best) { start_haul(f); return; }
    f->has_goal = 1; f->goal = spot;
    if ((f->seek_left -= DT) <= 0) start_haul(f);
}
static void move_iron(Fight *f) {
    int flying = 0, tack_ready = 0;
    for (int i = 0; i < PIECES; i++) {
        Piece *p = &f->piece[i];
        if (p->state == IN_BODY) p->pos = f->enemy[p->host].pos;
        if (p->state == SLACK && (p->slack_left -= DT) <= 0) p->state = HELD;
        if (p->state != COMING_HOME) continue;
        flying++;
        Vec to = sub(f->pos, p->pos); float gap = len(to);
        if (gap < CATCH_RADIUS) {
            float heal = p->hot ? fminf(HOT_HEAL[p->weapon], HEAL_CAP - f->healed) : 0;
            f->healed += heal; f->health = fminf(100, f->health + heal); p->state = HELD; p->hot = 0; continue;
        }
        p->speed = fminf(p->speed + ACCEL * DT, MAX_SPEED);
        Vec next = add(p->pos, mul(unit(to), fminf(p->speed * DT, gap))), dir = unit(sub(next, p->pos)); int blocked = 0;
        for (int k = 0; k < PILLARS; k++) { float d = len(sub(next, PILLAR[k])); if (d < PILLAR_R[k] && d < len(sub(p->pos, PILLAR[k]))) blocked = 1; }
        if (blocked) { p->state = IN_WALL; f->fouled++; continue; }
        for (int j = 0; j < f->enemies; j++) {
            Enemy *e = &f->enemy[j];
            if (!e->alive || (p->crossed >> j & 1) || dist_to_segment(p->pos, next, e->pos) >= body_radius(e) + PIECE_RADIUS) continue;
            p->crossed |= 1u << j;
            if (plate_stops(e, dir)) continue;
            p->hot = 1; if ((e->health -= BACK_DAMAGE[p->weapon]) <= 0) kill_enemy(f, j, 1);
        }
        p->pos = next;
    }
    f->hauling = flying > 0;
    for (int i = 0; i < PIECES; i++) tack_ready |= f->piece[i].weapon == TACK && f->piece[i].state == HELD;
    if (!f->hauling && f->slack_wait > 0 && (f->slack_wait -= DT) <= 0 && !tack_ready) /* fouled iron: go slack */
        for (int i = 0; i < PIECES; i++) if (f->piece[i].state == IN_WALL) { f->piece[i].state = SLACK; f->piece[i].slack_left = SLACK_TIME; }
}

/* ---- one fight, many fights ---- */
static int run_fight(Fight *f, Habit habit, int hatches, int number) {
    memset(f, 0, sizeof *f);
    seed = (uint64_t)number * 0x9E3779B97F4A7C15ull + 0x1234567;
    for (int i = 0; i < 8; i++) uniform(0, 1);
    f->habit = habit; f->hatches = hatches; f->pos = vec(18, 24); f->health = 100; f->side = 1; f->side_left = 1;
    for (int i = 0; i < PIECES; i++) { f->piece[i].weapon = i < TACK_PIECES ? TACK : GRAPE; f->piece[i].host = -1; }
    for (; f->time < TIME_LIMIT && f->health > 0; f->time += DT) {
        int alive = 0, held[2] = {0, 0}; float distance;
        for (int i = 0; i < f->enemies; i++) alive += f->enemy[i].alive;
        if (f->wave == 0 || (f->wave == 1 && alive <= 3)) spawn_wave(f);
        else if (!alive) return 1;
        update_enemies(f); update_slag(f);
        for (int i = 0; i < PIECES; i++) if (f->piece[i].state == HELD) held[f->piece[i].weapon]++;
        int target = nearest_enemy(f, &distance);
        move_bot(f, target); fire(f, target, distance, held[TACK], held[GRAPE]); decide(f, held[TACK], held[GRAPE]); move_iron(f);
    }
    return 0;
}
static int by_value(const void *a, const void *b) { float x = *(const float *)a, y = *(const float *)b; return (x > y) - (x < y); }

int main(int argc, char **argv) {
    int fights = argc > 1 ? atoi(argv[1]) : 2000;
    const char *name[] = {"reloader", "empty-hauler", "line-seeker"};
    float *times = malloc(sizeof(float) * fights);
    for (int hatches = 0; hatches < 2; hatches++) {
        printf("\n26 Drudges%s, %d fights a row\n%-14s %7s %9s %8s %12s %8s\n", hatches ? " + 3 Hatches" : "", fights, "habit", "won", "median s", "damage", "haul kills", "fouled");
        for (int habit = hatches; habit < 3; habit++) { /* a reloader cannot beat a Hatch: its front is closed */
            int won = 0; double damage = 0, out = 0, back = 0, fouled = 0, launched = 0; Fight f;
            for (int n = 0; n < fights; n++) {
                if (run_fight(&f, (Habit)habit, hatches, n + 1)) times[won++] = f.time;
                damage += f.damage_taken; out += f.kills_out; back += f.kills_back; fouled += f.fouled; launched += f.launched;
            }
            qsort(times, won, sizeof(float), by_value);
            printf("%-14s %6.1f%% %9.1f %8.0f %11.0f%% %7.0f%%\n", name[habit], 100.0 * won / fights, won ? times[won / 2] : 0, damage / fights, 100 * back / (out + back), launched ? 100 * fouled / launched : 0);
        }
    }
    free(times);
    return 0;
}
