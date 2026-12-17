#include "status.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "%s:%d: failed %s\n", __FILE__, __LINE__, #condition); \
    exit(EXIT_FAILURE); \
} } while (0)

typedef struct {
    uint8_t bytes[STATUS_BYTES];
    int speed, current, temp, flags, seq;
    status_result_t result;
} test_frame;

static const test_frame examples[] = {
    {{0,0,0,0,0,0,0,0}, 0,0,0,0,0, STATUS_OK},
    {{0x64,0,0xfa,0,0x2d,5,1,0xb7}, 100,250,45,5,1, STATUS_OK},
    {{0x9c,0xff,0xf4,1,0xf9,2,2,0x6f}, -100,500,-7,2,2, STATUS_OK},
    {{0xff,0x7f,0xff,0xff,0x7f,7,0xff,7}, 32767,65535,127,7,255, STATUS_OK},
    {{0,0x80,0,0,0x80,0,0,0}, -32768,0,-128,0,0, STATUS_OK},
    {{0x2c,1,0,1,0x18,1,0x2a,0x1f}, 300,256,24,1,42, STATUS_OK},
    {{0x38,0xff,1,0,0x1e,4,0xfe,0x22}, -200,1,30,4,254, STATUS_OK},
    /* Bit 1 changed in the flags. The original checksum is still B7. */
    {{0x64,0,0xfa,0,0x2d,7,1,0xb7}, 0,0,0,0,0, STATUS_BAD_CHECKSUM}
};

static void check_frame(const test_frame *t)
{
    status_t s = {.speed_centirad_s = 123, .flags = 0xff};
    CHECK(status_decode(t->bytes, &s) == t->result);
    if (t->result != STATUS_OK) {
        CHECK(s.speed_centirad_s == 123 && s.flags == 0xff);
        return;
    }
    CHECK(s.speed_centirad_s == t->speed && s.current_ma == t->current);
    CHECK(s.temperature_c == t->temp && s.sequence == t->seq);
    CHECK(s.flags == t->flags);
    CHECK(s.overcurrent == (t->flags % 2 != 0));
    CHECK(s.overtemperature == (t->flags / 2 % 2 != 0));
    CHECK(s.encoder_fault == (t->flags / 4 % 2 != 0));
}

int main(void)
{
    for (size_t i = 0; i < sizeof examples / sizeof examples[0]; ++i)
        check_frame(&examples[i]);
    puts("PASS  8 reference frames");
    return 0;
}
