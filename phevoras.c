#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_image.h>

#define MAX_POWER 99
#define HIGHSCORE_FILE "score.bin"

long frames;
long score;
long hiscore;
int power;
int level;
int graze;
int wave;
bool score_saved;
bool game_started;

void must_init(bool test, const char *description)
{
    if(test)
        return;

    printf("couldn't initialize %s\n", description);
    exit(1);
}

int between(int lo, int hi)
{
    return lo + (rand() % (hi - lo));
}

float between_f(float lo, float hi)
{
    return lo + ((float)rand() / (float)RAND_MAX) * (hi - lo);
}

bool collide(int ax1, int ay1, int ax2, int ay2,
             int bx1, int by1, int bx2, int by2)
{
    if(ax1 > bx2) return false;
    if(ax2 < bx1) return false;
    if(ay1 > by2) return false;
    if(ay2 < by1) return false;

    return true;
}

long load_highscore(void)
{
    FILE *file = fopen(HIGHSCORE_FILE, "rb");
    long loaded_highscore = 0;

    if(file == NULL)
        return 0;

    if(fread(&loaded_highscore, sizeof(long), 1, file) != 1)
        loaded_highscore = 0;

    fclose(file);
    return loaded_highscore;
}

bool save_highscore(long value)
{
    FILE *file = fopen(HIGHSCORE_FILE, "wb");

    if(file == NULL)
    {
        printf("Erro ao salvar o recorde.\n");
        return false;
    }

    bool success = fwrite(&value, sizeof(long), 1, file) == 1;
    fclose(file);

    return success;
}

#define BUFFER_W 320
#define BUFFER_H 240

#define DISP_SCALE 3
#define DISP_W (BUFFER_W * DISP_SCALE)
#define DISP_H (BUFFER_H * DISP_SCALE)

ALLEGRO_DISPLAY* disp;
ALLEGRO_BITMAP* buffer;

void disp_init(void)
{
    al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
    al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);

    disp = al_create_display(DISP_W, DISP_H);
    must_init(disp, "display");

    buffer = al_create_bitmap(BUFFER_W, BUFFER_H);
    must_init(buffer, "bitmap buffer");
}

void disp_deinit(void)
{
    al_destroy_bitmap(buffer);
    al_destroy_display(disp);
}

void disp_pre_draw(void)
{
    al_set_target_bitmap(buffer);
}

void disp_post_draw(void)
{
    al_set_target_backbuffer(disp);
    al_draw_scaled_bitmap(buffer,
                          0, 0, BUFFER_W, BUFFER_H,
                          0, 0, DISP_W, DISP_H,
                          0);
    al_flip_display();
}

#define KEY_SEEN 1
#define KEY_DOWN 2

unsigned char key[ALLEGRO_KEY_MAX];

void keyboard_init(void)
{
    memset(key, 0, sizeof(key));
}

void keyboard_update(ALLEGRO_EVENT* event)
{
    switch(event->type)
    {
        case ALLEGRO_EVENT_TIMER:
            for(int i = 0; i < ALLEGRO_KEY_MAX; i++)
                key[i] &= ~KEY_SEEN;
            break;

        case ALLEGRO_EVENT_KEY_DOWN:
            key[event->keyboard.keycode] = KEY_SEEN | KEY_DOWN;
            break;

        case ALLEGRO_EVENT_KEY_UP:
            key[event->keyboard.keycode] &= ~KEY_DOWN;
            break;
    }
}

#define SHIP_W 12
#define SHIP_H 13

#define SHIP_HITBOX_W 4
#define SHIP_HITBOX_H 5
#define HITBOX_DIST_X 4
#define HITBOX_DIST_Y 4

#define SHIP_SHOT_W 2
#define SHIP_SHOT_H 9

#define LIFE_W 6
#define LIFE_H 6

const int ALIEN_W[] = {14, 13, 45};
const int ALIEN_H[] = { 9, 10, 27};

#define ALIEN_BUG_W   ALIEN_W[0]
#define ALIEN_BUG_H   ALIEN_H[0]
#define ALIEN_ARROW_W ALIEN_W[1]
#define ALIEN_ARROW_H ALIEN_H[1]
#define ALIEN_TANK_W  ALIEN_W[2]
#define ALIEN_TANK_H  ALIEN_H[2]

