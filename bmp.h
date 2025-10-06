#ifndef BMP_H
#define BMP_H

#include <stdio.h>
#include <stdlib.h>

#pragma pack(push, 1)  

typedef struct {
    unsigned short type;        
    unsigned int size;           
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int offset;        
} BMPFileHeader;

typedef struct {
    unsigned int size;           
    int width;
    int height;
    unsigned short planes;
    unsigned short bitCount;     
    unsigned int compression;
    unsigned int imageSize;
    int xPixelsPerM;
    int yPixelsPerM;
    unsigned int colorsUsed;
    unsigned int importantColors;
} BMPInfoHeader;

typedef struct {
    unsigned char b, g, r;      
} Pixel;

#pragma pack(pop)

void readBMP(const char *filename, BMPFileHeader *fileHeader, BMPInfoHeader *infoHeader, Pixel **pixels);
void savePixelsToBin(const char *filename, Pixel *pixels, int width, int height);
void createNewBMP(const char *filename, BMPFileHeader fileHeader, BMPInfoHeader infoHeader, Pixel *pixels);

#endif
