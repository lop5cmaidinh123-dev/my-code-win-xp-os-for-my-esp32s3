#include "city_game.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <esp_heap_caps.h>

namespace {

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

constexpr int kTileSize = 32;
constexpr int kWorldTop = 19;
constexpr int kWorldBottom = 137;
constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.28318531f;
constexpr float kNearPlane = 4.0f;
constexpr float kPitch = 0.14f;
constexpr float kFocal = 210.0f;
constexpr float kCenterY = 64.0f;
constexpr float kFogStart = 120.0f;
constexpr float kFogEnd = 370.0f;
constexpr float kFogScale = 32.0f / (kFogEnd - kFogStart);
constexpr float kDepthScale = 65535.0f * kNearPlane;
constexpr float kHalf = 13.5f;
constexpr int kTexSize = 32;
constexpr int kTexPixels = kTexSize * kTexSize;
constexpr uint16_t kFog = rgb(255, 140, 150);
constexpr uint32_t kMask = 0x07E0F81Fu;
constexpr uint32_t kFogSpread = ((uint32_t)kFog | ((uint32_t)kFog << 16)) & kMask;

enum TexId {
  T_GRASS0, T_GRASS1, T_ASPHALT, T_ROAD_V, T_ROAD_H, T_SIDEWALK, T_SAND, T_WATER,
  T_FACADE0, T_FACADE1, T_FACADE2, T_FACADE3, T_FACADE4, T_FACADE5,
  T_ROOF, T_SHOP0, T_SHOP1, T_SIGN, T_PALM,
  T_CAR_SIDE, T_CAR_FRONT, T_CAR_BACK, T_POL_SIDE, T_POL_FRONT, T_POL_BACK,
  T_GLASS, T_SHIRT, T_RING_G, T_RING_Y, T_RING_P, T_COUNT
};

struct Point { float x; float y; };
struct WV { float x, y, z, u, v; };
struct CV { float r, v, z, tu, tv; };
struct SV { float x, y, iz, uz, vz; };
struct BoxStyle {
  const uint16_t* side;
  const uint16_t* front;
  const uint16_t* back;
  const uint16_t* top;
  uint16_t flat;
  uint16_t topFlat;
  float vRep;
};

uint16_t* pixels;
uint16_t* depthBuffer;
uint16_t* texMem;
size_t depthBufferPixels;
uint16_t screenWidth;
uint16_t screenHeight;
bool started;
bool inCar;
bool missionActive;
uint8_t missionStep;
uint8_t missionNumber;
uint8_t wanted;
uint8_t health;
int money;
int direction = -1;
Point player;
Point car;
Point police;
Point mission;
Point pickups[3];
float viewAngle;
float cameraX, cameraY, cameraZ;
float cameraDirX, cameraDirY, cameraRightX, cameraRightY;
float cameraCosPitch, cameraSinPitch;
uint32_t lastTick;
uint32_t animMs;
uint32_t nextDamageAt;
uint32_t escapeSince;

// ---------------------------------------------------------------- font
const uint8_t kDigits[10][5] = {
    {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7},
    {5, 5, 7, 1, 1}, {7, 4, 7, 1, 7}, {7, 4, 7, 5, 7}, {7, 1, 1, 1, 1},
    {7, 5, 7, 5, 7}, {7, 5, 7, 1, 7}};
const uint8_t kLetters[26][5] = {
    {2, 5, 7, 5, 5}, {6, 5, 6, 5, 6}, {3, 4, 4, 4, 3}, {6, 5, 5, 5, 6},
    {7, 4, 6, 4, 7}, {7, 4, 6, 4, 4}, {3, 4, 5, 5, 3}, {5, 5, 7, 5, 5},
    {7, 2, 2, 2, 7}, {1, 1, 1, 5, 2}, {5, 5, 6, 5, 5}, {4, 4, 4, 4, 7},
    {5, 7, 7, 5, 5}, {5, 7, 7, 7, 5}, {2, 5, 5, 5, 2}, {6, 5, 6, 4, 4},
    {2, 5, 5, 3, 1}, {6, 5, 6, 5, 5}, {3, 4, 2, 1, 6}, {7, 2, 2, 2, 2},
    {5, 5, 5, 5, 7}, {5, 5, 5, 5, 2}, {5, 5, 7, 7, 5}, {5, 5, 2, 5, 5},
    {5, 5, 2, 2, 2}, {7, 1, 2, 4, 7}};

uint32_t tileHash(int x, int y) {
  uint32_t h = (uint32_t)x * 0x9E3779B1u ^ (uint32_t)y * 0x85EBCA77u;
  h ^= h >> 16;
  h *= 0x7FEB352Du;
  h ^= h >> 15;
  return h;
}

uint32_t hash3(int x, int y, int s) {
  uint32_t h = (uint32_t)x * 0x9E3779B1u ^ (uint32_t)y * 0x85EBCA77u ^
               (uint32_t)s * 0xC2B2AE3Du;
  h ^= h >> 15;
  h *= 0x2C1B3C6Du;
  h ^= h >> 12;
  h *= 0x297A2D39u;
  h ^= h >> 15;
  return h;
}

int floorMod(int value, int divisor) {
  int result = value % divisor;
  return result < 0 ? result + divisor : result;
}

inline int cl(int v) { return v < 12 ? 12 : (v > 255 ? 255 : v); }
inline uint16_t col(int r, int g, int b) {
  return rgb((uint8_t)cl(r), (uint8_t)cl(g), (uint8_t)cl(b));
}
uint16_t mix(int r0, int g0, int b0, int r1, int g1, int b1, float t) {
  return col(r0 + (int)((r1 - r0) * t), g0 + (int)((g1 - g0) * t),
             b0 + (int)((b1 - b0) * t));
}

void pixel(int x, int y, uint16_t color) {
  if (!pixels || x < 0 || y < 0 || x >= screenWidth || y >= screenHeight) return;
  pixels[(size_t)y * screenWidth + x] = color;
}

void fillRect(int x, int y, int width, int height, uint16_t color) {
  if (!pixels || width <= 0 || height <= 0) return;
  int x0 = max(0, x);
  int y0 = max(0, y);
  int x1 = min((int)screenWidth, x + width);
  int y1 = min((int)screenHeight, y + height);
  for (int py = y0; py < y1; ++py) {
    uint16_t* row = pixels + (size_t)py * screenWidth;
    for (int px = x0; px < x1; ++px) row[px] = color;
  }
}

void fillDisc(int cx, int cy, int r, uint16_t c) {
  for (int dy = -r; dy <= r; ++dy) {
    int w = (int)sqrtf((float)(r * r - dy * dy));
    fillRect(cx - w, cy + dy, 2 * w + 1, 1, c);
  }
}

const uint8_t* glyph(char c) {
  if (c >= '0' && c <= '9') return kDigits[c - '0'];
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
  if (c >= 'A' && c <= 'Z') return kLetters[c - 'A'];
  static const uint8_t dollar[5] = {7, 6, 7, 3, 7};
  static const uint8_t colon[5] = {0, 2, 0, 2, 0};
  static const uint8_t dash[5] = {0, 0, 7, 0, 0};
  static const uint8_t bang[5] = {2, 2, 2, 0, 2};
  static const uint8_t hash[5] = {5, 7, 5, 7, 5};
  static const uint8_t percent[5] = {5, 1, 2, 4, 5};
  static const uint8_t dot[5] = {0, 0, 0, 0, 2};
  switch (c) {
    case '$': return dollar;
    case ':': return colon;
    case '-': return dash;
    case '!': return bang;
    case '#': return hash;
    case '%': return percent;
    case '.': return dot;
    default: return nullptr;
  }
}

void drawText(int x, int y, const char* text, uint16_t color, int scale = 1) {
  if (!text) return;
  int cursor = x;
  for (const char* c = text; *c; ++c) {
    if (*c != ' ') {
      const uint8_t* rows = glyph(*c);
      if (rows) {
        for (int row = 0; row < 5; ++row)
          for (int colm = 0; colm < 3; ++colm)
            if (rows[row] & (1u << (2 - colm)))
              fillRect(cursor + colm * scale, y + row * scale, scale, scale, color);
      }
    }
    cursor += 4 * scale;
  }
}

void drawTextShadow(int x, int y, const char* text, uint16_t color) {
  drawText(x + 1, y + 1, text, rgb(30, 0, 50));
  drawText(x, y, text, color);
}

// ---------------------------------------------------------------- textures
uint16_t* tex(int id) { return texMem + id * kTexPixels; }

inline void tput(uint16_t* t, int x, int y, uint16_t c) {
  if ((unsigned)x < 32u && (unsigned)y < 32u) t[(y << 5) | x] = c;
}

void trect(uint16_t* t, int x, int y, int w, int h, uint16_t c) {
  for (int j = 0; j < h; ++j)
    for (int i = 0; i < w; ++i) tput(t, x + i, y + j, c);
}

void genNoise(uint16_t* t, int r, int g, int b, int amp, int seed) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      int n = (int)(hash3(x, y, seed) % (uint32_t)(2 * amp + 1)) - amp;
      tput(t, x, y, col(r + n, g + n, b + n));
    }
}

