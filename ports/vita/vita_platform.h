/* vita_platform.h - PS Vita platform helpers (paths, case-insensitive lookup, clocks, logging, input). */
#ifndef MFL_VITA_PLATFORM_H
#define MFL_VITA_PLATFORM_H

#include <stdint.h>
#include <stdio.h>

#define MFL_VITA_DATA_DIR_PRIMARY  "ux0:data/mfl"
#define MFL_VITA_DATA_DIR_FALLBACK "ux0:data/mashed"
#define MFL_VITA_LOG_PATH          "ux0:data/mfl/vita_boot.log"

typedef struct {
    unsigned int buttons;
    float lx, ly;
    float rx, ry;
} mfl_vita_pad;

void mfl_vita_init_platform(void);
void mfl_vita_log(const char *fmt, ...);
uint64_t mfl_vita_ticks_us(void);
const char *mfl_vita_detect_data_dir(void);
int mfl_vita_resolve_path(const char *root, const char *rel_win_path, char *out, size_t out_sz);
void mfl_vita_poll_pad(mfl_vita_pad *pad, float deadzone);

#endif /* MFL_VITA_PLATFORM_H */
