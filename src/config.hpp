#pragma once

#include <Arduino.h>
#include <cstdint>
#include <SD.h>
#include <Encoder.h>
#include <Adafruit_HX8357.h>  
#include "debounced_button.hpp"

constexpr uint8_t NUM_NOTE_KEYS = 13;
constexpr uint8_t NUM_KEYS = 32;

// Notes and their frequencies
#define NOTE_C_LOW 262
#define NOTE_C_SHARP 277
#define NOTE_D 294
#define NOTE_D_SHARP 311
#define NOTE_E 330
#define NOTE_F 349
#define NOTE_F_SHARP 370
#define NOTE_G 392
#define NOTE_G_SHARP 415
#define NOTE_A 440
#define NOTE_A_SHARP 466
#define NOTE_B 494
#define NOTE_C_HIGH 523

const uint16_t noteFrequencies[NUM_NOTE_KEYS] = {
    NOTE_C_LOW,
    NOTE_C_SHARP,
    NOTE_D,
    NOTE_D_SHARP,
    NOTE_E,
    NOTE_F,
    NOTE_F_SHARP,
    NOTE_G,
    NOTE_G_SHARP,
    NOTE_A,
    NOTE_A_SHARP,
    NOTE_B,
    NOTE_C_HIGH,
};

// perhaps I can be very specific with these?
enum class InputKeyType
{
  NoteKey,
  EncoderUpdate,
  PitchUp,   // ?
  PitchDown, // ?
  Generic,
};

struct TrellisButton
{
  InputKeyType buttonType;
  // for notes, [value] will hold the index position of the note in the noteFrequencies array which will also map directly to oscilators in play_engine.cpp
  // for other buttons, this can be just an argument to include? need more arguments?
  int16_t value;
};

extern const TrellisButton trellisButtons[NUM_KEYS];

#define DEBOUNCE_DELAY_MS 50

// Pins and constants
const int encoder_A = 32;
const int encoder_B = 31;
const int encoder_button = 30;
const int switch_button = 8;
const int countsPerClick = 4;
const int sound_fx_button = 25;
const int pitch_up = 7;
const int pitch_down = 24;
const int MAX_FILES = 100;

#define TFT_CS   4
#define TFT_DC   5
#define TFT_RST  6
#define TFT_MOSI 11
#define TFT_CLK  13
#define TFT_MISO -1 // not used

// screen width and height
static const uint32_t W = 480, H = 320;

// Types
enum UIState {STATE_SYNTH, STATE_SD_MENU};

// struct ButtonSound {
//   int pin;
//   int frequency;
//   float amplitude;
// };

// Variables defined in config.cpp
extern UIState currentUIState;
extern File root;
extern int fileCount;
extern int selectFileIndex;
extern String fileNames[MAX_FILES];

extern bool lastSwitchButtonState;
extern unsigned long lastSwitchDebounceTime;
extern bool lastSelectButtonState;
extern unsigned long lastSelectDebounceTime;
extern bool switchState;
extern bool selectState;

extern Encoder volumeControl;
extern long oldPosition;
extern float currentVolume;

extern int pitchSteps;
extern DebouncedButton pitchUpBtn;
extern DebouncedButton pitchDownBtn;

extern Adafruit_HX8357 tft;            
extern uint16_t buf1[W * H / 10];    
extern uint16_t buf2[W * H / 10];  