#define ALIEN_SHOT_W 4
#define ALIEN_SHOT_H 4

#define EXPLOSION_FRAMES 4
#define SPARKS_FRAMES 3

typedef struct SPRITES
{
    ALLEGRO_BITMAP* sheet;

    ALLEGRO_BITMAP* ship;
    ALLEGRO_BITMAP* ship_shot[2];
    ALLEGRO_BITMAP* life;

    ALLEGRO_BITMAP* alien[3];
    ALLEGRO_BITMAP* alien_shot;

    ALLEGRO_BITMAP* explosion[EXPLOSION_FRAMES];
    ALLEGRO_BITMAP* sparks[SPARKS_FRAMES];

    ALLEGRO_BITMAP* powerup[4];
} SPRITES;

SPRITES sprites;

ALLEGRO_BITMAP* sprite_grab(int x, int y, int w, int h)
{
    ALLEGRO_BITMAP* sprite = al_create_sub_bitmap(sprites.sheet, x, y, w, h);
    must_init(sprite, "sprite grab");
    return sprite;
}

void sprites_init(void)
{
    sprites.sheet = al_load_bitmap("spritesheet.png");
    must_init(sprites.sheet, "spritesheet");

    sprites.ship = sprite_grab(0, 0, SHIP_W, SHIP_H);

    sprites.ship_shot[0] = sprite_grab(13, 0, SHIP_SHOT_W, SHIP_SHOT_H);
    sprites.ship_shot[1] = sprite_grab(16, 0, SHIP_SHOT_W, SHIP_SHOT_H);

    sprites.life = sprite_grab(0, 14, LIFE_W, LIFE_H);

    sprites.alien[0] = sprite_grab(19, 0, ALIEN_BUG_W, ALIEN_BUG_H);
    sprites.alien[1] = sprite_grab(19, 10, ALIEN_ARROW_W, ALIEN_ARROW_H);
    sprites.alien[2] = sprite_grab(0, 21, ALIEN_TANK_W, ALIEN_TANK_H);

    sprites.alien_shot = sprite_grab(13, 10, ALIEN_SHOT_W, ALIEN_SHOT_H);

    sprites.explosion[0] = sprite_grab(33, 10, 9, 9);
    sprites.explosion[1] = sprite_grab(43, 9, 11, 11);
    sprites.explosion[2] = sprite_grab(46, 21, 17, 18);
    sprites.explosion[3] = sprite_grab(46, 40, 17, 17);

    sprites.sparks[0] = sprite_grab(34, 0, 10, 8);
    sprites.sparks[1] = sprite_grab(45, 0, 7, 8);
    sprites.sparks[2] = sprite_grab(54, 0, 9, 8);

    sprites.powerup[0] = sprite_grab(0, 49, 9, 12);
    sprites.powerup[1] = sprite_grab(10, 49, 9, 12);
    sprites.powerup[2] = sprite_grab(20, 49, 9, 12);
    sprites.powerup[3] = sprite_grab(30, 49, 9, 12);
}

void sprites_deinit(void)
{
    al_destroy_bitmap(sprites.ship);
    al_destroy_bitmap(sprites.ship_shot[0]);
    al_destroy_bitmap(sprites.ship_shot[1]);
    al_destroy_bitmap(sprites.life);

    for(int i = 0; i < 3; i++)
        al_destroy_bitmap(sprites.alien[i]);

    al_destroy_bitmap(sprites.alien_shot);

    for(int i = 0; i < EXPLOSION_FRAMES; i++)
        al_destroy_bitmap(sprites.explosion[i]);

    for(int i = 0; i < SPARKS_FRAMES; i++)
        al_destroy_bitmap(sprites.sparks[i]);

    for(int i = 0; i < 4; i++)
        al_destroy_bitmap(sprites.powerup[i]);

    al_destroy_bitmap(sprites.sheet);
}

ALLEGRO_SAMPLE* sample_shot;
ALLEGRO_SAMPLE* sample_explode[2];
ALLEGRO_AUDIO_STREAM* music;

