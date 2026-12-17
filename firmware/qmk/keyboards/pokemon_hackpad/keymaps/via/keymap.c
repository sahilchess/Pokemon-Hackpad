// Pokemon Hackpad - VIA keymap
// XIAO RP2040 | 2x3 matrix (5 keys + encoder push) | EC11 encoder | 128x32 SSD1306
#include QMK_KEYBOARD_H
#include "dynamic_keymap.h"
#include "keycode_string.h"
#include <stdio.h>
#include <string.h>

enum layers {
    BASE = 0, // productivity
    MEDIA,    // media control
    NAV,      // browser tabs / desktop
    USER1,    // blank, edit in VIA
    USER2,    // blank, edit in VIA
    NUM_LAYERS
};

enum custom_keycodes {
    SCRN_PASTE = QK_KB_0,
    OLED_MODE  = QK_KB_1,
    ENC_CYCLE  = QK_KB_2
};

// Shown to the user as Mode 1 / 2 / 3
enum oled_modes {
    OLED_MODE_CONFIG      = 0, // Mode 1: config only
    OLED_MODE_CONFIG_ANIM = 1, // Mode 2: config -> animation when idle
    OLED_MODE_FULL        = 2, // Mode 3: config -> status -> animation when idle
    OLED_MODE_COUNT
};

#define KEY1_ROW             0
#define KEY1_COL             0
#define LAYER_PEEK_MS        2000
#define MODE_TOAST_MS        1500
#define IDLE_TIMEOUT_MS      10000
#define ENC_BOOT_HOLD_MS     3000
#define SCRN_PASTE_DELAY_MS  1500

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Key1 = screenshot+paste, Key2 = save, bottom row = copy / paste / undo
    [BASE] = LAYOUT(
        SCRN_PASTE, C(KC_S), ENC_CYCLE,
        C(KC_C),    C(KC_V), C(KC_Z)
    ),
    // Play/pause, mute / prev, next, stop
    [MEDIA] = LAYOUT(
        KC_MPLY, KC_MUTE, ENC_CYCLE,
        KC_MPRV, KC_MNXT, KC_MSTP
    ),
    // Super (overview/launcher), reopen closed tab / close tab, new tab, terminal
    [NAV] = LAYOUT(
        KC_LGUI, C(S(KC_T)), ENC_CYCLE,
        C(KC_W), C(KC_T),    C(A(KC_T))
    ),
    // Blank layers for VIA. ENC_CYCLE kept so you can always leave them.
    [USER1] = LAYOUT(
        KC_NO, KC_NO, ENC_CYCLE,
        KC_NO, KC_NO, KC_NO
    ),
    [USER2] = LAYOUT(
        KC_NO, KC_NO, ENC_CYCLE,
        KC_NO, KC_NO, KC_NO
    )
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },          // volume
    [MEDIA] = { ENCODER_CCW_CW(KC_LEFT, KC_RGHT) },          // seek
    [NAV]   = { ENCODER_CCW_CW(C(KC_PGUP), C(KC_PGDN)) },    // prev/next tab
    [USER1] = { ENCODER_CCW_CW(KC_NO, KC_NO) },
    [USER2] = { ENCODER_CCW_CW(KC_NO, KC_NO) }
};
#endif

#include "anim_frames.h"


// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------
static uint8_t  cur_oled_mode     = OLED_MODE_FULL;
static uint32_t layer_peek_timer  = 0;
static uint32_t last_activity     = 0;
static uint32_t mode_toast_timer  = 0;
static bool     show_mode_toast   = false;
static bool     enc_held          = false; // ENC_CYCLE physically held
static bool     enc_boot_armed    = false; // hold-to-bootloader still pending
static uint32_t enc_press_timer   = 0;
static bool     scrn_paste_active = false;
static uint32_t scrn_paste_timer  = 0;

static void cycle_oled_mode(void) {
    cur_oled_mode    = (cur_oled_mode + 1) % OLED_MODE_COUNT;
    mode_toast_timer = timer_read32();
    show_mode_toast  = true;
    enc_boot_armed   = false; // a combo is never a bootloader request
}

static bool is_key1(keypos_t k) {
    return k.row == KEY1_ROW && k.col == KEY1_COL;
}

