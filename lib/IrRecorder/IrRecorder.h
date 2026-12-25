#ifndef IR_RECORDER_H
#define IR_RECORDER_H
#pragma once


#include <Arduino.h>
#include <vector>

#define MAX_PULSE_COUNT 600


class IRRecorder {
    private:
        uint8_t receiverPin;
        uint8_t buttonPin;
        
        static volatile uint32_t lastPulseTime;
        static volatile uint32_t pulseCount   ;
        static volatile uint32_t pulseTimers[MAX_PULSE_COUNT];

        std::vector<uint32_t> recordedCommand;
        
        void clearRecord();
        static void IRAM_ATTR handleInterrupt();
    
    public:
        IRRecorder(uint8_t _recorderPin, uint8_t _buttonPin);
        void begin();
        void record();
        const std::vector<uint32_t>& getRecordedCommand() const;
};


#endif // IR_RECORDER_H