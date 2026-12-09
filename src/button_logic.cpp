#include "header.hpp"
#include <cstdint>
#include "header.hpp"

static EventQueue *event_queue_ptr = nullptr;

// ========= TRELLIS KEYPAD CONFIG ==========

// Colors:
// uint32_t color = 65000;
// uint32_t color_2 = 10000;
// // Hue -> 0 = White, Hue -> 255 = True Color
// uint32_t hue = 0;
// uint32_t hue_2 = 255;
// uint32_t brightness = 4;
// uint32_t brightness_2 = 40;

#define LED_ARRAY_1 0x2E
#define LED_ARRAY_2 0x2F // short-circuit soldered pin A0

// create a matrix of trellis panels
Adafruit_NeoTrellis t_array[Y_DIM / 4][X_DIM / 4] = {
    {Adafruit_NeoTrellis(LED_ARRAY_1), Adafruit_NeoTrellis(LED_ARRAY_2)}};

// Init class for trellis lighting
Adafruit_MultiTrellis trellis((Adafruit_NeoTrellis *)t_array, 1, 2);

enum class Color : uint8_t {
  Off,
  White,
  Red,
  Blue,
  Green,
  DarkBlue,
  Purple,
  Dim,
  Count, // neat trick that I learned, accessing Color::Count will give the length of enum class
};

// for convinience
struct KeyColorHSV {
  uint32_t hue;
  uint8_t sat;
  uint8_t brightness;
};

const KeyColorHSV colors[(size_t)Color::Count] = {
    {0, 0, 0}, // Off
    {0, 0, 30}, // White
    {0, 255, 40}, // Red 
    {43691, 100, 40}, // Blue
    {21845, 255, 40}, // Green
    {43691, 255, 30}, // Dark blue
    {50972, 255, 25}, // Purple  
    {0, 0, 1}, // Dim  
};

uint32_t get_color(Color c) {
  KeyColorHSV keyColorHSV = colors[(size_t)c];
  return Adafruit_NeoPixel::ColorHSV(keyColorHSV.hue, keyColorHSV.sat, keyColorHSV.brightness);
}

// For all 32 lights (8 x 4 display), the lighting for rainbow color gradients
void init_key_colors()
{

  const uint32_t off = get_color(Color::Off);
  const uint32_t white = get_color(Color::White);
  const uint32_t red = get_color(Color::Red);
  const uint32_t blue = get_color(Color::Blue);
  const uint32_t green = get_color(Color::Green);
  const uint32_t darkBlue = get_color(Color::DarkBlue);
  const uint32_t purple = get_color(Color::Purple);
  const uint32_t dim = get_color(Color::Dim);

  uint32_t defaultKeyColors[NUM_KEYS] = {
      dim, dim, dim, dim, dim, dim, dim, dim,

      dim, dim, dim, dim, dim, dim, dim, dim,

      red, purple, purple, white, purple, purple, purple, green,

      white, white, white, white, white, white, white, white
  };
  
  //TODO: there needs to be a similarly nifty way to be able to change the colors on the fly if needed

  for (int i = 0; i < NUM_KEYS; i++)
  {
    trellis.setPixelColor(i, defaultKeyColors[(NUM_KEYS - 1) - i]); // flip them because of how our trellis is oriented
  }
  trellis.show();
}

void init_trellis_keys(EventQueue &queue_ptr)
{
  event_queue_ptr = &queue_ptr; // dependency injection

  // Init lighting on button pad
  trellis.begin();

  for (int y = 0; y < Y_DIM; y++)
  {
    for (int x = 0; x < X_DIM; x++)
    {
      trellis.activateKey(x, y, SEESAW_KEYPAD_EDGE_RISING, true);
      trellis.activateKey(x, y, SEESAW_KEYPAD_EDGE_FALLING, true);
      trellis.registerCallback(x, y, on_trellis_key_event);
    }
  }

  init_key_colors();
  trellis.show();
}

TrellisCallback on_trellis_key_event(keyEvent evt)
{
  Serial.println(evt.bit.NUM);
  if (evt.bit.EDGE == SEESAW_KEYPAD_EDGE_RISING)
  {
    // trellis.setPixelColor(evt.bit.NUM, Adafruit_NeoPixel::ColorHSV(random(1000000), hue_2, brightness_2));
    // trellis.show();
    Event e{evt.bit.NUM, 1};
    event_queue_ptr->push(e); // so clean
  }
  else if (evt.bit.EDGE == SEESAW_KEYPAD_EDGE_FALLING)
  {
    // trellis.setPixelColor(evt.bit.NUM, Adafruit_NeoPixel::ColorHSV(color, hue, brightness));
    // trellis.show();
    Event e{evt.bit.NUM, 0};
    event_queue_ptr->push(e);
  }
  return 0;
}

// ========= EVENT HANDLING ==========

void handleKeyEvents(EventQueue &event_queue, PlayEngine &playEngine)
{
  Event event;
  while (event_queue.consume_once(event))
  {
    size_t id = (NUM_KEYS - 1) - event.id;
    // top left on the trellis board returns 31
    // but in the [trellisButtons] map that position would be index 0.

    TrellisButton button = trellisButtons[id];
    switch (button.buttonType)
    {
    case InputKeyType::NoteKey:
    {
      Serial.println("note key");
      playEngine.togglePlayNote(button.value, event.value);
      break;
    }
    case InputKeyType::PitchUp:
    {
      Serial.println("pitch up");
      if (event.value)
        playEngine.handlePitchUp(&pitchUpBtn);
      break;
    }
    case InputKeyType::PitchDown:
    {
      Serial.println("pitch down");
      if (event.value)
        playEngine.handlePitchDown(&pitchDownBtn);
      break;
    }
    case InputKeyType::EncoderUpdate:
    {

      Serial.println("encoder update");
      break;
    }
    }
  }
}

// trellis.begin() -> Init
// trellis.setPixelColor(i, color) -> Color change
// trellis.show() -> Update board
// trellis.read() -> Checks buttons on both boards

// Goal -> Connect button array to new board loadout
// Goal -> Then, have the button's change light when pressed, then go back to a neutral color
// Goal -> Neutral color -- White, color change (Cool if it was a random color)...