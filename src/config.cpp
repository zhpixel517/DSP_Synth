#include "header.hpp"
#include <array>

UIState currentUIState = STATE_SYNTH;
File root;
int fileCount = 0;
int selectFileIndex = 0;
String fileNames[MAX_FILES];

// use this to map an integer position from the event queue to a [TrellisButton]
// I made this sort of look like the keypad itself, so don't mess with the formatting! makes it easy to swap functions of buttons
// I initialize the starting value to 0 for all of them.
const TrellisButton trellisButtons[NUM_KEYS] = {
    // top left is 31
    TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0},

    TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::Generic, 0},

    TrellisButton{InputKeyType::PitchDown, 0}, TrellisButton{InputKeyType::NoteKey, 1}, TrellisButton{InputKeyType::NoteKey, 3}, TrellisButton{InputKeyType::Generic, 0}, TrellisButton{InputKeyType::NoteKey, 6}, TrellisButton{InputKeyType::NoteKey, 8}, TrellisButton{InputKeyType::NoteKey, 10}, TrellisButton{InputKeyType::PitchUp, 0},

    TrellisButton{InputKeyType::NoteKey, 0}, TrellisButton{InputKeyType::NoteKey, 2}, TrellisButton{InputKeyType::NoteKey, 4}, TrellisButton{InputKeyType::NoteKey, 5}, TrellisButton{InputKeyType::NoteKey, 7}, TrellisButton{InputKeyType::NoteKey, 9}, TrellisButton{InputKeyType::NoteKey, 11}, TrellisButton{InputKeyType::NoteKey, 12}
    // bottom right is 0
};

bool lastSwitchButtonState = HIGH;
unsigned long lastSwitchDebounceTime = 0;
bool lastSelectButtonState = HIGH;
unsigned long lastSelectDebounceTime = 0;
bool switchState = HIGH;
bool selectState = HIGH;

Encoder volumeControl(encoder_A, encoder_B);
long oldPosition = -999;
float currentVolume = 0.0;

DebouncedButton pitchUpBtn(pitch_up);
DebouncedButton pitchDownBtn(pitch_down);

// Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);
Adafruit_HX8357 tft(TFT_CS, TFT_DC, TFT_RST);
DMAMEM uint16_t buf1[W * H / 10] __attribute__((aligned(4)));  
DMAMEM uint16_t buf2[W * H / 10] __attribute__((aligned(4))); 