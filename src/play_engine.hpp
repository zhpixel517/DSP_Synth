#pragma once
#include "config.hpp"
#include "event_queue.hpp"
#include <Audio.h>

#define GRANULAR_MEMORY_SIZE 12800

class PlayEngine {
    private:
        AudioSynthWaveform sine[NUM_NOTE_KEYS];

        AudioMixer4 leftMixer1, leftMixer2, leftMixer3, leftMixer4;
        AudioMixer4 rightMixer1, rightMixer2, rightMixer3, rightMixer4;

        AudioMixer4 masterLeft;
        AudioMixer4 masterRight;

        AudioPlaySdWav playWav1;
        AudioOutputMQS mqs1;

        // SD WAV player -> granular -> spare input on mixer 4
        AudioEffectGranular granularL;
        AudioEffectGranular granularR;

        int16_t granularMemoryL[GRANULAR_MEMORY_SIZE];
        int16_t granularMemoryR[GRANULAR_MEMORY_SIZE];

        int pitchStepCounter;
    

    public:
        PlayEngine();

        void handlePitchUp(DebouncedButton* button); // transpose up 1 octave
        void handlePitchDown(DebouncedButton* button); // transpose down 1 octave

        void togglePlayNote(uint8_t oscillator_number, uint8_t pressed);

        void audioInit();
        void setKeyFrequency(int key, float freq);
        void setKeyAmplitude(int key, float amp);
        void silenceAllKeys();
        void setMasterVolume(float v);
        void setSongSpeed(float ratio);
        void playFile(const char* name);
        void applyPitch();
        void setWaveform(int type);

        void handleKeyEvents(EventQueue& event_queue);
};