void audio_init(void)
{
    must_init(al_install_audio(), "audio");
    must_init(al_init_acodec_addon(), "audio codecs");
    must_init(al_reserve_samples(128), "reserve samples");

    sample_shot = al_load_sample("Sound/shot.flac");
    must_init(sample_shot, "shot sample");

    sample_explode[0] = al_load_sample("Sound/explode1.flac");
    must_init(sample_explode[0], "explode[0] sample");

    sample_explode[1] = al_load_sample("Sound/explode2.flac");
    must_init(sample_explode[1], "explode[1] sample");

    music = al_load_audio_stream("music.opus", 2, 2048);
    must_init(music, "music"); 

    al_set_audio_stream_playmode(music, ALLEGRO_PLAYMODE_LOOP);
}

void audio_deinit(void)
{
    al_destroy_sample(sample_shot);
    al_destroy_sample(sample_explode[0]);
    al_destroy_sample(sample_explode[1]);
    al_destroy_audio_stream(music);
}

typedef struct FX
{
    int x, y;
    int frame;
    bool spark;
    bool used;
} FX;

#define FX_N 128
FX *fx;

void fx_reset(void)
{
    for(int i = 0; i < FX_N; i++)
        fx[i].used = false;
}

void fx_init(void)
{
    fx = malloc(sizeof(FX) * FX_N);
    must_init(fx != NULL, "fx allocation");
    fx_reset();
}

void fx_deinit(void)
{
    free(fx);
    fx = NULL;
}

void fx_add(bool spark, int x, int y)
{
    if(!spark)
        al_play_sample(sample_explode[between(0, 2)], 0.75, 0, 1,
                       ALLEGRO_PLAYMODE_ONCE, NULL);

    for(int i = 0; i < FX_N; i++)
    {
        if(fx[i].used)
            continue;

        fx[i].x = x;
        fx[i].y = y;
        fx[i].frame = 0;
        fx[i].spark = spark;
        fx[i].used = true;
        return;
    }
}

void fx_update(void)
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        fx[i].frame++;

        if((!fx[i].spark && fx[i].frame == EXPLOSION_FRAMES * 2) ||
           ( fx[i].spark && fx[i].frame == SPARKS_FRAMES * 2))
        {
            fx[i].used = false;
        }
    }
}

void fx_draw(void)
{
    for(int i = 0; i < FX_N; i++)
    {
        if(!fx[i].used)
            continue;

        int frame_display = fx[i].frame / 2;
        ALLEGRO_BITMAP* bmp = fx[i].spark
            ? sprites.sparks[frame_display]
            : sprites.explosion[frame_display];

        int x = fx[i].x - al_get_bitmap_width(bmp) / 2;
        int y = fx[i].y - al_get_bitmap_height(bmp) / 2;

        al_draw_bitmap(bmp, x, y, 0);
    }
}

typedef struct SHOT
{
    int x, y;
    int dx, dy;
    int frame;
    bool ship;
    bool used;
    bool grazed;
} SHOT;

#define SHOTS_N 128
SHOT *shots;

void shots_reset(void)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        shots[i].used = false;
        shots[i].grazed = false;
    }
}

void shots_init(void)
{
    shots = malloc(sizeof(SHOT) * SHOTS_N);
    must_init(shots != NULL, "shots allocation");
    shots_reset();
}

void shots_deinit(void)
{
    free(shots);
    shots = NULL;
}

bool shots_add_ship(int x, int y, int dx)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(shots[i].used)
            continue;

        shots[i].ship = true;
        shots[i].x = x - SHIP_SHOT_W / 2;
        shots[i].y = y;
        shots[i].dx = dx;
        shots[i].dy = -5;
        shots[i].frame = 0;
        shots[i].used = true;
        shots[i].grazed = false;

        return true;
    }

    return false;
}

bool shots_add_alien(bool straight, int x, int y)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(shots[i].used)
            continue;

        shots[i].ship = false;
        shots[i].x = x - ALIEN_SHOT_W / 2;
        shots[i].y = y - ALIEN_SHOT_H / 2;

        if(straight)
        {
            shots[i].dx = 0;
            shots[i].dy = 2;
        }
        else
        {
            shots[i].dx = between(-2, 3);
            shots[i].dy = between(1, 3);
        }

        if(shots[i].dx == 0 && shots[i].dy == 0)
            return false;

        shots[i].frame = 0;
        shots[i].used = true;
        shots[i].grazed = false;

        al_play_sample(sample_shot, 0.3, 0, between_f(1.5, 1.6),
                       ALLEGRO_PLAYMODE_ONCE, NULL);

        return true;
    }

    return false;
}

