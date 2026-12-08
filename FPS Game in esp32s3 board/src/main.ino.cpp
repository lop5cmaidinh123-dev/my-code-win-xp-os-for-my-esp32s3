# 1 "C:\\Users\\Admin\\AppData\\Local\\Temp\\tmp5usb1_2e"
#include <Arduino.h>
# 1 "D:/FPS Game in esp32s3 board/src/main.ino"

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include <XPT2046_Touchscreen.h>
#include <lvgl.h>
#include "app_icons.h"
#include <LittleFS.h>
#include <Preferences.h>
#include <nvs_flash.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_now.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <map>
#include <new>
#include "blender_types.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include "formula_parser.h"
#include "dog_animations_lr.h"
#include "wallpaper.h"
#include "gemini_root_ca.h"
#include "gemini_types.h"
#include "blockcraft_game.h"
#include "city_game.h"
#include "pc_control.h"

#if defined(__has_include)
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#endif
#ifndef AI_HOI_GEMINI_API_KEY
#define AI_HOI_GEMINI_API_KEY ""
#endif

#define TFT_CS 10
#define TFT_RST 9
#define TFT_DC 8
#define TFT_MOSI 11
#define TFT_SCK 12
#define T_CLK 4
#define T_DIN 5
#define T_DO 6
#define T_CS 7
#define TOUCH_Z_MIN 400


#define F12 (&uiFont12)
#define F10 (&lv_font_montserrat_10)
#define F22 (&uiFont22)
static bool uiEnglish = false;
static lv_font_t uiFont12, uiFont22, vietnameseFallbackFont;
static Preferences osPrefs;
static bool osPrefsReady = false;
static uint8_t screenBrightness = 255;
static lv_timer_t* brightnessSaveTimer = nullptr;
static const char* MP[] = {"àáảãạăằắẳẵặâầấẩẫậ", "a", "ÀÁẢÃẠĂẰẮẲẴẶÂẦẤẨẪẬ", "A", "èéẻẽẹêềếểễệ", "e", "ÈÉẺẼẸÊỀẾỂỄỆ", "E",
                           "ìíỉĩị", "i", "ÌÍỈĨỊ", "I", "òóỏõọôồốổỗộơờớởỡợ", "o", "ÒÓỎÕỌÔỒỐỔỖỘƠỜỚỞỠỢ", "O",
                           "ùúủũụưừứửữự", "u", "ÙÚỦŨỤƯỪỨỬỮỰ", "U", "ỳýỷỹỵ", "y", "ỲÝỶỸỴ", "Y", "đ", "d", "Đ", "D"};
struct UiTranslation { const char* vi; const char* en; };
static const UiTranslation UI_TRANSLATIONS[] = {
  {"Âm lượng", "Volume"}, {"Đã cho ăn!", "Fed!"}, {"Đã lưu ✓", "Saved ✓"},
  {"Đã lưu cấu hình trên thiết bị.", "Settings saved on this device."},
  {"Đã nhận phản hồi.", "Response received."}, {"Đã xóa hội thoại trong RAM.", "Chat history cleared from RAM."},
  {"Độ ẩm cây", "Plant moisture"}, {"Độ ẩm đất", "Soil moisture"},
  {"Phố Rực Sáng", "Neon City"},
  {"Chưa nhận dữ liệu", "Waiting for sensor data"},
  {"Đang nhận dữ liệu", "Receiving sensor data"},
  {"Mất tín hiệu cảm biến", "Sensor signal lost"},
  {"ESP-NOW chưa sẵn sàng", "ESP-NOW is unavailable"},
  {"ADC cảm biến", "Sensor ADC"}, {"ESP32 đo", "Sensor ESP32"},
  {"ESP32 đo:", "Sensor ESP32:"}, {"Chưa có", "Not available"},
  {"MAC ESP32-S3", "ESP32-S3 MAC"}, {"MAC ESP32-S3:", "ESP32-S3 MAC:"},
  {"Thông báo", "Notification"}, {"Lỗi Windows", "Windows Error"},
  {"Đóng", "Close"}, {"OK", "OK"},
  {"Tệp đã xóa", "File deleted"}, {"Không xóa được tệp", "Could not delete file"},
  {"Shiba đói rồi! Giữ vào Shiba để cho ăn.", "Shiba is hungry! Hold Shiba to feed."},
  {"Đang gửi yêu cầu tới Gemini...", "Sending request to Gemini..."},
  {"Yêu cầu Gemini hoàn tất.", "Gemini request completed."},
  {"Đã lưu tệp", "File saved"},
  {"Lỗi", "Error"},
  {"Thiết bị khởi động lại sau lỗi hệ thống.", "The device restarted after a system fault."},
  {"Google Search", "Google Search"}, {"Tìm kiếm trên Google", "Search Google"},
  {"Tìm kiếm", "Search"}, {"Đang tìm trên Google...", "Searching Google..."},
  {"Nhập từ khóa để tìm kiếm.", "Enter search terms."},
  {"Từ khóa tìm kiếm quá dài.", "Search query is too long."},
  {"Đang có yêu cầu mạng; vui lòng đợi.", "A network request is already in progress; please wait."},
  {"Hàng đợi tìm kiếm chưa sẵn sàng.", "Search queue is not ready."},
  {"Không đủ bộ nhớ để tìm kiếm.", "Not enough memory to search."},
  {"Không thể tạo tác vụ tìm kiếm.", "Could not start the search task."},
  {"Không chuyển được kết quả tìm kiếm lên giao diện.", "Could not deliver search results to the UI."},
  {"Mở Gemini > Thiết lập để lưu Wi-Fi trước.", "Open Gemini > Settings to save Wi-Fi first."},
  {"Đã kết nối", "Connected"}, {"Đang kết nối...", "Connecting..."},
  {"Chưa kết nối", "Not connected"}, {"Kết nối thất bại", "Connection failed"},
  {"Quét Wi-Fi", "Scan Wi-Fi"}, {"Đang quét...", "Scanning..."},
  {"Quét lại", "Scan again"}, {"Không tìm thấy mạng Wi-Fi.", "No Wi-Fi networks found."},
  {"Quét Wi-Fi thất bại.", "Wi-Fi scan failed."},
  {"Danh sách mạng Wi-Fi.", "Wi-Fi network list."},
  {"Đã chọn mạng; nhập mật khẩu.", "Network selected; enter password."},
  {"Không lưu được cấu hình Wi-Fi.", "Could not save Wi-Fi settings."},
  {"Mạng", "Network"}, {"Mật khẩu", "Password"},
  {"Hủy", "Cancel"},
  {"Không kết nối được Wi-Fi.", "Could not connect to Wi-Fi."},
  {"Không mở được kết nối an toàn tới Google.", "Could not establish a secure connection to Google."},
  {"Google không trả kết quả đọc được. Thử từ khóa khác.", "Google returned no readable results. Try another query."},
  {"Kết quả Google cho:", "Google results for:"},
  {"Trình duyệt đang tìm kiếm; vui lòng đợi.", "The browser is searching; please wait."},
  {"Bạn quên mật khẩu?\nBấm nút \"?\" để xem gợi ý. Hãy nhập lại và kiểm tra chữ hoa, chữ thường.",
   "Forgot your password?\nTap \"?\" for a hint. Re-enter it and check uppercase and lowercase letters."},
  {"Địa chỉ", "Address"}, {"Đợi yêu cầu hiện tại hoàn tất rồi hãy xóa.", "Wait for the current request to finish before clearing."},
  {"Để bắt đầu, hãy bấm vào tên người dùng của bạn", "To begin, click your user name."},
  {"Độ sáng", "Brightness"}, {"Đăng xuất", "Log out"}, {"Đang chờ mở game...", "Waiting to open the game..."},
  {"Đang gửi câu hỏi tới Gemini...", "Sending question to Gemini..."},
  {"Đang kiểm tra Wi-Fi và Gemini API...", "Checking Wi-Fi and Gemini API..."},
  {"Đang xử lý, vui lòng đợi.", "Working, please wait."}, {"Đi", "Go"},
  {"Bản demo chưa có kết nối mạng.", "The demo is not connected to the internet."},
  {"Chạm để chọn · giữ để thao tác", "Tap to select · hold to interact"}, {"Chi tiết", "Details"},
  {"Gợi ý mật khẩu\nMật khẩu của Shiba là 1234.", "Password hint\nShiba's password is 1234."},
  {"Hãy chèn đĩa vào ổ đĩa D:.", "Please insert a disk into drive D:."},
  {"Hãy nhập API key trong Thiết lập.", "Enter the API key in Settings."},
  {"Hãy nhập câu hỏi trước.", "Enter a question first."}, {"Hỏi Gemini…", "Ask Gemini..."},
  {"Hàng đợi mạng chưa sẵn sàng.", "The network queue is not ready."},
  {"Kết nối", "Connection"}, {"Wi-Fi: chưa kết nối", "Wi-Fi: not connected"},
  {"Wi-Fi: Đang kết nối...", "Wi-Fi: Connecting..."},
  {"Chưa chọn mạng Wi-Fi.", "No Wi-Fi network selected."},
  {"Chọn mạng Wi-Fi (* cần mật khẩu).", "Select a Wi-Fi network (* requires a password)."},
  {"Đã quét; hiển thị tối đa 8 mạng.", "Scan complete; showing up to 8 networks."},
  {"Mạng Wi-Fi không yêu cầu mật khẩu.", "This Wi-Fi network does not require a password."},
  {"Mật khẩu Wi-Fi quá dài.", "The Wi-Fi password is too long."},
  {"Đã ngắt kết nối Wi-Fi.", "Disconnected from Wi-Fi."},
  {"Đã kết nối Wi-Fi.", "Connected to Wi-Fi."},
  {"Đã kết nối nhưng không lưu được mật khẩu.", "Connected, but the password could not be saved."},
  {"Không đủ bộ nhớ để gửi yêu cầu.", "Not enough memory to send the request."},
  {"Không đủ bộ nhớ để mở Block Craft", "Not enough memory to open Block Craft"},
  {"Không đủ bộ nhớ để tạo màn hình game", "Not enough memory to create the game screen"},
  {"Không lưu được API key.", "Could not save the API key."},
  {"Không lưu được mật khẩu Wi-Fi.", "Could not save the Wi-Fi password."},
  {"Không lưu được tên Wi-Fi.", "Could not save the Wi-Fi name."},
  {"Không tạo được bộ hẹn giờ game", "Could not create the game timer"},
  {"Không tạo được tác vụ mạng.", "Could not create the network task."},
  {"Không xác minh được API key đã lưu.", "Could not verify the saved API key."},
  {"Không mở được vùng lưu Gemini (NVS).", "Could not open Gemini storage (NVS)."},
  {"Không xác minh được cấu hình Gemini đã lưu.", "Could not verify the saved Gemini settings."},
  {"Khóa lưu trong NVS của thiết bị, không nằm trong firmware.", "The key is stored in device NVS, not in the firmware."},
  {"Lưu", "Save"}, {"Màn hình 2.8in · 320×240", "2.8in display · 320×240"},
  {"Máy đã tắt. Bấm để bật lại.", "The computer is off. Tap to turn it on."},
  {"Máy tính của tôi", "My Computer"}, {"Máy tính bỏ túi", "Calculator"}, {"Mới", "New"},
  {"Trình duyệt", "Browser"}, {"Block Craft", "Block Craft"}, {"Word", "Word"}, {"Excel", "Excel"},
  {"Code", "Code"}, {"Paint", "Paint"}, {"Terminal", "Terminal"}, {"Cài đặt", "Settings"},
  {"Mật khẩu mạng", "Network password"}, {"Mật khẩu Wi-Fi", "Wi-Fi password"},
  {"Nét", "Size"}, {"Nơi khác", "Other places"}, {"Nhập địa chỉ", "Enter address"},
  {"Nhập API key", "Enter API key"}, {"Nhập mật khẩu", "Enter password"},
  {"Ngôn ngữ", "Language"}, {"Khởi động lại để áp dụng", "Restart to apply"},
  {"Đang khởi động lại...", "Restarting..."}, {"Không lưu được ngôn ngữ.", "Could not save the language."},
  {"Gửi", "Send"}, {"Lưu & kết nối", "Save & Connect"}, {"Quay lại", "Back"},
  {"Tạo", "Create"}, {"Thiết lập", "Settings"}, {"Xóa", "Clear"}, {"Wi-Fi (SSID)", "Wi-Fi (SSID)"},
  {"Soạn thảo mã", "Code editor"}, {"Soạn thảo văn bản", "Text editor"},
  {"Tài liệu của Shiba", "Shiba's Documents"}, {"Tài liệu của tôi", "My Documents"},
  {"Tác vụ tệp", "File tasks"}, {"Tên mạng Wi-Fi", "Wi-Fi network name"},
  {"Tên tệp", "File name"}, {"Tạo tệp mới", "Create a new file"}, {"Tắt máy", "Shut down"},
  {"Thư mục này trống.", "This folder is empty."}, {"Trò chuyện Gemini", "Gemini Chat"},
  {"Trang chủ", "Home"}, {"Wi-Fi/API key vượt quá độ dài cho phép.", "Wi-Fi/API key exceeds the allowed length."},
  {"Doge vui!", "Doge is happy!"},
  {"Shiba", "Shiba"}, {"Doge", "Doge"}
};
static const char* uiText(const char* text) {
  if (uiEnglish) {
    for (const UiTranslation& translation : UI_TRANSLATIONS) {
      if (strcmp(text, translation.vi) == 0) return translation.en;
    }
  }
  return text;
}
#define V(s) uiText(s)

class VietnameseGlyphCanvas : public Adafruit_GFX {
 public:
  static constexpr int16_t WIDTH = 40;
  static constexpr int16_t HEIGHT = 32;
  uint8_t pixels[WIDTH * HEIGHT];

  VietnameseGlyphCanvas() : Adafruit_GFX(WIDTH, HEIGHT) { clear(); }

  void clear() { memset(pixels, 0, sizeof(pixels)); }

  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
      pixels[(size_t)y * WIDTH + x] = color != 0;
  }
};

struct VietnameseGlyph {
  uint32_t codepoint;
  uint8_t width;
  uint8_t height;
  int8_t offsetX;
  int8_t offsetY;
  uint8_t advance;
  uint8_t bitmap[72];
};

static VietnameseGlyphCanvas vietnameseGlyphCanvas;
static U8G2_FOR_ADAFRUIT_GFX vietnameseGlyphRenderer;
static VietnameseGlyph vietnameseGlyphCache[192] = {};
static uint16_t vietnameseGlyphCacheNext = 0;
static constexpr int16_t VI_GLYPH_ORIGIN_X = 10;
static constexpr int16_t VI_GLYPH_BASELINE = 13;
static VietnameseGlyph* vietnameseFindGlyph(uint32_t codepoint);
static bool vietnameseGlyphDescriptor(const lv_font_t*, lv_font_glyph_dsc_t* descriptor,
                                      uint32_t codepoint, uint32_t);
static void initVietnameseFonts();
static void flush_cb(lv_disp_drv_t* d, const lv_area_t* a, lv_color_t* c);
static void touch_cb(lv_indev_drv_t*, lv_indev_data_t* d);
static void setBL(int brightness);
static void persistScreenBrightness();
static void saveScreenBrightness(lv_timer_t* timer);
static void brightnessChanged(lv_event_t* event);
static void restartForLanguage(lv_timer_t* timer);
static void languageChanged(lv_event_t* event);
static void renderDesktopPet();
static void setDesktopPetAnimation(uint8_t animation, uint8_t direction);
static void setDesktopPetAnimation(uint8_t animation);
static void saveDesktopPet();
static void loadDesktopPet();
static void petClick(lv_event_t* event);
static void petInput(lv_event_t* event);
static void positionDesktopPetStatus();
static void tickDesktopPet(lv_timer_t*);
static void tSort(int* a, int n);
static bool tSample(double& rx, double& ry);
static void tWaitPoint(double& rx, double& ry);
static bool tSolve3(double m[3][4], double out[3]);
static bool tFit(const double* rx, const double* ry, const double* gx,
                 const double* gy, int n);
static bool loadTouchCalibration();
static bool saveTouchCalibration();
static void calibrateTouch();
static void setT(lv_obj_t* l, const char* t);
static void moveWindow(lv_event_t* event);
static void buildSystemAlerts();
static lv_obj_t* tbr(lv_obj_t* p);
static void kbShow(bool s);
static void ta_click(lv_event_t* e);
static void kb_ev(lv_event_t* e);
static void plantEspNowReceive(const uint8_t* mac, const uint8_t* data, int length);
static void plantUiTick(lv_timer_t*);
static lv_obj_t* icon(lv_obj_t* p, int a, int s);
static void closePops();
static void show(int i);
static bool isOpen(int i);
static void openApp(int i);
static void closeApp(int i);
void gameReturnToLauncher();
static void scanF();
static String ext(const String& n);
static String rd(const String& n);
static void wr(const String& n, const String& s);
static bool removeFileWithAlert(const String& name);
static String uniq(const String& b, const String& x);
static int ftype(const String& n);
static void seed();
static void nowTm(struct tm& t);
static void tickClock(lv_timer_t*);
static void gmStatusText(const char* text);
static bool wifiStoreCredentials(const String& ssid, const String& password);
static void wifiLoadCredentials();
static void bub(const char* t, bool u);
static void gmRemember(const String& prompt, const String& answer);
static void gmQueueEvent(GeminiEvent* event);
static bool gmConnectNetwork(const GeminiJob* job, String& error);
static void geminiNetworkTask(void* parameter);
static bool gmStartJob(bool connectOnly);
static void gmSend(lv_event_t*);
static void gmUiTick(lv_timer_t*);
static void gmStartWifiScan(lv_event_t*);
static bool gmStoreSettings();
static void gmSaveSettings(lv_event_t*);
static void gmSaveAndConnect(lv_event_t*);
static void osWifiRefreshQuickStatus();
static String osWifiConnectedStatus(const String& ssid);
static void osWifiBeginConnection(const String& ssid, const String& password, bool persist);
static void osWifiStartScan(lv_event_t*);
static void osWifiOpenPanel(lv_event_t*);
static void osWifiReturnToQuickSettings(lv_event_t*);
static void osWifiSelectNetwork(lv_event_t* event);
static void osWifiConnect(lv_event_t*);
static void osWifiDisconnect(lv_event_t*);
static void osWifiUiTick(lv_timer_t*);
static void gmClearChat(lv_event_t*);
static void b_plant(lv_obj_t* b);
static void b_gem(lv_obj_t* b);
static void googleBack(lv_event_t*);
static void nav_go(lv_event_t*);
static String googleUrlEncode(const String& value);
static String googleHtmlText(const String& html, size_t start, size_t end);
static String extractGoogleResults(const String& html);
static void googleSearchTask(void* argument);
static void googleSearch(lv_event_t*);
static void googleUiTick(lv_timer_t*);
static void b_web(lv_obj_t* b);
static void sv_cb(lv_event_t* e);
static lv_obj_t* editor(lv_obj_t* b, int a);
static String codeDecodeString(const String& token);
static bool codeAppend(String& output, const String& text);
static bool codeExecutePrint(const String& statement, bool python, String& output);
static bool codeExecuteCout(String statement, String& output);
static bool codeAssignment(String statement, bool python);
static bool codeExecuteStatement(String statement, bool python, String& output);
static String codeStripComment(const String& line, bool python);
static bool codeStartsKeyword(const String& text, const char* keyword);
static bool codeEvaluateExpression(const String& source, double& value);
static bool codeCondition(const String& header, const char* keyword,
                          bool python, bool& result);
static bool codeStoreNumber(const String& name, double value);
static bool codeParsePythonRange(const String& header, String& variable,
                                 long& start, long& stop, long& step);
static void ws(Pz& p);
static double fa(Pz& p);
static double tm_(Pz& p);
static String disp(const String& c);
static String cn(int r, int c);
static void xrefresh();
static void b_xls(lv_obj_t* b);
static void tput(const String& s);
static void trun(String c);
static void b_ter(lv_obj_t* b);
static void bcFrame(lv_timer_t*);
static void bcTouch(lv_event_t* e);
static void b_bc(lv_obj_t* b);
static void cityFrame(lv_timer_t*);
static void cityTouch(lv_event_t* event);
static void b_city(lv_obj_t* body);
static void blenderUpdateParameters();
static BlenderVec3 blenderRotateView(const BlenderVec3& point);
static float blenderProject(const BlenderVec3& point, lv_point_t& projected);
static uint32_t blenderShadeColor(uint32_t color, float shade);
static BlenderVec3 blenderTransformVertex(const BlenderObject& object,
                                          const BlenderVec3& vertex, uint8_t index);
static BlenderVec3 blenderObjectVertex(const BlenderObject& object, int objectIndex,
                                       const BlenderVec3& vertex, uint8_t index);
static void blenderQueueTriangle(const BlenderVec3& a, const BlenderVec3& b,
                                 const BlenderVec3& c, uint32_t material,
                                 const BlenderObject& object);
static void blenderDrawTriangles();
static void blenderDrawObject(const BlenderObject& object, int objectIndex);
static void blenderRender();
static bool blenderSceneValid(const BlenderScene& scene);
static String blenderScenePath(uint8_t slot);
static bool blenderReadScene(uint8_t slot, BlenderScene& loaded, bool reportError);
static void blenderUpdateButtons();
static bool blenderLoadScene(uint8_t slot, bool reportError);
static void blenderSaveScene(lv_event_t*);
static void blenderDefaultScene();
static void blenderNewScene();
static void blenderNewObject(BlenderObject& object, uint8_t index);
static void blenderAddObject(lv_event_t*);
static void blenderSelectObject(lv_event_t*);
static void blenderDeleteObject(lv_event_t*);
static void blenderCyclePrimitive(lv_event_t*);
static void blenderCycleMaterial(lv_event_t*);
static void blenderNextMode(lv_event_t*);
static void blenderNextAxis(lv_event_t*);
static void blenderNextSlot(lv_event_t*);
static float blenderDragAxisAmount(int dx, int dy);
static void blenderAdjust(int direction);
static void blenderSelectVertex(int x, int y);
static void blenderTouch(lv_event_t* event);
static void blenderFrame(lv_timer_t*);
static void blenderStyleButton(lv_obj_t* button);
static lv_obj_t* blenderMenuButton(lv_obj_t* parent, const char* text, int width,
                                   lv_event_cb_t callback);
static void blenderSetCameraMode(lv_event_t*);
static void blenderShowSplash(lv_event_t*);
static void blenderDismissSplash();
static void blenderSplashNewScene(lv_event_t*);
static void blenderSplashOpenRecent(lv_event_t*);
static void b_blender(lv_obj_t* body);
static void b_calc(lv_obj_t* b);
static void pclear();
static void seg(int x1, int y1, int x2, int y2);
static void pfill(int x, int y);
static void pev(lv_event_t* e);
static void ptool(int k);
static void b_paint(lv_obj_t* b);
static void ttl(int a);
static void xparse(const String& s);
static void launch(int a, const String& f);
static void oa(int a);
static void lkEn(lv_obj_t* l, bool on);
static lv_obj_t* eitem(lv_obj_t* p, lv_obj_t* ic, const char* name, bool sel, lv_event_cb_t cb, intptr_t ud);
static void ofile(const String& n);
static lv_obj_t* fic(lv_obj_t* p, int a);
static void exTo(int q);
static void b_exp(lv_obj_t* b);
static void mkwin(int i);
static void avatar(lv_obj_t* p, int s);
static void balloon(bool hint);
static void enter(int i);
static void login();
static void ru();
static void build_login();
static void build_desktop();
static void build_off();
static void showBootError(const char* message);
void setup();
void loop();
#line 220 "D:/FPS Game in esp32s3 board/src/main.ino"
static VietnameseGlyph* vietnameseFindGlyph(uint32_t codepoint) {
  if (codepoint < 0x80 || codepoint > 0xFFFF) return nullptr;
  for (VietnameseGlyph& cached : vietnameseGlyphCache)
    if (cached.codepoint == codepoint) return &cached;

  const uint8_t* sourceFont = nullptr;
  u8g2_SetFont(&vietnameseGlyphRenderer.u8g2, u8g2_font_unifont_t_vietnamese1);
  if (u8g2_IsGlyph(&vietnameseGlyphRenderer.u8g2, (uint16_t)codepoint))
    sourceFont = u8g2_font_unifont_t_vietnamese1;
  else {
    u8g2_SetFont(&vietnameseGlyphRenderer.u8g2, u8g2_font_unifont_t_vietnamese2);
    if (u8g2_IsGlyph(&vietnameseGlyphRenderer.u8g2, (uint16_t)codepoint))
      sourceFont = u8g2_font_unifont_t_vietnamese2;
  }
  if (!sourceFont) return nullptr;

  u8g2_SetFont(&vietnameseGlyphRenderer.u8g2, sourceFont);
  u8g2_SetFontMode(&vietnameseGlyphRenderer.u8g2, 1);
  u8g2_SetForegroundColor(&vietnameseGlyphRenderer.u8g2, 0xFFFF);
  int advance = u8g2_GetGlyphWidth(&vietnameseGlyphRenderer.u8g2, (uint16_t)codepoint);
  if (advance <= 0) return nullptr;
  vietnameseGlyphCanvas.clear();
  u8g2_DrawGlyph(&vietnameseGlyphRenderer.u8g2, VI_GLYPH_ORIGIN_X,
                 VI_GLYPH_BASELINE, (uint16_t)codepoint);

  int minX = VietnameseGlyphCanvas::WIDTH, minY = VietnameseGlyphCanvas::HEIGHT;
  int maxX = -1, maxY = -1;
  for (int y = 0; y < VietnameseGlyphCanvas::HEIGHT; y++) {
    for (int x = 0; x < VietnameseGlyphCanvas::WIDTH; x++) {
      if (!vietnameseGlyphCanvas.pixels[(size_t)y * VietnameseGlyphCanvas::WIDTH + x]) continue;
      minX = min(minX, x);
      minY = min(minY, y);
      maxX = max(maxX, x);
      maxY = max(maxY, y);
    }
  }
  if (maxX < minX || maxY < minY || maxX - minX + 1 > 24 || maxY - minY + 1 > 24)
    return nullptr;

  VietnameseGlyph& glyph = vietnameseGlyphCache[vietnameseGlyphCacheNext++ % 192];
  memset(&glyph, 0, sizeof(glyph));
  glyph.codepoint = codepoint;
  glyph.width = (uint8_t)(maxX - minX + 1);
  glyph.height = (uint8_t)(maxY - minY + 1);
  glyph.offsetX = (int8_t)(minX - VI_GLYPH_ORIGIN_X);
  glyph.offsetY = (int8_t)(VI_GLYPH_BASELINE - minY - glyph.height);
  glyph.advance = (uint8_t)min(advance, 255);
  for (int y = 0; y < glyph.height; y++) {
    for (int x = 0; x < glyph.width; x++) {
      if (!vietnameseGlyphCanvas.pixels[(size_t)(minY + y) * VietnameseGlyphCanvas::WIDTH + minX + x])
        continue;
      int bit = y * glyph.width + x;
      glyph.bitmap[bit / 8] |= (uint8_t)(0x80u >> (bit % 8));
    }
  }
  return &glyph;
}

static bool vietnameseGlyphDescriptor(const lv_font_t*, lv_font_glyph_dsc_t* descriptor,
                                      uint32_t codepoint, uint32_t) {
  VietnameseGlyph* glyph = vietnameseFindGlyph(codepoint);
  if (!glyph) return false;
  int inkAdvance = glyph->offsetX + glyph->width + 1;
  int advance = inkAdvance > 0 && inkAdvance < glyph->advance ? inkAdvance : glyph->advance;
  if (advance < 4) advance = 4;
  descriptor->adv_w = (uint16_t)advance;
  descriptor->box_w = glyph->width;
  descriptor->box_h = glyph->height;
  descriptor->ofs_x = glyph->offsetX;
  descriptor->ofs_y = glyph->offsetY;
  descriptor->bpp = 1;
  descriptor->is_placeholder = 0;
  return true;
}

static const uint8_t* vietnameseGlyphBitmap(const lv_font_t*, uint32_t codepoint) {
  VietnameseGlyph* glyph = vietnameseFindGlyph(codepoint);
  return glyph ? glyph->bitmap : nullptr;
}

static void initVietnameseFonts() {
  vietnameseGlyphRenderer.begin(vietnameseGlyphCanvas);
  u8g2_SetFontMode(&vietnameseGlyphRenderer.u8g2, 1);
  u8g2_SetForegroundColor(&vietnameseGlyphRenderer.u8g2, 0xFFFF);
  vietnameseFallbackFont.get_glyph_dsc = vietnameseGlyphDescriptor;
  vietnameseFallbackFont.get_glyph_bitmap = vietnameseGlyphBitmap;
  vietnameseFallbackFont.line_height = 16;
  vietnameseFallbackFont.base_line = 3;
  uiFont12 = lv_font_montserrat_12;
  uiFont22 = lv_font_montserrat_22;
  uiFont12.fallback = &vietnameseFallbackFont;
  uiFont22.fallback = &vietnameseFallbackFont;
}


