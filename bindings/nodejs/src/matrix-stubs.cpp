// Stub implementation for macOS/Darwin development
// This provides minimal functionality for testing without GPIO hardware

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>

// Stub implementations of led-matrix-c.h functions
extern "C" {

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct LedCanvas;
struct RGBLedMatrix;

struct RGBLedMatrixOptions {
    char *hardware_mapping;
    int rows;
    int cols;
    int chain_length;
    int parallel;
    int pwm_bits;
    int pwm_lsb_nanoseconds;
    int pwm_dither_bits;
    int brightness;
    int scan_mode;
    int row_address_type;
    int multiplexing;
    int disable_hardware_pulsing;
    int show_refresh_rate;
    int inverse_colors;
    char *led_rgb_sequence;
    char *pixel_mapper_config;
    char *panel_type;
    int limit_refresh_rate_hz;
    int disable_busy_waiting;
};

struct RGBLedRuntimeOptions {
    int gpio_slowdown;
    int daemon;
    int drop_privileges;
    int do_gpio_init;
    char *drop_priv_user;
    char *drop_priv_group;
};

// Stub implementations
RGBLedMatrix* led_matrix_create(int rows, int chained, int parallel) {
    return nullptr; // Return null for testing
}

RGBLedMatrix* led_matrix_create_from_options(const RGBLedMatrixOptions *options, const RGBLedRuntimeOptions *runtime_options) {
    return nullptr; // Return null for testing
}

RGBLedMatrix* led_matrix_create_from_options_and_rt_options(const RGBLedMatrixOptions *options, const RGBLedRuntimeOptions *runtime_options) {
    return nullptr; // Return null for testing
}

void led_matrix_delete(RGBLedMatrix *matrix) {
    // No-op
}

LedCanvas* led_matrix_create_offscreen_canvas(RGBLedMatrix *matrix) {
    return nullptr; // Return null for testing
}

LedCanvas* led_matrix_get_canvas(RGBLedMatrix *matrix) {
    return nullptr; // Return null for testing
}

LedCanvas* led_matrix_swap_on_vsync(RGBLedMatrix *matrix, LedCanvas *canvas) {
    return canvas; // Return same canvas
}

void led_canvas_clear(LedCanvas *canvas) {
    // No-op
}

void led_canvas_fill(LedCanvas *canvas, uint8_t r, uint8_t g, uint8_t b) {
    // No-op
}

void led_canvas_set_pixel(LedCanvas *canvas, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    // No-op
}

void led_canvas_set_pixels(LedCanvas *canvas, int x, int y, int width, int height, struct Color *colors) {
    // No-op
}

int led_matrix_get_width(RGBLedMatrix *matrix) {
    return 32; // Default width for testing
}

int led_matrix_get_height(RGBLedMatrix *matrix) {
    return 32; // Default height for testing
}

int led_canvas_get_width(LedCanvas *canvas) {
    return 32; // Default width for testing
}

int led_canvas_get_height(LedCanvas *canvas) {
    return 32; // Default height for testing
}

void led_matrix_set_brightness(RGBLedMatrix *matrix, uint8_t brightness) {
    // No-op
}

uint8_t led_matrix_get_brightness(RGBLedMatrix *matrix) {
    return 100; // Default brightness
}

// Missing macOS functions
char *strchrnul(const char *s, int c) {
    char *result = const_cast<char*>(strchr(s, c));
    return result ? result : const_cast<char*>(s + strlen(s));
}

int getresuid(uid_t *ruid, uid_t *euid, uid_t *suid) {
    *ruid = getuid();
    *euid = geteuid();
    *suid = getuid();
    return 0;
}

int getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid) {
    *rgid = getgid();
    *egid = getegid();
    *sgid = getgid();
    return 0;
}

int setresuid(uid_t ruid, uid_t euid, uid_t suid) {
    return setuid(ruid); // Simplified
}

int setresgid(gid_t rgid, gid_t egid, gid_t sgid) {
    return setgid(rgid); // Simplified
}

} // extern "C"