void genGrass(int id, int seed) {
  uint16_t* t = tex(id);
  genNoise(t, 48, 150, 72, 10, seed);
  for (int i = 0; i < 70; ++i) {
    uint32_t h = hash3(i, seed, 77);
    int x = h & 31, y = (h >> 5) & 31;
    bool dark = (h >> 10) & 1;
    tput(t, x, y, dark ? col(30, 110, 60) : col(120, 210, 95));
    if (!dark) tput(t, x, y + 1, col(30, 120, 60));
  }
  for (int i = 0; i < 3; ++i) {
    uint32_t h = hash3(i, seed, 99);
    tput(t, h & 31, (h >> 5) & 31, (i & 1) ? col(255, 90, 170) : col(255, 232, 90));
  }
}

void genRoad(uint16_t* t, bool vertical) {
  genNoise(t, 66, 64, 80, 6, 11);
  for (int s = 0; s < 28; ++s) {
    uint32_t h = hash3(s, 5, 21);
    tput(t, h & 31, (h >> 5) & 31, ((h >> 12) & 1) ? col(96, 94, 112) : col(48, 46, 60));
  }
  for (int a = 0; a < 32; ++a) {
    bool dash = (a & 15) < 10;
    auto put = [&](int ac, uint16_t c) {
      if (vertical) tput(t, ac, a, c);
      else tput(t, a, ac, c);
    };
    put(1, col(225, 225, 232));
    put(30, col(225, 225, 232));
    if (dash) {
      put(15, col(255, 200, 40));
      put(16, col(255, 200, 40));
    }
  }
}

void genSidewalk(uint16_t* t) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      int n = (int)(hash3(x, y, 8) % 7) - 3;
      int tint = (((x >> 4) ^ (y >> 4)) & 1) ? 8 : 0;
      if ((x & 15) == 0 || (y & 15) == 0) tput(t, x, y, col(150, 144, 168));
      else tput(t, x, y, col(196 + n + tint, 190 + n + tint, 210 + n + tint));
    }
}

void genSand(uint16_t* t) {
  genNoise(t, 238, 214, 160, 9, 13);
  for (int i = 0; i < 6; ++i) {
    uint32_t h = hash3(i, 3, 5);
    tput(t, h & 31, (h >> 5) & 31, col(255, 240, 215));
  }
}

void genWater(uint16_t* t) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      float a = x * kTwoPi / 32.0f, b = y * kTwoPi / 32.0f;
      float w = 0.5f * sinf(2.0f * a + 1.5f * sinf(b)) + 0.5f * sinf(2.0f * b + a);
      uint16_t c = col(20, 120 + (int)(w * 26), 205 + (int)(w * 30));
      if (w > 0.8f) c = col(160, 240, 255);
      tput(t, x, y, c);
    }
}

void genFacade(int id, int wr, int wg, int wb, int seed) {
  uint16_t* t = tex(id);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      int n = (int)(hash3(x, y, seed) % 9) - 4;
      tput(t, x, y, col(wr + n, wg + n, wb + n));
    }
  for (int x = 0; x < 32; ++x) {
    tput(t, x, 0, col(wr + 40, wg + 40, wb + 40));
    tput(t, x, 15, col(wr + 40, wg + 40, wb + 40));
    tput(t, x, 16, col(wr - 50, wg - 50, wb - 50));
    tput(t, x, 31, col(wr - 50, wg - 50, wb - 50));
  }
  for (int f = 0; f < 2; ++f)
    for (int i = 0; i < 4; ++i) {
      int wx = 2 + i * 8, wy = f * 16 + 4;
      bool lit = hash3(i, f, seed) % 4 == 0;
      trect(t, wx - 1, wy - 1, 7, 10, col(wr - 90, wg - 90, wb - 90));
      for (int yy = 0; yy < 8; ++yy)
        for (int xx = 0; xx < 5; ++xx) {
          uint16_t c;
          if (lit) c = (yy < 2) ? col(255, 240, 170) : col(255, 205, 90);
          else {
            c = col(34 + yy * 4, 48 + yy * 5, 112 + yy * 6);
            if (xx + yy == 4 || xx + yy == 5) c = col(120, 170, 235);
          }
          tput(t, wx + xx, wy + yy, c);
        }
    }
}

void genRoof(uint16_t* t) {
  genNoise(t, 96, 92, 108, 8, 5);
  for (int i = 0; i < 32; ++i) {
    tput(t, i, 0, col(60, 56, 74)); tput(t, i, 31, col(60, 56, 74));
    tput(t, 0, i, col(60, 56, 74)); tput(t, 31, i, col(60, 56, 74));
  }
  trect(t, 8, 8, 12, 9, col(150, 150, 165));
  trect(t, 8, 8, 12, 2, col(185, 185, 200));
  for (int i = 0; i < 4; ++i) trect(t, 10 + i * 3, 11, 1, 5, col(100, 100, 115));
  trect(t, 22, 20, 6, 6, col(120, 118, 134));
}

void genShop(int id, uint16_t a1, uint16_t a2) {
  uint16_t* t = tex(id);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c;
      if (y < 8) c = ((x >> 2) & 1) ? a1 : a2;
      else if (y == 8) c = ((x & 3) < 2) ? (((x >> 2) & 1) ? a1 : a2) : col(40, 20, 70);
      else if (y < 11) c = col(40, 16, 70);
      else if (y < 28) {
        int g = y - 11;
        c = col(26 + g, 34 + g * 2, 84 + g * 3);
        if (((x + y) % 11) == 0) c = col(130, 170, 230);
        if (y == 13) c = col(60, 240, 255);
      } else c = col(52, 24, 86);
      tput(t, x, y, c);
    }
  trect(t, 11, 14, 10, 18, col(255, 200, 90));
  trect(t, 12, 15, 8, 17, col(70, 110, 170));
  trect(t, 15, 15, 2, 17, col(255, 200, 90));
}

void genSign(uint16_t* t) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c = col(22, 6, 46);
      if (x < 2 || x > 29 || y < 2 || y > 29) c = col(255, 60, 160);
      else if (x == 2 || x == 29 || y == 2 || y == 29) c = col(255, 170, 215);
      tput(t, x, y, c);
    }
  trect(t, 6, 8, 18, 2, col(60, 240, 255));
  trect(t, 6, 13, 12, 2, col(255, 230, 90));
  trect(t, 6, 18, 20, 2, col(60, 240, 255));
  trect(t, 6, 23, 9, 2, col(255, 60, 160));
}

