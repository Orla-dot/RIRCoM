#include <IrRecorder.h>

volatile uint32_t IRRecorder::lastPulseTime = 0;
volatile uint32_t IRRecorder::pulseCount    = 0;
volatile uint32_t IRRecorder::pulseTimers[MAX_PULSE_COUNT];



void IRRecorder::clearRecord() {
    recordedCommand.clear();
    lastPulseTime = micros();
    pulseCount    = 0;
    memset((void*)pulseTimers, 0, sizeof(pulseTimers));
}

void IRAM_ATTR IRRecorder::handleInterrupt() {
    volatile uint32_t currentTime = micros();
    volatile uint32_t pulseDuration = currentTime - lastPulseTime;

    if (pulseCount < MAX_PULSE_COUNT) {
        pulseTimers[pulseCount] = pulseDuration;
        pulseCount++;
    }

    lastPulseTime = currentTime;
}



IRRecorder::IRRecorder(uint8_t _recorderPin, uint8_t _buttonPin)
    : receiverPin(_recorderPin), buttonPin(_buttonPin) {
        return;
}

void IRRecorder::begin() {
    pinMode(receiverPin, INPUT_PULLUP);
    pinMode(buttonPin  , INPUT_PULLUP);
}

void IRRecorder::record() {
    clearRecord();

    attachInterrupt(digitalPinToInterrupt(receiverPin), handleInterrupt, CHANGE);

    while (true) {
        if (digitalRead(buttonPin) == LOW) {
            Serial.println("Reading concluded, stopping reading state.");
            break;
        }

        delay(1);
    }


    detachInterrupt(digitalPinToInterrupt(receiverPin));

    if (pulseCount > 1) {
        recordedCommand.assign(pulseTimers + 1, pulseTimers + pulseCount);
    }
}

const std::vector<uint32_t>& IRRecorder::getRecordedCommand() const {
    return recordedCommand;
}

