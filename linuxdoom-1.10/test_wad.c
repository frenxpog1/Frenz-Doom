#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *f = fopen("doom1.wad", "rb");
    if (!f) {
        printf("ERROR: Cannot open doom1.wad\n");
        return 1;
    }
    
    char header[4];
    if (fread(header, 1, 4, f) != 4) {
        printf("ERROR: Cannot read WAD header\n");
        fclose(f);
        return 1;
    }
    
    printf("WAD header: %.4s\n", header);
    
    // Read number of lumps
    int numlumps;
    if (fread(&numlumps, 4, 1, f) != 1) {
        printf("ERROR: Cannot read numlumps\n");
        fclose(f);
        return 1;
    }
    
    printf("Number of lumps: %d\n", numlumps);
    
    fclose(f);
    printf("WAD file appears to be readable\n");
    return 0;
}