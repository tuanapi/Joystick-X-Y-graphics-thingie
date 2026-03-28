#include <Adafruit_GFX.h>    
#include <Adafruit_ST7735.h> 
#include <SPI.h>

#define TFT_CS  10
#define TFT_RST 9  
#define TFT_DC  8
/*
no.longer.required:
#define REVERSE(max, val) max - val
#define printl(s) Serial.println(s)
#define printn(s) Serial.print(s)
*/


/*
 * With current configuration:
 * Moving joystick upwards increases the Y value until 149.
 * Moving joystick downwards decreases the Y value until 0.
 * Moving joystick to the right increases the X value until 118.
 * Moving joystick to the left decreases the X value until 0.
 * Origin values:
  * X: ScreenWidth/2 ≈ 62
  * Y: ScreenHeight/2 ≈ 79
*/


// CONSTANTS

const int X_ORIGIN = 62;
const int Y_ORIGIN = 79;
const int XY_START = 0; // they are both 0 so one var is enough
const int X_END = 127;
const int Y_END = 159;
const int NOISE_FILTER = 2;


Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
// int data[6] = { -1, -1, -1, -1, -1 ,-1 }; // confusing, ill replace it with struct cuz its cooler
struct {
  int x, xDump = -1;
  int y, yDump = -1;
} jsStates;
// x Coord xOld Coord x Size y Coord yOld Coord y Size
/*
0: x Coord
1: xOld Coord
2: xLine Size
3: y Coord
4: yOld Coord
5: yLine Size
*/

// UUHHH I DONT REMEMBER WHAT THEYRE CALLED

void drawCross();
void visualizeJoystickXY();
int getX();
int getY();
int getXDump();
int getYDump();
void setX(int v);
void setY(int v);
void setXDump(int v);
void setYDump(int v);

void setup() {
  // Serial.begin(230400); // nobody wants you booo
  pinMode(TFT_RST, OUTPUT);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0); // Vertical
  tft.fillScreen(ST7735_BLACK);
  drawCross();
}

void loop() {
  setX(map(constrain(analogRead(A2), XY_START, 662), XY_START, 662, 0, X_END));
  setY(map(constrain(analogRead(A1), XY_START, 662), XY_START, 662, Y_END, XY_START));
  int x = getX();
  int y = getY();
  int xd = getXDump();
  int yd = getYDump();
  if((abs(x - xd) < NOISE_FILTER) && (abs(y - yd) < NOISE_FILTER)) return; /* filter out noise */
  if(xd != -1 || yd != -1){
    visualizeJoystickXY();
  }
  /* printn("X = ")
  printn(x)
  printn(" | Y = ")
  printl(y)
  delay(5); */ // i dont need this anymore
  setXDump(x);
  setYDump(y);
}


void drawCross(){
  if(getXDump() == -1) delay(1000); /* looks cool with a tiny bit of delay */
  tft.drawFastVLine(X_ORIGIN, XY_START, Y_END, ST7735_WHITE); // Vertical line
  tft.drawFastHLine(XY_START, Y_ORIGIN, X_END, ST7735_WHITE); // Horizontal line
}

void visualizeJoystickXY() { // that was the hardest part dawg
  drawCross();
  int xd,yd,x,y,rxo,ryo,rxod,ryod; // confusing variable names but im a lazy one
  xd = getXDump();
  yd = getYDump();
  x = getX();
  y = getY();
  rxo  = min(x,  X_ORIGIN);
  ryo  = min(y,  Y_ORIGIN);
  rxod = min(xd, X_ORIGIN);
  ryod = min(yd, Y_ORIGIN);

  // erase old
  tft.drawFastVLine(xd, ryod, abs(yd - Y_ORIGIN), ST7735_BLACK);
  tft.drawFastHLine(rxod, yd, abs(xd - X_ORIGIN), ST7735_BLACK);
  tft.drawPixel(xd, yd, ST7735_BLACK);

  // draw new
  tft.drawFastVLine(x, ryo, abs(y - Y_ORIGIN), ST7735_RED);
  tft.drawFastHLine(rxo, y, abs(x - X_ORIGIN), ST7735_RED);
  tft.drawPixel(x, y, ST7735_WHITE);
}

int getX(){
  return jsStates.x;
}
int getY(){
  return jsStates.y;
}
int getXDump(){
  return jsStates.xDump;
}
int getYDump(){
  return jsStates.yDump;
}
void setX(int v) {
  jsStates.x = v;
}
void setY(int v){
  jsStates.y = v;
}
void setXDump(int v){
  jsStates.xDump = v;
}
void setYDump(int v){
  jsStates.yDump = v;
}