void genPalm(uint16_t* t) {
  for (int i = 0; i < kTexPixels; ++i) t[i] = 0;
  const int topY = 12;
  int topX = 16;
  for (int y = 31; y >= topY; --y) {
    float k = (31 - y) / 19.0f;
    int cx = 16 + (int)(3.0f * sinf(k * 2.2f));
    if (y == topY) topX = cx;
    uint16_t c = ((y & 3) == 0) ? col(110, 70, 40) : col(165, 112, 62);
    tput(t, cx - 1, y, c);
    tput(t, cx, y, c);
    if (y > 24) tput(t, cx + 1, y, col(110, 70, 40));
  }
  for (int k = 0; k <= 8; ++k) {
    float a = kPi * k / 8.0f;
    float dx = cosf(a), up = sinf(a);
    for (int s = 0; s <= 50; ++s) {
      float tt = s / 50.0f;
      int x = topX + (int)(dx * 14.0f * tt);
      int y = topY - (int)(up * 7.0f * tt) + (int)(12.0f * tt * tt);
      uint16_t c = mix(110, 220, 100, 28, 135, 60, tt);
      tput(t, x, y, c);
      tput(t, x, y + 1, mix(70, 170, 80, 24, 110, 50, tt));
      if ((s & 3) == 0) {
        tput(t, x, y - 1, col(40, 150, 70));
        tput(t, x, y + 2, col(40, 150, 70));
      }
    }
  }
  trect(t, topX - 2, topY + 1, 2, 2, col(120, 70, 30));
  trect(t, topX + 1, topY + 2, 2, 2, col(120, 70, 30));
}

void genCarSide(int id, int br, int bg, int bb, bool policeCar) {
  uint16_t* t = tex(id);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c = col(br, bg, bb);
      if (policeCar) c = (y < 15) ? col(240, 240, 248) : col(30, 70, 200);
      if (y < 2) c = col(br + 40, bg + 40, bb + 40);
      if (!policeCar && y == 12) c = col(230, 230, 240);
      if (policeCar && y >= 16 && y <= 18 && (x & 3) < 3 && x > 6 && x < 26) c = col(250, 250, 255);
      if (y >= 22 && y < 26) c = col(br / 3, bg / 3, bb / 3);
      if (x >= 29 && y >= 8 && y <= 12) c = col(255, 240, 170);
      if (x <= 2 && y >= 8 && y <= 12) c = col(230, 30, 50);
      for (int w = 0; w < 2; ++w) {
        int wx = w ? 24 : 7, wy = 26;
        int dx = x - wx, dy = y - wy;
        int d2 = dx * dx + dy * dy;
        if (y >= 19 && d2 <= 49) c = col(14, 12, 20);
        if (d2 <= 25) c = col(32, 32, 38);
        if (d2 <= 4) c = col(195, 195, 210);
      }
      tput(t, x, y, c);
    }
}

void genCarEnd(int id, int br, int bg, int bb, bool policeCar, bool front) {
  uint16_t* t = tex(id);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c = col(br, bg, bb);
      if (policeCar) c = (y < 15) ? col(240, 240, 248) : col(30, 70, 200);
      if (y >= 22 && y < 27) c = col(212, 212, 226);
      if (y >= 27) c = col(20, 18, 28);
      tput(t, x, y, c);
    }
  uint16_t lamp = front ? col(255, 245, 190) : col(235, 30, 55);
  trect(t, 3, 8, 9, 5, lamp);
  trect(t, 20, 8, 9, 5, lamp);
  if (front) {
    trect(t, 12, 10, 8, 7, col(30, 28, 40));
    for (int i = 0; i < 4; ++i) trect(t, 12, 11 + i * 2, 8, 1, col(120, 120, 140));
  } else {
    trect(t, 12, 13, 8, 5, col(240, 240, 250));
  }
}

void genGlass(uint16_t* t) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c = col(36 + y, 60 + y, 110 + y);
      if (((x + y) % 14) < 3) c = col(150, 200, 245);
      if (x == 15 || x == 16) c = col(24, 26, 50);
      tput(t, x, y, c);
    }
}

void genShirt(uint16_t* t) {
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      uint16_t c = col(255, 85, 165);
      uint32_t h = hash3(x >> 2, y >> 2, 4) % 4;
      if (h == 0 && (x & 3) < 2 && (y & 3) < 2) c = col(40, 230, 235);
      else if (h == 1 && (x & 3) < 3 && (y & 3) < 2) c = col(255, 232, 90);
      else if (h == 2 && (x & 3) == 1) c = col(30, 170, 90);
      tput(t, x, y, c);
    }
}

void genRing(int id, int r, int g, int b) {
  uint16_t* t = tex(id);
  for (int y = 0; y < 32; ++y)
    for (int x = 0; x < 32; ++x) {
      float dx = x - 15.5f, dy = y - 15.5f;
      float d = sqrtf(dx * dx + dy * dy);
      uint16_t c = 0;
      if (d >= 12.5f && d <= 15.5f) c = col(r, g, b);
      else if (d >= 10.0f && d < 12.5f) c = col(r / 2, g / 2, b / 2);
      tput(t, x, y, c);
    }
}

bool generateTextures() {
  if (texMem) return true;
  const size_t bytes = (size_t)T_COUNT * kTexPixels * sizeof(uint16_t);
  texMem = (uint16_t*)heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!texMem) texMem = (uint16_t*)heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!texMem) return false;
  genGrass(T_GRASS0, 1);
  genGrass(T_GRASS1, 2);
  genNoise(tex(T_ASPHALT), 66, 64, 80, 6, 11);
  genRoad(tex(T_ROAD_V), true);
  genRoad(tex(T_ROAD_H), false);
  genSidewalk(tex(T_SIDEWALK));
  genSand(tex(T_SAND));
  genWater(tex(T_WATER));
  genFacade(T_FACADE0, 255, 120, 175, 21);
  genFacade(T_FACADE1, 70, 205, 210, 22);
  genFacade(T_FACADE2, 250, 235, 205, 23);
  genFacade(T_FACADE3, 130, 100, 215, 24);
  genFacade(T_FACADE4, 255, 190, 95, 25);
  genFacade(T_FACADE5, 120, 230, 170, 26);
  genRoof(tex(T_ROOF));
  genShop(T_SHOP0, rgb(255, 60, 140), rgb(250, 250, 250));
  genShop(T_SHOP1, rgb(0, 200, 230), rgb(250, 250, 250));
  genSign(tex(T_SIGN));
  genPalm(tex(T_PALM));
  genCarSide(T_CAR_SIDE, 255, 70, 150, false);
  genCarEnd(T_CAR_FRONT, 255, 70, 150, false, true);
  genCarEnd(T_CAR_BACK, 255, 70, 150, false, false);
  genCarSide(T_POL_SIDE, 0, 0, 0, true);
  genCarEnd(T_POL_FRONT, 0, 0, 0, true, true);
  genCarEnd(T_POL_BACK, 0, 0, 0, true, false);
  genGlass(tex(T_GLASS));
  genShirt(tex(T_SHIRT));
  genRing(T_RING_G, 80, 255, 140);
  genRing(T_RING_Y, 255, 235, 80);
  genRing(T_RING_P, 255, 60, 160);
  return true;
}

// ---------------------------------------------------------------- world
bool isWater(int tileX) { return tileX <= -4; }

bool isWallTile(int tileX, int tileY) {
  if (isWater(tileX)) return false;
  const int mx = floorMod(tileX, 6);
  const int my = floorMod(tileY, 6);
  if (mx == 2 || my == 2 || mx == 1 || mx == 3 || my == 1 || my == 3)
    return false;
  return (mx == 0 || mx == 4) && (my == 0 || my == 4) &&
         tileHash(tileX, tileY) % 5 != 0;
}

bool isSolid(int tileX, int tileY) {
  return isWater(tileX) || isWallTile(tileX, tileY);
}

bool blockedAt(float x, float y, float radius) {
  return isSolid((int)floorf((x - radius) / kTileSize), (int)floorf((y - radius) / kTileSize)) ||
         isSolid((int)floorf((x + radius) / kTileSize), (int)floorf((y - radius) / kTileSize)) ||
         isSolid((int)floorf((x - radius) / kTileSize), (int)floorf((y + radius) / kTileSize)) ||
         isSolid((int)floorf((x + radius) / kTileSize), (int)floorf((y + radius) / kTileSize));
}

bool hasPalm(int tx, int ty) {
  if (isWater(tx)) return false;
  const int mx = floorMod(tx, 6), my = floorMod(ty, 6);
  if (mx == 2 || my == 2) return false;
  const uint32_t h = tileHash(tx, ty);
  if (tx == -3) return h % 2 == 0;
  return !isWallTile(tx, ty) && h % 5 == 0;
}

