#include <Adafruit_MCP2515.h>
#define CS_PIN 19
Adafruit_MCP2515 mcp(CS_PIN);

//CANBUS
#define CAN_BAUDRATE (500000)
#define CAN_ID 0x1005
int i = 1;

void doPin(int pin) {
  pinMode(pin, OUTPUT);
  //gpio_set_drive_strength(pin, GPIO_DRIVE_STRENGTH_12MA);
  digitalWrite(pin, 0);
}



void setup() {
  doPin(1);
  doPin(2);
  doPin(4);
  doPin(5);
  doPin(15);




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
  Serial.println("Loop");

  
  
  digitalWrite(1, i);
  digitalWrite(2, i);
  digitalWrite(4, i);
  digitalWrite(5, i);
  digitalWrite(15, i);





i = (i+1)%2;
Serial.println(i);


  delay(1000);
}