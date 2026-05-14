/*
all values 16 bit signed values
identifiers are 29 bits
data is little endian
baud rate is apparently 1M but probably different for us.]


16 bit word
4 words
word 1
0xb 0000 0000 0000 0000
16 15 ... 2 1 0 bits
bit 0: Paddle Up
bit 1: Paddle Down
bit 2: Paddle Neutral Button
bit 3: Traction On
bit 4: Traction Wet
bit 5: Launch Control Button
bit 6: Pit Lane
bit 7: MAP 2

word 2
Analogue representation of launch potentiometer

word 3
Analogue representation of traction potentiometer

word 4
spare
*/
#include <Adafruit_TinyUSB.h>
#include "pio_encoder.h"
#include <Adafruit_MCP2515.h>

#ifdef ESP8266
   #define CS_PIN    2
#elif defined(ESP32) && !defined(ARDUINO_ADAFRUIT_FEATHER_ESP32S2) && !defined(ARDUINO_ADAFRUIT_FEATHER_ESP32S3)
   #define CS_PIN    14
#elif defined(TEENSYDUINO)
   #define CS_PIN    8
#elif defined(ARDUINO_STM32_FEATHER)
   #define CS_PIN    PC5
#elif defined(ARDUINO_NRF52832_FEATHER)  /* BSP 0.6.5 and higher! */
   #define CS_PIN    27
#elif defined(ARDUINO_MAX32620FTHR) || defined(ARDUINO_MAX32630FTHR)
   #define CS_PIN    P3_2
#elif defined(ARDUINO_ADAFRUIT_FEATHER_RP2040)
   #define CS_PIN    7
#elif defined(ARDUINO_ADAFRUIT_FEATHER_RP2040_CAN)
   #define CS_PIN    PIN_CAN_CS
#elif defined(ARDUINO_RASPBERRY_PI_PICO) || defined(ARDUINO_RASPBERRY_PI_PICO_W) // PiCowbell CAN Bus
   #define CS_PIN    20
#else
    // Anything else, defaults!
   #define CS_PIN    5
#endif



Adafruit_MCP2515 mcp(CS_PIN);


PioEncoder encA(2);
PioEncoder encB(4);

#define BTN1_LED 6
#define BTN1_SWITCH 9
#define BTN2_LED 10
#define BTN2_SWITCH 11
#define BTN3_LED 12
#define BTN3_SWITCH 13
#define BTN4_LED 0
#define BTN4_SWITCH 1

long lastA = 0;
long lastB = 0;

long offsetA = 0;
long offsetB = 0;

int lastBtn1 = LOW;
int lastBtn2 = LOW;
int lastBtn3 = LOW;
int lastBtn4 = LOW;


//Canbus stuff
// Set CAN bus baud rate
#define CAN_BAUDRATE (250000)

#define CAN_ID 0x1005




int paddleUp = 0;
int paddleDown = 0;
int paddleNeutralButton = 0;
int tractionOn = 0;
int tractionWet = 0;
int launchControlButton = 0;
int pitLane = 0;
int map2 = 0;

uint16_t word1 = 0; // bit flags
uint16_t word2 = 0; // launch pot
uint16_t word3 = 0; // traction pot
uint16_t word4 = 0; // spare

void setup() {
  encA.begin();
  encB.begin();

  pinMode(BTN1_LED, OUTPUT);
  pinMode(BTN2_LED, OUTPUT);
  pinMode(BTN3_LED, OUTPUT);
  pinMode(BTN4_LED, OUTPUT);

  pinMode(BTN1_SWITCH, INPUT);
  pinMode(BTN2_SWITCH, INPUT);
  pinMode(BTN3_SWITCH, INPUT);
  pinMode(BTN4_SWITCH, INPUT);


  Serial.begin(115200);
  while(!Serial) delay(10);
  Serial.println(CS_PIN);
  Serial.println("MCP2515 Sender test!");

  if (!mcp.begin(CAN_BAUDRATE)) {
    Serial.println("Error initializing MCP2515.");
    while(1) delay(10);
  }
  Serial.println("MCP2515 chip found");
}

void loop() {
  long rawA = encA.getCount();
  long rawB = encB.getCount();

  long currentA = (rawA - offsetA) / 4;
  long currentB = (rawB - offsetB) / 4;

  if (currentA >= 24 || currentA <= -24) {
    offsetA = rawA;  
    currentA = 0;
    Serial.println("Encoder A reset");
  }

  if (currentB >= 24 || currentB <= -24) {
    offsetB = rawB;
    currentB = 0;
    Serial.println("Encoder B reset");
  }

  if (currentA != lastA || currentB != lastB) {
    Serial.print("A: ");
    Serial.print(currentA);
    Serial.print("  B: ");
    Serial.println(currentB);

    lastA = currentA;
    lastB = currentB;
  }

  int btn1State = digitalRead(BTN1_SWITCH);
  int btn2State = digitalRead(BTN2_SWITCH);
  int btn3State = digitalRead(BTN3_SWITCH);
  int btn4State = digitalRead(BTN4_SWITCH);

  digitalWrite(BTN1_LED, btn1State);
  digitalWrite(BTN2_LED, btn2State);
  digitalWrite(BTN3_LED, btn3State);
  digitalWrite(BTN4_LED, btn4State);

  if (btn1State != lastBtn1) {
    Serial.print("BTN1 ");
    Serial.println(btn1State ? "ON" : "OFF");
    lastBtn1 = btn1State;
  }

  if (btn2State != lastBtn2) {
    Serial.print("BTN2 ");
    Serial.println(btn2State ? "ON" : "OFF");
    lastBtn2 = btn2State;
  }

  if (btn3State != lastBtn3) {
    Serial.print("BTN3 ");
    Serial.println(btn3State ? "ON" : "OFF");
    lastBtn3 = btn3State;
  }

  if (btn4State != lastBtn4) {
    Serial.print("BTN4 ");
    Serial.println(btn4State ? "ON" : "OFF");
    lastBtn4 = btn4State;
  }

  /*
  do something like

  paddleUp = lastBtn1;
  paddleDown = lastBtn2;
  etc
  don't know which ones you want though.


  currently it will send whether or not it's changed.
  this is because the spec isn't clear about how exactly it interprets pauses
  once I've hooked it up and tested it I'll see if it can be sent less often.
  */
  word1 |= (paddleUp << 0);
  word1 |= (paddleDown << 1);
  word1 |= (paddleNeutralButton << 2);
  word1 |= (tractionOn << 3);
  word1 |= (tractionWet << 4);
  word1 |= (launchControlButton << 5);
  word1 |= (pitLane << 6);
  word1 |= (map2 << 7);


  // send extended packet: id is 29 bits, packet can contain up to 8 bytes of data
  Serial.print("Sending extended packet ... ");

  mcp.beginExtendedPacket(CAN_ID);
  // Write each word low byte first (little-endian)
  mcp.write(word1 & 0xFF);         // Word 1 low
  mcp.write((word1 >> 8) & 0xFF);  // Word 1 high
  mcp.write(word2 & 0xFF);         // Word 2 low
  mcp.write((word2 >> 8) & 0xFF);  // Word 2 high
  mcp.write(word3 & 0xFF);         // Word 3 low
  mcp.write((word3 >> 8) & 0xFF);  // Word 3 high
  mcp.write(word4 & 0xFF);         // Word 4 low
  mcp.write((word4 >> 8) & 0xFF);  // Word 4 high
  mcp.endPacket();

  Serial.println("done");

  delay(1000);
}