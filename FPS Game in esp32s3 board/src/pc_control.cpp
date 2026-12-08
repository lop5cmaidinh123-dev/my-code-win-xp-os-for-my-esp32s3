#include "pc_control.h"

#include <Arduino.h>
#include <BleCombo.h>
#include <BLEDevice.h>
#include <esp_gap_ble_api.h>

namespace {

enum : uint8_t { PC_KEY_TAB = 1, PC_KEY_BACKSPACE, PC_KEY_ENTER };

BleComboKeyboard keyboard("ESP32 PC Control", "DIY", 100);
BleComboMouse mouse(&keyboard);
bool bleStarted = false;
bool btAllowAdv = true;
bool lastLink = false;
uint32_t lastAdvMs = 0;
bool shiftEnabled = false;
bool touchActive = false;
bool touchOnPad = false;
bool touchMoved = false;
int touchStartX = 0;
int touchStartY = 0;
int touchLastX = 0;
int touchLastY = 0;
lv_obj_t* screen = nullptr;
lv_obj_t* statusLabel = nullptr;
lv_obj_t* shiftButton = nullptr;
lv_obj_t* btScreen = nullptr;
lv_obj_t* btRow[4];
lv_obj_t* btInfo = nullptr;
esp_ble_bond_dev_t bonds[8];
int bondCount = 0;

bool linkReady() {
  return bleStarted && keyboard.isConnected();
}

bool btVisible() {
  return btScreen && !lv_obj_has_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
}

lv_color_t color(uint32_t value) {
  return lv_color_hex(value);
}

void setStatus(const char* text) {
  if (statusLabel) lv_label_set_text(statusLabel, text);
}

void updateShiftButton() {
  if (!shiftButton) return;
  lv_label_set_text(lv_obj_get_child(shiftButton, 0),
                    shiftEnabled ? "SHIFT" : "Shift");
  lv_obj_set_style_bg_color(shiftButton,
                            color(shiftEnabled ? 0x9fc5ee : 0xece9d8), 0);
}

lv_obj_t* makeLabel(lv_obj_t* parent, const char* text, uint32_t textColor) {
  lv_obj_t* label = lv_label_create(parent);
  lv_label_set_text(label, text);
  lv_obj_set_style_text_color(label, color(textColor), 0);
  return label;
}

lv_obj_t* makePanel(lv_obj_t* parent, int x, int y, int width, int height,
                    uint32_t background, int radius = 0) {
  lv_obj_t* panel = lv_obj_create(parent);
  lv_obj_remove_style_all(panel);
  lv_obj_set_pos(panel, x, y);
  lv_obj_set_size(panel, width, height);
  lv_obj_set_style_bg_color(panel, color(background), 0);
  lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(panel, radius, 0);
  lv_obj_clear_flag(panel, LV_OBJ_FLAG_SCROLLABLE);
  return panel;
}

lv_obj_t* makeButton(lv_obj_t* parent, int x, int y, int width, int height,
                     const char* text, bool keyboardKey = false) {
  lv_obj_t* button = lv_btn_create(parent);
  lv_obj_set_pos(button, x, y);
  lv_obj_set_size(button, width, height);
  lv_obj_set_style_pad_all(button, 0, 0);
  lv_obj_set_style_radius(button, keyboardKey ? 2 : 3, 0);
  lv_obj_set_style_shadow_width(button, 0, 0);
  lv_obj_set_style_bg_color(button, color(0xece9d8), 0);
  lv_obj_set_style_bg_color(button, color(0xc8d7e8), LV_STATE_PRESSED);
  lv_obj_set_style_border_width(button, 1, 0);
  lv_obj_set_style_border_color(button, color(keyboardKey ? 0x7d8b99 : 0x003c74), 0);
  lv_obj_t* label = makeLabel(button, text, 0x111111);
  lv_obj_center(label);
  return button;
}

void refreshBt() {
  bondCount = 8;
  if (esp_ble_get_bond_device_num() > 0)
    esp_ble_get_bond_device_list(&bondCount, bonds);
  else
    bondCount = 0;
  for (int i = 0; i < 4; ++i) {
    if (i < bondCount) {
      uint8_t* a = bonds[i].bd_addr;
      char t[24];
      snprintf(t, sizeof(t), "%02X:%02X:%02X:%02X:%02X:%02X",
               a[0], a[1], a[2], a[3], a[4], a[5]);
      lv_label_set_text(btRow[i], t);
    } else {
      lv_label_set_text(btRow[i], "-");
    }
  }
  lv_label_set_text(btInfo, linkReady() ? "Dang ket noi" :
                            (btAllowAdv ? "Cho ghep doi..." : "Da ngat Bluetooth"));
}

void btTap(int x, int y) {
  if (y < 26 && x >= 258) {
    lv_obj_add_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
    return;
  }
  for (int i = 0; i < 4; ++i) {
    if (i < bondCount && x >= 250 && y >= 34 + i * 30 && y < 58 + i * 30) {
      esp_ble_gap_disconnect(bonds[i].bd_addr);
      esp_ble_remove_bond_device(bonds[i].bd_addr);
      delay(100);
      refreshBt();
      return;
    }
  }
  if (y >= 170 && y < 200) {
    if (x < 155) {  // Ngat
      for (int i = 0; i < bondCount; ++i) esp_ble_gap_disconnect(bonds[i].bd_addr);
      btAllowAdv = false;
      BLEDevice::stopAdvertising();
    } else if (x >= 165) {  // Ghep moi / noi lai
      btAllowAdv = true;
      BLEDevice::startAdvertising();
    }
    refreshBt();
  }
}

void closeScreen() {
  shiftEnabled = false;
  touchActive = false;
  if (linkReady()) {
    keyboard.releaseAll();
    mouse.release(MOUSE_LEFT);
    mouse.release(MOUSE_RIGHT);
  }
  if (btScreen) lv_obj_add_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
  if (screen) lv_obj_add_flag(screen, LV_OBJ_FLAG_HIDDEN);
}

void sendKey(uint8_t key) {
  if (!linkReady()) {
    setStatus("Chua ket noi Bluetooth");
    return;
  }

  const char* name = nullptr;
  if (key == PC_KEY_TAB) {
    keyboard.write(KEY_TAB);
    name = "Tab";
  } else if (key == PC_KEY_BACKSPACE) {
    keyboard.write(KEY_BACKSPACE);
    name = "Back";
  } else if (key == PC_KEY_ENTER) {
    keyboard.write(KEY_RETURN);
    name = "Enter";
  } else if (key == ' ') {
    keyboard.write(' ');
    name = "Space";
  } else {
    if (shiftEnabled && key >= 'a' && key <= 'z') key = key - 'a' + 'A';
    keyboard.write(key);
    if (shiftEnabled) {
      shiftEnabled = false;
      updateShiftButton();
    }
  }

  char status[24];
  if (name) snprintf(status, sizeof(status), "BT: %s", name);
  else snprintf(status, sizeof(status), "BT: phim %c",
                key >= 32 && key <= 126 ? key : '?');
  setStatus(status);
}

void handleTap(int x, int y) {
  if (y < 26 && x >= 258) {
    closeScreen();
    return;
  }
  if (y < 26 && x >= 224 && x < 256) {
    refreshBt();
    lv_obj_clear_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(btScreen);
    return;
  }
  if (!linkReady()) {
    setStatus("Chua ket noi Bluetooth");
    return;
  }

  if (y >= 100 && y < 126) {
    if (x < 155) {
      mouse.click(MOUSE_LEFT);
      setStatus("BT: click trai");
    } else if (x >= 165) {
      mouse.click(MOUSE_RIGHT);
      setStatus("BT: click phai");
    }
  } else if (y >= 130 && y < 149 && x >= 6 && x < 316) {
    int column = (x - 6) / 31;
    if (column < 10 && (x - 6) % 31 < 29)
      sendKey((uint8_t)"1234567890"[column]);
  } else if (y >= 150 && y < 169 && x >= 6 && x < 316) {
    int column = (x - 6) / 31;
    if (column < 10 && (x - 6) % 31 < 29)
      sendKey((uint8_t)"qwertyuiop"[column]);
  } else if (y >= 170 && y < 189 && x >= 21 && x < 300) {
    int column = (x - 21) / 31;
    if (column < 9 && (x - 21) % 31 < 29)
      sendKey((uint8_t)"asdfghjkl"[column]);
  } else if (y >= 190 && y < 209) {
    if (x < 39) {
      shiftEnabled = !shiftEnabled;
      updateShiftButton();
    } else if (x >= 41 && x < 251) {
      int column = (x - 41) / 30;
      if (column < 7 && (x - 41) % 30 < 28)
        sendKey((uint8_t)"zxcvbnm"[column]);
    } else if (x >= 256) {
      sendKey(PC_KEY_BACKSPACE);
    }
  } else if (y >= 211 && y < 232) {
    if (x < 54) sendKey(PC_KEY_TAB);
    else if (x < 260) sendKey(' ');
    else sendKey(PC_KEY_ENTER);
  }
}

}  // namespace

