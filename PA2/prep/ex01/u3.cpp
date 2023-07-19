#include <iostream>
#include <fstream>
#include <cmath>

struct Image { 
  char m_header[18];
  char * m_picData;
};

struct Point {
  int m_x;
  int m_y;
};

// zruší data, uvolní paměť...
void imageDestroy( Image picture ) {
  delete [] picture.m_picData;
}

// vrátí šířku obrázku
int imageWidth( Image picture ) {
  int width, byte1, byte2;

  byte1 = (unsigned char) picture.m_header[12];
  byte2 = (unsigned char) picture.m_header[13] << 8;
  width = byte1 + byte2;
  return width;
}

// vrátí výšku obrázku
int imageHeight( Image picture ) {
  int height, byte1, byte2;

  byte1 = (unsigned char) picture.m_header[14];
  byte2 = (unsigned char) picture.m_header[15] << 8;
  height = byte1 + byte2;
  return height;
}

// načte obrázek do paměti
Image imageInit ( const char * fileName ) {
  Image picture;
  std::ifstream in ( fileName );
  in.read ( picture.m_header, 18 );

  int sizeOfPic = imageHeight ( picture ) * imageWidth ( picture ) * 3;

  picture.m_picData = new char[sizeOfPic];
  in.read ( picture.m_picData, sizeOfPic );

  return picture;
}

int findPosition ( Image picture, int x, int y ) {
  if ( x < 0 || x >= imageWidth ( picture ) ) return -1;
  if ( y < 0 || y >= imageHeight ( picture ) ) return -1;

  int position = y * imageWidth ( picture ) + x;
  return 3 * position;
}

//debug
void imageRead ( Image picture, int x, int y ) {
  int position = findPosition ( picture, x, y );
  if ( position < 0 ) return;

  int B = (int) (unsigned char) picture.m_picData[position],
      G = (int) (unsigned char) picture.m_picData[position + 1],
      R = (int) (unsigned char) picture.m_picData[position + 2];

  std::cout << "B " << B << std::endl;
  std::cout << "G " << G << std::endl;
  std::cout << "R " << R << std::endl; 
}

void circleHeaderCreate ( Image & circle ) {
  for ( int i = 0; i < 18 ; ++i ) {
    if ( i == 2 ) {
      circle.m_header[i] = 2;
      continue;
    }
    if ( i == 16 ) {
      circle.m_header[i] = 24;
      continue;
    }
    circle.m_header[i] = 0;
  }
}

int circleSizeCreate ( Image & circle, int r ) {
  int sizePlain = 2 * r + 1, proxy = sizePlain >> 8;

  std::cout << sizePlain << std::endl;

  //initialize width
  circle.m_header[12] = sizePlain;
  circle.m_header[13] = proxy;
  //initialize height
  circle.m_header[14] = sizePlain;
  circle.m_header[15] = proxy;
  
  // std::cout << (int) (unsigned char) circle.m_header[12] << std::endl;
  // std::cout << (int) (unsigned char) circle.m_header[13] << std::endl;
  // std::cout << (int) (unsigned char) circle.m_header[14] << std::endl;
  // std::cout << (int) (unsigned char) circle.m_header[15] << std::endl;
  return sizePlain;
}

void circlePlainCreate ( Image * circle, int sizePlain ) {
  circle->m_picData = new char[sizePlain];
}

void circleInit ( Image & circle, int sizePlain ) {
  for ( int i = 0 ; i < sizePlain ; ++i )
    circle.m_picData[i] = (unsigned char) 255;
}

double findPerimeter ( int rad ) {
  double perimeter = ( 2 * M_PI * rad );
  return perimeter;  
}

void findPosition ( Point & point, int rad, int i ) {
  double perimeter = 10 * findPerimeter ( rad );
  double angle =  perimeter / i;
  point.m_x = round ( rad * cos ( angle ) );
  point.m_y = round ( rad * sin ( angle ) );
  
  std::cout << "i " << i << std::endl;
  std::cout << "perimeter " << perimeter << std::endl;
  std::cout << "angle " << angle << std::endl;
  std::cout << "cos " << cos ( angle ) << std::endl;
  std::cout << "sin " << sin ( angle ) << std::endl;
  std::cout << "(x, y) before round = " << "(" << rad * cos ( angle ) << ", " << rad * sin ( angle ) << ")" << std::endl;
}

void circlePaint ( Image & circle, int rad, Point p, 
                   int r, int g, int b ) {
  int position;
  int xPos = rad + p.m_x + 1;
  int yPos = ( ( rad - p.m_y ) * ( 2 * rad + 1 ) - 1 );

  position = xPos + yPos;
  
  circle.m_picData[position * 3] = ( unsigned char ) b;
  circle.m_picData[position * 3 + 1] = ( unsigned char ) g;
  circle.m_picData[position * 3 + 2] = ( unsigned char ) r;  

  std::cout << "pos = " << position << std::endl;
  std::cout << "(x, y) = " << "(" << p.m_x << ", " << p.m_y << ")"<< std::endl;
}

void circleCreate ( Image & circle, int size, 
                    int rad, int r, int g, int b ) {
  int perimeter = ceil ( findPerimeter ( rad ) );
  Point point = {};
  for ( int i = 1; i <= perimeter * 10 ; ++i) {
    findPosition ( point, rad, i );
    circlePaint ( circle, rad, point, r, g, b );
    std::cout << std::endl;
  }
}

// vytvoří obrázek kruhu zadané barvy (r, g, b) na bílém pozadí o zadaném poloměru radius.
Image imageCircle ( int radius, int r, int g, int b ) {
  Image circle;
  circleHeaderCreate ( circle );   
  int length = circleSizeCreate ( circle, radius );

  int sizePlain = length * length * 3;
  circlePlainCreate ( &circle, sizePlain );
  circleInit ( circle, sizePlain );

  circleCreate ( circle, sizePlain, radius, r, g, b );
  return circle;
}

// // otočí obrázek o zadaný úhel (povolené hodnoty jsou 0, 90, 180 a 270 stupňů)
// void imageRotate(/*...*/ image, int angle);

// uloží obrázek do souboru
void imageSave( Image picture, const char * fileName) {
  //create a new file and then write
  std::ofstream out ( fileName );

  int sizeOfPic = imageHeight ( picture ) * imageWidth ( picture ) * 3;
  out.write ( picture.m_header, 18 );
  out.write ( picture.m_picData, sizeOfPic );
}

int main ( ) {

  Image picture, circle;

  picture = imageInit ( "vagner.tga" );
  // circle = imageInit ( "circle.tga" );
  circle = imageCircle ( 100, 255, 0, 0 );
  // std::cout << (int) picture.m_header[2] << std::endl;

  // std::cout << "width " << imageWidth ( circle ) << std::endl;
  // std::cout << "height " << imageHeight ( circle ) << std::endl << std::endl;

   std::cout << "Position of a pixel:" << std::endl;
   int x, y;
   std::cin >> x >> y;
   imageRead ( circle, x, y );


  imageSave ( picture, "image.tga" );
  imageSave ( circle, "circle.tga" );

  imageDestroy ( picture );
  imageDestroy ( circle );
  return 0;
}