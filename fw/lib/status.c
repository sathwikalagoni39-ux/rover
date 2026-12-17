#include "status.h"

static uint16_t read_le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

status_result_t status_decode_n(const uint8_t *buf, size_t len, status_t *out)
{
    if (!buf || !out)
        return STATUS_BAD_ARGUMENT;
    if (len != STATUS_BYTES)
        return STATUS_BAD_LENGTH;

    uint8_t checksum = 0;
    for (size_t i = 0; i < STATUS_BYTES - 1; ++i)
        checksum ^= buf[i];
    if (checksum != buf[STATUS_BYTES - 1])
        return STATUS_BAD_CHECKSUM;

    /* Decode two's complement in a wider type so all narrowing casts fit. */
    const int32_t speed = read_le16(buf);
    const int16_t temp = buf[4];
    const uint8_t flags = buf[5];
    *out = (status_t) {
        .speed_centirad_s = (int16_t)(speed >= 32768 ? speed - 65536 : speed),
        .current_ma = read_le16(buf + 2),
        .temperature_c = (int8_t)(temp >= 128 ? temp - 256 : temp),
        .flags = flags,
        .sequence = buf[6],
        .overcurrent = (flags & (1u << 0)) != 0,
        .overtemperature = (flags & (1u << 1)) != 0,
        .encoder_fault = (flags & (1u << 2)) != 0
    };
    return STATUS_OK;
}

status_result_t status_decode(const uint8_t buf[STATUS_BYTES], status_t *out)
{
    return status_decode_n(buf, STATUS_BYTES, out);
}
