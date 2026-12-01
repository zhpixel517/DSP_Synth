#include "button_logic.hpp"
#include "event_queue.hpp"
#include "header.hpp"

static PlayEngine playEngine = PlayEngine();
static EventQueue eventQueue = EventQueue();

void setup() {
  Serial.begin(115200);

  init_trellis_keys(eventQueue);

  displayInit();
  CORE_PIN12_CONFIG = 2;

  playEngine.audioInit();

  for (int i = 0; i < NUM_KEYS; i++) {
    pinMode(buttonFrequencies[i].pin, INPUT_PULLUP);
  }

  pinMode(encoder_A, INPUT_PULLUP);
  pinMode(encoder_B, INPUT_PULLUP);
  pinMode(encoder_button, INPUT_PULLUP);
  pinMode(switch_button, INPUT_PULLUP);
  pinMode(pitch_up, INPUT_PULLUP);
  pinMode(pitch_down, INPUT_PULLUP);

  oldPosition = volumeControl.read();  
}

void loop() {
  trellis.read();
  displayUpdate();
  displayAll();

  playEngine.handlePitchUp(&pitchUpBtn);
  playEngine.handlePitchDown(&pitchDownBtn);
  
  // Added (:
  playEngine.handleKeyEvents(eventQueue);

//   // Switch between SD mode and SYNTH mode
//   int switchRead = digitalRead(switch_button);
//   if (switchRead != lastSwitchButtonState) {
//     lastSwitchDebounceTime = millis();
//   }
//   if ((millis() - lastSwitchDebounceTime) > DEBOUNCE_DELAY_MS) {
//     if (switchRead == LOW && lastSwitchButtonState == HIGH) {
//       if (currentUIState == STATE_SYNTH) {
//         currentUIState = STATE_SD_MENU;
//         playEngine.silenceAllKeys();
//       } else {
//         currentUIState = STATE_SYNTH;
//       }
//     }
//   }
//   lastSwitchButtonState = switchRead;

//   // SD mode: encoder button plays the selected file
//   int selectRead = digitalRead(encoder_button);
//   if (selectRead != lastSelectButtonState) {
//     lastSelectDebounceTime = millis();
//   }
//   if ((millis() - lastSelectDebounceTime) > DEBOUNCE_DELAY_MS && selectRead != selectState) {
//     selectState = selectRead;
//     if (selectState == LOW) {
//       if (currentUIState == STATE_SD_MENU && fileCount > 0) {
//         String filenameToPlay = fileNames[selectFileIndex];

//         // INSERT Display Logic

//         playEngine.playFile(filenameToPlay.c_str());
//         delay(800);
//       }
//     }
//   }
//   lastSelectButtonState = selectRead;

//   // SYNTH logic with volume control
//   if (currentUIState == STATE_SYNTH) {
//     long newPosition = volumeControl.read();

//     if (newPosition != oldPosition) {
//       long change = newPosition - oldPosition;
//       oldPosition = newPosition;

//       currentVolume += (change * 0.04);

//       if (currentVolume > 1.0) currentVolume = 1.0;
//       if (currentVolume < 0) currentVolume = 0;

//       playEngine.setMasterVolume(currentVolume);
//     }
//   }
//   else if (currentUIState == STATE_SD_MENU) {
//     long diff = volumeControl.read() - oldPosition;
//     bool changed = false;

//     while (diff >= countsPerClick) {
//       if (selectFileIndex < fileCount - 1) selectFileIndex++;
//       oldPosition += countsPerClick;
//       diff -= countsPerClick;
//       changed = true;
//     }
//     while (diff <= -countsPerClick) {
//       if (selectFileIndex > 0) selectFileIndex--;
//       oldPosition -= countsPerClick;
//       diff += countsPerClick;
//       changed = true;
//     }

//     if (changed) printf("Hello! ");
//   }
}






// Testing different state machine items and logic:







// #include "header.hpp"

// enum Machine_State {
//   Main_Menu = 0,
//   SD_Select_Menu = 1,
//   Piano_Mode = 2,
//   Beat_Maker = 3,
//   Cut_Songs = 4,
//   Tool_Menu = 5
// };

// Machine_State state = Main_Menu;

// void setup() {
// }

// void loop() {
//   switch(state) {
//     case Main_Menu:
//       Serial.println("One");
//       break;

//     case SD_Select_Menu:
//       Serial.println("Two");
//       break;

//     case Piano_Mode:
//       Serial.println("Three");
//       break;

//     case Beat_Maker:
//       Serial.println("Four");
//       break;

//     case Cut_Songs:
//       Serial.println("Five");
//       break;

//     case Tool_Menu:
//       Serial.println("Six");
//       break;
    
//     default:
//       Serial.println("Default");
//       break;

//   }
// }