bool pcControlBegin() {
  if (bleStarted) return true;
  keyboard.begin();
  mouse.begin();
  bleStarted = true;
  return true;
}

void pcControlTick() {
  if (!bleStarted) return;

  // Tu quang ba lai khi mat ket noi
  if (btAllowAdv && !keyboard.isConnected() && millis() - lastAdvMs >= 3000) {
    lastAdvMs = millis();
    BLEDevice::startAdvertising();
  }

  // Cap nhat trang thai khi ket noi thay doi
  bool link = keyboard.isConnected();
  if (link != lastLink) {
    lastLink = link;
    setStatus(link ? "Bluetooth da ket noi" : "Cho ghep doi Bluetooth");
    if (btVisible()) refreshBt();
  }
}

void pcControlInitialize(lv_obj_t* parent) {
  screen = lv_obj_create(parent);
  lv_obj_remove_style_all(screen);
  lv_obj_set_size(screen, 320, 240);
  lv_obj_set_style_bg_color(screen, color(0xdce7f3), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
  lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(screen, LV_OBJ_FLAG_HIDDEN);

  lv_obj_t* header = makePanel(screen, 0, 0, 320, 26, 0x245edb);
  lv_obj_t* title = makeLabel(header, "PC Control", 0xffffff);
  lv_obj_set_pos(title, 6, 6);
  statusLabel = makeLabel(header, "", 0xffffff);
  lv_obj_set_pos(statusLabel, 86, 6);
  lv_obj_set_width(statusLabel, 134);
  lv_label_set_long_mode(statusLabel, LV_LABEL_LONG_DOT);
  makeButton(header, 224, 2, 30, 21, "BT");
  makeButton(header, 258, 2, 58, 21, "Quay lai");

  lv_obj_t* pad = makePanel(screen, 5, 29, 310, 68, 0x26374a, 4);
  lv_obj_center(makeLabel(pad, "Keo de di chuyen chuot; cham de click", 0xffffff));
  makeButton(screen, 5, 100, 150, 25, "Click trai");
  makeButton(screen, 165, 100, 150, 25, "Click phai");

  static const char* numbers = "1234567890";
  static const char* row1 = "qwertyuiop";
  static const char* row2 = "asdfghjkl";
  static const char* row3 = "zxcvbnm";
  for (int i = 0; i < 10; ++i) {
    char label[2] = {numbers[i], '\0'};
    makeButton(screen, 6 + i * 31, 130, 29, 18, label, true);
    label[0] = row1[i];
    makeButton(screen, 6 + i * 31, 150, 29, 18, label, true);
  }
  for (int i = 0; i < 9; ++i) {
    char label[2] = {row2[i], '\0'};
    makeButton(screen, 21 + i * 31, 170, 29, 18, label, true);
  }
  shiftButton = makeButton(screen, 5, 190, 33, 18, "Shift", true);
  for (int i = 0; i < 7; ++i) {
    char label[2] = {row3[i], '\0'};
    makeButton(screen, 41 + i * 30, 190, 28, 18, label, true);
  }
  makeButton(screen, 256, 190, 59, 18, "Back", true);
  makeButton(screen, 5, 211, 48, 20, "Tab", true);
  makeButton(screen, 57, 211, 202, 20, "Space", true);
  makeButton(screen, 263, 211, 52, 20, "Enter", true);

  // Man quan ly Bluetooth
  btScreen = makePanel(screen, 0, 0, 320, 240, 0xdce7f3);
  lv_obj_add_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
  lv_obj_t* bh = makePanel(btScreen, 0, 0, 320, 26, 0x245edb);
  lv_obj_set_pos(makeLabel(bh, "Bluetooth", 0xffffff), 6, 6);
  makeButton(bh, 258, 2, 58, 21, "Quay lai");
  for (int i = 0; i < 4; ++i) {
    btRow[i] = makeLabel(btScreen, "-", 0x111111);
    lv_obj_set_pos(btRow[i], 8, 40 + i * 30);
    makeButton(btScreen, 250, 34 + i * 30, 62, 24, "Xoa");
  }
  makeButton(btScreen, 5, 170, 150, 30, "Ngat ket noi");
  makeButton(btScreen, 165, 170, 150, 30, "Ghep moi / Noi lai");
  btInfo = makeLabel(btScreen, "", 0x111111);
  lv_obj_set_pos(btInfo, 8, 212);
}

void pcControlOpen() {
  shiftEnabled = false;
  updateShiftButton();
  setStatus(linkReady() ? "Bluetooth da ket noi" : "Cho ghep doi Bluetooth");
  if (btScreen) lv_obj_add_flag(btScreen, LV_OBJ_FLAG_HIDDEN);
  if (screen) {
    lv_obj_clear_flag(screen, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(screen);
  }
}

bool pcControlHandleTouch(int x, int y, bool touched) {
  if (!screen || lv_obj_has_flag(screen, LV_OBJ_FLAG_HIDDEN)) {
    touchActive = false;
    return false;
  }

  if (touched) {
    if (!touchActive) {
      touchActive = true;
      touchStartX = touchLastX = x;
      touchStartY = touchLastY = y;
      touchOnPad = !btVisible() && x >= 5 && x < 315 && y >= 29 && y < 97;
      touchMoved = false;
    } else {
      int dx = x - touchLastX;
      int dy = y - touchLastY;
      if (abs(dx) > 40 || abs(dy) > 40) dx = dy = 0;  // bo diem nhay
      if (abs(x - touchStartX) + abs(y - touchStartY) > 8) touchMoved = true;
      if (touchOnPad && linkReady() && (dx || dy))
        mouse.move((int8_t)constrain(dx * 2, -127, 127),
                   (int8_t)constrain(dy * 2, -127, 127));
      touchLastX = x;
      touchLastY = y;
    }
  } else if (touchActive) {
    if (touchOnPad) {
      if (!touchMoved && linkReady()) {
        mouse.click(MOUSE_LEFT);
        setStatus("BT: click trai");
      }
    } else if (!touchMoved) {
      if (btVisible()) btTap(touchStartX, touchStartY);
      else handleTap(touchStartX, touchStartY);
    }
    touchActive = false;
  }
  return true;
}