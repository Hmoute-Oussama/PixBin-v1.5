#include "bmp.h"

void readBMP(const char *filename, BMPFileHeader *fileHeader, BMPInfoHeader *infoHeader, Pixel **pixels) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Erreur : impossible d'ouvrir %s\n", filename);
        exit(1);
    }

    fread(fileHeader, sizeof(BMPFileHeader), 1, file);
    fread(infoHeader, sizeof(BMPInfoHeader), 1, file);

     
    if (fileHeader->type != 0x4D42) {
        printf("Ce n'est pas un fichier BMP valide.\n");
        fclose(file);
        exit(1);
    }

    *pixels = (Pixel *)malloc(infoHeader->width * infoHeader->height * sizeof(Pixel));
    if (*pixels == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        fclose(file);
        exit(1);
    }

    fseek(file, fileHeader->offset, SEEK_SET);
    fread(*pixels, sizeof(Pixel), infoHeader->width * infoHeader->height, file);

    fclose(file);
}

void savePixelsToBin(const char *filename, Pixel *pixels, int width, int height) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Erreur : impossible d'ouvrir %s\n", filename);
        exit(1);
    }

    fwrite(pixels, sizeof(Pixel), width * height, file);
    fclose(file);
}

void createNewBMP(const char *filename, BMPFileHeader fileHeader, BMPInfoHeader infoHeader, Pixel *pixels) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Erreur : impossible de créer %s\n", filename);
        exit(1);
    }

    fwrite(&fileHeader, sizeof(BMPFileHeader), 1, file);
    fwrite(&infoHeader, sizeof(BMPInfoHeader), 1, file);
    fwrite(pixels, sizeof(Pixel), infoHeader.width * infoHeader.height, file);

    fclose(file);
}