// ---------------------------------------------------------------- 3D core
void setupCamera() {
  const float dist = inCar ? 96.0f : 84.0f;
  cameraDirX = cosf(viewAngle);
  cameraDirY = sinf(viewAngle);
  cameraRightX = -cameraDirY;
  cameraRightY = cameraDirX;
  cameraX = player.x - cameraDirX * dist;
  cameraY = player.y - cameraDirY * dist;
  cameraZ = inCar ? 40.0f : 34.0f;
  cameraCosPitch = cosf(kPitch);
  cameraSinPitch = sinf(kPitch);
}

inline WV V(float x, float y, float z, float u, float v) { return WV{x, y, z, u, v}; }

inline CV toView(const WV& p) {
  const float dx = p.x - cameraX, dy = p.y - cameraY, dz = p.z - cameraZ;
  const float fwd = dx * cameraDirX + dy * cameraDirY;
  CV o;
  o.r = dx * cameraRightX + dy * cameraRightY;
  o.v = fwd * cameraSinPitch + dz * cameraCosPitch;
  o.z = fwd * cameraCosPitch - dz * cameraSinPitch;
  o.tu = p.u;
  o.tv = p.v;
  return o;
}

inline uint16_t shadePixel(uint16_t c, int s) {
  uint32_t v = ((uint32_t)c | ((uint32_t)c << 16)) & kMask;
  v = ((v * (uint32_t)s) >> 5) & kMask;
  return (uint16_t)(v | (v >> 16));
}

inline uint16_t fogBlend(uint16_t c, int a) {
  const uint32_t bg = ((uint32_t)c | ((uint32_t)c << 16)) & kMask;
  const uint32_t r = ((((kFogSpread - bg) * (uint32_t)a) >> 5) + bg) & kMask;
  return (uint16_t)(r | (r >> 16));
}

inline void clipSpan(float f, float d, int& kmin, int& kmax) {
  f += 0.0005f;
  if (d > 1e-6f) {
    float k = ceilf(-f / d);
    if (k > 1e5f) k = 1e5f;
    if (k > kmin) kmin = (int)k;
  } else if (d < -1e-6f) {
    float k = floorf(-f / d);
    if (k < -1e5f) k = -1e5f;
    if (k < kmax) kmax = (int)k;
  } else if (f < 0.0f) {
    kmin = 1;
    kmax = 0;
  }
}

void rasterize(const SV& a, const SV& b, const SV& c, const uint16_t* tx,
               uint16_t flat, int shade) {
  const float minX = fminf(a.x, fminf(b.x, c.x));
  const float maxX = fmaxf(a.x, fmaxf(b.x, c.x));
  const float minY = fminf(a.y, fminf(b.y, c.y));
  const float maxY = fmaxf(a.y, fmaxf(b.y, c.y));
  const int x0 = max(0, (int)floorf(fmaxf(minX, -1000.0f)));
  const int x1 = min((int)screenWidth - 1, (int)ceilf(fminf(maxX, 2000.0f)));
  const int y0 = max(kWorldTop, (int)floorf(fmaxf(minY, -1000.0f)));
  const int y1 = min(kWorldBottom, (int)ceilf(fminf(maxY, 2000.0f)));
  if (x0 > x1 || y0 > y1) return;

  const float D = (b.y - c.y) * (a.x - c.x) + (c.x - b.x) * (a.y - c.y);
  if (fabsf(D) < 0.5f) return;
  const float invD = 1.0f / D;
  const float A1 = b.y - c.y, A2 = c.x - b.x;
  const float baryB1 = c.y - a.y, baryB2 = a.x - c.x;
  const float dax = A1 * invD, dbx = baryB1 * invD;
  const float dlcx = -(dax + dbx);
  const float izA = a.iz - c.iz, izB = b.iz - c.iz;
  const float uzA = a.uz - c.uz, uzB = b.uz - c.uz;
  const float vzA = a.vz - c.vz, vzB = b.vz - c.vz;
  const float dIz = dax * izA + dbx * izB;
  const float dUz = dax * uzA + dbx * uzB;
  const float dVz = dax * vzA + dbx * vzB;

  for (int y = y0; y <= y1; ++y) {
    const float px = x0 + 0.5f, py = y + 0.5f;
    const float la = (A1 * (px - c.x) + A2 * (py - c.y)) * invD;
    const float lb = (baryB1 * (px - c.x) + baryB2 * (py - c.y)) * invD;
    const float lc = 1.0f - la - lb;
    int kmin = 0, kmax = x1 - x0;
    clipSpan(la, dax, kmin, kmax);
    clipSpan(lb, dbx, kmin, kmax);
    clipSpan(lc, dlcx, kmin, kmax);
    if (kmin > kmax) continue;

    float iz = c.iz + la * izA + lb * izB + kmin * dIz;
    float uz = c.uz + la * uzA + lb * uzB + kmin * dUz;
    float vz = c.vz + la * vzA + lb * vzB + kmin * dVz;
    uint16_t* row = pixels + (size_t)y * screenWidth;
    uint16_t* drow = depthBuffer + (size_t)y * screenWidth;
    for (int x = x0 + kmin; x <= x0 + kmax; ++x, iz += dIz, uz += dUz, vz += dVz) {
      int depth = (int)(iz * kDepthScale);
      if (depth > 65535) depth = 65535;
      if (depth <= (int)drow[x]) continue;
      const float rz = 1.0f / iz;
      uint16_t color;
      if (tx) {
        const int tu = (int)(uz * rz * 32.0f) & 31;
        const int tv = (int)(vz * rz * 32.0f) & 31;
        color = tx[(tv << 5) | tu];
        if (!color) continue;
      } else {
        color = flat;
      }
      drow[x] = (uint16_t)depth;
      if (shade < 32) color = shadePixel(color, shade);
      if (rz > kFogStart) {
        int f = (int)((rz - kFogStart) * kFogScale);
        if (f > 32) f = 32;
        color = fogBlend(color, f);
      }
      row[x] = color;
    }
  }
}

void tri(const WV& a, const WV& b, const WV& c, const uint16_t* tx,
         uint16_t flat, int shade) {
  const CV in[3] = {toView(a), toView(b), toView(c)};
  CV out[5];
  int n = 0;
  for (int i = 0; i < 3; ++i) {
    const CV& p = in[i];
    const CV& q = in[(i + 1) % 3];
    const bool pin = p.z >= kNearPlane, qin = q.z >= kNearPlane;
    if (pin) out[n++] = p;
    if (pin != qin) {
      const float t = (kNearPlane - p.z) / (q.z - p.z);
      CV m;
      m.r = p.r + (q.r - p.r) * t;
      m.v = p.v + (q.v - p.v) * t;
      m.z = kNearPlane;
      m.tu = p.tu + (q.tu - p.tu) * t;
      m.tv = p.tv + (q.tv - p.tv) * t;
      out[n++] = m;
    }
  }
  if (n < 3) return;
  SV s[5];
  for (int i = 0; i < n; ++i) {
    const float iz = 1.0f / out[i].z;
    s[i].x = screenWidth * 0.5f + kFocal * out[i].r * iz;
    s[i].y = kCenterY - kFocal * out[i].v * iz;
    s[i].iz = iz;
    s[i].uz = out[i].tu * iz;
    s[i].vz = out[i].tv * iz;
  }
  rasterize(s[0], s[1], s[2], tx, flat, shade);
  if (n == 4) rasterize(s[0], s[2], s[3], tx, flat, shade);
}

void quad(const WV& a, const WV& b, const WV& c, const WV& d,
          const uint16_t* tx, uint16_t flat, int shade) {
  tri(a, b, c, tx, flat, shade);
  tri(a, c, d, tx, flat, shade);
}

int faceShade(float nx, float ny) {
  int s = 18 + (int)(14.0f * (0.5f + 0.5f * (nx * 0.6f - ny * 0.8f)));
  return s < 12 ? 12 : (s > 32 ? 32 : s);
}