SPIClass tftSPI(HSPI);
Adafruit_ST7789 tft(&tftSPI, TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(T_CS);
static double CA[3] = {0, 0, 0}, CB[3] = {0, 0, 0};
static lv_disp_draw_buf_t dbuf; static lv_disp_drv_t ddrv; static lv_indev_drv_t idrv;
static void rawToScreen(double rx, double ry, int& x, int& y);
static lv_obj_t *vDk, *languageHint, *languageButtons[2];
static lv_obj_t* desktopPet;
static lv_obj_t* desktopPetStatus;
static lv_timer_t* desktopPetTimer;
static lv_obj_t *errorWindow, *errorText;
struct MovableWindowState { lv_obj_t* window; bool dragging; int offsetX; int offsetY; };
static MovableWindowState errorMove = {};
static void showErrorDialog(const char* message);
static bool previousBootCrashDetected = false;
static lv_color_t desktopPetPixels[DOG_W * DOG_H];
static lv_img_dsc_t desktopPetImage = {};
static lv_img_dsc_t desktopWallpaperImage = {};
static Preferences desktopPetPrefs;
static uint8_t desktopPetAnimation = DOG_IDLE;
static uint8_t desktopPetDirection = DOG_DIR_R;
static uint8_t desktopPetFrame = 0;
static uint8_t desktopPetBond = 0;
static uint8_t desktopPetHunger = 75;
static uint32_t desktopPetFrameAt = 0;
static uint32_t desktopPetNextBehaviorAt = 0;
static uint32_t desktopPetLastFeedAt = 0;
static bool desktopPetPrefsReady = false;
static bool desktopPetDragging = false;
static bool desktopPetDragged = false;
static bool desktopPetRoaming = false;
static int desktopPetTargetX = 258;
static int desktopPetTargetY = 124;
static int desktopPetGrabX = 0;
static int desktopPetGrabY = 0;
static void flush_cb(lv_disp_drv_t* d, const lv_area_t* a, lv_color_t* c) {
  uint16_t w = a->x2 - a->x1 + 1, h = a->y2 - a->y1 + 1;
  tft.startWrite(); tft.setAddrWindow(a->x1, a->y1, w, h);
  if (screenBrightness == 255) {
    for (uint16_t row = 0; row < h; row++)
      tft.writePixels((uint16_t*)&c[(size_t)row * w].full, w);
  } else {
    uint16_t dimmed[320];
    for (uint16_t row = 0; row < h; row++) {
      for (uint16_t col = 0; col < w; col++) {
        uint16_t pixel = c[(size_t)row * w + col].full;
        uint16_t red = ((pixel >> 11) & 0x1f) * screenBrightness / 255;
        uint16_t green = ((pixel >> 5) & 0x3f) * screenBrightness / 255;
        uint16_t blue = (pixel & 0x1f) * screenBrightness / 255;
        dimmed[col] = (red << 11) | (green << 5) | blue;
      }
      tft.writePixels(dimmed, w);
    }
  }
  tft.endWrite(); lv_disp_flush_ready(d);
}
static void touch_cb(lv_indev_drv_t*, lv_indev_data_t* d) {
  static int x = 0, y = 0;
  bool touched = false;
  if (ts.touched()) {
    TS_Point p = ts.getPoint();
    if (p.z >= TOUCH_Z_MIN) {
      rawToScreen(p.x, p.y, x, y);
      touched = true;
    }
  }
  if (pcControlHandleTouch(x, y, touched)) touched = false;
  d->state = touched ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
  d->point.x = x;
  d->point.y = y;
}
static void setBL(int brightness) {
  screenBrightness = constrain(brightness, 51, 255);
  if (lv_disp_t* display = lv_disp_get_default()) lv_obj_invalidate(lv_disp_get_scr_act(display));
}
static void persistScreenBrightness() {
  if (osPrefsReady && osPrefs.putUChar("brightness", (uint8_t)(screenBrightness * 100 / 255)) != 1) {
    Serial.println("Screen brightness could not be saved");
  }
}
static void saveScreenBrightness(lv_timer_t* timer) {
  brightnessSaveTimer = nullptr;
  if (timer) lv_timer_del(timer);
  persistScreenBrightness();
}
static void brightnessChanged(lv_event_t* event) {
  lv_obj_t* slider = lv_event_get_target(event);
  setBL(lv_slider_get_value(slider) * 255 / 100);
  if (brightnessSaveTimer) {
    lv_timer_reset(brightnessSaveTimer);
  } else {
    brightnessSaveTimer = lv_timer_create(saveScreenBrightness, 500, NULL);
    if (!brightnessSaveTimer) {
      Serial.println("Brightness save timer could not be created");
      persistScreenBrightness();
    }
  }
}
static void restartForLanguage(lv_timer_t* timer) {
  lv_timer_del(timer);
  ESP.restart();
}
static void languageChanged(lv_event_t* event) {
  bool english = (intptr_t)lv_event_get_user_data(event) != 0;
  if (english == uiEnglish) return;
  if (!osPrefsReady || osPrefs.putBool("english", english) != 1 ||
      osPrefs.getBool("english", !english) != english) {
    Serial.println("UI language could not be saved");
    if (languageHint) lv_label_set_text(languageHint, V("Không lưu được ngôn ngữ."));
    return;
  }
  uiEnglish = english;
  Serial.printf("UI language changed to %s; restarting to apply\n", english ? "English" : "Vietnamese");
  if (languageButtons[0] && languageButtons[1]) {
    lv_obj_t* selected = languageButtons[english ? 1 : 0];
    lv_obj_set_style_bg_color(selected, lv_color_hex(0x8db8e8), 0);
    lv_obj_set_style_bg_grad_color(selected, lv_color_hex(0x8db8e8), 0);
    lv_obj_t* other = languageButtons[english ? 0 : 1];
    lv_obj_set_style_bg_color(other, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_bg_grad_color(other, lv_color_hex(0xd6d0c5), 0);
  }
  if (languageHint) lv_label_set_text(languageHint, V("Đang khởi động lại..."));
  lv_timer_t* timer = lv_timer_create(restartForLanguage, 600, NULL);
  if (!timer) {
    Serial.println("Language restart timer could not be created");
    ESP.restart();
  }
}

struct __attribute__((packed)) DesktopPetState {
  uint8_t version;
  uint8_t personality;
  uint8_t mood;
  uint8_t bond;
  uint8_t energy;
  uint8_t routine;
  int32_t lastDay;
};

static void renderDesktopPet() {
  const DogAnim& animation = DOG_ANIMS[desktopPetAnimation];
  const uint16_t* const* frames = animation.frames[desktopPetDirection];
  const uint16_t* frame = (const uint16_t*)pgm_read_ptr(frames + desktopPetFrame);
  const lv_color_t transparent = LV_COLOR_CHROMA_KEY;
  for (size_t i = 0; i < DOG_W * DOG_H; ++i) {
    uint16_t pixel = pgm_read_word(frame + i);
    if (pixel == DOG_KEY) {
      desktopPetPixels[i] = transparent;
    } else {
      desktopPetPixels[i].full = pixel;
    }
  }
  lv_img_cache_invalidate_src(&desktopPetImage);
  lv_obj_invalidate(desktopPet);
}

static void setDesktopPetAnimation(uint8_t animation, uint8_t direction) {
  if (animation >= DOG_ANIM_COUNT || direction > DOG_DIR_R) return;
  desktopPetAnimation = animation;
  desktopPetDirection = direction;
  desktopPetFrame = 0;
  desktopPetFrameAt = millis();
  renderDesktopPet();
}

static void setDesktopPetAnimation(uint8_t animation) {
  setDesktopPetAnimation(animation, desktopPetDirection);
}

static void saveDesktopPet() {
  if (!desktopPetPrefsReady) return;
  DesktopPetState state = {1, 0, 0, desktopPetBond, 75, 0, -1};
  if (desktopPetPrefs.putBytes("state", &state, sizeof(state)) != sizeof(state) ||
      desktopPetPrefs.putUChar("hunger", desktopPetHunger) != sizeof(desktopPetHunger)) {
    Serial.println("Pet state could not be saved");
  }
}

static void loadDesktopPet() {
  if (!desktopPetPrefs.begin("bc-pet", false)) {
    Serial.println("Pet settings could not be opened");
    return;
  }
  desktopPetPrefsReady = true;
  desktopPetHunger = min((int)desktopPetPrefs.getUChar("hunger", 75), 100);
  DesktopPetState state = {};
  if (desktopPetPrefs.getBytesLength("state") == sizeof(state) &&
      desktopPetPrefs.getBytes("state", &state, sizeof(state)) == sizeof(state) &&
      state.version == 1 && state.bond <= 100) {
    desktopPetBond = state.bond;
  }
  desktopPetNextBehaviorAt = millis() + random(5000, 12000);
}

static void petClick(lv_event_t* event) {
  if (desktopPetDragged) return;
  const uint32_t now = millis();
  desktopPetRoaming = false;
  desktopPetNextBehaviorAt = now + random(5000, 10000);
  desktopPetTargetX = lv_obj_get_x(desktopPet);
  desktopPetTargetY = lv_obj_get_y(desktopPet);
  if (lv_event_get_code(event) == LV_EVENT_LONG_PRESSED) {
    desktopPetHunger = min(100, (int)desktopPetHunger + 30);
    desktopPetBond = min(100, (int)desktopPetBond + 2);
    desktopPetLastFeedAt = now;
    lv_label_set_text(desktopPetStatus, V("Đã cho ăn!"));
  } else {
    desktopPetBond = min(100, (int)desktopPetBond + 1);
    lv_label_set_text(desktopPetStatus, V("Doge vui!"));
  }
  saveDesktopPet();
  setDesktopPetAnimation(DOG_HAPPY);
}

static void petInput(lv_event_t* event) {
  lv_event_code_t code = lv_event_get_code(event);
  if ((code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) && desktopPetDragging) {
    desktopPetDragging = false;
    if (desktopPetDragged) {
      desktopPetTargetX = lv_obj_get_x(desktopPet);
      desktopPetTargetY = lv_obj_get_y(desktopPet);
      setDesktopPetAnimation(DOG_IDLE);
      desktopPetNextBehaviorAt = millis() + random(5000, 10000);
    }
    return;
  }
  if (code != LV_EVENT_PRESSED && code != LV_EVENT_PRESSING) return;
  lv_indev_t* indev = lv_indev_get_act();
  if (!indev) return;
  lv_point_t point;
  lv_indev_get_point(indev, &point);
  lv_area_t desktopArea;
  lv_obj_get_coords(vDk, &desktopArea);
  int x = lv_obj_get_x(desktopPet);
  int y = lv_obj_get_y(desktopPet);
  if (code == LV_EVENT_PRESSED) {
    desktopPetDragging = true;
    desktopPetDragged = false;
    desktopPetRoaming = false;
    desktopPetGrabX = point.x - desktopArea.x1 - x;
    desktopPetGrabY = point.y - desktopArea.y1 - y;
    desktopPetTargetX = x;
    desktopPetTargetY = y;
    return;
  }
  if (code == LV_EVENT_PRESSING && desktopPetDragging) {
    int targetX = constrain(point.x - desktopArea.x1 - desktopPetGrabX, 0, 320 - DOG_W);
    int targetY = constrain(point.y - desktopArea.y1 - desktopPetGrabY, 0, 212 - DOG_H);
    if (abs(targetX - x) > 3 || abs(targetY - y) > 3) desktopPetDragged = true;
    if (desktopPetDragged) {
      desktopPetTargetX = targetX;
      desktopPetTargetY = targetY;
      uint8_t direction = targetX < x ? DOG_DIR_L : DOG_DIR_R;
      if (desktopPetAnimation != DOG_RUN || desktopPetDirection != direction) {
        setDesktopPetAnimation(DOG_RUN, direction);
      }
    }
  }
}

static void positionDesktopPetStatus() {
  if (!desktopPetStatus || !desktopPet) return;
  int x = constrain(lv_obj_get_x(desktopPet) + (DOG_W - 80) / 2, 0, 320 - 80);
  int y = max(0, lv_obj_get_y(desktopPet) - 16);
  lv_obj_set_pos(desktopPetStatus, x, y);
}

static void tickDesktopPet(lv_timer_t*) {
  if (!desktopPet || lv_obj_has_flag(lv_obj_get_parent(desktopPet), LV_OBJ_FLAG_HIDDEN)) return;
  uint32_t now = millis();
  if (desktopPetDragging || desktopPetRoaming) {
    int x = lv_obj_get_x(desktopPet);
    int y = lv_obj_get_y(desktopPet);
    int dx = desktopPetTargetX - x;
    int dy = desktopPetTargetY - y;
    int stepLimit = desktopPetDragging ? 8 : 3;
    int stepX = constrain(dx, -stepLimit, stepLimit);
    int stepY = constrain(dy, -stepLimit, stepLimit);
    if (stepX || stepY) {
      lv_obj_set_pos(desktopPet, x + stepX, y + stepY);
      positionDesktopPetStatus();
    } else if (desktopPetRoaming) {
      desktopPetRoaming = false;
      setDesktopPetAnimation(DOG_IDLE);
      desktopPetNextBehaviorAt = now + random(5000, 12000);
    }
  }
  const DogAnim& animation = DOG_ANIMS[desktopPetAnimation];
  const uint32_t frameInterval = max(1, 1000 / (int)animation.fps);
  if (now - desktopPetFrameAt >= frameInterval) {
    desktopPetFrameAt = now;
    if (++desktopPetFrame >= animation.count) {
      if (desktopPetAnimation == DOG_HAPPY) {
        setDesktopPetAnimation(DOG_IDLE);
      } else {
        desktopPetFrame = 0;
        renderDesktopPet();
      }
    } else {
      renderDesktopPet();
    }
  }
  if (!desktopPetDragging && !desktopPetRoaming &&
      (desktopPetAnimation == DOG_IDLE || desktopPetAnimation == DOG_SLEEP) &&
      (int32_t)(now - desktopPetNextBehaviorAt) >= 0) {
    if (desktopPetAnimation == DOG_SLEEP) {
      desktopPetNextBehaviorAt = now + random(6000, 10000);
      setDesktopPetAnimation(DOG_IDLE);
    } else if (random(100) < 20) {
      desktopPetNextBehaviorAt = now + random(6000, 14000);
      setDesktopPetAnimation(DOG_SLEEP);
    } else {
      int targetX = random(0, 320 - DOG_W + 1);
      int targetY = random(0, 212 - DOG_H + 1);
      desktopPetTargetX = targetX;
      desktopPetTargetY = targetY;
      desktopPetRoaming = true;
      uint8_t direction = targetX < lv_obj_get_x(desktopPet) ? DOG_DIR_L : DOG_DIR_R;
      setDesktopPetAnimation(DOG_WALK, direction);
    }
  }
  if (now - desktopPetLastFeedAt > 60000 && desktopPetHunger > 0) {
    desktopPetHunger--;
    desktopPetLastFeedAt = now;
  }
}

static const uint32_t TOUCH_CAL_MAGIC = 0x5443414c;
static void tSort(int* a, int n) {
  for (int i = 1; i < n; i++) {
    int k = a[i], j = i - 1;
    while (j >= 0 && a[j] > k) { a[j + 1] = a[j]; j--; }
    a[j + 1] = k;
  }
}
static bool tSample(double& rx, double& ry) {
  int xs[20], ys[20], n = 0;
  uint32_t started = millis();
  while (n < 20 && millis() - started < 600) {
    if (ts.touched()) {
      TS_Point p = ts.getPoint();
      if (p.z >= TOUCH_Z_MIN) { xs[n] = p.x; ys[n] = p.y; n++; }
    }
    delay(6);
  }
  if (n < 12) return false;
  tSort(xs, n); tSort(ys, n);
  long sx = 0, sy = 0;
  for (int i = 4; i < n - 4; i++) { sx += xs[i]; sy += ys[i]; }
  rx = (double)sx / (n - 8);
  ry = (double)sy / (n - 8);
  return true;
}
static void tWaitPoint(double& rx, double& ry) {
  while (true) {
    while (!ts.touched()) delay(10);
    delay(120);
    if (tSample(rx, ry)) break;
  }
  while (ts.touched()) delay(10);
  delay(300);
}
static bool tSolve3(double m[3][4], double out[3]) {
  for (int i = 0; i < 3; i++) {
    int p = i;
    for (int r = i + 1; r < 3; r++)
      if (fabs(m[r][i]) > fabs(m[p][i])) p = r;
    if (fabs(m[p][i]) < 1e-9) return false;
    if (p != i)
      for (int c = 0; c < 4; c++) { double t = m[i][c]; m[i][c] = m[p][c]; m[p][c] = t; }
    for (int r = 0; r < 3; r++) {
      if (r == i) continue;
      double f = m[r][i] / m[i][i];
      for (int c = i; c < 4; c++) m[r][c] -= f * m[i][c];
    }
  }
  for (int i = 0; i < 3; i++) out[i] = m[i][3] / m[i][i];
  return true;
}
static bool tFit(const double* rx, const double* ry, const double* gx,
                 const double* gy, int n) {
  double xx = 0, xy = 0, x = 0, yy = 0, y = 0;
  double ax = 0, ay = 0, a = 0, bx = 0, by = 0, b = 0;
  for (int i = 0; i < n; i++) {
    xx += rx[i] * rx[i]; xy += rx[i] * ry[i]; x += rx[i];
    yy += ry[i] * ry[i]; y += ry[i];
    ax += rx[i] * gx[i]; ay += ry[i] * gx[i]; a += gx[i];
    bx += rx[i] * gy[i]; by += ry[i] * gy[i]; b += gy[i];
  }
  double mx[3][4] = {{xx, xy, x, ax}, {xy, yy, y, ay}, {x, y, (double)n, a}};
  double my[3][4] = {{xx, xy, x, bx}, {xy, yy, y, by}, {x, y, (double)n, b}};
  return tSolve3(mx, CA) && tSolve3(my, CB);
}
static bool loadTouchCalibration() {
  File f = LittleFS.open("/touch.bin", "r");
  if (!f) return false;
  uint32_t magic = 0;
  double a[3], b[3];
  bool ok = f.read((uint8_t*)&magic, sizeof(magic)) == sizeof(magic) &&
            f.read((uint8_t*)a, sizeof(a)) == sizeof(a) &&
            f.read((uint8_t*)b, sizeof(b)) == sizeof(b);
  f.close();
  if (!ok || magic != TOUCH_CAL_MAGIC) return false;
  for (int i = 0; i < 3; i++)
    if (!isfinite(a[i]) || !isfinite(b[i])) return false;
  memcpy(CA, a, sizeof(CA));
  memcpy(CB, b, sizeof(CB));
  return true;
}
static bool saveTouchCalibration() {
  File f = LittleFS.open("/touch.bin", "w");
  if (!f) return false;
  bool ok = f.write((const uint8_t*)&TOUCH_CAL_MAGIC, sizeof(TOUCH_CAL_MAGIC)) == sizeof(TOUCH_CAL_MAGIC) &&
            f.write((const uint8_t*)CA, sizeof(CA)) == sizeof(CA) &&
            f.write((const uint8_t*)CB, sizeof(CB)) == sizeof(CB);
  f.close();
  return ok;
}
static void calibrateTouch() {
  const int count = 5, margin = 30;
  int width = tft.width(), height = tft.height();
  double gx[count] = {margin, (double)(width - margin), margin,
                      (double)(width - margin), width / 2.0};
  double gy[count] = {margin, margin, (double)(height - margin),
                      (double)(height - margin), height / 2.0};
  double rx[count], ry[count];
  while (true) {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);
    tft.setCursor(20, height / 2 - 20);
    tft.print("Touch calibration");
    tft.setTextSize(1);
    tft.setCursor(20, height / 2 + 5);
    tft.print("Tap each cross");
    delay(1200);
    for (int i = 0; i < count; i++) {
      tft.fillScreen(ST77XX_BLACK);
      tft.drawFastHLine((int)gx[i] - 12, (int)gy[i], 25, ST77XX_RED);
      tft.drawFastVLine((int)gx[i], (int)gy[i] - 12, 25, ST77XX_RED);
      tft.drawCircle((int)gx[i], (int)gy[i], 6, ST77XX_RED);
      tft.setCursor(width / 2 - 15, height / 2 + 30);
      tft.printf("%d/%d", i + 1, count);
      tWaitPoint(rx[i], ry[i]);
    }
    if (!tFit(rx, ry, gx, gy, count)) continue;
    double maxError = 0;
    for (int i = 0; i < count; i++) {
      double x = CA[0] * rx[i] + CA[1] * ry[i] + CA[2];
      double y = CB[0] * rx[i] + CB[1] * ry[i] + CB[2];
      maxError = max(maxError, hypot(x - gx[i], y - gy[i]));
    }
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(maxError <= 10 ? ST77XX_GREEN : ST77XX_RED);
    tft.setCursor(20, height / 2 - 10);
    tft.printf("Max error: %.1f px", maxError);
    tft.setTextSize(1);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(20, height / 2 + 15);
    if (maxError <= 10) {
      tft.print("Calibration saved");
      delay(1200);
      if (!saveTouchCalibration()) Serial.println("Touch calibration could not be saved");
      return;
    }
    tft.print("Too inaccurate; retrying");
    delay(1500);
  }
}
static void rawToScreen(double rx, double ry, int& x, int& y) {
  x = constrain((int)lround(CA[0] * rx + CA[1] * ry + CA[2]), 0, 319);
  y = constrain((int)lround(CB[0] * rx + CB[1] * ry + CB[2]), 0, 239);
}


#define C(x) lv_color_hex(x)
static lv_obj_t *vLg, *vOff, *kb, *curWin = nullptr;
static bool kbResizeCurrentWindow = true;
static lv_obj_t* box(lv_obj_t* p, int x, int y, int w, int h, uint32_t c, int r = 0) {
  lv_obj_t* o = lv_obj_create(p); lv_obj_remove_style_all(o); lv_obj_set_pos(o, x, y); lv_obj_set_size(o, w, h);
  lv_obj_set_style_bg_color(o, C(c), 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_radius(o, r, 0);
  lv_obj_clear_flag(o, LV_OBJ_FLAG_SCROLLABLE); return o;
}
static lv_obj_t* lbl(lv_obj_t* p, const char* t, uint32_t c = 0, const lv_font_t* f = F12) {
  lv_obj_t* l = lv_label_create(p); lv_label_set_text(l, V(t));
  lv_obj_set_style_text_color(l, C(c), 0); lv_obj_set_style_text_font(l, f, 0); return l;
}
static void setT(lv_obj_t* l, const char* t) { lv_label_set_text(l, V(t)); }
static void grad(lv_obj_t* o, uint32_t a, uint32_t b, lv_style_selector_t s = 0) {
  lv_obj_set_style_bg_color(o, C(a), s); lv_obj_set_style_bg_grad_color(o, C(b), s); lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, s);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, s);
}
static lv_obj_t* flex(lv_obj_t* p, int w, int h, lv_flex_flow_t f, int gap = 0, int pad = 0) {
  lv_obj_t* o = lv_obj_create(p); lv_obj_remove_style_all(o); lv_obj_set_size(o, w, h); lv_obj_set_flex_flow(o, f);
  lv_obj_set_style_pad_all(o, pad, 0); lv_obj_set_style_pad_row(o, gap, 0); lv_obj_set_style_pad_column(o, gap, 0);
  lv_obj_clear_flag(o, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_flex_align(o, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER); return o;
}
static lv_obj_t* xbtn(lv_obj_t* p, const char* t, int w, int h, lv_event_cb_t cb, intptr_t ud = 0) {
  lv_obj_t* b = lv_btn_create(p); lv_obj_set_size(b, w, h); lv_obj_set_style_radius(b, 3, 0);
  lv_obj_set_style_border_width(b, 1, 0); lv_obj_set_style_border_color(b, C(0x003c74), 0);
  lv_obj_set_style_shadow_width(b, 0, 0); lv_obj_set_style_pad_all(b, 0, 0);
  grad(b, 0xffffff, 0xd6d0c5); grad(b, 0xd6d0c5, 0xd6d0c5, LV_STATE_PRESSED);
  lv_obj_center(lbl(b, t)); if (cb) lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, (void*)ud); return b;
}
static void showErrorDialog(const char* message) {
  if (!errorWindow) return;
  setT(errorText, message);
  lv_obj_clear_flag(errorWindow, LV_OBJ_FLAG_HIDDEN);
  lv_obj_move_foreground(errorWindow);
}
static void moveWindow(lv_event_t* event) {
  MovableWindowState* state = (MovableWindowState*)lv_event_get_user_data(event);
  if (!state || !state->window) return;
  lv_event_code_t code = lv_event_get_code(event);
  if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
    state->dragging = false;
    return;
  }
  lv_indev_t* indev = lv_indev_get_act();
  if (!indev) return;
  lv_point_t point;
  lv_indev_get_point(indev, &point);
  lv_area_t parentArea;
  lv_obj_get_coords(lv_obj_get_parent(state->window), &parentArea);
  if (code == LV_EVENT_PRESSED) {
    state->dragging = true;
    state->offsetX = point.x - parentArea.x1 - lv_obj_get_x(state->window);
    state->offsetY = point.y - parentArea.y1 - lv_obj_get_y(state->window);
  } else if (code == LV_EVENT_PRESSING && state->dragging) {
    int x = constrain(point.x - parentArea.x1 - state->offsetX, 0, 320 - lv_obj_get_width(state->window));
    int y = constrain(point.y - parentArea.y1 - state->offsetY, 0, 218 - lv_obj_get_height(state->window));
    lv_obj_set_pos(state->window, x, y);
  }
}
static void buildSystemAlerts() {
  lv_obj_t* titleBar;
  lv_obj_t* title;
  errorWindow = box(vDk, 31, 67, 258, 104, 0xece9d8, 3);
  lv_obj_set_style_border_width(errorWindow, 1, 0);
  lv_obj_set_style_border_color(errorWindow, C(0x003c74), 0);
  lv_obj_add_flag(errorWindow, LV_OBJ_FLAG_HIDDEN);
  titleBar = box(errorWindow, 0, 0, 256, 20, 0x0954e0);
  grad(titleBar, 0x3d95ff, 0x0954e0);
  title = lbl(titleBar, "Lỗi Windows", 0xffffff);
  lv_obj_set_pos(title, 5, 3);
  lv_obj_set_width(title, 215);
  lv_obj_add_flag(title, LV_OBJ_FLAG_EVENT_BUBBLE);
  lv_obj_add_flag(titleBar, LV_OBJ_FLAG_CLICKABLE);
  errorMove.window = errorWindow;
  lv_obj_add_event_cb(titleBar, moveWindow, LV_EVENT_PRESSED, &errorMove);
  lv_obj_add_event_cb(titleBar, moveWindow, LV_EVENT_PRESSING, &errorMove);
  lv_obj_add_event_cb(titleBar, moveWindow, LV_EVENT_RELEASED, &errorMove);
  lv_obj_add_event_cb(titleBar, moveWindow, LV_EVENT_PRESS_LOST, &errorMove);
  xbtn(titleBar, "×", 16, 16, [](lv_event_t*) { lv_obj_add_flag(errorWindow, LV_OBJ_FLAG_HIDDEN); });
  lv_obj_set_pos(lv_obj_get_child(titleBar, 1), 237, 2);
  lv_obj_t* warningIcon = box(errorWindow, 12, 34, 24, 24, 0xf0c040, LV_RADIUS_CIRCLE);
  lv_obj_center(lbl(warningIcon, "!", 0x000000));
  errorText = lbl(errorWindow, "", 0x202020);
  lv_obj_set_pos(errorText, 45, 31);
  lv_obj_set_size(errorText, 202, 42);
  lv_label_set_long_mode(errorText, LV_LABEL_LONG_WRAP);
  xbtn(errorWindow, "OK", 44, 18, [](lv_event_t*) { lv_obj_add_flag(errorWindow, LV_OBJ_FLAG_HIDDEN); });
  lv_obj_set_pos(lv_obj_get_child(errorWindow, 3), 202, 80);

}
static lv_obj_t* tbr(lv_obj_t* p) {
  lv_obj_t* r = flex(p, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_ROW, 3, 3);
  lv_obj_set_style_bg_color(r, C(0xece9d8), 0); lv_obj_set_style_bg_opa(r, LV_OPA_COVER, 0);
  lv_obj_set_style_border_side(r, LV_BORDER_SIDE_BOTTOM, 0); lv_obj_set_style_border_width(r, 1, 0);
  lv_obj_set_style_border_color(r, C(0xaca899), 0); return r;
}

enum { EXP, GEM, WEB, WORD, XLS, CODE, BC, CALC, PAINT, TER, PLANT, CITY, BLENDER, N };
static int cur = -1;


static void kbShow(bool s) {
  if (s) lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN); else { lv_keyboard_set_textarea(kb, NULL); lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN); }
  if (curWin && cur != BLENDER && kbResizeCurrentWindow)
    lv_obj_set_height(curWin, s ? 126 : 208);
  if (!s) kbResizeCurrentWindow = true;
}
static void ta_click(lv_event_t* e) { lv_keyboard_set_textarea(kb, lv_event_get_target(e)); kbShow(true); }
static void kb_ev(lv_event_t* e) {
  lv_event_code_t c = lv_event_get_code(e);
  if (c == LV_EVENT_READY || c == LV_EVENT_CANCEL) {
    lv_obj_t* t = lv_keyboard_get_textarea(kb); kbShow(false);
    if (c == LV_EVENT_READY && t) lv_event_send(t, LV_EVENT_READY, NULL);
  }
}
static lv_obj_t* tarea(lv_obj_t* p, int w, int h, bool one, const char* ph = "", lv_event_cb_t ready = nullptr) {
  lv_obj_t* t = lv_textarea_create(p); lv_obj_set_size(t, w, h); lv_textarea_set_one_line(t, one);
  lv_textarea_set_placeholder_text(t, V(ph)); lv_obj_set_style_text_font(t, F12, 0); lv_obj_set_style_pad_all(t, 2, 0);
  lv_obj_set_style_radius(t, 0, 0); lv_obj_set_style_border_color(t, C(0x7f9db9), 0);
  lv_obj_add_event_cb(t, ta_click, LV_EVENT_CLICKED, NULL); if (ready) lv_obj_add_event_cb(t, ready, LV_EVENT_READY, NULL); return t;
}


struct App { const char *id, *name; uint32_t c1, c2; const char* g; int pg; };
static const App AP[N] = {
  {"exp", "Máy tính của tôi", 0x8cc4ff, 0x1c6ae0, "PC", 0}, {"gem", "Gemini", 0x2f7cf6, 0xa7b8f5, "G", 0},
  {"web", "Google", 0x6fc0ff, 0x0a5fd6, "G", 0}, {"word", "Word", 0x4a8af0, 0x164aa8, "W", 0},
  {"xls", "Excel", 0x43c277, 0x16703a, "X", 0}, {"code", "Code", 0x4a6fb5, 0x2a4f95, "</>", 0},
  {"bc", "Block Craft", 0x6cc24a, 0x8a5a36, "B", 1}, {"calc", "Máy tính bỏ túi", 0xc9ccd1, 0x8a8e95, "=", 1},
  {"paint", "Paint", 0xf2dfb0, 0xd98a1c, "P", 1}, {"ter", "Terminal", 0x333333, 0x000000, ">_", -1},
  {"plant", "Độ ẩm cây", 0x75c879, 0x267d42, "%", 1},
  {"city", "Phố Rực Sáng", 0xff70ba, 0x42226e, "C", 1},
  {"blender", "Blender 3D", 0xf5792a, 0x1e1e1e, "3D", 1}};
struct PlantPacket { int32_t rawValue; int32_t moisturePercent; };
struct PlantReading { PlantPacket packet; uint8_t senderMac[6]; };
static QueueHandle_t plantQueue = nullptr;
static bool plantEspNowReady = false;
static bool plantHasReading = false;
static PlantReading plantReading = {};
static uint32_t plantLastReceivedAt = 0;
static lv_obj_t *plantMoistureLabel, *plantRawLabel, *plantSenderMacLabel;
static lv_obj_t *plantOwnMacLabel, *plantStatusLabel, *plantProgressBar;

static void plantEspNowReceive(const uint8_t* mac, const uint8_t* data, int length) {
  if (!mac || !data || length != (int)sizeof(PlantPacket) || !plantQueue) return;
  PlantReading reading = {};
  memcpy(&reading.packet, data, sizeof(reading.packet));
  if (reading.packet.moisturePercent < 0 || reading.packet.moisturePercent > 100 ||
      reading.packet.rawValue < 0 || reading.packet.rawValue > 4095) return;
  memcpy(reading.senderMac, mac, sizeof(reading.senderMac));
  xQueueOverwrite(plantQueue, &reading);
}

static void plantUiTick(lv_timer_t*) {
  PlantReading incoming;
  if (plantQueue && xQueueReceive(plantQueue, &incoming, 0) == pdTRUE) {
    plantReading = incoming;
    plantLastReceivedAt = millis();
    plantHasReading = true;
    if (plantMoistureLabel) {
      char value[8];
      snprintf(value, sizeof(value), "%d%%", (int)plantReading.packet.moisturePercent);
      setT(plantMoistureLabel, value);
    }
    if (plantProgressBar)
      lv_bar_set_value(plantProgressBar, plantReading.packet.moisturePercent, LV_ANIM_ON);
    if (plantRawLabel) {
      char raw[32];
      snprintf(raw, sizeof(raw), "%s: %ld", uiText("ADC cảm biến"),
               (long)plantReading.packet.rawValue);
      lv_label_set_text(plantRawLabel, raw);
    }
    if (plantSenderMacLabel) {
      char mac[24];
      snprintf(mac, sizeof(mac), "%02X:%02X:%02X:%02X:%02X:%02X",
               plantReading.senderMac[0], plantReading.senderMac[1],
               plantReading.senderMac[2], plantReading.senderMac[3],
               plantReading.senderMac[4], plantReading.senderMac[5]);
      setT(plantSenderMacLabel, mac);
    }
  }
  if (plantStatusLabel) {
    const char* status = !plantEspNowReady ? "ESP-NOW chưa sẵn sàng"
        : !plantHasReading ? "Chưa nhận dữ liệu"
        : millis() - plantLastReceivedAt > 10000 ? "Mất tín hiệu cảm biến"
        : "Đang nhận dữ liệu";
    setT(plantStatusLabel, status);
  }
}

