#include "bmp.h"

int main() {
    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;  
    Pixel *pixels = NULL;
    int i;   

    printf("=== PixBin Starting ===\n");
    
    
    readBMP("image.bmp", &fileHeader, &infoHeader, &pixels);
    printf("Image loaded: %dx%d pixels\n", infoHeader.width, infoHeader.height);

   
    savePixelsToBin("pixels.bin", pixels, infoHeader.width, infoHeader.height);  
    printf("Pixels saved to 'pixels.bin'\n");

    
    for (i = 0; i < infoHeader.width * infoHeader.height; i++) {   
        pixels[i].r = 255 - pixels[i].r;
        pixels[i].g = 255 - pixels[i].g;
        pixels[i].b = 255 - pixels[i].b;
    }

    createNewBMP("image_negative.bmp", fileHeader, infoHeader, pixels);  
    printf("Negative image created: 'image_negative.bmp'\n");

    free(pixels);
    printf("=== PixBin Finished ===\n");
    
    system("pause");  
    return 0;
}