void drawBox(float cx, float cy, float angle, float hl, float hw, float z0,
             float z1, const BoxStyle& s) {
  const float fx = cosf(angle), fy = sinf(angle);
  const float rx = -fy, ry = fx;
  auto P = [&](float sf, float sr, float z, float u, float v) {
    return V(cx + fx * hl * sf + rx * hw * sr, cy + fy * hl * sf + ry * hw * sr, z, u, v);
  };
  const float vr = s.vRep;
  if ((cameraX - (cx + rx * hw)) * rx + (cameraY - (cy + ry * hw)) * ry > 0)
    quad(P(-1, 1, z1, 0, 0), P(1, 1, z1, 1, 0), P(1, 1, z0, 1, vr), P(-1, 1, z0, 0, vr),
         s.side, s.flat, faceShade(rx, ry));
  if ((cameraX - (cx - rx * hw)) * -rx + (cameraY - (cy - ry * hw)) * -ry > 0)
    quad(P(-1, -1, z1, 0, 0), P(1, -1, z1, 1, 0), P(1, -1, z0, 1, vr), P(-1, -1, z0, 0, vr),
         s.side, s.flat, faceShade(-rx, -ry));
  if ((cameraX - (cx + fx * hl)) * fx + (cameraY - (cy + fy * hl)) * fy > 0)
    quad(P(1, -1, z1, 0, 0), P(1, 1, z1, 1, 0), P(1, 1, z0, 1, vr), P(1, -1, z0, 0, vr),
         s.front, s.flat, faceShade(fx, fy));
  if ((cameraX - (cx - fx * hl)) * -fx + (cameraY - (cy - fy * hl)) * -fy > 0)
    quad(P(-1, -1, z1, 0, 0), P(-1, 1, z1, 1, 0), P(-1, 1, z0, 1, vr), P(-1, -1, z0, 0, vr),
         s.back, s.flat, faceShade(-fx, -fy));
  if (cameraZ > z1)
    quad(P(-1, -1, z1, 0, 0), P(1, -1, z1, 1, 0), P(1, 1, z1, 1, 1), P(-1, 1, z1, 0, 1),
         s.top, s.topFlat, 32);
}

void drawShadow(float cx, float cy, float angle, float hl, float hw) {
  const float fx = cosf(angle), fy = sinf(angle);
  const float rx = -fy, ry = fx;
  auto P = [&](float sf, float sr) {
    return V(cx + fx * hl * sf + rx * hw * sr, cy + fy * hl * sf + ry * hw * sr, 0.2f, 0, 0);
  };
  quad(P(-1, -1), P(1, -1), P(1, 1), P(-1, 1), nullptr, rgb(34, 30, 48), 32);
}

// ---------------------------------------------------------------- scene objects
void drawGroundTile(int tx, int ty) {
  const float x = tx * (float)kTileSize, y = ty * (float)kTileSize;
  const float s = (float)kTileSize;
  const int mx = floorMod(tx, 6), my = floorMod(ty, 6);
  float u0 = 0, v0 = 0, u1 = 1, v1 = 1;
  const uint16_t* gt;
  if (isWater(tx)) {
    gt = tex(T_WATER);
    const float t = fmodf(animMs * 0.00004f, 1.0f);
    u0 = 4096.0f + tx + t;
    v0 = 4096.0f + ty + t * 0.5f;
    u1 = u0 + 1.0f;
    v1 = v0 + 1.0f;
  } else if (mx == 2 && my == 2) gt = tex(T_ASPHALT);
  else if (mx == 2) gt = tex(T_ROAD_V);
  else if (my == 2) gt = tex(T_ROAD_H);
  else if (tx == -3) gt = tex(T_SAND);
  else if (mx == 1 || mx == 3 || my == 1 || my == 3) gt = tex(T_SIDEWALK);
  else gt = tex((tileHash(tx, ty) & 1) ? T_GRASS0 : T_GRASS1);
  quad(V(x, y, 0, u0, v0), V(x + s, y, 0, u1, v0), V(x + s, y + s, 0, u1, v1),
       V(x, y + s, 0, u0, v1), gt, 0, 32);
}

void drawBuilding(int tx, int ty, float forward) {
  const uint32_t hash = tileHash(tx, ty);
  const float cx = tx * (float)kTileSize + kTileSize * 0.5f;
  const float cy = ty * (float)kTileSize + kTileSize * 0.5f;
  const float height = 28.0f + (hash % 3) * 28.0f;
  const uint16_t* fac = tex(T_FACADE0 + (int)(hash % 6));
  const BoxStyle st = {fac, fac, fac, tex(T_ROOF), 0, 0, height / 28.0f};
  drawBox(cx, cy, 0.0f, kHalf, kHalf, 0, height, st);

  if (forward > 230.0f) return;
  const uint16_t* shop = tex(((hash >> 4) & 1) ? T_SHOP0 : T_SHOP1);
  const float off = 0.3f;
  const float fxp = cameraX < cx ? cx - kHalf - off : cx + kHalf + off;
  const float fyp = cameraY < cy ? cy - kHalf - off : cy + kHalf + off;
  const float nx = cameraX < cx ? -1.0f : 1.0f;
  const float ny = cameraY < cy ? -1.0f : 1.0f;
  quad(V(fxp, cy - 12, 12, 0, 0), V(fxp, cy + 12, 12, 1, 0), V(fxp, cy + 12, 0, 1, 1),
       V(fxp, cy - 12, 0, 0, 1), shop, 0, faceShade(nx, 0));
  quad(V(cx - 12, fyp, 12, 0, 0), V(cx + 12, fyp, 12, 1, 0), V(cx + 12, fyp, 0, 1, 1),
       V(cx - 12, fyp, 0, 0, 1), shop, 0, faceShade(0, ny));
  if ((hash & 3) == 0) {
    const float sy = cameraY < cy ? cy - kHalf - 0.6f : cy + kHalf + 0.6f;
    quad(V(cx - 9, sy, 25, 0, 0), V(cx + 9, sy, 25, 1, 0), V(cx + 9, sy, 14, 1, 1),
         V(cx - 9, sy, 14, 0, 1), tex(T_SIGN), 0, 32);
  }
}

void drawPalm(float x, float y) {
  const float w = 15.0f, h = 36.0f;
  const float rx = cameraRightX * w, ry = cameraRightY * w;
  const float sway = sinf(animMs * 0.0015f + x * 0.1f) * 2.0f;
  const float sx = cameraRightX * sway, sy = cameraRightY * sway;
  quad(V(x - rx + sx, y - ry + sy, h, 0, 0), V(x + rx + sx, y + ry + sy, h, 1, 0),
       V(x + rx, y + ry, 0, 1, 1), V(x - rx, y - ry, 0, 0, 1), tex(T_PALM), 0, 32);
}

void drawCar(Point p, float angle, bool policeCar) {
  drawShadow(p.x, p.y, angle, 19.0f, 11.0f);
  const BoxStyle body = {tex(policeCar ? T_POL_SIDE : T_CAR_SIDE),
                         tex(policeCar ? T_POL_FRONT : T_CAR_FRONT),
                         tex(policeCar ? T_POL_BACK : T_CAR_BACK), nullptr, 0,
                         policeCar ? rgb(235, 235, 245) : rgb(255, 70, 150), 1.0f};
  drawBox(p.x, p.y, angle, 17.0f, 9.0f, 0, 9, body);
  const float fx = cosf(angle), fy = sinf(angle);
  const float rx = -fy, ry = fx;
  const uint16_t* gl = tex(T_GLASS);
  const BoxStyle cab = {gl, gl, gl, nullptr, 0,
                        policeCar ? rgb(235, 235, 245) : rgb(255, 70, 150), 1.0f};
  drawBox(p.x - fx * 2.0f, p.y - fy * 2.0f, angle, 7.5f, 7.0f, 9, 16, cab);
  if (policeCar) {
    const bool blink = (animMs / 160) & 1;
    const uint16_t red = blink ? rgb(255, 40, 40) : rgb(110, 10, 10);
    const uint16_t blue = blink ? rgb(20, 40, 120) : rgb(40, 120, 255);
    const BoxStyle l1 = {nullptr, nullptr, nullptr, nullptr, red, red, 1.0f};
    const BoxStyle l2 = {nullptr, nullptr, nullptr, nullptr, blue, blue, 1.0f};
    drawBox(p.x - fx * 2.0f + rx * 3.0f, p.y - fy * 2.0f + ry * 3.0f, angle, 1.5f, 2.2f, 16, 18, l1);
    drawBox(p.x - fx * 2.0f - rx * 3.0f, p.y - fy * 2.0f - ry * 3.0f, angle, 1.5f, 2.2f, 16, 18, l2);
  }
}

