#include "tgaimage.h"
const TGAColor white = TGAColor(255,255,255,255);
const TGAColor red = TGAColor(255, 0, 0, 255);

void line(int x0, int y0, int x1, int y1, TGAImage &image, TGAColor color){
  for(int x=x0; x<=x1; x++) {
    float t = (x-x0)/(float)(x1-x0); 
    int y = y0 + (y1-y0)*t; 
    image.set(x,y,color);
  }
}

int main(int argc, char** argv){
  TGAImage image(100,100,TGAImage::RGB); // Tworzymy obiekt po klasie TGAImage o nazwie image 
  line(10, 10, 78, 90, image, white);
  image.flip_vertically(); // Zamiana gory obrazu z dołem aby pracować w matematycznym układzie wspolrzednych zamiast y od gory do dołu, x w prawo
  image.write_tga_file("output.tga");
  return 0;
}