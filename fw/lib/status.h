#ifndef ROVER_STATUS_H
#define ROVER_STATUS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { STATUS_BYTES = 8 };
typedef enum {
    STATUS_OK = 0,
    STATUS_BAD_ARGUMENT,
    STATUS_BAD_LENGTH,
    STATUS_BAD_CHECKSUM
} status_result_t;

typedef struct {
    int16_t speed_centirad_s;  /* Signed count, 100 counts per rad/s */
    uint16_t current_ma;
    int8_t temperature_c;
    uint8_t flags;             /* Preserve reserved bits for diagnostics. */
    uint8_t sequence;
    bool overcurrent;
    bool overtemperature;
    bool encoder_fault;
} status_t;

/* Caller guarantees eight readable bytes. On any failure, *out stays unchanged. */
status_result_t status_decode(const uint8_t buf[STATUS_BYTES], status_t *out);
/* Use at input boundaries where the frame length is not guaranteed. */
status_result_t status_decode_n(const uint8_t *buf, size_t len, status_t *out);
#endif
