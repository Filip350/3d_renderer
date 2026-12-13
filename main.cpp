#include "tgaimage.h"
const TGAColor white = TGAColor(255,255,255,255);
const TGAColor red = TGAColor(255, 0, 0, 255);

int main(int argc, char** argv){
  TGAImage image(100,100,TGAImage::RGB); // Tworzymy obiekt po klasie TGAImage o nazwie image 
  image.set(52,41, red); // Nadajemy naszemu obiektowi image kolor czerwony i ustawiamy x=52 y=41
  image.flip_vertically(); // Zamiana gory obrazu z dołem aby pracować w matematycznym układzie wspolrzednych zamiast y od gory do dołu, x w prawo
  image.write_tga_file("output.tga");
  return 0;
}