// ---------------------------------------------------------------------------
// Key handling
// ---------------------------------------------------------------------------
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool pressed   = record->event.pressed;
    bool is_switch = !IS_ENCODEREVENT(record->event);

    if (pressed) {
        // Waking from the idle animation re-shows the keybind config
        if (timer_elapsed32(last_activity) > IDLE_TIMEOUT_MS) {
            layer_peek_timer = timer_read32();
        }
        last_activity = timer_read32();
    }

    if (keycode == ENC_CYCLE) {
        if (pressed) {
            // Key 1 already held + encoder press -> cycle OLED mode
            if (matrix_is_on(KEY1_ROW, KEY1_COL)) {
                cycle_oled_mode();
                return false;
            }
            // Encoder press -> next layer; keep holding 3s -> bootloader
            enc_held         = true;
            enc_boot_armed   = true;
            enc_press_timer  = timer_read32();
            layer_move((get_highest_layer(layer_state) + 1) % NUM_LAYERS);
            layer_peek_timer = timer_read32();
        } else {
            enc_held       = false;
            enc_boot_armed = false;
        }
        return false;
    }

    // Encoder held + Key 1 -> cycle OLED mode (Key 1's own action is suppressed)
    if (pressed && enc_held && is_switch && is_key1(record->event.key)) {
        cycle_oled_mode();
        return false;
    }

    switch (keycode) {
        case OLED_MODE:
            if (pressed) cycle_oled_mode();
            return false;

        case SCRN_PASTE:
            if (pressed && !scrn_paste_active) {
                tap_code(KC_PSCR);
                tap_code(KC_ENT);
                tap_code16(A(KC_TAB));
                // Non-blocking wait; Ctrl+V + Enter sent from housekeeping
                scrn_paste_active = true;
                scrn_paste_timer  = timer_read32();
            }
            return false;
    }
    return true;
}

void housekeeping_task_user(void) {
    if (enc_boot_armed && timer_elapsed32(enc_press_timer) >= ENC_BOOT_HOLD_MS) {
        enc_boot_armed = false;
        reset_keyboard();
    }
    if (scrn_paste_active && timer_elapsed32(scrn_paste_timer) >= SCRN_PASTE_DELAY_MS) {
        scrn_paste_active = false;
        tap_code16(C(KC_V));
        tap_code(KC_ENT);
    }
}

layer_state_t layer_state_set_user(layer_state_t state) {
    layer_peek_timer = timer_read32();
    return state;
}

// ---------------------------------------------------------------------------
// OLED
// ---------------------------------------------------------------------------
#ifdef OLED_ENABLE

static void oled_write_21(const char *str) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%-21.21s", str);
    oled_write(buf, false);
}

static void render_idle_gif(bool reset) {
    static uint8_t  frame = 0;
    static uint32_t timer = 0;
    if (reset) {
        frame = 0;
        timer = timer_read32();
        oled_write_raw_P(anim_frames[0], sizeof(anim_frames[0]));
        return;
    }
    if (timer_elapsed32(timer) >= pgm_read_word(&anim_delays[frame])) {
        timer = timer_read32();
        frame = (frame + 1) % ANIM_FRAME_COUNT;
        oled_write_raw_P(anim_frames[frame], sizeof(anim_frames[frame]));
    }
}

// Decode a keycode into at most 6 visible chars. `out` must be >= 8 bytes.
static void format_kc(uint16_t kc, char *out) {
    switch (kc) {
        case KC_NO:      strcpy(out, "----");  return;
        case KC_TRNS:    strcpy(out, "TRNS");  return;
        case SCRN_PASTE: strcpy(out, "SCRN");  return;
        case OLED_MODE:  strcpy(out, "OLED");  return;
        case ENC_CYCLE:  strcpy(out, "LAYER"); return;
    }

    unsigned v = 0;
    const char *fmt = NULL;
    if (kc >= QK_TO && kc <= QK_TO_MAX) { fmt = "TO(%u)"; v = QK_TO_GET_LAYER(kc); }
    else if (kc >= QK_MOMENTARY && kc <= QK_MOMENTARY_MAX) { fmt = "MO(%u)"; v = QK_MOMENTARY_GET_LAYER(kc); }
    else if (kc >= QK_TOGGLE_LAYER && kc <= QK_TOGGLE_LAYER_MAX) { fmt = "TG(%u)"; v = QK_TOGGLE_LAYER_GET_LAYER(kc); }
    else if (kc >= QK_LAYER_TAP_TOGGLE && kc <= QK_LAYER_TAP_TOGGLE_MAX) { fmt = "TT(%u)"; v = QK_LAYER_TAP_TOGGLE_GET_LAYER(kc); }
    else if (kc >= QK_ONE_SHOT_LAYER && kc <= QK_ONE_SHOT_LAYER_MAX) { fmt = "OSL(%u)"; v = QK_ONE_SHOT_LAYER_GET_LAYER(kc); }
    else if (kc >= QK_DEF_LAYER && kc <= QK_DEF_LAYER_MAX) { fmt = "DF(%u)"; v = QK_DEF_LAYER_GET_LAYER(kc); }
    else if (kc >= QK_MACRO && kc <= QK_MACRO_MAX) { fmt = "M%u"; v = kc - QK_MACRO; }

    char tmp[16];
    if (fmt) {
        snprintf(tmp, sizeof(tmp), fmt, v & 0x7F);
        snprintf(out, 8, "%.6s", tmp);
        return;
    }

    const char *raw = get_keycode_string(kc);
    if (raw && raw[0] != '\0') {
        // Strip every "KC_" (KC_VOLU -> VOLU, C(KC_C) -> C(C))
        char clean[24];
        size_t j = 0;
        for (size_t i = 0; raw[i] != '\0' && j < sizeof(clean) - 1; i++) {
            if (raw[i] == 'K' && raw[i + 1] == 'C' && raw[i + 2] == '_') {
                i += 2;
                continue;
            }
            clean[j++] = raw[i];
        }
        clean[j] = '\0';
        snprintf(out, 8, "%.6s", clean);
    } else {
        snprintf(tmp, sizeof(tmp), "0x%04X", (unsigned)kc);
        snprintf(out, 8, "%.6s", tmp);
    }
}

