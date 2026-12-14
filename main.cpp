#include "tgaimage.h"
#include <cstdlib>
#include <utility>
#include <random>

const TGAColor white = TGAColor(255,255,255,255);
const TGAColor red = TGAColor(255, 0, 0, 255);
const TGAColor green = TGAColor(0, 255, 0, 255);

void line(int x0, int y0, int x1, int y1, TGAImage &image, TGAColor color){
  bool steep = false; // Zmienna ktora mowi nam o stromości linii

  if(std::abs(x0-x1)<std::abs(y0-y1)){
    std::swap(x0, y0);
    std::swap(x1, y1);
    steep = true;
  }

  if (x0>x1) { 
      std::swap(x0, x1); 
      std::swap(y0, y1); 
  } 

  for(int x=x0; x<=x1; x++) {
    float t = (x-x0)/(float)(x1-x0); 
    int y = y0 + (y1-y0)*t; 

    if(steep){
      image.set(y,x,color); // Tutaj cała magia liczymy jak dla x,y rysujemy y,x
    }else{
      image.set(x,y,color);
    }
  }
}

int main(int argc, char** argv){
  TGAImage image(1000,1000,TGAImage::RGB); // Tworzymy obiekt po klasie TGAImage o nazwie image 

  std::random_device rd;
  std::mt19937 generator(rd());
  std::uniform_int_distribution<int> losuj(0, 999);

  for (int i=0; i<1000000; i++){
    int x0 = losuj(generator);
    int y0 = losuj(generator);
    int x1 = losuj(generator);
    int y1 = losuj(generator);
    line(x0, y0, x1, y1, image, white); 
  }

  image.flip_vertically(); // Zamiana gory obrazu z dołem aby pracować w matematycznym układzie wspolrzednych zamiast y od gory do dołu, x w prawo
  image.write_tga_file("output.tga");
  return 0;
}