void shots_update(void)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        shots[i].x += shots[i].dx;
        shots[i].y += shots[i].dy;

        if(shots[i].ship)
        {
            if(shots[i].y < -SHIP_SHOT_H ||
               shots[i].x < -SHIP_SHOT_W ||
               shots[i].x > BUFFER_W)
            {
                shots[i].used = false;
                continue;
            }
        }
        else
        {
            if(shots[i].x < -ALIEN_SHOT_W ||
               shots[i].x > BUFFER_W ||
               shots[i].y < -ALIEN_SHOT_H ||
               shots[i].y > BUFFER_H)
            {
                shots[i].used = false;
                continue;
            }
        }

        shots[i].frame++;
    }
}

bool shots_collide(bool ship, int x, int y, int w, int h)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        if(shots[i].ship == ship)
            continue;

        int sw = ship ? ALIEN_SHOT_W : SHIP_SHOT_W;
        int sh = ship ? ALIEN_SHOT_H : SHIP_SHOT_H;

        if(collide(x, y, x + w, y + h,
                   shots[i].x, shots[i].y,
                   shots[i].x + sw, shots[i].y + sh))
        {
            fx_add(true, shots[i].x + sw / 2, shots[i].y + sh / 2);
            shots[i].used = false;
            return true;
        }
    }

    return false;
}

void shots_draw(void)
{
    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used)
            continue;

        int frame_display = (shots[i].frame / 2) % 2;

        if(shots[i].ship)
        {
            al_draw_bitmap(sprites.ship_shot[frame_display], shots[i].x, shots[i].y, 0);
        }
        else
        {
            ALLEGRO_COLOR tint = frame_display
                ? al_map_rgb_f(1, 1, 1)
                : al_map_rgb_f(0.5, 0.5, 0.5);

            al_draw_tinted_bitmap(sprites.alien_shot, tint, shots[i].x, shots[i].y, 0);
        }
    }
}

#define SHIP_SPEED 3
#define FOCUS_SPEED 1
#define SHIP_MAX_X (BUFFER_W - SHIP_W)
#define SHIP_MAX_Y (BUFFER_H - SHIP_H)

typedef struct SHIP
{
    int x, y;
    int shot_timer;
    int lives;
    int respawn_timer;
    int invincible_timer;
} SHIP;

SHIP ship;

void ship_init(void)
{
    ship.x = BUFFER_W / 2 - SHIP_W / 2;
    ship.y = BUFFER_H - 40;
    ship.shot_timer = 0;
    ship.lives = 3;
    ship.respawn_timer = 0;
    ship.invincible_timer = 120;
}

void ship_update_level(void)
{
    if(power < 9)
        level = 0;
    else if(power < 24)
        level = 1;
    else if(power < 39)
        level = 2;
    else if(power < 59)
        level = 3;
    else if(power < 79)
        level = 4;
    else if(power < 99)
        level = 5;
    else
        level = 6;
}

void ship_fire(void)
{
    int x = ship.x + SHIP_W / 2;
    int y = ship.y;

    al_play_sample(sample_shot, 0.3, 0, 1.0,
                   ALLEGRO_PLAYMODE_ONCE, NULL);

    switch(level)
    {
        case 0:
            shots_add_ship(x, y, 0);
            break;

        case 1:
            shots_add_ship(x - 3, y, 0);
            shots_add_ship(x + 3, y, 0);
            break;

        case 2:
            shots_add_ship(x, y, 0);
            shots_add_ship(x - 5, y, -1);
            shots_add_ship(x + 5, y, 1);
            break;

        case 3:
        case 4:
            shots_add_ship(x - 4, y, 0);
            shots_add_ship(x + 4, y, 0);
            shots_add_ship(x - 8, y, -1);
            shots_add_ship(x + 8, y, 1);
            break;

        default:
            shots_add_ship(x, y, 0);
            shots_add_ship(x - 6, y, 0);
            shots_add_ship(x + 6, y, 0);
            shots_add_ship(x - 10, y, -1);
            shots_add_ship(x + 10, y, 1);
            break;
    }
}