static void draw_config(void) {
    uint8_t layer = get_highest_layer(layer_state);
    char k[2][3][8], ccw[8], cw[8], row[32];

    for (uint8_t r = 0; r < 2; r++) {
        for (uint8_t c = 0; c < 3; c++) {
            format_kc(dynamic_keymap_get_keycode(layer, r, c), k[r][c]);
        }
    }
    format_kc(dynamic_keymap_get_encoder(layer, 0, false), ccw);
    format_kc(dynamic_keymap_get_encoder(layer, 0, true), cw);

    oled_set_cursor(0, 0);
    snprintf(row, sizeof(row), "Layer %u", (unsigned)layer);
    oled_write_21(row);
    for (uint8_t r = 0; r < 2; r++) {
        snprintf(row, sizeof(row), "%-6.6s %-6.6s %-7.7s", k[r][0], k[r][1], k[r][2]);
        oled_write_21(row);
    }
    snprintf(row, sizeof(row), "KNOB:%-6.6s / %-7.7s", ccw, cw);
    oled_write_21(row);
}

static void draw_status_info(void) {
    char row[32];
    oled_set_cursor(0, 0);
    oled_write_21("Pokemon Hackpad");
    snprintf(row, sizeof(row), "Layer: %u", (unsigned)get_highest_layer(layer_state));
    oled_write_21(row);
    oled_write_21(host_keyboard_led_state().caps_lock ? "CAPS: ON" : "CAPS: off");
    oled_write_21("sahilchess");
}

static void draw_mode_toast(void) {
    oled_set_cursor(0, 0);
    switch (cur_oled_mode) {
        case OLED_MODE_CONFIG:
            oled_write_21("MODE 1: CONFIG");
            oled_write_21("Keybinds + layer");
            oled_write_21("shown at all times.");
            oled_write_21("");
            break;
        case OLED_MODE_CONFIG_ANIM:
            oled_write_21("MODE 2: CONFIG+ANIM");
            oled_write_21("Keybinds + layer,");
            oled_write_21("Pokemon animation");
            oled_write_21("after 10s idle.");
            break;
        default:
            oled_write_21("MODE 3: FULL CYCLE");
            oled_write_21("Keybinds -> status");
            oled_write_21("-> Pokemon animation");
            oled_write_21("after 10s idle.");
            break;
    }
}

enum views { VIEW_NONE, VIEW_TOAST, VIEW_CONFIG, VIEW_INFO, VIEW_GIF };

bool oled_task_user(void) {
    static uint8_t last_view = VIEW_NONE;
    uint8_t view;

    if (show_mode_toast && timer_elapsed32(mode_toast_timer) >= MODE_TOAST_MS) {
        show_mode_toast = false;
    }

    bool idle = timer_elapsed32(last_activity) > IDLE_TIMEOUT_MS;
    bool peek = timer_elapsed32(layer_peek_timer) < LAYER_PEEK_MS;

    if (show_mode_toast) {
        view = VIEW_TOAST;
    } else if (cur_oled_mode == OLED_MODE_CONFIG) {
        view = VIEW_CONFIG;                                   // Mode 1
    } else if (cur_oled_mode == OLED_MODE_CONFIG_ANIM) {
        view = idle ? VIEW_GIF : VIEW_CONFIG;                 // Mode 2
    } else if (peek) {
        view = VIEW_CONFIG;                                   // Mode 3: keybinds
    } else {
        view = idle ? VIEW_GIF : VIEW_INFO;                   // Mode 3: status -> anim
    }

    bool entering = (view != last_view);
    if (entering) {
        oled_clear(); // also wipes GIF pixels in columns 126-127
        last_view = view;
    }

    switch (view) {
        case VIEW_TOAST:  draw_mode_toast();          break; // redrawn each tick so repeat cycles update
        case VIEW_CONFIG: draw_config();              break;
        case VIEW_GIF:    render_idle_gif(entering);  break;
        default:          draw_status_info();         break;
    }
    return false;
}

#endif // OLED_ENABLE