void drawPerson(Point p, float angle) {
  const float fx = cosf(angle), fy = sinf(angle);
  const float rx = -fy, ry = fx;
  const bool walking = direction == 1 || direction == 2;
  const float phase = animMs * 0.016f;
  const float stride = walking ? sinf(phase) * 1.8f : 0.0f;
  const float bounce = walking ? fabsf(sinf(phase)) * 0.5f : 0.0f;
  drawShadow(p.x, p.y, angle, 6.0f, 6.0f);

  const BoxStyle pants = {nullptr, nullptr, nullptr, nullptr,
                          rgb(44, 34, 86), rgb(58, 42, 100), 1.0f};
  const BoxStyle shoes = {nullptr, nullptr, nullptr, nullptr,
                          rgb(26, 20, 42), rgb(50, 38, 70), 1.0f};
  const uint16_t* shirtTexture = tex(T_SHIRT);
  const BoxStyle shirt = {shirtTexture, shirtTexture, shirtTexture, nullptr,
                          rgb(255, 90, 160), rgb(255, 90, 160), 1.0f};
  const BoxStyle sleeve = {shirtTexture, shirtTexture, shirtTexture, nullptr,
                           rgb(235, 70, 145), rgb(235, 70, 145), 1.0f};
  const BoxStyle skin = {nullptr, nullptr, nullptr, nullptr,
                         rgb(235, 174, 128), rgb(190, 126, 87), 1.0f};
  const BoxStyle hair = {nullptr, nullptr, nullptr, nullptr,
                         rgb(40, 22, 46), rgb(30, 16, 36), 1.0f};
  const BoxStyle belt = {nullptr, nullptr, nullptr, nullptr,
                         rgb(35, 24, 48), rgb(45, 30, 60), 1.0f};
  const BoxStyle sole = {nullptr, nullptr, nullptr, nullptr,
                         rgb(14, 12, 24), rgb(20, 16, 32), 1.0f};
  auto panel = [&](float forward, float side, float z, float halfWidth,
                   float halfHeight, uint16_t color) {
    const float cx = p.x + fx * forward + rx * side;
    const float cy = p.y + fy * forward + ry * side;
    quad(V(cx - rx * halfWidth, cy - ry * halfWidth, z - halfHeight, 0, 0),
         V(cx + rx * halfWidth, cy + ry * halfWidth, z - halfHeight, 1, 0),
         V(cx + rx * halfWidth, cy + ry * halfWidth, z + halfHeight, 1, 1),
         V(cx - rx * halfWidth, cy - ry * halfWidth, z + halfHeight, 0, 1),
         nullptr, color, 32);
  };

  for (int sideIndex = 0; sideIndex < 2; ++sideIndex) {
    const float side = sideIndex == 0 ? -1.0f : 1.0f;
    const float legStride = side * stride;
    const float legX = p.x + fx * legStride + rx * side * 1.7f;
    const float legY = p.y + fy * legStride + ry * side * 1.7f;
    drawBox(legX, legY, angle, 1.25f, 1.35f, 0.3f, 4.5f, pants);
    drawBox(legX + fx * legStride * 0.25f, legY + fy * legStride * 0.25f,
            angle, 1.45f, 1.45f, 4.0f, 8.3f, pants);
    const float footX = legX + fx * (1.1f + legStride * 0.5f);
    const float footY = legY + fy * (1.1f + legStride * 0.5f);
    drawBox(footX, footY, angle,
            1.8f, 1.45f, 0.5f, 2.5f, shoes);
    drawBox(footX, footY, angle, 1.8f, 1.45f, 0.25f, 0.65f, sole);

    const float armSwing = -legStride * 0.7f;
    const float armX = p.x + fx * armSwing + rx * side * 4.7f;
    const float armY = p.y + fy * armSwing + ry * side * 4.7f;
    drawBox(armX, armY, angle, 1.4f, 1.45f, 8.7f + bounce, 14.3f + bounce, sleeve);
    drawBox(armX + fx * armSwing * 0.25f, armY + fy * armSwing * 0.25f,
            angle, 1.05f, 1.05f, 4.4f + bounce, 9.0f + bounce, skin);
    drawBox(armX + fx * armSwing * 0.4f, armY + fy * armSwing * 0.4f,
            angle, 0.75f, 0.85f, 3.0f + bounce, 5.0f + bounce, skin);
  }

  drawBox(p.x, p.y, angle, 2.2f, 3.8f, 7.5f, 8.5f, belt);
  drawBox(p.x, p.y, angle, 2.2f, 3.8f, 8.0f + bounce, 15.0f + bounce, shirt);
  drawBox(p.x, p.y, angle, 0.9f, 1.0f, 14.4f + bounce, 16.0f + bounce, skin);
  drawBox(p.x, p.y, angle, 1.8f, 1.9f, 15.2f + bounce, 19.7f + bounce, skin);

  for (int sideIndex = 0; sideIndex < 2; ++sideIndex) {
    const float side = sideIndex == 0 ? -1.0f : 1.0f;
    drawBox(p.x + rx * side * 2.0f, p.y + ry * side * 2.0f, angle,
            0.45f, 0.48f, 16.3f + bounce, 18.0f + bounce, skin);
    drawBox(p.x + rx * side * 1.62f, p.y + ry * side * 1.62f, angle,
            1.75f, 0.38f, 17.0f + bounce, 19.1f + bounce, hair);
  }
  drawBox(p.x, p.y, angle, 1.9f, 2.0f, 18.3f + bounce, 20.4f + bounce, hair);
  drawBox(p.x + fx * 0.25f, p.y + fy * 0.25f, angle,
          1.0f, 1.15f, 19.5f + bounce, 20.8f + bounce, hair);

  const float detailForward = 2.29f;
  panel(detailForward, 0.0f, 12.1f + bounce, 0.10f, 2.7f, rgb(195, 50, 120));
  panel(detailForward + 0.02f, -1.5f, 12.3f + bounce, 0.58f, 0.72f, rgb(125, 35, 92));
  panel(detailForward + 0.04f, -1.5f, 12.65f + bounce, 0.42f, 0.08f, rgb(255, 170, 205));
  panel(2.28f, 0.0f, 7.9f, 0.55f, 0.35f, rgb(255, 220, 100));

  const float faceForward = 1.96f;
  for (int sideIndex = 0; sideIndex < 2; ++sideIndex) {
    const float side = sideIndex == 0 ? -0.62f : 0.62f;
    panel(faceForward, side, 17.45f + bounce, 0.27f, 0.20f, rgb(250, 245, 225));
    panel(faceForward + 0.03f, side, 17.43f + bounce, 0.10f, 0.15f, rgb(36, 24, 42));
    panel(faceForward, side, 17.92f + bounce, 0.34f, 0.07f, rgb(50, 28, 42));
  }
  panel(faceForward + 0.02f, 0.0f, 16.55f + bounce, 0.32f, 0.07f, rgb(112, 48, 62));
  tri(V(p.x + fx * 1.92f - rx * 0.22f, p.y + fy * 1.92f - ry * 0.22f,
        17.18f + bounce, 0, 0),
      V(p.x + fx * 1.92f + rx * 0.22f, p.y + fy * 1.92f + ry * 0.22f,
        17.18f + bounce, 0, 0),
      V(p.x + fx * 2.18f, p.y + fy * 2.18f, 16.82f + bounce, 0, 0),
      nullptr, rgb(220, 150, 112), 32);
}