void shots_graze_update(void)
{
    int ship_x1 = ship.x;
    int ship_y1 = ship.y;
    int ship_x2 = ship.x + SHIP_W;
    int ship_y2 = ship.y + SHIP_H;

    int hit_x1 = ship.x + HITBOX_DIST_X;
    int hit_y1 = ship.y + HITBOX_DIST_Y;
    int hit_x2 = hit_x1 + SHIP_HITBOX_W;
    int hit_y2 = hit_y1 + SHIP_HITBOX_H;

    for(int i = 0; i < SHOTS_N; i++)
    {
        if(!shots[i].used || shots[i].ship || shots[i].grazed)
            continue;

        int sx1 = shots[i].x;
        int sy1 = shots[i].y;
        int sx2 = sx1 + ALIEN_SHOT_W;
        int sy2 = sy1 + ALIEN_SHOT_H;

        bool near_ship = collide(ship_x1, ship_y1, ship_x2, ship_y2,
                                 sx1, sy1, sx2, sy2);

        bool hit_ship = collide(hit_x1, hit_y1, hit_x2, hit_y2,
                                sx1, sy1, sx2, sy2);

        if(near_ship && !hit_ship)
        {
            graze++;
            score += key[ALLEGRO_KEY_LSHIFT] ? 30 : 10;
            shots[i].grazed = true;
        }
    }
}

void ship_update(void)
{
    if(ship.lives < 0)
        return;

    if(ship.respawn_timer)
    {
        ship.respawn_timer--;
        return;
    }

    int speed = key[ALLEGRO_KEY_LSHIFT] ? FOCUS_SPEED : SHIP_SPEED;

    if(key[ALLEGRO_KEY_LEFT])  ship.x -= speed;
    if(key[ALLEGRO_KEY_RIGHT]) ship.x += speed;
    if(key[ALLEGRO_KEY_UP])    ship.y -= speed;
    if(key[ALLEGRO_KEY_DOWN])  ship.y += speed;

    if(ship.x < 0) ship.x = 0;
    if(ship.y < 0) ship.y = 0;
    if(ship.x > SHIP_MAX_X) ship.x = SHIP_MAX_X;
    if(ship.y > SHIP_MAX_Y) ship.y = SHIP_MAX_Y;

    ship_update_level();

    if(ship.invincible_timer)
    {
        ship.invincible_timer--;
    }
    else
    {
        shots_graze_update();

        if(shots_collide(true,
                         ship.x + HITBOX_DIST_X,
                         ship.y + HITBOX_DIST_Y,
                         SHIP_HITBOX_W,
                         SHIP_HITBOX_H))
        {
            int x = ship.x + SHIP_W / 2;
            int y = ship.y + SHIP_H / 2;

            fx_add(false, x, y);
            fx_add(false, x + 4, y + 2);
            fx_add(false, x - 2, y - 4);
            fx_add(false, x + 1, y - 5);

            ship.lives--;
            ship.respawn_timer = 90;
            ship.invincible_timer = 180;

            if(power > 20)
                power -= 20;
            else
                power = 0;
        }
    }

    if(ship.shot_timer)
    {
        ship.shot_timer--;
    }
    else if(key[ALLEGRO_KEY_Z])
    {
        ship_fire();
        ship.shot_timer = 5;
    }
}

void ship_draw(void)
{
    if(ship.lives < 0)
        return;

    if(ship.respawn_timer)
        return;

    if(((ship.invincible_timer / 2) % 3) == 1)
        return;

    al_draw_bitmap(sprites.ship, ship.x, ship.y, 0);

    if(key[ALLEGRO_KEY_LSHIFT])
    {
        al_draw_filled_rectangle(ship.x + HITBOX_DIST_X,
                                 ship.y + HITBOX_DIST_Y,
                                 ship.x + HITBOX_DIST_X + SHIP_HITBOX_W,
                                 ship.y + HITBOX_DIST_Y + SHIP_HITBOX_H,
                                 al_map_rgb(0, 0, 255));
    }
}

