#include <Adafruit_MCP2515.h>
#define CS_PIN 19
Adafruit_MCP2515 mcp(CS_PIN);

//CANBUS
#define CAN_BAUDRATE (500000)
#define CAN_ID 0x1005
//tested 0, 1, 4, 5, 6, 9, 10, 11, 12, 13, 24, 25
//HARDWARE LAYER
#define PIN_GREEN_SWITCH 1          // grey wire
#define PIN_GREEN_LED 8             // orange wire
#define PIN_YELLOW_RIGHT_SWITCH 4   // grey wire
#define PIN_YELLOW_RIGHT_LED 0      // orange wire
#define PIN_YELLOW_LEFT_SWITCH 5    // white wire
#define PIN_YELLOW_LEFT_LED 3       // yellow wire
#define PIN_RED_SWITCH 9            // white wire
#define PIN_RED_LED 6               // yellow wire
#define PIN_BLUE_SWITCH 11          // white wire
#define PIN_BLUE_LED 10             // yellow wire
#define PIN_PADDLE_LEFT 13          // purple wire 
#define PIN_PADDLE_RIGHT 12         // purple wire
//LOGIC LAYER
#define SW_TRACTION_WET           PIN_BLUE_SWITCH
#define SW_TRACTION_ON            PIN_RED_SWITCH
#define SW_PIT_LANE               PIN_YELLOW_RIGHT_SWITCH
#define SW_LAUNCH_CONTROL         PIN_YELLOW_LEFT_SWITCH
#define SW_PADDLE_NEUTRAL         PIN_GREEN_SWITCH
#define SW_PADDLE_UP              PIN_PADDLE_LEFT
#define SW_PADDLE_DOWN            PIN_PADDLE_RIGHT
#define LED_TRACTION_WET          PIN_BLUE_LED
#define LED_TRACTION_ON           PIN_RED_LED
#define LED_PIT_LANE              PIN_YELLOW_RIGHT_LED
#define LED_LAUNCH_CONTROL        PIN_YELLOW_LEFT_LED
#define LED_PADDLE_NEUTRAL        PIN_GREEN_LED

int paddleUp = 0;
int paddleDown = 0;
int paddleNeutral = 0;
int tractionOn = 0;
int tractionWet = 0;
int launchControl = 0;
int pitLane = 0;
int map2 = 0;

uint16_t word1 = 0;  // bit flags
uint16_t word2 = 0;  // launch pot
uint16_t word3 = 0;  // traction pot
uint16_t word4 = 0;  // spare

void readAndSync(int sw, int led, int &state) {
    state = digitalRead(sw);
    digitalWrite(led, state);
}
void initSwitchLed(int sw, int led) {
  pinMode(sw, INPUT);
  pinMode(led, OUTPUT);
  gpio_set_drive_strength(led, GPIO_DRIVE_STRENGTH_8MA);
}
void sendCanData() {
  word1 = 0;
  word1 |= (paddleUp << 0);
  word1 |= (paddleDown << 1);
  word1 |= (paddleNeutral << 2);
  word1 |= (tractionOn << 3);
  word1 |= (tractionWet << 4);
  word1 |= (launchControl << 5);
  word1 |= (pitLane << 6);
  word1 |= (map2 << 7);
  mcp.beginExtendedPacket(CAN_ID);
  mcp.write(word1 & 0xFF);         // Word 1 low
  mcp.write((word1 >> 8) & 0xFF);  // Word 1 high
  mcp.write(word2 & 0xFF);         // Word 2 low
  mcp.write((word2 >> 8) & 0xFF);  // Word 2 high
  mcp.write(word3 & 0xFF);         // Word 3 low
  mcp.write((word3 >> 8) & 0xFF);  // Word 3 high
  mcp.write(word4 & 0xFF);         // Word 4 low
  mcp.write((word4 >> 8) & 0xFF);  // Word 4 high
  mcp.endPacket();
}
void setup() {
  initSwitchLed(SW_TRACTION_WET, LED_TRACTION_WET);
  initSwitchLed(SW_TRACTION_ON, LED_TRACTION_ON);
  initSwitchLed(SW_PIT_LANE, LED_PIT_LANE);
  initSwitchLed(SW_LAUNCH_CONTROL, LED_LAUNCH_CONTROL);
  initSwitchLed(SW_PADDLE_NEUTRAL, LED_PADDLE_NEUTRAL);
  pinMode(PIN_PADDLE_LEFT, INPUT);
  pinMode(PIN_PADDLE_RIGHT, INPUT);

  Serial.begin(115200);
  while (!Serial) delay(10);
  Serial.println(CS_PIN);
  Serial.println("MCP2515 Sender test!");

  if (!mcp.begin(CAN_BAUDRATE)) {
    Serial.println("Error initializing MCP2515.");
    while (1) delay(10);
  }
  Serial.println("MCP2515 chip found");
}

void loop() {
  readAndSync(SW_TRACTION_WET, LED_TRACTION_WET, tractionWet);
  readAndSync(SW_TRACTION_ON, LED_TRACTION_ON, tractionOn);
  readAndSync(SW_PIT_LANE, LED_PIT_LANE, pitLane);
  readAndSync(SW_LAUNCH_CONTROL, LED_LAUNCH_CONTROL, launchControl);
  readAndSync(SW_PADDLE_NEUTRAL, LED_PADDLE_NEUTRAL, paddleNeutral);
  paddleUp = digitalRead(SW_PADDLE_UP);
  paddleDown = digitalRead(SW_PADDLE_DOWN);
  sendCanData();
  delay(1000);
}