static lv_obj_t* icon(lv_obj_t* p, int a, int s) {
  if (a == PLANT || a == CITY || a == BLENDER) {
    lv_obj_t* badge = lv_obj_create(p);
    lv_obj_remove_style_all(badge);
    lv_obj_set_size(badge, s, s);
    uint32_t background = a == PLANT ? 0x2d8b48 : a == CITY ? 0x9d307d : 0xf5792a;
    const char* symbol = a == PLANT ? "%" : a == CITY ? "C" : s <= 15 ? "B" : "3D";
    lv_obj_set_style_bg_color(badge, C(background), 0);
    lv_obj_set_style_bg_opa(badge, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(badge, a == BLENDER ? s / 2 : s / 4, 0);
    lv_obj_center(lbl(badge, symbol, 0xffffff));
    lv_obj_clear_flag(badge, LV_OBJ_FLAG_CLICKABLE);
    return badge;
  }
  lv_obj_t* img = lv_img_create(p);
  lv_img_set_src(img, icon_get(a, s));
  lv_obj_clear_flag(img, LV_OBJ_FLAG_CLICKABLE);
  return img;
}
struct Win { lv_obj_t *w, *t, *b; };
static Win W[N]; static std::vector<int> opened;
static String cf[N];
static lv_obj_t* blenderCanvas = nullptr;
static lv_obj_t* blenderStatus = nullptr;
static lv_obj_t* blenderTransformRows[4] = {};
static lv_color_t* blenderPixels = nullptr;
static Preferences blenderPrefs;
static BlenderScene blenderScene = {};
static bool blenderAutoRotate = true;
static uint8_t blenderSlot = 0;
static uint8_t blenderMode = 0;
static uint8_t blenderAxis = 0;
static int blenderSelectedVertex = -1;
static int blenderLastTouchX = 0;
static int blenderLastTouchY = 0;
static lv_obj_t* blenderModeButton = nullptr;
static lv_obj_t* blenderAxisButton = nullptr;
static lv_obj_t* blenderAutoButton = nullptr;
static lv_obj_t* blenderSlotButton = nullptr;
static lv_obj_t* blenderSplash = nullptr;
static lv_obj_t* blenderObjectRows[BLENDER_MAX_OBJECTS] = {};
static bool blenderSplashDismissed = false;
static lv_point_t blenderVertexScreen[BLENDER_MAX_VERTICES];
static bool blenderVertexVisible[BLENDER_MAX_VERTICES];
static lv_obj_t *sm, *fly, *wifiPanel, *tbs, *pnb;
static lv_obj_t* activeTaskLabel;
static bool bcFullscreen;
static void bcSetFullscreen(bool enabled);
static void taskbar();
static void closePops() {
  lv_obj_add_flag(sm, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(fly, LV_OBJ_FLAG_HIDDEN);
  if (wifiPanel) lv_obj_add_flag(wifiPanel, LV_OBJ_FLAG_HIDDEN);
  if (kb && !kbResizeCurrentWindow) {
    lv_keyboard_set_textarea(kb, NULL);
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    kbResizeCurrentWindow = true;
  }
}
static void show(int i) {
  kbShow(false);
  if (i == BLENDER) {
    lv_obj_set_pos(W[BLENDER].w, 0, 0);
    lv_obj_set_size(W[BLENDER].w, 320, 240);
  } else if (i == BC) {
    bcSetFullscreen(true);
  }
  for (int k = 0; k < N; k++) { if (k == i) lv_obj_clear_flag(W[k].w, LV_OBJ_FLAG_HIDDEN); else lv_obj_add_flag(W[k].w, LV_OBJ_FLAG_HIDDEN); }
  if (i == BLENDER || i == BC) lv_obj_move_foreground(W[i].w);
  cur = i; curWin = i >= 0 ? W[i].w : nullptr; taskbar();
}
static bool isOpen(int i) { for (int k : opened) if (k == i) return true; return false; }
static void openApp(int i) { if (!isOpen(i)) opened.push_back(i); closePops(); show(i); }
static void closeApp(int i) {
  kbShow(false);
  if (i == BC) {
    blockCraftStop();
    bcSetFullscreen(false);
  } else if (i == CITY) {
    cityGameTouchUp();
  }
  for (size_t k = 0; k < opened.size(); k++) if (opened[k] == i) { opened.erase(opened.begin() + k); break; }
  lv_obj_add_flag(W[i].w, LV_OBJ_FLAG_HIDDEN); if (cur == i) { cur = -1; curWin = nullptr; } taskbar();
}
void gameReturnToLauncher() { closeApp(BC); }
static void taskbar() {
  lv_obj_clean(tbs);
  int visibleTaskCount = 0;
  for (int i : opened) if (i != TER) visibleTaskCount++;
  int tabWidth = visibleTaskCount
      ? max(42, min(64, (lv_obj_get_width(tbs) - 3 * (visibleTaskCount - 1)) / visibleTaskCount))
      : 0;
  lv_obj_t* activeButton = nullptr;
  for (int i : opened) {
    if (i == TER) continue;
    lv_obj_t* b = lv_btn_create(tbs); lv_obj_set_size(b, tabWidth - 2, 18); lv_obj_set_style_radius(b, 3, 0); lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_pad_all(b, 1, 0); lv_obj_set_style_border_width(b, 1, 0); lv_obj_set_style_border_color(b, C(cur == i ? 0x0f2f7f : 0x1941a5), 0);
    lv_obj_set_flex_flow(b, LV_FLEX_FLOW_ROW); lv_obj_set_flex_align(b, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(b, 1, 0);
    if (cur == i) grad(b, 0x1e50b8, 0x2c66d8); else grad(b, 0x5b9cf7, 0x3173e4);
    icon(b, i, 12);
    lv_obj_t* l = lbl(b, AP[i].name, 0xffffff); lv_label_set_long_mode(l, LV_LABEL_LONG_DOT); lv_obj_set_width(l, max(14, tabWidth - 22));
    lv_obj_add_event_cb(b, [](lv_event_t* e) { int k = (int)(intptr_t)lv_event_get_user_data(e); if (cur == k) show(-1); else show(k); }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
    if (cur == i) activeButton = b;
  }
  if (activeButton) {
    lv_obj_update_layout(tbs);
    lv_obj_scroll_to_view(activeButton, LV_ANIM_OFF);
  }
  if (pnb) {
    if (isOpen(TER) && cur == TER) grad(pnb, 0x1e50b8, 0x2a63d4);
    else grad(pnb, 0x5b9cf7, 0x3173e4);
  }
}


static std::vector<String> fl;
static void scanF() {
  fl.clear(); File r = LittleFS.open("/");
  for (File f = r.openNextFile(); f; f = r.openNextFile()) { String n = f.name(); if (n.startsWith("/")) n.remove(0, 1); if (n.length() && n[0] != '.') fl.push_back(n); }
}
static String ext(const String& n) { int i = n.lastIndexOf('.'); String e = i < 0 ? "" : n.substring(i + 1); e.toLowerCase(); return e; }
static String rd(const String& n) { File f = LittleFS.open("/" + n); return f ? f.readString() : String(""); }
static void wr(const String& n, const String& s) { File f = LittleFS.open("/" + n, "w"); if (f) f.print(s); }
static bool removeFileWithAlert(const String& name) {
  String path = "/" + name;
  if (!LittleFS.exists(path) || !LittleFS.remove(path)) {
    showErrorDialog("Không xóa được tệp");
    return false;
  }
  return true;
}
static String uniq(const String& b, const String& x) { String n = b + "." + x; int i = 2; while (LittleFS.exists("/" + n)) n = b + " (" + String(i++) + ")." + x; return n; }
static int ftype(const String& n) { String e = ext(n); return e == "doc" ? WORD : e == "xls" ? XLS : e == "raw" ? PAINT : CODE; }
static void seed() {
  if (LittleFS.exists("/.init")) return;
  wr("Chào.doc", "Xin chào! Đây là tài liệu Word đầu tiên.");
  wr("Bảng điểm.xls", "A1=Toán\nB1=8\nA2=Văn\nB2=7\nA3=Tổng\nB3==SUM(B1:B2)\n");
  wr("main.py", "print(\"Xin chào, Shiba!\")\n"); wr(".init", "1");
}


static time_t baseT; static uint32_t baseMs; static lv_obj_t *lbTray, *lbBig, *lbDate;
static const char* WDN[] = {"Chủ nhật", "Thứ hai", "Thứ ba", "Thứ tư", "Thứ năm", "Thứ sáu", "Thứ bảy"};
static void nowTm(struct tm& t) { time_t n = baseT + (millis() - baseMs) / 1000; localtime_r(&n, &t); }
static void tickClock(lv_timer_t*) {
  struct tm t; nowTm(t);
  int hour = t.tm_hour % 12;
  if (!hour) hour = 12;
  char b[16]; snprintf(b, sizeof(b), "%d:%02d %s", hour, t.tm_min, t.tm_hour < 12 ? "AM" : "PM");
  char trayTime[8]; snprintf(trayTime, sizeof(trayTime), "%02d:%02d", t.tm_hour, t.tm_min);
  lv_label_set_text(lbTray, trayTime); lv_label_set_text(lbBig, b);
  String d = String(WDN[t.tm_wday]) + ", " + t.tm_mday + "/" + (t.tm_mon + 1) + "/" + (t.tm_year + 1900); setT(lbDate, d.c_str());
}


static lv_obj_t *gm, *gin, *gmChatPanel, *gmSettingsPanel, *gmStatus, *gmSettingsStatus;
static lv_obj_t *gmSsidInput, *gmWifiPassInput, *gmApiKeyInput;
static lv_obj_t *gmWifiList, *gmWifiScanStatus;
static Preferences gmPrefs;
static Preferences wifiPrefs;
static bool gmPrefsReady = false;
static bool wifiPrefsReady = false;
static String gmSsid, gmWifiPass, gmApiKey;
static String wifiSsid, wifiPassword;
struct OsWifiNetwork { String ssid; int rssi; bool secure; };
static std::vector<OsWifiNetwork> osWifiNetworks;
static lv_obj_t *osWifiQuickLabel, *osWifiStatusLabel, *osWifiNetworkList, *osWifiPasswordInput;
static bool osWifiScanning = false;
static bool osWifiConnecting = false;
static bool osWifiPersistOnConnect = false;
static uint32_t osWifiConnectDeadline = 0;
static String osWifiSelectedSsid, osWifiPendingSsid, osWifiPendingPassword;
static String gmUserHistory[3], gmModelHistory[3];
static uint8_t gmHistoryCount = 0;
static QueueHandle_t gmEvents;
static volatile bool gmBusy = false;
static QueueHandle_t googleEvents;
static volatile bool googleBusy = false;
static volatile bool googleQueueFailure = false;
static volatile bool gmWifiScanning = false;

static void gmShowSettings(bool settings);

static void gmStatusText(const char* text) {
  if (gmStatus) setT(gmStatus, text);
  if (gmSettingsStatus) setT(gmSettingsStatus, text);
}

static bool wifiStoreCredentials(const String& ssid, const String& password) {
  if (!wifiPrefsReady) {
    Serial.println("Wi-Fi credentials could not be saved: NVS is unavailable");
    return false;
  }
  if (!ssid.length() || ssid.length() > 32 || password.length() > 63 ||
      wifiPrefs.putString("ssid", ssid) == 0 ||
      wifiPrefs.putString("pass", password) == 0 ||
      wifiPrefs.getString("ssid", "") != ssid ||
      wifiPrefs.getString("pass", "") != password) {
    Serial.println("Wi-Fi credentials could not be saved or verified");
    return false;
  }
  wifiSsid = ssid;
  wifiPassword = password;
  gmSsid = ssid;
  gmWifiPass = password;
  return true;
}

static void wifiLoadCredentials() {
  if (wifiPrefsReady) {
    wifiSsid = wifiPrefs.getString("ssid", "");
    wifiPassword = wifiPrefs.getString("pass", "");
  }
  if (!wifiSsid.length() && gmSsid.length()) {
    wifiSsid = gmSsid;
    wifiPassword = gmWifiPass;
    if (wifiPrefsReady && !wifiStoreCredentials(wifiSsid, wifiPassword))
      Serial.println("Legacy Wi-Fi credentials could not be migrated");
  }
  if (wifiSsid.length()) {
    gmSsid = wifiSsid;
    gmWifiPass = wifiPassword;
  }
}

static void bub(const char* t, bool u) {
  lv_obj_t* r = flex(gm, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(r, u ? LV_FLEX_ALIGN_END : LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_t* l = lbl(r, t); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_obj_set_style_max_width(l, 230, 0);
  lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
  lv_obj_set_style_bg_color(l, C(u ? 0xd9e8fb : 0xf1efe2), 0); lv_obj_set_style_bg_opa(l, LV_OPA_COVER, 0); lv_obj_set_style_pad_all(l, 4, 0);
  lv_obj_update_layout(gm); lv_obj_scroll_to_y(gm, LV_COORD_MAX, LV_ANIM_ON);
}

static void gmRemember(const String& prompt, const String& answer) {
  if (gmHistoryCount == 3) {
    for (int i = 1; i < 3; i++) {
      gmUserHistory[i - 1] = gmUserHistory[i];
      gmModelHistory[i - 1] = gmModelHistory[i];
    }
    gmHistoryCount--;
  }
  gmUserHistory[gmHistoryCount] = prompt;
  gmModelHistory[gmHistoryCount] = answer;
  gmHistoryCount++;
}

static void gmQueueEvent(GeminiEvent* event) {
  if (!event || !gmEvents || xQueueSend(gmEvents, &event, pdMS_TO_TICKS(100)) != pdTRUE) {
    Serial.println("Gemini result could not be queued");
    delete event;
    gmBusy = false;
  }
}

static bool gmConnectNetwork(const GeminiJob* job, String& error) {
  if (!job->ssid.length()) {
    error = "Hãy nhập Wi-Fi trong Thiết lập.";
    return false;
  }
  if (WiFi.status() != WL_CONNECTED || WiFi.SSID() != job->ssid) {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(false, false);
    WiFi.begin(job->ssid.c_str(), job->wifiPass.c_str());
    for (int i = 0; i < 200 && WiFi.status() != WL_CONNECTED; i++)
      vTaskDelay(pdMS_TO_TICKS(100));
  }
  if (WiFi.status() != WL_CONNECTED) {
    error = "Không kết nối được Wi-Fi; kiểm tra tên/mật khẩu.";
    return false;
  }
  configTime(7 * 3600, 0, "pool.ntp.org", "time.google.com");
  struct tm currentTime = {};
  if (!getLocalTime(&currentTime, 12000) || currentTime.tm_year < 124) {
    error = "Chưa đồng bộ được giờ; Gemini cần giờ đúng để xác minh HTTPS.";
    return false;
  }
  return true;
}

static void geminiNetworkTask(void* parameter) {
  GeminiJob* job = (GeminiJob*)parameter;
  GeminiEvent* event = new (std::nothrow) GeminiEvent();
  if (!event) {
    Serial.println("Gemini result allocation failed");
    delete job;
    gmBusy = false;
    vTaskDelete(NULL);
    return;
  }

  String networkError;
  if (!gmConnectNetwork(job, networkError)) {
    event->type = GEMINI_ERROR;
    event->text = networkError;
    gmQueueEvent(event);
    delete job;
    vTaskDelete(NULL);
    return;
  }
  WiFiClientSecure secureClient;
  secureClient.setCACert(geminiRootCa);
  secureClient.setTimeout(15000);
  HTTPClient http;
  http.setTimeout(15000);
  const char* endpoint =
      "https://generativelanguage.googleapis.com/v1beta/models/gemini-3.8-flash:generateContent";
  JsonDocument request;
  JsonArray contents = request["contents"].to<JsonArray>();
  for (uint8_t i = 0; !job->connectOnly && i < job->historyCount; i++) {
    JsonObject user = contents.add<JsonObject>();
    user["role"] = "user";
    user["parts"][0]["text"] = job->userHistory[i];
    JsonObject model = contents.add<JsonObject>();
    model["role"] = "model";
    model["parts"][0]["text"] = job->modelHistory[i];
  }
  JsonObject user = contents.add<JsonObject>();
  user["role"] = "user";
  user["parts"][0]["text"] = job->connectOnly ? "Reply with OK." : job->prompt;
  request["generationConfig"]["maxOutputTokens"] = job->connectOnly ? 8 : 256;
  String payload;
  serializeJson(request, payload);

  int responseCode = 0;
  if (!http.begin(secureClient, endpoint)) {
    event->text = "Không khởi tạo được kết nối HTTPS.";
  } else {
    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-goog-api-key", job->apiKey.c_str());
    responseCode = http.POST(payload);
    if (responseCode < 200 || responseCode >= 300) {
      if (responseCode <= 0)
        event->text = "Lỗi HTTPS/mạng; kiểm tra Wi-Fi và giờ thiết bị.";
      else if (responseCode == 401 || responseCode == 403)
        event->text = "API key bị từ chối; kiểm tra key và quyền Gemini API.";
      else if (responseCode == 429)
        event->text = "Gemini đang giới hạn lượt gọi hoặc đã hết quota.";
      else if (responseCode >= 500)
        event->text = "Máy chủ Gemini đang lỗi; hãy thử lại sau.";
      else
        event->text = String("Gemini trả về lỗi HTTP ") + responseCode + ".";
    } else {
      String body = http.getString();
      if (body.length() > 16384) {
        event->text = "Phản hồi Gemini vượt quá giới hạn đọc.";
      } else {
        JsonDocument response;
        DeserializationError parseError = deserializeJson(response, body);
        if (parseError) {
          event->text = "Không đọc được phản hồi Gemini.";
        } else {
          JsonArray parts = response["candidates"][0]["content"]["parts"].as<JsonArray>();
          for (JsonObject part : parts) {
            if (part["thought"].as<bool>()) continue;
            const char* text = part["text"].as<const char*>();
            if (text) {
              if (event->text.length()) event->text += "\n";
              event->text += text;
            }
          }
          if (event->text.length()) {
            if (job->connectOnly) {
              event->type = GEMINI_CONNECTED;
              event->text = "Đã kết nối Gemini API.";
            } else {
              event->type = GEMINI_ANSWER;
              event->prompt = job->prompt;
            }
          } else {
            event->text = response["promptFeedback"]["blockReason"].is<const char*>()
                ? "Yêu cầu bị bộ lọc an toàn chặn." : "Gemini không trả về nội dung.";
          }
        }
      }
    }
    http.end();
  }
  if (event->type != GEMINI_ANSWER) event->type = GEMINI_ERROR;
  gmQueueEvent(event);
  delete job;
  vTaskDelete(NULL);
}

static bool gmStartJob(bool connectOnly) {
  if (gmBusy) {
    gmStatusText("Đang xử lý, vui lòng đợi.");
    return false;
  }
  if (googleBusy) {
    gmStatusText("Trình duyệt đang tìm kiếm; vui lòng đợi.");
    return false;
  }
  if (!gmEvents) {
    gmStatusText("Hàng đợi mạng chưa sẵn sàng.");
    return false;
  }
  String prompt;
  if (!connectOnly) {
    prompt = lv_textarea_get_text(gin);
    prompt.trim();
    if (!prompt.length()) {
      gmStatusText("Hãy nhập câu hỏi trước.");
      return false;
    }
    if (!gmApiKey.length()) {
      gmStatusText("Hãy nhập API key trong Thiết lập.");
      return false;
    }
  } else {
    if (!gmApiKey.length()) {
      gmStatusText("Hãy nhập API key trong Thiết lập.");
      return false;
    }
    prompt = "Reply with OK.";
  }
  GeminiJob* job = new (std::nothrow) GeminiJob();
  if (!job) {
    gmStatusText("Không đủ bộ nhớ để gửi yêu cầu.");
    return false;
  }
  job->connectOnly = connectOnly;
  job->ssid = gmSsid;
  job->wifiPass = gmWifiPass;
  job->apiKey = gmApiKey;
  job->prompt = prompt;
  job->historyCount = gmHistoryCount;
  for (uint8_t i = 0; i < gmHistoryCount; i++) {
    job->userHistory[i] = gmUserHistory[i];
    job->modelHistory[i] = gmModelHistory[i];
  }
  gmBusy = true;
  if (!connectOnly) {
    lv_textarea_set_text(gin, "");
    bub(prompt.c_str(), true);
    gmStatusText("Đang gửi câu hỏi tới Gemini...");
  } else {
    gmStatusText("Đang kiểm tra Wi-Fi và Gemini API...");
  }
  if (xTaskCreatePinnedToCore(geminiNetworkTask, "gemini-net", 12288, job, 1, NULL, 0) != pdPASS) {
    gmBusy = false;
    delete job;
    gmStatusText("Không tạo được tác vụ mạng.");
    return false;
  }
  return true;
}

static void gmSend(lv_event_t*) { gmStartJob(false); }

static void gmUiTick(lv_timer_t*) {
  if (gmWifiScanning) {
    int networkCount = WiFi.scanNetworks(false);
    if (networkCount == WIFI_SCAN_RUNNING) {

    } else if (networkCount == WIFI_SCAN_FAILED) {
      gmWifiScanning = false;
      if (gmWifiScanStatus) setT(gmWifiScanStatus, "Quét Wi-Fi thất bại.");
      WiFi.scanDelete();
    } else {
      gmWifiScanning = false;
      if (gmWifiList) {
        lv_obj_clean(gmWifiList);
        String addedSsids;
        for (int i = 0; i < networkCount; i++) {
          String ssid = WiFi.SSID(i);
          ssid.trim();
          if (!ssid.length() || addedSsids.indexOf("\n" + ssid + "\n") >= 0) continue;
          addedSsids += "\n" + ssid + "\n";

          lv_obj_t* networkButton = lv_btn_create(gmWifiList);
          lv_obj_set_width(networkButton, lv_pct(100));
          lv_obj_set_height(networkButton, 26);
          lv_obj_set_style_radius(networkButton, 2, 0);
          lv_obj_set_style_bg_color(networkButton, C(0xf7f7f7), 0);
          lv_obj_set_style_bg_grad_color(networkButton, C(0xe6e6e6), 0);
          lv_obj_set_style_bg_grad_dir(networkButton, LV_GRAD_DIR_VER, 0);
          lv_obj_set_style_border_width(networkButton, 1, 0);
          lv_obj_set_style_border_color(networkButton, C(0xaca899), 0);
          lv_obj_set_style_pad_all(networkButton, 2, 0);

          lv_obj_t* networkLabel = lbl(networkButton, ssid.c_str(), 0x000000);
          lv_obj_set_width(networkLabel, lv_pct(78));
          lv_obj_set_pos(networkLabel, 3, 5);
          lv_label_set_long_mode(networkLabel, LV_LABEL_LONG_DOT);

          int rssi = WiFi.RSSI(i);
          char signal[12];
          snprintf(signal, sizeof(signal), "%d dBm", rssi);
          lv_obj_t* signalLabel = lbl(networkButton, signal, rssi > -67 ? 0x008000 : 0x555555, F12);
          lv_obj_set_pos(signalLabel, lv_pct(80), 5);
          lv_obj_add_event_cb(networkButton, [](lv_event_t* event) {
            int networkIndex = (int)(intptr_t)lv_event_get_user_data(event);
            String ssid = WiFi.SSID(networkIndex);
            ssid.trim();
            if (ssid.length() && gmSsidInput && gmWifiPassInput) {
              lv_textarea_set_text(gmSsidInput, ssid.c_str());
              lv_textarea_set_text(gmWifiPassInput, "");
              lv_textarea_set_cursor_pos(gmWifiPassInput, 0);
              gmStatusText("Đã chọn mạng; nhập mật khẩu.");
              kbShow(true);
              lv_keyboard_set_textarea(kb, gmWifiPassInput);
            }
          }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
        }
      }
      if (gmWifiScanStatus) {
        setT(gmWifiScanStatus, networkCount > 0 ? "Danh sách mạng Wi-Fi." : "Không tìm thấy mạng Wi-Fi.");
      }
      WiFi.scanDelete();
    }
  }

  GeminiEvent* event = nullptr;
  while (gmEvents && xQueueReceive(gmEvents, &event, 0) == pdTRUE) {
    if (event->type == GEMINI_ANSWER) {
      gmRemember(event->prompt, event->text);
      bub(event->text.c_str(), false);
      gmStatusText("Đã nhận phản hồi.");
    } else {
      gmStatusText(event->text.c_str());
      showErrorDialog(event->text.c_str());
    }
    gmBusy = false;
    delete event;
  }
}

static void gmShowSettings(bool settings) {
  kbShow(false);
  if (settings) {
    lv_textarea_set_text(gmSsidInput, gmSsid.c_str());
    lv_textarea_set_text(gmWifiPassInput, gmWifiPass.c_str());
    lv_textarea_set_text(gmApiKeyInput, gmApiKey.c_str());
    lv_obj_clear_flag(gmSettingsPanel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(gmChatPanel, LV_OBJ_FLAG_HIDDEN);
    if (!gmWifiScanning) gmStartWifiScan(nullptr);
  } else {
    lv_obj_add_flag(gmSettingsPanel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(gmChatPanel, LV_OBJ_FLAG_HIDDEN);
  }
}

static void gmStartWifiScan(lv_event_t*) {
  if (gmWifiScanning || osWifiScanning || osWifiConnecting) return;
  WiFi.mode(WIFI_STA);
  WiFi.scanDelete();
  if (WiFi.scanNetworks(true, false, false, 300, 0) == WIFI_SCAN_FAILED) {
    if (gmWifiScanStatus) setT(gmWifiScanStatus, "Quét Wi-Fi thất bại.");
    return;
  }
  gmWifiScanning = true;
  if (gmWifiScanStatus) setT(gmWifiScanStatus, "Đang quét...");
  if (gmWifiList) lv_obj_clean(gmWifiList);
}

static bool gmStoreSettings() {
  String ssid = lv_textarea_get_text(gmSsidInput);
  String wifiPass = lv_textarea_get_text(gmWifiPassInput);
  String apiKey = lv_textarea_get_text(gmApiKeyInput);
  ssid.trim();
  if (!ssid.length()) ssid = gmSsid;
  if (!wifiPass.length() && ssid == gmSsid) wifiPass = gmWifiPass;
  if (!apiKey.length()) apiKey = gmApiKey;
  if (!gmPrefsReady) {
    gmStatusText("Không mở được vùng lưu Gemini (NVS).");
    return false;
  }
  if (ssid.length() > 32 || wifiPass.length() > 63 || apiKey.length() > 256) {
    gmStatusText("Wi-Fi/API key vượt quá độ dài cho phép.");
    return false;
  }
  if (gmPrefs.putString("ssid", ssid) == 0 && ssid.length()) {
    gmStatusText("Không lưu được tên Wi-Fi.");
    return false;
  }
  if (gmPrefs.putString("wpass", wifiPass) == 0 && wifiPass.length()) {
    gmStatusText("Không lưu được mật khẩu Wi-Fi.");
    return false;
  }
  if (gmPrefs.putString("apikey", apiKey) == 0 && apiKey.length()) {
    gmStatusText("Không lưu được API key.");
    return false;
  }
  String savedSsid = gmPrefs.getString("ssid", "");
  String savedWifiPass = gmPrefs.getString("wpass", "");
  String savedApiKey = gmPrefs.getString("apikey", "");
  if (savedSsid != ssid || savedWifiPass != wifiPass || savedApiKey != apiKey) {
    gmStatusText("Không xác minh được cấu hình Gemini đã lưu.");
    return false;
  }
  gmSsid = ssid;
  gmWifiPass = wifiPass;
  gmApiKey = savedApiKey;
  if (wifiPrefsReady && ssid.length() && !wifiStoreCredentials(ssid, wifiPass)) {
    gmStatusText("Không lưu được cấu hình Wi-Fi.");
    return false;
  }
  return true;
}

static void gmSaveSettings(lv_event_t*) {
  if (!gmStoreSettings()) return;
  gmShowSettings(false);
  gmStatusText("Đã lưu cấu hình trên thiết bị.");
}

static void gmSaveAndConnect(lv_event_t*) {
  if (!gmStoreSettings()) return;
  gmShowSettings(false);
  gmStartJob(true);
}

static void osWifiSetStatus(const String& text, bool error = false) {
  if (!osWifiStatusLabel) return;
  lv_label_set_text(osWifiStatusLabel, V(text.c_str()));
  lv_obj_set_style_text_color(osWifiStatusLabel, C(error ? 0x9b1c1c : 0x225522), 0);
}

static void osWifiRefreshQuickStatus() {
  if (!osWifiQuickLabel) return;
  static String previousText;
  String text;
  if (WiFi.status() == WL_CONNECTED)
    text = String("Wi-Fi: ") + WiFi.SSID();
  else if (osWifiConnecting)
    text = uiEnglish ? "Wi-Fi: Connecting..." : "Wi-Fi: Đang kết nối...";
  else
    text = "Wi-Fi: chưa kết nối";
  if (text == previousText) return;
  previousText = text;
  lv_label_set_text(osWifiQuickLabel, V(text.c_str()));
}

static String osWifiConnectedStatus(const String& ssid) {
  return String(uiEnglish ? "Connected to Wi-Fi: " : "Đã kết nối Wi-Fi: ") + ssid;
}

static void osWifiBeginConnection(const String& ssid, const String& password, bool persist) {
  if (!ssid.length()) {
    osWifiSetStatus("Chưa chọn mạng Wi-Fi.", true);
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  osWifiPendingSsid = ssid;
  osWifiPendingPassword = password;
  osWifiPersistOnConnect = persist;
  if (WiFi.status() == WL_CONNECTED && WiFi.SSID() == ssid) {
    osWifiConnecting = false;
    if (!persist || wifiStoreCredentials(ssid, password))
      osWifiSetStatus(osWifiConnectedStatus(ssid));
    else
      osWifiSetStatus("Đã kết nối nhưng không lưu được mật khẩu.", true);
    return;
  }
  WiFi.disconnect(false, false);
  WiFi.begin(ssid.c_str(), password.c_str());
  osWifiConnectDeadline = millis() + 20000;
  osWifiConnecting = true;
  osWifiSetStatus("Đang kết nối...");
}

static void osWifiStartScan(lv_event_t*) {
  if (osWifiScanning) return;
  if (gmBusy || googleBusy || gmWifiScanning || osWifiConnecting) {
    osWifiSetStatus("Đang có yêu cầu mạng; vui lòng đợi.", true);
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.scanDelete();
  if (WiFi.scanNetworks(true, false, false, 300, 0) == WIFI_SCAN_FAILED) {
    osWifiSetStatus("Quét Wi-Fi thất bại.", true);
    return;
  }
  osWifiScanning = true;
  osWifiSetStatus("Đang quét...");
  if (osWifiNetworkList) lv_obj_clean(osWifiNetworkList);
}

static void osWifiOpenPanel(lv_event_t*) {
  closePops();
  kbShow(false);
  lv_obj_clear_flag(wifiPanel, LV_OBJ_FLAG_HIDDEN);
  lv_obj_move_foreground(wifiPanel);
  osWifiStartScan(nullptr);
}

static void osWifiReturnToQuickSettings(lv_event_t*) {
  kbShow(false);
  lv_obj_add_flag(wifiPanel, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(fly, LV_OBJ_FLAG_HIDDEN);
  lv_obj_move_foreground(fly);
}

static void osWifiSelectNetwork(lv_event_t* event) {
  size_t index = (size_t)(intptr_t)lv_event_get_user_data(event);
  if (index >= osWifiNetworks.size()) return;
  const OsWifiNetwork& network = osWifiNetworks[index];
  osWifiSelectedSsid = network.ssid;
  lv_textarea_set_text(osWifiPasswordInput,
      network.ssid == wifiSsid ? wifiPassword.c_str() : "");
  osWifiSetStatus(String(uiEnglish ? "Selected network: " : "Đã chọn mạng: ") + network.ssid);
  if (network.secure) {
    kbShow(true);
    lv_keyboard_set_textarea(kb, osWifiPasswordInput);
  } else {
    kbShow(false);
    lv_textarea_set_text(osWifiPasswordInput, "");
    osWifiSetStatus("Mạng Wi-Fi không yêu cầu mật khẩu.");
  }
}

static void osWifiConnect(lv_event_t*) {
  if (gmBusy || googleBusy || gmWifiScanning || osWifiScanning) {
    osWifiSetStatus("Đang có yêu cầu mạng; vui lòng đợi.", true);
    return;
  }
  String password = lv_textarea_get_text(osWifiPasswordInput);
  if (!osWifiSelectedSsid.length()) {
    osWifiSetStatus("Chưa chọn mạng Wi-Fi.", true);
    return;
  }
  if (password.length() > 63) {
    osWifiSetStatus("Mật khẩu Wi-Fi quá dài.", true);
    return;
  }
  kbShow(false);
  osWifiBeginConnection(osWifiSelectedSsid, password, true);
}

static void osWifiDisconnect(lv_event_t*) {
  osWifiConnecting = false;
  osWifiPersistOnConnect = false;
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(false, false);
  osWifiSetStatus("Đã ngắt kết nối Wi-Fi.");
}

static void osWifiUiTick(lv_timer_t*) {
  if (osWifiScanning) {
    int networkCount = WiFi.scanComplete();
    if (networkCount != WIFI_SCAN_RUNNING) {
      osWifiScanning = false;
      if (networkCount == WIFI_SCAN_FAILED) {
        osWifiSetStatus("Quét Wi-Fi thất bại.", true);
      } else {
        Serial.printf("Wi-Fi scan complete: %d networks; free heap %u bytes\n",
                      networkCount, ESP.getFreeHeap());
        osWifiNetworks.clear();
        if (osWifiNetworkList) {
          lv_obj_clean(osWifiNetworkList);
          for (int i = 0; i < networkCount && osWifiNetworks.size() < 8; i++) {
            String ssid = WiFi.SSID(i);
            if (!ssid.length()) continue;
            bool duplicate = false;
            for (const OsWifiNetwork& existing : osWifiNetworks) {
              if (existing.ssid == ssid) { duplicate = true; break; }
            }
            if (duplicate) continue;
            OsWifiNetwork network = {
              ssid, WiFi.RSSI(i), WiFi.encryptionType(i) != WIFI_AUTH_OPEN
            };
            osWifiNetworks.push_back(network);
            char details[24];
            snprintf(details, sizeof(details), "%d dBm%s", network.rssi,
                     network.secure ? " *" : "");
            lv_obj_t* button = lv_btn_create(osWifiNetworkList);
            lv_obj_set_size(button, lv_pct(100), 22);
            lv_obj_set_style_radius(button, 2, 0);
            lv_obj_set_style_bg_color(button, C(0xf7f7f7), 0);
            lv_obj_set_style_border_width(button, 1, 0);
            lv_obj_set_style_border_color(button, C(0xaca899), 0);
            lv_obj_set_style_pad_all(button, 1, 0);
            lv_obj_t* name = lbl(button, ssid.c_str(), 0x202020);
            lv_obj_set_width(name, 126);
            lv_obj_set_pos(name, 3, 3);
            lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
            lv_obj_t* signal = lbl(button, details, 0x555555, F12);
            lv_obj_set_pos(signal, 132, 4);
            lv_obj_add_event_cb(button, osWifiSelectNetwork, LV_EVENT_CLICKED,
                                (void*)(intptr_t)(osWifiNetworks.size() - 1));
          }
        }
        if (osWifiNetworks.empty())
          osWifiSetStatus("Không tìm thấy mạng Wi-Fi.", true);
        else
          osWifiSetStatus(networkCount > 8 ? "Đã quét; hiển thị tối đa 8 mạng."
                                           : "Chọn mạng Wi-Fi (* cần mật khẩu).");
      }
      WiFi.scanDelete();
    }
  }

  if (osWifiConnecting) {
    if (WiFi.status() == WL_CONNECTED && WiFi.SSID() == osWifiPendingSsid) {
      osWifiConnecting = false;
      if (!osWifiPersistOnConnect ||
          wifiStoreCredentials(osWifiPendingSsid, osWifiPendingPassword))
        osWifiSetStatus(osWifiConnectedStatus(osWifiPendingSsid));
      else
        osWifiSetStatus("Đã kết nối nhưng không lưu được mật khẩu.", true);
    } else if ((int32_t)(millis() - osWifiConnectDeadline) >= 0) {
      bool manualConnection = osWifiPersistOnConnect;
      osWifiConnecting = false;
      osWifiPersistOnConnect = false;
      if (manualConnection) {
        WiFi.setAutoReconnect(false);
        WiFi.disconnect(false, false);
      }
      osWifiSetStatus("Không kết nối được Wi-Fi.", true);
    }
  }
  osWifiRefreshQuickStatus();
}

static void gmClearChat(lv_event_t*) {
  if (gmBusy) {
    gmStatusText("Đợi yêu cầu hiện tại hoàn tất rồi hãy xóa.");
    return;
  }
  lv_obj_clean(gm);
  gmHistoryCount = 0;
  gmStatusText("Đã xóa hội thoại trong RAM.");
}

static void b_plant(lv_obj_t* b) {
  lv_obj_t* panel = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 5, 8);
  lv_obj_set_flex_grow(panel, 1);
  lv_obj_set_style_bg_color(panel, C(0xffffff), 0);
  lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, 0);
  lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  plantMoistureLabel = lbl(panel, "--%", 0x267d42, F22);
  plantStatusLabel = lbl(panel, "Chưa nhận dữ liệu", 0x555555);
  plantProgressBar = lv_bar_create(panel);
  lv_obj_set_size(plantProgressBar, 240, 16);
  lv_bar_set_range(plantProgressBar, 0, 100);
  lv_bar_set_value(plantProgressBar, 0, LV_ANIM_OFF);
  lv_obj_set_style_bg_color(plantProgressBar, C(0xe4e8e4), LV_PART_MAIN);
  lv_obj_set_style_bg_color(plantProgressBar, C(0x55ad5e), LV_PART_INDICATOR);

  plantRawLabel = lbl(panel, "ADC cảm biến: --", 0x333333);
  lv_obj_set_width(plantRawLabel, lv_pct(100));
  lv_obj_t* sensorCaption = lbl(panel, "ESP32 đo:", 0x333333);
  lv_obj_set_width(sensorCaption, lv_pct(100));
  plantSenderMacLabel = lbl(panel, "Chưa có", 0x333333);
  lv_obj_set_width(plantSenderMacLabel, lv_pct(100));
  lv_obj_t* ownMacCaption = lbl(panel, "MAC ESP32-S3", 0x333333);
  lv_obj_set_width(ownMacCaption, lv_pct(100));
  String ownMac = WiFi.macAddress();
  plantOwnMacLabel = lbl(panel, ownMac.c_str(), 0x174ea6);
  lv_obj_set_width(plantOwnMacLabel, lv_pct(100));
}

static void b_gem(lv_obj_t* b) {
  lv_obj_t* panels = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 2, 2);
  lv_obj_set_flex_grow(panels, 1);
  gmChatPanel = flex(panels, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 2, 1);
  lv_obj_set_flex_grow(gmChatPanel, 1);
  lv_obj_t* toolbar = flex(gmChatPanel, lv_pct(100), 22, LV_FLEX_FLOW_ROW, 3, 0);
  lv_obj_t* title = lbl(toolbar, "Trò chuyện Gemini", 0x174ea6);
  lv_obj_set_flex_grow(title, 1);
  xbtn(toolbar, "Thiết lập", 55, 20, [](lv_event_t*) { gmShowSettings(true); });
  xbtn(toolbar, "Xóa", 30, 20, gmClearChat);
  gm = flex(gmChatPanel, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 4, 3);
  lv_obj_set_flex_grow(gm, 1);
  lv_obj_set_style_bg_color(gm, C(0xffffff), 0);
  lv_obj_set_style_bg_opa(gm, LV_OPA_COVER, 0);
  lv_obj_add_flag(gm, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(gm, LV_DIR_VER);
  lv_obj_set_flex_align(gm, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_t* inputRow = flex(gmChatPanel, lv_pct(100), 28, LV_FLEX_FLOW_ROW, 3, 0);
  gin = tarea(inputRow, 222, 26, true, "Hỏi Gemini…", gmSend);
  xbtn(inputRow, "Gửi", 48, 26, gmSend);
  const char* initialStatus = !gmPrefsReady
       ? "Không mở được vùng lưu Gemini (NVS)."
       : !gmApiKey.length()
      ? "Nhập API key trong Thiết lập để bắt đầu."
      : !gmSsid.length() ? "Nhập Wi-Fi trong Thiết lập để bắt đầu."
      : "Cấu hình đã lưu. Nhập câu hỏi để bắt đầu.";
  gmStatus = lbl(gmChatPanel, initialStatus, 0x444444);
  lv_obj_set_width(gmStatus, lv_pct(100));

  gmSettingsPanel = flex(panels, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 2, 3);
  lv_obj_set_flex_grow(gmSettingsPanel, 1);
  lv_obj_add_flag(gmSettingsPanel, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(gmSettingsPanel, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(gmSettingsPanel, LV_DIR_VER);
  lbl(gmSettingsPanel, "Wi-Fi (SSID)");
  gmSsidInput = tarea(gmSettingsPanel, lv_pct(100), 24, true, "Tên mạng Wi-Fi");
  lv_textarea_set_max_length(gmSsidInput, 32);
  lv_obj_t* wifiScanRow = flex(gmSettingsPanel, lv_pct(100), 24, LV_FLEX_FLOW_ROW, 4, 0);
  xbtn(wifiScanRow, "Quét Wi-Fi", 82, 22, gmStartWifiScan);
  gmWifiScanStatus = lbl(wifiScanRow, "", 0x555555);
  lv_obj_set_flex_grow(gmWifiScanStatus, 1);
  gmWifiList = flex(gmSettingsPanel, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_COLUMN, 2, 0);
  lv_obj_set_style_pad_all(gmWifiList, 0, 0);
  lv_obj_clear_flag(gmWifiList, LV_OBJ_FLAG_SCROLLABLE);
  lbl(gmSettingsPanel, "Mật khẩu Wi-Fi");
  gmWifiPassInput = tarea(gmSettingsPanel, lv_pct(100), 24, true, "Mật khẩu mạng");
  lv_textarea_set_max_length(gmWifiPassInput, 63);
  lv_textarea_set_password_mode(gmWifiPassInput, true);
  lbl(gmSettingsPanel, "Gemini API key");
  gmApiKeyInput = tarea(gmSettingsPanel, lv_pct(100), 24, true, "Nhập API key");
  lv_textarea_set_max_length(gmApiKeyInput, 256);
  lv_textarea_set_password_mode(gmApiKeyInput, true);
  lv_obj_t* settingsButtons = flex(gmSettingsPanel, lv_pct(100), 27, LV_FLEX_FLOW_ROW, 4, 0);
  xbtn(settingsButtons, "Lưu", 50, 24, gmSaveSettings);
  xbtn(settingsButtons, "Lưu & kết nối", 92, 24, gmSaveAndConnect);
  xbtn(settingsButtons, "Quay lại", 62, 24, [](lv_event_t*) { gmShowSettings(false); });
  lv_obj_t* note = lbl(gmSettingsPanel, "Khóa lưu trong NVS của thiết bị, không nằm trong firmware.", 0x555555);
  lv_obj_set_width(note, lv_pct(100));
  gmSettingsStatus = lbl(gmSettingsPanel, "", 0x8b1a1a);
  lv_obj_set_width(gmSettingsStatus, lv_pct(100));
  bub("Xin chào! Mình là Gemini. Hãy hỏi mình điều bạn muốn biết.", false);
}


struct GoogleSearchJob { String query; };
struct GoogleSearchEvent { bool ok; String message; String results; };
static lv_obj_t *bu, *bs, *bp, *googleStatus, *googleResults;
static void googleSearch(lv_event_t* = nullptr);
static void googleBack(lv_event_t*) {
  if (googleBusy) return;
  lv_obj_add_flag(bp, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(bs, LV_OBJ_FLAG_HIDDEN);
}
static void nav_go(lv_event_t*) { googleSearch(); }

static String googleUrlEncode(const String& value) {
  String encoded;
  encoded.reserve(value.length() * 3);
  static const char HEX_DIGITS[] = "0123456789ABCDEF";
  for (size_t i = 0; i < value.length(); i++) {
    uint8_t c = (uint8_t)value[i];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
      encoded += (char)c;
    } else if (c == ' ') {
      encoded += '+';
    } else {
      encoded += '%';
      encoded += HEX_DIGITS[c >> 4];
      encoded += HEX_DIGITS[c & 0x0f];
    }
  }
  return encoded;
}

static String googleHtmlText(const String& html, size_t start, size_t end) {
  String text;
  text.reserve(min((size_t)256, end - start));
  bool inTag = false;
  bool lastWasSpace = true;
  for (size_t i = start; i < end; i++) {
    char c = html[i];
    if (c == '<') {
      inTag = true;
      if (!lastWasSpace) { text += ' '; lastWasSpace = true; }
    } else if (c == '>') {
      inTag = false;
    } else if (!inTag) {
      if (c == '&') {
        size_t semicolon = html.indexOf(';', i + 1);
        if (semicolon != (size_t)-1 && semicolon < end && semicolon - i <= 8) {
          String entity = html.substring(i, semicolon + 1);
          if (entity == "&amp;") c = '&';
          else if (entity == "&quot;") c = '"';
          else if (entity == "&#39;" || entity == "&apos;") c = '\'';
          else if (entity == "&lt;") c = '<';
          else if (entity == "&gt;") c = '>';
          else if (entity == "&nbsp;") c = ' ';
          else c = 0;
          i = semicolon;
        }
      }
      if (c == 0) continue;
      if (c == '\r' || c == '\n' || c == '\t') c = ' ';
      if (c == ' ') {
        if (!lastWasSpace) text += ' ';
        lastWasSpace = true;
      } else {
        text += c;
        lastWasSpace = false;
      }
    }
  }
  text.trim();
  return text;
}

static String extractGoogleResults(const String& html) {
  String results;
  results.reserve(1800);
  size_t position = 0;
  uint8_t count = 0;
  while (count < 5) {
    int heading = html.indexOf("<h3", position);
    if (heading < 0) break;
    int openEnd = html.indexOf('>', heading);
    if (openEnd < 0) break;
    int close = html.indexOf("</h3>", openEnd);
    if (close < 0) break;
    int nextHeading = html.indexOf("<h3", close + 5);
    size_t blockEnd = nextHeading < 0 ? min(html.length(), (size_t)close + 1200) : (size_t)nextHeading;
    String title = googleHtmlText(html, openEnd + 1, close);
    String snippet = googleHtmlText(html, close + 5, blockEnd);
    position = close + 5;
    if (title.length() < 3) continue;
    if (snippet.length() > 200) snippet.remove(200);
    results += title;
    if (snippet.length()) {
      results += "\n";
      results += snippet;
    }
    results += "\n\n";
    count++;
  }
  results.trim();
  return results;
}

static void googleSearchTask(void* argument) {
  GoogleSearchJob* job = (GoogleSearchJob*)argument;
  GoogleSearchEvent* event = new (std::nothrow) GoogleSearchEvent();
  if (!event) {
    Serial.println("Google search result allocation failed");
    delete job;
    googleBusy = false;
    googleQueueFailure = true;
    vTaskDelete(NULL);
    return;
  }
  event->ok = false;
  if (WiFi.status() != WL_CONNECTED) {
    if (!gmSsid.length()) {
      event->message = "Mở Gemini > Thiết lập để lưu Wi-Fi trước.";
    } else {
      WiFi.mode(WIFI_STA);
      WiFi.begin(gmSsid.c_str(), gmWifiPass.c_str());
      uint32_t started = millis();
      while (WiFi.status() != WL_CONNECTED && millis() - started < 20000) delay(100);
      if (WiFi.status() != WL_CONNECTED) event->message = "Không kết nối được Wi-Fi.";
    }
  }
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure secureClient;
    secureClient.setCACert(geminiRootCa);
    secureClient.setTimeout(15000);
    HTTPClient http;
    http.setTimeout(15000);
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    String url = "https://www.google.com/search?gbv=1&num=5&q=" + googleUrlEncode(job->query);
    if (!http.begin(secureClient, url)) {
      event->message = "Không mở được kết nối an toàn tới Google.";
    } else {
      http.addHeader("User-Agent", "Mozilla/5.0 (Linux; Android 13) AppleWebKit/537.36 Chrome/120.0 Mobile Safari/537.36");
      http.addHeader("Accept-Language", "vi,en-US;q=0.8,en;q=0.6");
      int responseCode = http.GET();
      if (responseCode != HTTP_CODE_OK) {
        event->message = responseCode < 0
            ? String("Lỗi kết nối Google: ") + HTTPClient::errorToString(responseCode)
            : String("Google trả về lỗi HTTP ") + responseCode + ".";
      } else {
        String html;
        const size_t maxHtml = 24000;
        html.reserve(maxHtml);
        WiFiClient* stream = http.getStreamPtr();
        int contentLength = http.getSize();
        size_t received = 0;
        uint32_t started = millis();
        while ((http.connected() || stream->available()) && html.length() < maxHtml &&
               (contentLength < 0 || received < (size_t)contentLength) && millis() - started < 15000) {
          int available = stream->available();
          if (available > 0) {
            while (available-- > 0 && html.length() < maxHtml &&
                   (contentLength < 0 || received < (size_t)contentLength)) {
              int byte = stream->read();
              if (byte < 0) break;
              html += (char)byte;
              received++;
            }
          } else {
            delay(2);
          }
        }
        event->results = extractGoogleResults(html);
        if (event->results.length()) {
          event->ok = true;
          event->message = String("Kết quả Google cho: ") + job->query;
        } else {
          event->message = "Google không trả kết quả đọc được. Thử từ khóa khác.";
        }
      }
      http.end();
    }
  }
  delete job;
  if (!googleEvents || xQueueSend(googleEvents, &event, pdMS_TO_TICKS(100)) != pdTRUE) {
    Serial.println("Google search result could not be queued");
    delete event;
    googleBusy = false;
    googleQueueFailure = true;
  }
  vTaskDelete(NULL);
}

static void googleSearch(lv_event_t*) {
  String query = lv_textarea_get_text(bu);
  query.trim();
  if (!query.length()) {
    setT(googleStatus, "Nhập từ khóa để tìm kiếm.");
    return;
  }
  if (query.length() > 120) {
    setT(googleStatus, "Từ khóa tìm kiếm quá dài.");
    return;
  }
  if (googleBusy || gmBusy) {
    setT(googleStatus, "Đang có yêu cầu mạng; vui lòng đợi.");
    return;
  }
  if (!googleEvents) {
    setT(googleStatus, "Hàng đợi tìm kiếm chưa sẵn sàng.");
    return;
  }
  GoogleSearchJob* job = new (std::nothrow) GoogleSearchJob();
  if (!job) {
    setT(googleStatus, "Không đủ bộ nhớ để tìm kiếm.");
    return;
  }
  job->query = query;
  googleBusy = true;
  lv_obj_add_flag(bs, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(bp, LV_OBJ_FLAG_HIDDEN);
  setT(googleResults, "");
  setT(googleStatus, "Đang tìm trên Google...");
  if (xTaskCreatePinnedToCore(googleSearchTask, "google-search", 8192, job, 1, NULL, 0) != pdPASS) {
    googleBusy = false;
    delete job;
    setT(googleStatus, "Không thể tạo tác vụ tìm kiếm.");
  }
}

static void googleUiTick(lv_timer_t*) {
  if (googleQueueFailure) {
    googleQueueFailure = false;
    setT(googleStatus, "Không chuyển được kết quả tìm kiếm lên giao diện.");
  }
  GoogleSearchEvent* event = nullptr;
  while (googleEvents && xQueueReceive(googleEvents, &event, 0) == pdTRUE) {
    setT(googleStatus, event->message.c_str());
    if (event->ok) setT(googleResults, event->results.c_str());
    else showErrorDialog(event->message.c_str());
    googleBusy = false;
    delete event;
  }
}

static void b_web(lv_obj_t* b) {
  lv_obj_t* toolbar = tbr(b);
  xbtn(toolbar, LV_SYMBOL_LEFT, 22, 20, googleBack);
  lv_obj_t* heading = lbl(toolbar, "Google Search", 0x174ea6);
  lv_obj_set_flex_grow(heading, 1);
  lv_obj_t* page = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 4, 5);
  lv_obj_set_flex_grow(page, 1);
  lv_obj_set_style_bg_color(page, C(0xffffff), 0);
  lv_obj_set_style_bg_opa(page, LV_OPA_COVER, 0);
  bs = flex(page, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 8, 8);
  lv_obj_set_flex_grow(bs, 1);
  lv_obj_set_flex_align(bs, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_t* logo = lbl(bs, "Google", 0x4285f4, F22);
  lv_obj_set_style_text_align(logo, LV_TEXT_ALIGN_CENTER, 0);
  bu = tarea(bs, lv_pct(100), 28, true, "Tìm kiếm trên Google", nav_go);
  lv_obj_t* searchButton = xbtn(bs, "Tìm kiếm", 90, 22, nav_go);
  lv_obj_set_style_bg_color(searchButton, C(0xf1f3f4), 0);
  lv_obj_set_style_bg_grad_color(searchButton, C(0xf1f3f4), 0);
  bp = flex(page, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN, 4, 4);
  lv_obj_set_flex_grow(bp, 1);
  lv_obj_add_flag(bp, LV_OBJ_FLAG_HIDDEN);
  googleStatus = lbl(bp, "", 0x555555);
  lv_obj_set_width(googleStatus, lv_pct(100));
  googleResults = lbl(bp, "", 0x111111);
  lv_obj_set_width(googleResults, lv_pct(100));
  lv_label_set_long_mode(googleResults, LV_LABEL_LONG_WRAP);
  lv_obj_add_flag(bp, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(bp, LV_DIR_VER);
}


static lv_obj_t *wta, *cta;
enum { CODE_PYTHON, CODE_CPP };
static uint8_t codeLanguage = CODE_PYTHON;
static lv_obj_t *codeLanguageButton, *codeOutputLabel, *codeStatusLabel;
static std::map<String, String> codeVariables;
static void runCode(lv_event_t*);
static void saveApp(int a, lv_obj_t* btn);
static void sv_cb(lv_event_t* e) { saveApp((int)(intptr_t)lv_event_get_user_data(e), lv_event_get_target(e)); }
static lv_obj_t* editor(lv_obj_t* b, int a) {
  lv_obj_t* r = tbr(b); lv_obj_t* sp = lv_obj_create(r); lv_obj_remove_style_all(sp); lv_obj_set_size(sp, 1, 1); lv_obj_set_flex_grow(sp, 1);
  lbl(r, a == WORD ? "Soạn thảo văn bản" : "Soạn thảo mã"); lv_obj_move_to_index(sp, -1);
  if (a == CODE) {
    codeLanguageButton = xbtn(r, "PY", 38, 22, [](lv_event_t*) {
      codeLanguage = codeLanguage == CODE_PYTHON ? CODE_CPP : CODE_PYTHON;
      lv_label_set_text(lv_obj_get_child(codeLanguageButton, 0),
                        codeLanguage == CODE_PYTHON ? "PY" : "C/C++");
      if (codeStatusLabel)
        setT(codeStatusLabel, codeLanguage == CODE_PYTHON
            ? "Python subset" : "C/C++ subset");
    });
    xbtn(r, "RUN", 44, 22, runCode);
    xbtn(r, "DEMO", 42, 22, [](lv_event_t*) {
      if (!cta) return;
      if (codeLanguage == CODE_PYTHON)
        lv_textarea_set_text(cta,
            "total = 0\n"
            "for i in range(1, 6):\n"
            "    total += i\n"
            "if total > 10:\n"
            "    print(\"Sum =\", total)\n"
            "else:\n"
            "    print(\"Small\")\n");
      else
        lv_textarea_set_text(cta,
            "#include <iostream>\n"
            "int main() {\n"
            "  int total = 0;\n"
            "  for (int i = 1; i <= 5; i++) {\n"
            "    total += i;\n"
            "  }\n"
            "  if (total > 10) {\n"
            "    std::cout << \"Sum = \" << total << std::endl;\n"
            "  } else {\n"
            "    std::cout << \"Small\" << std::endl;\n"
            "  }\n"
            "  return 0;\n"
            "}\n");
      setT(codeStatusLabel, codeLanguage == CODE_PYTHON
          ? "Python subset example" : "C/C++ subset example");
      setT(codeOutputLabel, "");
    });
  }
  xbtn(r, "Lưu", 44, 22, sv_cb, a);
  lv_obj_t* t = tarea(b, lv_pct(100), 0, false);
  lv_obj_set_flex_grow(t, 1);
  lv_obj_set_style_border_width(t, 1, 0);
  if (a == CODE) {
    lv_obj_t* output = flex(b, lv_pct(100), 44, LV_FLEX_FLOW_COLUMN, 0, 2);
    lv_obj_set_style_bg_color(output, C(0x171717), 0);
    lv_obj_set_style_bg_opa(output, LV_OPA_COVER, 0);
    codeStatusLabel = lbl(output, "Python subset · RUN to execute", 0x9ca3af, F10);
    lv_obj_set_width(codeStatusLabel, lv_pct(100));
    codeOutputLabel = lbl(output, "", 0xd8dee9, F10);
    lv_obj_set_width(codeOutputLabel, lv_pct(100));
    lv_label_set_long_mode(codeOutputLabel, LV_LABEL_LONG_DOT);
  }
  return t;
}

class CodeExpressionParser {
 public:
  CodeExpressionParser(const String& source, const std::map<String, String>& vars)
      : source_(source), vars_(vars), pos_(0), valid_(true) {}

  bool evaluate(double& value) {
    value = expression();
    skipSpaces();
    return valid_ && pos_ == source_.length() && isfinite(value);
  }

 private:
  const String& source_;
  const std::map<String, String>& vars_;
  size_t pos_;
  bool valid_;

  void skipSpaces() {
    while (pos_ < source_.length() && isspace((unsigned char)source_[pos_])) ++pos_;
  }

  bool consume(const char* token) {
    skipSpaces();
    size_t length = strlen(token);
    if (source_.length() - pos_ < length ||
        strncmp(source_.c_str() + pos_, token, length) != 0) return false;
    pos_ += length;
    return true;
  }

  bool consumeWord(const char* word) {
    skipSpaces();
    size_t length = strlen(word);
    if (source_.length() - pos_ < length ||
        strncmp(source_.c_str() + pos_, word, length) != 0) return false;
    size_t end = pos_ + length;
    if (end < source_.length() &&
        (isalnum((unsigned char)source_[end]) || source_[end] == '_')) return false;
    pos_ = end;
    return true;
  }

  double expression() {
    double value = logicalAnd();
    for (;;) {
      if (consume("||") || consumeWord("or")) {
        double rhs = logicalAnd();
        value = value != 0 || rhs != 0;
      } else return value;
    }
  }

  double logicalAnd() {
    double value = comparison();
    for (;;) {
      if (consume("&&") || consumeWord("and")) {
        double rhs = comparison();
        value = value != 0 && rhs != 0;
      } else return value;
    }
  }

  double comparison() {
    double value = additive();
    for (;;) {
      if (consume("==")) value = value == additive();
      else if (consume("!=")) value = value != additive();
      else if (consume("<=")) value = value <= additive();
      else if (consume(">=")) value = value >= additive();
      else if (consume("<")) value = value < additive();
      else if (consume(">")) value = value > additive();
      else return value;
    }
  }

  double additive() {
    double value = term();
    for (;;) {
      skipSpaces();
      if (pos_ >= source_.length()) return value;
      char op = source_[pos_];
      if (op != '+' && op != '-') return value;
      ++pos_;
      double rhs = term();
      value = op == '+' ? value + rhs : value - rhs;
    }
  }

  double term() {
    double value = unary();
    for (;;) {
      skipSpaces();
      if (pos_ >= source_.length()) return value;
      char op = source_[pos_];
      if (op != '*' && op != '/' && op != '%') return value;
      ++pos_;
      double rhs = unary();
      if ((op == '/' || op == '%') && rhs == 0) {
        valid_ = false;
        return 0;
      }
      if (op == '*') value *= rhs;
      else if (op == '/') value /= rhs;
      else value = fmod(value, rhs);
    }
  }

  double unary() {
    skipSpaces();
    if (consume("!") || consumeWord("not")) return unary() == 0;
    if (pos_ < source_.length() && source_[pos_] == '+') {
      ++pos_;
      return unary();
    }
    if (pos_ < source_.length() && source_[pos_] == '-') {
      ++pos_;
      return -unary();
    }
    return primary();
  }

  double primary() {
    skipSpaces();
    if (pos_ >= source_.length()) {
      valid_ = false;
      return 0;
    }
    if (source_[pos_] == '(') {
      ++pos_;
      double value = expression();
      skipSpaces();
      if (pos_ >= source_.length() || source_[pos_] != ')') valid_ = false;
      else ++pos_;
      return value;
    }
    char ch = source_[pos_];
    if (isalpha((unsigned char)ch) || ch == '_') {
      size_t start = pos_++;
      while (pos_ < source_.length() &&
             (isalnum((unsigned char)source_[pos_]) || source_[pos_] == '_')) ++pos_;
      String name = source_.substring(start, pos_);
      if (name == "true" || name == "True") return 1;
      if (name == "false" || name == "False" || name == "None") return 0;
      auto found = vars_.find(name);
      if (found == vars_.end()) {
        valid_ = false;
        return 0;
      }
      char* end = nullptr;
      double value = strtod(found->second.c_str(), &end);
      if (!end || end == found->second.c_str() || *end) valid_ = false;
      return value;
    }
    const char* start = source_.c_str() + pos_;
    char* end = nullptr;
    double value = strtod(start, &end);
    if (end == start) {
      valid_ = false;
      return 0;
    }
    pos_ += (size_t)(end - start);
    return value;
  }
};

static String codeDecodeString(const String& token) {
  if (token.length() < 2) return token;
  char quote = token[0];
  if ((quote != '"' && quote != '\'') || token[token.length() - 1] != quote) return token;
  String decoded;
  for (size_t i = 1; i + 1 < token.length(); ++i) {
    char ch = token[i];
    if (ch == '\\' && i + 2 < token.length()) {
      char escaped = token[++i];
      if (escaped == 'n') decoded += '\n';
      else if (escaped == 't') decoded += '\t';
      else if (escaped == 'r') decoded += '\r';
      else decoded += escaped;
    } else decoded += ch;
  }
  return decoded;
}

static bool codeSplitArguments(const String& source, std::vector<String>& parts) {
  parts.clear();
  int start = 0, depth = 0;
  char quote = 0;
  bool escaped = false;
  for (int i = 0; i < (int)source.length(); ++i) {
    char ch = source[i];
    if (quote) {
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
    } else if (ch == '"' || ch == '\'') quote = ch;
    else if (ch == '(') ++depth;
    else if (ch == ')') --depth;
    else if (ch == ',' && depth == 0) {
      String part = source.substring(start, i);
      part.trim();
      parts.push_back(part);
      start = i + 1;
    }
  }
  if (quote || depth != 0) return false;
  String part = source.substring(start);
  part.trim();
  if (part.length() || source.length()) parts.push_back(part);
  return true;
}

static bool codeValue(const String& source, const std::map<String, String>& vars,
                      String& value) {
  String token = source;
  token.trim();
  if (token.length() >= 2 && (token[0] == '"' || token[0] == '\'') &&
      token[token.length() - 1] == token[0]) {
    value = codeDecodeString(token);
    return true;
  }
  auto found = vars.find(token);
  if (found != vars.end()) {
    value = found->second;
    return true;
  }
  CodeExpressionParser parser(token, vars);
  double number;
  if (!parser.evaluate(number)) return false;
  char formatted[32];
  snprintf(formatted, sizeof(formatted), "%.7g", number);
  value = formatted;
  return true;
}

static bool codeAppend(String& output, const String& text) {
  if (output.length() + text.length() > 420) return false;
  output += text;
  return true;
}

static bool codeExecutePrint(const String& statement, bool python, String& output) {
  String argsText;
  if (python) {
    int open = statement.indexOf('(');
    if (open < 0 || !statement.endsWith(")")) return false;
    argsText = statement.substring(open + 1, statement.length() - 1);
    std::vector<String> args;
    if (!codeSplitArguments(argsText, args)) return false;
    for (size_t i = 0; i < args.size(); ++i) {
      String value;
      if (!codeValue(args[i], codeVariables, value)) return false;
      if (i && !codeAppend(output, " ")) return false;
      if (!codeAppend(output, value)) return false;
    }
    return codeAppend(output, "\n");
  }

  int open = statement.indexOf('(');
  int close = statement.lastIndexOf(')');
  if (open < 0 || close <= open) return false;
  std::vector<String> args;
  if (!codeSplitArguments(statement.substring(open + 1, close), args) || args.empty())
    return false;
  String format = codeDecodeString(args[0]);
  size_t argument = 1;
  for (size_t i = 0; i < format.length(); ++i) {
    char ch = format[i];
    if (ch == '\\' && i + 1 < format.length()) {
      char escaped = format[++i];
      if (escaped == 'n') ch = '\n';
      else if (escaped == 't') ch = '\t';
      else ch = escaped;
      if (!codeAppend(output, String(ch))) return false;
    } else if (ch == '%' && i + 1 < format.length()) {
      if (format[i + 1] == '%') {
        ++i;
        if (!codeAppend(output, "%")) return false;
      } else {
        while (i + 1 < format.length() &&
               strchr("-+ #0.123456789", format[i + 1])) ++i;
        if (++i >= format.length() || argument >= args.size()) return false;
        char conversion = format[i];
        String value;
        if (conversion == 's') {
          value = args[argument++];
          value.trim();
          auto found = codeVariables.find(value);
          if (found != codeVariables.end()) value = found->second;
          else value = codeDecodeString(value);
        } else {
          if (!codeValue(args[argument++], codeVariables, value)) return false;
        }
        if (!codeAppend(output, value)) return false;
      }
    } else if (!codeAppend(output, String(ch))) return false;
  }
  return true;
}

static bool codeExecuteCout(String statement, String& output) {
  int start = statement.indexOf("cout");
  if (start < 0) return false;
  statement = statement.substring(start + 4);
  statement.replace(";", "");
  std::vector<String> terms;
  int termStart = 0;
  char quote = 0;
  bool escaped = false;
  for (int i = 0; i + 1 < (int)statement.length(); ++i) {
    char ch = statement[i];
    if (quote) {
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
      continue;
    }
    if (ch == '"' || ch == '\'') quote = ch;
    else if (ch == '<' && statement[i + 1] == '<') {
      String term = statement.substring(termStart, i);
      term.trim();
      if (term.length()) terms.push_back(term);
      termStart = i + 2;
      ++i;
    }
  }
  String last = statement.substring(termStart);
  last.trim();
  if (last.length()) terms.push_back(last);
  if (quote || terms.empty()) return false;
  bool newline = false;
  for (const String& term : terms) {
    if (term == "endl" || term == "std::endl") newline = true;
    else {
      String value;
      if (!codeValue(term, codeVariables, value) || !codeAppend(output, value))
        return false;
    }
  }
  return !newline || codeAppend(output, "\n");
}

static bool codeAssignment(String statement, bool python) {
  statement.trim();
  if (!python && statement.endsWith(";")) statement.remove(statement.length() - 1);
  bool prefixIncrement = statement.startsWith("++") || statement.startsWith("--");
  if (prefixIncrement || statement.endsWith("++") || statement.endsWith("--")) {
    if (python) return false;
    bool increment = prefixIncrement ? statement.startsWith("++") : statement.endsWith("++");
    String name = prefixIncrement
        ? statement.substring(2) : statement.substring(0, statement.length() - 2);
    name.trim();
    auto found = codeVariables.find(name);
    if (found == codeVariables.end()) return false;
    String value;
    if (!codeValue(found->second, codeVariables, value)) return false;
    CodeExpressionParser parser(value + (increment ? " + 1" : " - 1"), codeVariables);
    double number;
    if (!parser.evaluate(number)) return false;
    char formatted[32];
    snprintf(formatted, sizeof(formatted), "%.7g", number);
    codeVariables[name] = formatted;
    return true;
  }
  char compoundOperator = 0;
  int equals = -1;
  char quote = 0;
  bool escaped = false;
  for (int i = 0; i < (int)statement.length(); ++i) {
    char ch = statement[i];
    if (quote) {
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
    } else if (ch == '"' || ch == '\'') quote = ch;
    else if (ch == '=' && (i + 1 >= (int)statement.length() || statement[i + 1] != '=') &&
             (i == 0 || (statement[i - 1] != '=' && statement[i - 1] != '!' &&
                         statement[i - 1] != '<' && statement[i - 1] != '>'))) {
      if (i > 0 && strchr("+-*/%", statement[i - 1])) {
        compoundOperator = statement[i - 1];
      }
      equals = i;
      break;
    }
  }
  if (equals < 0) return false;
  String name = statement.substring(0, equals - (compoundOperator ? 1 : 0));
  name.trim();
  if (!python) {
    static const char* types[] = {"std::string ", "string ", "String ", "unsigned ",
                                  "long ", "double ", "float ", "int ", "char ", "auto "};
    bool removedType = false;
    for (const char* type : types) {
      if (name.startsWith(type)) {
        name.remove(0, strlen(type));
        name.trim();
        removedType = true;
        break;
      }
    }
    (void)removedType;
  }
  if (!name.length() || !(isalpha((unsigned char)name[0]) || name[0] == '_')) return false;
  for (size_t i = 1; i < name.length(); ++i)
    if (!(isalnum((unsigned char)name[i]) || name[i] == '_')) return false;
  String rhs = statement.substring(equals + 1);
  rhs.trim();
  if (compoundOperator) {
    auto found = codeVariables.find(name);
    if (found == codeVariables.end()) return false;
    String currentValue, rhsValue;
    if (!codeValue(found->second, codeVariables, currentValue) ||
        !codeValue(rhs, codeVariables, rhsValue)) return false;
    double currentNumber, rhsNumber;
    CodeExpressionParser currentParser(currentValue, codeVariables);
    CodeExpressionParser rhsParser(rhsValue, codeVariables);
    if (!currentParser.evaluate(currentNumber) || !rhsParser.evaluate(rhsNumber) ||
        ((compoundOperator == '/' || compoundOperator == '%') && rhsNumber == 0))
      return false;
    double result = compoundOperator == '+' ? currentNumber + rhsNumber
        : compoundOperator == '-' ? currentNumber - rhsNumber
        : compoundOperator == '*' ? currentNumber * rhsNumber
        : compoundOperator == '/' ? currentNumber / rhsNumber
        : fmod(currentNumber, rhsNumber);
    char formatted[32];
    snprintf(formatted, sizeof(formatted), "%.7g", result);
    codeVariables[name] = formatted;
    return true;
  }
  if (rhs.length() >= 2 && (rhs[0] == '"' || rhs[0] == '\'') &&
      rhs[rhs.length() - 1] == rhs[0]) {
    codeVariables[name] = codeDecodeString(rhs);
    return true;
  }
  String value;
  if (!codeValue(rhs, codeVariables, value)) return false;
  codeVariables[name] = value;
  return true;
}

static bool codeExecuteStatement(String statement, bool python, String& output) {
  statement.trim();
  if (!statement.length()) return true;
  if (python) {
    while (statement.startsWith("    ")) statement.remove(0, 4);
    if (!statement.length() || statement.startsWith("#")) return true;
    if (statement.startsWith("print")) return codeExecutePrint(statement, true, output);
    return codeAssignment(statement, true);
  }
  if (statement.startsWith("#") || statement.startsWith("//") ||
      statement.startsWith("/*") || statement == "}" || statement == "};" ||
      statement.startsWith("using namespace") || statement.startsWith("return ")) return true;
  if (statement.indexOf("main(") >= 0 || statement.indexOf("main (") >= 0) return true;
  if (statement.startsWith("std::cout") || statement.startsWith("cout"))
    return codeExecuteCout(statement, output);
  if (statement.startsWith("printf") || statement.startsWith("std::printf"))
    return codeExecutePrint(statement, false, output);
  return codeAssignment(statement, false);
}

static String codeStripComment(const String& line, bool python) {
  char quote = 0;
  bool escaped = false;
  for (int i = 0; i < (int)line.length(); ++i) {
    char ch = line[i];
    if (quote) {
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
      continue;
    }
    if (ch == '"' || ch == '\'') quote = ch;
    else if (python && ch == '#') return line.substring(0, i);
    else if (!python && ch == '/' && i + 1 < (int)line.length() &&
             line[i + 1] == '/') return line.substring(0, i);
  }
  return line;
}

struct CodeSourceLine {
  String text;
  int indent;
  int line;
};

enum { CODE_FLOW_NONE, CODE_FLOW_BREAK, CODE_FLOW_CONTINUE };

static bool codeAddLine(std::vector<CodeSourceLine>& lines, String text,
                        int indent, int sourceLine) {
  text.trim();
  if (!text.length()) return true;
  CodeSourceLine line = {text, indent, sourceLine};
  lines.push_back(line);
  return true;
}

static bool codePrepareLines(const String& source, bool python,
                             std::vector<CodeSourceLine>& lines) {
  lines.clear();
  if (python) {
    int start = 0;
    int sourceLine = 1;
    while (start <= (int)source.length()) {
      int end = source.indexOf('\n', start);
      if (end < 0) end = source.length();
      String text = codeStripComment(source.substring(start, end), true);
      int indent = 0;
      size_t contentStart = 0;
      while (contentStart < text.length() &&
             (text[contentStart] == ' ' || text[contentStart] == '\t')) {
        indent += text[contentStart] == '\t' ? 4 : 1;
        ++contentStart;
      }
      text.remove(0, contentStart);
      text.trim();
      if (text.length()) {
        CodeSourceLine line = {text, indent, sourceLine};
        lines.push_back(line);
      }
      ++sourceLine;
      if (end >= (int)source.length()) break;
      start = end + 1;
    }
    return true;
  }

  String sanitized;
  int start = 0;
  while (start <= (int)source.length()) {
    int end = source.indexOf('\n', start);
    if (end < 0) end = source.length();
    sanitized += codeStripComment(source.substring(start, end), false);
    sanitized += '\n';
    if (end >= (int)source.length()) break;
    start = end + 1;
  }

  std::vector<bool> mainBraces;
  String statement;
  int depth = 0;
  int parens = 0;
  int sourceLine = 1;
  int statementLine = 1;
  char quote = 0;
  bool escaped = false;
  bool blockComment = false;
  for (int i = 0; i < (int)sanitized.length(); ++i) {
    char ch = sanitized[i];
    char next = i + 1 < (int)sanitized.length() ? sanitized[i + 1] : 0;
    if (blockComment) {
      if (ch == '*' && next == '/') { blockComment = false; ++i; }
      else if (ch == '\n') ++sourceLine;
      continue;
    }
    if (!quote && ch == '/' && next == '*') {
      blockComment = true;
      ++i;
      continue;
    }
    if (quote) {
      statement += ch;
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
      if (ch == '\n') ++sourceLine;
      continue;
    }
    if (ch == '"' || ch == '\'') {
      quote = ch;
      statement += ch;
    } else if (ch == '(') {
      ++parens;
      statement += ch;
    } else if (ch == ')') {
      if (parens == 0) return false;
      --parens;
      statement += ch;
    } else if (parens == 0 && ch == '{') {
      statement.trim();
      bool mainFunction = statement.indexOf("main(") >= 0 ||
                          statement.indexOf("main (") >= 0;
      mainBraces.push_back(mainFunction);
      if (!mainFunction) {
        codeAddLine(lines, statement, depth, statementLine);
        ++depth;
      }
      statement = "";
      statementLine = sourceLine;
    } else if (parens == 0 && ch == '}') {
      codeAddLine(lines, statement, depth, statementLine);
      statement = "";
      if (mainBraces.empty()) return false;
      if (!mainBraces.back()) {
        if (depth == 0) return false;
        --depth;
      }
      mainBraces.pop_back();
      statementLine = sourceLine;
    } else if (parens == 0 && ch == ';') {
      codeAddLine(lines, statement, depth, statementLine);
      statement = "";
      statementLine = sourceLine;
    } else if (ch == '\n' && parens == 0) {
      codeAddLine(lines, statement, depth, statementLine);
      statement = "";
      ++sourceLine;
      statementLine = sourceLine;
    } else {
      statement += ch;
      if (ch == '\n') ++sourceLine;
    }
  }
  if (quote || parens || depth || !mainBraces.empty()) return false;
  return codeAddLine(lines, statement, depth, statementLine);
}

static bool codeStartsKeyword(const String& text, const char* keyword) {
  size_t length = strlen(keyword);
  if (text.length() < length || text.substring(0, length) != keyword) return false;
  return text.length() == length ||
      isspace((unsigned char)text[length]) || text[length] == '(';
}

static bool codeEvaluateExpression(const String& source, double& value) {
  CodeExpressionParser parser(source, codeVariables);
  return parser.evaluate(value);
}

static bool codeCondition(const String& header, const char* keyword,
                          bool python, bool& result) {
  if (python && !header.endsWith(":")) return false;
  String expression = header.substring(strlen(keyword));
  expression.trim();
  if (python && expression.endsWith(":"))
    expression.remove(expression.length() - 1);
  expression.trim();
  double value;
  if (!codeEvaluateExpression(expression, value)) return false;
  result = value != 0;
  return true;
}

static size_t codeBlockEnd(const std::vector<CodeSourceLine>& lines,
                           size_t headerIndex) {
  size_t end = headerIndex + 1;
  while (end < lines.size() && lines[end].indent > lines[headerIndex].indent) ++end;
  return end;
}

static bool codeStoreNumber(const String& name, double value) {
  if (!isfinite(value)) return false;
  char formatted[32];
  snprintf(formatted, sizeof(formatted), "%.7g", value);
  codeVariables[name] = formatted;
  return true;
}

static bool codeExecuteBlock(const std::vector<CodeSourceLine>& lines,
                             size_t& index, int indent, bool python,
                             String& output, int& statementsRun,
                             int depth, int& flow, int& errorLine);

static bool codeRunIfChain(const std::vector<CodeSourceLine>& lines,
                           size_t& index, bool python, String& output,
                           int& statementsRun, int depth, int& flow,
                           int& errorLine) {
  const int indent = lines[index].indent;
  bool branchTaken = false;
  bool firstBranch = true;
  while (index < lines.size() && lines[index].indent == indent) {
    String header = lines[index].text;
    bool isElse = header == "else" || header == "else:";
    bool isElseIf = !python && header.startsWith("else if");
    bool isElif = python && codeStartsKeyword(header, "elif");
    if (!firstBranch && !isElse && !isElseIf && !isElif) break;

    bool condition = true;
    if (!isElse) {
      String conditionHeader = header;
      const char* keyword = "if";
      if (isElseIf) conditionHeader = header.substring(5);
      else if (isElif) { conditionHeader = header; keyword = "elif"; }
      if (!codeCondition(conditionHeader, keyword, python, condition)) return false;
    }
    size_t bodyStart = index + 1;
    size_t bodyEnd = codeBlockEnd(lines, index);
    if (bodyStart == bodyEnd) return false;
    if (!branchTaken && condition) {
      size_t bodyIndex = bodyStart;
      int childFlow = CODE_FLOW_NONE;
      if (!codeExecuteBlock(lines, bodyIndex, lines[bodyStart].indent, python,
                            output, statementsRun, depth + 1, childFlow,
                            errorLine)) return false;
      flow = childFlow;
      if (flow != CODE_FLOW_NONE) {
        index = bodyEnd;
        return true;
      }
      branchTaken = true;
    }
    index = bodyEnd;
    firstBranch = false;
    if (index >= lines.size() || lines[index].indent != indent) break;
    const String& next = lines[index].text;
    if (next == "else" || next == "else:" ||
        (python && codeStartsKeyword(next, "elif")) ||
        (!python && next.startsWith("else if"))) continue;
    break;
  }
  return true;
}

static bool codeSplitForClauses(const String& header, std::vector<String>& clauses) {
  int open = header.indexOf('(');
  int close = header.lastIndexOf(')');
  if (open < 0 || close <= open) return false;
  String body = header.substring(open + 1, close);
  clauses.clear();
  int start = 0;
  int depth = 0;
  char quote = 0;
  bool escaped = false;
  for (int i = 0; i < (int)body.length(); ++i) {
    char ch = body[i];
    if (quote) {
      if (escaped) escaped = false;
      else if (ch == '\\') escaped = true;
      else if (ch == quote) quote = 0;
    } else if (ch == '"' || ch == '\'') quote = ch;
    else if (ch == '(') ++depth;
    else if (ch == ')') --depth;
    else if (ch == ';' && depth == 0) {
      String clause = body.substring(start, i);
      clause.trim();
      clauses.push_back(clause);
      start = i + 1;
    }
  }
  if (quote || depth != 0) return false;
  String clause = body.substring(start);
  clause.trim();
  clauses.push_back(clause);
  return clauses.size() == 3;
}

static bool codeParsePythonRange(const String& header, String& variable,
                                 long& start, long& stop, long& step) {
  int rangeAt = header.indexOf(" in range(");
  int open = rangeAt < 0 ? -1 : rangeAt + 10;
  int close = header.lastIndexOf(')');
  if (!codeStartsKeyword(header, "for") || rangeAt < 0 || open < 0 ||
      close < open || !header.endsWith(":")) return false;
  variable = header.substring(4, rangeAt);
  variable.trim();
  if (!variable.length() ||
      !(isalpha((unsigned char)variable[0]) || variable[0] == '_')) return false;
  for (size_t i = 1; i < variable.length(); ++i)
    if (!(isalnum((unsigned char)variable[i]) || variable[i] == '_')) return false;
  std::vector<String> args;
  if (!codeSplitArguments(header.substring(open, close), args) ||
      args.empty() || args.size() > 3) return false;
  double values[3] = {0, 0, 1};
  for (size_t i = 0; i < args.size(); ++i)
    if (!codeEvaluateExpression(args[i], values[i]) ||
        values[i] != floor(values[i]) ||
        values[i] < -2147483648.0 || values[i] > 2147483647.0) return false;
  if (args.size() == 1) {
    stop = (long)values[0];
  } else {
    start = (long)values[0];
    stop = (long)values[1];
  }
  if (args.size() == 1) start = 0;
  step = args.size() == 3 ? (long)values[2] : 1;
  return step != 0;
}

static bool codeExecuteBlock(const std::vector<CodeSourceLine>& lines,
                             size_t& index, int indent, bool python,
                             String& output, int& statementsRun,
                             int depth, int& flow, int& errorLine) {
  if (depth > 8) return false;
  while (index < lines.size()) {
    const CodeSourceLine& sourceLine = lines[index];
    if (sourceLine.indent < indent) return true;
    if (sourceLine.indent > indent) return false;
    errorLine = sourceLine.line;
    String statement = sourceLine.text;

    bool isIf = codeStartsKeyword(statement, "if");
    bool isElif = python && codeStartsKeyword(statement, "elif");
    bool isElse = statement == "else" || statement == "else:";
    bool isElseIf = !python && statement.startsWith("else if");
    if (isIf || isElif) {
      if (!codeRunIfChain(lines, index, python, output, statementsRun,
                          depth, flow, errorLine)) return false;
      if (flow != CODE_FLOW_NONE) return true;
      continue;
    }
    if (isElse || isElseIf) return true;

    bool isWhile = codeStartsKeyword(statement, "while");
    bool isRangeFor = python && codeStartsKeyword(statement, "for");
    bool isCppFor = !python && codeStartsKeyword(statement, "for");
    if (isWhile || isRangeFor || isCppFor) {
      size_t bodyStart = index + 1;
      size_t bodyEnd = codeBlockEnd(lines, index);
      if (bodyStart == bodyEnd) return false;
      String variable;
      long rangeStart = 0, rangeStop = 0, rangeStep = 1;
      std::vector<String> clauses;
      if (isRangeFor &&
          !codeParsePythonRange(statement, variable, rangeStart, rangeStop, rangeStep))
        return false;
      if (isCppFor &&
          (!codeSplitForClauses(statement, clauses) ||
           (!clauses[0].length() &&
            !clauses[1].length() && !clauses[2].length()))) return false;
      if (isCppFor && clauses[0].length() &&
          !codeExecuteStatement(clauses[0], false, output)) return false;
      int iterations = 0;
      for (;;) {
        bool run = true;
        if (isWhile) {
          if (!codeCondition(statement, "while", python, run)) return false;
        } else if (isRangeFor) {
          double currentValue = (double)rangeStart +
                                (double)iterations * (double)rangeStep;
          if (currentValue < -2147483648.0 || currentValue > 2147483647.0)
            return false;
          long current = (long)currentValue;
          run = rangeStep > 0 ? current < rangeStop : current > rangeStop;
          if (run && !codeStoreNumber(variable, current)) return false;
        } else if (clauses[1].length()) {
          double condition;
          if (!codeEvaluateExpression(clauses[1], condition)) return false;
          run = condition != 0;
        }
        if (!run) break;
        if (iterations++ >= 100) return false;
        size_t bodyIndex = bodyStart;
        int bodyFlow = CODE_FLOW_NONE;
        if (!codeExecuteBlock(lines, bodyIndex, lines[bodyStart].indent, python,
                              output, statementsRun, depth + 1, bodyFlow,
                              errorLine)) return false;
        if (bodyFlow == CODE_FLOW_BREAK) break;
        if (bodyFlow != CODE_FLOW_NONE && bodyFlow != CODE_FLOW_CONTINUE) return false;
        if (isCppFor && clauses[2].length() &&
            !codeExecuteStatement(clauses[2], false, output)) return false;
      }
      index = bodyEnd;
      continue;
    }

    if (statement == "break") {
      flow = CODE_FLOW_BREAK;
      ++index;
      return true;
    }
    if (statement == "continue") {
      flow = CODE_FLOW_CONTINUE;
      ++index;
      return true;
    }
    if (++statementsRun > 128 ||
        !codeExecuteStatement(statement, python, output)) return false;
    ++index;
    if (output.length() > 420) return false;
  }
  return true;
}

static void runCode(lv_event_t*) {
  if (!cta || !codeOutputLabel || !codeStatusLabel) return;
  String source = lv_textarea_get_text(cta);
  if (source.length() > 1200) {
    setT(codeStatusLabel, "Program too long (max 1200 chars)");
    setT(codeOutputLabel, "");
    return;
  }
  bool python = codeLanguage == CODE_PYTHON;
  codeVariables.clear();
  String output;
  int errorLine = 1;
  int statementsRun = 0;
  std::vector<CodeSourceLine> lines;
  bool failed = !codePrepareLines(source, python, lines);
  size_t index = 0;
  int flow = CODE_FLOW_NONE;
  if (!failed)
    failed = !codeExecuteBlock(lines, index, 0, python, output,
                               statementsRun, 0, flow, errorLine) ||
             flow != CODE_FLOW_NONE || index != lines.size();

  if (failed) {
    char error[56];
    snprintf(error, sizeof(error), "Unsupported syntax near line %d", errorLine);
    setT(codeStatusLabel, error);
  } else {
    setT(codeStatusLabel, python ? "Python subset finished" : "C/C++ subset finished");
  }
  if (output.length() > 420) output.remove(420);
  setT(codeOutputLabel, output.length() ? output.c_str() : (failed ? "No output" : "Done (no output)"));
}


static std::map<String, String> XD; static lv_obj_t *xt, *xc, *xf; static int xr = 1, xcc = 1;
static double cellv(const String& c, int d);
static void ws(Pz& p) { while (*p.s == ' ') p.s++; }
static double ex(Pz& p);
static double fa(Pz& p) {
  ws(p); if (*p.s == '(') { p.s++; double v = ex(p); ws(p); if (*p.s == ')') p.s++; return v; }
  if (*p.s == '-') { p.s++; return -fa(p); }
  if (isdigit(*p.s) || *p.s == '.') { char* e; double v = strtod(p.s, &e); p.s = e; return v; }
  if (isalpha(*p.s)) {
    String w; while (isalpha(*p.s)) w += (char)toupper(*p.s++);
    if (w == "SUM" && *p.s == '(') {
      p.s++; String a, b; while (*p.s && *p.s != ':' && *p.s != ')') a += *p.s++;
      if (*p.s == ':') p.s++; while (*p.s && *p.s != ')') b += *p.s++; if (*p.s == ')') p.s++;
      double s = 0; if (a.length() > 1 && b.length() > 1) for (char c = a[0]; c <= b[0]; c++) for (int r = a.substring(1).toInt(); r <= b.substring(1).toInt(); r++) s += cellv(String(c) + r, p.d + 1);
      return s;
    }
    String n; while (isdigit(*p.s)) n += *p.s++; return cellv(w + n, p.d + 1);
  }
  p.s++; return 0;
}
static double tm_(Pz& p) { double v = fa(p); for (;;) { ws(p); if (*p.s == '*') { p.s++; v *= fa(p); } else if (*p.s == '/') { p.s++; double d = fa(p); v = d ? v / d : NAN; } else return v; } }
static double ex(Pz& p) { double v = tm_(p); for (;;) { ws(p); if (*p.s == '+') { p.s++; v += tm_(p); } else if (*p.s == '-') { p.s++; v -= tm_(p); } else return v; } }
static double cellv(const String& c, int d) {
  if (d > 6) return NAN; auto it = XD.find(c); if (it == XD.end()) return 0;
  const String& v = it->second; if (v.length() && v[0] == '=') { Pz p{v.c_str() + 1, d}; return ex(p); } return v.toDouble();
}
static String disp(const String& c) {
  auto it = XD.find(c); if (it == XD.end()) return ""; if (!it->second.length() || it->second[0] != '=') return it->second;
  double r = cellv(c, 0); if (isnan(r)) return "#LỖI"; char b[24]; snprintf(b, 24, "%.6g", r); return b;
}
static String cn(int r, int c) { return String((char)('A' + c - 1)) + r; }
static void xrefresh() {
  for (int c = 1; c <= 6; c++) lv_table_set_cell_value(xt, 0, c, String((char)('A' + c - 1)).c_str());
  for (int r = 1; r <= 8; r++) { lv_table_set_cell_value(xt, r, 0, String(r).c_str()); for (int c = 1; c <= 6; c++) lv_table_set_cell_value(xt, r, c, V(disp(cn(r, c)).c_str())); }
}
static void b_xls(lv_obj_t* b) {
  lv_obj_t* r = tbr(b); xc = lbl(r, "A1"); lv_obj_set_width(xc, 24);
  xf = tarea(r, 200, 22, true, "", [](lv_event_t*) { String k = cn(xr, xcc), v = lv_textarea_get_text(xf); if (v == "") XD.erase(k); else XD[k] = v; xrefresh(); });
  xbtn(r, "Lưu", 44, 22, sv_cb, XLS);
  lv_obj_t* sc = lv_obj_create(b); lv_obj_remove_style_all(sc); lv_obj_set_size(sc, lv_pct(100), 0); lv_obj_set_flex_grow(sc, 1);
  lv_obj_set_style_bg_color(sc, C(0xffffff), 0); lv_obj_set_style_bg_opa(sc, LV_OPA_COVER, 0);
  xt = lv_table_create(sc); lv_table_set_row_cnt(xt, 9); lv_table_set_col_cnt(xt, 7); lv_table_set_col_width(xt, 0, 16);
  for (int c = 1; c <= 6; c++) lv_table_set_col_width(xt, c, 48);
  lv_obj_set_style_pad_all(xt, 1, LV_PART_ITEMS); lv_obj_set_style_text_font(xt, F12, LV_PART_ITEMS); lv_obj_set_style_border_color(xt, C(0xd0d7e5), LV_PART_ITEMS);
  lv_obj_set_style_bg_color(xt, C(0xffffff), LV_PART_ITEMS);
  lv_obj_add_event_cb(xt, [](lv_event_t*) {
    uint16_t r, c; lv_table_get_selected_cell(xt, &r, &c); if (r == 0 || c == 0 || r > 8 || c > 6) return;
    xr = r; xcc = c; String k = cn(r, c); lv_label_set_text(xc, k.c_str()); auto it = XD.find(k); lv_textarea_set_text(xf, it == XD.end() ? "" : it->second.c_str());
  }, LV_EVENT_VALUE_CHANGED, NULL);
  xrefresh();
}


static lv_obj_t *tcont, *tlab, *tin; static String tbuf;
static void tput(const String& s) { tbuf += s; setT(tlab, tbuf.c_str()); lv_obj_update_layout(tcont); lv_obj_scroll_to_y(tcont, LV_COORD_MAX, LV_ANIM_OFF); }
static const char* THEAD = "Microsoft Windows XP [Phiên bản 5.1.2600]\nGõ help để xem lệnh.\n\n";
static void trun(String c) {
  tput("C:\\Shiba>" + c + "\n"); c.trim(); if (!c.length()) { tput("\n"); return; }
  int sp = c.indexOf(' '); String a = sp < 0 ? c : c.substring(0, sp), n = sp < 0 ? "" : c.substring(sp + 1); n.trim(); String a0 = a; a.toLowerCase();
  scanF(); String fn; for (auto& f : fl) if (f.equalsIgnoreCase(n)) fn = f;
  String o;
  if (a == "help") o = "help dir type del date time echo ver cls exit";
  else if (a == "dir") { for (auto& f : fl) o += f + "\n"; if (!fl.size()) o = "(trống)"; }
  else if (a == "type") o = !fn.length() ? "Không tìm thấy tệp." : (ftype(fn) == PAINT ? "[hình ảnh]" : rd(fn));
  else if (a == "del") { if (!fn.length()) o = "Không tìm thấy tệp."; else if (removeFileWithAlert(fn)) o = "Đã xóa " + fn; else o = "Không xóa được tệp."; }
  else if (a == "date") { struct tm t; nowTm(t); char b[20]; snprintf(b, 20, "%02d/%02d/%d", t.tm_mday, t.tm_mon + 1, t.tm_year + 1900); o = b; }
  else if (a == "time") { struct tm t; nowTm(t); char b[20]; snprintf(b, 20, "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec); o = b; }
  else if (a == "echo") o = n;
  else if (a == "ver") o = "Microsoft Windows XP [Phiên bản 5.1.2600]";
  else if (a == "cls") { tbuf = ""; tput(""); return; }
  else if (a == "exit") { closeApp(TER); return; }
  else o = "'" + a0 + "' không phải là lệnh hợp lệ.";
  tput(o + "\n\n");
}
static void b_ter(lv_obj_t* b) {
  lv_obj_set_style_bg_color(b, C(0), 0); lv_obj_set_style_pad_all(b, 4, 0);
  tcont = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN); lv_obj_set_flex_grow(tcont, 1); lv_obj_add_flag(tcont, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_scroll_dir(tcont, LV_DIR_VER);
  lv_obj_set_flex_align(tcont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  tbuf = THEAD; tlab = lbl(tcont, THEAD, 0xc0c0c0); lv_obj_set_width(tlab, lv_pct(100));
  lv_obj_t* r = flex(b, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_ROW, 2); lbl(r, "C:\\Shiba>", 0xc0c0c0);
  tin = tarea(r, 200, 20, true, "", [](lv_event_t*) { String c = lv_textarea_get_text(tin); lv_textarea_set_text(tin, ""); trun(c); });
  lv_obj_set_style_bg_color(tin, C(0), 0); lv_obj_set_style_text_color(tin, C(0xc0c0c0), 0); lv_obj_set_style_border_width(tin, 0, 0); lv_obj_set_flex_grow(tin, 1);
}


static lv_obj_t* bcCanvas;
static lv_obj_t* bcStatus;
static lv_color_t* bcPixels;
static bool bcInitFailed;
static bool bcInitialized;
static lv_obj_t* cityCanvas;
static lv_obj_t* cityStatus;
static lv_color_t* cityPixels;
static bool cityInitFailed;
static bool cityInitialized;

static void bcSetFullscreen(bool enabled) {
  bcFullscreen = enabled;
  if (W[BC].w) {
    lv_obj_set_pos(W[BC].w, enabled ? 0 : 3, enabled ? 0 : 3);
    lv_obj_set_size(W[BC].w, enabled ? 320 : 314, enabled ? 240 : 208);
    lv_obj_set_style_radius(W[BC].w, enabled ? 0 : 8, 0);
    lv_obj_set_style_pad_all(W[BC].w, enabled ? 0 : 3, 0);
    if (enabled) {
      lv_obj_set_style_pad_left(W[BC].w, 0, 0);
      lv_obj_set_style_pad_right(W[BC].w, 0, 0);
      lv_obj_set_style_pad_bottom(W[BC].w, 0, 0);
    } else {
      lv_obj_set_style_pad_left(W[BC].w, 3, 0);
      lv_obj_set_style_pad_right(W[BC].w, 3, 0);
      lv_obj_set_style_pad_bottom(W[BC].w, 3, 0);
    }
  }
  if (!bcCanvas || !bcPixels) return;

  bool showStatus = !enabled || !bcInitialized || bcInitFailed;
  if (showStatus) lv_obj_clear_flag(bcStatus, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(bcStatus, LV_OBJ_FLAG_HIDDEN);
  uint16_t width = enabled ? 320 : 224;
  uint16_t height = enabled ? (showStatus ? 200 : 222) : 168;
  lv_canvas_set_buffer(bcCanvas, bcPixels, width, height, LV_IMG_CF_TRUE_COLOR);
  lv_obj_set_size(bcCanvas, width, height);
  lv_obj_invalidate(bcCanvas);
}

static void bcFrame(lv_timer_t*) {
  if (cur != BC || !bcCanvas || !bcPixels || lv_obj_has_flag(W[BC].w, LV_OBJ_FLAG_HIDDEN)) return;
  if (bcInitFailed) return;
  if (!blockCraftInit()) {
    bcInitFailed = true;
    setT(bcStatus, "Không đủ bộ nhớ để mở Block Craft");
    bcSetFullscreen(bcFullscreen);
    return;
  }
  if (!bcInitialized) {
    bcInitialized = true;
    setT(bcStatus, "Chạm để chọn · giữ để thao tác");
    bcSetFullscreen(bcFullscreen);
  }
  blockCraftTick(millis());
  blockCraftCopyFrame((uint16_t*)bcPixels, lv_obj_get_width(bcCanvas), lv_obj_get_height(bcCanvas));
  lv_obj_invalidate(bcCanvas);
}

static void bcTouch(lv_event_t* e) {
  lv_indev_t* indev = lv_indev_get_act();
  if (!indev || !bcCanvas) return;
  lv_point_t point;
  lv_indev_get_point(indev, &point);
  lv_area_t area;
  lv_obj_get_coords(bcCanvas, &area);
  int x = constrain((point.x - area.x1) * 320 / lv_obj_get_width(bcCanvas), 0, 319);
  int y = constrain((point.y - area.y1) * 240 / lv_obj_get_height(bcCanvas), 0, 239);
  lv_event_code_t code = lv_event_get_code(e);
  if (code == LV_EVENT_PRESSED) blockCraftTouchDown(x, y, millis());
  else if (code == LV_EVENT_PRESSING) blockCraftTouchMove(x, y, millis());
  else if (code == LV_EVENT_RELEASED) blockCraftTouchUp(x, y, millis());
}

static void b_bc(lv_obj_t* b) {
  lv_obj_set_style_pad_all(b, 0, 0);
  lv_obj_set_flex_flow(b, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  bcPixels = (lv_color_t*)heap_caps_malloc(320 * 222 * sizeof(lv_color_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!bcPixels) bcPixels = (lv_color_t*)malloc(320 * 222 * sizeof(lv_color_t));
  if (!bcPixels) {
    bcStatus = lbl(b, "Không đủ bộ nhớ để tạo màn hình game", 0xff0000);
    return;
  }
  memset(bcPixels, 0, 320 * 222 * sizeof(lv_color_t));
  bcCanvas = lv_canvas_create(b);
  lv_canvas_set_buffer(bcCanvas, bcPixels, 224, 168, LV_IMG_CF_TRUE_COLOR);
  lv_obj_set_size(bcCanvas, 224, 168);
  lv_obj_add_flag(bcCanvas, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(bcCanvas, bcTouch, LV_EVENT_ALL, NULL);
  bcStatus = lbl(b, "Đang chờ mở game...", 0x222222);
  if (!lv_timer_create(bcFrame, 50, NULL)) {
    setT(bcStatus, "Không tạo được bộ hẹn giờ game");
    bcInitFailed = true;
  }
}

static void cityFrame(lv_timer_t*) {
  if (cur != CITY || !cityCanvas || !cityPixels ||
      lv_obj_has_flag(W[CITY].w, LV_OBJ_FLAG_HIDDEN) || cityInitFailed) return;
  if (!cityInitialized) {
    if (!cityGameStart()) {
      setT(cityStatus, "Không đủ bộ nhớ để dựng cảnh 3D");
      cityInitFailed = true;
      return;
    }
    cityInitialized = true;
    setT(cityStatus, "L/R xoay · F/B tiến/lùi · CAR xe · ACT nhiệm vụ");
  }
  cityGameTick(millis());
  cityGameRender((uint16_t*)cityPixels, lv_obj_get_width(cityCanvas),
                 lv_obj_get_height(cityCanvas));
  lv_obj_invalidate(cityCanvas);
}

static void cityTouch(lv_event_t* event) {
  lv_indev_t* indev = lv_indev_get_act();
  if (!indev || !cityCanvas) return;
  lv_event_code_t code = lv_event_get_code(event);
  if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
    cityGameTouchUp();
    return;
  }
  lv_point_t point;
  lv_indev_get_point(indev, &point);
  lv_area_t area;
  lv_obj_get_coords(cityCanvas, &area);
  int x = constrain((point.x - area.x1) * 224 / lv_obj_get_width(cityCanvas), 0, 223);
  int y = constrain((point.y - area.y1) * 168 / lv_obj_get_height(cityCanvas), 0, 167);
  if (code == LV_EVENT_PRESSED) cityGameTouchDown(x, y, millis());
  else if (code == LV_EVENT_PRESSING) cityGameTouchMove(x, y, millis());
}

static void b_city(lv_obj_t* body) {
  lv_obj_set_style_pad_all(body, 3, 0);
  lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(body, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  cityPixels = (lv_color_t*)heap_caps_malloc(224 * 168 * sizeof(lv_color_t),
                                              MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!cityPixels) cityPixels = (lv_color_t*)malloc(224 * 168 * sizeof(lv_color_t));
  if (!cityPixels) {
    cityStatus = lbl(body, "Không đủ bộ nhớ để mở game", 0xff0000);
    cityInitFailed = true;
    return;
  }
  memset(cityPixels, 0, 224 * 168 * sizeof(lv_color_t));
  cityCanvas = lv_canvas_create(body);
  lv_canvas_set_buffer(cityCanvas, cityPixels, 224, 168, LV_IMG_CF_TRUE_COLOR);
  lv_obj_set_size(cityCanvas, 224, 168);
  lv_obj_add_flag(cityCanvas, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(cityCanvas, cityTouch, LV_EVENT_ALL, NULL);
  cityStatus = lbl(body, "Đang chờ mở game...", 0x222222);
  if (!lv_timer_create(cityFrame, 50, NULL)) {
    setT(cityStatus, "Không tạo được bộ hẹn giờ game");
    cityInitFailed = true;
  }
}

#define BLENDER_WIDTH 250
#define BLENDER_HEIGHT 124
#define BLENDER_MAX_TRIANGLES (BLENDER_MAX_OBJECTS * 80)
static const char* blenderShapeNames[] = {"Cube", "Sphere", "Cone"};
static const uint32_t blenderMaterials[] = {0xff7626, 0x51b9ff, 0xc98bff, 0x68d391};
static const char* blenderModeNames[] = {"CAM", "MOVE", "ROT", "SCALE", "VERT", "LIGHT"};
static const char* blenderAxisNames[] = {"X", "Y", "Z"};
enum { BLENDER_CAMERA, BLENDER_MOVE, BLENDER_ROTATE, BLENDER_SCALE, BLENDER_VERTEX, BLENDER_LIGHT };
struct BlenderTriangle {
  lv_point_t points[3];
  float depth;
  uint32_t color;
};
static BlenderTriangle blenderTriangles[BLENDER_MAX_TRIANGLES];
static uint16_t blenderTriangleCount;

static void blenderUpdateParameters() {
  if (!blenderScene.objectCount ||
      blenderScene.selectedObject >= blenderScene.objectCount) return;
  const BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
  for (uint8_t i = 0; i < 4; ++i) {
    lv_obj_t* row = blenderTransformRows[i];
    if (!row) continue;
    char text[18];
    if (i < 3) snprintf(text, sizeof(text), "%c %.1f", "XYZ"[i], object.position[i]);
    else snprintf(text, sizeof(text), "S %.1f", object.scale);
    lv_obj_t* label = lv_obj_get_child(row, 0);
    if (label) lv_label_set_text(label, text);
    bool active = i == 3 ? blenderMode == BLENDER_SCALE
                         : blenderMode == BLENDER_MOVE && blenderAxis == i;
    lv_obj_set_style_bg_color(row, C(active ? 0x5b482f : 0x303030), 0);
  }
}

static void blenderSetStatus(const char* message = nullptr) {
  if (blenderStatus) {
    if (message) setT(blenderStatus, message);
    else {
      char text[64];
      const BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
      if (blenderMode == BLENDER_VERTEX && blenderSelectedVertex >= 0)
        snprintf(text, sizeof(text), "%s  %s  OBJ %d/%d  V%d  AX %s",
                 blenderModeNames[blenderMode], blenderShapeNames[object.shape],
                 blenderScene.selectedObject + 1, blenderScene.objectCount,
                 blenderSelectedVertex, blenderAxisNames[blenderAxis]);
      else
        snprintf(text, sizeof(text), "%s  %s  OBJ %d/%d  AX %s  SLOT %d",
                 blenderModeNames[blenderMode], blenderShapeNames[object.shape],
                 blenderScene.selectedObject + 1, blenderScene.objectCount,
                 blenderAxisNames[blenderAxis], blenderSlot + 1);
      setT(blenderStatus, text);
    }
  }
  blenderUpdateParameters();
}

static BlenderVec3 blenderRotateView(const BlenderVec3& point) {
  float cy = cosf(blenderScene.cameraYaw), sy = sinf(blenderScene.cameraYaw);
  float cp = cosf(blenderScene.cameraPitch), sp = sinf(blenderScene.cameraPitch);
  float rx = point.x * cy - point.z * sy;
  float rz = point.x * sy + point.z * cy;
  float ry = point.y * cp - rz * sp;
  float depth = point.y * sp + rz * cp;
  return {rx, ry, depth};
}

static float blenderProject(const BlenderVec3& point, lv_point_t& projected) {
  BlenderVec3 rotated = blenderRotateView(point);
  float denominator = blenderScene.cameraDistance + rotated.z;
  float perspective = denominator > 0.15f
      ? blenderScene.cameraDistance / denominator : 0.0f;
  float screenX = BLENDER_WIDTH / 2 + rotated.x * 36.0f * perspective;
  float screenY = BLENDER_HEIGHT / 2 - rotated.y * 36.0f * perspective;
  if (!isfinite(screenX)) screenX = BLENDER_WIDTH / 2;
  if (!isfinite(screenY)) screenY = BLENDER_HEIGHT / 2;
  if (screenX < -2048.0f) screenX = -2048.0f;
  if (screenX > 2048.0f) screenX = 2048.0f;
  if (screenY < -2048.0f) screenY = -2048.0f;
  if (screenY > 2048.0f) screenY = 2048.0f;
  projected.x = (lv_coord_t)screenX;
  projected.y = (lv_coord_t)screenY;
  return rotated.z;
}

static void blenderDrawLine(const BlenderVec3& a, const BlenderVec3& b,
                            uint32_t color, uint8_t width = 1) {
  lv_point_t points[2];
  float depthA = blenderProject(a, points[0]);
  float depthB = blenderProject(b, points[1]);
  if (depthA <= -blenderScene.cameraDistance + 0.15f ||
      depthB <= -blenderScene.cameraDistance + 0.15f) return;
  lv_draw_line_dsc_t descriptor;
  lv_draw_line_dsc_init(&descriptor);
  descriptor.color = C(color);
  descriptor.width = width;
  descriptor.round_start = descriptor.round_end = 1;
  lv_canvas_draw_line(blenderCanvas, points, 2, &descriptor);
}

static uint32_t blenderShadeColor(uint32_t color, float shade) {
  if (shade < 0.22f) shade = 0.22f;
  if (shade > 1.0f) shade = 1.0f;
  uint32_t r = (uint32_t)(((color >> 16) & 0xff) * shade);
  uint32_t g = (uint32_t)(((color >> 8) & 0xff) * shade);
  uint32_t b = (uint32_t)((color & 0xff) * shade);
  return (r << 16) | (g << 8) | b;
}

static BlenderVec3 blenderTransformVertex(const BlenderObject& object,
                                          const BlenderVec3& vertex, uint8_t index) {
  float x = vertex.x, y = vertex.y, z = vertex.z;
  if (index < BLENDER_MAX_VERTICES) {
    x += object.vertexOffsets[index].x;
    y += object.vertexOffsets[index].y;
    z += object.vertexOffsets[index].z;
  }
  x *= object.scale;
  y *= object.scale;
  z *= object.scale;

  float cy = cosf(object.rotation[1]), sy = sinf(object.rotation[1]);
  float rx = x * cy + z * sy;
  float rz = -x * sy + z * cy;
  float cp = cosf(object.rotation[0]), sp = sinf(object.rotation[0]);
  float ry = y * cp - rz * sp;
  rz = y * sp + rz * cp;
  float cr = cosf(object.rotation[2]), sr = sinf(object.rotation[2]);
  x = rx * cr - ry * sr;
  y = rx * sr + ry * cr;
  return {x + object.position[0], y + object.position[1], rz + object.position[2]};
}

static BlenderVec3 blenderObjectVertex(const BlenderObject& object, int objectIndex,
                                       const BlenderVec3& vertex, uint8_t index) {
  BlenderVec3 world = blenderTransformVertex(object, vertex, index);
  if (objectIndex == blenderScene.selectedObject && index < BLENDER_MAX_VERTICES) {
    float depth = blenderProject(world, blenderVertexScreen[index]);
    blenderVertexVisible[index] = depth > -blenderScene.cameraDistance + 0.1f &&
        blenderVertexScreen[index].x >= 0 && blenderVertexScreen[index].x < BLENDER_WIDTH &&
        blenderVertexScreen[index].y >= 0 && blenderVertexScreen[index].y < BLENDER_HEIGHT;
  }
  return world;
}

static void blenderQueueTriangle(const BlenderVec3& a, const BlenderVec3& b,
                                 const BlenderVec3& c, uint32_t material,
                                 const BlenderObject& object) {
  if (blenderTriangleCount >= BLENDER_MAX_TRIANGLES) return;
  lv_point_t projectedA, projectedB, projectedC;
  float depthA = blenderProject(a, projectedA);
  float depthB = blenderProject(b, projectedB);
  float depthC = blenderProject(c, projectedC);
  if (depthA <= -blenderScene.cameraDistance + 0.15f ||
      depthB <= -blenderScene.cameraDistance + 0.15f ||
      depthC <= -blenderScene.cameraDistance + 0.15f) return;
  BlenderVec3 ab = {b.x - a.x, b.y - a.y, b.z - a.z};
  BlenderVec3 ac = {c.x - a.x, c.y - a.y, c.z - a.z};
  BlenderVec3 normal = {ab.y * ac.z - ab.z * ac.y,
                        ab.z * ac.x - ab.x * ac.z,
                        ab.x * ac.y - ab.y * ac.x};
  float normalLength = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
  if (normalLength < 0.0001f) return;
  normal.x /= normalLength;
  normal.y /= normalLength;
  normal.z /= normalLength;
  BlenderVec3 center = {(a.x + b.x + c.x) / 3.0f - object.position[0],
                        (a.y + b.y + c.y) / 3.0f - object.position[1],
                        (a.z + b.z + c.z) / 3.0f - object.position[2]};
  if (normal.x * center.x + normal.y * center.y + normal.z * center.z < 0.0f) {
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
  }
  normal = blenderRotateView(normal);
  BlenderVec3 lightDirection = {
    cosf(blenderScene.lightPitch) * cosf(blenderScene.lightYaw),
    sinf(blenderScene.lightPitch),
    cosf(blenderScene.lightPitch) * sinf(blenderScene.lightYaw)
  };
  lightDirection = blenderRotateView(lightDirection);
  float light = normal.x * lightDirection.x + normal.y * lightDirection.y +
                normal.z * lightDirection.z;
  if (light < 0.0f) light = 0.0f;
  float shade = 0.22f + blenderScene.lightIntensity * (0.18f + light * 0.6f);

  BlenderTriangle& triangle = blenderTriangles[blenderTriangleCount++];
  triangle.points[0] = projectedA;
  triangle.points[1] = projectedB;
  triangle.points[2] = projectedC;
  triangle.depth = (depthA + depthB + depthC) / 3.0f;
  triangle.color = blenderShadeColor(material, shade);
}

static void blenderDrawTriangles() {
  std::sort(blenderTriangles, blenderTriangles + blenderTriangleCount,
            [](const BlenderTriangle& a, const BlenderTriangle& b) {
              return a.depth > b.depth;
            });

  lv_draw_rect_dsc_t descriptor;
  lv_draw_rect_dsc_init(&descriptor);
  descriptor.bg_opa = LV_OPA_COVER;
  descriptor.border_width = 0;
  descriptor.border_opa = LV_OPA_TRANSP;
  for (uint16_t i = 0; i < blenderTriangleCount; ++i) {
    descriptor.bg_color = C(blenderTriangles[i].color);
    lv_canvas_draw_polygon(blenderCanvas, blenderTriangles[i].points, 3, &descriptor);
  }
}

static void blenderDrawObject(const BlenderObject& object, int objectIndex) {
  const uint32_t material = blenderMaterials[object.material];
  auto vertex = [&](const BlenderVec3& value, uint8_t index) {
    return blenderObjectVertex(object, objectIndex, value, index);
  };
  auto queue = [&](const BlenderVec3& a, const BlenderVec3& b, const BlenderVec3& c) {
    blenderQueueTriangle(a, b, c, material, object);
  };
  if (object.shape == 0) {
    static const BlenderVec3 vertices[] = {
      {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
      {-1,-1,1}, {1,-1,1}, {1,1,1}, {-1,1,1}
    };
    static const uint8_t faces[][4] = {
      {0,1,5,4}, {3,2,6,7}, {4,5,6,7},
      {0,3,2,1}, {1,2,6,5}, {0,4,7,3}
    };
    BlenderVec3 transformed[8];
    for (uint8_t i = 0; i < 8; ++i) transformed[i] = vertex(vertices[i], i);
    for (const auto& face : faces) {
      queue(transformed[face[0]], transformed[face[1]], transformed[face[2]]);
      queue(transformed[face[0]], transformed[face[2]], transformed[face[3]]);
    }
  } else if (object.shape == 1) {
    static const int latitudeRings = 5, longitudeSegments = 8;
    BlenderVec3 top = vertex({0, 1, 0}, 0);
    BlenderVec3 bottom = vertex({0, -1, 0}, 41);
    BlenderVec3 rings[latitudeRings][longitudeSegments];
    for (int ring = 0; ring < latitudeRings; ++ring) {
      float latitude = 1.04719755f - ring * 0.52359878f;
      for (int lon = 0; lon < longitudeSegments; ++lon) {
        float longitude = lon * (6.28318531f / longitudeSegments);
        BlenderVec3 base = {cosf(latitude) * cosf(longitude), sinf(latitude),
                            cosf(latitude) * sinf(longitude)};
        rings[ring][lon] = vertex(base, (uint8_t)(1 + ring * longitudeSegments + lon));
      }
    }
    for (int lon = 0; lon < longitudeSegments; ++lon) {
      int next = (lon + 1) % longitudeSegments;
      queue(top, rings[0][lon], rings[0][next]);
      queue(bottom, rings[latitudeRings - 1][next], rings[latitudeRings - 1][lon]);
    }
    for (int ring = 0; ring < latitudeRings - 1; ++ring) {
      for (int lon = 0; lon < longitudeSegments; ++lon) {
        int next = (lon + 1) % longitudeSegments;
        const BlenderVec3& a = rings[ring][lon];
        const BlenderVec3& b = rings[ring + 1][lon];
        const BlenderVec3& c = rings[ring + 1][next];
        const BlenderVec3& d = rings[ring][next];
        queue(a, b, c);
        queue(a, c, d);
      }
    }
  } else {
    static const int segments = 8;
    BlenderVec3 apex = vertex({0, 1, 0}, 8);
    BlenderVec3 center = vertex({0, -1, 0}, 9);
    BlenderVec3 ring[segments];
    for (int segment = 0; segment < segments; ++segment) {
      float angle = segment * (6.28318531f / segments);
      ring[segment] = vertex({cosf(angle), -1, sinf(angle)}, (uint8_t)segment);
    }
    for (int segment = 0; segment < segments; ++segment) {
      int next = (segment + 1) % segments;
      queue(apex, ring[segment], ring[next]);
      queue(center, ring[next], ring[segment]);
    }
  }
}

static void blenderRender() {
  if (!blenderCanvas || !blenderPixels) return;
  lv_canvas_fill_bg(blenderCanvas, C(0x202631), LV_OPA_COVER);
  memset(blenderVertexVisible, 0, sizeof(blenderVertexVisible));
  blenderTriangleCount = 0;
  for (int i = -4; i <= 4; i++) {
    float position = i * 0.5f;
    blenderDrawLine({position, -1.2f, -2}, {position, -1.2f, 2}, 0x46505f);
    blenderDrawLine({-2, -1.2f, position}, {2, -1.2f, position}, 0x46505f);
  }
  blenderDrawLine({-2, -1.2f, 0}, {2, -1.2f, 0}, 0x7299ff, 2);
  blenderDrawLine({0, -1.2f, -2}, {0, -1.2f, 2}, 0x6fd39a, 2);
  for (uint8_t i = 0; i < blenderScene.objectCount; ++i)
    blenderDrawObject(blenderScene.objects[i], i);
  blenderDrawTriangles();
  if (blenderMode == BLENDER_VERTEX && blenderSelectedVertex >= 0 &&
      blenderSelectedVertex < BLENDER_MAX_VERTICES &&
      blenderVertexVisible[blenderSelectedVertex]) {
    lv_draw_rect_dsc_t marker;
    lv_draw_rect_dsc_init(&marker);
    marker.bg_color = C(0xffdf46);
    marker.bg_opa = LV_OPA_COVER;
    marker.border_color = C(0xffffff);
    marker.border_width = 1;
    marker.border_opa = LV_OPA_COVER;
    lv_point_t point = blenderVertexScreen[blenderSelectedVertex];
    lv_canvas_draw_rect(blenderCanvas, point.x - 3, point.y - 3, 7, 7, &marker);
  }
  lv_obj_invalidate(blenderCanvas);
}

static bool blenderSceneValid(const BlenderScene& scene) {
  if (scene.magic != 0x424c4e44 || scene.version != 1 ||
      scene.objectCount == 0 || scene.objectCount > BLENDER_MAX_OBJECTS ||
      scene.selectedObject >= scene.objectCount || scene.autoRotate > 1 ||
      !isfinite(scene.cameraYaw) || !isfinite(scene.cameraPitch) ||
      scene.cameraPitch < -1.25f || scene.cameraPitch > 1.25f ||
      !isfinite(scene.cameraDistance) || scene.cameraDistance < 1.5f ||
      scene.cameraDistance > 8.0f || !isfinite(scene.lightYaw) ||
      !isfinite(scene.lightPitch) || scene.lightPitch < -1.5f ||
      scene.lightPitch > 1.5f || !isfinite(scene.lightIntensity) ||
      scene.lightIntensity < 0.2f || scene.lightIntensity > 1.8f) return false;
  for (uint8_t i = 0; i < scene.objectCount; ++i) {
    const BlenderObject& object = scene.objects[i];
    if (object.shape > 2 || object.material >=
        sizeof(blenderMaterials) / sizeof(blenderMaterials[0]) ||
        !isfinite(object.scale) || object.scale < 0.25f || object.scale > 3.0f)
      return false;
    for (int axis = 0; axis < 3; ++axis)
      if (!isfinite(object.position[axis]) || !isfinite(object.rotation[axis]) ||
          fabsf(object.position[axis]) > 50.0f) return false;
    for (int vertex = 0; vertex < BLENDER_MAX_VERTICES; ++vertex) {
      const BlenderVec3& offset = object.vertexOffsets[vertex];
      if (!isfinite(offset.x) || !isfinite(offset.y) || !isfinite(offset.z) ||
          fabsf(offset.x) > 4.0f || fabsf(offset.y) > 4.0f || fabsf(offset.z) > 4.0f)
        return false;
    }
  }
  return true;
}

static String blenderScenePath(uint8_t slot) {
  char path[24];
  snprintf(path, sizeof(path), "/blender%u.bin", slot + 1);
  return String(path);
}

static bool blenderReadScene(uint8_t slot, BlenderScene& loaded, bool reportError) {
  String path = blenderScenePath(slot);
  if (!LittleFS.exists(path)) return false;
  File file = LittleFS.open(path, "r");
  if (!file || file.size() != sizeof(loaded)) {
    if (file) file.close();
    if (reportError) {
      Serial.println("Blender scene file could not be opened or has an invalid size");
      blenderSetStatus("Scene file invalid");
    }
    return false;
  }
  size_t bytesRead = file.read((uint8_t*)&loaded, sizeof(loaded));
  file.close();
  if (bytesRead != sizeof(loaded) || !blenderSceneValid(loaded)) {
    if (reportError) {
      Serial.println("Blender scene data failed validation");
      blenderSetStatus("Scene data invalid");
    }
    return false;
  }
  return true;
}

static void blenderUpdateButtons() {
  if (blenderModeButton)
    lv_label_set_text(lv_obj_get_child(blenderModeButton, 0), blenderModeNames[blenderMode]);
  if (blenderAxisButton) {
    char text[8];
    snprintf(text, sizeof(text), "AX %s", blenderAxisNames[blenderAxis]);
    lv_label_set_text(lv_obj_get_child(blenderAxisButton, 0), text);
  }
  if (blenderAutoButton)
    lv_label_set_text(lv_obj_get_child(blenderAutoButton, 0),
                      blenderAutoRotate ? "PAUSE" : "AUTO");
  if (blenderSlotButton) {
    char text[5];
    snprintf(text, sizeof(text), "S%u", blenderSlot + 1);
    lv_label_set_text(lv_obj_get_child(blenderSlotButton, 0), text);
  }
  for (uint8_t i = 0; i < BLENDER_MAX_OBJECTS; ++i) {
    lv_obj_t* row = blenderObjectRows[i];
    if (!row) continue;
    if (i >= blenderScene.objectCount) {
      lv_obj_add_flag(row, LV_OBJ_FLAG_HIDDEN);
      continue;
    }
    char text[20];
    snprintf(text, sizeof(text), "%c %s", i == blenderScene.selectedObject ? '>' : ' ',
             blenderShapeNames[blenderScene.objects[i].shape]);
    lv_label_set_text(lv_obj_get_child(row, 0), text);
    lv_obj_set_style_bg_color(row,
        C(i == blenderScene.selectedObject ? 0x4b4b4b : 0x303030), 0);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_HIDDEN);
  }
}

static bool blenderLoadScene(uint8_t slot, bool reportError) {
  BlenderScene loaded = {};
  String path = blenderScenePath(slot);
  if (!LittleFS.exists(path)) {
    if (reportError) blenderSetStatus("Scene slot empty");
    return false;
  }
  if (!blenderReadScene(slot, loaded, reportError)) {
    return false;
  }
  blenderScene = loaded;
  blenderAutoRotate = blenderScene.autoRotate != 0;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus("Scene loaded");
  blenderRender();
  return true;
}

static void blenderSaveScene(lv_event_t*) {
  blenderScene.autoRotate = blenderAutoRotate ? 1 : 0;
  if (!blenderSceneValid(blenderScene)) {
    Serial.println("Blender scene failed validation before saving");
    blenderSetStatus("Cannot save invalid scene");
    return;
  }
  String path = blenderScenePath(blenderSlot);
  File file = LittleFS.open(path, "w");
  if (!file) {
    Serial.println("Blender scene file could not be created");
    blenderSetStatus("Scene save failed");
    return;
  }
  size_t bytesWritten = file.write((const uint8_t*)&blenderScene, sizeof(blenderScene));
  file.close();
  BlenderScene verify = {};
  if (bytesWritten != sizeof(blenderScene) ||
      !blenderReadScene(blenderSlot, verify, false) ||
      memcmp(&verify, &blenderScene, sizeof(blenderScene)) != 0) {
    Serial.println("Blender scene save verification failed");
    blenderSetStatus("Scene verify failed");
    return;
  }
  char status[28];
  snprintf(status, sizeof(status), "Saved to slot %u", blenderSlot + 1);
  blenderSetStatus(status);
}

static void blenderDefaultScene() {
  memset(&blenderScene, 0, sizeof(blenderScene));
  blenderScene.magic = 0x424c4e44;
  blenderScene.version = 1;
  blenderScene.objectCount = 1;
  blenderScene.autoRotate = 1;
  blenderScene.cameraYaw = 0.65f;
  blenderScene.cameraPitch = 0.35f;
  blenderScene.cameraDistance = 3.2f;
  blenderScene.lightYaw = 0.65f;
  blenderScene.lightPitch = 0.8f;
  blenderScene.lightIntensity = 1.0f;
  blenderScene.objects[0].shape = 0;
  blenderScene.objects[0].material = 0;
  blenderScene.objects[0].scale = 1.0f;
  blenderAutoRotate = true;
  blenderSlot = 0;
  blenderMode = BLENDER_CAMERA;
  blenderAxis = 0;
  blenderSelectedVertex = -1;

  if (blenderPrefs.begin("blender", true)) {
    uint8_t shape = blenderPrefs.getUChar("shape", 255);
    uint8_t material = blenderPrefs.getUChar("material", 255);
    if (shape <= 2) blenderScene.objects[0].shape = shape;
    if (material < sizeof(blenderMaterials) / sizeof(blenderMaterials[0]))
      blenderScene.objects[0].material = material;
    float yaw = blenderPrefs.getFloat("yaw", blenderScene.cameraYaw);
    float pitch = blenderPrefs.getFloat("pitch", blenderScene.cameraPitch);
    float scale = blenderPrefs.getFloat("scale", blenderScene.objects[0].scale);
    if (isfinite(yaw)) blenderScene.cameraYaw = fmodf(yaw, 6.28318f);
    if (isfinite(pitch) && pitch >= -1.25f && pitch <= 1.25f)
      blenderScene.cameraPitch = pitch;
    if (isfinite(scale) && scale >= 0.25f && scale <= 3.0f)
      blenderScene.objects[0].scale = scale;
    blenderPrefs.end();
  } else {
    Serial.println("Legacy Blender settings could not be read");
  }
  BlenderScene saved = {};
  if (blenderReadScene(0, saved, true)) {
    blenderScene = saved;
    blenderAutoRotate = saved.autoRotate != 0;
  }
}

static void blenderNewScene() {
  memset(&blenderScene, 0, sizeof(blenderScene));
  blenderScene.magic = 0x424c4e44;
  blenderScene.version = 1;
  blenderScene.objectCount = 1;
  blenderScene.autoRotate = 1;
  blenderScene.cameraYaw = 0.65f;
  blenderScene.cameraPitch = 0.35f;
  blenderScene.cameraDistance = 3.2f;
  blenderScene.lightYaw = 0.65f;
  blenderScene.lightPitch = 0.8f;
  blenderScene.lightIntensity = 1.0f;
  blenderScene.objects[0].scale = 1.0f;
  blenderAutoRotate = true;
  blenderMode = BLENDER_CAMERA;
  blenderAxis = 0;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderNewObject(BlenderObject& object, uint8_t index) {
  memset(&object, 0, sizeof(object));
  object.shape = 0;
  object.material = index % (sizeof(blenderMaterials) / sizeof(blenderMaterials[0]));
  object.scale = 1.0f;
  if (index == 1) object.position[0] = 1.6f;
  else if (index == 2) object.position[0] = -1.6f;
  else if (index == 3) object.position[2] = 1.6f;
}

static void blenderAddObject(lv_event_t*) {
  if (blenderScene.objectCount >= BLENDER_MAX_OBJECTS) {
    blenderSetStatus("Object limit reached");
    return;
  }
  uint8_t index = blenderScene.objectCount++;
  blenderNewObject(blenderScene.objects[index], index);
  blenderScene.selectedObject = index;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderSelectObject(lv_event_t*) {
  blenderScene.selectedObject = (blenderScene.selectedObject + 1) % blenderScene.objectCount;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderDeleteObject(lv_event_t*) {
  if (blenderScene.objectCount > 1) {
    for (uint8_t i = blenderScene.selectedObject; i + 1 < blenderScene.objectCount; ++i)
      blenderScene.objects[i] = blenderScene.objects[i + 1];
    --blenderScene.objectCount;
    if (blenderScene.selectedObject >= blenderScene.objectCount)
      blenderScene.selectedObject = blenderScene.objectCount - 1;
  } else {
    blenderNewObject(blenderScene.objects[0], 0);
  }
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderCyclePrimitive(lv_event_t*) {
  BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
  object.shape = (object.shape + 1) % 3;
  memset(object.vertexOffsets, 0, sizeof(object.vertexOffsets));
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderCycleMaterial(lv_event_t*) {
  BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
  object.material = (object.material + 1) %
                    (sizeof(blenderMaterials) / sizeof(blenderMaterials[0]));
  blenderSetStatus();
  blenderRender();
}

static void blenderNextMode(lv_event_t*) {
  blenderMode = (blenderMode + 1) % 6;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderNextAxis(lv_event_t*) {
  blenderAxis = (blenderAxis + 1) % 3;
  blenderUpdateButtons();
  blenderSetStatus();
}

static void blenderNextSlot(lv_event_t*) {
  blenderSlot = (blenderSlot + 1) % 3;
  blenderUpdateButtons();
  blenderSetStatus();
}

static float blenderDragAxisAmount(int dx, int dy) {
  if (blenderAxis == 0) return dx * 0.018f;
  if (blenderAxis == 1) return -dy * 0.018f;
  return (dx - dy) * 0.012f;
}

static void blenderAdjust(int direction) {
  BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
  const float step = direction * 0.12f;
  if (blenderMode == BLENDER_CAMERA) {
    blenderScene.cameraDistance -= direction * 0.25f;
    if (blenderScene.cameraDistance < 1.5f) blenderScene.cameraDistance = 1.5f;
    if (blenderScene.cameraDistance > 8.0f) blenderScene.cameraDistance = 8.0f;
  } else if (blenderMode == BLENDER_MOVE) {
    object.position[blenderAxis] += step;
  } else if (blenderMode == BLENDER_ROTATE) {
    object.rotation[blenderAxis] += direction * 0.18f;
  } else if (blenderMode == BLENDER_SCALE) {
    object.scale += direction * 0.1f;
    if (object.scale < 0.25f) object.scale = 0.25f;
    if (object.scale > 3.0f) object.scale = 3.0f;
  } else if (blenderMode == BLENDER_VERTEX) {
    if (blenderSelectedVertex < 0) {
      blenderSetStatus("Tap a vertex first");
      return;
    }
    float* offset = blenderAxis == 0
        ? &object.vertexOffsets[blenderSelectedVertex].x
        : blenderAxis == 1 ? &object.vertexOffsets[blenderSelectedVertex].y
                           : &object.vertexOffsets[blenderSelectedVertex].z;
    *offset += step;
    if (*offset < -4.0f) *offset = -4.0f;
    if (*offset > 4.0f) *offset = 4.0f;
  } else {
    blenderScene.lightIntensity += direction * 0.1f;
    if (blenderScene.lightIntensity < 0.2f) blenderScene.lightIntensity = 0.2f;
    if (blenderScene.lightIntensity > 1.8f) blenderScene.lightIntensity = 1.8f;
  }
  blenderSetStatus();
  blenderRender();
}

static void blenderSelectVertex(int x, int y) {
  int closest = -1;
  int bestDistance = 13 * 13;
  for (int i = 0; i < BLENDER_MAX_VERTICES; ++i) {
    if (!blenderVertexVisible[i]) continue;
    int dx = blenderVertexScreen[i].x - x;
    int dy = blenderVertexScreen[i].y - y;
    int distance = dx * dx + dy * dy;
    if (distance < bestDistance) {
      bestDistance = distance;
      closest = i;
    }
  }
  blenderSelectedVertex = closest;
  blenderSetStatus(closest >= 0 ? nullptr : "Tap a visible vertex");
  blenderRender();
}

static void blenderTouch(lv_event_t* event) {
  lv_event_code_t code = lv_event_get_code(event);
  if (code != LV_EVENT_PRESSED && code != LV_EVENT_PRESSING) return;
  lv_point_t point;
  lv_indev_get_point(lv_indev_get_act(), &point);
  lv_area_t area;
  lv_obj_get_coords(blenderCanvas, &area);
  int x = point.x - area.x1;
  int y = point.y - area.y1;
  if (code == LV_EVENT_PRESSED) {
    blenderLastTouchX = x;
    blenderLastTouchY = y;
    if (blenderAutoRotate) {
      blenderAutoRotate = false;
      blenderScene.autoRotate = 0;
      blenderUpdateButtons();
    }
    if (blenderMode == BLENDER_VERTEX) blenderSelectVertex(x, y);
    else blenderSetStatus();
    return;
  }

  int dx = x - blenderLastTouchX;
  int dy = y - blenderLastTouchY;
  blenderLastTouchX = x;
  blenderLastTouchY = y;
  BlenderObject& object = blenderScene.objects[blenderScene.selectedObject];
  if (blenderMode == BLENDER_CAMERA) {
    blenderScene.cameraYaw += dx * 0.025f;
    blenderScene.cameraPitch += dy * 0.02f;
    if (blenderScene.cameraPitch < -1.25f) blenderScene.cameraPitch = -1.25f;
    if (blenderScene.cameraPitch > 1.25f) blenderScene.cameraPitch = 1.25f;
  } else if (blenderMode == BLENDER_MOVE) {
    object.position[blenderAxis] += blenderDragAxisAmount(dx, dy);
  } else if (blenderMode == BLENDER_ROTATE) {
    object.rotation[blenderAxis] += blenderDragAxisAmount(dx, dy) * 1.5f;
  } else if (blenderMode == BLENDER_SCALE) {
    object.scale += (dx - dy) * 0.004f;
    if (object.scale < 0.25f) object.scale = 0.25f;
    if (object.scale > 3.0f) object.scale = 3.0f;
  } else if (blenderMode == BLENDER_VERTEX && blenderSelectedVertex >= 0) {
    float* offset = blenderAxis == 0
        ? &object.vertexOffsets[blenderSelectedVertex].x
        : blenderAxis == 1 ? &object.vertexOffsets[blenderSelectedVertex].y
                           : &object.vertexOffsets[blenderSelectedVertex].z;
    *offset += blenderDragAxisAmount(dx, dy);
    if (*offset < -4.0f) *offset = -4.0f;
    if (*offset > 4.0f) *offset = 4.0f;
  } else if (blenderMode == BLENDER_LIGHT) {
    blenderScene.lightYaw += dx * 0.025f;
    blenderScene.lightPitch += dy * 0.02f;
    if (blenderScene.lightPitch < -1.5f) blenderScene.lightPitch = -1.5f;
    if (blenderScene.lightPitch > 1.5f) blenderScene.lightPitch = 1.5f;
  }
  blenderSetStatus();
  blenderRender();
}

static void blenderFrame(lv_timer_t*) {
  if (cur != BLENDER || !blenderAutoRotate || !blenderCanvas ||
      lv_obj_has_flag(W[BLENDER].w, LV_OBJ_FLAG_HIDDEN)) return;
  blenderScene.cameraYaw += 0.045f;
  if (blenderScene.cameraYaw > 6.28318f) blenderScene.cameraYaw -= 6.28318f;
  blenderRender();
}

static void blenderStyleButton(lv_obj_t* button) {
  lv_obj_set_style_radius(button, 2, 0);
  lv_obj_set_style_border_width(button, 1, 0);
  lv_obj_set_style_border_color(button, C(0x171717), 0);
  lv_obj_set_style_shadow_width(button, 0, 0);
  lv_obj_set_style_pad_all(button, 0, 0);
  grad(button, 0x454545, 0x393939);
  grad(button, 0xc36a20, 0x9b4f16, LV_STATE_PRESSED);
  lv_obj_t* label = lv_obj_get_child(button, 0);
  if (label) lv_obj_set_style_text_color(label, C(0xf0f0f0), 0);
}

static lv_obj_t* blenderMenuButton(lv_obj_t* parent, const char* text, int width,
                                   lv_event_cb_t callback) {
  lv_obj_t* button = xbtn(parent, text, width, 14, callback);
  blenderStyleButton(button);
  return button;
}

static void blenderSetCameraMode(lv_event_t*) {
  blenderMode = BLENDER_CAMERA;
  blenderSelectedVertex = -1;
  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
}

static void blenderShowSplash(lv_event_t*) {
  if (!blenderSplash) return;
  lv_obj_clear_flag(blenderSplash, LV_OBJ_FLAG_HIDDEN);
  lv_obj_move_foreground(blenderSplash);
}

static void blenderDismissSplash() {
  blenderSplashDismissed = true;
  if (blenderSplash) lv_obj_add_flag(blenderSplash, LV_OBJ_FLAG_HIDDEN);
}

static void blenderSplashNewScene(lv_event_t*) {
  blenderNewScene();
  blenderDismissSplash();
}

static void blenderSplashOpenRecent(lv_event_t*) {
  blenderSlot = 0;
  blenderLoadScene(0, true);
  blenderUpdateButtons();
  blenderDismissSplash();
}

static void b_blender(lv_obj_t* body) {
  lv_obj_set_style_pad_all(body, 0, 0);
  lv_obj_set_style_pad_row(body, 0, 0);
  lv_obj_set_flex_flow(body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(body, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_set_style_bg_color(body, C(0x202020), 0);
  lv_obj_set_style_bg_opa(body, LV_OPA_COVER, 0);
  blenderDefaultScene();

  size_t pixelBytes = BLENDER_WIDTH * BLENDER_HEIGHT * sizeof(lv_color_t);
  blenderPixels = (lv_color_t*)heap_caps_malloc(pixelBytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!blenderPixels) blenderPixels = (lv_color_t*)malloc(pixelBytes);
  if (!blenderPixels) {
    blenderStatus = lbl(body, "Not enough memory for 3D viewport", 0xff6868);
    return;
  }

  lv_obj_t* menuBar = flex(body, lv_pct(100), 16, LV_FLEX_FLOW_ROW, 3, 1);
  lv_obj_set_style_bg_color(menuBar, C(0x2d2d2d), 0);
  lv_obj_set_style_bg_opa(menuBar, LV_OPA_COVER, 0);
  blenderMenuButton(menuBar, "File", 34, [](lv_event_t*) { blenderSaveScene(NULL); });
  blenderMenuButton(menuBar, "Edit", 34, [](lv_event_t*) { blenderNextMode(NULL); });
  blenderMenuButton(menuBar, "Add", 32, blenderAddObject);
  blenderMenuButton(menuBar, "Object", 42, blenderSelectObject);
  blenderMenuButton(menuBar, "View", 36, blenderSetCameraMode);

  lv_obj_t* objectTools = flex(body, lv_pct(100), 20, LV_FLEX_FLOW_ROW, 1, 0);
  lv_obj_set_style_bg_color(objectTools, C(0x383838), 0);
  lv_obj_set_style_bg_opa(objectTools, LV_OPA_COVER, 0);
  lv_obj_t* button = xbtn(objectTools, "ADD", 36, 18, blenderAddObject);
  blenderStyleButton(button);
  button = xbtn(objectTools, "SEL", 36, 18, blenderSelectObject);
  blenderStyleButton(button);
  button = xbtn(objectTools, "DEL", 36, 18, blenderDeleteObject);
  blenderStyleButton(button);
  button = xbtn(objectTools, "OBJ", 40, 18, blenderCyclePrimitive);
  blenderStyleButton(button);
  button = xbtn(objectTools, "MAT", 40, 18, blenderCycleMaterial);
  blenderStyleButton(button);
  blenderModeButton = xbtn(objectTools, "CAM", 46, 18,
                           [](lv_event_t*) { blenderNextMode(NULL); });
  blenderStyleButton(blenderModeButton);

  lv_obj_t* editTools = flex(body, lv_pct(100), 20, LV_FLEX_FLOW_ROW, 1, 0);
  lv_obj_set_style_bg_color(editTools, C(0x383838), 0);
  lv_obj_set_style_bg_opa(editTools, LV_OPA_COVER, 0);
  blenderAxisButton = xbtn(editTools, "AX X", 40, 18,
                           [](lv_event_t*) { blenderNextAxis(NULL); });
  blenderStyleButton(blenderAxisButton);
  button = xbtn(editTools, "-", 26, 18, [](lv_event_t*) { blenderAdjust(-1); });
  blenderStyleButton(button);
  button = xbtn(editTools, "+", 26, 18, [](lv_event_t*) { blenderAdjust(1); });
  blenderStyleButton(button);
  blenderAutoButton = xbtn(editTools, "PAUSE", 42, 20, [](lv_event_t*) {
    blenderAutoRotate = !blenderAutoRotate;
    blenderScene.autoRotate = blenderAutoRotate ? 1 : 0;
    blenderUpdateButtons();
    blenderSetStatus();
  });
  blenderStyleButton(blenderAutoButton);
  blenderSlotButton = xbtn(editTools, "S1", 34, 20, [](lv_event_t*) { blenderNextSlot(NULL); });
  blenderStyleButton(blenderSlotButton);
  button = xbtn(editTools, "SAVE", 40, 18, blenderSaveScene);
  blenderStyleButton(button);
  grad(button, 0x587b46, 0x3d6032);
  grad(button, 0x72965d, 0x587b46, LV_STATE_PRESSED);
  button = xbtn(editTools, "LOAD", 40, 18,
                [](lv_event_t*) { blenderLoadScene(blenderSlot, true); });
  blenderStyleButton(button);

  lv_obj_t* mainArea = flex(body, lv_pct(100), 150, LV_FLEX_FLOW_ROW, 2, 0);
  lv_obj_t* leftEditor = flex(mainArea, BLENDER_WIDTH, 150, LV_FLEX_FLOW_COLUMN, 0, 0);
  blenderCanvas = lv_canvas_create(leftEditor);
  lv_canvas_set_buffer(blenderCanvas, blenderPixels, BLENDER_WIDTH, BLENDER_HEIGHT,
                       LV_IMG_CF_TRUE_COLOR);
  lv_obj_set_size(blenderCanvas, BLENDER_WIDTH, BLENDER_HEIGHT);
  lv_obj_add_flag(blenderCanvas, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(blenderCanvas, blenderTouch, LV_EVENT_ALL, NULL);

  lv_obj_t* timeline = flex(leftEditor, BLENDER_WIDTH, 26, LV_FLEX_FLOW_COLUMN, 0, 0);
  lv_obj_set_style_bg_color(timeline, C(0x282828), 0);
  lv_obj_set_style_bg_opa(timeline, LV_OPA_COVER, 0);
  lv_obj_t* ruler = flex(timeline, BLENDER_WIDTH, 12, LV_FLEX_FLOW_ROW, 0, 2);
  lv_obj_set_style_bg_color(ruler, C(0x303030), 0);
  lv_obj_set_style_bg_opa(ruler, LV_OPA_COVER, 0);
  lv_obj_t* timelineTitle = lbl(ruler, "TIMELINE", 0xd0d0d0);
  lv_obj_set_width(timelineTitle, 54);
  lv_obj_set_style_text_font(timelineTitle, F12, 0);
  lv_obj_t* frameNumbers = lbl(ruler, "0   10   20   30   40   50", 0xaaaaaa);
  lv_obj_set_width(frameNumbers, 190);
  lv_obj_t* track = flex(timeline, BLENDER_WIDTH, 14, LV_FLEX_FLOW_ROW, 0, 2);
  lv_obj_set_style_bg_color(track, C(0x242424), 0);
  lv_obj_set_style_bg_opa(track, LV_OPA_COVER, 0);
  lv_obj_t* trackName = lbl(track, "Cube", 0xb0b0b0);
  lv_obj_set_width(trackName, 48);
  lv_obj_t* keyframes = flex(track, 0, 14, LV_FLEX_FLOW_ROW, 0, 0);
  lv_obj_set_flex_grow(keyframes, 1);
  for (int i = 0; i < 8; ++i) {
    lv_obj_t* frame = flex(keyframes, 0, 14, LV_FLEX_FLOW_ROW, 0, 0);
    lv_obj_set_flex_grow(frame, 1);
    lv_obj_t* marker = lv_obj_create(frame);
    lv_obj_remove_style_all(marker);
    lv_obj_set_size(marker, 4, 4);
    lv_obj_set_style_radius(marker, 1, 0);
    lv_obj_set_style_bg_color(marker, C(i == 0 ? 0xf28c28 : 0x777777), 0);
    lv_obj_set_style_bg_opa(marker, LV_OPA_COVER, 0);
    lv_obj_center(marker);
  }

  lv_obj_t* sidebar = flex(mainArea, 68, 150, LV_FLEX_FLOW_COLUMN, 0, 0);
  lv_obj_set_style_bg_color(sidebar, C(0x292929), 0);
  lv_obj_set_style_bg_opa(sidebar, LV_OPA_COVER, 0);
  lv_obj_t* outliner = flex(sidebar, 68, 80, LV_FLEX_FLOW_COLUMN, 0, 0);
  lv_obj_set_style_bg_color(outliner, C(0x303030), 0);
  lv_obj_set_style_bg_opa(outliner, LV_OPA_COVER, 0);
  lv_obj_t* outlinerTitle = flex(outliner, 68, 14, LV_FLEX_FLOW_ROW, 0, 2);
  lv_obj_set_style_bg_color(outlinerTitle, C(0x3a3a3a), 0);
  lv_obj_set_style_bg_opa(outlinerTitle, LV_OPA_COVER, 0);
  lv_obj_t* sceneLabel = lbl(outlinerTitle, "SCENE", 0xe0e0e0);
  lv_obj_set_width(sceneLabel, 64);
  lv_obj_t* cameraLight = lbl(outliner, "Camera  Light", 0xbdbdbd);
  lv_obj_set_width(cameraLight, 68);
  lv_obj_set_height(cameraLight, 13);
  for (uint8_t i = 0; i < BLENDER_MAX_OBJECTS; ++i) {
    lv_obj_t* row = lv_btn_create(outliner);
    blenderObjectRows[i] = row;
    lv_obj_set_size(row, 68, 13);
    lv_obj_set_style_radius(row, 0, 0);
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_set_style_shadow_width(row, 0, 0);
    lv_obj_set_style_pad_left(row, 2, 0);
    lv_obj_set_style_pad_right(row, 0, 0);
    lv_obj_set_style_pad_top(row, 0, 0);
    lv_obj_set_style_pad_bottom(row, 0, 0);
    lv_obj_set_style_bg_opa(row, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(row, C(0x303030), 0);
    lv_obj_set_style_bg_color(row, C(0x505050), LV_STATE_PRESSED);
    lv_obj_set_style_text_color(row, C(0xd0d0d0), 0);
    lv_obj_t* rowLabel = lbl(row, "", 0xd0d0d0);
    lv_obj_set_width(rowLabel, 64);
    lv_obj_add_event_cb(row, [](lv_event_t* event) {
      uint8_t index = (uint8_t)(intptr_t)lv_event_get_user_data(event);
      if (index >= blenderScene.objectCount) return;
      blenderScene.selectedObject = index;
      blenderSelectedVertex = -1;
      blenderUpdateButtons();
      blenderSetStatus();
      blenderRender();
    }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
  }

  lv_obj_t* properties = flex(sidebar, 68, 70, LV_FLEX_FLOW_COLUMN, 0, 0);
  lv_obj_set_style_bg_color(properties, C(0x292929), 0);
  lv_obj_set_style_bg_opa(properties, LV_OPA_COVER, 0);
  lv_obj_t* propertiesTitle = flex(properties, 68, 14, LV_FLEX_FLOW_ROW, 0, 2);
  lv_obj_set_style_bg_color(propertiesTitle, C(0x3a3a3a), 0);
  lv_obj_set_style_bg_opa(propertiesTitle, LV_OPA_COVER, 0);
  lv_obj_t* transformLabel = lbl(propertiesTitle, "TRANSFORM", 0xe0e0e0, F10);
  lv_obj_set_width(transformLabel, 64);
  for (uint8_t i = 0; i < 4; ++i) {
    lv_obj_t* row = lv_btn_create(properties);
    blenderTransformRows[i] = row;
    lv_obj_set_size(row, 68, 13);
    lv_obj_set_style_radius(row, 0, 0);
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_set_style_shadow_width(row, 0, 0);
    lv_obj_set_style_pad_left(row, 3, 0);
    lv_obj_set_style_pad_right(row, 0, 0);
    lv_obj_set_style_pad_top(row, 0, 0);
    lv_obj_set_style_pad_bottom(row, 0, 0);
    lv_obj_set_style_bg_color(row, C(0x303030), 0);
    lv_obj_set_style_bg_color(row, C(0x505050), LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(row, LV_OPA_COVER, 0);
    lv_obj_t* value = lbl(row, "", 0xe6e6e6, F10);
    lv_obj_set_width(value, 64);
    lv_obj_add_event_cb(row, [](lv_event_t* event) {
      uint8_t index = (uint8_t)(intptr_t)lv_event_get_user_data(event);
      if (index < 3) {
        blenderMode = BLENDER_MOVE;
        blenderAxis = index;
      } else {
        blenderMode = BLENDER_SCALE;
      }
      blenderSelectedVertex = -1;
      blenderUpdateButtons();
      blenderSetStatus();
      blenderRender();
    }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
  }
  lv_obj_t* statusBar = flex(body, lv_pct(100), 16, LV_FLEX_FLOW_ROW, 0, 3);
  lv_obj_set_style_bg_color(statusBar, C(0x2b2b2b), 0);
  lv_obj_set_style_bg_opa(statusBar, LV_OPA_COVER, 0);
  blenderStatus = lbl(statusBar, "", 0xd0d0d0);
  lv_obj_set_width(blenderStatus, lv_pct(100));

  blenderSplash = lv_obj_create(body);
  lv_obj_remove_style_all(blenderSplash);
  lv_obj_set_size(blenderSplash, 210, 126);
  lv_obj_set_pos(blenderSplash, 55, 55);
  lv_obj_set_style_bg_color(blenderSplash, C(0x242424), 0);
  lv_obj_set_style_bg_opa(blenderSplash, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(blenderSplash, 1, 0);
  lv_obj_set_style_border_color(blenderSplash, C(0x111111), 0);
  lv_obj_set_style_shadow_width(blenderSplash, 12, 0);
  lv_obj_set_style_shadow_color(blenderSplash, C(0x000000), 0);
  lv_obj_set_style_shadow_opa(blenderSplash, LV_OPA_50, 0);
  lv_obj_set_style_radius(blenderSplash, 3, 0);
  lv_obj_add_flag(blenderSplash, LV_OBJ_FLAG_FLOATING);
  lv_obj_add_flag(blenderSplash, LV_OBJ_FLAG_CLICKABLE);

  lv_obj_t* splashHeader = flex(blenderSplash, 210, 26, LV_FLEX_FLOW_ROW, 5, 5);
  lv_obj_set_style_bg_color(splashHeader, C(0x343434), 0);
  lv_obj_set_style_bg_opa(splashHeader, LV_OPA_COVER, 0);
  lv_obj_t* splashIcon = lv_obj_create(splashHeader);
  lv_obj_remove_style_all(splashIcon);
  lv_obj_set_size(splashIcon, 15, 15);
  lv_obj_set_style_radius(splashIcon, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(splashIcon, C(0xf28c28), 0);
  lv_obj_set_style_bg_opa(splashIcon, LV_OPA_COVER, 0);
  lv_obj_center(lbl(splashIcon, "3D", 0xffffff));
  lv_obj_t* splashTitle = lbl(splashHeader, "Blender Mini", 0xf4f4f4);
  lv_obj_set_flex_grow(splashTitle, 1);
  lbl(blenderSplash, "Welcome to your workspace", 0xbdbdbd);
  lv_obj_set_pos(lv_obj_get_child(blenderSplash, 1), 10, 32);
  lv_obj_t* newSceneButton = xbtn(blenderSplash, "New Scene", 92, 20, blenderSplashNewScene);
  blenderStyleButton(newSceneButton);
  lv_obj_set_pos(newSceneButton, 9, 52);
  lv_obj_t* recentButton = xbtn(blenderSplash, "Open Recent", 98, 20, blenderSplashOpenRecent);
  blenderStyleButton(recentButton);
  lv_obj_set_pos(recentButton, 105, 52);
  lv_obj_t* continueButton = xbtn(blenderSplash, "Continue", 194, 20,
                                  [](lv_event_t*) { blenderDismissSplash(); });
  blenderStyleButton(continueButton);
  lv_obj_set_pos(continueButton, 9, 78);
  lv_obj_t* splashFooter = lbl(blenderSplash, "Cube  |  Sphere  |  Cone", 0x999999);
  lv_obj_set_pos(splashFooter, 10, 105);

  blenderUpdateButtons();
  blenderSetStatus();
  blenderRender();
  if (!blenderSplashDismissed) blenderShowSplash(NULL);
  else lv_obj_add_flag(blenderSplash, LV_OBJ_FLAG_HIDDEN);
  if (!lv_timer_create(blenderFrame, 100, NULL)) {
    Serial.println("Blender animation timer could not be created");
    blenderAutoRotate = false;
    blenderScene.autoRotate = 0;
    blenderUpdateButtons();
    blenderSetStatus("Animation timer unavailable");
  }
}

static lv_obj_t* cres;
static void b_calc(lv_obj_t* b) {
  cres = tarea(b, lv_pct(100), 24, true); lv_textarea_set_text_selection(cres, false); lv_obj_clear_flag(cres, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_style_text_align(cres, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_set_style_text_font(cres, F22, 0);
  static const char* M[] = {"C", "(", ")", "/", "\n", "7", "8", "9", "*", "\n", "4", "5", "6", "-", "\n", "1", "2", "3", "+", "\n", "0", ".", LV_SYMBOL_BACKSPACE, "=", ""};
  lv_obj_t* m = lv_btnmatrix_create(b); lv_btnmatrix_set_map(m, M); lv_obj_set_width(m, lv_pct(100)); lv_obj_set_flex_grow(m, 1);
  lv_obj_set_style_text_font(m, F12, LV_PART_ITEMS); lv_obj_set_style_pad_all(m, 3, 0); lv_obj_set_style_bg_opa(m, 0, 0); lv_obj_set_style_border_width(m, 0, 0);
  grad(m, 0xffffff, 0xd6d0c5, LV_PART_ITEMS); lv_obj_set_style_border_width(m, 1, LV_PART_ITEMS); lv_obj_set_style_border_color(m, C(0x003c74), LV_PART_ITEMS);
  lv_obj_set_style_text_color(m, C(0), LV_PART_ITEMS); lv_obj_set_style_shadow_width(m, 0, LV_PART_ITEMS);
  lv_obj_add_event_cb(m, [](lv_event_t* e) {
    lv_obj_t* m = lv_event_get_target(e); uint16_t i = lv_btnmatrix_get_selected_btn(m); if (i == LV_BTNMATRIX_BTN_NONE) return;
    String k = lv_btnmatrix_get_btn_text(m, i), t = lv_textarea_get_text(cres); if (t == "Lỗi") t = "";
    if (k == "C") t = ""; else if (k == LV_SYMBOL_BACKSPACE) t.remove(t.length() - 1 < 0 ? 0 : t.length() - 1);
    else if (k == "=") { Pz p{t.c_str(), 0}; double r = ex(p); if (isnan(r) || !isfinite(r)) t = "Lỗi"; else { char b[24]; snprintf(b, 24, "%.8g", r); t = b; } }
    else t += k;
    lv_textarea_set_text(cres, V(t.c_str()));
  }, LV_EVENT_VALUE_CHANGED, NULL);
}


#define CW 232
#define CH 128
static lv_obj_t *cv, *tbtn_[6], *pcur, *pszl; static lv_color_t* cvb; static int pt = 0, psz = 1, lx, ly, sx, sy; static uint32_t pcol = 0; static bool pdn = false;
static const int PSZ[] = {1, 2, 4, 6};
static void pclear() { lv_canvas_fill_bg(cv, lv_color_white(), LV_OPA_COVER); }
static void seg(int x1, int y1, int x2, int y2) {
  lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = pt == 2 ? lv_color_white() : C(pcol);
  d.width = pt == 1 ? psz * 3 : pt == 2 ? psz * 4 : psz; d.round_start = d.round_end = 1; lv_point_t p[2] = {{(lv_coord_t)x1, (lv_coord_t)y1}, {(lv_coord_t)x2, (lv_coord_t)y2}};
  lv_canvas_draw_line(cv, p, 2, &d);
}
static void pfill(int x, int y) {
  uint16_t* b = (uint16_t*)cvb; uint16_t t = b[y * CW + x], n = C(pcol).full; if (t == n) return;
  std::vector<uint32_t> st; st.push_back(y * CW + x);
  while (!st.empty()) {
    uint32_t i = st.back(); st.pop_back(); if (b[i] != t) continue; b[i] = n; int cx = i % CW, cy = i / CW;
    if (cx > 0) st.push_back(i - 1); if (cx < CW - 1) st.push_back(i + 1); if (cy > 0) st.push_back(i - CW); if (cy < CH - 1) st.push_back(i + CW);
  }
  lv_obj_invalidate(cv);
}
static void pev(lv_event_t* e) {
  lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_get_act(), &p); lv_area_t a; lv_obj_get_coords(cv, &a);
  int x = constrain(p.x - a.x1, 0, CW - 1), y = constrain(p.y - a.y1, 0, CH - 1);
  if (c == LV_EVENT_PRESSED) { if (pt == 3) { pfill(x, y); return; } pdn = true; lx = sx = x; ly = sy = y; if (pt <= 2) seg(x, y, x + 1, y); }
  else if (c == LV_EVENT_PRESSING && pdn && pt <= 2) { seg(lx, ly, x, y); lx = x; ly = y; }
  else if (c == LV_EVENT_RELEASED && pdn) {
    pdn = false;
    if (pt == 4) seg(sx, sy, x, y);
    else if (pt == 5) { lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_opa = LV_OPA_TRANSP; d.border_color = C(pcol); d.border_width = psz;
      lv_canvas_draw_rect(cv, min(sx, x), min(sy, y), abs(x - sx) + 1, abs(y - sy) + 1, &d); }
  }
}
static void ptool(int k) { pt = k; for (int i = 0; i < 6; i++) lv_obj_set_style_bg_color(tbtn_[i], C(i == k ? 0xffffff : 0xece9d8), 0); }
static void b_paint(lv_obj_t* b) {
  lv_obj_t* r = tbr(b); lbl(r, "Nét");
  pszl = xbtn(r, "1", 28, 20, [](lv_event_t* e) { static int k = 0; k = (k + 1) % 4; psz = PSZ[k]; lv_label_set_text(lv_obj_get_child(lv_event_get_target(e), 0), String(psz).c_str()); });
  xbtn(r, "Mới", 36, 20, [](lv_event_t*) { pclear(); });
  lv_obj_t* sp = lv_obj_create(r); lv_obj_remove_style_all(sp); lv_obj_set_size(sp, 1, 1); lv_obj_set_flex_grow(sp, 1);
  xbtn(r, "Lưu", 44, 20, sv_cb, PAINT);
  lv_obj_t* m = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_ROW, 0, 0); lv_obj_set_flex_grow(m, 1);
  lv_obj_t* tl = flex(m, 52, lv_pct(100), LV_FLEX_FLOW_ROW_WRAP, 1, 4); lv_obj_set_flex_align(tl, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  static const char* TN[] = {"B", "C", "T", "Đ", "/", "[]"};
  for (int i = 0; i < 6; i++) {
    tbtn_[i] = xbtn(tl, TN[i], 22, 22, [](lv_event_t* e) { ptool((int)(intptr_t)lv_event_get_user_data(e)); }, i);
  }
  lv_obj_t* hold = flex(m, 0, lv_pct(100), LV_FLEX_FLOW_COLUMN, 0, 2); lv_obj_set_flex_grow(hold, 1);
  lv_obj_set_style_bg_color(hold, C(0x808080), 0); lv_obj_set_style_bg_opa(hold, LV_OPA_COVER, 0);
  cv = lv_canvas_create(hold); cvb = (lv_color_t*)ps_malloc(CW * CH * 2); lv_canvas_set_buffer(cv, cvb, CW, CH, LV_IMG_CF_TRUE_COLOR); pclear();
  lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(cv, pev, LV_EVENT_ALL, NULL);
  lv_obj_t* pr = flex(b, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_ROW, 4, 3);
  pcur = box(pr, 0, 0, 18, 18, 0x000000); lv_obj_clear_flag(pcur, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* pal = flex(pr, 14 * 12, 24, LV_FLEX_FLOW_ROW_WRAP, 1, 0);
  static const uint32_t PAL[] = {0x000000, 0x808080, 0x800000, 0x808000, 0x008000, 0x008080, 0x000080, 0x800080, 0x808040, 0x004040, 0x0080ff, 0x004080, 0x4000ff, 0x804000,
    0xffffff, 0xc0c0c0, 0xff0000, 0xffff00, 0x00ff00, 0x00ffff, 0x0000ff, 0xff00ff, 0xffff80, 0x00ff80, 0x80ffff, 0x8080ff, 0xff0080, 0xff8040};
  for (int i = 0; i < 28; i++) {
    lv_obj_t* s = box(pal, 0, 0, 11, 11, PAL[i]); lv_obj_set_style_border_width(s, 1, 0); lv_obj_set_style_border_color(s, C(0x808080), 0);
    lv_obj_add_event_cb(s, [](lv_event_t* e) { pcol = (uint32_t)(uintptr_t)lv_event_get_user_data(e); lv_obj_set_style_bg_color(pcur, C(pcol), 0); }, LV_EVENT_CLICKED, (void*)(uintptr_t)PAL[i]);
  }
  ptool(0);
}


static void ttl(int a) {
  String t = cf[a].length() ? cf[a] : String(uiText("Mới"));
  t += " - ";
  t += uiText(AP[a].name);
  setT(W[a].t, t.c_str());
}
static void xparse(const String& s) {
  XD.clear(); int i = 0; while (i < (int)s.length()) { int e = s.indexOf('\n', i); if (e < 0) e = s.length(); String l = s.substring(i, e); int q = l.indexOf('='); if (q > 0) XD[l.substring(0, q)] = l.substring(q + 1); i = e + 1; }
}
static void launch(int a, const String& f) {
  cf[a] = f; String d = f.length() && a != PAINT ? rd(f) : String("");
  if (a == WORD) lv_textarea_set_text(wta, V(d.c_str()));
  if (a == CODE) {
    String extension = ext(f);
    codeLanguage = extension == "c" || extension == "cc" || extension == "cpp" ||
                   extension == "cxx" || extension == "h" || extension == "hpp"
        ? CODE_CPP : CODE_PYTHON;
    if (codeLanguageButton)
      lv_label_set_text(lv_obj_get_child(codeLanguageButton, 0),
                        codeLanguage == CODE_PYTHON ? "PY" : "C/C++");
    if (codeStatusLabel)
      setT(codeStatusLabel, codeLanguage == CODE_PYTHON
          ? "Python subset · RUN to execute" : "C/C++ subset · RUN to execute");
    lv_textarea_set_text(cta, f.length() ? V(d.c_str())
        : "a = 7\nb = 5\nprint(\"Sum =\", a + b)\n");
    if (codeOutputLabel) setT(codeOutputLabel, "");
  }
  if (a == XLS) { xparse(d); xrefresh(); lv_textarea_set_text(xf, ""); }
  if (a == PAINT) { pclear(); if (f.length()) { File x = LittleFS.open("/" + f); if (x) x.read((uint8_t*)cvb, CW * CH * 2); lv_obj_invalidate(cv); } }
  ttl(a); openApp(a);
}
static void oa(int a) {
  if (a == cur) { closePops(); show(-1); return; }
  if ((a == WORD || a == XLS || a == CODE || a == PAINT) && !isOpen(a)) launch(a, ""); else openApp(a);
}
static void saveApp(int a, lv_obj_t* btn) {
  String n = cf[a];
  if (!n.length()) { static const char* B[] = {"Tài liệu mới", "Sổ tính mới", "Mã mới", "Hình mới"}; static const char* X[] = {"doc", "xls", "txt", "raw"};
    int k = a == WORD ? 0 : a == XLS ? 1 : a == CODE ? 2 : 3;
    String extension = a == CODE
        ? (codeLanguage == CODE_PYTHON ? "py" : "cpp") : X[k];
    n = uniq(B[k], extension); }
  if (a == PAINT) { File f = LittleFS.open("/" + n, "w"); if (f) f.write((uint8_t*)cvb, CW * CH * 2); }
  else if (a == XLS) { String s; for (auto& kv : XD) s += kv.first + "=" + kv.second + "\n"; wr(n, s); }
  else wr(n, lv_textarea_get_text(a == WORD ? wta : cta));
  cf[a] = n; ttl(a);
  lv_obj_t* l = lv_obj_get_child(btn, 0); setT(l, "Đã lưu ✓"); lv_timer_t* t = lv_timer_create([](lv_timer_t* x) { setT(lv_obj_get_child((lv_obj_t*)x->user_data, 0), "Lưu"); }, 1100, btn); lv_timer_set_repeat_count(t, 1);
}


static int ep = 0, ntype = 0; static std::vector<int> eh; static String esel; static bool enew = false; static lv_obj_t *erc, *edl, *elk[3], *enm, *eadr;
static const char* TYN[] = {"Word", "Excel", "Văn bản", "Python"}; static const char* TEX[] = {"doc", "xls", "txt", "py"};
static void er();
static void lkEn(lv_obj_t* l, bool on) { lv_obj_set_style_text_color(l, C(on ? 0x215dc6 : 0x808080), 0); if (on) lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE); else lv_obj_clear_flag(l, LV_OBJ_FLAG_CLICKABLE); }
static lv_obj_t* eitem(lv_obj_t* p, lv_obj_t* ic, const char* name, bool sel, lv_event_cb_t cb, intptr_t ud) {
  lv_obj_t* b = flex(p, 62, 52, LV_FLEX_FLOW_COLUMN, 2, 2); lv_obj_set_flex_align(b, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); if (sel) { lv_obj_set_style_bg_color(b, C(0x316ac5), 0); lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0); }
  lv_obj_t* l = lbl(b, name, sel ? 0xffffff : 0); lv_label_set_long_mode(l, LV_LABEL_LONG_DOT); lv_obj_set_width(l, 58); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, (void*)ud); return b;
}
static void ofile(const String& n) { launch(ftype(n), n); }
static lv_obj_t* fic(lv_obj_t* p, int a) { return icon(p, a, 24); }
static void er() {
  lv_obj_clean(erc); static const char* P[] = {"Máy tính của tôi", "C:\\Documents and Settings\\Shiba\\Tài liệu", "D:\\"}; setT(eadr, P[ep]);
  auto hd = [&](const char* t) { lv_obj_t* h = lbl(erc, t, 0x0c327d); lv_obj_set_width(h, lv_pct(100)); };
  auto nv = [](lv_event_t* e) { eh.push_back(ep); ep = (int)(intptr_t)lv_event_get_user_data(e); esel = ""; enew = false; er(); };
  if (ep == 0) {
    hd("Các tệp được lưu trên máy tính này"); lv_obj_t* a = box(erc, 0, 0, 1, 1, 0); lv_obj_del(a);
    lv_obj_t* i1 = box(erc, 0, 0, 24, 24, 0xf4d56a, 3); lv_obj_clear_flag(i1, LV_OBJ_FLAG_CLICKABLE); eitem(erc, i1, "Tài liệu của Shiba", false, nv, 1);
    hd("Ổ đĩa cứng"); lv_obj_t* i2 = box(erc, 0, 0, 24, 24, 0xd5d9e0, 3); lv_obj_clear_flag(i2, LV_OBJ_FLAG_CLICKABLE); eitem(erc, i2, "Ổ đĩa cục bộ (C:)", false, nv, 1);
    hd("Thiết bị có bộ nhớ di động"); lv_obj_t* i3 = box(erc, 0, 0, 24, 24, 0xe6eaf2, 12); lv_obj_clear_flag(i3, LV_OBJ_FLAG_CLICKABLE); eitem(erc, i3, "Ổ đĩa CD (D:)", false, nv, 2);
  } else if (ep == 2) { lv_obj_t* l = lbl(erc, "Hãy chèn đĩa vào ổ đĩa D:."); lv_obj_set_width(l, lv_pct(100)); }
  else {
    if (enew) {
      lv_obj_t* r = flex(erc, lv_pct(100), LV_SIZE_CONTENT, LV_FLEX_FLOW_ROW, 3, 0);
      enm = tarea(r, 100, 22, true, "Tên tệp", [](lv_event_t*) {});
      xbtn(r, TYN[ntype], 52, 22, [](lv_event_t* e) { ntype = (ntype + 1) % 4; setT(lv_obj_get_child(lv_event_get_target(e), 0), TYN[ntype]); });
      xbtn(r, "Tạo", 36, 22, [](lv_event_t*) {
        String x = TEX[ntype], n = lv_textarea_get_text(enm); n.trim(); if (!n.length()) { static const char* D[] = {"Tài liệu mới", "Sổ tính mới", "Ghi chú mới", "chuong-trinh"}; n = D[ntype]; }
        if (n.endsWith("." + x)) n.remove(n.length() - x.length() - 1);
        String created = uniq(n, x);
        wr(created, ntype == 3 ? "# Python\n" : "");
        enew = false; kbShow(false); er();
      });
    }
    scanF();
    if (!fl.size()) { lv_obj_t* l = lbl(erc, "Thư mục này trống."); lv_obj_set_width(l, lv_pct(100)); }
    for (size_t i = 0; i < fl.size(); i++) {
      lv_obj_t* ic = fic(erc, ftype(fl[i])); eitem(erc, ic, fl[i].c_str(), fl[i] == esel, [](lv_event_t* e) {
        size_t i = (size_t)(intptr_t)lv_event_get_user_data(e); if (i >= fl.size()) return;
        if (esel == fl[i]) ofile(fl[i]); else { esel = fl[i]; er(); }
      }, i);
    }
  }
  String d = esel.length() ? "<" + esel + ">" : ep == 1 ? "Tài liệu của Shiba\nThư mục tệp\n" + String(fl.size()) + " tệp" : ep == 2 ? "Ổ đĩa CD (D:)\nTrống" : "Máy tính của tôi\nThư mục hệ thống";
  if (esel.length()) { static const char* TT[] = {"Tài liệu Word", "Trang tính Excel", "Tài liệu văn bản", "Hình ảnh"}; int t = ftype(esel); d = esel + "\n" + (t == WORD ? TT[0] : t == XLS ? TT[1] : t == PAINT ? TT[3] : TT[2]); }
  setT(edl, d.c_str()); lkEn(elk[0], ep == 1); lkEn(elk[1], ep == 1 && esel.length()); lkEn(elk[2], ep == 1 && esel.length());
}
static void exTo(int q) { closePops(); openApp(EXP); eh.clear(); ep = q; esel = ""; enew = false; er(); }
static lv_obj_t* lnk(lv_obj_t* p, const char* t, lv_event_cb_t cb, intptr_t ud = 0) {
  lv_obj_t* l = lbl(p, t, 0x215dc6); lv_obj_set_width(l, 78); lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(l, cb, LV_EVENT_CLICKED, (void*)ud); return l;
}
static void b_exp(lv_obj_t* b) {
  lv_obj_t* r = tbr(b);
  xbtn(r, LV_SYMBOL_LEFT, 22, 20, [](lv_event_t*) { if (eh.size()) { ep = eh.back(); eh.pop_back(); esel = ""; enew = false; er(); } });
  xbtn(r, LV_SYMBOL_UP, 22, 20, [](lv_event_t*) { if (ep) { eh.clear(); ep = 0; esel = ""; enew = false; er(); } });
  lbl(r, "Địa chỉ"); lv_obj_t* a = flex(r, 0, 20, LV_FLEX_FLOW_ROW, 0, 2); lv_obj_set_flex_grow(a, 1); lv_obj_set_style_bg_color(a, C(0xffffff), 0); lv_obj_set_style_bg_opa(a, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(a, 1, 0); lv_obj_set_style_border_color(a, C(0x7f9db9), 0); eadr = lbl(a, ""); lv_label_set_long_mode(eadr, LV_LABEL_LONG_DOT); lv_obj_set_width(eadr, lv_pct(100));
  lv_obj_t* m = flex(b, lv_pct(100), 0, LV_FLEX_FLOW_ROW); lv_obj_set_flex_grow(m, 1); lv_obj_set_flex_align(m, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_t* lp = flex(m, 90, lv_pct(100), LV_FLEX_FLOW_COLUMN, 3, 5); grad(lp, 0x7ba2e7, 0x6375d6); lv_obj_add_flag(lp, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_scroll_dir(lp, LV_DIR_VER);
  lv_obj_set_flex_align(lp, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lbl(lp, "Tác vụ tệp", 0x0c327d);
  elk[0] = lnk(lp, "Tạo tệp mới", [](lv_event_t*) { enew = true; er(); lv_keyboard_set_textarea(kb, enm); kbShow(true); });
  elk[1] = lnk(lp, "Mở tệp", [](lv_event_t*) { if (esel.length()) ofile(esel); });
  elk[2] = lnk(lp, "Xóa tệp", [](lv_event_t*) { if (esel.length() && removeFileWithAlert(esel)) { esel = ""; er(); } });
  lbl(lp, "Nơi khác", 0x0c327d); lnk(lp, "Máy tính của tôi", [](lv_event_t*) { exTo(0); }); lnk(lp, "Tài liệu của Shiba", [](lv_event_t*) { exTo(1); });
  lbl(lp, "Chi tiết", 0x0c327d); edl = lbl(lp, ""); lv_obj_set_width(edl, 78);
  erc = flex(m, 0, lv_pct(100), LV_FLEX_FLOW_ROW_WRAP, 2, 4); lv_obj_set_flex_grow(erc, 1); lv_obj_set_flex_align(erc, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_set_style_bg_color(erc, C(0xffffff), 0); lv_obj_set_style_bg_opa(erc, LV_OPA_COVER, 0); lv_obj_add_flag(erc, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_scroll_dir(erc, LV_DIR_VER);
  er();
}


static void mkwin(int i) {
  bool blenderWindow = i == BLENDER;
  bool blockCraftWindow = i == BC;
  lv_obj_t* w = lv_obj_create(vDk); lv_obj_remove_style_all(w);
  bool fullScreenGame = blenderWindow || blockCraftWindow;
  lv_obj_set_pos(w, fullScreenGame ? 0 : 3, fullScreenGame ? 0 : 3);
  lv_obj_set_size(w, fullScreenGame ? 320 : 314, fullScreenGame ? 240 : 208);
  lv_obj_set_style_bg_color(w, C(fullScreenGame ? 0x202020 : 0x0a46d8), 0);
  lv_obj_set_style_bg_opa(w, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(w, fullScreenGame ? 0 : 8, 0);
  lv_obj_set_style_clip_corner(w, true, 0);
  lv_obj_set_style_pad_all(w, fullScreenGame ? 0 : 3, 0);
  lv_obj_set_flex_flow(w, LV_FLEX_FLOW_COLUMN); lv_obj_clear_flag(w, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(w, LV_OBJ_FLAG_HIDDEN);
  lv_obj_t* t = flex(w, lv_pct(100), 18, LV_FLEX_FLOW_ROW, 3, 1);
  if (fullScreenGame) {
    lv_obj_set_style_bg_color(t, C(0x292929), 0);
    lv_obj_set_style_bg_opa(t, LV_OPA_COVER, 0);
  } else grad(t, 0x3d95ff, 0x0954e0);
  icon(t, i, 13);
  W[i].t = lbl(t, blenderWindow ? "Blender" : blockCraftWindow ? "Block Craft" : AP[i].name,
               fullScreenGame ? 0xf0f0f0 : 0xffffff);
  lv_obj_set_flex_grow(W[i].t, 1);
  lv_label_set_long_mode(W[i].t, LV_LABEL_LONG_DOT);
  int controlCount = fullScreenGame ? 1 : 2;
  for (int k = 0; k < controlCount; k++) {
    lv_obj_t* b = lv_btn_create(t); lv_obj_set_size(b, k == 2 ? 22 : 15, 15); lv_obj_set_style_pad_all(b, 0, 0); lv_obj_set_style_radius(b, 3, 0); lv_obj_set_style_border_width(b, 1, 0);
    lv_obj_set_style_border_color(b, C(0xffffff), 0); lv_obj_set_style_shadow_width(b, 0, 0);
    if (fullScreenGame) {
      lv_obj_set_style_border_color(b, C(0x711f19), 0);
      grad(b, 0xe36a5c, 0xb83c31);
    } else if (k == 1) grad(b, 0xe8836a, 0xc1371a);
    else grad(b, 0x5b92f0, 0x2a63d4);
    const char* controlText = fullScreenGame ? LV_SYMBOL_CLOSE
        : k == 0 ? LV_SYMBOL_MINUS : k == 1 ? LV_SYMBOL_CLOSE : "FS";
    lv_obj_t* controlLabel = lbl(b, controlText, 0xffffff);
    lv_obj_center(controlLabel);
    lv_obj_add_event_cb(b, [](lv_event_t* e) {
      int control = (int)(intptr_t)lv_event_get_user_data(e);
      int app = control / 10;
      int action = control % 10;
      if (action == 0) show(-1);
      else if (action == 1) closeApp(app);
      else bcSetFullscreen(!bcFullscreen);
    }, LV_EVENT_CLICKED, (void*)(intptr_t)(i * 10 + (fullScreenGame ? 1 : k)));
  }
  lv_obj_t* b = flex(w, lv_pct(100), 0, LV_FLEX_FLOW_COLUMN); lv_obj_set_flex_grow(b, 1); lv_obj_set_style_bg_color(b, C(0xece9d8), 0); lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
  if (fullScreenGame) {
    lv_obj_set_style_bg_color(b, C(0x202020), 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
  }
  W[i].w = w; W[i].b = b;
}


static int su = -1; static lv_obj_t *ul, *bal, *pw, *prow, *sunL;
static const char* UN[] = {"Shiba", "Khách"}; static const char* UP[] = {"1234", ""};
static void go(lv_obj_t* v);
static void avatar(lv_obj_t* p, int s) {
  lv_obj_t* a = box(p, 0, 0, s, s, 0xe8a33a, 3); lv_obj_set_style_border_width(a, 1, 0); lv_obj_set_style_border_color(a, C(0xffffff), 0); lv_obj_clear_flag(a, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_clear_flag(box(a, s / 3, s / 6, s / 3, s / 3, 0xffffff, LV_RADIUS_CIRCLE), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_clear_flag(box(a, s / 6, s * 5 / 9, s * 2 / 3, s / 2, 0xffffff, s / 3), LV_OBJ_FLAG_CLICKABLE);
}
static void balloon(bool hint) {
  lv_obj_clean(bal);
  lv_obj_t* l = lbl(bal, hint ? "Gợi ý mật khẩu\nMật khẩu của Shiba là 1234." : "Bạn quên mật khẩu?\nBấm nút \"?\" để xem gợi ý. Hãy nhập lại và kiểm tra chữ hoa, chữ thường.");
  lv_obj_set_width(l, 184); lv_obj_clear_flag(bal, LV_OBJ_FLAG_HIDDEN);
}
static void enter(int i) {
  setT(sunL, UN[i]);
  go(vDk);
  if (previousBootCrashDetected) {
    previousBootCrashDetected = false;
    showErrorDialog(V("Thiết bị khởi động lại sau lỗi hệ thống."));
  }
}
static void login() {
  if (su < 0) return; String p = lv_textarea_get_text(pw);
  if (p == UP[su]) { kbShow(false); enter(su); return; }
  balloon(false); lv_textarea_set_text(pw, "");
  lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, prow); lv_anim_set_values(&a, 0, 5); lv_anim_set_time(&a, 60); lv_anim_set_playback_time(&a, 60); lv_anim_set_repeat_count(&a, 3);
  lv_anim_set_exec_cb(&a, [](void* o, int32_t v) { lv_obj_set_style_translate_x((lv_obj_t*)o, v, 0); }); lv_anim_start(&a);
}
static void ru() {
  kbShow(false); lv_obj_clean(ul); pw = prow = nullptr;
  for (int i = 0; i < 2; i++) {
    bool s = su == i; lv_obj_t* t = flex(ul, 156, s ? 62 : 46, LV_FLEX_FLOW_ROW, 7, 5); lv_obj_set_style_radius(t, 3, 0);
    lv_obj_set_flex_align(t, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    avatar(t, 36);
    if (s) {
      grad(t, 0x1f4fc0, 0x4f7be0); lv_obj_t* c = flex(t, LV_SIZE_CONTENT, LV_SIZE_CONTENT, LV_FLEX_FLOW_COLUMN, 1); lv_obj_set_flex_align(c, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
      lbl(c, UN[i], 0xffffff); lbl(c, "Nhập mật khẩu", 0xffffff);
      prow = flex(c, LV_SIZE_CONTENT, 22, LV_FLEX_FLOW_ROW, 3);
      pw = tarea(prow, 66, 22, true, "", [](lv_event_t*) { login(); }); lv_textarea_set_password_mode(pw, true);
      lv_obj_t* g = xbtn(prow, LV_SYMBOL_RIGHT, 19, 19, [](lv_event_t*) { login(); }); grad(g, 0x6fc86f, 0x2f8a2f); lv_obj_set_style_border_color(g, C(0xffffff), 0);
      lv_obj_t* h = xbtn(prow, "?", 19, 19, [](lv_event_t*) { balloon(true); }); grad(h, 0x6aa6ff, 0x1f55c8); lv_obj_set_style_border_color(h, C(0xffffff), 0);
    } else {
      lbl(t, UN[i], 0xffffff); lv_obj_set_style_bg_color(t, C(0xffffff), LV_STATE_PRESSED); lv_obj_set_style_bg_opa(t, 60, LV_STATE_PRESSED); lv_obj_add_flag(t, LV_OBJ_FLAG_CLICKABLE);
      lv_obj_add_event_cb(t, [](lv_event_t* e) { int i = (int)(intptr_t)lv_event_get_user_data(e); if (UP[i][0] == 0) enter(i); else { su = i; ru(); } }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
    }
  }
}
static void go(lv_obj_t* v) {
  lv_obj_add_flag(vLg, LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(vDk, LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(vOff, LV_OBJ_FLAG_HIDDEN); lv_obj_clear_flag(v, LV_OBJ_FLAG_HIDDEN);
  if (v != vDk) { kbShow(false); opened.clear(); cur = -1; curWin = nullptr; for (int k = 0; k < N; k++) lv_obj_add_flag(W[k].w, LV_OBJ_FLAG_HIDDEN); closePops(); taskbar(); }
  if (v == vLg) { su = -1; ru(); lv_obj_add_flag(bal, LV_OBJ_FLAG_HIDDEN); }
}


static void build_login() {
  vLg = lv_obj_create(lv_scr_act()); lv_obj_remove_style_all(vLg); lv_obj_set_size(vLg, 320, 240); lv_obj_clear_flag(vLg, LV_OBJ_FLAG_SCROLLABLE); grad(vLg, 0x86a9ee, 0x5a7edc);
  box(vLg, 0, 0, 320, 30, 0x00309c); box(vLg, 0, 206, 320, 34, 0x00309c); box(vLg, 0, 206, 320, 2, 0xf39a3c);
  box(vLg, 14, 60, 11, 10, 0xf35325); box(vLg, 26, 60, 11, 10, 0x81bc06); box(vLg, 14, 71, 11, 10, 0x05a6f0); box(vLg, 26, 71, 11, 10, 0xffba08);
  lv_obj_t* l = lbl(vLg, "AI Hoi OS", 0xffffff, F22); lv_obj_set_pos(l, 14, 58);
  l = lbl(vLg, "Để bắt đầu, hãy bấm vào tên người dùng của bạn", 0xffffff); lv_obj_set_width(l, 124); lv_obj_set_pos(l, 14, 92);
  box(vLg, 146, 44, 1, 152, 0xc8d6f5);
  ul = flex(vLg, 156, 150, LV_FLEX_FLOW_COLUMN, 4, 0); lv_obj_set_pos(ul, 158, 44); lv_obj_set_flex_align(ul, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  bal = box(vLg, 108, 126, 198, 56, 0xffffe1, 3); lv_obj_set_style_border_width(bal, 1, 0); lv_obj_set_style_border_color(bal, C(0), 0); lv_obj_set_style_pad_all(bal, 5, 0);
  lv_obj_add_flag(bal, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(bal, [](lv_event_t*) { lv_obj_add_flag(bal, LV_OBJ_FLAG_HIDDEN); }, LV_EVENT_CLICKED, NULL);
  lv_obj_t* b = flex(vLg, LV_SIZE_CONTENT, 20, LV_FLEX_FLOW_ROW, 5, 0); lv_obj_set_pos(b, 8, 212); lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* r = box(b, 0, 0, 18, 18, 0xc1371a, 4); grad(r, 0xf08a6c, 0xc1371a); lv_obj_clear_flag(r, LV_OBJ_FLAG_CLICKABLE); lbl(b, "Tắt máy", 0xffffff);
  lv_obj_add_event_cb(b, [](lv_event_t*) { go(vOff); }, LV_EVENT_CLICKED, NULL);
}

static void build_desktop() {
  vDk = lv_obj_create(lv_scr_act()); lv_obj_remove_style_all(vDk); lv_obj_set_size(vDk, 320, 240); lv_obj_clear_flag(vDk, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(vDk, LV_OBJ_FLAG_HIDDEN);
  static_assert(WALL_W == 320 && WALL_H == 240, "Desktop wallpaper must match the display");
  desktopWallpaperImage.header.cf = LV_IMG_CF_TRUE_COLOR;
  desktopWallpaperImage.header.always_zero = 0;
  desktopWallpaperImage.header.reserved = 0;
  desktopWallpaperImage.header.w = WALL_W;
  desktopWallpaperImage.header.h = WALL_H;
  desktopWallpaperImage.data_size = sizeof(wallpaper);
  desktopWallpaperImage.data = (const uint8_t*)wallpaper;
  lv_obj_t* background = lv_img_create(vDk);
  lv_img_set_src(background, &desktopWallpaperImage);
  lv_obj_set_pos(background, 0, 0);
  lv_obj_clear_flag(background, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* pg = lv_obj_create(vDk); lv_obj_remove_style_all(pg); lv_obj_set_pos(pg, 0, 0); lv_obj_set_size(pg, 320, 200); lv_obj_set_scroll_dir(pg, LV_DIR_HOR); lv_obj_set_scroll_snap_x(pg, LV_SCROLL_SNAP_START);
  lv_obj_set_scrollbar_mode(pg, LV_SCROLLBAR_MODE_OFF); lv_obj_add_flag(pg, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_event_cb(pg, [](lv_event_t*) { closePops(); }, LV_EVENT_PRESSED, NULL);
  lv_obj_t* P[2]; lv_obj_t* dots[2];
  for (int p = 0; p < 2; p++) { P[p] = lv_obj_create(pg); lv_obj_remove_style_all(P[p]); lv_obj_set_size(P[p], 320, 200); lv_obj_set_pos(P[p], p * 320, 0); lv_obj_add_flag(P[p], LV_OBJ_FLAG_SNAPPABLE); lv_obj_clear_flag(P[p], LV_OBJ_FLAG_SCROLLABLE); lv_obj_clear_flag(P[p], LV_OBJ_FLAG_CLICKABLE); }
  int cnt[2] = {0, 0};
  for (int i = 0; i < N; i++) {
    if (AP[i].pg < 0) continue; int p = AP[i].pg, k = cnt[p]++;
    lv_obj_t* b = flex(P[p], 60, 64, LV_FLEX_FLOW_COLUMN, 2, 2); lv_obj_set_pos(b, 4 + (k / 3) * 64, 4 + (k % 3) * 64); lv_obj_set_flex_align(b, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_radius(b, 3, 0); lv_obj_set_style_bg_color(b, C(0x316ac5), LV_STATE_PRESSED); lv_obj_set_style_bg_opa(b, 150, LV_STATE_PRESSED); lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE); lv_obj_clear_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE); icon(b, i, 30);
    lv_obj_t* l = lbl(b, AP[i].name, 0xffffff); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); lv_obj_set_width(l, 60); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_bg_color(l, C(0), 0); lv_obj_set_style_bg_opa(l, 70, 0);
    lv_obj_add_event_cb(b, [](lv_event_t* e) { int a = (int)(intptr_t)lv_event_get_user_data(e); if (a == EXP) exTo(0); else oa(a); }, LV_EVENT_CLICKED, (void*)(intptr_t)i);
  }
  lv_obj_t* pcShortcut = flex(P[1], 60, 64, LV_FLEX_FLOW_COLUMN, 2, 2);
  lv_obj_set_pos(pcShortcut, 132, 132);
  lv_obj_set_flex_align(pcShortcut, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_radius(pcShortcut, 3, 0);
  lv_obj_set_style_bg_color(pcShortcut, C(0x316ac5), LV_STATE_PRESSED);
  lv_obj_set_style_bg_opa(pcShortcut, 150, LV_STATE_PRESSED);
  lv_obj_add_flag(pcShortcut, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* pcIcon = box(pcShortcut, 0, 0, 30, 30, 0x26374a, 4);
  lv_obj_clear_flag(pcIcon, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_center(lbl(pcIcon, "PC", 0xffffff));
  lv_obj_t* pcShortcutLabel = lbl(pcShortcut, "PC Control", 0xffffff);
  lv_obj_set_width(pcShortcutLabel, 60);
  lv_label_set_long_mode(pcShortcutLabel, LV_LABEL_LONG_DOT);
  lv_obj_set_style_text_align(pcShortcutLabel, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(pcShortcut, [](lv_event_t*) { closePops(); pcControlOpen(); }, LV_EVENT_CLICKED, NULL);
  desktopPetImage.header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;
  desktopPetImage.header.always_zero = 0;
  desktopPetImage.header.reserved = 0;
  desktopPetImage.header.w = DOG_W;
  desktopPetImage.header.h = DOG_H;
  desktopPetImage.data_size = sizeof(desktopPetPixels);
  desktopPetImage.data = (const uint8_t*)desktopPetPixels;
  desktopPet = lv_img_create(vDk);
  lv_img_set_src(desktopPet, &desktopPetImage);
  lv_obj_set_pos(desktopPet, 258, 100);
  desktopPetTargetX = 258;
  desktopPetTargetY = 100;
  lv_obj_add_flag(desktopPet, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(desktopPet, petInput, LV_EVENT_PRESSED, NULL);
  lv_obj_add_event_cb(desktopPet, petInput, LV_EVENT_PRESSING, NULL);
  lv_obj_add_event_cb(desktopPet, petInput, LV_EVENT_RELEASED, NULL);
  lv_obj_add_event_cb(desktopPet, petInput, LV_EVENT_PRESS_LOST, NULL);
  lv_obj_add_event_cb(desktopPet, petClick, LV_EVENT_SHORT_CLICKED, NULL);
  lv_obj_add_event_cb(desktopPet, petClick, LV_EVENT_LONG_PRESSED, NULL);
  desktopPetStatus = lbl(vDk, "Doge", 0xffffff);
  lv_obj_set_width(desktopPetStatus, 80);
  lv_label_set_long_mode(desktopPetStatus, LV_LABEL_LONG_DOT);
  positionDesktopPetStatus();
  lv_obj_set_style_bg_color(desktopPetStatus, C(0x28507d), 0);
  lv_obj_set_style_bg_opa(desktopPetStatus, LV_OPA_COVER, 0);
  renderDesktopPet();
  desktopPetTimer = lv_timer_create(tickDesktopPet, 25, NULL);

  lv_obj_t* dr = flex(vDk, 30, 8, LV_FLEX_FLOW_ROW, 6, 0); lv_obj_set_pos(dr, 145, 202); lv_obj_set_flex_align(dr, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  for (int i = 0; i < 2; i++) { dots[i] = box(dr, 0, 0, 5, 5, 0xffffff, LV_RADIUS_CIRCLE); lv_obj_set_style_bg_opa(dots[i], i ? 120 : 255, 0); lv_obj_clear_flag(dots[i], LV_OBJ_FLAG_CLICKABLE); }
  static lv_obj_t* D[2]; D[0] = dots[0]; D[1] = dots[1]; static lv_obj_t* PG; PG = pg;
  lv_obj_add_event_cb(pg, [](lv_event_t*) { int p = lv_obj_get_scroll_x(PG) >= 160; for (int i = 0; i < 2; i++) lv_obj_set_style_bg_opa(D[i], i == p ? 255 : 120, 0); }, LV_EVENT_SCROLL_END, NULL);

  for (int i = 0; i < N; i++) mkwin(i);
  b_exp(W[EXP].b); b_gem(W[GEM].b); b_web(W[WEB].b); wta = editor(W[WORD].b, WORD); b_xls(W[XLS].b); cta = editor(W[CODE].b, CODE);
  b_bc(W[BC].b); b_calc(W[CALC].b); b_paint(W[PAINT].b); b_ter(W[TER].b);
  b_plant(W[PLANT].b); b_city(W[CITY].b); b_blender(W[BLENDER].b);


  lv_obj_t* taskbarBg = box(vDk, 0, 218, 320, 22, 0x245edb);
  grad(taskbarBg, 0x3f86f2, 0x1d55d0);
  lv_obj_clear_flag(box(taskbarBg, 0, 0, 320, 1, 0x6ba2f5), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_clear_flag(box(taskbarBg, 0, 21, 320, 1, 0x143c9e), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* st = lv_btn_create(taskbarBg);
  lv_obj_set_size(st, 74, 22);
  lv_obj_set_pos(st, -14, 0);
  lv_obj_set_style_radius(st, 11, 0);
  lv_obj_set_style_shadow_width(st, 0, 0);
  lv_obj_set_style_pad_all(st, 0, 0);
  lv_obj_set_style_border_width(st, 1, 0);
  lv_obj_set_style_border_color(st, C(0x9be09b), 0);
  grad(st, 0x63c163, 0x2a7a2a);
  lv_obj_clear_flag(box(st, 16, 1, 52, 1, 0x9be09b), LV_OBJ_FLAG_CLICKABLE);
  static const uint32_t logoColors[] = {0xf35325, 0x81bc06, 0x05a6f0, 0xffba08};
  for (int i = 0; i < 4; i++)
    lv_obj_clear_flag(box(st, 36 + (i % 2) * 6, 4 + (i / 2) * 6, 5, 5, logoColors[i]), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* startLabel = lbl(st, "start", 0xffffff);
  lv_obj_set_pos(startLabel, 54, 3);
  lv_obj_add_event_cb(st, [](lv_event_t*) { bool h = lv_obj_has_flag(sm, LV_OBJ_FLAG_HIDDEN); closePops(); if (h) lv_obj_clear_flag(sm, LV_OBJ_FLAG_HIDDEN); }, LV_EVENT_CLICKED, NULL);
  lv_obj_clear_flag(box(taskbarBg, 63, 3, 1, 16, 0x1941a5), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_clear_flag(box(taskbarBg, 64, 3, 1, 16, 0x6ea0f6), LV_OBJ_FLAG_CLICKABLE);
  pnb = lv_btn_create(taskbarBg);
  lv_obj_set_size(pnb, 22, 18);
  lv_obj_set_pos(pnb, 68, 2);
  lv_obj_set_style_radius(pnb, 3, 0);
  lv_obj_set_style_pad_all(pnb, 0, 0);
  lv_obj_set_style_shadow_width(pnb, 0, 0);
  lv_obj_set_style_border_width(pnb, 1, 0);
  lv_obj_set_style_border_color(pnb, C(0x1941a5), 0);
  grad(pnb, 0x5b9cf7, 0x3173e4);
  lv_obj_t* terminalIcon = icon(pnb, TER, 14);
  lv_obj_center(terminalIcon);
  lv_obj_add_event_cb(pnb, [](lv_event_t*) { if (cur == TER) show(-1); else openApp(TER); }, LV_EVENT_CLICKED, NULL);
  tbs = flex(taskbarBg, 162, 18, LV_FLEX_FLOW_ROW, 3, 0);
  lv_obj_set_pos(tbs, 96, 2);
  lv_obj_add_flag(tbs, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(tbs, LV_DIR_HOR);
  lv_obj_set_scrollbar_mode(tbs, LV_SCROLLBAR_MODE_OFF);
  taskbar();

  lv_obj_t* tray = box(taskbarBg, 262, 0, 58, 22, 0x0f8ee8);
  grad(tray, 0x19a0ee, 0x0b6bd0);
  lv_obj_clear_flag(box(tray, 0, 0, 1, 22, 0x0b3a9e), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_clear_flag(box(tray, 1, 0, 57, 1, 0x4db8f6), LV_OBJ_FLAG_CLICKABLE);
  lv_obj_t* trayClock = lv_btn_create(tray);
  lv_obj_remove_style_all(trayClock);
  lv_obj_set_size(trayClock, 56, 22);
  lv_obj_set_pos(trayClock, 1, 0);
  lbTray = lbl(trayClock, "00:00", 0xffffff, F12);
  lv_obj_set_pos(lbTray, 0, 4);
  lv_obj_set_width(lbTray, 56);
  lv_obj_set_style_text_align(lbTray, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_add_event_cb(trayClock, [](lv_event_t*) {
    bool h = lv_obj_has_flag(fly, LV_OBJ_FLAG_HIDDEN);
    closePops();
    if (h) lv_obj_clear_flag(fly, LV_OBJ_FLAG_HIDDEN);
  }, LV_EVENT_CLICKED, NULL);


  sm = box(vDk, 0, 18, 196, 194, 0xffffff, 5); lv_obj_set_style_border_width(sm, 1, 0); lv_obj_set_style_border_color(sm, C(0x0a3fb8), 0); lv_obj_set_style_clip_corner(sm, true, 0); lv_obj_add_flag(sm, LV_OBJ_FLAG_HIDDEN);
  lv_obj_t* h = box(sm, 0, 0, 194, 26, 0x0a50d0); grad(h, 0x2a6fe0, 0x0a50d0); lv_obj_t* av = box(h, 3, 3, 20, 20, 0xe8a33a, 3); lv_obj_set_style_border_width(av, 1, 0); lv_obj_set_style_border_color(av, C(0xffffff), 0);
  sunL = lbl(h, "Shiba", 0xffffff); lv_obj_set_pos(sunL, 30, 6); box(sm, 118, 26, 76, 144, 0xd3e5fa);
  static const int SL[] = {WEB, WORD, XLS, PAINT, GEM, CODE, TER, BC, PLANT, CITY};
  for (int k = 0; k < 10; k++) {
    lv_obj_t* b = flex(sm, 112, 14, LV_FLEX_FLOW_ROW, 4, 0); lv_obj_set_pos(b, 3, 27 + k * 14); lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_style_bg_color(b, C(0x316ac5), LV_STATE_PRESSED); lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
    icon(b, SL[k], 14); lbl(b, AP[SL[k]].name); lv_obj_add_event_cb(b, [](lv_event_t* e) { oa((int)(intptr_t)lv_event_get_user_data(e)); }, LV_EVENT_CLICKED, (void*)(intptr_t)SL[k]);
  }
  static const char* RT[] = {"Tài liệu của tôi", "Máy tính của tôi", "Cài đặt"};
  for (int k = 0; k < 3; k++) {
    lv_obj_t* l = lbl(sm, RT[k], 0x00136b); lv_label_set_long_mode(l, LV_LABEL_LONG_DOT); lv_obj_set_width(l, 72); lv_obj_set_pos(l, 121, 30 + k * 22 + (k == 2 ? 6 : 0)); lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(l, [](lv_event_t* e) { int k = (int)(intptr_t)lv_event_get_user_data(e); if (k == 0) exTo(1); else if (k == 1) exTo(0); else { closePops(); lv_obj_clear_flag(fly, LV_OBJ_FLAG_HIDDEN); } }, LV_EVENT_CLICKED, (void*)(intptr_t)k);
  }
  lv_obj_t* pcMenuItem = lbl(sm, "PC Control", 0x00136b);
  lv_obj_set_pos(pcMenuItem, 121, 102);
  lv_obj_add_flag(pcMenuItem, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(pcMenuItem, [](lv_event_t*) { closePops(); pcControlOpen(); }, LV_EVENT_CLICKED, NULL);
  lv_obj_t* blenderMenuItem = lbl(sm, "Blender 3D", 0x00136b);
  lv_obj_set_pos(blenderMenuItem, 121, 124);
  lv_obj_add_flag(blenderMenuItem, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(blenderMenuItem, [](lv_event_t*) { closePops(); openApp(BLENDER); }, LV_EVENT_CLICKED, NULL);
  lv_obj_t* sf = box(sm, 0, 170, 194, 22, 0x0a50d0); grad(sf, 0x0a50d0, 0x2a6fe0);
  lv_obj_t* o1 = lbl(sf, "Đăng xuất", 0xffffff); lv_obj_set_pos(o1, 70, 4); lv_obj_add_flag(o1, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(o1, [](lv_event_t*) { go(vLg); }, LV_EVENT_CLICKED, NULL);
  lv_obj_t* o2 = lbl(sf, "Tắt máy", 0xffffff); lv_obj_set_pos(o2, 140, 4); lv_obj_add_flag(o2, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(o2, [](lv_event_t*) { go(vOff); }, LV_EVENT_CLICKED, NULL);


  fly = box(vDk, 112, 26, 208, 208, 0xece9d8); lv_obj_set_style_border_width(fly, 1, 0); lv_obj_set_style_border_color(fly, C(0x003c74), 0); lv_obj_add_flag(fly, LV_OBJ_FLAG_HIDDEN);
  lv_obj_t* fh = box(fly, 0, 0, 206, 44, 0x0954e0); grad(fh, 0x3d95ff, 0x0a46c4); lbBig = lbl(fh, "00:00", 0xffffff, F22); lv_obj_set_pos(lbBig, 8, 2); lbDate = lbl(fh, "", 0xffffff); lv_obj_set_pos(lbDate, 8, 28);
  lv_obj_t* wifiQuickButton = xbtn(fly, "Wi-Fi: chưa kết nối", 190, 20, osWifiOpenPanel);
  lv_obj_set_pos(wifiQuickButton, 8, 47);
  osWifiQuickLabel = lv_obj_get_child(wifiQuickButton, 0);
  lv_obj_set_width(osWifiQuickLabel, 182);
  lv_label_set_long_mode(osWifiQuickLabel, LV_LABEL_LONG_DOT);
  lv_obj_t* l = lbl(fly, "Bluetooth"); lv_obj_set_pos(l, 12, 73); lv_obj_t* bluetoothSwitch = lv_switch_create(fly); lv_obj_set_size(bluetoothSwitch, 30, 15); lv_obj_set_pos(bluetoothSwitch, 164, 71);
  l = lbl(fly, "Độ sáng"); lv_obj_set_pos(l, 12, 94); lv_obj_t* sl = lv_slider_create(fly); lv_obj_set_size(sl, 100, 6); lv_obj_set_pos(sl, 90, 98); lv_slider_set_range(sl, 20, 100); lv_slider_set_value(sl, constrain((int)screenBrightness * 100 / 255, 20, 100), LV_ANIM_OFF);
  lv_obj_add_event_cb(sl, brightnessChanged, LV_EVENT_VALUE_CHANGED, NULL);
  l = lbl(fly, "Âm lượng"); lv_obj_set_pos(l, 12, 112); sl = lv_slider_create(fly); lv_obj_set_size(sl, 100, 6); lv_obj_set_pos(sl, 90, 116); lv_slider_set_value(sl, 60, LV_ANIM_OFF);
  l = lbl(fly, "Màn hình 2.8in · 320×240", 0x444444); lv_obj_set_pos(l, 12, 130);
  l = lbl(fly, "Ngôn ngữ"); lv_obj_set_pos(l, 12, 146);
  lv_obj_t* viButton = xbtn(fly, "VI", 42, 22, languageChanged, 0); lv_obj_set_pos(viButton, 116, 140);
  lv_obj_t* enButton = xbtn(fly, "EN", 42, 22, languageChanged, 1); lv_obj_set_pos(enButton, 164, 140);
  languageButtons[0] = viButton;
  languageButtons[1] = enButton;
  lv_obj_t* selectedLanguage = uiEnglish ? enButton : viButton;
  lv_obj_set_style_bg_color(selectedLanguage, C(0x8db8e8), 0);
  lv_obj_set_style_bg_grad_color(selectedLanguage, C(0x8db8e8), 0);
  languageHint = lbl(fly, "Khởi động lại để áp dụng", 0x555555); lv_obj_set_pos(languageHint, 12, 166);
  l = lbl(fly, "MAC ESP32-S3:", 0x333333); lv_obj_set_pos(l, 8, 185);
  lv_obj_t* s3MacSettingLabel = lbl(fly, WiFi.macAddress().c_str(), 0x174ea6);
  lv_obj_set_pos(s3MacSettingLabel, 91, 185);
  lv_obj_set_width(s3MacSettingLabel, 112);
  lv_label_set_long_mode(s3MacSettingLabel, LV_LABEL_LONG_DOT);

  wifiPanel = box(vDk, 112, 26, 208, 208, 0xece9d8);
  lv_obj_set_style_border_width(wifiPanel, 1, 0);
  lv_obj_set_style_border_color(wifiPanel, C(0x003c74), 0);
  lv_obj_add_flag(wifiPanel, LV_OBJ_FLAG_HIDDEN);
  lv_obj_t* wifiHeader = box(wifiPanel, 0, 0, 206, 23, 0x0954e0);
  grad(wifiHeader, 0x3d95ff, 0x0a46c4);
  lv_obj_t* wifiTitle = lbl(wifiHeader, "Wi-Fi", 0xffffff);
  lv_obj_set_pos(wifiTitle, 7, 4);
  xbtn(wifiHeader, "←", 20, 19, osWifiReturnToQuickSettings);
  lv_obj_set_pos(lv_obj_get_child(wifiHeader, 1), 183, 2);
  osWifiStatusLabel = lbl(wifiPanel, "Wi-Fi: chưa kết nối", 0x225522);
  lv_obj_set_pos(osWifiStatusLabel, 7, 26);
  lv_obj_set_width(osWifiStatusLabel, 192);
  lv_label_set_long_mode(osWifiStatusLabel, LV_LABEL_LONG_DOT);
  lv_obj_t* wifiScanButton = xbtn(wifiPanel, "Quét lại", 68, 20, osWifiStartScan);
  lv_obj_set_pos(wifiScanButton, 7, 44);
  osWifiNetworkList = lv_obj_create(wifiPanel);
  lv_obj_set_size(osWifiNetworkList, 192, 52);
  lv_obj_set_pos(osWifiNetworkList, 7, 67);
  lv_obj_set_style_bg_color(osWifiNetworkList, C(0xffffff), 0);
  lv_obj_set_style_bg_opa(osWifiNetworkList, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(osWifiNetworkList, 1, 0);
  lv_obj_set_style_border_color(osWifiNetworkList, C(0xaca899), 0);
  lv_obj_set_style_pad_all(osWifiNetworkList, 2, 0);
  lv_obj_set_style_pad_row(osWifiNetworkList, 1, 0);
  lv_obj_set_flex_flow(osWifiNetworkList, LV_FLEX_FLOW_COLUMN);
  lv_obj_add_flag(osWifiNetworkList, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scroll_dir(osWifiNetworkList, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(osWifiNetworkList, LV_SCROLLBAR_MODE_AUTO);
  lbl(wifiPanel, "Mật khẩu Wi-Fi", 0x333333);
  lv_obj_set_pos(lv_obj_get_child(wifiPanel, 4), 7, 120);
  osWifiPasswordInput = tarea(wifiPanel, 192, 22, true, "Mật khẩu mạng");
  lv_obj_set_pos(osWifiPasswordInput, 7, 134);
  lv_textarea_set_max_length(osWifiPasswordInput, 63);
  lv_textarea_set_password_mode(osWifiPasswordInput, true);
  xbtn(wifiPanel, "Kết nối", 60, 22, osWifiConnect);
  lv_obj_set_pos(lv_obj_get_child(wifiPanel, 6), 7, 160);
  xbtn(wifiPanel, "Ngắt kết nối", 76, 22, osWifiDisconnect);
  lv_obj_set_pos(lv_obj_get_child(wifiPanel, 7), 72, 160);
  xbtn(wifiPanel, "Quay lại", 54, 22, osWifiReturnToQuickSettings);
  lv_obj_set_pos(lv_obj_get_child(wifiPanel, 8), 152, 160);
  osWifiRefreshQuickStatus();
  osWifiSetStatus(WiFi.status() == WL_CONNECTED
      ? osWifiConnectedStatus(WiFi.SSID()) : String("Wi-Fi: chưa kết nối"));

  lv_timer_create(tickClock, 1000, NULL); tickClock(NULL);
  buildSystemAlerts();
}
static void build_off() {
  vOff = lv_obj_create(lv_scr_act()); lv_obj_remove_style_all(vOff); lv_obj_set_size(vOff, 320, 240); lv_obj_set_style_bg_color(vOff, C(0), 0); lv_obj_set_style_bg_opa(vOff, LV_OPA_COVER, 0);
  lv_obj_add_flag(vOff, LV_OBJ_FLAG_HIDDEN); lv_obj_center(lbl(vOff, "Máy đã tắt. Bấm để bật lại.", 0x99aaaa)); lv_obj_add_event_cb(vOff, [](lv_event_t*) { go(vLg); }, LV_EVENT_CLICKED, NULL);
}

static void showBootError(const char* message) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(8, 80);
  tft.print("Boot error");
  tft.setTextSize(1);
  tft.setCursor(8, 112);
  tft.print(message);
}

void setup() {
  Serial.begin(115200);
  esp_reset_reason_t resetReason = esp_reset_reason();
  previousBootCrashDetected =
      resetReason == ESP_RST_PANIC || resetReason == ESP_RST_INT_WDT ||
      resetReason == ESP_RST_TASK_WDT || resetReason == ESP_RST_WDT ||
      resetReason == ESP_RST_BROWNOUT;
  esp_err_t nvsInitResult = nvs_flash_init();
  if (nvsInitResult != ESP_OK) {
    Serial.printf("NVS initialization failed: %s (%d)\n",
                  esp_err_to_name(nvsInitResult), (int)nvsInitResult);
  }
  if (!WiFi.mode(WIFI_STA)) {
    Serial.println("ESP-NOW could not start: station mode unavailable");
  } else {
    plantQueue = xQueueCreate(1, sizeof(PlantReading));
    if (!plantQueue) {
      Serial.println("Plant sensor queue could not be created");
    } else if (esp_now_init() != ESP_OK) {
      Serial.println("ESP-NOW initialization failed");
    } else if (esp_now_register_recv_cb(plantEspNowReceive) != ESP_OK) {
      Serial.println("ESP-NOW receive callback registration failed");
    } else {
      plantEspNowReady = true;
      Serial.printf("ESP32-S3 station MAC: %s\n", WiFi.macAddress().c_str());
    }
  }
  if (nvsInitResult != ESP_OK || !osPrefs.begin("os", false)) {
    Serial.println("OS settings could not be opened");
  } else {
    osPrefsReady = true;
    uiEnglish = osPrefs.getBool("english", false);
    uint8_t brightnessPercent = constrain((int)osPrefs.getUChar("brightness", 100), 20, 100);
    screenBrightness = brightnessPercent * 255 / 100;
  }
  tftSPI.begin(TFT_SCK, -1, TFT_MOSI, TFT_CS);
  tft.init(240, 320, SPI_MODE3);
  tft.setSPISpeed(40000000);
  tft.setRotation(1);
  tft.invertDisplay(false);
  tft.fillScreen(ST77XX_BLACK);
  SPI.begin(T_CLK, T_DO, T_DIN, T_CS);
  ts.begin();
  ts.setRotation(0);
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS could not be mounted");
    showBootError("LittleFS mount failed");
    while (true) delay(1000);
  }
  loadDesktopPet();
  if (nvsInitResult != ESP_OK || !gmPrefs.begin("gemini", false)) {
    Serial.println("Gemini settings could not be opened");
  } else {
    gmPrefsReady = true;
    gmSsid = gmPrefs.getString("ssid", "");
    gmWifiPass = gmPrefs.getString("wpass", "");
    gmApiKey = gmPrefs.getString("apikey", "");
    if (!gmApiKey.length()) gmApiKey = AI_HOI_GEMINI_API_KEY;
  }
  if (nvsInitResult == ESP_OK && wifiPrefs.begin("wifi", false)) {
    wifiPrefsReady = true;
  } else {
    Serial.println("Wi-Fi settings could not be opened");
  }
  wifiLoadCredentials();
  WiFi.setAutoReconnect(true);
  if (wifiSsid.length()) osWifiBeginConnection(wifiSsid, wifiPassword, false);
  seed();
  if (!loadTouchCalibration()) calibrateTouch();
  struct tm t = {}; strptime(__DATE__ " " __TIME__, "%b %d %Y %H:%M:%S", &t); baseT = mktime(&t); baseMs = millis();

  lv_init();
  initVietnameseFonts();
  if (!lv_timer_create(plantUiTick, 500, NULL))
    Serial.println("Plant sensor UI timer could not be created");
  gmEvents = xQueueCreate(4, sizeof(GeminiEvent*));
  if (!gmEvents) Serial.println("Gemini event queue could not be created");
  lv_timer_create(gmUiTick, 100, NULL);
  if (!lv_timer_create(osWifiUiTick, 100, NULL))
    Serial.println("Wi-Fi UI timer could not be created");
  googleEvents = xQueueCreate(2, sizeof(GoogleSearchEvent*));
  if (!googleEvents) Serial.println("Google search event queue could not be created");
  if (!lv_timer_create(googleUiTick, 100, NULL)) Serial.println("Google search UI timer could not be created");
  const size_t n = 320 * 16;
  lv_color_t* b1 = (lv_color_t*)heap_caps_malloc(n * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  lv_color_t* b2 = (lv_color_t*)heap_caps_malloc(n * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  if (!b1 || !b2) {
    Serial.println("LVGL display buffers could not be allocated");
    if (b1) heap_caps_free(b1);
    if (b2) heap_caps_free(b2);
    showBootError("Not enough display RAM");
    while (true) delay(1000);
  }
  lv_disp_draw_buf_init(&dbuf, b1, b2, n);
  lv_disp_drv_init(&ddrv); ddrv.hor_res = 320; ddrv.ver_res = 240; ddrv.flush_cb = flush_cb; ddrv.draw_buf = &dbuf; lv_disp_drv_register(&ddrv);
  lv_indev_drv_init(&idrv); idrv.type = LV_INDEV_TYPE_POINTER; idrv.read_cb = touch_cb; lv_indev_drv_register(&idrv);

  lv_obj_t* scr = lv_scr_act(); lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
  build_login(); build_desktop(); pcControlInitialize(lv_scr_act()); build_off();
  kb = lv_keyboard_create(lv_layer_top()); lv_obj_set_size(kb, 320, 108); lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0); lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_event_cb(kb, kb_ev, LV_EVENT_ALL, NULL);
  go(vLg);
}
void loop() { pcControlTick(); lv_timer_handler(); delay(5); }