typedef enum ALIEN_TYPE
{
    ALIEN_TYPE_BUG = 0,
    ALIEN_TYPE_ARROW,
    ALIEN_TYPE_TANK,
    ALIEN_TYPE_N
} ALIEN_TYPE;

typedef struct ALIEN
{
    int x, y;
    ALIEN_TYPE type;
    int shot_timer;
    int blink;
    int life;
    bool used;
} ALIEN;

#define ALIENS_N 16
ALIEN *aliens;

void aliens_reset(void)
{
    for(int i = 0; i < ALIENS_N; i++)
        aliens[i].used = false;
}

void aliens_init(void)
{
    aliens = malloc(sizeof(ALIEN) * ALIENS_N);
    must_init(aliens != NULL, "aliens allocation");
    aliens_reset();
}

void aliens_deinit(void)
{
    free(aliens);
    aliens = NULL;
}

void aliens_update(void)
{
    wave = frames / (60 * 20);

    int spawn_interval = 120 - wave * 10;
    if(spawn_interval < 45)
        spawn_interval = 45;

    int max_quota = 4 + wave;
    if(max_quota > 8)
        max_quota = 8;

    int new_quota = (frames % spawn_interval) ? 0 : between(2, max_quota);
    int new_x = between(10, BUFFER_W - 50);

    for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
        {
            if(new_quota > 0)
            {
                new_x += between(40, 80);

                if(new_x > BUFFER_W - 60)
                    new_x -= BUFFER_W - 60;

                aliens[i].x = new_x;
                aliens[i].y = between(-40, -30);
                aliens[i].type = between(0, ALIEN_TYPE_N);
                aliens[i].shot_timer = between(1, 99);
                aliens[i].blink = 0;
                aliens[i].used = true;

                switch(aliens[i].type)
                {
                    case ALIEN_TYPE_BUG:
                        aliens[i].life = 4;
                        break;

                    case ALIEN_TYPE_ARROW:
                        aliens[i].life = 2;
                        break;

                    case ALIEN_TYPE_TANK:
                        aliens[i].life = 12;
                        break;

                    default:
                        aliens[i].life = 1;
                        break;
                }

                new_quota--;
            }

            continue;
        }

        switch(aliens[i].type)
        {
            case ALIEN_TYPE_BUG:
                if(frames % 2)
                    aliens[i].y++;
                break;

            case ALIEN_TYPE_ARROW:
                aliens[i].y++;
                break;

            case ALIEN_TYPE_TANK:
                if(!(frames % 4))
                    aliens[i].y++;
                break;

            default:
                aliens[i].y++;
                break;
        }

        if(aliens[i].y >= BUFFER_H)
        {
            aliens[i].used = false;
            continue;
        }

        if(aliens[i].blink)
            aliens[i].blink--;

        if(shots_collide(false,
                         aliens[i].x,
                         aliens[i].y,
                         ALIEN_W[aliens[i].type],
                         ALIEN_H[aliens[i].type]))
        {
            aliens[i].life--;
            aliens[i].blink = 4;
        }

        int cx = aliens[i].x + ALIEN_W[aliens[i].type] / 2;
        int cy = aliens[i].y + ALIEN_H[aliens[i].type] / 2;

        if(aliens[i].life <= 0)
        {
            fx_add(false, cx, cy);

            switch(aliens[i].type)
            {
                case ALIEN_TYPE_BUG:
                    score += 200;
                    if(power < MAX_POWER)
                        power++;
                    break;

                case ALIEN_TYPE_ARROW:
                    score += 150;
                    if(power < MAX_POWER)
                        power++;
                    break;

                case ALIEN_TYPE_TANK:
                    score += 800;
                    fx_add(false, cx - 10, cy - 4);
                    fx_add(false, cx + 4, cy + 10);
                    fx_add(false, cx + 8, cy + 8);

                    if(power < MAX_POWER - 1)
                        power += 2;
                    else
                        power = MAX_POWER;
                    break;

                default:
                    break;
            }

            aliens[i].used = false;
            continue;
        }

        aliens[i].shot_timer--;

        if(aliens[i].shot_timer == 0)
        {
            switch(aliens[i].type)
            {
                case ALIEN_TYPE_BUG:
                    shots_add_alien(false, cx, cy);
                    aliens[i].shot_timer = 150;
                    break;

                case ALIEN_TYPE_ARROW:
                    shots_add_alien(true, cx, aliens[i].y);
                    aliens[i].shot_timer = 80;
                    break;

                case ALIEN_TYPE_TANK:
                    shots_add_alien(true, cx - 5, cy);
                    shots_add_alien(true, cx + 5, cy);
                    shots_add_alien(true, cx - 5, cy + 8);
                    shots_add_alien(true, cx + 5, cy + 8);
                    aliens[i].shot_timer = 200;
                    break;

                default:
                    break;
            }
        }
    }
}

