#include <Arduino.h>
#include <vector>
#include <map>

#include <IrRecorder.h>



const uint8_t IR_RECEIVER_PIN    = 2;
const uint8_t IR_TRANSMITTER_PIN = 3;
const uint8_t BUTTON_PIN         = 4;

IRRecoder irRecorder(IR_RECEIVER_PIN, BUTTON_PIN);
std::map<String, std::vector<uint32_t>> irComandLibrary;

void readingState();
void recordIRCode(const String& codeName);
IRAM_ATTR void pulseRecording();


void setup() {
  Serial.begin(115200);

  irRecorder.begin();
  pinMode(IR_TRANSMITTER_PIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
}
