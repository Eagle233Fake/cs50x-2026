#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: ./recover card.raw\n");
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    uint8_t buf[512];

    int index = 0;
    FILE *output = NULL;
    while (fread(buf, sizeof(uint8_t), 512, input) == 512) {
        if (buf[0] == 0xff && buf[1] == 0xd8 && buf[2] == 0xff && ((buf[3] & 0xe0) == 0xe0)) {
            if (output != NULL) {
                fclose(output);
                index++;
            }

            char filename[8];
            sprintf(filename, "%03d.jpg", index);
            output = fopen(filename, "w");
            if (output == NULL) {
                printf("Could not write file.\n");
                return 1;
            }
            if (fwrite(buf, sizeof(uint8_t), 512, output) != 512) {
                printf("Could not write file.\n");
                return 1;
            }
        } else {
            if (output == NULL) continue;
            if (fwrite(buf, sizeof(uint8_t), 512, output) != 512) {
                printf("Could not write file.\n");
                return 1;
            }
        }
    }

    fclose(input);
    if (output != NULL) fclose(output);
}