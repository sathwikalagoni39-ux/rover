#include "status.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    uint8_t bytes[STATUS_BYTES] = {0x64,0,0xfa,0,0x2d,5,1,0xb7};
    if (argc != 1 && argc != STATUS_BYTES + 1) {
        fprintf(stderr, "Usage: %s [eight hexadecimal bytes]\n", argv[0]);
        return 2;
    }
    for (int i = 1; i < argc; ++i) {
        char *end;
        errno = 0;
        unsigned long n = strtoul(argv[i], &end, 16);
        if (errno || end == argv[i] || *end || n > 255) {
            fprintf(stderr, "Invalid hex byte: %s\n", argv[i]);
            return 2;
        }
        bytes[i - 1] = (uint8_t)n;
    }
    status_t s;
    if (status_decode(bytes, &s) != STATUS_OK) {
        fputs("Checksum mismatch. Frame rejected.\n", stderr);
        return 1;
    }
    printf("Checksum:        PASSED\nWheel speed:     %.2f rad/s\n"
           "Motor current:   %u mA\nTemperature:     %d C\n"
           "Overcurrent:     %s\nOvertemperature: %s\nEncoder fault:   %s\n"
           "Sequence:        %u\n",
           s.speed_centirad_s / 100.0, (unsigned)s.current_ma, (int)s.temperature_c,
           s.overcurrent ? "YES" : "NO", s.overtemperature ? "YES" : "NO",
           s.encoder_fault ? "YES" : "NO", (unsigned)s.sequence);
    return 0;
}