void drawMarker(Point p, int ringTex, uint16_t c1, uint16_t c2) {
  const float s = 14.0f;
  quad(V(p.x - s, p.y - s, 0.4f, 0, 0), V(p.x + s, p.y - s, 0.4f, 1, 0),
       V(p.x + s, p.y + s, 0.4f, 1, 1), V(p.x - s, p.y + s, 0.4f, 0, 1),
       tex(ringTex), 0, 32);
  const float t = animMs * 0.004f;
  const float cz = 30.0f + sinf(t * 1.3f) * 2.0f;
  float ex[4], ey[4];
  for (int k = 0; k < 4; ++k) {
    ex[k] = p.x + cosf(t + k * kPi * 0.5f) * 7.0f;
    ey[k] = p.y + sinf(t + k * kPi * 0.5f) * 7.0f;
  }
  for (int k = 0; k < 4; ++k) {
    const int n = (k + 1) & 3;
    const uint16_t c = (k & 1) ? c1 : c2;
    tri(V(p.x, p.y, cz + 12, 0, 0), V(ex[k], ey[k], cz, 0, 0), V(ex[n], ey[n], cz, 0, 0), nullptr, c, 32);
    tri(V(p.x, p.y, cz - 12, 0, 0), V(ex[n], ey[n], cz, 0, 0), V(ex[k], ey[k], cz, 0, 0), nullptr, c, 22);
  }
  const float bw = 1.6f;
  const float rx = cameraRightX * bw, ry = cameraRightY * bw;
  quad(V(p.x - rx, p.y - ry, 80, 0, 0), V(p.x + rx, p.y + ry, 80, 0, 0),
       V(p.x + rx, p.y + ry, 0.5f, 0, 0), V(p.x - rx, p.y - ry, 0.5f, 0, 0), nullptr, c1, 32);
}

float segDist2(float px, float py, float ax, float ay, float bx, float by) {
  const float abx = bx - ax, aby = by - ay;
  const float len2 = abx * abx + aby * aby;
  float t = len2 > 0.001f ? ((px - ax) * abx + (py - ay) * aby) / len2 : 0.0f;
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  const float dx = px - (ax + abx * t), dy = py - (ay + aby * t);
  return dx * dx + dy * dy;
}

void renderCityGeometry() {
  const int ctx = (int)floorf(cameraX / kTileSize);
  const int cty = (int)floorf(cameraY / kTileSize);
  for (int ty = cty - 14; ty <= cty + 14; ++ty) {
    for (int tx = ctx - 14; tx <= ctx + 14; ++tx) {
      const float cx = tx * (float)kTileSize + kTileSize * 0.5f;
      const float cy = ty * (float)kTileSize + kTileSize * 0.5f;
      const float dx = cx - cameraX, dy = cy - cameraY;
      const float forward = dx * cameraDirX + dy * cameraDirY;
      const float side = dx * cameraRightX + dy * cameraRightY;
      if (forward < -48.0f || forward > 400.0f ||
          fabsf(side) > forward * 0.85f + 80.0f) continue;
      if (forward > 10.0f) drawGroundTile(tx, ty);
      if (isWallTile(tx, ty)) {
        if (forward < -20.0f || forward > 330.0f) continue;
        if (segDist2(cx, cy, cameraX, cameraY, player.x, player.y) < 30.0f * 30.0f) continue;
        drawBuilding(tx, ty, forward);
      } else if (forward < 260.0f && hasPalm(tx, ty)) {
        drawPalm(cx, cy);
      }
    }
  }
}

float wrapAngle(float angle) {
  while (angle > kPi) angle -= kTwoPi;
  while (angle < -kPi) angle += kTwoPi;
  return angle;
}

void drawBackdrop() {
  const int hy = (int)(kCenterY - kFocal * tanf(kPitch));
  fillRect(0, kWorldTop, screenWidth, kWorldBottom - kWorldTop + 1, kFog);
  const int rows = max(1, hy - kWorldTop);
  for (int y = kWorldTop; y < hy; ++y) {
    const float t = (float)(y - kWorldTop) / (float)rows;
    const uint16_t c = t < 0.6f ? mix(40, 10, 90, 230, 50, 160, t / 0.6f)
                                : mix(230, 50, 160, 255, 140, 150, (t - 0.6f) / 0.4f);
    fillRect(0, y, screenWidth, 1, c);
  }
  // sun
  const float d = wrapAngle(0.35f - viewAngle);
  if (fabsf(d) < 1.2f) {
    const int sx = (int)(screenWidth * 0.5f + kFocal * d);
    const int r = 20, cyS = hy - 2;
    for (int y = cyS - r; y < hy; ++y) {
      if (y < kWorldTop) continue;
      if (y > cyS - 8 && (y & 3) == 0) continue;
      const int dy = y - cyS;
      const int half = (int)sqrtf((float)max(0, r * r - dy * dy));
      const uint16_t c = mix(255, 235, 100, 255, 60, 160, (float)(y - (cyS - r)) / (2.0f * r));
      fillRect(sx - half, y, 2 * half, 1, c);
    }
  }
  // skyline
  for (int x = 0; x < screenWidth; ++x) {
    const float a = viewAngle + (x - screenWidth * 0.5f) / kFocal;
    const int bucket = (int)floorf(a * 28.0f);
    const uint32_t h = tileHash(bucket, 77);
    const int hgt = 4 + (int)(h % 12);
    const int top = hy - hgt;
    fillRect(x, top, 1, hy - top, rgb(78, 26, 112));
    fillRect(x, hy, 1, 18, rgb(196, 86, 142));
    pixel(x, top, rgb(255, 60, 160));
    if (((h >> 8) & 7) == 0 && (x & 1)) pixel(x, top + 3, rgb(255, 230, 120));
  }
}

// ---------------------------------------------------------------- HUD
void drawRadar(Point target, uint16_t targetColor) {
  const int rcx = 298, rcy = 40, rr = 15;
  fillDisc(rcx, rcy, rr + 1, rgb(0, 229, 255));
  fillDisc(rcx, rcy, rr, rgb(16, 8, 40));
  const float cs = cosf(viewAngle), sn = sinf(viewAngle);
  auto dot = [&](Point p, uint16_t c) {
    const float dx = p.x - player.x, dy = p.y - player.y;
    const float fwd = dx * cs + dy * sn;
    const float rgt = -dx * sn + dy * cs;
    float px = rgt / 9.0f, py = -fwd / 9.0f;
    const float dd = sqrtf(px * px + py * py);
    const float lim = rr - 3.0f;
    if (dd > lim) {
      px = px / dd * lim;
      py = py / dd * lim;
    }
    fillRect(rcx + (int)px - 1, rcy + (int)py - 1, 3, 3, c);
  };
  dot(target, targetColor);
  if (wanted) dot(police, ((animMs / 200) & 1) ? rgb(255, 40, 40) : rgb(40, 120, 255));
  const uint16_t w = 0xFFFF;
  fillRect(rcx, rcy - 3, 1, 1, w);
  fillRect(rcx - 1, rcy - 2, 3, 1, w);
  fillRect(rcx - 2, rcy - 1, 5, 1, w);
}

void drawHud(Point target, uint16_t targetColor) {
  for (int y = 0; y < 18; ++y)
    fillRect(0, y, screenWidth, 1, mix(255, 45, 149, 255, 150, 40, y / 17.0f));
  fillRect(0, 18, screenWidth, 1, rgb(0, 229, 255));
  drawTextShadow(4, 5, "NEON VICE", 0xFFFF);
  char cash[12];
  snprintf(cash, sizeof(cash), "$%d", money);
  drawTextShadow(114, 5, cash, rgb(120, 255, 150));
  drawTextShadow(173, 5, "HP", 0xFFFF);
  fillRect(187, 4, 32, 10, rgb(20, 0, 40));
  fillRect(188, 5, 30, 8, rgb(120, 0, 40));
  fillRect(188, 5, (30 * health) / 100, 8, rgb(80, 255, 140));
  for (int i = 0; i < 3; ++i) {
    const uint16_t c = i < wanted ? rgb(255, 235, 60) : rgb(70, 40, 90);
    const int sx = 232 + i * 8;
    fillRect(sx + 1, 5, 3, 7, c);
    fillRect(sx, 7, 5, 3, c);
  }

  drawRadar(target, targetColor);

  char missionText[10];
  if (!missionActive) snprintf(missionText, sizeof(missionText), "M%u", missionNumber);
  else if (missionStep < 3) snprintf(missionText, sizeof(missionText), "%u/3", missionStep);
  else snprintf(missionText, sizeof(missionText), "BACK");
  drawTextShadow(4, 23, missionText, 0xFFFF);
  if (missionActive && missionStep < 3) drawTextShadow(4, 31, "CASH", rgb(255, 235, 80));
  else if (!missionActive) drawTextShadow(4, 31, "GO", rgb(80, 255, 140));

  fillRect(0, 138, screenWidth, screenHeight - 138, rgb(28, 10, 52));
  fillRect(0, 138, screenWidth, 2, rgb(0, 229, 255));
  const uint16_t btn = rgb(64, 20, 104), edge = rgb(255, 45, 149);
  const int bx[4] = {2, 31, 60, 89};
  const char* bl[4] = {"L", "F", "B", "R"};
  for (int i = 0; i < 4; ++i) {
    fillRect(bx[i], 142, 27, 22, edge);
    fillRect(bx[i] + 1, 143, 25, 20, btn);
    drawTextShadow(bx[i] + 7, 150, bl[i], 0xFFFF);
  }
  fillRect(120, 142, 47, 22, rgb(0, 229, 255));
  fillRect(121, 143, 45, 20, rgb(0, 130, 160));
  drawTextShadow(inCar ? 133 : 136, 150, inCar ? "EXIT" : "CAR", 0xFFFF);
  fillRect(170, 142, 52, 22, rgb(255, 150, 40));
  fillRect(171, 143, 50, 20, rgb(220, 40, 130));
  drawTextShadow(184, 150, "ACT", 0xFFFF);
}

