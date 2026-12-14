#include "tgaimage.h"
#include "model.h"
#include <cstdlib>
#include <utility>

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

  int dx = x1-x0;
  int dy = y1-y0; 
  int derror2 = std::abs(dy)*2;
  
  float error2 = 0; 
  int y = y0; 
  // Obu tym wartosciom ustawiamy początkowe wartości i zamiast aktualizować i liczyć je w forze będziemy przechodzić po kolei po x-ach i tylko zwiększać y jeśli pokonalismy ponad poł piksela do gory, czyli np derror jest 0,25 to po 2 iteracjach x-a y sie zwiekszy.

  for(int x=x0; x<=x1; x++) {
    if(steep){
      image.set(y,x,color); // Tutaj cała magia liczymy jak dla x,y rysujemy y,x
    }else{
      image.set(x,y,color);
    }

    error2 += derror2; 
    if (error2>.5) { 
        y += (y1>y0?1:-1); // ten warunek sprawdza czy linia idzie do gry czy do dołu i w zaleznosci od tego albo idzie w gore y albo w dol
        error2 -= dx*2; 
    } 
  }
}

int main(int argc, char** argv){
  int width = 1000;
  int height = 1000;
  TGAImage image(width,height,TGAImage::RGB); // Tworzymy obiekt po klasie TGAImage o nazwie image 

  Model model("obj/african_head.obj");

  for(int i=0; i<model.nfaces(); i++){
    std::vector<int> face = model.face(i); //pobiera indeksy wierzchołków tworzących i-tą ścianę modelu i zapisuje je w dynamicznej tablicy o nazwie face
    for (int j=0; j<3; j++) { // Przechodzi przez 3 wierzchołki każdej ściany trójkątnej
      Vec3f v0 = model.vert(face[j]); //pobiera 1 wierzchołek punktu
      Vec3f v1 = model.vert(face[(j+1)%3]); //pobiera 2 wierzchołek punktu
      
      // Transformacja współrzędnych modelu z przedziału [-1, 1]
      // na współrzędne ekranowe oraz rzutowanie na płaszczyznę XY
      int x0 = (v0.x+1.)*width/2.; 
      int y0 = (v0.y+1.)*height/2.; 
      int x1 = (v1.x+1.)*width/2.; 
      int y1 = (v1.y+1.)*height/2.; 

      line(x0, y0, x1, y1, image, white);
    }
  }

  image.flip_vertically(); // Zamiana gory obrazu z dołem aby pracować w matematycznym układzie wspolrzednych zamiast y od gory do dołu, x w prawo
  image.write_tga_file("output.tga");
  return 0;
}