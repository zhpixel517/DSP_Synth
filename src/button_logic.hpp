#pragma once
#include "Adafruit_NeoTrellis.h"
#include "config.hpp"
#include "event_queue.hpp"
#define Y_DIM 4 // number of rows of key
#define X_DIM 8 // number of columns of keys

/*
const Note buttonFrequencies[NUM_NOTE_KEYS] = { // TODO: refactor to trellis button id / tone map
  {33, 262, 0.7}, // C X
  {38, 277, 0.7}, // C# X
  {35, 294, 0.7}, // D X
  {37, 311, 0.7}, // D# X
  {34, 330, 0.7}, // E X
  {39, 349, 0.7}, // F X
  {36, 370, 0.7}, // F# X
  {41, 392, 0.7}, // G X
  {40, 415, 0.7}, // G# X
  {22, 440, 0.7}, // A
  {43, 466, 0.7}, // A#
  {14, 494, 0.7}, // B
  {17, 523, 0.7}  // C
};
*/



extern Adafruit_NeoTrellis t_array[1][2];
extern Adafruit_MultiTrellis trellis;

extern uint32_t color;
extern uint32_t color_2;
extern uint32_t brightness;
extern uint32_t brightness_2;
extern uint32_t hue;
extern uint32_t hue_2;

void basic_lighting();
TrellisCallback on_trellis_key_event(keyEvent evt);
void init_trellis_keys(EventQueue &queue_ptr);

class PlayEngine;
void handleKeyEvents(EventQueue &event_queue, PlayEngine &playEngine);