// ---------------------------------------------------------------- game logic
void setMissionPoints() {
  mission.x = 272.0f + (missionNumber - 1) * 384.0f;
  mission.y = 80.0f + ((missionNumber - 1) % 2) * 192.0f;
  pickups[0] = {mission.x, mission.y + 192.0f};
  pickups[1] = {mission.x, mission.y - 192.0f};
  pickups[2] = {mission.x + 192.0f, mission.y};
}

float distance(Point a, Point b) {
  const float dx = a.x - b.x;
  const float dy = a.y - b.y;
  return sqrtf(dx * dx + dy * dy);
}

void toggleVehicle() {
  if (inCar) {
    player = {car.x + 20.0f, car.y};
    inCar = false;
  } else if (distance(player, car) < 38.0f) {
    inCar = true;
    player = car;
    if (wanted < 3) ++wanted;
    police = {player.x - 112.0f, player.y - 96.0f};
  }
}

void doAction() {
  if (!missionActive) {
    if (distance(player, mission) < 38.0f) {
      missionActive = true;
      missionStep = 0;
    }
    return;
  }
  if (missionStep < 3 && distance(player, pickups[missionStep]) < 30.0f) {
    ++missionStep;
    return;
  }
  if (missionStep == 3 && distance(player, mission) < 38.0f) {
    money += 200 + missionNumber * 50;
    ++missionNumber;
    missionActive = false;
    missionStep = 0;
    setMissionPoints();
  }
}

void selectControl(int x, int y, uint32_t now, bool pressed) {
  (void)now;
  direction = -1;
  if (!pressed || y < 138) return;
  if (x < 30) direction = 0;
  else if (x < 60) direction = 1;
  else if (x < 90) direction = 2;
  else if (x < 120) direction = 3;
}
}  // namespace

bool cityGameStart() {
  constexpr size_t kMaxDepthPixels = 320u * 240u;
  if (depthBufferPixels < kMaxDepthPixels) {
    free(depthBuffer);
    depthBuffer = (uint16_t*)heap_caps_malloc(
        kMaxDepthPixels * sizeof(uint16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!depthBuffer) depthBuffer = (uint16_t*)malloc(kMaxDepthPixels * sizeof(uint16_t));
    if (!depthBuffer) {
      depthBufferPixels = 0;
      started = false;
      return false;
    }
    depthBufferPixels = kMaxDepthPixels;
  }
  if (!generateTextures()) {
    started = false;
    return false;
  }
  started = true;
  inCar = false;
  missionActive = false;
  missionStep = 0;
  missionNumber = 1;
  wanted = 0;
  health = 100;
  money = 250;
  player = {80.0f, 80.0f};
  car = {112.0f, 80.0f};
  police = {-100.0f, -100.0f};
  viewAngle = 0.0f;
  direction = -1;
  lastTick = 0;
  animMs = 0;
  nextDamageAt = 0;
  escapeSince = 0;
  setMissionPoints();
  return true;
}

void cityGameTick(uint32_t now) {
  if (!started) return;
  animMs = now;
  uint32_t elapsed = lastTick ? now - lastTick : 50;
  lastTick = now;
  if (elapsed > 100) elapsed = 100;
  const float dt = elapsed / 1000.0f;
  if (direction == 0) viewAngle -= 1.8f * dt;
  else if (direction == 3) viewAngle += 1.8f * dt;
  viewAngle = wrapAngle(viewAngle);
  if (direction == 1 || direction == 2) {
    const float speed = inCar ? 74.0f : 34.0f;
    const float sign = direction == 1 ? 1.0f : -1.0f;
    const float distanceMoved = speed * dt * sign;
    const float nextX = player.x + cosf(viewAngle) * distanceMoved;
    const float nextY = player.y + sinf(viewAngle) * distanceMoved;
    const float radius = inCar ? 8.0f : 5.0f;
    if (!blockedAt(nextX, player.y, radius)) player.x = nextX;
    if (!blockedAt(player.x, nextY, radius)) player.y = nextY;
    if (inCar) car = player;
  }

  if (wanted) {
    const float policeSpeed = inCar ? 42.0f : 28.0f;
    const float dx = player.x - police.x;
    const float dy = player.y - police.y;
    const float dist = sqrtf(dx * dx + dy * dy);
    if (dist > 1.0f) {
      police.x += dx / dist * policeSpeed * dt;
      police.y += dy / dist * policeSpeed * dt;
    }
    if (dist < 18.0f && (int32_t)(now - nextDamageAt) >= 0) {
      health = health > 8 ? health - 8 : 0;
      nextDamageAt = now + 900;
    }
    if (dist > 190.0f) {
      if (!escapeSince) escapeSince = now;
      if (now - escapeSince > 12000) {
        --wanted;
        escapeSince = 0;
        if (wanted) police = {player.x - 120.0f, player.y - 100.0f};
      }
    } else {
      escapeSince = 0;
    }
  }

  if (!health) {
    health = 100;
    player = {80.0f, 80.0f};
    if (inCar) car = player;
    inCar = false;
    money = money > 50 ? money - 50 : 0;
    wanted = 0;
  }
}

void cityGameRender(uint16_t* destination, uint16_t width, uint16_t height) {
  if (!started || !destination || !width || !height || width > 320 || height > 240 ||
      height <= kWorldBottom || !depthBuffer || !texMem ||
      (size_t)width * height > depthBufferPixels) return;
  pixels = destination;
  screenWidth = width;
  screenHeight = height;

  memset(depthBuffer + (size_t)kWorldTop * width, 0,
         (size_t)(kWorldBottom - kWorldTop + 1) * width * sizeof(uint16_t));
  setupCamera();
  drawBackdrop();
  renderCityGeometry();

  Point target = mission;
  int ring = T_RING_P;
  uint16_t c1 = rgb(255, 60, 160), c2 = rgb(0, 229, 255);
  if (missionActive && missionStep < 3) {
    target = pickups[missionStep];
    ring = T_RING_Y;
    c1 = rgb(255, 235, 80);
    c2 = rgb(255, 150, 40);
  } else if (missionActive) {
    ring = T_RING_G;
    c1 = rgb(80, 255, 140);
    c2 = rgb(0, 190, 120);
  }
  drawMarker(target, ring, c1, c2);

  if (wanted)
    drawCar(police, atan2f(player.y - police.y, player.x - police.x), true);
  if (inCar) {
    drawCar(player, viewAngle, false);
  } else {
    drawCar(car, 0.0f, false);
    drawPerson(player, viewAngle);
  }

  fillRect(0, 0, width, kWorldTop, rgb(24, 8, 48));
  drawHud(target, c1);
  pixels = nullptr;
}

void cityGameTouchDown(int x, int y, uint32_t now) {
  selectControl(x, y, now, true);
  if (y >= 138 && x >= 120 && x < 170) toggleVehicle();
  else if (y >= 138 && x >= 170) doAction();
}

void cityGameTouchMove(int x, int y, uint32_t now) {
  selectControl(x, y, now, true);
}

void cityGameTouchUp() {
  direction = -1;
}