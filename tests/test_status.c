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

/* Additional cases packed independently using Python struct.pack("<hHbBB"). */
static const test_frame extra[] = {
    {{0x01,0x00,0x00,0x01,0x00,0x01,0xff,0xfe}, 1,256,0,1,255, STATUS_OK},
    {{0xff,0xff,0x00,0x00,0xff,0x00,0x00,0xff}, -1,0,-1,0,0, STATUS_OK},
    {{0x00,0x01,0x01,0x00,0x01,0x02,0x01,0x02}, 256,1,1,2,1, STATUS_OK},
    {{0x00,0xff,0x00,0x80,0x80,0x03,0x7f,0x83}, -256,32768,-128,3,127, STATUS_OK},
    {{0x05,0x02,0x34,0x12,0x17,0x04,0x80,0xb2}, 517,4660,23,4,128, STATUS_OK},
    {{0x0c,0xfe,0xfe,0xff,0xf6,0x05,0x63,0x63}, -500,65534,-10,5,99, STATUS_OK},
    {{0xf4,0x01,0xd2,0x04,0x63,0x06,0x0d,0x4b}, 500,1234,99,6,13, STATUS_OK},
    {{0xff,0x00,0xff,0x00,0x7f,0x07,0xfe,0x86}, 255,255,127,7,254, STATUS_OK},
    {{0x01,0x80,0x01,0x01,0x00,0xf8,0x02,0x7b}, -32767,257,0,248,2, STATUS_OK},
    {{0xfe,0x7f,0x00,0x00,0x01,0xff,0x03,0x7c}, 32766,0,1,255,3, STATUS_OK},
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
    for (size_t i = 0; i < sizeof extra / sizeof extra[0]; ++i)
        check_frame(&extra[i]);
    puts("PASS  10 additional frames");

    status_t s = {.sequence = 99};
    uint8_t buf[STATUS_BYTES + 1] = {0};
    CHECK(status_decode(NULL, &s) == STATUS_BAD_ARGUMENT);
    CHECK(status_decode(buf, NULL) == STATUS_BAD_ARGUMENT);
    for (size_t n = 0; n < STATUS_BYTES; ++n)
        CHECK(status_decode_n(buf, n, &s) == STATUS_BAD_LENGTH);
    CHECK(status_decode_n(buf, sizeof buf, &s) == STATUS_BAD_LENGTH);
    CHECK(s.sequence == 99);
    puts("PASS  null arguments and incorrect lengths");

    /* Generate bytes from signed counts, then check the round trip. */
    for (int32_t count = -32768; count <= 32767; ++count) {
        const uint16_t raw = (uint16_t)count;
        buf[0] = (uint8_t)raw;
        buf[1] = (uint8_t)(raw / 256u);
        buf[7] = buf[0] ^ buf[1];
        CHECK(status_decode(buf, &s) == STATUS_OK);
        CHECK(s.speed_centirad_s == count);
    }
    puts("PASS  all 65,536 speed encodings");

    test_frame damaged = examples[1];
    damaged.result = STATUS_BAD_CHECKSUM;
    for (size_t i = 0; i < STATUS_BYTES; ++i) {
        for (unsigned bit = 0; bit < 8; ++bit) {
            damaged.bytes[i] ^= (uint8_t)(1u << bit);
            check_frame(&damaged);
            damaged.bytes[i] = examples[1].bytes[i];
        }
    }
    puts("PASS  all 64 single-bit changes to the sample frame rejected");

    /* Same bit changed in two bytes leaves XOR unchanged. */
    damaged.bytes[4] ^= 2u;
    damaged.bytes[5] ^= 2u;
    CHECK(status_decode(damaged.bytes, &s) == STATUS_OK);
    CHECK(s.temperature_c == 47 && s.overtemperature);
    puts("PASS  documented XOR blind spot reproduced");
    return 0;
}