void aliens_draw(void)
{
    for(int i = 0; i < ALIENS_N; i++)
    {
        if(!aliens[i].used)
            continue;

        if(aliens[i].blink > 2)
            continue;

        al_draw_bitmap(sprites.alien[aliens[i].type], aliens[i].x, aliens[i].y, 0);
    }
}

typedef struct STAR
{
    float y;
    float speed;
} STAR;

#define STARS_N ((BUFFER_W / 2) - 1)
STAR *stars;

void stars_reset(void)
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y = between_f(0, BUFFER_H);
        stars[i].speed = between_f(0.1, 1);
    }
}

void stars_init(void)
{
    stars = malloc(sizeof(STAR) * STARS_N);
    must_init(stars != NULL, "stars allocation");
    stars_reset();
}

void stars_deinit(void)
{
    free(stars);
    stars = NULL;
}

void stars_update(void)
{
    for(int i = 0; i < STARS_N; i++)
    {
        stars[i].y += stars[i].speed;

        if(stars[i].y >= BUFFER_H)
        {
            stars[i].y = 0;
            stars[i].speed = between_f(0.1, 1);
        }
    }
}

void stars_draw(void)
{
    float star_x = 1.5;

    for(int i = 0; i < STARS_N; i++)
    {
        float l = stars[i].speed * 0.8;
        al_draw_pixel(star_x, stars[i].y, al_map_rgb_f(l, l, l));
        star_x += 2;
    }
}

ALLEGRO_FONT* font;
long score_display;

void hud_init(void)
{
    font = al_create_builtin_font();
    must_init(font, "font");

    score_display = 0;
}

void hud_deinit(void)
{
    al_destroy_font(font);
}

void hud_update(void)
{
    if(frames % 2)
        return;

    for(long i = 5; i > 0; i--)
    {
        long diff = 1 << i;

        if(score_display <= score - diff)
            score_display += diff;
    }
}

void hud_draw_start_screen(void)
{
    al_draw_text(font,
                 al_map_rgb_f(1, 1, 1),
                 BUFFER_W / 2,
                 BUFFER_H / 2 - 35,
                 ALLEGRO_ALIGN_CENTER,
                 "SPACE SHOOTER");

    al_draw_text(font,
                 al_map_rgb_f(1, 1, 1),
                 BUFFER_W / 2,
                 BUFFER_H / 2 - 10,
                 ALLEGRO_ALIGN_CENTER,
                 "Setas: mover | Z: atirar | SHIFT: foco");

    al_draw_text(font,
                 al_map_rgb_f(1, 1, 1),
                 BUFFER_W / 2,
                 BUFFER_H / 2 + 8,
                 ALLEGRO_ALIGN_CENTER,
                 "ENTER: iniciar | ESC: sair");

    al_draw_textf(font,
                  al_map_rgb_f(1, 1, 1),
                  BUFFER_W / 2,
                  BUFFER_H / 2 + 30,
                  ALLEGRO_ALIGN_CENTER,
                  "HiScore: %06ld",
                  hiscore);
}

