#include <Adafruit_MCP2515.h>
#define CS_PIN 19
Adafruit_MCP2515 mcp(CS_PIN);

//CANBUS
#define CAN_BAUDRATE (500000)
#define CAN_ID 0x1005

void print(int pin) {
  Serial.print(pin);
  Serial.print(" ");
  Serial.println(digitalRead(pin));
}

void setup() {
  pinMode(25, INPUT);
  pinMode(9, INPUT);
  pinMode(0, INPUT);
  pinMode(8, INPUT);
  pinMode(14, INPUT);
  pinMode(6, INPUT);
  pinMode(3, INPUT);
  

  

  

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
  Serial.println("\n\n\n");
  print(25);
  print(9);
  print(0);
  print(3);
  print(6);
  print(8);
  print(14);


  delay(1000);
}