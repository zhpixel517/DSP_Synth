#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "core/lv_obj_style.h"
#include "header.hpp"
#include "config.hpp"
#include "widgets/table/lv_table.h"
#include <cstdint>
// #include <string>


static lv_obj_t* label;
static lv_obj_t* volumeBar;
static lv_obj_t* keyTable;
static lv_obj_t* circles[4];


// Only used in this file, so it can be static again
static void flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.writePixels((uint16_t *)px_map, w * h, true, true);
  tft.endWrite();

  lv_display_flush_ready(disp);
}


void displayInit() {
  tft.begin();
  tft.invertDisplay(true);
  tft.setRotation(1);

  lv_init();   // must be first LVGL call
  lv_tick_set_cb([]() -> uint32_t { return millis(); });

  lv_display_t *display = lv_display_create(W, H);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_flush_cb(display, flush_cb);
  lv_display_set_buffers(display, buf1, buf2, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);

  lv_obj_t * screen = lv_screen_active();
  lv_obj_set_style_bg_color(screen, lv_color_white(), 0);

  label = lv_label_create(screen);  
  volumeBar = lv_bar_create(screen);
  keyTable = lv_table_create(screen);


  // init different font
  lv_obj_set_style_text_font(keyTable, &lv_font_unscii_16, 0);
  lv_obj_set_style_text_font(label, &lv_font_unscii_16, 0);


  // testing label  
  lv_label_set_text(label, "TESTING");
  lv_obj_align(label, LV_ALIGN_BOTTOM_MID, 0, -35);


  // init volume bar
  lv_obj_set_size(volumeBar, 200, 20);
  lv_obj_align(volumeBar, LV_ALIGN_BOTTOM_MID, 0, -10);
  lv_bar_set_range(volumeBar, 0, 100);
  lv_bar_set_value(volumeBar, 0, LV_ANIM_OFF);


  // init table labels
  static const char* table_labels[16] = {
    "-", "C#", "D#", "$", "F#", "G#", "A#", "+",
    "C", "D", "E", "F", "G", "A", "B", "C"
  };


  // table setting up along with padding
  lv_table_set_row_count(keyTable, 2);
  lv_table_set_column_count(keyTable, 8);
  lv_obj_set_style_pad_all(keyTable, 4, LV_PART_ITEMS);
  lv_obj_set_style_text_align(keyTable, LV_TEXT_ALIGN_CENTER, LV_PART_ITEMS);
  lv_obj_set_pos(keyTable, 120, 125);

  // lines inbetween characters
  lv_obj_set_style_border_width(keyTable, 1, LV_PART_ITEMS);
  lv_obj_set_style_border_color(keyTable, lv_color_black(), LV_PART_ITEMS);
  lv_obj_set_style_border_side(keyTable, LV_BORDER_SIDE_FULL, LV_PART_ITEMS);
  
  for (uint8_t c = 0; c < 8; c++) {
    lv_table_set_column_width(keyTable, c, 40);
  }

  for (uint8_t i = 0; i < 16; i++) {
  lv_table_set_cell_value(keyTable, i / 8, i % 8, table_labels[i]);
  }


  // rotary encoder labels
  static const int16_t circlePos[4][2] = {
  {20,  118},    // circle 0: x, y
  {20, 158},    // circle 1
  {65,  118},   // circle 2
  {65, 158}    // circle 3
  };

  for (uint8_t i = 0; i < 4; i++) {
    circles[i] = lv_obj_create(screen);
    lv_obj_set_size(circles[i], 25, 25);
    lv_obj_set_style_radius(circles[i], LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(circles[i], LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(circles[i], 3, 0);
    lv_obj_set_style_border_color(circles[i], lv_obj_get_style_bg_color(volumeBar, LV_PART_MAIN), 0);
    lv_obj_set_style_border_opa(circles[i], lv_obj_get_style_bg_opa(volumeBar, LV_PART_MAIN), 0);
    lv_obj_remove_flag(circles[i], LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(circles[i], circlePos[i][0], circlePos[i][1]);


    lv_obj_t* inner = lv_obj_create(circles[i]);
    lv_obj_set_size(inner, 19, 19);   
    lv_obj_align(inner, LV_ALIGN_CENTER, -1, -1);   // x offset, y offset from the outer circle's center
    lv_obj_set_style_radius(inner, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(inner, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(inner, 1, 0);
    lv_obj_set_style_border_color(inner, lv_color_black(), 0);
    lv_obj_set_style_border_opa(inner, lv_obj_get_style_bg_opa(volumeBar, LV_PART_MAIN), 0);
    lv_obj_remove_flag(inner, LV_OBJ_FLAG_SCROLLABLE);
  }
}

void displayUpdate() {
  static uint32_t last = 0;
  if (millis() - last >= 5) {
    last = millis();
    lv_timer_handler();
  }
}
  
// Handles display during void loop function in main
void displayAll() { 
  int v = (int)(currentVolume * 100);            
  if (v < 0) v = 0;
  if (v > 100) v = 100;
  lv_bar_set_value(volumeBar, v, LV_ANIM_OFF);

}