void hud_draw(void)
{
    if(!game_started)
    {
        hud_draw_start_screen();
        return;
    }

    long shown_highscore = score > hiscore ? score_display : hiscore;

    al_draw_textf(font,
                  al_map_rgb_f(1, 1, 1),
                  1, 1,
                  0,
                  "Score: %06ld  HiScore: %06ld",
                  score_display,
                  shown_highscore);

    al_draw_textf(font,
                  al_map_rgb_f(1, 1, 1),
                  165, 1,
                  0,
                  "Power: %02d Level: %d",
                  power,
                  level);

    al_draw_textf(font,
                  al_map_rgb_f(1, 1, 1),
                  1, 20,
                  0,
                  "Graze: %d Wave: %d",
                  graze,
                  wave);

    int spacing = LIFE_W + 1;

    for(int i = 0; i < ship.lives; i++)
        al_draw_bitmap(sprites.life, 1 + i * spacing, 10, 0);

    if(frames < 180)
    {
        al_draw_text(font,
                     al_map_rgb_f(1, 1, 1),
                     BUFFER_W / 2,
                     BUFFER_H / 2,
                     ALLEGRO_ALIGN_CENTER,
                     "Stage ??? ~ Somewhere in Space");
    }
    else if(frames < 210 && frames % 2)
    {
        al_draw_text(font,
                     al_map_rgb_f(1, 1, 1),
                     BUFFER_W / 2,
                     BUFFER_H / 2,
                     ALLEGRO_ALIGN_CENTER,
                     "Stage ??? ~ Somewhere in Space");
    }

    if(ship.lives < 0)
    {
        al_draw_text(font,
                     al_map_rgb_f(1, 1, 1),
                     BUFFER_W / 2,
                     BUFFER_H / 2,
                     ALLEGRO_ALIGN_CENTER,
                     "G A M E  O V E R");

        al_draw_text(font,
                     al_map_rgb_f(1, 1, 1),
                     BUFFER_W / 2,
                     BUFFER_H / 2 + 15,
                     ALLEGRO_ALIGN_CENTER,
                     "R: reiniciar | ESC: sair");
    }
}

void save_update(void)
{
    if(ship.lives < 0 && !score_saved)
    {
        if(score > hiscore)
        {
            hiscore = score;
            save_highscore(hiscore);
        }

        score_saved = true;
    }
}

void game_reset(void)
{
    frames = 0;
    score = 0;
    score_display = 0;
    power = 0;
    level = 0;
    graze = 0;
    wave = 0;
    score_saved = false;

    ship_init();
    shots_reset();
    fx_reset();
    aliens_reset();
    stars_reset();
}

int main(void)
{
    srand((unsigned int)time(NULL));

    must_init(al_init(), "allegro");
    must_init(al_install_keyboard(), "keyboard");
    must_init(al_init_image_addon(), "image");
    must_init(al_init_primitives_addon(), "primitives");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    must_init(timer, "timer");

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    must_init(queue, "queue");

    disp_init();
    audio_init();
    sprites_init();
    hud_init();

    al_attach_audio_stream_to_mixer(music, al_get_default_mixer());

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    keyboard_init();
    fx_init();
    shots_init();
    ship_init();
    aliens_init();
    stars_init();

    hiscore = load_highscore();

    frames = 0;
    score = 0;
    power = 0;
    level = 0;
    graze = 0;
    wave = 0;
    score_saved = false;
    game_started = false;

    bool done = false;
    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer(timer);

    while(true)
    {
        al_wait_for_event(queue, &event);
        keyboard_update(&event);

        switch(event.type)
        {
            case ALLEGRO_EVENT_TIMER:
                if(key[ALLEGRO_KEY_ESCAPE])
                    done = true;

                if(!game_started)
                {
                    stars_update();

                    if(key[ALLEGRO_KEY_ENTER])
                    {
                        game_started = true;
                        game_reset();
                    }
                }
                else
                {
                    if(ship.lives < 0 && key[ALLEGRO_KEY_R])
                    {
                        game_reset();
                    }
                    else
                    {
                        fx_update();
                        shots_update();
                        stars_update();
                        ship_update();
                        aliens_update();
                        hud_update();
                        save_update();

                        frames++;
                    }
                }

                redraw = true;
                break;

            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                done = true;
                break;
        }

        if(done)
            break;

        if(redraw && al_is_event_queue_empty(queue))
        {
            disp_pre_draw();
            al_clear_to_color(al_map_rgb(0, 0, 0));

            stars_draw();

            if(game_started)
            {
                aliens_draw();
                shots_draw();
                fx_draw();
                ship_draw();
            }

            hud_draw();
            disp_post_draw();

            redraw = false;
        }
    }

    stars_deinit();
    aliens_deinit();
    shots_deinit();
    fx_deinit();

    sprites_deinit();
    hud_deinit();
    audio_deinit();
    disp_deinit();

    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}
