#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <math.h>
#include <new>
#include <esp_heap_caps.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "blockcraft_game.h"
#include "block_textures.h"
#include "block_textures_extra.h"


#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_ST7735.h>
#include <XPT2046_Touchscreen.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include <math.h>
#include <esp_heap_caps.h>
#include <U8g2_for_Adafruit_GFX.h>      // chu tieng Viet (cai: "U8g2_for_Adafruit_GFX")
#include "block_textures_mobs.h"
// Framebuffer definition luon dat trong RAM NOI (nhanh). Neu bat PSRAM, GFXcanvas16 se bi malloc len PSRAM (cham).


// Forward declarations for the standalone game engine.
struct BInfo;
struct Chunk;
struct Ent;
struct FCell;
struct MT;
struct MobHumanUv;
struct MobUvBox;
struct Proj;
struct RCell;
struct RSched;
struct RecIdx;
struct Recipe;
struct SaveMeta;
struct SlotInfo;
struct TBtn;
struct Target;
struct TexDef;
struct TexVert;
struct Tracer;
struct V3;
struct WeatherParticle;
extern int hbStart;

float focalNow();
int imin(int a, int b);
int imax(int a, int b);
const char* itemName(int id);
int fluidKind(uint8_t b);
int fluidLevel(uint8_t b);
uint8_t fluidId(int kind, int lv);
int fluidMax(int kind);
static const MobTexture* mobTextureForType(int type);
int fdiv(int a, int b);
int umod(int a, int m);
uint32_t hash32(uint32_t x);
float h2(int x, int y, uint32_t s);
float h3(int x, int y, int z, uint32_t s);
float sm(float t);
float vn2(float x, float y, uint32_t s);
float fbm2(float x, float y, uint32_t s);
float vn3(float x, float y, float z, uint32_t s);
int surfaceH(int x, int y);
void computeStronghold();
void applyStronghold(int x, int y, uint8_t* c);
void genOverColumnBase(int x, int y, uint8_t* c);
void genNetherColumn(int x, int y, uint8_t* c);
void genEndColumn(int x, int y, uint8_t* c);
void recalcColumn(Chunk& ch, int lx, int ly);
void recalcAll(Chunk& ch);
void genChunk(Chunk& ch, int cx, int cy);
void findLand(int& ox, int& oy);
void closeWorldFile();
int findRec(uint8_t dim, int cx, int cy);
void openWorldFile(int slot);
bool writeChunkRec(Chunk& c);
bool readChunkRec(int cx, int cy, Chunk& c);
bool writeMeta(int slot, const SaveMeta& m);
bool readMeta(int slot, SaveMeta& m);
void deleteSlot(int slot);
Chunk* chunkAtW(int x, int y);
uint8_t getB(int x, int y, int z);
void fluidKick1(int x, int y, int z);
void fluidKick(int x, int y, int z);
bool setB(int x, int y, int z, uint8_t t);
bool solidB(uint8_t b);
bool solidAt(int x, int y, int z);
int colHeight(int x, int y);
int fluidKindAtP(float x, float y, float z);
void fluidStep(int x, int y, int z);
void fluidUpdate(float dt);
bool isWireB(uint8_t b);
bool isTorchB(uint8_t b);
bool isRepB(uint8_t b);
bool isPistB(uint8_t b);
bool isDoorB(uint8_t b);
bool isRsComp(uint8_t b);
bool rsThin(uint8_t b);
bool rsConduit(uint8_t b);
bool rsVariant(int id);
void rsEnqueue(int x, int y, int z);
void rsKick(int x, int y, int z);
void rsReset();
void rsScanChunk(Chunk& c);
void rsSched(int x, int y, int z, int t, int act);
int wireConn(int x, int y, int z, bool* c);
bool wirePoints(int x, int y, int z, int d);
int srcStrongOut(uint8_t b, int dirToCell);
int strongIn(int x, int y, int z);
int weakIn(int x, int y, int z);
int cellOut(int x, int y, int z, uint8_t b, int dirToCell, bool forWire);
int powerInto(int x, int y, int z, int skipDir);
int wireTarget(int x, int y, int z);
void rsBreakFloat(int x, int y, int z);
bool plateOccupied(int x, int y, int z);
void plateTry(float fx, float fy, float fz);
void rsExplode(int cx, int cy, int cz);
bool rsPushable(uint8_t b);
bool rsCrushable(uint8_t b);
void pushActors(int cx, int cy, int cz, int dx, int dy, int dz);
void pistExtend(int x, int y, int z, int sk, int f);
void pistRetract(int x, int y, int z, int sk, int f);
void rsEvalPiston(int x, int y, int z, uint8_t b);
void rsEval(int x, int y, int z, bool fs);
void rsFire(int x, int y, int z, int act);
void rsUpdate(float dt);
bool rsInteract(int x, int y, int z, uint8_t b);
int rsPlaceId(int id, int x, int y, int z);
void rsBeforeBreak(int x, int y, int z, uint8_t b);
static void wireRect(int wx, int wy, float zz, float x0, float y0, float x1, float y1, float r, float g, float bl, bool em);
void drawWire(int wx, int wy, int z, int lvl);
bool rsThinDraw(int i, int j, int z, int wx, int wy, uint8_t b);
bool drawRsIcon(Adafruit_GFX* g, int id, int x, int y, int s);
void resetCache();
void loadChunk(int cx, int cy);
void flushAll();
void ensureAround(int pcx, int pcy, int maxLoads);
void loadAroundBlocking(int pcx, int pcy, bool show);
bool surfaceSpawn(int x, int y, float& zOut);
bool floorAt(int x, int y, int zlo, int zhi, int& zout);
bool findSafe(int cx, int cy, int zlo, int zhi, int radius, int& ox, int& oy, int& oz);
void buildPortalAt(int x, int y, int z);
bool tryPortalAxis(int ax, int lx, int ly, int lz);
bool tryLightPortal(int lx, int ly, int lz);
void switchDim(int nd, float tx, float ty, int mode);
uint16_t c565(float r, float g, float b);
float lf(float a, float b, float t);
void setCam(float x, float y, float z, float yv, float pv);
void setupEnv(bool under);
V3 toCam(float wx, float wy, float wz);
void fillPoly(const float* sx, const float* sy, int n, uint16_t col);
void outlinePoly(const float* sx, const float* sy, int n, uint16_t col);
void drawQuadW(const V3* w, int n, float r, float g, float b, float f, bool emis, bool outline, float tint);
static void drawMobQuadW(const V3* world, const float* wu, const float* wv, const MobTexture* texture, float shade, float tint, bool emis);
void faceW(float x, float y, float z, int f, float sx, float sy, float sz, uint8_t r, uint8_t g, uint8_t b, float fl, bool emis, bool outline);
static inline uint8_t hsh(int x, int y, int b);
static void texel(int id, int x, int y, int &r, int &g, int &bl);
void genTextures();
static inline int texId(uint8_t b, int f);
static inline int tex16Id(uint8_t b, int f, int wx, int wy);
static inline const Texture16Def& texture16ById(int id);
static bool texRows(const float* sx, const float* sy, int n, int &y0o, int &y1o);
static inline void cross3(const float* a, const float* b, float* o);
static void texFace(uint8_t b, int f, int bx, int by, int bz, float fl, bool emis, float hg);
uint8_t locAt(int i, int j, int z);
bool faceVisF(uint8_t nb, uint8_t b, int f);
float blockLit(int i, int j, int z, int wx, int wy);
void drawBlock(int i, int j, int z, int wx, int wy, uint8_t b, float lit);
void buildLocal(int ix0, int iy0);
void makeOrder(int* arr, int n, int ci);
int makeOrderRange(int* arr, int lo, int hi, int c);
void drawFarTiles();
void drawLimb(float wx, float wy, float yv, float offF, float offR, float hr, float hf, float cf, float pivotZ, float d0, float d1, float ang, const uint8_t* base, float tint, bool emis, const MobTexture* texture, const MobUvBox* uv);
void drawBox(float wx, float wy, float yv, float offF, float offR, float hr, float hf, float z0, float z1, const uint8_t* base, float tint, bool emis, const MobTexture* texture, const MobUvBox* uv);
float armWalk(float ph, float amp, int s);
static MobHumanUv mobHumanUv(int type);
void drawHumanoid(float x, float y, float z, float yv, const uint8_t* legs, const uint8_t* body, const uint8_t* head, const uint8_t* arm, float ph, float amp, float hpit, float aL, float aR, float t, int tk, const uint8_t* tc, const MobTexture* texture, const MobHumanUv* mobUv);
void drawPig(const Ent& e);
void drawEnemy(const Ent& e);
void drawSpider(const Ent& e);
void drawCreeper(const Ent& e);
void drawWitch(const Ent& e);
void drawGuardian(const Ent& e);
void drawPhantom(const Ent& e);
void drawEnder(const Ent& e);
void drawBlaze(const Ent& e);
void drawDragon(const Ent& e);
void drawPlayerAvatar();
void drawProj(const Proj& p);
void drawEntity(int idx);
void bucketAt(int idx, int ix0, int iy0, float wx, float wy, float wz);
void renderWorld(float cx, float cy, float cz, float yv, float pv, bool showEnts, bool showPlayer);
void line3D(V3 a, V3 b, uint16_t col);
void boxOutline(float x0, float y0, float z0, float x1, float y1, float z1, uint16_t col);
void addItem(int id, int n);
int buildList(uint8_t* lst);
void cycleItem(int dir);
void fixSel();
bool canCraft(int r);
void doCraft(int r);
int bestTier(int base);
float pickMult(int tier);
int swordDmg();
float breakTime(uint8_t b);
bool dropOk(uint8_t b);
void damagePlayer(int d);
void respawnPlayer();
void castRay(bool wantFluid);
float entHW(const Ent& e);
float entH(const Ent& e);
int pickEntity(float reach);
bool collidesBox(float x, float y, float z, float hw, float h);
bool collides(float x, float y, float z);
bool touches(uint8_t type);
int fluidTouch();
bool overlapsPlayer(int cx, int cy, int cz);
bool los(float x0, float y0, float z0, float x1, float y1, float z1);
bool isPlaceable(int id);
void checkEndPortal();
void useItem();
void finishBreak(int x, int y, int z);
int spawnEntAt(uint8_t type, float x, float y, float z);
int countType(uint8_t t);
void fireProj(uint8_t kind, float x, float y, float z, float tx, float ty, float tz, float speed, uint8_t dmg);
void updateProjs(float dt);
bool teleportEnt(Ent& e, float cx, float cy, float rmin, float rmax);
void killEnt(Ent& e);
void attackEnt(int idx);
void entPhysics(Ent& e, float mx, float my, float dt, bool flying, bool jumpOver);
void updateEntities(float dt);
void trySpawns(float dt);
void enterEnd();
void travel(int nd);
void updatePlayer(float dt);
void saveGame();
void createWorld(int slot, const char* name, uint32_t seed, bool crea);
bool loadGame(int slot);
void gameUpdate(float dt);
void fatalMsg(const char* s);
void loadingBar(int pct);
void mcPanel(Adafruit_GFX* g, int x, int y, int w, int h);
void mcSlot(Adafruit_GFX* g, int x, int y, int s);
void mcBtn(Adafruit_GFX* g, int cx, int y, int w, int h, const char* s, bool sel, int ts);
void uBtn(int cx, int y, int w, const char* s, bool sel);
void drawHeartPx(Adafruit_GFX* g, int x, int y, uint16_t cl, uint16_t cr, bool shine);
void drawBlockIcon(Adafruit_GFX* g, int id, int x, int y, int s);
bool drawSprite(Adafruit_GFX* g, int id, int x, int y, int s);
void drawIcon(Adafruit_GFX* g, int id, int x, int y, int s);
void drawSlotItem(Adafruit_GFX* g, int id, int x, int y, int s);
void refreshSlots();
void beginPano();
void mtPress(char key, String& buf, size_t maxLen);
void logoText(int cx, int y, const char* s);
void drawTitleUI();
void drawSlotsUI();
void drawCreateUI();
void drawHelpUI();
void menuFrame(float dt, bool drawToDisplay);
void doCreate();
void titleKey(char lg);
void slotsKey(char lg);
void createKey(char lg, char ph);
void drawOverlay(int fps);
void drawHotbar();
void invDraw();
void invKey(char lg);
void exitToTitle();
void endWin();
void winFrame(float dt);
void playFrame(float dt, int fps);
void playKey(char lg);
void onPress(char lg, char ph);
int biomeFamily(int biome);
bool biomeIsSnow(int biome);
bool biomeIsDesert(int biome);
bool biomeIsCorruption(int biome);
bool biomeHasTrees(int biome);
const char* biomeName(int biome);
int biomeAt(int x, int y);
float oceanN(int x, int y);
bool villageCell(int gx, int gy, int& cx, int& cy);
bool villageOk(int cx, int cy, int& H);
bool inVillageFoot(int x, int y, int margin);
void applyVillage(int x, int y, uint8_t* c);
bool dungeonCell(int gx, int gy, int& cx, int& cy);
void applyDungeon(int x, int y, uint8_t* c);
bool monCell(int gx, int gy, int& cx, int& cy);
bool shipCell(int gx, int gy, int& cx, int& cy);
void applyOcean(int x, int y, uint8_t* c);
void genOverColumn(int x, int y, uint8_t* c);
void setMsg(const char* s);
void weatherUpdate(float dt);
void drawBolt();
void drawWeather3D();
bool isBoss(uint8_t t);
float bossMaxHp(uint8_t t);
const char* bossName(uint8_t t);
void drawBossBar();
void lootChest(int x, int y, int z);
void tradeVillager();
bool summonBoss(uint8_t type);
bool villageNear(float fx, float fy, int& vx, int& vy, int& vh);
void spawnSpecial();
void drawSlime(const Ent& e);
void drawDemonEye(const Ent& e);
void drawEater(const Ent& e);
void drawBat(const Ent& e);
void drawFish(const Ent& e);
void drawDrowned(const Ent& e);
void drawVillager(const Ent& e);
void drawEoc(const Ent& e);
void drawSkeletron(const Ent& e);
int xpNeed();
void addXp(int n);
int xpFor(uint8_t t);
void skillKey(char lg);
void doDash();
void doSpin();
void comboKey(char lg);
bool isGun(int id);
int gunAmmoType(int id);
int gunMagCapacity(int id);
float gunReloadDuration(int id);
void loadGunMags();
void stashGunMags();
void startGunReload();
void finishGunReload(int id);
int weaponDmg();
void hurtEnt(int idx, int dmg);
void addTracer(float x0, float y0, float z0, float x1, float y1, float z1, uint16_t col);
void drawTracers();
void gunShoot(float dx, float dy, float dz, float range, int dmg, bool pierce, uint16_t col);
void fireGun();
void weaponSkill();
void gunUpdate(float dt);
void drawWeaponFx();
void drawHudExtra();
void drawGunPoly(const float* x, const float* y, int n, uint16_t face, uint16_t edge);
void drawWeaponModel(int id, int x, int y);
void drawGunWorldModel();
void loadCfg();
void saveCfg();
float cl01(float v);
uint16_t mix565(uint16_t a, uint16_t b, int t);
void sunDir(float& lx, float& ly, float& lz);
void updateShade();
bool projDir(float dx, float dy, float dz, float& sx, float& sy);
void drawVoxelOrb(float x, float y, float z, float radius, const uint8_t* color, bool bloodMoon);
void drawVoxelCloud(float x, float y, float z, float width, const uint8_t* color);
void drawSkyShader();
void buildGrade(int cfk);
static inline uint16_t scale565(uint16_t v, int f);
void vignettePass();
static inline void addGlowPx(uint16_t* p, int ar, int ag, int ab);
void bloomPass();
void postShader(int cfk);
void pauseDraw();
void pauseKey(char lg);
bool hasUni(const char* s);
int textW(const char* s, int sz);
void vDraw(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col);
void fitText(const char* s, int maxW, char* out, int outSz);
void utf8Pop(String& s);
void gText(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col, int sz);
void gTextN(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col, int sz);
void uText(int x, int y, const char* s, uint16_t col, int sz);
void uTextC(int cx, int y, const char* s, uint16_t col, int sz);
void skillDraw();
void genTrainColumn(int x, int y, uint8_t* c);
bool trainStep(int i);
bool trainAllDone();
void startTraining();
void endTraining();
void trainUpdate(float dt);
void drawTrainHud();
void drawDummy(const Ent& e);
void stickSet(int x, int y);
bool tbOn(int i);
void touchRelease();
bool hotbarPick(int x);
void tapUse();
void btnDown(int i);
void playDown(int x, int y, uint32_t t);
void kbTap(int x, int y);
void drawKeyboard();
void invTap(int x, int y);
void menuTap(int x, int y);
void tShade(int x, int y, int w, int h);
void tShadeCircle(int cx, int cy, int r);
void drawVStick();
void drawIconBtn(const TBtn& b, int icon, bool on);
void drawActionBtn(const TBtn& b, bool on, bool firearm);
void drawPlaceBtn(const TBtn& b, bool on);
void drawJumpBtn(const TBtn& b, bool on);
void drawMenuArrow(const TBtn& b, bool on);
void drawTouchHud();
bool blockCraftInit();
void blockCraftTick(uint32_t now);
void blockCraftCopyFrame(uint16_t* destination, uint16_t width, uint16_t height);
void blockCraftTouchDown(int x, int y, uint32_t now);
void blockCraftTouchMove(int x, int y, uint32_t now);
void blockCraftTouchUp(int x, int y, uint32_t now);
void blockCraftStop();

class FB16 : public Adafruit_GFX {
 public:
  uint16_t* buf;
  FB16(int16_t w, int16_t h) : Adafruit_GFX(w, h) {
    size_t n = (size_t)w * h * 2;
    buf = (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!buf) buf = (uint16_t*)heap_caps_malloc(n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buf) buf = (uint16_t*)malloc(n);
    if (buf) memset(buf, 0, n);
  }
  uint16_t* getBuffer() { return buf; }
  void drawPixel(int16_t x, int16_t y, uint16_t c) override {
    if (x < 0 || y < 0 || x >= _width || y >= _height) return;
    buf[(size_t)y * _width + x] = c;
  }
  void fillScreen(uint16_t c) override { for (size_t i = 0, n = (size_t)_width * _height; i < n; i++) buf[i] = c; }
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t c) override {
    if (y < 0 || y >= _height) return;
    if (x < 0) { w += x; x = 0; }
    if (x + w > _width) w = _width - x;
    for (int16_t i = 0; i < w; i++) buf[(size_t)y * _width + x + i] = c;
  }
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t c) override {
    if (x < 0 || x >= _width) return;
    if (y < 0) { h += y; y = 0; }
    if (y + h > _height) h = _height - y;
    for (int16_t i = 0; i < h; i++) buf[(size_t)(y + i) * _width + x] = c;
  }
};

// ======================= CAU HINH =======================
#define SCREEN_ROT    1
#define KEYPAD_ROT180 0
#define TEXT_USES_PRINTED_LABELS 1

#define TFT_CS    10
#define TFT_RST   9
#define TFT_DC    8
#define TFT_MOSI  11
#define TFT_SCK   12

#define SMALL_TFT_CS   40
#define SMALL_TFT_DC   42
#define SMALL_TFT_MOSI 17
#define SMALL_TFT_SCK  15

#define JOY_SPEED  2.8f       // (giu lai de tuong thich)
// ---- CAN GAT ANALOG (di chuyen) ----
#define JOY_X        1        // VRx -> GPIO1 (ADC1)
#define JOY_Y        2        // VRy -> GPIO2 (ADC1)
#define JOY_SW       13       // SW  -> GPIO13 (noi GND khi nhan) = nhay
#define JOY_INV_X    0        // 1 = dao chieu trai/phai
#define JOY_INV_Y    0        // 1 = dao chieu tien/lui
#define JOY_DEAD     0.16f    // vung chet o giua
#define JOY_USE_DPAD 0        // 1 = dung D-pad ao 4 nut thay cho can ao
#define PAD_ENABLE   0        // 1 = dung them can gat THAT (GPIO1/2/13); 0 = chi dung can ao tren man hinh
#define STK_CX 62             // can ao: tam (x, y) va ban kinh (pixel man hinh)
#define STK_CY 151
#define STK_R  39
#define TOUCH_AUTORUN 1       // 1 = co nut nho tu dong chay canh can ao (vua chay vua vuot xoay)
#define TOUCH_TAP_ACT 1       // cham muc tieu de danh/dung; giu de dao khoi

// ---- TEXTURE (chinh neu bi cham) ----
#define TEX_MAX_Z     8.0f   // mat xa hon muc nay: to phang bang mau trung binh (nhanh)
#define TEX_MIN_AREA  40     // mat nho hon (pixel man hinh): to phang
#define TEX_SEG       8      // do dai doan noi suy phoi canh (nho = chuan hon, lon = nhanh hon)
#define TEX_OUTLINE   0      // 1 = ve vien toi quanh moi mat khoi

// ======================= HANG SO =======================
#define CW 8                 // chunk 8x8
#define CZ 24                // chieu cao the gioi
#define CR 3                 // ban kinh tam nhin (chunk)
#define CD 7                 // 2*CR+1
#define MAXE 20
#define MAXP 10
#define WORLD_SLOT_COUNT 2
#define MAXREC 900
#define NITEM 176
#define NREC 41
#define VW 320
#define VH 208
#define NR 10
#define NW 21
#define NEAR_R 10.0f
#define FAR_R 25.0f
#define DAYLEN 240.0f
#define SEA_LEVEL 8          // nuoc tran toi z < SEA_LEVEL
#define FQ 512               // hang doi cap nhat chat long
#define SAVE_MAGIC 0xBC0A0007u

// ======================= KIEU DU LIEU =======================
struct V3 { float x, y, z; };
struct Chunk { int16_t cx, cy; bool loaded, dirty; uint8_t b[CW * CW * CZ]; uint8_t hm[CW * CW]; uint8_t tm[CW * CW]; };
struct Ent { bool alive; uint8_t type; float x, y, z, vx, vy, vz, yaw, yawTarget, hp, t1, t2, hurt; uint8_t flag; float ph, amp, burn; };
struct Proj { bool alive; uint8_t kind; float x, y, z, vx, vy, vz, life; uint8_t dmg; };
struct Recipe { uint8_t out, outN, in1, n1, in2, n2; };
struct BInfo { const char* name; uint8_t r, g, b; float hard; uint8_t tier; bool pick, emis, solid; uint8_t drop; };
struct SaveMeta {
  uint32_t magic; char name[16]; uint32_t seed; uint8_t mode, dim, dragonDead, pad;
  uint32_t playSec; float px, py, pz, yaw, pitch, worldTime; int16_t hp, kills; uint8_t cnt[NITEM];
  uint8_t skl[8]; uint16_t xp, lvl, pts;
};
struct SlotInfo { bool used; char name[16]; uint8_t mode, dim; uint32_t playSec, seed; };
struct RecIdx { uint8_t dim; int16_t cx, cy; };
struct Target { bool hit; int hx, hy, hz, lx, ly, lz; };
struct MT { int k; int i; uint32_t t; };
struct TexDef { uint8_t pat, ar, ag, ab; };   // ar,ag,ab = mau phu (cham, mach, khoang...)
struct FCell { int16_t x, y; uint8_t z; };
struct Tracer { V3 a, b; float life; uint16_t col; };
struct TBtn { int16_t x, y, w, h; };
struct WeatherParticle { float x, y, z, phase; };

// ======================= MAU =======================
#define C565(r,g,b) ((uint16_t)((((r)&0xF8)<<8)|(((g)&0xFC)<<3)|((b)>>3)))
#define K_BLACK  0x0000
#define K_WHITE  0xFFFF
#define K_RED    0xF800
#define K_YELLOW 0xFFE0
#define K_GREEN  0x07E0
#define K_CYAN   0x07FF
#define K_GRAY   C565(120,120,130)
#define K_DARK   C565(28,30,42)
#define K_MCTXT  C565(64,64,64)

// ======================= ID =======================
// B_WATER..B_WATER+4 : nuoc (0 = nguon, 1..4 = dong chay, cang lon cang mong)
// B_LAVA (nguon), B_LAVA1..B_LAVA1+2 : lava dong chay
enum { B_AIR = 0, B_GRASS, B_DIRT, B_STONE, B_LOG, B_LEAVES, B_SAND, B_COBBLE, B_PLANKS, B_SNOW, B_BEDROCK,
       B_COAL, B_IRON, B_GOLD, B_DIAM, B_LAVA, B_OBS, B_NETH, B_GLOW, B_SBRICK, B_ENDST, B_FRAME, B_FRAMEE,
       B_PORTAL, B_EPORTAL, B_GLASS, B_WATER, B_LAVA1 = B_WATER + 5, B_PRISM = B_LAVA1 + 3, B_CORAL, B_CHEST, B_SANDST, B_EBON,
       B_RORE, B_RWIRE, B_RTORCH = B_RWIRE + 16, B_RTORCHX, B_LEVER, B_LEVERON, B_BUTTON, B_BUTTONON, B_PLATE, B_PLATEON,
       B_RBLOCK, B_LAMP, B_LAMPON, B_DOORC, B_DOORO, B_TNT, B_TNTL, B_REP, B_PIST = B_REP + 32, NBLOCK = B_PIST + 36 };
enum BiomeId {
  BIOME_OCEAN, BIOME_PLAINS, BIOME_DESERT, BIOME_WINDSWEPT_HILLS, BIOME_FOREST, BIOME_TAIGA,
  BIOME_SWAMP, BIOME_RIVER, BIOME_FROZEN_OCEAN, BIOME_FROZEN_RIVER, BIOME_SNOWY_PLAINS,
  BIOME_MUSHROOM_FIELDS, BIOME_BEACH, BIOME_JUNGLE, BIOME_SPARSE_JUNGLE, BIOME_STONY_SHORE,
  BIOME_SNOWY_BEACH, BIOME_BIRCH_FOREST, BIOME_DARK_FOREST, BIOME_SNOWY_TAIGA,
  BIOME_OLD_GROWTH_PINE_TAIGA, BIOME_WINDSWEPT_FOREST, BIOME_SAVANNA, BIOME_SAVANNA_PLATEAU,
  BIOME_BADLANDS, BIOME_WOODED_BADLANDS, BIOME_SMALL_END_ISLANDS, BIOME_END_MIDLANDS,
  BIOME_END_HIGHLANDS, BIOME_END_BARRENS, BIOME_WARM_OCEAN, BIOME_LUKEWARM_OCEAN,
  BIOME_COLD_OCEAN, BIOME_DEEP_OCEAN, BIOME_DEEP_COLD_OCEAN, BIOME_DEEP_FROZEN_OCEAN,
  BIOME_DEEP_LUKEWARM_OCEAN, BIOME_ICE_SPIKES, BIOME_OLD_GROWTH_BIRCH_FOREST,
  BIOME_OLD_GROWTH_SPRUCE_TAIGA, BIOME_ERODED_BADLANDS, BIOME_BAMBOO_JUNGLE,
  BIOME_MEADOW, BIOME_GROVE, BIOME_SNOWY_SLOPES, BIOME_FROZEN_PEAKS, BIOME_JAGGED_PEAKS,
  BIOME_STONY_PEAKS, BIOME_CHERRY_GROVE, BIOME_WINDSWEPT_GRAVELLY_HILLS,
  BIOME_WINDSWEPT_SAVANNA, BIOME_FLOWER_FOREST, BIOME_SUNFLOWER_PLAINS,
  BIOME_MANGROVE_SWAMP, BIOME_DRIPSTONE_CAVES, BIOME_LUSH_CAVES, BIOME_DEEP_DARK,
  BIOME_NETHER_WASTES, BIOME_SOUL_SAND_VALLEY, BIOME_CRIMSON_FOREST, BIOME_WARPED_FOREST,
  BIOME_BASALT_DELTAS, BIOME_THE_END, BIOME_PALE_GARDEN, BIOME_CORRUPTION, BIOME_COUNT
};
enum { BF_PLAINS, BF_DESERT, BF_SNOW, BF_CORRUPTION, BF_FOREST, BF_WATER, BF_MOUNTAIN,
       BF_BADLANDS, BF_JUNGLE, BF_SWAMP, BF_SAVANNA, BF_MUSHROOM, BF_CAVE, BF_NETHER, BF_END };
enum { I_STICK = NBLOCK + 0, I_COAL = NBLOCK + 1, I_IRON = NBLOCK + 2, I_GOLD = NBLOCK + 3, I_DIAM = NBLOCK + 4, I_PEARL = NBLOCK + 5, I_ROD = NBLOCK + 6,
       I_POWDER = NBLOCK + 7, I_EYE = NBLOCK + 8, I_FLINT = NBLOCK + 9, I_PICK = NBLOCK + 10, I_SWORD = NBLOCK + 14, I_PORK = NBLOCK + 18, I_COOKED = NBLOCK + 19,
       I_BUCKET = NBLOCK + 20, I_WBUCKET = NBLOCK + 21, I_LBUCKET = NBLOCK + 22,
       I_GEL = NBLOCK + 23, I_LENS = NBLOCK + 24, I_BONE = NBLOCK + 25, I_CROWN = NBLOCK + 26, I_SUSEYE = NBLOCK + 27, I_SKULL = NBLOCK + 28,
       I_FIRESW = NBLOCK + 29, I_ENDSW = NBLOCK + 30, I_PISTOL = NBLOCK + 31, I_RIFLE = NBLOCK + 32, I_SHOTGUN = NBLOCK + 33, I_RAYGUN = NBLOCK + 34, I_AMMO = NBLOCK + 35, I_CELL = NBLOCK + 36 };
enum { E_PIG = 0, E_ZOMBIE, E_SKEL, E_ENDER, E_PIGMAN, E_BLAZE, E_DRAGON,
       E_SLIME, E_DEMONEYE, E_EATER, E_BAT, E_DROWNED, E_FISH, E_VILLAGER, E_KSLIME, E_EOC, E_SKELETRON, E_DUMMY,
       E_SPIDER, E_CAVE_SPIDER, E_CREEPER, E_HUSK, E_STRAY, E_WITCH, E_GUARDIAN, E_PHANTOM };

enum { M_TITLE, M_SLOTS, M_CREATE, M_HELP, M_PLAY, M_INV, M_PAUSE, M_WIN, M_SKILL };
enum { OS_BOOT, OS_LOGIN, OS_LOCK, OS_PIN, OS_HOME, OS_CODE, OS_WIFI, OS_GAME, OS_APPS, OS_TERMINAL,
       OS_TERM_INPUT, OS_BROWSER, OS_BROWSER_INPUT, OS_GEMINI, OS_GEMINI_INPUT,
       OS_SETTINGS, OS_BLOCKCRAFT };
enum { OS_WIFI_LIST, OS_WIFI_PASSWORD };
enum { OS_KEY_ALPHA, OS_KEY_NUM, OS_KEY_SYMBOL };
enum { OS_CODE_LINE_COUNT = 6, OS_CODE_LINE_SIZE = 40, OS_OUTPUT_LINE_COUNT = 3,
       OS_OUTPUT_LINE_SIZE = 40, OS_WIFI_MAX_NETWORKS = 32 };

// ten, r,g,b, do cung(-1 = khong pha duoc), cap cuoc can, can cuoc?, phat sang?, ran?, vat roi
const BInfo BI[NBLOCK] = {
  {"", 0, 0, 0, 0, 0, false, false, false, 0},
  {"Cỏ", 96, 170, 60, 0.9f, 0, false, false, true, B_DIRT},
  {"Đất", 134, 96, 67, 0.75f, 0, false, false, true, B_DIRT},
  {"Đá", 128, 128, 134, 1.5f, 1, true, false, true, B_COBBLE},
  {"Gỗ", 162, 130, 78, 2.2f, 0, false, false, true, B_LOG},
  {"Lá", 50, 120, 45, 0.3f, 0, false, false, true, 0},
  {"Cát", 226, 214, 150, 0.7f, 0, false, false, true, B_SAND},
  {"Đá cuội", 110, 110, 116, 1.8f, 1, true, false, true, B_COBBLE},
  {"Ván", 190, 150, 90, 2.0f, 0, false, false, true, B_PLANKS},
  {"Tuyết", 235, 235, 240, 0.3f, 0, false, false, true, B_SNOW},
  {"Nền", 40, 40, 44, -1, 0, false, false, true, 0},
  {"Quặng than", 70, 70, 78, 2.0f, 1, true, false, true, I_COAL},
  {"Quặng sắt", 165, 130, 110, 2.5f, 2, true, false, true, B_IRON},
  {"Quặng vàng", 220, 190, 60, 2.5f, 3, true, false, true, B_GOLD},
  {"Q.kim cương", 90, 210, 215, 3.0f, 3, true, false, true, I_DIAM},
  {"Dung nham", 240, 100, 20, -1, 0, false, true, false, 0},
  {"Obsidian", 40, 14, 70, 15.0f, 4, true, false, true, B_OBS},
  {"Netherrack", 120, 45, 45, 0.8f, 0, true, false, true, B_NETH},
  {"Glowstone", 250, 220, 130, 0.6f, 0, false, true, true, B_GLOW},
  {"Gạch đá", 120, 120, 125, 1.8f, 1, true, false, true, B_SBRICK},
  {"End stone", 225, 225, 160, 2.5f, 1, true, false, true, B_ENDST},
  {"Khung End", 70, 110, 90, -1, 0, false, false, true, 0},
  {"Khung+Mắt", 70, 150, 110, -1, 0, false, false, true, 0},
  {"Cổng Nether", 150, 60, 220, -1, 0, false, true, false, 0},
  {"Cổng End", 20, 30, 50, -1, 0, false, true, false, 0},
  {"Kính", 170, 210, 235, 0.5f, 0, false, false, true, 0},
  {"Nước", 40, 90, 220, -1, 0, false, false, false, 0},
  {"Nước", 40, 90, 220, -1, 0, false, false, false, 0},
  {"Nước", 40, 90, 220, -1, 0, false, false, false, 0},
  {"Nước", 40, 90, 220, -1, 0, false, false, false, 0},
  {"Nước", 40, 90, 220, -1, 0, false, false, false, 0},
  {"Dung nham", 240, 100, 20, -1, 0, false, true, false, 0},
  {"Dung nham", 240, 100, 20, -1, 0, false, true, false, 0},
  {"Dung nham", 240, 100, 20, -1, 0, false, true, false, 0},
  {"Prismarine", 70, 160, 150, 1.5f, 1, true, false, true, B_PRISM},
  {"San hô", 230, 90, 150, 0.6f, 0, false, false, true, B_CORAL},
  {"Rương", 140, 95, 45, 0.8f, 0, false, false, true, 0},
  {"Đá cát", 218, 205, 140, 0.8f, 0, false, false, true, B_SANDST},
  {"Ebonstone", 90, 70, 120, 1.8f, 1, true, false, true, B_EBON},
  {"Quặng đá đỏ", 170, 50, 50, 2.5f, 2, true, false, true, B_RWIRE},
  {"Bột đá đỏ", 90, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 100, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 110, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 120, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 130, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 140, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 150, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 160, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 170, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 180, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 190, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 200, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 210, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 220, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 230, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Bột đá đỏ", 240, 8, 8, 0.1f, 0, false, false, false, B_RWIRE},
  {"Đuốc đá đỏ", 220, 60, 40, 0.1f, 0, false, false, false, B_RTORCH},
  {"Đuốc đá đỏ", 110, 22, 18, 0.1f, 0, false, false, false, B_RTORCH},
  {"Cần gạt", 135, 135, 140, 0.4f, 0, false, false, false, B_LEVER},
  {"Cần gạt", 135, 135, 140, 0.4f, 0, false, false, false, B_LEVER},
  {"Nút bấm", 140, 140, 145, 0.3f, 0, false, false, false, B_BUTTON},
  {"Nút bấm", 140, 140, 145, 0.3f, 0, false, false, false, B_BUTTON},
  {"Bàn đạp", 160, 128, 84, 0.3f, 0, false, false, false, B_PLATE},
  {"Bàn đạp", 160, 128, 84, 0.3f, 0, false, false, false, B_PLATE},
  {"Khối đá đỏ", 175, 25, 25, 1.5f, 1, true, false, true, B_RBLOCK},
  {"Đèn đá đỏ", 150, 100, 50, 0.5f, 0, false, false, true, B_LAMP},
  {"Đèn đá đỏ", 250, 210, 130, 0.5f, 0, false, true, true, B_LAMP},
  {"Cửa sắt", 190, 190, 198, 2.5f, 1, true, false, true, B_DOORC},
  {"Cửa sắt", 190, 190, 198, 2.5f, 1, true, false, false, B_DOORC},
  {"TNT", 200, 50, 40, 0.1f, 0, false, false, true, B_TNT},
  {"TNT", 245, 245, 240, 0.1f, 0, false, true, true, B_TNT},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Bộ lặp", 90, 90, 95, 0.2f, 0, false, false, false, B_REP},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính", 120, 100, 70, 1.2f, 0, false, false, true, B_PIST + 18},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0},
  {"Pít-tông dính (đầu)", 120, 100, 70, 1.2f, 0, false, false, true, 0}
};

const Recipe RECIPES[NREC] = {
  {B_PLANKS, 4, B_LOG, 1, 0, 0},
  {I_STICK, 4, B_PLANKS, 2, 0, 0},
  {I_PICK, 1, B_PLANKS, 3, I_STICK, 2},
  {I_PICK + 1, 1, B_COBBLE, 3, I_STICK, 2},
  {I_PICK + 2, 1, I_IRON, 3, I_STICK, 2},
  {I_PICK + 3, 1, I_DIAM, 3, I_STICK, 2},
  {I_SWORD, 1, B_PLANKS, 2, I_STICK, 1},
  {I_SWORD + 1, 1, B_COBBLE, 2, I_STICK, 1},
  {I_SWORD + 2, 1, I_IRON, 2, I_STICK, 1},
  {I_SWORD + 3, 1, I_DIAM, 2, I_STICK, 1},
  {I_IRON, 1, B_IRON, 1, I_COAL, 1},
  {I_GOLD, 1, B_GOLD, 1, I_COAL, 1},
  {I_COOKED, 1, I_PORK, 1, I_COAL, 1},
  {I_FLINT, 1, I_IRON, 1, I_COAL, 1},
  {I_POWDER, 2, I_ROD, 1, 0, 0},
  {I_EYE, 1, I_PEARL, 1, I_POWDER, 1},
  {B_SBRICK, 4, B_COBBLE, 4, 0, 0},
  {B_GLASS, 1, B_SAND, 2, 0, 0},
  {I_BUCKET, 1, I_IRON, 3, 0, 0},
  {I_CROWN, 1, I_GEL, 6, I_GOLD, 2},
  {I_SUSEYE, 1, I_LENS, 4, I_IRON, 1},
  {I_SKULL, 1, I_BONE, 6, I_DIAM, 1},
  {I_FIRESW, 1, I_ROD, 3, I_SWORD + 2, 1},
  {I_ENDSW, 1, I_PEARL, 3, I_SWORD + 3, 1},
  {I_AMMO, 10, I_IRON, 1, I_COAL, 1},
  {I_PISTOL, 1, I_IRON, 4, I_FLINT, 1},
  {I_RIFLE, 1, I_IRON, 5, I_PISTOL, 1},
  {I_SHOTGUN, 1, I_IRON, 5, I_COAL, 3},
  {I_RAYGUN, 1, I_DIAM, 3, I_GOLD, 3},
  {I_CELL, 6, I_GOLD, 1, I_POWDER, 1},
  {B_RTORCH, 1, B_RWIRE, 1, I_STICK, 1},
  {B_LEVER, 1, B_COBBLE, 1, I_STICK, 1},
  {B_BUTTON, 1, B_COBBLE, 1, 0, 0},
  {B_PLATE, 1, B_PLANKS, 2, 0, 0},
  {B_RBLOCK, 1, B_RWIRE, 9, 0, 0},
  {B_LAMP, 1, B_RWIRE, 4, B_GLOW, 1},
  {B_REP, 1, B_COBBLE, 3, B_RWIRE, 2},
  {B_PIST, 1, B_COBBLE, 4, B_RWIRE, 1},
  {B_PIST + 18, 1, B_PIST, 1, I_GEL, 1},
  {B_DOORC, 1, I_IRON, 4, 0, 0},
  {B_TNT, 1, B_SAND, 4, I_COAL, 2}
};

// 6 mat khoi: +X -X +Y -Y +Z -Z
const int8_t FC[6][4][3] = {
  {{1, 0, 0}, {1, 1, 0}, {1, 1, 1}, {1, 0, 1}},
  {{0, 0, 0}, {0, 0, 1}, {0, 1, 1}, {0, 1, 0}},
  {{0, 1, 0}, {0, 1, 1}, {1, 1, 1}, {1, 1, 0}},
  {{0, 0, 0}, {1, 0, 0}, {1, 0, 1}, {0, 0, 1}},
  {{0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}},
  {{0, 0, 0}, {0, 1, 0}, {1, 1, 0}, {1, 0, 0}}
};
const float FSHADE[6] = {0.66f, 0.66f, 0.82f, 0.82f, 1.0f, 0.5f};
const uint8_t TIERC[4][3] = {{190, 150, 90}, {150, 150, 162}, {215, 215, 225}, {90, 220, 230}};


FB16 *view = nullptr;
FB16 *hb = nullptr;
bool held[128] = {};
int gstate = M_TITLE;
bool menuOpen = false;
float joyF = 0, joyS = 0;
bool isGun(int id);
// the gioi
uint32_t gSeed = 1;
int curDim = 0, shx = 9999, shy = 9999, curSlot = 0;
bool savingOn = false, fsOk = false, dragonDead = false;
Chunk chunks[CD][CD];
File wfile;
RecIdx ridx[MAXREC];
int nrec = 0;
float worldTime = 60, spawnX = 0.5f, spawnY = 0.5f;
char worldName[16] = "";

// chat long
FCell fq[FQ];
int fqH = 0, fqT = 0, fqN = 0;
float fluidAcc = 0;
uint8_t fluidPhase = 0;

// thoi tiet + thong bao
int weather = 0;                       // 0 quang, 1 mua, 2 giong bao
float weatherT = 45, wxLevel = 0, flash = 0, boltT = 8, boltLife = 0, boltX = 0, boltY = 0, boltZ = 0;
enum { EXT_NONE, EXT_BLOOD_MOON, EXT_SNOWSTORM, EXT_SANDSTORM, EXT_ACID_RAIN, EXT_HEATWAVE };
uint8_t extremeWeather = EXT_NONE;
float extremeT = 0, extremeNextT = 110, extremeDamageT = 0;
WeatherParticle weatherParticles[36];
bool weatherParticlesReady = false;
char msgBuf[64] = "";
uint32_t msgUntil = 0;

// v4: ky nang, vu khi
float joyX = 0, joyY = 0;
bool joySw = false, jumpHeld = false;
uint8_t skl[8];
int pXp = 0, pLvl = 1, pPts = 0, skillCur = 0;
float gunCd = 0, gunKick = 0, hitMark = 0, dashCd = 0, spinCd = 0;
int gunMag[4] = {0, 0, 0, 0}, gunReloadId = -1;
float gunReloadT = 0;
bool scopeOn = false;
float weaponSkillCd[NITEM] = {}, weaponFxT = 0;
int weaponFxId = 0;
Tracer trc[8];

// v6: huan luyen
bool tutDone = false, trainMode = false, trainFirst = true, trainDoneMsg = false;
float trainDist = 0, trainTurn = 0, dmgShow = 0;
int trainJumps = 0, trainShots = 0, trainBlocks = 0, dummyHits = 0, lastDmg = 0;
uint32_t trainHelpUntil = 0;

// v5: shader
int shaderMode = 2;                    // 0 tat, 1 thap, 2 cao, 3 retro
float FSH[6] = {0.66f, 0.66f, 0.82f, 0.82f, 1.0f, 0.5f};
uint16_t skyR16[VH], skyG16[VH], skyB16[VH];
static const uint8_t BAYER4[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
static const char* SH_NAME[4] = {"Tắt", "Thấp", "Cao", "Retro"};

// do hoa
float camX, camY, camZ, cfx, cfy, cfz, crx, cry, cux, cuy, cuz;
float fogR = 180, fogG = 210, fogB = 240, fogS = 8, fogE = 26, gAmb = 1, dayB = 1;
uint16_t skyRow[VH];
uint8_t loc[NW][NW][CZ];
uint8_t lhm[NW][NW];
int8_t entHead[NW][NW][CZ];
int8_t entNext[MAXE + MAXP + 2];
int rowL[VH], rowR[VH];
const float FOCAL = 205.0f, NEAR_Z = 0.3f, CXs = 160.0f, CYs = 114.0f;

// nguoi choi
float px = 0.5f, py = 0.5f, pz = 14, vz = 0, yaw = 0, pitch = -0.25f;
bool onGround = false, fly = false, creative = false;
int camMode = 0, hp = 20, kills = 0;
const float CAM_DIST[3] = {4.5f, 8.0f, 0.0f};
const float HW = 0.28f, PH = 1.7f, EYE = 1.55f;
float invul = 0, hurtFlash = 0, swingT = 0, portalT = 0, portalCool = 0, lavaT = 0, regenT = 0, playAcc = 0, spawnT = 3;
float pPh = 0, pAmp = 0, pLandT = 0, pIdleT = 0, air = 10, airDmg = 0, peakZ = 0;
bool pWasGrounded = false, pSwimming = false;
uint32_t deadUntil = 0, helpUntil = 0, playSec = 0, lastUse = 0, lastAtk = 0, lastATap = 0, lastSave = 0;
bool mining = false;
int mnX = 0, mnY = 0, mnZ = 0;
float mineProg = 0;
Target tgt;

// do dac
uint8_t cnt[NITEM];
int selItem = 0;
bool hudDirty = true;
float focalNow() { return FOCAL * ((scopeOn && camMode == 2 && isGun(selItem)) ? 2.2f : 1.0f); }

// sinh vat
Ent ents[MAXE];
Proj projs[MAXP];

// giao dien
MT mt;
bool mtUpper = false;
int menuSel = 0, slotSel = 0, pauseSel = 0, createField = 0, createMode = 0, invPane = 0, invCur[2] = {0, 0};
bool createEditing = false, delConfirm = false, menuStripDirty = true;
String createName = "Thế giới 1", createSeed = "";
SlotInfo slotInfo[WORLD_SLOT_COUNT];
float panoYaw = 0;
float winT = 0;

int imin(int a, int b) { return a < b ? a : b; }
int imax(int a, int b) { return a > b ? a : b; }

const char* itemName(int id) {
  if (id > 0 && id < NBLOCK) return BI[id].name;
  switch (id) {
    case I_STICK: return "Que";
    case I_COAL: return "Than";
    case I_IRON: return "Sắt";
    case I_GOLD: return "Vàng";
    case I_DIAM: return "Kim cương";
    case I_PEARL: return "Ngọc End";
    case I_ROD: return "Cần blaze";
    case I_POWDER: return "Bột blaze";
    case I_EYE: return "Mắt End";
    case I_FLINT: return "Bật lửa";
    case I_PORK: return "Thịt sống";
    case I_COOKED: return "Thịt chín";
    case I_BUCKET: return "Xô";
    case I_WBUCKET: return "Xô nước";
    case I_LBUCKET: return "Xô lava";
    case I_FIRESW: return "Kiếm lửa";
    case I_ENDSW: return "Kiếm End";
    case I_PISTOL: return "Súng lục";
    case I_RIFLE: return "Súng trường";
    case I_SHOTGUN: return "Súng hoa mai";
    case I_RAYGUN: return "Súng laser";
    case I_AMMO: return "Đạn";
    case I_CELL: return "Pin NL";
    case I_GEL: return "Gel";
    case I_LENS: return "Thấu kính";
    case I_BONE: return "Xương";
    case I_CROWN: return "Vương miện";
    case I_SUSEYE: return "Mắt nghi";
    case I_SKULL: return "Sọ lâu";
    case I_PICK: return "Cuốc gỗ";
    case I_PICK + 1: return "Cuốc đá";
    case I_PICK + 2: return "Cuốc sắt";
    case I_PICK + 3: return "Cuốc k.cương";
    case I_SWORD: return "Kiếm gỗ";
    case I_SWORD + 1: return "Kiếm đá";
    case I_SWORD + 2: return "Kiếm sắt";
    case I_SWORD + 3: return "Kiếm k.cương";
  }
  return "?";
}

// ======================= CHAT LONG: PHAN LOAI =======================
int fluidKind(uint8_t b) {            // 0 khong, 1 nuoc, 2 lava
  if (b >= B_WATER && b <= B_WATER + 4) return 1;
  if (b == B_LAVA || (b >= B_LAVA1 && b <= B_LAVA1 + 2)) return 2;
  return 0;
}
int fluidLevel(uint8_t b) {
  if (b >= B_WATER && b <= B_WATER + 4) return b - B_WATER;
  if (b == B_LAVA) return 0;
  if (b >= B_LAVA1 && b <= B_LAVA1 + 2) return b - B_LAVA1 + 1;
  return 0;
}
uint8_t fluidId(int kind, int lv) {
  if (kind == 1) return (uint8_t)(B_WATER + lv);
  return (lv == 0) ? (uint8_t)B_LAVA : (uint8_t)(B_LAVA1 + lv - 1);
}
int fluidMax(int kind) { return kind == 1 ? 4 : 3; }


static const int BC_DISPLAY_W = 320;
static const int BC_DISPLAY_H = 240;
static const int BC_DRAW_N = BC_DISPLAY_W * BC_DISPLAY_H;
class BlockCraftDisplay : public Adafruit_GFX {
 public:
  uint16_t* pixels;
  BlockCraftDisplay() : Adafruit_GFX(BC_DISPLAY_W, BC_DISPLAY_H), pixels(nullptr) {
    pixels = (uint16_t*)heap_caps_malloc(BC_DRAW_N * sizeof(uint16_t), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!pixels) pixels = (uint16_t*)malloc(BC_DRAW_N * sizeof(uint16_t));
    if (pixels) memset(pixels, 0, BC_DRAW_N * sizeof(uint16_t));
  }
  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    if (!pixels || x < 0 || y < 0 || x >= _width || y >= _height) return;
    pixels[(size_t)y * _width + x] = color;
  }
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override {
    if (!pixels || y < 0 || y >= _height || w <= 0) return;
    int32_t x0 = x, x1 = x0 + w;
    if (x0 < 0) x0 = 0;
    if (x1 > _width) x1 = _width;
    for (int32_t xx = x0; xx < x1; xx++) pixels[(size_t)y * _width + xx] = color;
  }
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override {
    if (!pixels || x < 0 || x >= _width || h <= 0) return;
    int32_t y0 = y, y1 = y0 + h;
    if (y0 < 0) y0 = 0;
    if (y1 > _height) y1 = _height;
    for (int32_t yy = y0; yy < y1; yy++) pixels[(size_t)yy * _width + x] = color;
  }
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override {
    if (!pixels || w <= 0 || h <= 0) return;
    int32_t x0 = x, y0 = y, x1 = x0 + w, y1 = y0 + h;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > _width) x1 = _width;
    if (y1 > _height) y1 = _height;
    for (int32_t yy = y0; yy < y1; yy++) {
      uint16_t* row = pixels + (size_t)yy * _width;
      for (int32_t xx = x0; xx < x1; xx++) row[xx] = color;
    }
  }
  void fillScreen(uint16_t color) override {
    if (pixels) for (int i = 0; i < BC_DRAW_N; i++) pixels[i] = color;
  }
};
static BlockCraftDisplay blockCraftTft;
#define tft blockCraftTft

void drawTouchHud();
void gameReturnToLauncher();
#define TOUCH_SENS 0.011f
#define TAP_MS 300

#include "block_textures_mobs.h"

struct MobUvBox { uint8_t u, v, w, h, d; };
struct MobHumanUv { MobUvBox head, body, arm, leg; };

void drawLimb(float wx, float wy, float yv, float offF, float offR, float hr, float hf, float cf,
              float pivotZ, float d0, float d1, float ang, const uint8_t* base, float tint, bool emis,
              const MobTexture* texture = 0, const MobUvBox* uv = 0);
void drawBox(float wx, float wy, float yv, float offF, float offR, float hr, float hf,
             float z0, float z1, const uint8_t* base, float tint, bool emis,
             const MobTexture* texture = 0, const MobUvBox* uv = 0);
void drawHumanoid(float x, float y, float z, float yv, const uint8_t* legs, const uint8_t* body,
                  const uint8_t* head, const uint8_t* arm, float ph, float amp, float hpit,
                  float aL, float aR, float t, int tk, const uint8_t* tc,
                  const MobTexture* texture = 0, const MobHumanUv* mobUv = 0);

static const MobTexture* mobTextureForType(int type) {
  switch (type) {
    case E_PIG: return &MOB_TEXTURES[0];
    case E_ZOMBIE: return &MOB_TEXTURES[1];
    case E_SKEL: return &MOB_TEXTURES[2];
    case E_ENDER: return &MOB_TEXTURES[3];
    case E_PIGMAN: return &MOB_TEXTURES[4];
    case E_BLAZE: return &MOB_TEXTURES[5];
    case E_SLIME: return &MOB_TEXTURES[6];
    case E_DEMONEYE: return &MOB_TEXTURES[7];
    case E_EATER: return &MOB_TEXTURES[8];
    case E_BAT: return &MOB_TEXTURES[9];
    case E_DROWNED: return &MOB_TEXTURES[10];
    case E_FISH: return &MOB_TEXTURES[11];
    case E_VILLAGER: return &MOB_TEXTURES[12];
    case E_SPIDER: return &MOB_TEXTURES[13];
    case E_CAVE_SPIDER: return &MOB_TEXTURES[14];
    case E_CREEPER: return &MOB_TEXTURES[15];
    case E_HUSK: return &MOB_TEXTURES[16];
    case E_STRAY: return &MOB_TEXTURES[17];
    case E_DRAGON: return &MOB_TEXTURES[18];
    case E_KSLIME: return &MOB_TEXTURES[19];
    case E_EOC: return &MOB_TEXTURES[20];
    case E_SKELETRON: return &MOB_TEXTURES[21];
    case E_DUMMY: return &MOB_TEXTURES[22];
    default: return 0;
  }
}

//                              THE GIOI
// ======================================================================
#define RECSZ (6 + CW * CW * CZ)

int fdiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }
int umod(int a, int m) { int r = a % m; return r < 0 ? r + m : r; }
uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
float h2(int x, int y, uint32_t s) {
  uint32_t h = hash32((uint32_t)x * 0x1B873593u ^ hash32((uint32_t)y + s * 0x9E3779B9u));
  return (h & 0xFFFF) / 65535.0f;
}
float h3(int x, int y, int z, uint32_t s) {
  uint32_t h = hash32(((uint32_t)x * 0x1B873593u) ^ hash32((uint32_t)y * 0x85EBCA6Bu ^ hash32((uint32_t)z + s * 0x9E3779B9u)));
  return (h & 0xFFFF) / 65535.0f;
}
float sm(float t) { return t * t * (3 - 2 * t); }
float vn2(float x, float y, uint32_t s) {
  int xi = (int)floorf(x), yi = (int)floorf(y);
  float fx = sm(x - xi), fy = sm(y - yi);
  float a = h2(xi, yi, s), b = h2(xi + 1, yi, s), c = h2(xi, yi + 1, s), d = h2(xi + 1, yi + 1, s);
  return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}
float fbm2(float x, float y, uint32_t s) {
  return (vn2(x, y, s) * 0.5f + vn2(x * 2, y * 2, s + 7) * 0.25f + vn2(x * 4, y * 4, s + 13) * 0.125f) / 0.875f;
}
float vn3(float x, float y, float z, uint32_t s) {
  int xi = (int)floorf(x), yi = (int)floorf(y), zi = (int)floorf(z);
  float fx = sm(x - xi), fy = sm(y - yi), fz = sm(z - zi);
  float c000 = h3(xi, yi, zi, s), c100 = h3(xi + 1, yi, zi, s), c010 = h3(xi, yi + 1, zi, s), c110 = h3(xi + 1, yi + 1, zi, s);
  float c001 = h3(xi, yi, zi + 1, s), c101 = h3(xi + 1, yi, zi + 1, s), c011 = h3(xi, yi + 1, zi + 1, s), c111 = h3(xi + 1, yi + 1, zi + 1, s);
  float x00 = c000 + (c100 - c000) * fx, x10 = c010 + (c110 - c010) * fx;
  float x01 = c001 + (c101 - c001) * fx, x11 = c011 + (c111 - c011) * fx;
  float y0 = x00 + (x10 - x00) * fy, y1 = x01 + (x11 - x01) * fy;
  return y0 + (y1 - y0) * fz;
}

int surfaceH(int x, int y) {
  if (abs(x - shx) <= 9 && abs(y - shy) <= 9) return 14;       // nen phang quanh phao dai
  float n = fbm2(x * 0.045f, y * 0.045f, gSeed + 1), m = fbm2(x * 0.013f, y * 0.013f, gSeed + 2);
  int h = (int)(5 + n * 8 + m * 6);
  float o = fbm2(x * 0.010f, y * 0.010f, gSeed + 3);              // dai duong
  if (o < 0.40f) {
    int oh = 3 + (int)(fmaxf(0.0f, o - 0.25f) / 0.15f * 4.5f);
    if (h > oh) h = oh;
  } else {
    float region = fbm2(x * 0.0035f, y * 0.0035f, gSeed + 4);
    if (region > 0.62f) {
      float ridge = 1.0f - fabsf(fbm2(x * 0.016f, y * 0.016f, gSeed + 8) - 0.5f) * 2.0f;
      float strength = fminf(1.0f, (region - 0.62f) * 2.6f);
      h += 3 + (int)(strength * 6.0f + ridge * 2.0f);
    }
  }
  if (h < 3) h = 3;
  if (h > 22) h = 22;
  return h;
}

void computeStronghold() {
  float a = h2(1, 2, gSeed) * 6.2831853f;
  float d = 100 + h2(3, 4, gSeed) * 50;
  shx = (int)(cosf(a) * d);
  shy = (int)(sinf(a) * d);
}

// phong cong End duoi long dat: 15x15, san z=3, tran z=9, 4 khung o giua 4 canh
void applyStronghold(int x, int y, uint8_t* c) {
  int dx = x - shx, dy = y - shy;
  if (abs(dx) > 7 || abs(dy) > 7) return;
  bool wall = (abs(dx) == 7 || abs(dy) == 7);
  for (int z = 3; z <= 9; z++) c[z] = (wall || z == 3 || z == 9) ? B_SBRICK : B_AIR;
  int ax = abs(dx), ay = abs(dy);
  if (imax(ax, ay) == 2 && !(ax == 2 && ay == 2)) c[4] = (ax == 0 || ay == 0) ? B_FRAME : B_SBRICK;
  if (ax == 5 && ay == 5) for (int z = 4; z <= 8; z++) c[z] = B_SBRICK;
  if (dx == -5 && dy == 0) for (int z = 4; z <= 13; z++) c[z] = B_AIR;   // gieng xuong
}

void genOverColumnBase(int x, int y, uint8_t* c) {
  memset(c, 0, CZ);
  int h = surfaceH(x, y);
  int family = biomeFamily(biomeAt(x, y));
  bool snow = biomeIsSnow(biomeAt(x, y));
  uint8_t top = (h <= 7) ? B_SAND : (family == BF_MOUNTAIN && !snow ? B_STONE :
                   (snow || h >= 20 ? B_SNOW : B_GRASS));
  for (int z = 0; z < h; z++) {
    uint8_t t;
    if (z == 0) t = B_BEDROCK;
    else if (z == 1) t = (h2(x, y, gSeed + 9) < 0.5f) ? B_BEDROCK : B_STONE;
    else if (z == h - 1) t = top;
    else if (z >= h - 4) t = (top == B_SAND) ? B_SAND : (h >= 18 ? B_STONE : B_DIRT);
    else t = B_STONE;
    if (z >= 2 && z <= h - 2) {
      float a = vn3(x * 0.085f, y * 0.085f, z * 0.14f, gSeed + 11);
      float b = vn3(x * 0.085f + 57, y * 0.085f + 31, z * 0.14f, gSeed + 12);
      bool cave = (fabsf(a - 0.5f) < 0.055f && fabsf(b - 0.5f) < 0.055f);
      if (!cave && z >= 3 && vn3(x * 0.05f, y * 0.05f, z * 0.09f, gSeed + 13) > 0.79f) cave = true;
      if (!cave && z >= 4 && z <= h - 3 &&
          vn3(x * 0.028f, y * 0.028f, z * 0.075f, gSeed + 14) > 0.74f) cave = true;
      if (!cave && z >= 3 && z <= h - 3 &&
          vn3(x * 0.021f, y * 0.021f, z * 0.055f, gSeed + 16) > 0.78f) cave = true;
      if (cave) t = (z <= 4) ? ((vn3(x * 0.04f, y * 0.04f, z * 0.2f, gSeed + 15) > 0.55f) ? B_WATER : B_LAVA) : B_AIR;
      else if (t == B_STONE) {
        float r = h3(x, y, z, gSeed + 20);
        if (r < 0.003f && z <= 6) t = B_DIAM;
        else if (r < 0.010f && z <= 10) t = B_GOLD;
        else if (r < 0.030f && z <= 16) t = B_IRON;
        else if (r < 0.075f && z <= 20) t = B_COAL;
        else if (r < 0.092f && z <= 8) t = B_RORE;
      }
    }
    c[z] = t;
  }
  // ho nuoc / dai duong: lap nuoc nguon toi muc nuoc bien
  for (int z = h; z < SEA_LEVEL; z++) c[z] = B_WATER;
  // cay (luoi 6x6, moi o toi da 1 cay)
  int gx = fdiv(x, 6), gy = fdiv(y, 6);
  int treeBiome = biomeAt(gx * 6 + 3, gy * 6 + 3);
  float treeChance = 0.0f;
  switch (biomeFamily(treeBiome)) {
    case BF_FOREST: treeChance = 0.82f; break;
    case BF_JUNGLE: treeChance = 0.92f; break;
    case BF_SWAMP: treeChance = 0.72f; break;
    case BF_MUSHROOM: treeChance = 0.75f; break;
    case BF_SNOW: treeChance = 0.42f; break;
    case BF_PLAINS: treeChance = 0.28f; break;
  }
  if (h2(gx, gy, gSeed + 32) < treeChance) {
    int ox = gx * 6 + 1 + (int)(h2(gx, gy, gSeed + 30) * 4), oy = gy * 6 + 1 + (int)(h2(gx, gy, gSeed + 31) * 4);
    if (abs(x - ox) <= 1 && abs(y - oy) <= 1) {
      int oh = surfaceH(ox, oy);
      if (oh >= 8 && oh <= 15 && biomeHasTrees(biomeAt(ox, oy))) {
        int dx = x - ox, dy = y - oy;
        if (dx == 0 && dy == 0) for (int z = oh; z < oh + 4 && z < CZ; z++) c[z] = B_LOG;
        for (int z = oh + 2; z <= oh + 4 && z < CZ; z++) {
          if (z == oh + 4 && abs(dx) + abs(dy) > 1) continue;
          if (c[z] == 0) c[z] = B_LEAVES;
        }
      }
    }
  }
  applyStronghold(x, y, c);
}

void genNetherColumn(int x, int y, uint8_t* c) {
  for (int z = 0; z < CZ; z++) {
    uint8_t t = B_AIR;
    if (z == 0 || z == CZ - 1) t = B_BEDROCK;
    else {
      float d = vn3(x * 0.05f, y * 0.05f, z * 0.10f, gSeed + 40) * 0.65f + vn3(x * 0.12f, y * 0.12f, z * 0.22f, gSeed + 41) * 0.35f;
      float bias = fabsf(z - 12.0f) / 11.0f * 0.20f;
      if (d + bias > 0.60f) t = B_NETH;
      else if (z <= 5) t = B_LAVA;
    }
    c[z] = t;
  }
  for (int z = 1; z < CZ - 1; z++) {
    if (c[z] != B_NETH) continue;
    if (z >= 16 && c[z - 1] == B_AIR && h3(x, y, z, gSeed + 44) < 0.05f) c[z] = B_GLOW;
    else if (h3(x, y, z, gSeed + 45) < 0.008f) c[z] = B_GOLD;
  }
}

void genEndColumn(int x, int y, uint8_t* c) {
  memset(c, 0, CZ);
  float r = sqrtf((float)(x * x + y * y));
  if (r <= 18.0f) {
    int bot = 8 + (int)(r / 18.0f * 4.0f);
    for (int z = bot; z <= 12; z++) c[z] = B_ENDST;
  }
  for (int k = 0; k < 6; k++) {
    float ax = cosf(k * 1.0472f) * 12.0f, ay = sinf(k * 1.0472f) * 12.0f;
    float dx = x - ax, dy = y - ay;
    if (dx * dx + dy * dy <= 4.8f) {
      int hh = 15 + (k * 3) % 7;
      for (int z = 13; z <= hh && z < CZ; z++) c[z] = B_OBS;
    }
  }
  // CHO SPAWN CUA NGUOI CHOI: san obsidian 5x5 tai (-14,0) + 4 cot den
  if (x >= -16 && x <= -12 && y >= -2 && y <= 2) {
    c[12] = B_OBS;
    for (int z = 13; z < 17 && z < CZ; z++) c[z] = B_AIR;
    if ((x == -16 || x == -12) && (y == -2 || y == 2)) { c[13] = B_OBS; c[14] = B_GLOW; }
  }
}

void recalcColumn(Chunk& ch, int lx, int ly) {
  const uint8_t* col = &ch.b[(ly * CW + lx) * CZ];
  int z = CZ - 1;
  while (z >= 0 && (col[z] == 0 || !BI[col[z]].solid)) z--;
  ch.hm[ly * CW + lx] = (uint8_t)(z + 1);
  ch.tm[ly * CW + lx] = (z >= 0) ? col[z] : 0;
}
void recalcAll(Chunk& ch) { for (int ly = 0; ly < CW; ly++) for (int lx = 0; lx < CW; lx++) recalcColumn(ch, lx, ly); }

void genChunk(Chunk& ch, int cx, int cy) {
  uint8_t col[CZ];
  for (int ly = 0; ly < CW; ly++) {
    for (int lx = 0; lx < CW; lx++) {
      int x = cx * CW + lx, y = cy * CW + ly;
      if (curDim == 0) genOverColumn(x, y, col);
      else if (curDim == 1) genNetherColumn(x, y, col);
      else genEndColumn(x, y, col);
      memcpy(&ch.b[(ly * CW + lx) * CZ], col, CZ);
    }
  }
}

// tim cho dat lien (khong nuoc, khong cay) gan goc toa do de sinh ra
void findLand(int& ox, int& oy) {
  uint8_t col[CZ];
  for (int r = 0; r <= 90; r++)
    for (int dx = -r; dx <= r; dx++)
      for (int dy = -r; dy <= r; dy++) {
        if (imax(abs(dx), abs(dy)) != r) continue;
        int h = surfaceH(dx, dy);
        if (h < 9 || h > 14 || inVillageFoot(dx, dy, 3) || biomeIsCorruption(biomeAt(dx, dy))) continue;
        genOverColumn(dx, dy, col);
        if (col[h] != 0) continue;
        ox = dx; oy = dy;
        return;
      }
  ox = 0; oy = 0;
}

// ======================= LUU FILE =======================
void closeWorldFile() { if (wfile) wfile.close(); nrec = 0; }

int findRec(uint8_t dim, int cx, int cy) {
  for (int i = 0; i < nrec; i++) if (ridx[i].dim == dim && ridx[i].cx == cx && ridx[i].cy == cy) return i;
  return -1;
}

void openWorldFile(int slot) {
  closeWorldFile();
  char p[16];
  snprintf(p, sizeof p, "/w%d.dat", slot);
  wfile = LittleFS.open(p, LittleFS.exists(p) ? "r+" : "w+");
  nrec = 0;
  if (!wfile) return;
  int n = (int)(wfile.size() / RECSZ);
  if (n > MAXREC) n = MAXREC;
  uint8_t hdr[6];
  for (int i = 0; i < n; i++) {
    wfile.seek((size_t)i * RECSZ);
    if (wfile.read(hdr, 6) != 6) break;
    ridx[nrec].dim = hdr[0];
    ridx[nrec].cx = (int16_t)(hdr[2] | (hdr[3] << 8));
    ridx[nrec].cy = (int16_t)(hdr[4] | (hdr[5] << 8));
    nrec++;
  }
}

bool writeChunkRec(Chunk& c) {
  if (!wfile) return false;
  int i = findRec((uint8_t)curDim, c.cx, c.cy);
  if (i < 0) {
    if (nrec >= MAXREC) return false;
    i = nrec++;
    ridx[i].dim = (uint8_t)curDim; ridx[i].cx = c.cx; ridx[i].cy = c.cy;
  }
  uint8_t hdr[6] = {(uint8_t)curDim, 0, (uint8_t)(c.cx & 255), (uint8_t)((c.cx >> 8) & 255), (uint8_t)(c.cy & 255), (uint8_t)((c.cy >> 8) & 255)};
  wfile.seek((size_t)i * RECSZ);
  wfile.write(hdr, 6);
  wfile.write(c.b, CW * CW * CZ);
  return true;
}

bool readChunkRec(int cx, int cy, Chunk& c) {
  int i = findRec((uint8_t)curDim, cx, cy);
  if (i < 0 || !wfile) return false;
  wfile.seek((size_t)i * RECSZ + 6);
  return wfile.read(c.b, CW * CW * CZ) == CW * CW * CZ;
}

bool writeMeta(int slot, const SaveMeta& m) {
  char p[16];
  snprintf(p, sizeof p, "/m%d.bin", slot);
  File f = LittleFS.open(p, "w");
  if (!f) return false;
  f.write((const uint8_t*)&m, sizeof m);
  f.close();
  return true;
}

bool readMeta(int slot, SaveMeta& m) {
  char p[16];
  snprintf(p, sizeof p, "/m%d.bin", slot);
  if (!fsOk || !LittleFS.exists(p)) return false;
  File f = LittleFS.open(p, "r");
  if (!f) return false;
  size_t n = f.read((uint8_t*)&m, sizeof m);
  f.close();
  return n == sizeof m && m.magic == SAVE_MAGIC;
}

void deleteSlot(int slot) {
  char p[16];
  if (curSlot == slot) closeWorldFile();
  snprintf(p, sizeof p, "/m%d.bin", slot); LittleFS.remove(p);
  snprintf(p, sizeof p, "/w%d.dat", slot); LittleFS.remove(p);
}

// ======================= TRUY CAP KHOI =======================
Chunk* chunkAtW(int x, int y) {
  Chunk& c = chunks[umod(x >> 3, CD)][umod(y >> 3, CD)];
  return (c.loaded && c.cx == (x >> 3) && c.cy == (y >> 3)) ? &c : nullptr;
}

// tra 255 neu chunk chua nap
uint8_t getB(int x, int y, int z) {
  if (z < 0) return (curDim == 2) ? B_AIR : B_BEDROCK;
  if (z >= CZ) return B_AIR;
  Chunk* c = chunkAtW(x, y);
  if (!c) return 255;
  return c->b[((y & 7) * CW + (x & 7)) * CZ + z];
}

void fluidKick1(int x, int y, int z) {
  if (z < 0 || z >= CZ || fqN >= FQ) return;
  fq[fqT].x = (int16_t)x; fq[fqT].y = (int16_t)y; fq[fqT].z = (uint8_t)z;
  fqT = (fqT + 1) % FQ;
  fqN++;
}
void fluidKick(int x, int y, int z) {
  fluidKick1(x, y, z);
  fluidKick1(x + 1, y, z); fluidKick1(x - 1, y, z);
  fluidKick1(x, y + 1, z); fluidKick1(x, y - 1, z);
  fluidKick1(x, y, z + 1); fluidKick1(x, y, z - 1);
}

bool setB(int x, int y, int z, uint8_t t) {
  if (z < 0 || z >= CZ) return false;
  Chunk* c = chunkAtW(x, y);
  if (!c) return false;
  c->b[((y & 7) * CW + (x & 7)) * CZ + z] = t;
  c->dirty = true;
  recalcColumn(*c, x & 7, y & 7);
  fluidKick(x, y, z);
  rsKick(x, y, z);
  return true;
}

bool solidB(uint8_t b) { return b == 255 || (b < NBLOCK && BI[b].solid); }
bool solidAt(int x, int y, int z) { return solidB(getB(x, y, z)); }
int colHeight(int x, int y) { Chunk* c = chunkAtW(x, y); return c ? c->hm[(y & 7) * CW + (x & 7)] : 0; }
int fluidKindAtP(float x, float y, float z) {
  uint8_t b = getB((int)floorf(x), (int)floorf(y), (int)floorf(z));
  return (b == 255) ? 0 : fluidKind(b);
}

// ======================= VAT LY NUOC / LAVA =======================
void fluidStep(int x, int y, int z) {
  static const int8_t D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  uint8_t b = getB(x, y, z);
  if (b == 255) return;
  int bk = fluidKind(b);
  if (b != 0 && bk == 0) return;                       // khoi ran: bo qua

  if (bk == 2) {                                       // lava gap nuoc
    bool w = fluidKind(getB(x, y, z + 1)) == 1;
    for (int d = 0; d < 4 && !w; d++) w = (fluidKind(getB(x + D[d][0], y + D[d][1], z)) == 1);
    if (w) { setB(x, y, z, fluidLevel(b) == 0 ? B_OBS : B_COBBLE); return; }
  }
  if (bk != 0 && fluidLevel(b) == 0) return;           // nguon ben vung

  for (int k = 1; k <= 2; k++) {
    if (bk != 0 && k != bk) continue;
    int lv = -1;
    if (fluidKind(getB(x, y, z + 1)) == k) lv = 1;     // dang roi tu tren xuong
    else {
      int best = 99, src = 0;
      for (int d = 0; d < 4; d++) {
        int nx = x + D[d][0], ny = y + D[d][1];
        uint8_t nb = getB(nx, ny, z);
        if (fluidKind(nb) != k) continue;
        int L = fluidLevel(nb);
        if (L == 0) src++;
        uint8_t bl = getB(nx, ny, z - 1);
        bool supported = solidB(bl) || (fluidKind(bl) != 0 && fluidLevel(bl) == 0);
        if (!supported) continue;
        if (L + 1 < best) best = L + 1;
      }
      if (best <= fluidMax(k)) lv = best;
      if (k == 1 && src >= 2) {
        uint8_t bl = getB(x, y, z - 1);
        if (solidB(bl) || (fluidKind(bl) == 1 && fluidLevel(bl) == 0)) lv = 0;
      }
    }
    if (lv >= 0) {
      uint8_t nid = fluidId(k, lv);
      if (b != nid) setB(x, y, z, nid);
      return;
    }
  }
  if (bk != 0) setB(x, y, z, B_AIR);                   // dong khong con nguon -> kho
}

void fluidUpdate(float dt) {
  fluidAcc += dt;
  if (fluidAcc < 0.2f) return;
  fluidAcc = 0;
  fluidPhase++;
  int n = imin(fqN, 40);
  for (int i = 0; i < n; i++) {
    FCell c = fq[fqH];
    fqH = (fqH + 1) % FQ;
    fqN--;
    uint8_t b = getB(c.x, c.y, c.z);
    if (b == 255) continue;
    int bk = fluidKind(b);
    if (bk != 1) {                                     // lava chay cham hon (moi 4 nhip)
      bool lavaRel = (bk == 2) || fluidKind(getB(c.x, c.y, c.z + 1)) == 2 || fluidKind(getB(c.x + 1, c.y, c.z)) == 2 ||
                     fluidKind(getB(c.x - 1, c.y, c.z)) == 2 || fluidKind(getB(c.x, c.y + 1, c.z)) == 2 || fluidKind(getB(c.x, c.y - 1, c.z)) == 2;
      if (lavaRel && (fluidPhase & 3)) { fluidKick1(c.x, c.y, c.z); continue; }
    }
    fluidStep(c.x, c.y, c.z);
  }
}

// ======================================================================
//   REDSTONE: day, duoc, can gat, nut, ban dap, den, cua sat, bo lap, piston, TNT
//   Moi trang thai nam trong ID khoi (khong can metadata) -> tu luu cung the gioi.
//   Mo phong theo nhip 0.1s: hang doi danh gia lai + lich tre (duoc, bo lap, nut...).
// ======================================================================
#define RQ 1024
#define RSS 64
struct RCell { int16_t x, y; uint8_t z; };
struct RSched { int16_t x, y; uint8_t z, t, act; bool used; };
static RCell rq[RQ];
static int rqH = 0, rqT = 0, rqN = 0;
static RSched rss[RSS];
static float rsAcc = 0;

static const int8_t DX6[6] = {1, -1, 0, 0, 0, 0};      // 0:+X 1:-X 2:+Y 3:-Y 4:+Z 5:-Z (giong mat khoi)
static const int8_t DY6[6] = {0, 0, 1, -1, 0, 0};
static const int8_t DZ6[6] = {0, 0, 0, 0, 1, -1};
static const uint8_t HDIR[4] = {0, 2, 1, 3};           // huong bo lap 0:+X 1:+Y 2:-X 3:-Y -> chi so mat

bool isWireB(uint8_t b) { return b >= B_RWIRE && b < B_RWIRE + 16; }
bool isTorchB(uint8_t b) { return b == B_RTORCH || b == B_RTORCHX; }
bool isRepB(uint8_t b) { return b >= B_REP && b < B_REP + 32; }
bool isPistB(uint8_t b) { return b >= B_PIST && b < B_PIST + 36; }
bool isDoorB(uint8_t b) { return b == B_DOORC || b == B_DOORO; }
bool isRsComp(uint8_t b) { return b >= B_RWIRE && b < NBLOCK; }
bool rsThin(uint8_t b) {
  return isWireB(b) || isTorchB(b) || b == B_LEVER || b == B_LEVERON || b == B_BUTTON || b == B_BUTTONON ||
         b == B_PLATE || b == B_PLATEON || isRepB(b);
}
// khoi dan dien (da, dat, go...): nhan va truyen dien. Kinh, la, den, piston, cua khong dan.
bool rsConduit(uint8_t b) {
  if (b == 0 || b == 255 || b > B_RORE) return false;
  return BI[b].solid && b != B_GLASS && b != B_LEAVES && b != B_CORAL;
}
bool rsVariant(int id) {                               // bien the trang thai: khong dua vao kho do
  if (id > B_RWIRE && id < B_RWIRE + 16) return true;
  if (id == B_RTORCHX || id == B_LEVERON || id == B_BUTTONON || id == B_PLATEON || id == B_LAMPON || id == B_DOORO || id == B_TNTL) return true;
  if (id > B_REP && id < B_REP + 32) return true;
  if (id >= B_PIST && id < B_PIST + 36 && id != B_PIST && id != B_PIST + 18) return true;
  return false;
}

// ---------- hang doi ----------
void rsEnqueue(int x, int y, int z) {
  if (rqN >= RQ || z < 0 || z >= CZ) return;
  for (int k = 1; k <= 10 && k <= rqN; k++) {
    RCell& q = rq[(rqT - k + RQ) % RQ];
    if (q.x == x && q.y == y && q.z == z) return;
  }
  rq[rqT].x = (int16_t)x; rq[rqT].y = (int16_t)y; rq[rqT].z = (uint8_t)z;
  rqT = (rqT + 1) % RQ;
  rqN++;
}
void rsKick(int x, int y, int z) {                     // goi khi 1 khoi doi: danh gia lai cac o redstone lan can
  for (int dx = -1; dx <= 1; dx++)
    for (int dy = -1; dy <= 1; dy++)
      for (int dz = -1; dz <= 1; dz++)
        if (isRsComp(getB(x + dx, y + dy, z + dz))) rsEnqueue(x + dx, y + dy, z + dz);
  for (int d = 0; d < 6; d++) {
    int nx = x + DX6[d] * 2, ny = y + DY6[d] * 2, nz = z + DZ6[d] * 2;
    if (isRsComp(getB(nx, ny, nz))) rsEnqueue(nx, ny, nz);
  }
}
void rsReset() {
  rqH = rqT = rqN = 0;
  for (int i = 0; i < RSS; i++) rss[i].used = false;
}
void rsScanChunk(Chunk& c) {                           // chunk moi nap: danh gia lai moi thanh phan (trang thai cu)
  for (int ly = 0; ly < CW; ly++)
    for (int lx = 0; lx < CW; lx++)
      for (int z = 0; z < CZ; z++) {
        uint8_t b = c.b[(ly * CW + lx) * CZ + z];
        if (b >= B_RWIRE && b < NBLOCK && b != B_RBLOCK) rsEnqueue(c.cx * CW + lx, c.cy * CW + ly, z);
      }
}
void rsSched(int x, int y, int z, int t, int act) {
  int fr = -1;
  for (int i = 0; i < RSS; i++) {
    if (rss[i].used) {
      if (rss[i].x == x && rss[i].y == y && rss[i].z == z && rss[i].act == act) { if (t < rss[i].t) rss[i].t = (uint8_t)t; return; }
    } else if (fr < 0) fr = i;
  }
  if (fr < 0) return;
  rss[fr].used = true; rss[fr].x = (int16_t)x; rss[fr].y = (int16_t)y; rss[fr].z = (uint8_t)z;
  rss[fr].t = (uint8_t)(t < 1 ? 1 : t); rss[fr].act = (uint8_t)act;
}

// ---------- ket noi day ----------
int wireConn(int x, int y, int z, bool* c) {           // 4 huong ngang (chi so 0..3)
  int n = 0;
  bool upFree = !solidAt(x, y, z + 1);
  for (int d = 0; d < 4; d++) {
    int nx = x + DX6[d], ny = y + DY6[d];
    uint8_t b = getB(nx, ny, z);
    bool ok = false;
    if (b != 255) {
      if (isWireB(b) || isTorchB(b) || b == B_LEVER || b == B_LEVERON || b == B_BUTTON || b == B_BUTTONON ||
          b == B_PLATE || b == B_PLATEON || b == B_RBLOCK) ok = true;
      else if (isRepB(b)) { int fd = HDIR[((b - B_REP) % 8) / 2]; ok = (fd == d || fd == (d ^ 1)); }
      if (!ok && upFree && isWireB(getB(nx, ny, z + 1))) ok = true;
      if (!ok && !solidB(b) && isWireB(getB(nx, ny, z - 1))) ok = true;
    }
    c[d] = ok;
    if (ok) n++;
  }
  return n;
}
bool wirePoints(int x, int y, int z, int d) {          // day co dan dien ve huong d khong
  bool c[4];
  int n = wireConn(x, y, z, c);
  if (n == 0) return true;
  if (n == 1) { for (int e = 0; e < 4; e++) if (c[e]) return d == e || d == (e ^ 1); }
  return c[d];
}

// ---------- tinh dien ----------
// nguon "manh": can gat, nut, ban dap, khoi do, duoc, bo lap (khong phai day / khoi dan)
int srcStrongOut(uint8_t b, int dirToCell) {
  if (b == B_LEVERON || b == B_BUTTONON || b == B_PLATEON || b == B_RBLOCK) return 15;
  if (b == B_RTORCH) return dirToCell == 5 ? 0 : 15;
  if (isRepB(b) && ((b - B_REP) & 1)) return (HDIR[((b - B_REP) % 8) / 2] == dirToCell) ? 15 : 0;
  return 0;
}
int strongIn(int x, int y, int z) {
  int p = 0;
  for (int d = 0; d < 6; d++) {
    uint8_t b = getB(x + DX6[d], y + DY6[d], z + DZ6[d]);
    if (b == 255 || b == 0) continue;
    int o = srcStrongOut(b, d ^ 1);
    if (o > p) p = o;
  }
  return p;
}
int weakIn(int x, int y, int z) {                      // day dan dien tro vao khoi / nam tren khoi
  int p = 0;
  for (int d = 0; d < 4; d++) {
    int nx = x + DX6[d], ny = y + DY6[d];
    uint8_t b = getB(nx, ny, z);
    if (isWireB(b) && b > B_RWIRE && wirePoints(nx, ny, z, d ^ 1)) p = imax(p, b - B_RWIRE);
  }
  uint8_t u = getB(x, y, z + 1);
  if (isWireB(u) && u > B_RWIRE) p = imax(p, u - B_RWIRE);
  return p;
}
// cong suat o (x,y,z) loai b dua toi o ke nam o huong dirToCell. forWire: dich la day (khoi chi truyen dien manh)
int cellOut(int x, int y, int z, uint8_t b, int dirToCell, bool forWire) {
  if (isWireB(b)) {
    int l = b - B_RWIRE;
    if (!l || forWire) return 0;
    if (dirToCell == 5) return l;
    if (dirToCell < 4 && wirePoints(x, y, z, dirToCell)) return l;
    return 0;
  }
  int s = srcStrongOut(b, dirToCell);
  if (s) return s;
  if (rsConduit(b)) {
    int p = strongIn(x, y, z);
    if (!forWire) p = imax(p, weakIn(x, y, z));
    return p;
  }
  return 0;
}
int powerInto(int x, int y, int z, int skipDir) {
  int p = 0;
  for (int d = 0; d < 6; d++) {
    if (d == skipDir) continue;
    int nx = x + DX6[d], ny = y + DY6[d], nz = z + DZ6[d];
    uint8_t b = getB(nx, ny, nz);
    if (b == 255 || b == 0) continue;
    int o = cellOut(nx, ny, nz, b, d ^ 1, false);
    if (o > p) p = o;
  }
  return p;
}
int wireTarget(int x, int y, int z) {
  int p = 0;
  for (int d = 0; d < 6; d++) {
    int nx = x + DX6[d], ny = y + DY6[d], nz = z + DZ6[d];
    uint8_t b = getB(nx, ny, nz);
    if (b == 255 || b == 0) continue;
    int o = cellOut(nx, ny, nz, b, d ^ 1, true);
    if (o > p) p = o;
  }
  bool upFree = !solidAt(x, y, z + 1);
  for (int d = 0; d < 4; d++) {
    int nx = x + DX6[d], ny = y + DY6[d];
    uint8_t b = getB(nx, ny, z);
    if (isWireB(b)) p = imax(p, b - B_RWIRE - 1);
    if (upFree) { uint8_t u = getB(nx, ny, z + 1); if (isWireB(u)) p = imax(p, u - B_RWIRE - 1); }
    if (b != 255 && !solidB(b)) { uint8_t lo = getB(nx, ny, z - 1); if (isWireB(lo)) p = imax(p, lo - B_RWIRE - 1); }
  }
  return p;
}

// ---------- ban dap / no / piston ----------
void rsBreakFloat(int x, int y, int z) {               // thanh phan mat dien ruc nen
  uint8_t b = getB(x, y, z);
  setB(x, y, z, B_AIR);
  float dx = x - px, dy = y - py;
  if (dx * dx + dy * dy < 100.0f && BI[b].drop) addItem(BI[b].drop, 1);
}

bool plateOccupied(int x, int y, int z) {
  if (!deadUntil && (int)floorf(px) == x && (int)floorf(py) == y && (int)floorf(pz + 0.05f) == z) return true;
  for (int i = 0; i < MAXE; i++) {
    Ent& e = ents[i];
    if (e.alive && (int)floorf(e.x) == x && (int)floorf(e.y) == y && e.z > z - 0.3f && e.z < z + 0.9f) return true;
  }
  return false;
}
void plateTry(float fx, float fy, float fz) {
  int x = (int)floorf(fx), y = (int)floorf(fy), z = (int)floorf(fz + 0.05f);
  if (getB(x, y, z) == B_PLATE) { setB(x, y, z, B_PLATEON); rsSched(x, y, z, 3, 2); }
}

void rsExplode(int cx, int cy, int cz) {
  const float R = 3.3f;
  for (int dx = -3; dx <= 3; dx++)
    for (int dy = -3; dy <= 3; dy++)
      for (int dz = -3; dz <= 3; dz++) {
        if (dx * dx + dy * dy + dz * dz > R * R) continue;
        int x = cx + dx, y = cy + dy, z = cz + dz;
        uint8_t b = getB(x, y, z);
        if (b == 0 || b == 255 || fluidKind(b) != 0) continue;
        if (b == B_TNT || b == B_TNTL) {
          if (dx || dy || dz) { setB(x, y, z, B_TNTL); rsSched(x, y, z, 2 + random(3), 3); }
          continue;
        }
        if (BI[b].hard < 0 || b == B_OBS) continue;
        setB(x, y, z, B_AIR);
      }
  setB(cx, cy, cz, B_AIR);
  float fx = cx + 0.5f, fy = cy + 0.5f, fz = cz + 0.5f;
  float dp = sqrtf((px - fx) * (px - fx) + (py - fy) * (py - fy) + (pz + 0.9f - fz) * (pz + 0.9f - fz));
  if (dp < 7.0f) damagePlayer((int)(14.0f * (1.0f - dp / 7.0f)) + 1);
  for (int i = 0; i < MAXE; i++) {
    if (!ents[i].alive) continue;
    float d = sqrtf((ents[i].x - fx) * (ents[i].x - fx) + (ents[i].y - fy) * (ents[i].y - fy) + (ents[i].z + 0.5f - fz) * (ents[i].z + 0.5f - fz));
    if (d < 7.0f) hurtEnt(i, (int)(16.0f * (1.0f - d / 7.0f)) + 1);
  }
  flash = 0.3f;
}

bool rsPushable(uint8_t b) {
  if (b == 0 || b == 255 || !BI[b].solid) return false;
  if (b == B_BEDROCK || b == B_OBS || b == B_FRAME || b == B_FRAMEE) return false;
  if (isPistB(b) && ((b - B_PIST) % 18) / 6 != 0) return false;           // piston dang mo / dau piston
  return true;
}
bool rsCrushable(uint8_t b) {
  if (b == 255) return false;
  if (b == 0 || fluidKind(b) != 0) return true;
  return !BI[b].solid && b != B_PORTAL && b != B_EPORTAL;
}
void pushActors(int cx, int cy, int cz, int dx, int dy, int dz) {
  if (overlapsPlayer(cx, cy, cz)) { px += dx; py += dy; pz += dz; vz = 0; }
  for (int i = 0; i < MAXE; i++) {
    Ent& e = ents[i];
    if (!e.alive) continue;
    if ((int)floorf(e.x) == cx && (int)floorf(e.y) == cy && e.z > cz - 1.0f && e.z < cz + 1.0f) {
      e.x += dx; e.y += dy; e.z += dz; if (dz > 0) e.vz = 5.0f;
    }
  }
}
void pistExtend(int x, int y, int z, int sk, int f) {
  int dx = DX6[f], dy = DY6[f], dz = DZ6[f];
  int n = 0;
  for (int i = 1; i <= 13; i++) {
    uint8_t b = getB(x + dx * i, y + dy * i, z + dz * i);
    if (rsCrushable(b)) { n = i; break; }
    if (!rsPushable(b) || i == 13) return;
  }
  if (n == 0) return;
  for (int j = n - 1; j >= 1; j--) {                   // doi tung khoi ve phia truoc, tu xa ve gan
    int sx = x + dx * j, sy = y + dy * j, sz = z + dz * j;
    uint8_t pb = getB(sx, sy, sz);
    pushActors(sx + dx, sy + dy, sz + dz, dx, dy, dz);
    setB(sx + dx, sy + dy, sz + dz, pb);
  }
  pushActors(x + dx, y + dy, z + dz, dx, dy, dz);
  setB(x + dx, y + dy, z + dz, (uint8_t)(B_PIST + sk * 18 + 12 + f));      // dau piston
  setB(x, y, z, (uint8_t)(B_PIST + sk * 18 + 6 + f));                      // than piston (dang mo)
  if (collides(px, py, pz)) { pz += 1.0f; if (collides(px, py, pz)) damagePlayer(4); }
}
void pistRetract(int x, int y, int z, int sk, int f) {
  int dx = DX6[f], dy = DY6[f], dz = DZ6[f];
  int hx = x + dx, hy = y + dy, hz = z + dz;
  if (getB(hx, hy, hz) == B_PIST + sk * 18 + 12 + f) {
    uint8_t b2 = getB(hx + dx, hy + dy, hz + dz);
    if (sk && rsPushable(b2)) { setB(hx, hy, hz, b2); setB(hx + dx, hy + dy, hz + dz, B_AIR); }   // piston dinh: keo khoi ve
    else setB(hx, hy, hz, B_AIR);
  }
  setB(x, y, z, (uint8_t)(B_PIST + sk * 18 + f));
}
void rsEvalPiston(int x, int y, int z, uint8_t b) {
  int o = b - B_PIST, sk = o / 18, r = o % 18, st = r / 6, f = r % 6;
  int dx = DX6[f], dy = DY6[f], dz = DZ6[f];
  if (st == 0) {
    if (powerInto(x, y, z, f) > 0) pistExtend(x, y, z, sk, f);
  } else if (st == 1) {
    uint8_t hb2 = getB(x + dx, y + dy, z + dz);
    if (hb2 != 255 && hb2 != B_PIST + sk * 18 + 12 + f) { setB(x, y, z, (uint8_t)(B_PIST + sk * 18 + f)); return; }
    if (powerInto(x, y, z, f) == 0) pistRetract(x, y, z, sk, f);
  } else {
    uint8_t bb = getB(x - dx, y - dy, z - dz);
    if (bb != 255 && bb != B_PIST + sk * 18 + 6 + f) setB(x, y, z, B_AIR);
  }
}

// ---------- danh gia 1 o ----------
void rsEval(int x, int y, int z, bool fs) {
  uint8_t b = getB(x, y, z);
  if (b == 255 || b == 0) return;
  if (isWireB(b)) {
    if (!solidAt(x, y, z - 1)) { rsBreakFloat(x, y, z); return; }
    int t = wireTarget(x, y, z);
    if (t > 15) t = 15;
    if (t < 0) t = 0;
    if (t != b - B_RWIRE) setB(x, y, z, (uint8_t)(B_RWIRE + t));
    return;
  }
  if (isTorchB(b)) {
    if (!solidAt(x, y, z - 1)) { rsBreakFloat(x, y, z); return; }
    uint8_t below = getB(x, y, z - 1);
    bool in = false;
    if (rsConduit(below)) in = strongIn(x, y, z - 1) > 0 || weakIn(x, y, z - 1) > 0;
    else if (below == B_RBLOCK) in = true;
    bool want = !in, cur = (b == B_RTORCH);
    if (want != cur) { if (fs) setB(x, y, z, want ? B_RTORCH : B_RTORCHX); else rsSched(x, y, z, 2, 0); }
    return;
  }
  if (isRepB(b)) {
    if (!solidAt(x, y, z - 1)) { rsBreakFloat(x, y, z); return; }
    int o = b - B_REP, dl = o / 8 + 1, fc = (o % 8) / 2;
    bool on = (o & 1);
    int fd = HDIR[fc], bd = fd ^ 1;
    int bx = x + DX6[bd], by = y + DY6[bd];
    uint8_t bb = getB(bx, by, z);
    bool in = (bb != 255 && bb != 0 && cellOut(bx, by, z, bb, fd, false) > 0);
    if (in != on) { if (fs) setB(x, y, z, (uint8_t)(B_REP + (dl - 1) * 8 + fc * 2 + (in ? 1 : 0))); else rsSched(x, y, z, dl * 2, 0); }
    return;
  }
  if (b == B_LEVER || b == B_LEVERON || b == B_BUTTON || b == B_PLATE) {
    if (!solidAt(x, y, z - 1)) rsBreakFloat(x, y, z);
    return;
  }
  if (b == B_BUTTONON) { rsSched(x, y, z, 10, 1); return; }
  if (b == B_PLATEON) { rsSched(x, y, z, 3, 2); return; }
  if (b == B_LAMP || b == B_LAMPON) {
    bool p = powerInto(x, y, z, -1) > 0;
    if (p != (b == B_LAMPON)) setB(x, y, z, p ? B_LAMPON : B_LAMP);
    return;
  }
  if (isDoorB(b)) {
    int z2 = isDoorB(getB(x, y, z + 1)) ? z + 1 : z - 1;
    bool p = powerInto(x, y, z, -1) > 0 || powerInto(x, y, z2, -1) > 0;
    uint8_t want = p ? B_DOORO : B_DOORC;
    if (want == B_DOORC && (overlapsPlayer(x, y, z) || overlapsPlayer(x, y, z2))) { rsSched(x, y, z, 5, 0); return; }
    if (b != want) setB(x, y, z, want);
    uint8_t pb = getB(x, y, z2);
    if (isDoorB(pb) && pb != want) setB(x, y, z2, want);
    return;
  }
  if (isPistB(b)) { rsEvalPiston(x, y, z, b); return; }
  if (b == B_TNT) {
    if (powerInto(x, y, z, -1) > 0) { setB(x, y, z, B_TNTL); rsSched(x, y, z, 4, 3); }
    return;
  }
  if (b == B_TNTL) { rsSched(x, y, z, 4, 3); return; }
}

void rsFire(int x, int y, int z, int act) {
  uint8_t b = getB(x, y, z);
  if (b == 255) return;
  if (act == 0) rsEval(x, y, z, true);
  else if (act == 1) { if (b == B_BUTTONON) setB(x, y, z, B_BUTTON); }
  else if (act == 2) {
    if (b == B_PLATEON) { if (plateOccupied(x, y, z)) rsSched(x, y, z, 3, 2); else setB(x, y, z, B_PLATE); }
  } else if (act == 3) { if (b == B_TNTL || b == B_TNT) rsExplode(x, y, z); }
}

void rsUpdate(float dt) {
  rsAcc += dt;
  if (rsAcc < 0.1f) return;
  rsAcc -= 0.1f;
  if (rsAcc > 0.3f) rsAcc = 0;
  if (!deadUntil) plateTry(px, py, pz);
  for (int i = 0; i < MAXE; i++) if (ents[i].alive) plateTry(ents[i].x, ents[i].y, ents[i].z);
  for (int i = 0; i < RSS; i++) {
    if (!rss[i].used) continue;
    if (rss[i].t > 0) rss[i].t--;
    if (rss[i].t == 0) {
      rss[i].used = false;
      rsFire(rss[i].x, rss[i].y, rss[i].z, rss[i].act);
    }
  }
  int steps = 0;
  while (rqN > 0 && steps < 800) {
    RCell c = rq[rqH];
    rqH = (rqH + 1) % RQ;
    rqN--;
    rsEval(c.x, c.y, c.z, false);
    steps++;
  }
}

// ---------- tuong tac / dat / pha ----------
bool rsInteract(int x, int y, int z, uint8_t b) {
  if (b == B_LEVER || b == B_LEVERON) { setB(x, y, z, b == B_LEVER ? B_LEVERON : B_LEVER); return true; }
  if (b == B_BUTTON) { setB(x, y, z, B_BUTTONON); rsSched(x, y, z, 10, 1); return true; }
  if (b == B_BUTTONON) return true;
  if (isRepB(b)) {
    int o = b - B_REP, dl = (o / 8 + 1) & 3, rest = o % 8;
    setB(x, y, z, (uint8_t)(B_REP + dl * 8 + rest));
    char m[32];
    snprintf(m, sizeof m, "Độ trễ bộ lặp: %d", dl + 1);
    setMsg(m);
    return true;
  }
  return false;
}

int rsPlaceId(int id, int x, int y, int z) {           // -1 = khong dat duoc
  if (id == B_RWIRE || id == B_RTORCH || id == B_LEVER || id == B_BUTTON || id == B_PLATE || id == B_REP || id == B_DOORC) {
    uint8_t below = getB(x, y, z - 1);
    if (below == 255 || !BI[below].solid) { setMsg("Cần đặt lên mặt khối rắn"); return -1; }
  }
  if (id == B_REP) return B_REP + (((int)floorf(yaw / 1.5708f + 0.5f)) & 3) * 2;
  if (id == B_PIST || id == B_PIST + 18) {
    float cp = cosf(pitch), fx = cosf(yaw) * cp, fy = sinf(yaw) * cp, fz = sinf(pitch);
    float ax = fabsf(fx), ay = fabsf(fy), az = fabsf(fz);
    int f;
    if (az >= ax && az >= ay) f = fz > 0 ? 4 : 5;
    else if (ax >= ay) f = fx > 0 ? 0 : 1;
    else f = fy > 0 ? 2 : 3;
    return id + f;
  }
  if (id == B_DOORC && getB(x, y, z + 1) != 0) return -1;
  return id;
}

void rsBeforeBreak(int x, int y, int z, uint8_t b) {
  if (isDoorB(b)) {
    if (isDoorB(getB(x, y, z + 1))) setB(x, y, z + 1, B_AIR);
    else if (isDoorB(getB(x, y, z - 1))) setB(x, y, z - 1, B_AIR);
  } else if (isPistB(b)) {
    int o = b - B_PIST, sk = o / 18, r = o % 18, st = r / 6, f = r % 6;
    int dx = DX6[f], dy = DY6[f], dz = DZ6[f];
    if (st == 1) { if (getB(x + dx, y + dy, z + dz) == B_PIST + sk * 18 + 12 + f) setB(x + dx, y + dy, z + dz, B_AIR); }
    else if (st == 2) { if (getB(x - dx, y - dy, z - dz) == B_PIST + sk * 18 + 6 + f) setB(x - dx, y - dy, z - dz, (uint8_t)(B_PIST + sk * 18 + f)); }
  }
}

// ---------- ve: day + cac vat mong ----------
static void wireRect(int wx, int wy, float zz, float x0, float y0, float x1, float y1, float r, float g, float bl, bool em) {
  V3 w[4] = {{wx + x0, wy + y0, zz}, {wx + x1, wy + y0, zz}, {wx + x1, wy + y1, zz}, {wx + x0, wy + y1, zz}};
  drawQuadW(w, 4, r, g, bl, -1.0f, em, false, 0);
}
void drawWire(int wx, int wy, int z, int lvl) {
  bool c[4];
  int n = wireConn(wx, wy, z, c);
  float zz = z + 0.03f;
  float r = lvl ? 120.0f + 9.0f * lvl : 72.0f, g = lvl > 9 ? (lvl - 9) * 6.0f : 6.0f, bl = 8.0f;
  bool em = lvl > 0;
  if (n == 0) wireRect(wx, wy, zz, 0.25f, 0.25f, 0.75f, 0.75f, r, g, bl, em);
  else wireRect(wx, wy, zz, 0.35f, 0.35f, 0.65f, 0.65f, r, g, bl, em);
  if (c[0]) wireRect(wx, wy, zz, 0.65f, 0.35f, 1.0f, 0.65f, r, g, bl, em);
  if (c[1]) wireRect(wx, wy, zz, 0.0f, 0.35f, 0.35f, 0.65f, r, g, bl, em);
  if (c[2]) wireRect(wx, wy, zz, 0.35f, 0.65f, 0.65f, 1.0f, r, g, bl, em);
  if (c[3]) wireRect(wx, wy, zz, 0.35f, 0.0f, 0.65f, 0.35f, r, g, bl, em);
}
bool rsThinDraw(int i, int j, int z, int wx, int wy, uint8_t b) {
  static const uint8_t wood[3] = {115, 85, 52}, gray[3] = {135, 135, 140}, dgray[3] = {88, 88, 94}, iron[3] = {205, 205, 212};
  static const uint8_t redOn[3] = {255, 70, 45}, redOff[3] = {115, 22, 18}, plateC[3] = {160, 128, 84};
  float cx = wx + 0.5f, cy = wy + 0.5f;
  if (isWireB(b)) { drawWire(wx, wy, z, b - B_RWIRE); return true; }
  if (isTorchB(b)) {
    bool on = (b == B_RTORCH);
    drawBox(cx, cy, 0, 0, 0, 0.06f, 0.06f, z, z + 0.5f, wood, 0, false);
    drawBox(cx, cy, 0, 0, 0, 0.09f, 0.09f, z + 0.4f, z + 0.62f, on ? redOn : redOff, 0, on);
    return true;
  }
  if (b == B_LEVER || b == B_LEVERON) {
    bool on = (b == B_LEVERON);
    drawBox(cx, cy, 0, 0, 0, 0.2f, 0.14f, z, z + 0.1f, gray, 0, false);
    drawLimb(cx, cy, 0, 0, 0, 0.035f, 0.035f, 0, z + 0.08f, 0, 0.42f, on ? 0.7f : -0.7f, wood, 0, false);
    return true;
  }
  if (b == B_BUTTON || b == B_BUTTONON) {
    drawBox(cx, cy, 0, 0, 0, 0.16f, 0.1f, z, z + (b == B_BUTTONON ? 0.07f : 0.14f), gray, 0, false);
    return true;
  }
  if (b == B_PLATE || b == B_PLATEON) {
    drawBox(cx, cy, 0, 0, 0, 0.4f, 0.4f, z, z + (b == B_PLATEON ? 0.02f : 0.06f), plateC, 0, false);
    return true;
  }
  if (isRepB(b)) {
    int o = b - B_REP, dl = o / 8 + 1, fc = (o % 8) / 2;
    bool on = (o & 1);
    float yv = fc * 1.5708f;
    drawBox(cx, cy, yv, 0, 0, 0.46f, 0.46f, z, z + 0.12f, on ? gray : dgray, 0, false);
    drawBox(cx, cy, yv, 0.22f, 0, 0.05f, 0.05f, z + 0.1f, z + 0.38f, on ? redOn : redOff, 0, on);
    drawBox(cx, cy, yv, -0.32f + (dl - 1) * 0.14f, 0, 0.05f, 0.05f, z + 0.1f, z + 0.38f, on ? redOn : redOff, 0, on);
    return true;
  }
  if (b == B_DOORO) {
    drawBox(wx + 0.06f, cy, 0, 0, 0, 0.05f, 0.5f, z, z + 1.0f, iron, 0, false);
    return true;
  }
  return false;
}

bool drawRsIcon(Adafruit_GFX* g, int id, int x, int y, int s) {
  uint16_t red = C565(225, 35, 30), dred = C565(120, 15, 15), gr = C565(150, 150, 156), dg = C565(95, 95, 100), wd = C565(125, 90, 52);
  if (isWireB(id)) {
    g->fillCircle(x + s / 2, y + s / 2 + 2, s / 3, red);
    g->fillCircle(x + s / 2 - 2, y + s / 2, s / 5, C565(255, 120, 110));
    g->drawCircle(x + s / 2, y + s / 2 + 2, s / 3, dred);
    return true;
  }
  if (isTorchB(id)) {
    g->fillRect(x + s / 2 - 1, y + s / 3, 3, s - s / 3 - 1, wd);
    g->fillRect(x + s / 2 - 2, y + 2, 5, s / 3 + 1, id == B_RTORCH ? red : dred);
    return true;
  }
  if (id == B_LEVER || id == B_LEVERON) {
    g->fillRect(x + 3, y + s - 6, s - 6, 4, gr);
    g->drawLine(x + s / 2, y + s - 6, id == B_LEVER ? x + 4 : x + s - 5, y + 4, wd);
    g->drawLine(x + s / 2 + 1, y + s - 6, id == B_LEVER ? x + 5 : x + s - 4, y + 4, wd);
    return true;
  }
  if (id == B_BUTTON || id == B_BUTTONON) { g->fillRect(x + 4, y + s / 2 - 2, s - 8, s / 3, gr); g->drawRect(x + 4, y + s / 2 - 2, s - 8, s / 3, dg); return true; }
  if (id == B_PLATE || id == B_PLATEON) { g->fillRect(x + 2, y + s / 2, s - 4, s / 4, C565(165, 132, 88)); g->drawRect(x + 2, y + s / 2, s - 4, s / 4, wd); return true; }
  if (isRepB(id)) {
    g->fillRect(x + 1, y + s / 2 - 2, s - 2, s / 3 + 2, dg);
    g->fillRect(x + 3, y + s / 3, 3, 4, red); g->fillRect(x + s - 6, y + s / 3, 3, 4, red);
    return true;
  }
  if (id == B_DOORC || id == B_DOORO) {
    g->fillRect(x + 4, y + 1, s - 8, s - 2, C565(205, 205, 212));
    g->drawRect(x + 4, y + 1, s - 8, s - 2, dg);
    g->fillRect(x + s - 8, y + s / 2, 2, 2, C565(60, 60, 66));
    return true;
  }
  return false;
}

// ======================= BO NHO DEM CHUNK =======================
void resetCache() {
  for (int i = 0; i < CD; i++) for (int j = 0; j < CD; j++) { chunks[i][j].loaded = false; chunks[i][j].dirty = false; }
  fqH = fqT = fqN = 0;
  rsReset();
}

void loadChunk(int cx, int cy) {
  Chunk& c = chunks[umod(cx, CD)][umod(cy, CD)];
  if (c.loaded && c.cx == cx && c.cy == cy) return;
  if (c.loaded && c.dirty && savingOn) writeChunkRec(c);
  c.cx = (int16_t)cx; c.cy = (int16_t)cy; c.loaded = true; c.dirty = false;
  if (!(savingOn && readChunkRec(cx, cy, c))) genChunk(c, cx, cy);
  recalcAll(c);
  rsScanChunk(c);
}

void flushAll() {
  if (!savingOn || !wfile) return;
  for (int i = 0; i < CD; i++) for (int j = 0; j < CD; j++) {
    Chunk& c = chunks[i][j];
    if (c.loaded && c.dirty) { writeChunkRec(c); c.dirty = false; }
  }
  wfile.flush();
}

void ensureAround(int pcx, int pcy, int maxLoads) {
  int n = 0;
  for (int d = 0; d <= CR; d++)
    for (int dx = -d; dx <= d; dx++)
      for (int dy = -d; dy <= d; dy++) {
        if (imax(abs(dx), abs(dy)) != d) continue;
        Chunk& c = chunks[umod(pcx + dx, CD)][umod(pcy + dy, CD)];
        if (c.loaded && c.cx == pcx + dx && c.cy == pcy + dy) continue;
        loadChunk(pcx + dx, pcy + dy);
        if (++n >= maxLoads) return;
      }
}

void loadAroundBlocking(int pcx, int pcy, bool show) {
  int total = CD * CD, n = 0;
  for (int d = 0; d <= CR; d++)
    for (int dx = -d; dx <= d; dx++)
      for (int dy = -d; dy <= d; dy++) {
        if (imax(abs(dx), abs(dy)) != d) continue;
        loadChunk(pcx + dx, pcy + dy);
        n++;
        if (show && (n % 4 == 0 || n == total)) loadingBar(n * 100 / total);
      }
}

// ======================= TIM CHO DUNG / CONG =======================
bool surfaceSpawn(int x, int y, float& zOut) {
  int z = CZ - 1;
  while (z > 1) {
    uint8_t b = getB(x, y, z);
    if (b != 0 && b != 255 && b != B_LEAVES && BI[b].solid) break;
    z--;
  }
  zOut = (float)(z + 1);
  return true;
}

bool floorAt(int x, int y, int zlo, int zhi, int& zout) {
  for (int z = zhi; z >= zlo; z--) {
    uint8_t below = getB(x, y, z - 1);
    if (below == 255 || fluidKind(below) != 0 || !BI[below].solid) continue;
    if (getB(x, y, z) == 0 && getB(x, y, z + 1) == 0 && getB(x, y, z + 2) == 0) { zout = z; return true; }
  }
  return false;
}

bool findSafe(int cx, int cy, int zlo, int zhi, int radius, int& ox, int& oy, int& oz) {
  for (int r = 0; r <= radius; r++)
    for (int dx = -r; dx <= r; dx++)
      for (int dy = -r; dy <= r; dy++) {
        if (imax(abs(dx), abs(dy)) != r) continue;
        int z;
        if (floorAt(cx + dx, cy + dy, zlo, zhi, z)) { ox = cx + dx; oy = cy + dy; oz = z; return true; }
      }
  return false;
}

// khung obsidian 4x5, mat phang XZ, (x..x+1, z..z+2) la o cong
void buildPortalAt(int x, int y, int z) {
  for (int dx = -1; dx <= 2; dx++)
    for (int dz = -1; dz <= 3; dz++)
      for (int dy = -1; dy <= 1; dy++) {
        bool ring = (dx == -1 || dx == 2 || dz == -1 || dz == 3);
        uint8_t t;
        if (dy == 0) t = ring ? B_OBS : B_PORTAL;
        else t = (dz == -1) ? B_OBS : B_AIR;
        setB(x + dx, y + dy, z + dz, t);
      }
}

bool tryPortalAxis(int ax, int lx, int ly, int lz) {
  int a0 = (ax == 0) ? lx : ly;
  for (int oa = -2; oa <= 1; oa++) {
    for (int oz = 0; oz >= -2; oz--) {
      int A = a0 + oa, Z = lz + oz;
      bool ok = true;
      for (int da = -1; da <= 2 && ok; da++) {
        for (int dz = -1; dz <= 3 && ok; dz++) {
          bool ring = (da == -1 || da == 2 || dz == -1 || dz == 3);
          if (ring && (da == -1 || da == 2) && (dz == -1 || dz == 3)) continue;
          int wx = (ax == 0) ? A + da : lx, wy = (ax == 0) ? ly : A + da, wz = Z + dz;
          uint8_t b = getB(wx, wy, wz);
          if (ring) { if (b != B_OBS) ok = false; }
          else if (b != B_AIR) ok = false;
        }
      }
      if (ok) {
        for (int da = 0; da <= 1; da++)
          for (int dz = 0; dz <= 2; dz++)
            setB((ax == 0) ? A + da : lx, (ax == 0) ? ly : A + da, Z + dz, B_PORTAL);
        return true;
      }
    }
  }
  return false;
}

bool tryLightPortal(int lx, int ly, int lz) {
  for (int o = 0; o < 3; o++) {                 // o cham co the o ben trong hoac phia truoc khung
    int d = (o == 0) ? 0 : (o == 1 ? 1 : -1);
    if (tryPortalAxis(0, lx, ly + d, lz)) return true;
    if (tryPortalAxis(1, lx + d, ly, lz)) return true;
  }
  return false;
}

// mode 0: den bang cong, 1: hoi sinh tren mat dat, 2: den The End
void switchDim(int nd, float tx, float ty, int mode) {
  flushAll();
  curDim = nd;
  resetCache();
  for (int i = 0; i < MAXE; i++) ents[i].alive = false;
  for (int i = 0; i < MAXP; i++) projs[i].alive = false;
  loadAroundBlocking(((int)floorf(tx)) >> 3, ((int)floorf(ty)) >> 3, true);
  vz = 0; portalT = 0; portalCool = 3.0f; mining = false; mineProg = 0; air = 10;
  if (mode == 2) {
    px = -13.5f; py = 0.5f; pz = 13; yaw = 0; pitch = -0.2f; fly = false;
  } else if (mode == 1) {
    float z = 14;
    surfaceSpawn((int)floorf(tx), (int)floorf(ty), z);
    px = tx; py = ty; pz = z; fly = false;
  } else {
    int fx = 0, fy = 0, fz = 0;
    bool ok = findSafe((int)floorf(tx), (int)floorf(ty), 2, CZ - 5, 9, fx, fy, fz);
    if (!ok) { fx = (int)floorf(tx); fy = (int)floorf(ty); fz = (nd == 1) ? 8 : 12; }
    buildPortalAt(fx, fy, fz);
    px = fx + 1.0f; py = fy + 1.7f; pz = (float)fz; yaw = -1.5708f; fly = false;
  }
  peakZ = pz;
}

// ======================================================================
//                              DO HOA 3D
// ======================================================================
uint16_t c565(float r, float g, float b) {
  int R = (int)r, G = (int)g, B = (int)b;
  if (R < 0) R = 0; if (R > 255) R = 255;
  if (G < 0) G = 0; if (G > 255) G = 255;
  if (B < 0) B = 0; if (B > 255) B = 255;
  return (uint16_t)(((R & 0xF8) << 8) | ((G & 0xFC) << 3) | (B >> 3));
}
float lf(float a, float b, float t) { return a + (b - a) * t; }

void setCam(float x, float y, float z, float yv, float pv) {
  camX = x; camY = y; camZ = z;
  float cp = cosf(pv);
  cfx = cosf(yv) * cp; cfy = sinf(yv) * cp; cfz = sinf(pv);
  crx = sinf(yv); cry = -cosf(yv);
  cux = cry * cfz; cuy = -crx * cfz; cuz = crx * cfy - cry * cfx;
}

void setupEnv(bool under) {
  float tt = fmodf(worldTime, DAYLEN) / DAYLEN;
  dayB = 0.5f + 0.85f * sinf(6.2831853f * tt);
  if (dayB < 0.14f) dayB = 0.14f;
  if (dayB > 1.0f) dayB = 1.0f;
  float dn = (dayB - 0.14f) / 0.86f;
  float tr, tg, tb, hr, hg, hb;
  if (curDim == 0) {
    tr = lf(6, 70, dn); tg = lf(8, 130, dn); tb = lf(26, 225, dn);
    hr = lf(14, 185, dn); hg = lf(16, 215, dn); hb = lf(38, 242, dn);
    gAmb = dayB; fogS = 8; fogE = 26;
    int family = biomeFamily(biomeAt((int)floorf(px), (int)floorf(py)));
    if (family == BF_DESERT || family == BF_BADLANDS) {
      tr = lf(tr, 238, 0.18f); tg = lf(tg, 186, 0.18f); tb = lf(tb, 126, 0.18f);
    } else if (family == BF_SNOW) {
      tr = lf(tr, 170, 0.18f); tg = lf(tg, 205, 0.18f); tb = lf(tb, 245, 0.18f);
    } else if (family == BF_SWAMP || family == BF_JUNGLE) {
      tr = lf(tr, 92, 0.16f); tg = lf(tg, 145, 0.16f); tb = lf(tb, 112, 0.16f);
    } else if (family == BF_CORRUPTION) {
      tr = lf(tr, 122, 0.18f); tg = lf(tg, 86, 0.18f); tb = lf(tb, 160, 0.18f);
    }
  } else if (curDim == 1) {
    tr = 70; tg = 16; tb = 10; hr = 110; hg = 30; hb = 18;
    dayB = 0.62f; gAmb = 0.62f; fogS = 6; fogE = 22;
  } else {
    tr = 14; tg = 6; tb = 26; hr = 40; hg = 18; hb = 60;
    dayB = 0.8f; gAmb = 0.8f; fogS = 10; fogE = 42;
  }
  if (curDim == 0 && wxLevel > 0.01f) {                 // troi mua/giong: xam di
    float g1 = lf(28, 120, dn), k = wxLevel * 0.75f;
    tr = lf(tr, g1, k); tg = lf(tg, g1 + 5, k); tb = lf(tb, g1 + 12, k);
    hr = lf(hr, g1 + 15, k); hg = lf(hg, g1 + 20, k); hb = lf(hb, g1 + 28, k);
    dayB *= (1.0f - 0.35f * wxLevel); gAmb = dayB; fogE -= 8 * wxLevel;
  }
  if (curDim == 0 && extremeWeather != EXT_NONE) {
    if (extremeWeather == EXT_BLOOD_MOON) {
      tr = lf(tr, 105, 0.45f); tg = lf(tg, 25, 0.55f); tb = lf(tb, 38, 0.55f);
      hr = lf(hr, 155, 0.55f); hg = lf(hg, 45, 0.55f); hb = lf(hb, 55, 0.55f);
      dayB *= 0.62f; gAmb = dayB;
    } else if (extremeWeather == EXT_SANDSTORM) {
      tr = lf(tr, 176, 0.4f); tg = lf(tg, 132, 0.35f); tb = lf(tb, 79, 0.35f);
      fogE = fminf(fogE, 12.0f);
    } else if (extremeWeather == EXT_SNOWSTORM) {
      tr = lf(tr, 175, 0.3f); tg = lf(tg, 198, 0.3f); tb = lf(tb, 220, 0.3f);
      fogE = fminf(fogE, 13.0f);
    } else if (extremeWeather == EXT_ACID_RAIN) {
      tr = lf(tr, 61, 0.25f); tg = lf(tg, 105, 0.25f); tb = lf(tb, 72, 0.25f);
      fogE = fminf(fogE, 18.0f);
    } else if (extremeWeather == EXT_HEATWAVE) {
      tr = lf(tr, 232, 0.18f); tg = lf(tg, 164, 0.16f); tb = lf(tb, 94, 0.16f);
    }
  }
  if (curDim == 0 && flash > 0) {
    float k = fminf(0.75f, flash * 1.8f);
    tr = lf(tr, 225, k); tg = lf(tg, 235, k); tb = lf(tb, 255, k);
    hr = lf(hr, 235, k); hg = lf(hg, 242, k); hb = lf(hb, 255, k);
    gAmb = fmaxf(gAmb, 0.72f + 0.28f * k);
  }
  if (curDim == 0 && hurtFlash > 0) {
    float k = fminf(0.22f, hurtFlash * 0.45f);
    tr = lf(tr, 205, k); tg = lf(tg, 35, k); tb = lf(tb, 35, k);
  }
  fogR = hr; fogG = hg; fogB = hb;
  if (under) { fogR = 4; fogG = 4; fogB = 7; fogS = 3; fogE = 15; gAmb = 0.2f; }
  for (int y = 0; y < VH; y++) {
    float t = (float)y / CYs;
    if (t > 1) t = 1;
    float rr = lf(tr, hr, t), gg = lf(tg, hg, t), bb = lf(tb, hb, t);
    skyRow[y] = c565(rr, gg, bb);
    skyR16[y] = (uint16_t)(fminf(255.0f, fmaxf(0.0f, rr)) * 16.0f);
    skyG16[y] = (uint16_t)(fminf(255.0f, fmaxf(0.0f, gg)) * 16.0f);
    skyB16[y] = (uint16_t)(fminf(255.0f, fmaxf(0.0f, bb)) * 16.0f);
  }
}

V3 toCam(float wx, float wy, float wz) {
  float vx = wx - camX, vy = wy - camY, vzz = wz - camZ;
  V3 r;
  r.x = vx * crx + vy * cry;
  r.y = vx * cux + vy * cuy + vzz * cuz;
  r.z = vx * cfx + vy * cfy + vzz * cfz;
  return r;
}

void fillPoly(const float* sx, const float* sy, int n, uint16_t col) {
  float miny = 1e9f, maxy = -1e9f;
  for (int i = 0; i < n; i++) { miny = fminf(miny, sy[i]); maxy = fmaxf(maxy, sy[i]); }
  int y0 = (int)ceilf(miny), y1 = (int)floorf(maxy);
  if (y0 < 0) y0 = 0;
  if (y1 > VH - 1) y1 = VH - 1;
  if (y0 > y1) return;
  for (int y = y0; y <= y1; y++) { rowL[y] = 32000; rowR[y] = -32000; }
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    float ax = sx[i], ay = sy[i], bx = sx[j], by = sy[j];
    if (ay == by) continue;
    if (ay > by) { float t = ax; ax = bx; bx = t; t = ay; ay = by; by = t; }
    int ys = (int)ceilf(ay), ye = (int)floorf(by);
    if (ys < y0) ys = y0;
    if (ye > y1) ye = y1;
    if (ys > ye) continue;
    float slope = (bx - ax) / (by - ay);
    float x = ax + (ys - ay) * slope;
    for (int y = ys; y <= ye; y++, x += slope) {
      float xc = x < -30000.0f ? -30000.0f : (x > 30000.0f ? 30000.0f : x);
      int xi = (int)floorf(xc + 0.5f);
      if (xi < rowL[y]) rowL[y] = xi;
      if (xi > rowR[y]) rowR[y] = xi;
    }
  }
  uint16_t* buf = view->getBuffer();
  for (int y = y0; y <= y1; y++) {
    int a = rowL[y], b = rowR[y];
    if (a > b) continue;
    if (a < 0) a = 0;
    if (b > VW - 1) b = VW - 1;
    if (a > b) continue;
    uint16_t* p = buf + y * VW + a;
    for (int x = a; x <= b; x++) *p++ = col;
  }
}

void outlinePoly(const float* sx, const float* sy, int n, uint16_t col) {
  for (int i = 0; i < n; i++) if (fabsf(sx[i]) > 1000 || fabsf(sy[i]) > 1000) return;
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    view->drawLine((int)sx[i], (int)sy[i], (int)sx[j], (int)sy[j], col);
  }
}

// ve da giac the gioi: mau goc r,g,b; f >= 0 = he so sang co san, f < 0 = tu tinh; emis = tu phat sang
void drawQuadW(const V3* w, int n, float r, float g, float b, float f, bool emis, bool outline, float tint) {
  V3 c[6];
  for (int i = 0; i < n; i++) c[i] = toCam(w[i].x, w[i].y, w[i].z);
  V3 o[12];
  int m = 0;
  for (int i = 0; i < n; i++) {
    V3 a = c[i], bb = c[(i + 1) % n];
    bool ia = a.z >= NEAR_Z, ib = bb.z >= NEAR_Z;
    if (ia) o[m++] = a;
    if (ia != ib) {
      float t = (NEAR_Z - a.z) / (bb.z - a.z);
      V3 q; q.x = a.x + (bb.x - a.x) * t; q.y = a.y + (bb.y - a.y) * t; q.z = NEAR_Z;
      o[m++] = q;
    }
  }
  if (m < 3) return;
  float avgz = 0;
  for (int i = 0; i < m; i++) avgz += o[i].z;
  avgz /= m;
  float lit;
  if (emis) lit = 1.0f;
  else if (f >= 0) lit = f;
  else { float lamp = 1.0f - avgz / 8.5f; if (lamp < 0) lamp = 0; lit = fmaxf(gAmb, lamp * 0.85f); }
  float R = r * lit, G = g * lit, B = b * lit;
  if (tint > 0) { R = R * (1 - tint) + 255 * tint; G = G * (1 - tint) + 40 * tint; B = B * (1 - tint) + 40 * tint; }
  float t = (avgz - fogS) / (fogE - fogS);
  if (t < 0) t = 0;
  if (t > 1) t = 1;
  if (emis) t *= 0.5f;
  R = R * (1 - t) + fogR * t; G = G * (1 - t) + fogG * t; B = B * (1 - t) + fogB * t;
  float sx[12], sy[12];
  for (int i = 0; i < m; i++) {
    sx[i] = CXs + focalNow() * o[i].x / o[i].z;
    sy[i] = CYs - focalNow() * o[i].y / o[i].z;
  }
  fillPoly(sx, sy, m, c565(R, G, B));
  if (outline && avgz < 12) outlinePoly(sx, sy, m, c565(R * 0.72f, G * 0.72f, B * 0.72f));
}

static void drawMobQuadW(const V3* world, const float* wu, const float* wv, const MobTexture* texture,
                         float shade, float tint, bool emis) {
  struct TexVert { V3 p; float u, v; };
  TexVert in[4], out[8];
  for (int i = 0; i < 4; i++) {
    in[i].p = toCam(world[i].x, world[i].y, world[i].z);
    in[i].u = wu[i]; in[i].v = wv[i];
  }
  int count = 0;
  for (int i = 0; i < 4; i++) {
    const TexVert& a = in[i];
    const TexVert& b = in[(i + 1) & 3];
    bool ia = a.p.z >= NEAR_Z, ib = b.p.z >= NEAR_Z;
    if (ia) out[count++] = a;
    if (ia != ib) {
      float q = (NEAR_Z - a.p.z) / (b.p.z - a.p.z);
      TexVert c;
      c.p.x = a.p.x + (b.p.x - a.p.x) * q;
      c.p.y = a.p.y + (b.p.y - a.p.y) * q;
      c.p.z = NEAR_Z;
      c.u = a.u + (b.u - a.u) * q;
      c.v = a.v + (b.v - a.v) * q;
      out[count++] = c;
    }
  }
  if (count < 3) return;

  float avgz = 0;
  for (int i = 0; i < count; i++) avgz += out[i].p.z;
  avgz /= count;
  float lit = emis ? 1.0f : fmaxf(gAmb, fmaxf(0, 1.0f - avgz / 8.5f) * 0.85f) * shade;
  float fog = (avgz - fogS) / (fogE - fogS);
  if (fog < 0) fog = 0;
  if (fog > 1) fog = 1;
  if (emis) fog *= 0.5f;

  float sx[8], sy[8], iz[8];
  for (int i = 0; i < count; i++) {
    iz[i] = 1.0f / out[i].p.z;
    sx[i] = CXs + focalNow() * out[i].p.x * iz[i];
    sy[i] = CYs - focalNow() * out[i].p.y * iz[i];
  }
  uint16_t* pixels = view->getBuffer();
  for (int tri = 1; tri < count - 1; tri++) {
    int ia = 0, ib = tri, ic = tri + 1;
    float ax = sx[ia], ay = sy[ia], bx = sx[ib], by = sy[ib], cx = sx[ic], cy = sy[ic];
    float denom = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy);
    if (fabsf(denom) < 0.001f) continue;
    int x0 = (int)floorf(fminf(ax, fminf(bx, cx)));
    int x1 = (int)ceilf(fmaxf(ax, fmaxf(bx, cx)));
    int y0 = (int)floorf(fminf(ay, fminf(by, cy)));
    int y1 = (int)ceilf(fmaxf(ay, fmaxf(by, cy)));
    if (x0 < 0) x0 = 0; if (x1 >= VW) x1 = VW - 1;
    if (y0 < 0) y0 = 0; if (y1 >= VH) y1 = VH - 1;
    for (int py = y0; py <= y1; py++) {
      float fy = py + 0.5f;
      for (int px = x0; px <= x1; px++) {
        float fx = px + 0.5f;
        float wa = ((by - cy) * (fx - cx) + (cx - bx) * (fy - cy)) / denom;
        float wb = ((cy - ay) * (fx - cx) + (ax - cx) * (fy - cy)) / denom;
        float wc = 1.0f - wa - wb;
        if (wa < -0.001f || wb < -0.001f || wc < -0.001f) continue;
        float inv = wa * iz[ia] + wb * iz[ib] + wc * iz[ic];
        if (inv <= 0) continue;
        float u = (wa * out[ia].u * iz[ia] + wb * out[ib].u * iz[ib] + wc * out[ic].u * iz[ic]) / inv;
        float v = (wa * out[ia].v * iz[ia] + wb * out[ib].v * iz[ib] + wc * out[ic].v * iz[ic]) / inv;
        int tx = (int)u, ty = (int)v;
        if (tx < 0) tx = 0; if (tx >= texture->w) tx = texture->w - 1;
        if (ty < 0) ty = 0; if (ty >= texture->h) ty = texture->h - 1;
        uint32_t rgba = texture->pixels[ty * texture->w + tx];
        if ((rgba & 255u) == 0) continue;
        float r = ((rgba >> 24) & 255) * lit;
        float g = ((rgba >> 16) & 255) * lit;
        float b = ((rgba >> 8) & 255) * lit;
        if (tint > 0) { r = r * (1 - tint) + 255 * tint; g = g * (1 - tint) + 40 * tint; b = b * (1 - tint) + 40 * tint; }
        r = r * (1 - fog) + fogR * fog;
        g = g * (1 - fog) + fogG * fog;
        b = b * (1 - fog) + fogB * fog;
        pixels[py * VW + px] = c565(r, g, b);
      }
    }
  }
}

void faceW(float x, float y, float z, int f, float sx, float sy, float sz, uint8_t r, uint8_t g, uint8_t b, float fl, bool emis, bool outline) {
  V3 w[4];
  for (int k = 0; k < 4; k++) { w[k].x = x + FC[f][k][0] * sx; w[k].y = y + FC[f][k][1] * sy; w[k].z = z + FC[f][k][2] * sz; }
  drawQuadW(w, 4, r, g, b, fl, emis, outline, 0);
}

// ======================================================================
//                    TEXTURE 8x8 CHO TUNG LOAI KHOI
// ======================================================================
#include "block_textures.h"
#include "block_textures_extra.h"

#define TX_GSIDE NBLOCK          // texture phu: mat ben cua co (vien xanh tren dat)
#define TX_LTOP  (NBLOCK + 1)    // texture phu: mat tren/duoi cua than go (vong nam)
#define TX_PFR   (NBLOCK + 2)    // mat truoc piston
#define TX_PFRS  (NBLOCK + 3)    // mat truoc piston dinh
#define TX_PSD   (NBLOCK + 4)    // than piston
#define NTEX     (NBLOCK + 5)

enum { P_FLAT, P_NOISE, P_STONE, P_COBBLE, P_GRASS, P_LOG, P_LEAF, P_SAND, P_PLANK,
       P_ORE, P_LAVA, P_BRICK, P_GLASS, P_GLOW, P_OBS, P_NETH, P_END, P_FRAME,
       P_PORTAL, P_SNOW, P_WATER };


// thu tu giong het mang BI[]
static const TexDef TD[NBLOCK] = {
  {P_FLAT,   0,0,0},           // 0  khong khi
  {P_GRASS,  60,130,40},       // 1  Co
  {P_NOISE,  100,70,48},       // 2  Dat
  {P_STONE,  100,100,106},     // 3  Da
  {P_LOG,    110,85,48},       // 4  Go
  {P_LEAF,   30,80,28},        // 5  La
  {P_SAND,   240,230,170},     // 6  Cat
  {P_COBBLE, 80,80,86},        // 7  Da cuoi
  {P_PLANK,  120,92,50},       // 8  Van
  {P_SNOW,   200,215,235},     // 9  Tuyet
  {P_NOISE,  20,20,24},        // 10 Nen
  {P_ORE,    20,20,24},        // 11 Q.than
  {P_ORE,    216,175,147},     // 12 Q.sat
  {P_ORE,    252,238,75},      // 13 Q.vang
  {P_ORE,    92,219,213},      // 14 Q.kcuong
  {P_LAVA,   255,220,60},      // 15 Dung nham
  {P_OBS,    110,50,170},      // 16 Obsidian
  {P_NETH,   80,25,25},        // 17 Netherrack
  {P_GLOW,   200,120,40},      // 18 Glowstone
  {P_BRICK,  160,160,165},     // 19 Gach da
  {P_END,    190,190,120},     // 20 End stone
  {P_FRAME,  40,70,55},        // 21 Khung End
  {P_FRAME,  120,230,170},     // 22 Khung+Mat
  {P_PORTAL, 220,150,255},     // 23 Cong Nether
  {P_PORTAL, 70,110,200},      // 24 Cong End
  {P_GLASS,  235,248,255},     // 25 Kinh
  {P_WATER,  130,185,255},     // 26..30 Nuoc
  {P_WATER,  130,185,255},
  {P_WATER,  130,185,255},
  {P_WATER,  130,185,255},
  {P_WATER,  130,185,255},
  {P_LAVA,   255,220,60},      // 31..33 Lava dong
  {P_LAVA,   255,220,60},
  {P_LAVA,   255,220,60},
  {P_BRICK,  40,100,95},       // Prismarine
  {P_LEAF,   255,140,190},     // San ho
  {P_FRAME,  230,200,70},      // Ruong
  {P_STONE,  0,0,0},           // Da cat
  {P_COBBLE, 80,60,110},       // Ebonstone
  {P_ORE,    230,40,40},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_NETH,   235,60,60},
  {P_BRICK,  90,60,30},
  {P_GLOW,   255,235,160},
  {P_FRAME,  150,150,165},
  {P_FLAT,   0,0,0},
  {P_BRICK,  245,245,240},
  {P_BRICK,  255,160,150},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_FLAT,   0,0,0},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86},
  {P_COBBLE, 80,80,86}
};

static uint32_t TEXC[NTEX][64];    // 0x00RRGGBB, do sang 100%
static uint8_t  TEXAV[NTEX][3];    // mau trung binh (cho mat xa / mat nho)

static inline uint8_t hsh(int x, int y, int b) {
  uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)b * 2246822519u;
  h = (h ^ (h >> 13)) * 1274126177u;
  return (uint8_t)((h ^ (h >> 16)) & 255);
}

// mau 1 texel (r,g,b) o do sang 100%
static void texel(int id, int x, int y, int &r, int &g, int &bl) {
  int h = hsh(x, y, id);

  if (id == TX_GSIDE) {                         // mat ben co: vien xanh o tren, con lai la dat
    texel((y < 2 || (y == 2 && h < 120)) ? B_GRASS : B_DIRT, x, y, r, g, bl);
    return;
  }
  if (id == TX_LTOP) {                          // mat cat than go: vo ngoai + vong nam
    int dx = abs(2 * x - 7), dy = abs(2 * y - 7), d = dx > dy ? dx : dy;
    const BInfo &s = (d == 7) ? BI[B_LOG] : BI[B_PLANKS];
    int m = (d == 7) ? 165 : (d == 3 ? 205 : 232 + h / 16);
    r = s.r * m >> 8; g = s.g * m >> 8; bl = s.b * m >> 8;
    return;
  }

  if (id == TX_PFR || id == TX_PFRS) {          // mat piston: van go / vien slime
    bool brd = (x == 0 || x == 7 || y == 0 || y == 7);
    int mm = brd ? 170 : 225 + (h >> 4);
    int cr = 190, cg = 150, cb = 90;
    if (id == TX_PFRS && !brd && x > 1 && x < 6 && y > 1 && y < 6) { cr = 110; cg = 190; cb = 90; }
    r = cr * mm >> 8; g = cg * mm >> 8; bl = cb * mm >> 8;
    return;
  }
  if (id == TX_PSD) {                           // than piston: da xam co vien go
    int mm = 205 + (h >> 3);
    if (x == 0 || x == 7) mm = 165;
    if (y == 3 || y == 4) mm = 185;
    r = 125 * mm >> 8; g = 125 * mm >> 8; bl = 130 * mm >> 8;
    return;
  }
  const TexDef &d = TD[id];
  int m = 256;                                  // he so sang, 256 = 1.0
  r = BI[id].r; g = BI[id].g; bl = BI[id].b;

  switch (d.pat) {
    case P_FLAT: break;
    case P_NOISE:
      if (id == B_BEDROCK) {
        int cell = hsh(x >> 1, y >> 1, id);
        m = 138 + (cell >> 2);
        if ((x + y * 3 + (cell >> 5)) % 5 == 0) { r = 24; g = 27; bl = 34; m = 240; }
      } else {
        int cell = hsh(x >> 1, y >> 1, id + (id == B_DIRT ? 3 : 0));
        m = 190 + (cell >> 3);
        if (cell < 44) { r = 82; g = 55; bl = 39; m = 220; }
        else if (cell > 224) { r = 174; g = 126; bl = 83; m = 246; }
      }
      break;
    case P_SNOW:  m = 244 + h / 20; if (h > 245) { r = d.ar; g = d.ag; bl = d.ab; } break;
    case P_SAND:
      m = 232 + h / 14;
      if (hsh(x >> 1, y >> 1, id) < 32) { r = d.ar; g = d.ag; bl = d.ab; m = 190; }
      else if (hsh(x, y, id + 7) > 246) m = 275;
      break;
    case P_GRASS:
      {
        int cell = hsh(x >> 1, y >> 1, id + 5);
        m = 195 + (cell >> 3);
        if (cell < 40) { r = 42; g = 112; bl = 34; m = 245; }
        else if (cell > 225) { r = 119; g = 190; bl = 67; m = 252; }
        if (hsh(x, y, id + 9) > 239) m = 290;
      }
      break;
    case P_STONE:
      if (id == B_SANDST) {
        int cell = hsh(x >> 1, y >> 1, id);
        m = 218 + (cell >> 4);
        if ((y == 2 || y == 6) && (x + (y == 6 ? 3 : 0)) % 8 != 0) m = 170;
        else if (cell < 34) { r = 185; g = 164; bl = 108; m = 238; }
      } else {
        int cell = hsh(x >> 1, y >> 1, id);
        m = 185 + (cell >> 2);
        if ((y & 3) == 3 && hsh(x >> 1, y >> 2, id + 3) < 175) m = 148;
        else if ((x + y) % 7 == 0 && h > 180) m = 252;
        if (cell < 26) { r = 80; g = 82; bl = 90; m = 230; }
      }
      break;
    case P_COBBLE: {
      int o = x + ((y >> 2) & 1) * 2;
      int cell = hsh(o >> 2, y >> 2, id);
      int edge = (o & 3) == 3 || (y & 3) == 3;
      m = 174 + cell / 5;
      if (edge) { r = d.ar / 2; g = d.ag / 2; bl = d.ab / 2; m = 220; }
      else if ((o & 3) == 0 && (y & 3) == 0) m = 246;
      else if (cell > 225) m = 238;
    } break;
    case P_LOG: {
      int grain = hsh(x >> 1, 0, id);
      m = 168 + (grain >> 2);
      if ((x & 3) == 0) m -= 45;
      else if ((x & 3) == 3) m -= 22;
      if ((y == 1 || y == 6) && (x & 3) == 2) m += 22;
    }
      break;
    case P_LEAF: {
      int cell = hsh(x >> 1, y >> 1, id);
      m = 195 + (cell >> 3);
      if (cell < 54) { r = d.ar / 2; g = d.ag / 2; bl = d.ab / 2; m = 232; }
      else if (cell > 215) { r = 112; g = 178; bl = 79; m = 245; }
      if ((x + y * 3) % 7 == 0 && cell < 150) m = 160;
    }
      break;
    case P_PLANK:
      m = 202 + hsh(0, y >> 2, id) / 9 + hsh(x >> 1, y, id + 2) / 24;
      if ((y & 3) == 3) { r = 92; g = 62; bl = 37; m = 182; }
      if ((x == 1 || x == 6) && (y & 3) == 1) m = 160;
      if ((x == 2 || x == 5) && (y & 3) == 0) m = 250;
      break;
    case P_ORE:
      r = BI[B_STONE].r; g = BI[B_STONE].g; bl = BI[B_STONE].b;
      m = 183 + (hsh(x >> 1, y >> 1, B_STONE) >> 2);
      {
        bool vein = false;
        for (int k = 0; k < 3; k++) {
          int ox = 1 + (hsh(k, 1, id) % 6), oy = 1 + (hsh(k, 2, id) % 6);
          int dx = abs(x - ox), dy = abs(y - oy);
          if ((dx == 0 && dy <= 1) || (dy == 0 && dx <= 1) ||
              (dx == 1 && dy == 1 && hsh(k, 3, id) > 175)) vein = true;
        }
        if (vein) {
          r = d.ar; g = d.ag; bl = d.ab;
          m = (hsh(x, y, id) > 210) ? 300 : 270;
        }
      }
      break;
    case P_LAVA: {
      int t = (x * 3 + y * 2 + (hsh(x >> 1, y >> 1, id) >> 5)) & 7;
      m = 256;
      if (t < 2) { r = 255; g = 245; bl = 115; }
      else if (t < 5) { r = 255; g = 135; bl = 18; }
      else if (t == 7) { r = 190; g = 45; bl = 8; }
    } break;
    case P_WATER: {
      int t = (x * 3 + y * 2 + (h >> 6)) & 7;
      m = 226 + (h >> 4);
      if (t < 2) { r = d.ar; g = d.ag; bl = d.ab; m = 256; }
    } break;
    case P_BRICK: {
      int row = y >> 2;
      int off = (row & 1) ? 3 : 7;
      if ((y & 3) == 3 || x == off) { r = d.ar / 2; g = d.ag / 2; bl = d.ab / 2; m = 225; }
      else m = 194 + h / 6;
    } break;
    case P_GLASS:
      if (x == 0 || x == 7 || y == 0 || y == 7) m = 256;
      else { r = d.ar; g = d.ag; bl = d.ab; m = (x == y || x + 1 == y) ? 256 : 235; }
      break;
    case P_GLOW:
      m = 256;
      if (h < 80) { r = d.ar; g = d.ag; bl = d.ab; }
      else if (h > 220) m = 275;
      break;
    case P_OBS:
      m = 150 + h / 3;
      if (hsh(x >> 1, y >> 1, id) > 205) { r = 170; g = 75; bl = 230; m = 260; }
      else if (h < 45) m = 105;
      break;
    case P_NETH:
      m = 155 + (h >> 1);
      if (hsh(x >> 1, y >> 1, id + 4) < 55 || ((x * 2 + y) % 5 == 0 && h < 180)) {
        r = d.ar; g = d.ag; bl = d.ab; m = 285;
      }
      break;
    case P_END:
      m = 215 + (h >> 3);
      if (hsh(x >> 1, y >> 1, id + 8) < 34) { r = 125; g = 118; bl = 78; m = 230; }
      else if (h > 225) m = 275;
      break;
    case P_FRAME: {
      bool border = (x == 0 || x == 7 || y == 0 || y == 7);
      bool inner  = (x >= 2 && x <= 5 && y >= 2 && y <= 5);
      if (border) m = 190;
      else if (inner) { r = d.ar; g = d.ag; bl = d.ab; m = 256; }
      else m = 235 + (h >> 4);
    } break;
    case P_PORTAL: {
      int t = (x * 5 + y * 3 + ((x ^ y) & 3) + h / 90) & 7;
      m = 200 + t * 10;
      if (t > 5) { r = d.ar; g = d.ag; bl = d.ab; }
    } break;
  }
  r = r * m >> 8; g = g * m >> 8; bl = bl * m >> 8;
}

void genTextures() {
  for (int id = 0; id < NTEX; id++) {
    int sr = 0, sg = 0, sb = 0;
    for (int y = 0; y < 8; y++)
      for (int x = 0; x < 8; x++) {
        int r, g, b;
        texel(id, x, y, r, g, b);
        if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255;
        TEXC[id][y * 8 + x] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
        sr += r; sg += g; sb += b;
      }
    TEXAV[id][0] = (uint8_t)(sr >> 6); TEXAV[id][1] = (uint8_t)(sg >> 6); TEXAV[id][2] = (uint8_t)(sb >> 6);
  }
}

// chon texture theo mat: 0:+X 1:-X 2:+Y 3:-Y 4:+Z(tren) 5:-Z(duoi)
static inline int texId(uint8_t b, int f) {
  if (b == B_GRASS) return (f == 4) ? B_GRASS : (f == 5 ? B_DIRT : TX_GSIDE);
  if (b == B_LOG && f >= 4) return TX_LTOP;
  if (b >= B_PIST) {                              // piston: 0 = co dinh, 1 = than dang mo, 2 = dau
    int o = b - B_PIST, sk = o / 18, r = o % 18, st = r / 6, fc = r % 6;
    if (st == 2) return (f == fc && sk) ? TX_PFRS : TX_PFR;
    if (st == 0 && f == fc) return sk ? TX_PFRS : TX_PFR;
    return TX_PSD;
  }
  return b;
}

static inline int tex16Id(uint8_t b, int f, int wx = 0, int wy = 0) {
  switch (b) {
    case B_GRASS: return f == 4 ? TX_GRASS_TOP : (f == 5 ? TX_DIRT : TX_GRASS_SIDE);
    case B_DIRT: return TX_DIRT;
    case B_STONE: return TX_STONE;
    case B_LOG: return f >= 4 ? TX_LOG_TOP : TX_LOG_SIDE;
    case B_LEAVES: return TX_LEAVES;
    case B_SAND: return TX_SAND;
    case B_COBBLE: return TX_COBBLE;
    case B_PLANKS: return TX_PLANKS;
    case B_SNOW: return TX_SNOW;
    case B_BEDROCK: return TX_BEDROCK;
    case B_COAL: return TX_COAL;
    case B_IRON: return TX_IRON;
    case B_GOLD: return TX_GOLD;
    case B_DIAM: return TX_DIAM;
    case B_LAVA:
    case B_LAVA1:
    case B_LAVA1 + 1:
    case B_LAVA1 + 2: return TX_LAVA;
    case B_OBS: return TX_OBS;
    case B_NETH: return TX_NETH;
    case B_GLOW: return TX_GLOW;
    case B_SBRICK: return TX_SBRICK;
    case B_ENDST: return TX_ENDST;
    case B_FRAME: return f == 4 ? TX_FRAME_TOP : TX_FRAME_SIDE;
    case B_FRAMEE: return f == 4 ? TX_FRAME_EYE : TX_FRAME_SIDE;
    case B_PORTAL: return TX_PORTAL;
    case B_EPORTAL: return TX_EPORTAL;
    case B_GLASS: return TX_GLASS;
    case B_PRISM: return N_BLOCK_TEXTURES + hsh(wx, wy, b) % 3;
    case B_CORAL: return N_BLOCK_TEXTURES + EX_CORAL_TUBE + hsh(wx, wy, b) % 6;
    case B_CHEST: return N_BLOCK_TEXTURES + (f == 4 ? EX_CHEST_TOP : (f == 0 ? EX_CHEST_FRONT : EX_CHEST_SIDE));
    case B_SANDST: return N_BLOCK_TEXTURES + (f == 4 ? EX_SANDSTONE_TOP : (f == 5 ? EX_SANDSTONE_BOTTOM : EX_SANDSTONE_SIDE));
    case B_EBON: return N_BLOCK_TEXTURES + EX_EBONSTONE;
  }
  if (b >= B_WATER && b <= B_WATER + 4) {
    int frame = (millis() / 260) & (b == B_WATER ? 3 : 7);
    return N_BLOCK_TEXTURES + (b == B_WATER ? EX_WATER_STILL_0 : EX_WATER_FLOW_0) + frame;
  }
  return -1;
}

static inline const Texture16Def& texture16ById(int id) {
  return id < N_BLOCK_TEXTURES ? BLOCK_TEXTURES[id] : EXTRA_BLOCK_TEXTURES[id - N_BLOCK_TEXTURES];
}
//adhuasudhasfhuehdsuhishuiusahdhuhsadhwihasisawjasdijwoijiasjosjadiowjadjwjiiosdjwojasdjiw
//ádhwhdhiadodwhdmkldfiojsjadasjfhasodisahdjiasodwosadiwiojaosjdojwwoajosdjwoiajsdijwiasjdw//
//ojaoidjiwjoasjdowijijasiodjwjaosjdwojaijsowjajsdijwijaojsdiojwojasidjwijaosjdwijaosjdiwjojadojsdiwjoajsdiwaodjd
// tinh rowL/rowR cho da giac loi (giong phan dau fillPoly)
static bool texRows(const float* sx, const float* sy, int n, int &y0o, int &y1o) {
  float miny = 1e9f, maxy = -1e9f;
  for (int i = 0; i < n; i++) { miny = fminf(miny, sy[i]); maxy = fmaxf(maxy, sy[i]); }
  int y0 = (int)ceilf(miny), y1 = (int)floorf(maxy);
  if (y0 < 0) y0 = 0;
  if (y1 > VH - 1) y1 = VH - 1;
  if (y0 > y1) return false;
  for (int y = y0; y <= y1; y++) { rowL[y] = 32000; rowR[y] = -32000; }
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    float ax = sx[i], ay = sy[i], bx = sx[j], by = sy[j];
    if (ay == by) continue;
    if (ay > by) { float t = ax; ax = bx; bx = t; t = ay; ay = by; by = t; }
    int ys = (int)ceilf(ay), ye = (int)floorf(by);
    if (ys < y0) ys = y0;
    if (ye > y1) ye = y1;
    if (ys > ye) continue;
    float slope = (bx - ax) / (by - ay);
    float x = ax + (ys - ay) * slope;
    for (int y = ys; y <= ye; y++, x += slope) {
      float xc = x < -30000.0f ? -30000.0f : (x > 30000.0f ? 30000.0f : x);
      int xi = (int)floorf(xc + 0.5f);
      if (xi < rowL[y]) rowL[y] = xi;
      if (xi > rowR[y]) rowR[y] = xi;
    }
  }
  y0o = y0; y1o = y1;
  return true;
}

static inline void cross3(const float* a, const float* b, float* o) {
  o[0] = a[1] * b[2] - a[2] * b[1];
  o[1] = a[2] * b[0] - a[0] * b[2];
  o[2] = a[0] * b[1] - a[1] * b[0];
}

// Ve 1 mat khoi co texture, phoi canh dung. hg = chieu cao khoi (1 = day; chat long thap hon).
static void texFace(uint8_t b, int f, int bx, int by, int bz, float fl, bool emis, float hg) {
  static const int8_t ORG[6][3] = {{1,0,0},{0,0,0},{0,1,0},{0,0,0},{0,0,1},{0,0,0}};
  static const uint8_t UA[6] = {1, 1, 0, 0, 0, 0};   // truc u: 0=X 1=Y 2=Z
  static const uint8_t VA[6] = {2, 2, 2, 2, 1, 1};   // truc v

  const float dirs[3][3] = {{crx, cux, cfx}, {cry, cuy, cfy}, {0.0f, cuz, cfz}};
  const float* eu = dirs[UA[f]];
  float evs[3] = {dirs[VA[f]][0], dirs[VA[f]][1], dirs[VA[f]][2]};
  if (f < 4) { evs[0] *= hg; evs[1] *= hg; evs[2] *= hg; }
  const float* ev = evs;
  float oz = (float)ORG[f][2];
  if (f == 4) oz = hg;
  V3 p0 = toCam((float)(bx + ORG[f][0]), (float)(by + ORG[f][1]), (float)bz + oz);

  V3 c[4];
  c[0] = p0;
  c[1].x = p0.x + eu[0];            c[1].y = p0.y + eu[1];            c[1].z = p0.z + eu[2];
  c[2].x = c[1].x + ev[0];          c[2].y = c[1].y + ev[1];          c[2].z = c[1].z + ev[2];
  c[3].x = p0.x + ev[0];            c[3].y = p0.y + ev[1];            c[3].z = p0.z + ev[2];

  // cat theo mat phang gan
  V3 o[8];
  int m = 0;
  for (int i = 0; i < 4; i++) {
    V3 a = c[i], q = c[(i + 1) & 3];
    bool ia = a.z >= NEAR_Z, iq = q.z >= NEAR_Z;
    if (ia) o[m++] = a;
    if (ia != iq) {
      float t = (NEAR_Z - a.z) / (q.z - a.z);
      V3 k; k.x = a.x + (q.x - a.x) * t; k.y = a.y + (q.y - a.y) * t; k.z = NEAR_Z;
      o[m++] = k;
    }
  }
  if (m < 3) return;
  float avgz = 0;
  for (int i = 0; i < m; i++) avgz += o[i].z;
  avgz /= m;

  float lit = emis ? 1.0f : fl;
  float t = (avgz - fogS) / (fogE - fogS);
  if (t < 0) t = 0;
  if (t > 1) t = 1;
  if (emis) t *= 0.5f;

  float sx[8], sy[8];
  for (int i = 0; i < m; i++) {
    sx[i] = CXs + focalNow() * o[i].x / o[i].z;
    sy[i] = CYs - focalNow() * o[i].y / o[i].z;
  }
  float area = 0;
  for (int i = 0; i < m; i++) { int j = (i + 1) % m; area += sx[i] * sy[j] - sx[j] * sy[i]; }
  area = fabsf(area) * 0.5f;

  int id = texId(b, f);
  int id16 = tex16Id(b, f, bx, by);

  // mat xa / nho: mau phang = mau trung binh cua texture
  if (area < TEX_MIN_AREA || avgz > TEX_MAX_Z) {
    float k = lit * (1 - t);
    const uint8_t* avg = id16 >= 0 ? texture16ById(id16).avg : TEXAV[id];
    uint16_t col = c565(avg[0] * k + fogR * t, avg[1] * k + fogG * t, avg[2] * k + fogB * t);
    fillPoly(sx, sy, m, col);
    return;
  }

  // Apply lighting and fog once per palette color, then sample the indexed texture.
  uint16_t pal[64];
  int paletteSize = id16 >= 0 ? 8 : 64;
  if (id16 >= 0) {
    const Texture16Def& texture = texture16ById(id16);
    for (int k = 0; k < 8; k++) {
      int r = texture.pal[k][0] * lit * (1 - t) + fogR * t;
      int g = texture.pal[k][1] * lit * (1 - t) + fogG * t;
      int bb = texture.pal[k][2] * lit * (1 - t) + fogB * t;
      pal[k] = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (bb >> 3));
    }
  } else {
    int sc = (int)(lit * (1 - t) * 256.0f);
    int fr = (int)(fogR * t), fg = (int)(fogG * t), fb = (int)(fogB * t);
    for (int k = 0; k < 64; k++) {
      uint32_t q = TEXC[id][k];
      int r = ((int)((q >> 16) & 255) * sc >> 8) + fr;
      int g = ((int)((q >> 8) & 255) * sc >> 8) + fg;
      int bb = ((int)(q & 255) * sc >> 8) + fb;
      if (r > 255) r = 255; if (g > 255) g = 255; if (bb > 255) bb = 255;
      pal[k] = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (bb >> 3));
    }
  }

  int fk = fluidKind(b);
  bool blend = (fk == 1);
  int ao = 0;
  if (fk == 1) ao = (int)((millis() / 230) & 7);
  else if (fk == 2) ao = (int)((millis() / 650) & 7);
  int ao2 = ao >> 1;
  int animOffset = (id16 >= 0 && texture16ById(id16).anim) ? (int)((millis() / 110) & 15) : 0;

  int y0, y1;
  if (!texRows(sx, sy, m, y0, y1)) return;

  float N[3], S[3], T[3];
  cross3(eu, ev, N);
  float P0[3] = {p0.x, p0.y, p0.z};
  cross3(P0, ev, S);
  cross3(P0, eu, T);

  const float invF = 1.0f / focalNow();
  const bool vflip = (f < 4);          // mat dung: hang 0 cua texture o tren
  uint16_t* buf = view->getBuffer();

  for (int y = y0; y <= y1; y++) {
    int a = rowL[y], e = rowR[y];
    if (a < 0) a = 0;
    if (e > VW - 1) e = VW - 1;
    if (a > e) continue;

    float dyv = (CYs - (y + 0.5f)) * invF;
    float bD = N[1] * dyv + N[2];
    float bS = -(S[1] * dyv + S[2]);
    float bT = T[1] * dyv + T[2];

    auto evalUV = [&](int xx, int &U, int &V) {
      float dxv = (xx + 0.5f - CXs) * invF;
      float D = bD + N[0] * dxv;
      if (fabsf(D) < 1e-6f) D = (D < 0) ? -1e-6f : 1e-6f;
      float iD = 1.0f / D;
      float s = (bS - S[0] * dxv) * iD;
      float tt = (bT + T[0] * dxv) * iD;
      if (vflip) tt = 1.0f - tt;
      if (s < 0) s = 0; else if (s > 0.9999f) s = 0.9999f;
      if (tt < 0) tt = 0; else if (tt > 0.9999f) tt = 0.9999f;
      U = (int)(s * 524288.0f);      // 8 texel * 65536
      V = (int)(tt * 524288.0f);
    };

    uint16_t* p = buf + y * VW + a;
    int x = a, U0, V0;
    evalUV(x, U0, V0);
    while (x <= e) {
      int len = e - x + 1;
      if (len > TEX_SEG) len = TEX_SEG;
      int U1, V1;
      evalUV(x + len, U1, V1);
      int dU = (U1 - U0) / len, dV = (V1 - V0) / len;
      int U = U0, V = V0;
      for (int i = 0; i < len; i++) {
        int colorIndex;
        if (id16 >= 0) {
          int tu = ((U >> 15) + ao2) & 15;
          int tv = ((V >> 15) + ao + animOffset) & 15;
          colorIndex = texture16ById(id16).idx[tv * 16 + tu];
        } else {
          int tu = ((U >> 16) + ao2) & 7;
          int tv = ((V >> 16) + ao) & 7;
          colorIndex = (tv << 3) | tu;
        }
        uint16_t pc = colorIndex < paletteSize ? pal[colorIndex] : pal[0];
        if (blend) pc = (uint16_t)(((pc & 0xF7DE) >> 1) + ((pc & 0xE79C) >> 2) + ((*p & 0xE79C) >> 2));
        *p++ = pc;
        U += dU; V += dV;
      }
      x += len; U0 = U1; V0 = V1;
    }
  }

#if TEX_OUTLINE
  {
    float k = lit * (1 - t) * 0.72f;
    const uint8_t* avg = id16 >= 0 ? texture16ById(id16).avg : TEXAV[id];
    outlinePoly(sx, sy, m, c565(avg[0] * k + fogR * t, avg[1] * k + fogG * t, avg[2] * k + fogB * t));
  }
#endif
}


uint8_t locAt(int i, int j, int z) {
  if (i < 0 || i >= NW || j < 0 || j >= NW || z < 0) return 255;
  if (z >= CZ) return 0;
  return loc[i][j][z];
}

// f = mat (0..5). Nuoc/lava: an mat giua 2 o cung loai, tru mat ben khi o ke thap hon
bool faceVisF(uint8_t nb, uint8_t b, int f) {
  if (nb == 255) return false;
  if (nb == 0) return true;
  if (nb == b) return false;
  int fk = fluidKind(b);
  if (fk != 0 && fluidKind(nb) == fk) return (f < 4) && fluidLevel(nb) > fluidLevel(b);
  return (!BI[nb].solid) || nb == B_GLASS;
}

float blockLit(int i, int j, int z, int wx, int wy) {
  float sky;
  if (curDim == 0) {
    int h = lhm[i][j];
    sky = (z + 1 >= h) ? 1.0f : fmaxf(0.14f, 1.0f - 0.13f * (h - 1 - z));
    sky *= dayB;
  } else sky = gAmb;
  float dx = wx + 0.5f - camX, dy = wy + 0.5f - camY, dz = z + 0.5f - camZ;
  float lamp = 1.0f - sqrtf(dx * dx + dy * dy + dz * dz) / 9.0f;
  if (lamp < 0) lamp = 0;
  return fmaxf(sky, lamp * 0.85f);
}

// ve 6 mat khoi (mat nao quay ve camera va lo ra khong khi) bang TEXTURE
void drawBlock(int i, int j, int z, int wx, int wy, uint8_t b, float lit) {
  if (b >= B_RWIRE && rsThinDraw(i, j, z, wx, wy, b)) return;
  bool em = BI[b].emis;
  float L = em ? 1.0f : lit;
  float hg = 1.0f;
  int fk = fluidKind(b);
  if (fk != 0 && fluidKind(locAt(i, j, z + 1)) != fk) {
    int lv = fluidLevel(b);
    hg = (lv == 0) ? 0.88f : (fk == 1 ? 0.78f - 0.14f * (lv - 1) : 0.78f - 0.2f * (lv - 1));
  }
  if (camX > wx + 1 && faceVisF(locAt(i + 1, j, z), b, 0)) texFace(b, 0, wx, wy, z, FSH[0] * L, em, hg);
  if (camX < wx     && faceVisF(locAt(i - 1, j, z), b, 1)) texFace(b, 1, wx, wy, z, FSH[1] * L, em, hg);
  if (camY > wy + 1 && faceVisF(locAt(i, j + 1, z), b, 2)) texFace(b, 2, wx, wy, z, FSH[2] * L, em, hg);
  if (camY < wy     && faceVisF(locAt(i, j - 1, z), b, 3)) texFace(b, 3, wx, wy, z, FSH[3] * L, em, hg);
  if (camZ > z + hg && faceVisF(locAt(i, j, z + 1), b, 4)) texFace(b, 4, wx, wy, z, FSH[4] * L, em, hg);
  if (camZ < z      && faceVisF(locAt(i, j, z - 1), b, 5)) texFace(b, 5, wx, wy, z, FSH[5] * L, em, hg);
}

void buildLocal(int ix0, int iy0) {
  for (int i = 0; i < NW; i++) {
    for (int j = 0; j < NW; j++) {
      int x = ix0 + i, y = iy0 + j;
      Chunk* c = chunkAtW(x, y);
      if (!c) { memset(loc[i][j], 255, CZ); lhm[i][j] = 0; }
      else {
        int li = (y & 7) * CW + (x & 7);
        memcpy(loc[i][j], &c->b[li * CZ], CZ);
        lhm[i][j] = c->hm[li];
      }
    }
  }
}

// thu tu ve tu xa -> gan theo mot truc: 0..n-1, camera o chi so ci
void makeOrder(int* arr, int n, int ci) {
  if (ci < 0) ci = 0;
  if (ci > n - 1) ci = n - 1;
  int k = 0;
  for (int i = 0; i < ci; i++) arr[k++] = i;
  for (int i = n - 1; i >= ci; i--) arr[k++] = i;
}
int makeOrderRange(int* arr, int lo, int hi, int c) {
  if (c < lo) c = lo;
  if (c > hi) c = hi;
  int k = 0;
  for (int i = lo; i < c; i++) arr[k++] = i;
  for (int i = hi; i >= c; i--) arr[k++] = i;
  return k;
}

// dia hinh xa (cach > 10 khoi): ghep o 4x4, chi ve nap + mat ben, khong vien -> mo dan
void drawFarTiles() {
  int cx4 = (int)floorf(camX / 4.0f), cy4 = (int)floorf(camY / 4.0f);
  int R4 = (int)(FAR_R / 4.0f) + 2;
  int ox[24], oy[24];
  int nx = makeOrderRange(ox, cx4 - R4, cx4 + R4, cx4);
  int ny = makeOrderRange(oy, cy4 - R4, cy4 + R4, cy4);
  for (int a = 0; a < nx; a++) {
    int tx = ox[a];
    for (int b = 0; b < ny; b++) {
      int ty = oy[b];
      float wx = tx * 4 + 2.0f, wy = ty * 4 + 2.0f;
      float dx = wx - camX, dy = wy - camY, d2 = dx * dx + dy * dy;
      if (d2 < (NEAR_R + 1) * (NEAR_R + 1) || d2 > FAR_R * FAR_R) continue;
      Chunk* c = chunkAtW((int)wx, (int)wy);
      if (!c) continue;
      int li = ((int)wy & 7) * CW + ((int)wx & 7);
      int h = c->hm[li];
      uint8_t t = c->tm[li];
      if (h <= 0 || t == 0 || t >= NBLOCK) continue;
      float x0 = tx * 4.0f, y0 = ty * 4.0f;
      int zb = h - 3;
      if (zb < 0) zb = 0;
      float sz = (float)(h - zb);
      const BInfo& bi = BI[t];
      float lit = (curDim == 0) ? dayB : gAmb;
      uint8_t sr = bi.r, sg = bi.g, sb = bi.b;
      if (t == B_GRASS || t == B_SNOW) { sr = BI[B_DIRT].r; sg = BI[B_DIRT].g; sb = BI[B_DIRT].b; }
      // mat nuoc o xa: ve 1 tam xanh tai muc nuoc bien
      if (curDim == 0 && h < SEA_LEVEL) {
        faceW(x0, y0, (float)SEA_LEVEL - 0.12f, 4, 4, 4, 0, 45, 95, 205, FSH[4] * lit, false, false);
        continue;
      }
      if (camZ > h)        faceW(x0, y0, (float)zb, 4, 4, 4, sz, bi.r, bi.g, bi.b, FSH[4] * lit, false, false);
      if (camX > x0 + 4)   faceW(x0, y0, (float)zb, 0, 4, 4, sz, sr, sg, sb, FSH[0] * lit, false, false);
      if (camX < x0)       faceW(x0, y0, (float)zb, 1, 4, 4, sz, sr, sg, sb, FSH[1] * lit, false, false);
      if (camY > y0 + 4)   faceW(x0, y0, (float)zb, 2, 4, 4, sz, sr, sg, sb, FSH[2] * lit, false, false);
      if (camY < y0)       faceW(x0, y0, (float)zb, 3, 4, 4, sz, sr, sg, sb, FSH[3] * lit, false, false);
    }
  }
}

// ======================= HOP / SINH VAT (ANIMATION) =======================
void drawLimb(float wx, float wy, float yv, float offF, float offR, float hr, float hf, float cf,
              float pivotZ, float d0, float d1, float ang, const uint8_t* base, float tint, bool emis,
              const MobTexture* texture, const MobUvBox* uv) {
  float fx = cosf(yv), fy = sinf(yv), rx = sinf(yv), ry = -cosf(yv);
  float ca = cosf(ang), sa = sinf(ang);
  V3 cr[8];
  V3 ctr = {0, 0, 0};
  for (int i = 0; i < 8; i++) {
    float r = (i & 1) ? hr : -hr;
    float f = cf + ((i & 2) ? hf : -hf);
    float dz = (i & 4) ? d1 : d0;
    float f2 = f * ca - dz * sa, z2 = f * sa + dz * ca;
    float ff = offF + f2, rr = offR + r;
    cr[i].x = wx + ff * fx + rr * rx;
    cr[i].y = wy + ff * fy + rr * ry;
    cr[i].z = pivotZ + z2;
    ctr.x += cr[i].x * 0.125f; ctr.y += cr[i].y * 0.125f; ctr.z += cr[i].z * 0.125f;
  }
  static const uint8_t FI[6][4] = {{1, 3, 7, 5}, {0, 2, 6, 4}, {2, 3, 7, 6}, {0, 1, 5, 4}, {4, 5, 7, 6}, {0, 1, 3, 2}};
  static const float shs[6] = {0.8f, 0.8f, 0.65f, 0.65f, 1.0f, 0.5f};
  for (int i = 0; i < 6; i++) {
    V3 w[4];
    for (int k = 0; k < 4; k++) w[k] = cr[FI[i][k]];
    float fcx = (w[0].x + w[1].x + w[2].x + w[3].x) * 0.25f;
    float fcy = (w[0].y + w[1].y + w[2].y + w[3].y) * 0.25f;
    float fcz = (w[0].z + w[1].z + w[2].z + w[3].z) * 0.25f;
    float ax = w[1].x - w[0].x, ay = w[1].y - w[0].y, az = w[1].z - w[0].z;
    float bx = w[3].x - w[0].x, by = w[3].y - w[0].y, bz = w[3].z - w[0].z;
    float nx = ay * bz - az * by, ny = az * bx - ax * bz, nz = ax * by - ay * bx;
    if (nx * (fcx - ctr.x) + ny * (fcy - ctr.y) + nz * (fcz - ctr.z) < 0) { nx = -nx; ny = -ny; nz = -nz; }
    if (nx * (camX - fcx) + ny * (camY - fcy) + nz * (camZ - fcz) <= 0) continue;
    if (texture && uv) {
      float us[4], vs[4];
      for (int k = 0; k < 4; k++) {
        int bits = FI[i][k];
        int rb = bits & 1, fb = (bits >> 1) & 1, zb = (bits >> 2) & 1;
        if (i == 0) { us[k] = uv->u + 0.5f + fb * (uv->d - 1); vs[k] = uv->v + uv->d + 0.5f + (1 - zb) * (uv->h - 1); }
        else if (i == 1) { us[k] = uv->u + uv->d + uv->w - 0.5f - fb * (uv->d - 1); vs[k] = uv->v + uv->d + 0.5f + (1 - zb) * (uv->h - 1); }
        else if (i == 2) { us[k] = uv->u + uv->d + 0.5f + rb * (uv->w - 1); vs[k] = uv->v + uv->d + 0.5f + (1 - zb) * (uv->h - 1); }
        else if (i == 3) { us[k] = uv->u + 2 * uv->d + uv->w - 0.5f - rb * (uv->w - 1); vs[k] = uv->v + uv->d + 0.5f + (1 - zb) * (uv->h - 1); }
        else if (i == 4) { us[k] = uv->u + uv->d + 0.5f + rb * (uv->w - 1); vs[k] = uv->v + 0.5f + fb * (uv->d - 1); }
        else { us[k] = uv->u + uv->d + uv->w - 0.5f - rb * (uv->w - 1); vs[k] = uv->v + 0.5f + fb * (uv->d - 1); }
      }
      drawMobQuadW(w, us, vs, texture, shs[i], tint, emis);
    } else {
      drawQuadW(w, 4, base[0] * shs[i], base[1] * shs[i], base[2] * shs[i], -1.0f, emis, false, tint);
    }
  }
}

void drawBox(float wx, float wy, float yv, float offF, float offR, float hr, float hf,
             float z0, float z1, const uint8_t* base, float tint, bool emis,
             const MobTexture* texture, const MobUvBox* uv) {
  drawLimb(wx, wy, yv, offF, offR, hr, hf, 0, z0, 0, z1 - z0, 0, base, tint, emis, texture, uv);
}

// goc vung tay theo pha di bo (s = -1 trai, +1 phai): nguoc voi chan cung ben
float armWalk(float ph, float amp, int s) { return -s * sinf(ph) * amp * 0.7f; }

static MobHumanUv mobHumanUv(int type) {
  if (type == E_SKEL || type == E_STRAY)
    return {{0,0,8,8,8}, {16,16,8,12,4}, {40,16,2,12,2}, {0,16,2,12,2}};
  if (type == E_ENDER)
    return {{0,0,8,8,8}, {32,16,8,12,4}, {56,0,2,30,2}, {56,0,2,30,2}};
  if (type == E_VILLAGER)
    return {{0,0,8,10,8}, {16,20,8,12,6}, {40,38,8,4,4}, {0,22,4,12,4}};
  if (type == E_PIGMAN)
    return {{0,0,8,8,8}, {16,16,8,12,4}, {40,16,4,12,4}, {0,16,4,12,4}};
  return {{0,0,8,8,8}, {16,16,8,12,4}, {40,16,4,12,4}, {0,16,4,12,4}};
}

void drawHumanoid(float x, float y, float z, float yv, const uint8_t* legs, const uint8_t* body,
                  const uint8_t* head, const uint8_t* arm, float ph, float amp, float hpit,
                  float aL, float aR, float t, int tk, const uint8_t* tc,
                  const MobTexture* texture, const MobHumanUv* mobUv) {
  static const uint8_t brown[3] = {110, 80, 50};
  float rx = sinf(yv), ry = -cosf(yv), fx = cosf(yv), fy = sinf(yv);
  float sd = (camX - x) * rx + (camY - y) * ry, fd = (camX - x) * fx + (camY - y) * fy;
  int first = (sd > 0) ? -1 : 1;                 // ben xa camera ve truoc

  for (int q = 0; q < 2; q++) {                   // chan
    int s = (q == 0) ? first : -first;
    drawLimb(x, y, yv, 0, s * 0.11f, 0.105f, 0.11f, 0, z + 0.72f, -0.72f, 0, s * sinf(ph) * amp * 0.85f, legs, t, false,
             texture, mobUv ? &mobUv->leg : 0);
  }
  for (int pass = 0; pass < 2; pass++) {
    bool armsFirst = (fd < 0);
    if ((pass == 0) != armsFirst) {
      drawBox(x, y, yv, 0, 0, 0.26f, 0.14f, z + 0.72f, z + 1.32f, body, t, false,
              texture, mobUv ? &mobUv->body : 0);
      drawLimb(x, y, yv, 0, 0, 0.2f, 0.2f, 0, z + 1.32f, 0, 0.4f, hpit, head, t, false,
               texture, mobUv ? &mobUv->head : 0);
    } else {
      for (int q = 0; q < 2; q++) {
        int s = (q == 0) ? first : -first;
        float ang = (s < 0) ? aL : aR;
        drawLimb(x, y, yv, 0, s * 0.34f, 0.08f, 0.09f, 0, z + 1.30f, -0.62f, 0.04f, ang, arm, t, false,
                 texture, mobUv ? &mobUv->arm : 0);
        if (s > 0 && tk) {
          if (tk == 1) {
            drawLimb(x, y, yv, 0, 0.34f, 0.02f, 0.30f, 0.38f, z + 1.30f, -0.70f, -0.52f, ang, tc, 0, false);
            drawLimb(x, y, yv, 0, 0.34f, 0.035f, 0.04f, 0.04f, z + 1.30f, -0.76f, -0.46f, ang, brown, 0, false);
          } else if (tk == 2) {
            drawLimb(x, y, yv, 0, 0.34f, 0.02f, 0.32f, 0.32f, z + 1.30f, -0.66f, -0.60f, ang, brown, 0, false);
            drawLimb(x, y, yv, 0, 0.34f, 0.03f, 0.04f, 0.62f, z + 1.30f, -0.88f, -0.40f, ang, tc, 0, false);
          } else if (tk == 4) {
            drawLimb(x, y, yv, 0, 0.34f, 0.035f, 0.26f, 0.30f, z + 1.30f, -0.70f, -0.56f, ang, tc, 0, false);
            drawLimb(x, y, yv, 0, 0.34f, 0.03f, 0.04f, 0.10f, z + 1.30f, -0.84f, -0.60f, ang, brown, 0, false);
          } else {
            drawLimb(x, y, yv, 0, 0.34f, 0.08f, 0.08f, 0.17f, z + 1.30f, -0.70f, -0.54f, ang, tc, 0, false);
          }
        }
      }
    }
  }
}

void drawPig(const Ent& e) {
  static const uint8_t body[3] = {240, 150, 160}, head[3] = {245, 175, 185}, snout[3] = {215, 115, 125}, leg[3] = {225, 135, 145};
  static const MobUvBox bodyUv = {28,8,10,16,8}, headUv = {0,0,8,8,8}, snoutUv = {16,16,4,3,1}, legUv = {0,16,4,6,4};
  const MobTexture* texture = mobTextureForType(E_PIG);
  float t = e.hurt > 0 ? 0.55f : 0;
  float nod = 0.14f * sinf(e.ph * 0.5f + millis() / 600.0f) + (e.hurt > 0 ? 0.3f : 0);
  for (int a = -1; a <= 1; a += 2)
    for (int b = -1; b <= 1; b += 2) {
      float phs = e.ph + (((a > 0) != (b > 0)) ? 3.14159f : 0.0f);
      drawLimb(e.x, e.y, e.yaw, 0.24f * a, 0.13f * b, 0.07f, 0.07f, 0, e.z + 0.28f, -0.28f, 0, sinf(phs) * e.amp * 0.8f, leg, t, false, texture, &legUv);
    }
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.24f, 0.38f, e.z + 0.28f, e.z + 0.68f, body, t, false, texture, &bodyUv);
  drawLimb(e.x, e.y, e.yaw, 0.36f, 0, 0.17f, 0.16f, 0.10f, e.z + 0.56f, -0.18f, 0.18f, nod, head, t, false, texture, &headUv);
  drawLimb(e.x, e.y, e.yaw, 0.36f, 0, 0.09f, 0.04f, 0.29f, e.z + 0.56f, -0.10f, 0.02f, nod, snout, t, false, texture, &snoutUv);
}

void drawEnemy(const Ent& e) {
  static const uint8_t zl[3] = {45, 55, 130}, zb[3] = {55, 150, 125}, zh[3] = {85, 165, 85};
  static const uint8_t sk[3] = {200, 200, 205}, skb[3] = {185, 185, 190};
  static const uint8_t pl[3] = {150, 90, 90}, pb[3] = {190, 110, 110}, ph[3] = {215, 135, 125};
  static const uint8_t huskL[3] = {112, 82, 48}, huskB[3] = {148, 112, 66}, huskH[3] = {178, 138, 82};
  static const uint8_t strayL[3] = {115, 140, 155}, strayB[3] = {165, 185, 195}, strayH[3] = {205, 220, 225};
  float t = e.hurt > 0 ? 0.55f : 0;
  float tm = millis() / 210.0f;
  float wl = armWalk(e.ph, e.amp, -1), wr = armWalk(e.ph, e.amp, 1);
  const MobTexture* texture = mobTextureForType(e.type);
  MobHumanUv uv = mobHumanUv(e.type);
  if (e.type == E_HUSK) {
    drawHumanoid(e.x, e.y, e.z, e.yaw, huskL, huskB, huskH, huskH, e.ph, e.amp, 0.05f * sinf(tm), 1.42f, 1.42f, t, 0, huskH, texture, &uv);
  } else if (e.type == E_STRAY) {
    drawHumanoid(e.x, e.y, e.z, e.yaw, strayL, strayB, strayH, strayH, e.ph, e.amp, 0, e.flag ? 1.15f : wl, e.flag ? 1.4f : wr, t, 0, strayH, texture, &uv);
  } else if (e.type == E_ZOMBIE) {
    drawHumanoid(e.x, e.y, e.z, e.yaw, zl, zb, zh, zh, e.ph, e.amp, 0.05f * sinf(tm), 1.42f + 0.07f * sinf(tm), 1.42f + 0.07f * sinf(tm + 1.7f), t, 0, zh, texture, &uv);
  } else if (e.type == E_SKEL) {
    float aL = e.flag ? 1.15f : wl, aR = e.flag ? 1.40f : wr;
    drawHumanoid(e.x, e.y, e.z, e.yaw, sk, skb, sk, sk, e.ph, e.amp, 0, aL, aR, t, 0, sk, texture, &uv);
  } else {
    float a = e.flag ? 1.25f + 0.1f * sinf(tm * 2) : 0;
    drawHumanoid(e.x, e.y, e.z, e.yaw, pl, pb, ph, ph, e.ph, e.amp, 0, e.flag ? a : wl, e.flag ? a : wr, t, 0, ph, texture, &uv);
  }
}

void drawSpider(const Ent& e) {
  static const uint8_t body[3] = {44, 30, 30}, legs[3] = {55, 38, 36}, eyes[3] = {220, 45, 35};
  static const MobUvBox bodyUv = {0,12,10,8,12}, headUv = {32,4,8,8,8}, legUv = {18,0,16,2,2};
  const MobTexture* texture = mobTextureForType(e.type);
  float tint = e.hurt > 0 ? 0.5f : 0;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.28f, 0.4f, e.z + 0.22f, e.z + 0.55f, body, tint, false, texture, &bodyUv);
  drawBox(e.x, e.y, e.yaw, 0.28f, 0, 0.2f, 0.2f, e.z + 0.25f, e.z + 0.58f, body, tint, false, texture, &headUv);
  for (int s = -1; s <= 1; s += 2) {
    for (int k = 0; k < 4; k++) {
      float f = (k - 1.5f) * 0.2f;
      float swing = sinf(e.ph + k * 0.8f) * e.amp * 0.25f;
      drawLimb(e.x, e.y, e.yaw, f, s * 0.2f, 0.035f, 0.22f, 0, e.z + 0.36f,
               -0.025f, 0.025f, s * (0.32f + swing), legs, tint, false, texture, &legUv);
    }
    drawLimb(e.x, e.y, e.yaw, 0.37f, s * 0.09f, 0.035f, 0.07f, 0.02f,
             e.z + 0.42f, 0, 0.04f, 0, eyes, 0, true);
  }
}

void drawCreeper(const Ent& e) {
  static const uint8_t green[3] = {55, 137, 52}, dark[3] = {35, 91, 38};
  static const MobUvBox bodyUv = {16,16,8,12,4}, headUv = {0,0,8,8,8}, legUv = {0,16,4,6,4};
  const MobTexture* texture = mobTextureForType(E_CREEPER);
  float tint = e.hurt > 0 ? 0.55f : 0;
  float fuse = e.t2 > 0 ? 0.12f * sinf(millis() * 0.04f) : 0;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.22f, 0.2f, e.z + 0.45f, e.z + 1.35f + fuse, green, tint, false, texture, &bodyUv);
  drawBox(e.x, e.y, e.yaw, 0.15f, 0, 0.19f, 0.19f, e.z + 1.15f + fuse, e.z + 1.55f + fuse, green, tint, false, texture, &headUv);
  for (int s = -1; s <= 1; s += 2)
    for (int f = -1; f <= 1; f += 2)
      drawBox(e.x, e.y, e.yaw, f * 0.14f, s * 0.12f, 0.07f, 0.07f,
              e.z, e.z + 0.58f, dark, tint, false, texture, &legUv);
  for (int s = -1; s <= 1; s += 2)
    drawBox(e.x, e.y, e.yaw, 0.345f, s * 0.075f, 0.035f, 0.035f,
            e.z + 1.32f + fuse, e.z + 1.39f + fuse, dark, tint, false);
}

void drawWitch(const Ent& e) {
  static const uint8_t robe[3] = {87, 47, 105}, skin[3] = {107, 145, 105};
  static const uint8_t hat[3] = {55, 37, 68}, band[3] = {205, 72, 54}, bottle[3] = {68, 195, 205};
  float tint = e.hurt > 0 ? 0.55f : 0;
  float cast = e.flag ? 1.1f : armWalk(e.ph, e.amp, 1);
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.28f, 0.18f, e.z + 0.28f, e.z + 1.05f, robe, tint, false);
  drawLimb(e.x, e.y, e.yaw, 0.08f, 0, 0.19f, 0.19f, 0, e.z + 1.05f, 0, 0.38f, 0, skin, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.02f, 0, 0.22f, 0.22f, e.z + 1.40f, e.z + 1.50f, hat, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.02f, 0, 0.15f, 0.15f, e.z + 1.49f, e.z + 1.74f, hat, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.02f, 0, 0.12f, 0.12f, e.z + 1.72f, e.z + 1.83f, band, tint, false);
  for (int s = -1; s <= 1; s += 2)
    drawLimb(e.x, e.y, e.yaw, 0, s * 0.27f, 0.07f, 0.08f, 0, e.z + 1.02f, -0.5f, 0.08f, s < 0 ? 0.15f : cast, skin, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.25f, 0.28f, 0.07f, 0.07f, e.z + 0.55f, e.z + 0.82f, bottle, 0, true);
}

void drawGuardian(const Ent& e) {
  static const uint8_t body[3] = {46, 151, 154}, spikes[3] = {92, 207, 183};
  static const uint8_t eye[3] = {255, 176, 55}, pupil[3] = {30, 55, 65};
  float tint = e.hurt > 0 ? 0.5f : 0;
  float pulse = 0.03f * sinf(millis() / 120.0f);
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.38f, 0.38f, e.z + 0.25f, e.z + 1.05f + pulse, body, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.38f, 0, 0.18f, 0.18f, e.z + 0.48f, e.z + 0.90f, spikes, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.58f, 0, 0.09f, 0.06f, e.z + 0.78f, e.z + 0.88f, eye, 0, true);
  drawBox(e.x, e.y, e.yaw, 0.64f, 0, 0.04f, 0.035f, e.z + 0.80f, e.z + 0.86f, pupil, 0, false);
  for (int s = -1; s <= 1; s += 2) {
    for (int k = 0; k < 3; k++) {
      float wiggle = 0.05f * sinf(e.ph + k);
      drawBox(e.x, e.y, e.yaw, -0.10f - 0.19f * k, s * (0.32f + wiggle), 0.08f, 0.06f,
              e.z + 0.42f + k * 0.16f, e.z + 0.54f + k * 0.16f, spikes, tint, false);
    }
  }
}

void drawPhantom(const Ent& e) {
  static const uint8_t body[3] = {74, 107, 151}, wing[3] = {94, 139, 184};
  static const uint8_t eye[3] = {240, 65, 75};
  float tint = e.hurt > 0 ? 0.55f : 0;
  float flap = sinf(e.ph * 2.0f) * 0.18f;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.20f, 0.36f, e.z + 0.18f, e.z + 0.62f, body, tint, false);
  drawBox(e.x, e.y, e.yaw, 0.32f, 0, 0.13f, 0.14f, e.z + 0.24f, e.z + 0.52f, body, tint, false);
  for (int s = -1; s <= 1; s += 2) {
    drawBox(e.x, e.y, e.yaw, 0.30f, s * 0.32f, 0.55f, 0.24f, e.z + 0.28f + flap * s,
            e.z + 0.34f + flap * s, wing, tint, false);
    drawBox(e.x, e.y, e.yaw, 0.37f, s * 0.12f, 0.035f, 0.035f, e.z + 0.42f, e.z + 0.48f, eye, 0, true);
  }
}

void drawEnder(const Ent& e) {
  static const uint8_t blk[3] = {25, 20, 30}, eye[3] = {220, 90, 255};
  static const MobUvBox limbUv = {56,0,2,30,2}, bodyUv = {32,16,8,12,4}, headUv = {0,0,8,8,8};
  const MobTexture* texture = mobTextureForType(E_ENDER);
  float t = e.hurt > 0 ? 0.55f : 0;
  float mad = millis() / 85.0f;
  for (int s = -1; s <= 1; s += 2) {
    drawLimb(e.x, e.y, e.yaw, 0, s * 0.1f, 0.06f, 0.06f, 0, e.z + 1.2f, -1.2f, 0, s * sinf(e.ph) * e.amp * 0.55f, blk, t, false, texture, &limbUv);
    float aa = e.flag ? 0.8f + 0.28f * sinf(mad + s * 1.7f) : armWalk(e.ph, e.amp, s) * 0.8f;
    drawLimb(e.x, e.y, e.yaw, 0, s * 0.27f, 0.05f, 0.05f, 0, e.z + 1.9f, -1.4f, 0, aa, blk, t, false, texture, &limbUv);
  }
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.2f, 0.1f, e.z + 1.2f, e.z + 1.9f, blk, t, false, texture, &bodyUv);
  float ha = e.flag ? 0.28f + 0.06f * sinf(mad) : 0.0f;
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.2f, 0.2f, 0, e.z + 1.9f, 0, 0.5f, ha, blk, t, false, texture, &headUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.15f, 0.01f, 0.205f, e.z + 1.9f, 0.2f, 0.27f, ha, eye, 0, true);
}

void drawBlaze(const Ent& e) {
  static const uint8_t rod[3] = {255, 190, 40}, hd[3] = {255, 220, 90};
  static const MobUvBox rodUv = {0,16,2,8,2}, headUv = {0,0,8,8,8};
  const MobTexture* texture = mobTextureForType(E_BLAZE);
  float tm = millis() / 300.0f;
  float bob = 0.12f * sinf(millis() / 420.0f + e.x);
  for (int k = 0; k < 4; k++) {
    float a = tm + k * 1.5708f;
    drawBox(e.x, e.y, 0, cosf(a) * 0.45f, sinf(a) * 0.45f, 0.06f, 0.06f, e.z + 0.1f + (k & 1) * 0.3f + bob, e.z + 1.0f + bob, rod, 0, true, texture, &rodUv);
  }
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.2f, 0.2f, e.z + 0.9f + bob, e.z + 1.4f + bob, hd, e.hurt > 0 ? 0.5f : 0, true, texture, &headUv);
}

void drawDragon(const Ent& e) {
  static const uint8_t body[3] = {32, 24, 44}, wing[3] = {60, 42, 84}, eye[3] = {230, 80, 250};
  static const MobUvBox bodyUv = {0,0,10,10,16}, headUv = {0,28,8,6,8}, wingUv = {0,44,14,1,10}, tailUv = {36,28,4,4,6};
  const MobTexture* texture = mobTextureForType(E_DRAGON);
  float t = e.hurt > 0 ? 0.5f : 0;
  float tm = millis() / 1000.0f;
  float fl = sinf(tm * 6.0f);
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.7f, 1.8f, e.z, e.z + 1.2f, body, t, false, texture, &bodyUv);
  float nod = 0.22f * sinf(tm * 2.5f);
  drawLimb(e.x, e.y, e.yaw, 1.8f, 0, 0.45f, 0.5f, 0.5f, e.z + 0.65f, -0.35f, 0.35f, nod, body, t, false, texture, &headUv);
  drawLimb(e.x, e.y, e.yaw, 1.8f, 0, 0.35f, 0.02f, 0.8f, e.z + 0.65f, 0.0f, 0.14f, nod, eye, 0, true);
  for (int k = 0; k < 3; k++) {                     // duoi luon song
    float sway = sinf(tm * 3.0f - k * 0.9f) * 0.3f * (k + 1);
    float w = 0.28f - 0.06f * k;
    drawBox(e.x, e.y, e.yaw, -2.3f - k * 0.9f, sway, w, 0.45f, e.z + 0.35f - 0.08f * k, e.z + 0.9f - 0.15f * k, body, t, false, texture, &tailUv);
  }
  for (int s = -1; s <= 1; s += 2) {                // canh vay
    float z0 = e.z + 0.9f + fl * 0.25f;
    drawBox(e.x, e.y, e.yaw, 0.2f, s * 1.3f, 0.6f, 0.8f, z0, z0 + 0.12f, wing, t, false, texture, &wingUv);
    float z1 = e.z + 0.9f + fl * 0.95f;
    drawBox(e.x, e.y, e.yaw, 0.0f, s * 2.7f, 0.85f, 0.6f, z1, z1 + 0.12f, wing, t, false, texture, &wingUv);
  }
}

void drawPlayerAvatar() {
  static const uint8_t legs[3] = {50, 60, 150}, body[3] = {60, 180, 200}, head[3] = {235, 190, 150}, nose[3] = {170, 120, 90};
  static const uint8_t other[3] = {200, 200, 200};
  float t = (hurtFlash > 0) ? 0.55f : 0;
  float idle = 0.045f * sinf(pIdleT * 1.7f);
  float aL = armWalk(pPh, pAmp, -1) + idle, aR = armWalk(pPh, pAmp, 1) - idle;
  float zAnim = pz + 0.014f * sinf(pIdleT * 2.1f);
  float animPh = pPh;
  float animAmp = pAmp;
  if (!onGround && !pSwimming && !fly) {
    float airCycle = pIdleT * 3.8f;
    animPh += airCycle;
    animAmp = 0.18f;
    float airPose = vz > 0.5f ? 0.78f : 0.38f;
    aL += airPose + 0.08f * sinf(airCycle);
    aR += airPose - 0.08f * sinf(airCycle);
  } else if (pSwimming) {
    float swim = sinf(pIdleT * 5.0f);
    aL += 0.45f + 0.28f * swim;
    aR += 0.45f - 0.28f * swim;
    zAnim += 0.045f * sinf(pIdleT * 5.0f);
    animAmp = 0.25f;
  } else if (fly) {
    aL += 0.28f;
    aR += 0.28f;
  } else {
    zAnim += fabsf(sinf(pPh)) * pAmp * 0.035f;
  }
  if (pLandT > 0) {
    float impact = sinf((1.0f - pLandT / 0.24f) * 3.14159f);
    zAnim -= 0.075f * impact;
  }
  if (hurtFlash > 0 && swingT <= 0) {
    aL -= 0.32f;
    aR += 0.32f;
  }
  if (swingT > 0) {
    bool skillSwing = swingT > 0.3f && weaponFxT > 0 && weaponFxId == selItem;
    float duration = skillSwing ? 0.48f : 0.3f;
    float u = constrain(1.0f - swingT / duration, 0.0f, 1.0f);
    if (selItem == I_SWORD + 1) {
      aR = -0.75f + 2.45f * sinf(u * 1.5708f);
    } else if (selItem == I_SWORD + 2) {
      aR = u < 0.48f ? -0.35f : 0.65f + 0.65f * sinf((u - 0.48f) * 3.14159f);
    } else if (selItem == I_SWORD + 3) {
      aR = -0.35f + 1.55f * sinf(u * 3.14159f);
    } else if (selItem == I_FIRESW) {
      aR = -1.05f + 2.8f * sinf(u * 1.5708f);
    } else if (selItem == I_ENDSW) {
      aR = u < 0.35f ? -0.9f : 1.25f - 1.9f * (u - 0.35f);
    } else if (u < 0.26f) {
      float q = u / 0.26f;
      q = q * q * (3.0f - 2.0f * q);
      aR = -0.55f - 0.35f * q;
    } else if (u < 0.56f) {
      float q = (u - 0.26f) / 0.30f;
      q = q * q * (3.0f - 2.0f * q);
      aR = -0.90f + 2.65f * q;
    } else {
      float q = (u - 0.56f) / 0.44f;
      q = q * q * (3.0f - 2.0f * q);
      aR = 1.75f - 1.60f * q;
    }
  }
  float hpit = pitch * 0.85f;
  int tk = 0;
  const uint8_t* tc = other;
  static const uint8_t FIREC[3] = {255, 120, 30}, ENDC[3] = {150, 60, 220}, GUNC[3] = {60, 60, 72};
  if (selItem == I_FIRESW) { tk = 1; tc = FIREC; }
  else if (selItem == I_ENDSW) { tk = 1; tc = ENDC; }
  else if (isGun(selItem)) { tk = 4; tc = GUNC; }
  else if (selItem >= I_SWORD && selItem < I_SWORD + 4) { tk = 1; tc = TIERC[selItem - I_SWORD]; }
  else if (selItem >= I_PICK && selItem < I_PICK + 4) { tk = 2; tc = TIERC[selItem - I_PICK]; }
  else if (selItem > 0 && selItem < NBLOCK) { tk = 3; tc = &BI[selItem].r; }
  else if (selItem > 0) tk = 3;
  if (tk == 4) aR = 1.45f - gunKick * 0.5f;
  drawHumanoid(px, py, zAnim, yaw, legs, body, head, body, animPh, animAmp, hpit, aL, aR, t, tk, tc);
  drawLimb(px, py, yaw, 0, 0, 0.05f, 0.04f, 0.21f, zAnim + 1.32f, 0.12f, 0.22f, hpit, nose, t, false);
}

void drawProj(const Proj& p) {
  static const uint8_t arr[3] = {190, 190, 195}, fire[3] = {255, 130, 20};
  static const uint8_t potion[3] = {82, 235, 115}, prism[3] = {75, 220, 235};
  if (p.kind == 0) drawBox(p.x, p.y, atan2f(p.vy, p.vx), 0, 0, 0.03f, 0.3f, p.z - 0.03f, p.z + 0.03f, arr, 0, false);
  else {
    const uint8_t* color = p.kind == 2 ? potion : (p.kind == 3 ? prism : fire);
    drawBox(p.x, p.y, 0, 0, 0, 0.16f, 0.16f, p.z - 0.16f, p.z + 0.16f, color, 0, true);
  }
}

void drawEntity(int idx) {
  if (idx < MAXE) {
    Ent& e = ents[idx];
    switch (e.type) {
      case E_PIG: drawPig(e); break;
      case E_SPIDER: case E_CAVE_SPIDER: drawSpider(e); break;
      case E_CREEPER: drawCreeper(e); break;
      case E_WITCH: drawWitch(e); break;
      case E_GUARDIAN: drawGuardian(e); break;
      case E_PHANTOM: drawPhantom(e); break;
      case E_ENDER: drawEnder(e); break;
      case E_BLAZE: drawBlaze(e); break;
      case E_DRAGON: drawDragon(e); break;
      case E_SLIME: case E_KSLIME: drawSlime(e); break;
      case E_DEMONEYE: drawDemonEye(e); break;
      case E_EATER: drawEater(e); break;
      case E_BAT: drawBat(e); break;
      case E_FISH: drawFish(e); break;
      case E_DROWNED: drawDrowned(e); break;
      case E_VILLAGER: drawVillager(e); break;
      case E_EOC: drawEoc(e); break;
      case E_SKELETRON: drawSkeletron(e); break;
      case E_DUMMY: drawDummy(e); break;
      default: drawEnemy(e); break;
    }
  } else if (idx == MAXE) drawPlayerAvatar();
  else drawProj(projs[idx - MAXE - 1]);
}

void bucketAt(int idx, int ix0, int iy0, float wx, float wy, float wz) {
  int i = (int)floorf(wx) - ix0, j = (int)floorf(wy) - iy0, z = (int)floorf(wz);
  if (i < 0 || i >= NW || j < 0 || j >= NW) return;
  if (z < 0) z = 0;
  if (z >= CZ) z = CZ - 1;
  entNext[idx] = entHead[i][j][z];
  entHead[i][j][z] = (int8_t)idx;
}

// ======================= RENDER CA THE GIOI =======================
void renderWorld(float cx, float cy, float cz, float yv, float pv, bool showEnts, bool showPlayer) {
  setCam(cx, cy, cz, yv, pv);
  int ix0 = (int)floorf(camX) - NR, iy0 = (int)floorf(camY) - NR;
  int hcol = colHeight((int)floorf(camX), (int)floorf(camY));
  bool under = (curDim == 0 && camZ < hcol - 2.5f);
  setupEnv(under);
  updateShade();

  // camera trong nuoc / lava
  uint8_t cb = getB((int)floorf(camX), (int)floorf(camY), (int)floorf(camZ));
  int cfk = (cb == 255) ? 0 : fluidKind(cb);
  if (cfk == 1) { fogR = 14; fogG = 52; fogB = 125; fogS = 0.5f; fogE = 11; if (gAmb < 0.5f) gAmb = 0.5f; }
  else if (cfk == 2) { fogR = 210; fogG = 70; fogB = 10; fogS = 0.2f; fogE = 3.5f; gAmb = 1.0f; }
  uint16_t fogC = c565(fogR, fogG, fogB);

  uint16_t* buf = view->getBuffer();
  if (cfk || shaderMode == 0) {
    for (int y = 0; y < VH; y++) {
      uint16_t c = cfk ? fogC : skyRow[y];
      uint16_t* p = buf + y * VW;
      for (int x = 0; x < VW; x++) p[x] = c;
    }
  } else {                                                      // troi dither Bayer 4x4 (het soc mau)
    for (int y = 0; y < VH; y++) {
      uint16_t pat[4];
      for (int k = 0; k < 4; k++) {
        int b4 = BAYER4[y & 3][k];
        int r = (skyR16[y] + b4 * 8) >> 4, g = (skyG16[y] + b4 * 4) >> 4, bl = (skyB16[y] + b4 * 8) >> 4;
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (bl > 255) bl = 255;
        pat[k] = (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (bl >> 3));
      }
      uint16_t* p = buf + y * VW;
      for (int x = 0; x < VW; x++) p[x] = pat[x & 3];
    }
    drawSkyShader();
  }

  buildLocal(ix0, iy0);
  if (!cfk && (curDim == 2 || (curDim == 0 && !under))) drawFarTiles();

  memset(entHead, -1, sizeof entHead);
  if (showEnts) {
    for (int i = 0; i < MAXE; i++)
      if (ents[i].alive) bucketAt(i, ix0, iy0, ents[i].x, ents[i].y, ents[i].z + 0.6f);
    for (int k = 0; k < MAXP; k++)
      if (projs[k].alive) bucketAt(MAXE + 1 + k, ix0, iy0, projs[k].x, projs[k].y, projs[k].z);
    if (showPlayer) bucketAt(MAXE, ix0, iy0, px, py, pz + 0.85f);
  }

  int oi[NW], oj[NW], oz[CZ];
  makeOrder(oi, NW, (int)floorf(camX) - ix0);
  makeOrder(oj, NW, (int)floorf(camY) - iy0);
  makeOrder(oz, CZ, (int)floorf(camZ));
  for (int a = 0; a < NW; a++) {
    int i = oi[a], wx = ix0 + i;
    for (int b = 0; b < NW; b++) {
      int j = oj[b], wy = iy0 + j;
      float dx = wx + 0.5f - camX, dy = wy + 0.5f - camY;
      if (dx * dx + dy * dy > NEAR_R * NEAR_R) continue;
      for (int c = 0; c < CZ; c++) {
        int z = oz[c];
        uint8_t bb = loc[i][j][z];
        if (bb != 0 && bb != 255 && bb < NBLOCK) drawBlock(i, j, z, wx, wy, bb, blockLit(i, j, z, wx, wy));
        for (int e = entHead[i][j][z]; e >= 0; e = entNext[e]) drawEntity(e);
      }
    }
  }
  if (showEnts)
    for (int i = 0; i < MAXE; i++)
      if (ents[i].alive && isBoss(ents[i].type)) {
        int li = (int)floorf(ents[i].x) - ix0, lj = (int)floorf(ents[i].y) - iy0;
        if (li < 0 || li >= NW || lj < 0 || lj >= NW) drawEntity(i);
      }
  postShader(cfk);
}

void line3D(V3 a, V3 b, uint16_t col) {
  V3 p = toCam(a.x, a.y, a.z), q = toCam(b.x, b.y, b.z);
  if (p.z < NEAR_Z && q.z < NEAR_Z) return;
  if (p.z < NEAR_Z) { float t = (NEAR_Z - p.z) / (q.z - p.z); p.x += (q.x - p.x) * t; p.y += (q.y - p.y) * t; p.z = NEAR_Z; }
  if (q.z < NEAR_Z) { float t = (NEAR_Z - q.z) / (p.z - q.z); q.x += (p.x - q.x) * t; q.y += (p.y - q.y) * t; q.z = NEAR_Z; }
  float x0 = CXs + focalNow() * p.x / p.z, y0 = CYs - focalNow() * p.y / p.z;
  float x1 = CXs + focalNow() * q.x / q.z, y1 = CYs - focalNow() * q.y / q.z;
  if (fabsf(x0) > 1500 || fabsf(y0) > 1500 || fabsf(x1) > 1500 || fabsf(y1) > 1500) return;
  view->drawLine((int)x0, (int)y0, (int)x1, (int)y1, col);
}

void boxOutline(float x0, float y0, float z0, float x1, float y1, float z1, uint16_t col) {
  V3 c[8];
  for (int i = 0; i < 8; i++) { c[i].x = (i & 1) ? x1 : x0; c[i].y = (i & 2) ? y1 : y0; c[i].z = (i & 4) ? z1 : z0; }
  const uint8_t E[12][2] = {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
  for (int i = 0; i < 12; i++) line3D(c[E[i][0]], c[E[i][1]], col);
}

// ======================================================================
//                     LOGIC GAME: DO, CHE TAO, MOB, LUU
// ======================================================================

// ---------- kho do ----------
void addItem(int id, int n) {
  if (id <= 0 || id >= NITEM) return;
  int v = cnt[id] + n;
  int cap = 99;
  if (id == I_AMMO) {
    for (int i = 0; i < 3; i++) cap -= gunMag[i];
  } else if (id == I_CELL) cap -= gunMag[3];
  if (cap < 0) cap = 0;
  cnt[id] = (uint8_t)(v > cap ? cap : (v < 0 ? 0 : v));
  hudDirty = true;
  if (selItem == 0 && cnt[id] > 0) selItem = id;
}

int buildList(uint8_t* lst) {
  int n = 0;
  for (int i = 1; i < NITEM; i++) if (cnt[i] > 0) lst[n++] = (uint8_t)i;
  return n;
}

void cycleItem(int dir) {
  uint8_t lst[NITEM];
  int n = buildList(lst);
  if (n == 0) { selItem = 0; hudDirty = true; return; }
  int idx = -1;
  for (int i = 0; i < n; i++) if (lst[i] == selItem) idx = i;
  if (idx < 0) idx = (dir > 0) ? -1 : 0;
  idx = (idx + dir + n) % n;
  selItem = lst[idx];
  hudDirty = true;
}

void fixSel() {
  if (selItem > 0 && cnt[selItem] == 0) { cycleItem(1); if (selItem > 0 && cnt[selItem] == 0) selItem = 0; }
  hudDirty = true;
}

bool canCraft(int r) {
  const Recipe& R = RECIPES[r];
  return cnt[R.in1] >= R.n1 && (R.n2 == 0 || cnt[R.in2] >= R.n2);
}

void doCraft(int r) {
  if (!canCraft(r)) return;
  const Recipe& R = RECIPES[r];
  cnt[R.in1] -= R.n1;
  if (R.n2) cnt[R.in2] -= R.n2;
  addItem(R.out, R.outN);
  fixSel();
}

// ---------- cong cu ----------
int bestTier(int base) { for (int t = 3; t >= 0; t--) if (cnt[base + t] > 0) return t + 1; return 0; }
float pickMult(int tier) { static const float m[5] = {0.33f, 1.0f, 1.8f, 3.0f, 4.5f}; return m[tier]; }
int swordDmg() {
  static const int d[5] = {2, 4, 5, 6, 7};
  if (selItem >= I_SWORD && selItem < I_SWORD + 4) return d[selItem - I_SWORD + 1];
  return d[bestTier(I_SWORD)];
}

float breakTime(uint8_t b) {
  if (b == 0 || b >= NBLOCK) return -1;
  const BInfo& bi = BI[b];
  if (bi.hard < 0) return -1;
  if (creative) return 0.12f;
  float m = bi.pick ? pickMult(bestTier(I_PICK)) : 1.0f;
  return bi.hard / (m * (1.0f + 0.15f * skl[2]));
}
bool dropOk(uint8_t b) { const BInfo& bi = BI[b]; return !bi.pick || bestTier(I_PICK) >= bi.tier; }

// ---------- sat thuong ----------
void damagePlayer(int d) {
  if (creative || trainMode || invul > 0 || deadUntil) return;
  d = imax(1, d - skl[5]);
  hp -= d;
  invul = 0.7f;
  hurtFlash = 0.35f;
  hudDirty = true;
  if (hp <= 0) { hp = 0; deadUntil = millis() + 2500; }
}

void respawnPlayer() {
  hp = 20; deadUntil = 0; invul = 2.0f; hurtFlash = 0;
  if (curDim == 2) {                                   // hoi sinh tai san spawn o The End
    px = -13.5f; py = 0.5f; pz = 13; vz = 0; yaw = 0; pitch = -0.2f; fly = false; peakZ = pz; air = 10;
    hudDirty = true;
    setMsg("Hồi sinh ở bệ spawn End");
    return;
  }
  switchDim(0, spawnX, spawnY, 1);
  hudDirty = true;
}

// ---------- tia ngam ----------
void castRay(bool wantFluid) {
  const float REACH = 5.5f;
  float ox = px, oy = py, oz = pz + EYE;
  float cp = cosf(pitch);
  float dx = cosf(yaw) * cp, dy = sinf(yaw) * cp, dz = sinf(pitch);
  int x = (int)floorf(ox), y = (int)floorf(oy), z = (int)floorf(oz);
  int sx = dx > 0 ? 1 : -1, sy = dy > 0 ? 1 : -1, sz = dz > 0 ? 1 : -1;
  float tdx = dx != 0 ? fabsf(1.0f / dx) : 1e30f, tdy = dy != 0 ? fabsf(1.0f / dy) : 1e30f, tdz = dz != 0 ? fabsf(1.0f / dz) : 1e30f;
  float tmx = dx != 0 ? (dx > 0 ? (x + 1 - ox) : (ox - x)) * tdx : 1e30f;
  float tmy = dy != 0 ? (dy > 0 ? (y + 1 - oy) : (oy - y)) * tdy : 1e30f;
  float tmz = dz != 0 ? (dz > 0 ? (z + 1 - oz) : (oz - z)) * tdz : 1e30f;
  tgt.hit = false;
  int lx = x, ly = y, lz = z;
  for (int i = 0; i < 40; i++) {
    float t;
    lx = x; ly = y; lz = z;
    if (tmx < tmy && tmx < tmz) { t = tmx; x += sx; tmx += tdx; }
    else if (tmy < tmz)         { t = tmy; y += sy; tmy += tdy; }
    else                        { t = tmz; z += sz; tmz += tdz; }
    if (t > REACH) break;
    if (z < 0 || z >= CZ) break;
    uint8_t b = getB(x, y, z);
    if (b == 255) break;
    if (b != 0 && (BI[b].solid || rsThin(b) || (wantFluid && fluidKind(b) != 0))) {
      tgt.hit = true; tgt.hx = x; tgt.hy = y; tgt.hz = z; tgt.lx = lx; tgt.ly = ly; tgt.lz = lz;
      return;
    }
  }
}

float entHW(const Ent& e) {
  switch (e.type) {
    case E_DRAGON: return 1.5f;
    case E_KSLIME: return 1.1f;
    case E_EOC: return 0.9f;
    case E_SKELETRON: return 0.7f;
    case E_SLIME: return 0.4f;
    case E_SPIDER: case E_CAVE_SPIDER: return 0.48f;
    case E_BAT: case E_FISH: return 0.2f;
    case E_GUARDIAN: return 0.42f;
    case E_PHANTOM: return 0.5f;
  }
  return 0.3f;
}
float entH(const Ent& e) {
  switch (e.type) {
    case E_PIG: return 0.9f;
    case E_ENDER: return 2.7f;
    case E_BLAZE: return 1.5f;
    case E_DRAGON: return 1.5f;
    case E_KSLIME: return 1.8f;
    case E_EOC: return 1.9f;
    case E_SKELETRON: return 1.2f;
    case E_SLIME: return 0.8f;
    case E_DEMONEYE: return 0.6f;
    case E_EATER: return 0.7f;
    case E_BAT: return 0.4f;
    case E_FISH: return 0.3f;
    case E_SPIDER: return 0.75f;
    case E_CAVE_SPIDER: return 0.58f;
    case E_CREEPER: return 1.55f;
    case E_HUSK: case E_STRAY: return 1.8f;
    case E_WITCH: return 1.83f;
    case E_GUARDIAN: return 1.25f;
    case E_PHANTOM: return 0.8f;
  }
  return 1.8f;
}

int pickEntity(float reach) {
  float ox = px, oy = py, oz = pz + EYE;
  float cp = cosf(pitch);
  float dx = cosf(yaw) * cp, dy = sinf(yaw) * cp, dz = sinf(pitch);
  for (float t = 0.25f; t <= reach; t += 0.15f) {
    float x = ox + dx * t, y = oy + dy * t, z = oz + dz * t;
    if (solidAt((int)floorf(x), (int)floorf(y), (int)floorf(z))) return -1;
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      if (!e.alive) continue;
      float hw = entHW(e) + 0.06f;
      if (fabsf(x - e.x) < hw && fabsf(y - e.y) < hw && z > e.z - 0.05f && z < e.z + entH(e) + 0.05f) return i;
    }
  }
  return -1;
}

bool collidesBox(float x, float y, float z, float hw, float h) {
  int x0 = (int)floorf(x - hw), x1 = (int)floorf(x + hw);
  int y0 = (int)floorf(y - hw), y1 = (int)floorf(y + hw);
  int z0 = (int)floorf(z), z1 = (int)floorf(z + h - 0.001f);
  for (int a = x0; a <= x1; a++)
    for (int b = y0; b <= y1; b++)
      for (int c = z0; c <= z1; c++)
        if (solidAt(a, b, c)) return true;
  return false;
}
bool collides(float x, float y, float z) { return collidesBox(x, y, z, HW, PH); }

bool touches(uint8_t type) {
  int x0 = (int)floorf(px - HW), x1 = (int)floorf(px + HW), y0 = (int)floorf(py - HW), y1 = (int)floorf(py + HW);
  int z0 = (int)floorf(pz), z1 = (int)floorf(pz + PH - 0.01f);
  for (int a = x0; a <= x1; a++) for (int b = y0; b <= y1; b++) for (int c = z0; c <= z1; c++) if (getB(a, b, c) == type) return true;
  return false;
}

// bit 1 = cham nuoc, bit 2 = cham lava (bat ky muc nao)
int fluidTouch() {
  int x0 = (int)floorf(px - HW), x1 = (int)floorf(px + HW), y0 = (int)floorf(py - HW), y1 = (int)floorf(py + HW);
  int z0 = (int)floorf(pz), z1 = (int)floorf(pz + PH - 0.01f);
  int m = 0;
  for (int a = x0; a <= x1; a++) for (int b = y0; b <= y1; b++) for (int c = z0; c <= z1; c++) {
    uint8_t bk = getB(a, b, c);
    if (bk == 255) continue;
    int k = fluidKind(bk);
    if (k) m |= k;
  }
  return m;
}

bool overlapsPlayer(int cx, int cy, int cz) {
  return (px + HW > cx && px - HW < cx + 1 && py + HW > cy && py - HW < cy + 1 && pz + PH > cz && pz < cz + 1);
}

bool los(float x0, float y0, float z0, float x1, float y1, float z1) {
  float dx = x1 - x0, dy = y1 - y0, dz = z1 - z0;
  float d = sqrtf(dx * dx + dy * dy + dz * dz);
  int n = (int)(d / 0.4f);
  for (int i = 1; i < n; i++) {
    float t = (float)i / n;
    if (solidAt((int)floorf(x0 + dx * t), (int)floorf(y0 + dy * t), (int)floorf(z0 + dz * t))) return false;
  }
  return true;
}

// ---------- vat pham / khoi ----------
bool isPlaceable(int id) {
  return id >= 1 && id < NBLOCK && id != B_BEDROCK && fluidKind((uint8_t)id) == 0 && id != B_CHEST && id != B_FRAME && id != B_FRAMEE && id != B_PORTAL && id != B_EPORTAL && !rsVariant(id);
}

void checkEndPortal() {
  if (getB(shx - 2, shy, 4) == B_FRAMEE && getB(shx + 2, shy, 4) == B_FRAMEE &&
      getB(shx, shy - 2, 4) == B_FRAMEE && getB(shx, shy + 2, 4) == B_FRAMEE)
    for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) setB(shx + dx, shy + dy, 4, B_EPORTAL);
}

void useItem() {
  {                                                    // tuong tac: nguoi lang, ruong
    int ve = pickEntity(3.2f);
    if (ve >= 0 && ents[ve].type == E_VILLAGER) { tradeVillager(); return; }
    castRay(false);
    if (tgt.hit && getB(tgt.hx, tgt.hy, tgt.hz) == B_CHEST) { lootChest(tgt.hx, tgt.hy, tgt.hz); return; }
    if (tgt.hit && rsInteract(tgt.hx, tgt.hy, tgt.hz, getB(tgt.hx, tgt.hy, tgt.hz))) return;
  }
  if (selItem <= 0) return;
  if (!creative && cnt[selItem] == 0) return;
  if (selItem == I_CROWN || selItem == I_SUSEYE || selItem == I_SKULL) {
    uint8_t bt = (selItem == I_CROWN) ? E_KSLIME : (selItem == I_SUSEYE ? E_EOC : E_SKELETRON);
    if (summonBoss(bt) && !creative) { cnt[selItem]--; fixSel(); }
    return;
  }
  if (selItem == I_PORK || selItem == I_COOKED) {
    if (hp < 20) { hp = imin(20, hp + (selItem == I_COOKED ? 8 : 3)); if (!creative) cnt[selItem]--; fixSel(); }
    return;
  }
  // xo rong: hut nguon nuoc / lava
  if (selItem == I_BUCKET) {
    castRay(true);
    if (!tgt.hit) return;
    uint8_t b0 = getB(tgt.hx, tgt.hy, tgt.hz);
    int k = fluidKind(b0);
    if (k != 0 && fluidLevel(b0) == 0) {
      setB(tgt.hx, tgt.hy, tgt.hz, B_AIR);
      uint8_t full = (k == 1) ? I_WBUCKET : I_LBUCKET;
      if (!creative) { cnt[I_BUCKET]--; addItem(full, 1); if (cnt[I_BUCKET] == 0) selItem = full; fixSel(); }
      else addItem(full, 1);
    }
    return;
  }
  // xo day: do nuoc / lava
  if (selItem == I_WBUCKET || selItem == I_LBUCKET) {
    castRay(false);
    if (!tgt.hit) return;
    int x = tgt.lx, y = tgt.ly, z = tgt.lz;
    if (z < 0 || z >= CZ) return;
    uint8_t b0 = getB(x, y, z);
    if (b0 == 255 || (b0 != 0 && fluidKind(b0) == 0)) return;
    if (curDim == 1 && selItem == I_WBUCKET) return;        // nuoc bay hoi o Nether
    int k = (selItem == I_WBUCKET) ? 1 : 2;
    setB(x, y, z, fluidId(k, 0));
    if (!creative) { cnt[selItem]--; addItem(I_BUCKET, 1); if (cnt[selItem] == 0) selItem = I_BUCKET; fixSel(); }
    return;
  }
  castRay(false);
  if (!tgt.hit) return;
  uint8_t hb2 = getB(tgt.hx, tgt.hy, tgt.hz);
  if (selItem == I_EYE) {
    if (hb2 == B_FRAME) { setB(tgt.hx, tgt.hy, tgt.hz, B_FRAMEE); if (!creative) cnt[I_EYE]--; checkEndPortal(); fixSel(); }
    return;
  }
  if (selItem == I_FLINT) {
    if (hb2 == B_OBS) tryLightPortal(tgt.lx, tgt.ly, tgt.lz);
    else if (hb2 == B_TNT) { setB(tgt.hx, tgt.hy, tgt.hz, B_TNTL); rsSched(tgt.hx, tgt.hy, tgt.hz, 4, 3); }
    return;
  }
  if (isPlaceable(selItem)) {
    int x = tgt.lx, y = tgt.ly, z = tgt.lz;
    if (z < 0 || z >= CZ) return;
    uint8_t b0 = getB(x, y, z);
    if ((b0 != 0 && fluidKind(b0) == 0) || overlapsPlayer(x, y, z)) return;
    int nid = rsPlaceId(selItem, x, y, z);
    if (nid < 0) return;
    if (selItem == B_DOORC && overlapsPlayer(x, y, z + 1)) return;
    if (setB(x, y, z, (uint8_t)nid)) {
      if (selItem == B_DOORC) setB(x, y, z + 1, B_DOORC);
      trainBlocks++;
      if (!creative) { cnt[selItem]--; fixSel(); }
    }
  }
}

void finishBreak(int x, int y, int z) {
  uint8_t b = getB(x, y, z);
  if (b == 0 || b == 255) return;
  int d = BI[b].drop;
  int dn = (b == B_RORE) ? 2 + random(3) : 1;
  if (dropOk(b) && d) addItem(d, dn);
  rsBeforeBreak(x, y, z, b);
  setB(x, y, z, B_AIR);
  trainBlocks++;
  mining = false; mineProg = 0;
}

// ---------- sinh vat ----------
int spawnEntAt(uint8_t type, float x, float y, float z) {
  if (type > E_PHANTOM) return -1;
  if (type == E_HUSK || type == E_PHANTOM || type == E_CAVE_SPIDER || type == E_EATER) return -1;
  int slot = -1;
  for (int i = 0; i < MAXE; i++) if (!ents[i].alive) { slot = i; break; }
  if (slot < 0) return -1;
  Ent& e = ents[slot];
  memset(&e, 0, sizeof e);
  e.alive = true; e.type = type; e.x = x; e.y = y; e.z = z;
  e.yaw = random(0, 628) / 100.0f;
  e.yawTarget = e.yaw;
  e.ph = random(0, 628) / 100.0f;
  static const float HPS[E_PHANTOM + 1] = {
    10, 20, 20, 40, 20, 20, 120, 14, 12, 18, 6, 20, 4, 20, 150, 140, 170, 100,
    16, 12, 30, 18, 18, 24, 30, 22
  };
  e.hp = HPS[type];
  e.t1 = 1.0f;
  if (type == E_EOC || type == E_SKELETRON) e.t1 = 3.5f;
  if (type == E_DRAGON) { e.vx = 0; e.vy = 17; e.flag = 0; e.t1 = 6; e.t2 = 4; }
  if (type == E_PHANTOM) e.z += 4.0f;
  return slot;
}

int countType(uint8_t t) { int n = 0; for (int i = 0; i < MAXE; i++) if (ents[i].alive && ents[i].type == t) n++; return n; }

void fireProj(uint8_t kind, float x, float y, float z, float tx, float ty, float tz, float speed, uint8_t dmg) {
  int s = -1;
  for (int i = 0; i < MAXP; i++) if (!projs[i].alive) { s = i; break; }
  if (s < 0) return;
  float dx = tx - x, dy = ty - y, dz = tz - z;
  float d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f;
  Proj& p = projs[s];
  p.alive = true; p.kind = kind; p.x = x; p.y = y; p.z = z;
  p.vx = dx / d * speed; p.vy = dy / d * speed; p.vz = dz / d * speed;
  if (kind == 0) p.vz += 5.0f * (d / speed);
  p.life = 5; p.dmg = dmg;
}

void updateProjs(float dt) {
  for (int i = 0; i < MAXP; i++) {
    Proj& p = projs[i];
    if (!p.alive) continue;
    p.life -= dt;
    p.x += p.vx * dt; p.y += p.vy * dt; p.z += p.vz * dt;
    if (p.kind == 0) p.vz -= 10.0f * dt;
    if (p.life <= 0 || solidAt((int)floorf(p.x), (int)floorf(p.y), (int)floorf(p.z))) { p.alive = false; continue; }
    if (fabsf(p.x - px) < HW + 0.2f && fabsf(p.y - py) < HW + 0.2f && p.z > pz - 0.1f && p.z < pz + PH + 0.1f) {
      damagePlayer(p.dmg);
      p.alive = false;
    }
  }
}

bool teleportEnt(Ent& e, float cx, float cy, float rmin, float rmax) {
  for (int t = 0; t < 12; t++) {
    float a = random(0, 628) / 100.0f, r = rmin + random(0, 100) / 100.0f * (rmax - rmin);
    int x = (int)floorf(cx + cosf(a) * r), y = (int)floorf(cy + sinf(a) * r), zc = (int)floorf(e.z), zf;
    if (floorAt(x, y, imax(1, zc - 6), imin(CZ - 4, zc + 6), zf)) {
      e.x = x + 0.5f; e.y = y + 0.5f; e.z = (float)zf; e.vx = e.vy = e.vz = 0;
      return true;
    }
  }
  return false;
}

void killEnt(Ent& e) {
  e.alive = false;
  kills++;
  addXp(xpFor(e.type));
  switch (e.type) {
    case E_PIG: addItem(I_PORK, 1 + random(2)); break;
    case E_ZOMBIE: if (random(100) < 40) addItem(I_STICK, 1); break;
    case E_SKEL: if (random(100) < 50) addItem(I_COAL, 1); if (random(100) < 50) addItem(I_BONE, 1); break;
    case E_HUSK: case E_SPIDER: case E_CAVE_SPIDER: addItem(I_STICK, 1); break;
    case E_STRAY: addItem(I_BONE, 1); break;
    case E_CREEPER: addItem(I_POWDER, 1); break;
    case E_WITCH: addItem(I_ROD, 1); if (random(100) < 40) addItem(I_EYE, 1); break;
    case E_GUARDIAN: addItem(I_PEARL, 1); if (random(100) < 35) addItem(I_DIAM, 1); break;
    case E_PHANTOM: addItem(I_POWDER, 1 + random(2)); break;
    case E_SLIME: addItem(I_GEL, 1 + random(2)); break;
    case E_DEMONEYE: if (random(100) < 40) addItem(I_LENS, 1); break;
    case E_EATER: if (random(100) < 50) addItem(I_LENS, 1); break;
    case E_DROWNED: if (random(100) < 35) addItem(I_IRON, 1); break;
    case E_FISH: addItem(I_PORK, 1); break;
    case E_KSLIME: addItem(I_GEL, 20); addItem(I_GOLD, 4); addItem(I_DIAM, 1); setMsg("Đã hạ King Slime!"); break;
    case E_EOC: addItem(I_DIAM, 3); addItem(I_GOLD, 5); addItem(I_LENS, 5); setMsg("Đã hạ Eye of Cthulhu!"); break;
    case E_SKELETRON: addItem(I_DIAM, 4); addItem(I_GOLD, 6); addItem(I_BONE, 10); addItem(I_PEARL, 2); setMsg("Đã hạ Skeletron!"); break;
    case E_ENDER: addItem(I_PEARL, 1); break;
    case E_PIGMAN: if (random(100) < 45) addItem(I_GOLD, 1); break;
    case E_BLAZE: if (random(100) < 60) addItem(I_ROD, 1); break;
    case E_DRAGON:
      dragonDead = true;
      for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) setB(dx, dy, 13, B_EPORTAL);
      break;
  }
}

void attackEnt(int idx) {
  Ent& e = ents[idx];
  e.hp -= creative ? 20 : weaponDmg();
  if (selItem == I_FIRESW) e.burn = 3.0f;
  if (selItem == I_ENDSW && hp < 20) { hp++; hudDirty = true; }
  if (selItem == I_FIRESW || selItem == I_ENDSW ||
      (selItem >= I_SWORD && selItem < I_SWORD + 4)) {
    weaponFxId = selItem;
    weaponFxT = 0.28f;
  }
  e.hurt = 0.35f;
  float dx = e.x - px, dy = e.y - py, d = sqrtf(dx * dx + dy * dy) + 0.001f;
  if (!isBoss(e.type)) { e.vx = dx / d * 6.0f; e.vy = dy / d * 6.0f; e.vz = 4.5f; }
  if (e.type == E_PIGMAN) e.flag = 1;
  if (e.type == E_ENDER) { e.flag = 1; if (random(100) < 35) teleportEnt(e, e.x, e.y, 4, 9); }
  swingT = 0.3f;
  if (e.hp <= 0) killEnt(e);
}

// vat ly sinh vat: trong nuoc noi len cham va co the nhay len bo, trong lava bi chay
void entPhysics(Ent& e, float mx, float my, float dt, bool flying, bool jumpOver) {
  float hw = entHW(e), h = entH(e);
  int fkE = 0;
  if (!flying) {
    uint8_t fb = getB((int)floorf(e.x), (int)floorf(e.y), (int)floorf(e.z + 0.4f));
    if (fb != 255) fkE = fluidKind(fb);
  }
  if (fkE) { mx *= 0.6f; my *= 0.6f; }
  bool blocked = false;
  if (!collidesBox(e.x + mx, e.y, e.z, hw, h)) e.x += mx; else blocked = true;
  if (!collidesBox(e.x, e.y + my, e.z, hw, h)) e.y += my; else blocked = true;
  if (flying) {
    float nz = e.z + e.vz * dt;
    if (!collidesBox(e.x, e.y, nz, hw, h)) e.z = nz;
    return;
  }
  if (fkE) {
    float tv = 1.6f;
    if (e.type == E_DROWNED) tv = fminf(2.0f, fmaxf(-2.0f, (pz - e.z) * 1.2f));
    e.vz += (tv - e.vz) * fminf(1.0f, 4.0f * dt);
    if (fkE == 2) { e.hp -= 4.0f * dt; e.hurt = 0.25f; if (e.hp <= 0) { e.alive = false; return; } }
  } else e.vz -= 22.0f * dt;
  float nz = e.z + e.vz * dt;
  bool ground = false;
  if (collidesBox(e.x, e.y, nz, hw, h)) { if (e.vz < 0) { e.z = floorf(nz) + 1.0f; ground = true; } e.vz = 0; }
  else e.z = nz;
  if (blocked && jumpOver && (ground || fkE)) e.vz = fkE ? 4.5f : 6.6f;
}

void updateEntities(float dt) {
  const float twoPi = 6.2831853f;
  const float pi = 3.1415927f;
  for (int i = 0; i < MAXE; i++) {
    Ent& e = ents[i];
    if (!e.alive) continue;
    float turn = fmodf(e.yawTarget - e.yaw + pi, twoPi);
    if (turn < 0) turn += twoPi;
    turn -= pi;
    e.yaw += turn * (1.0f - expf(-12.0f * dt));
    e.hurt = fmaxf(0, e.hurt - dt);
    e.t1 -= dt; e.t2 -= dt;
    if (e.burn > 0) { e.burn -= dt; e.hp -= 2.0f * dt; e.hurt = fmaxf(e.hurt, 0.12f); if (e.hp <= 0) { killEnt(e); continue; } }
    float oxx = e.x, oyy = e.y;
    float dxp = px - e.x, dyp = py - e.y, dist = sqrtf(dxp * dxp + dyp * dyp);
    if (!isBoss(e.type) && (dist > 42 || !chunkAtW((int)floorf(e.x), (int)floorf(e.y)))) { e.alive = false; continue; }
    float sp = 0;
    bool fl = false;

    switch (e.type) {
      case E_PIG:
        if (e.t1 <= 0) { e.t1 = 1.0f + random(0, 200) / 100.0f; if (random(100) < 45) e.yawTarget = random(0, 628) / 100.0f; e.t2 = (random(100) < 55) ? 1.0f : 0; }
        sp = (e.t2 > 0) ? 0.9f : 0;
        if (e.hurt > 0) { e.yawTarget = atan2f(-dyp, -dxp); sp = 2.4f; }
        break;
      case E_ZOMBIE:
      case E_HUSK:
        if (dist < 14) { e.yawTarget = atan2f(dyp, dxp); sp = 1.7f; }
        if (dist < 1.0f && fabsf(pz - e.z) < 1.6f && e.t1 <= 0) { damagePlayer(3); e.t1 = 1.2f; }
        break;
      case E_SKEL:
      case E_STRAY:
        e.flag = (dist < 18) ? 1 : 0;
        if (dist < 18) {
          e.yawTarget = atan2f(dyp, dxp);
          if (dist > 9) sp = 1.4f; else if (dist < 5) sp = -1.4f;
          if (dist < 16 && e.t1 <= 0 && los(e.x, e.y, e.z + 1.5f, px, py, pz + 1.2f)) {
            fireProj(0, e.x, e.y, e.z + 1.5f, px, py, pz + 1.2f, 16, 4);
            e.t1 = 1.8f + random(0, 80) / 100.0f;
          }
        }
        break;
      case E_WITCH:
        e.flag = (e.t2 > 0) ? 1 : 0;
        if (dist < 18) {
          e.yawTarget = atan2f(dyp, dxp);
          if (dist > 10) sp = 1.0f;
          else if (dist < 5) sp = -1.0f;
          if (dist < 16 && e.t1 <= 0 && los(e.x, e.y, e.z + 1.4f, px, py, pz + 1.0f)) {
            fireProj(2, e.x, e.y, e.z + 1.0f, px, py, pz + 1.0f, 9.0f, 4);
            e.t1 = 2.2f + random(0, 60) / 100.0f;
            e.t2 = 0.35f;
            e.flag = 1;
          }
        }
        if (e.hp < 13.2f && e.t2 <= 0 && e.t1 < 1.0f) {
          e.hp = fminf(24.0f, e.hp + 4.0f);
          e.t1 = 5.0f;
        }
        break;
      case E_GUARDIAN: {
        fl = true;
        e.ph += dt * 1.5f;
        e.yawTarget = atan2f(dyp, dxp);
        float tx = px + cosf(e.ph) * 2.0f, ty = py + sinf(e.ph) * 2.0f;
        float tz = pz + 1.2f + sinf(e.ph * 1.7f) * 0.45f;
        float gx = tx - e.x, gy = ty - e.y, gz = tz - e.z;
        float gd = sqrtf(gx * gx + gy * gy + gz * gz) + 0.001f;
        float gsp = fminf(4.0f, gd * 1.2f);
        e.vz = gz / gd * gsp;
        entPhysics(e, gx / gd * gsp * dt, gy / gd * gsp * dt, dt, true, false);
        if (dist < 20 && e.flag == 0 && e.t1 <= 0 &&
            los(e.x, e.y, e.z + 0.7f, px, py, pz + 1.0f)) {
          e.flag = 1;
          e.t2 = 0.75f;
        } else if (e.flag == 1 && e.t2 <= 0) {
          fireProj(3, e.x, e.y, e.z + 0.7f, px, py, pz + 1.0f, 11.0f, 5);
          e.flag = 0;
          e.t1 = 2.8f;
        }
        if (dist < 0.9f && fabsf(pz + 0.8f - e.z) < 1.0f && e.t1 <= 0) {
          damagePlayer(3);
          e.t1 = 1.2f;
        }
        continue; }
      case E_PHANTOM: {
        fl = true;
        if (dayB > 0.78f) { e.alive = false; continue; }
        e.yawTarget = atan2f(dyp, dxp);
        if (e.flag == 0) {
          e.ph += dt * 1.3f;
          float tx = px + cosf(e.ph) * 5.0f, ty = py + sinf(e.ph) * 5.0f;
          float tz = pz + 5.0f + sinf(e.ph * 1.8f) * 1.2f;
          float fx = tx - e.x, fy = ty - e.y, fz = tz - e.z;
          float fd = sqrtf(fx * fx + fy * fy + fz * fz) + 0.001f;
          float fsp = fminf(5.0f, fd * 1.4f);
          e.vz = fz / fd * fsp;
          entPhysics(e, fx / fd * fsp * dt, fy / fd * fsp * dt, dt, true, false);
          if (dist < 20 && e.t1 <= 0) { e.flag = 1; e.t2 = 1.5f; }
        } else {
          float fx = px - e.x, fy = py - e.y, fz = pz + 0.8f - e.z;
          float fd = sqrtf(fx * fx + fy * fy + fz * fz) + 0.001f;
          float fsp = 10.0f;
          e.vz = fz / fd * fsp;
          entPhysics(e, fx / fd * fsp * dt, fy / fd * fsp * dt, dt, true, false);
          if (fd < 1.4f || e.t2 <= 0) {
            if (fd < 1.8f) damagePlayer(5);
            e.flag = 0;
            e.t1 = 3.5f + random(0, 30) / 10.0f;
          }
        }
        continue; }
      case E_SPIDER:
      case E_CAVE_SPIDER:
        if (dist < 18) { e.yawTarget = atan2f(dyp, dxp); sp = e.type == E_CAVE_SPIDER ? 2.5f : 2.0f; }
        if (dist < 1.0f && fabsf(pz - e.z) < 1.1f && e.t1 <= 0) {
          damagePlayer(e.type == E_CAVE_SPIDER ? 4 : 3);
          e.t1 = 1.0f;
        }
        break;
      case E_CREEPER:
        if (dist < 12) { e.yawTarget = atan2f(dyp, dxp); sp = e.flag ? 0 : 1.25f; }
        if (!e.flag && dist < 2.4f) { e.flag = 1; e.t2 = 1.15f; }
        if (e.flag && dist > 4.0f) { e.flag = 0; e.t2 = 0; }
        if (e.flag && e.t2 <= 0) {
          if (dist < 3.0f && fabsf(pz - e.z) < 2.0f) damagePlayer(8);
          e.alive = false;
          setMsg("Creeper phát nổ!");
        }
        break;
      case E_ENDER: {
        float ex = e.x - px, ey = e.y - py, ez = (e.z + 2.4f) - (pz + EYE);
        float d3 = sqrtf(ex * ex + ey * ey + ez * ez) + 0.001f;
        float cp = cosf(pitch), lx = cosf(yaw) * cp, ly = sinf(yaw) * cp, lz = sinf(pitch);
        if (!e.flag && d3 < 24 && (ex * lx + ey * ly + ez * lz) / d3 > 0.982f && los(px, py, pz + EYE, e.x, e.y, e.z + 2.4f)) e.flag = 1;
        if (e.flag) {
          e.yawTarget = atan2f(dyp, dxp); sp = 4.4f;
          if (dist < 1.3f && fabsf(pz - e.z) < 2.0f && e.t1 <= 0) { damagePlayer(7); e.t1 = 1.0f; }
          if (e.t2 <= 0) { e.t2 = 3.0f + random(0, 30) / 10.0f; if (dist > 4) teleportEnt(e, px, py, 2.5f, 4.5f); }
        } else {
          if (e.t2 <= 0) { e.t2 = 2.0f + random(0, 20) / 10.0f; e.yawTarget = random(0, 628) / 100.0f; }
          sp = (e.t2 > 1.0f) ? 0.8f : 0;
        }
        break; }
      case E_PIGMAN:
        if (e.flag) {
          e.yawTarget = atan2f(dyp, dxp); sp = 2.6f;
          if (dist < 1.1f && fabsf(pz - e.z) < 1.6f && e.t1 <= 0) { damagePlayer(5); e.t1 = 1.0f; }
        } else {
          if (e.t2 <= 0) { e.t2 = 1.5f + random(0, 20) / 10.0f; e.yawTarget = random(0, 628) / 100.0f; }
          sp = (e.t2 > 0.8f) ? 0.9f : 0;
        }
        break;
      case E_DUMMY: {
        e.vx = e.vy = 0;
        if (e.hp < e.ph - 0.01f) { dummyHits++; lastDmg = (int)(e.ph - e.hp + 0.5f); dmgShow = 1.6f; }
        e.ph = e.hp;
        if (e.hp < 40) { e.hp = 100; e.ph = 100; }
        break; }
      case E_DROWNED:
        if (dist < 22) { e.yawTarget = atan2f(dyp, dxp); sp = 1.9f; }
        if (dist < 1.0f && fabsf(pz - e.z) < 1.8f && e.t1 <= 0) { damagePlayer(4); e.t1 = 1.2f; }
        break;
      case E_VILLAGER:
        if (e.t2 <= 0) { e.t2 = 2.0f + random(0, 300) / 100.0f; if (random(100) < 60) e.yawTarget = random(0, 628) / 100.0f; e.flag = (random(100) < 55) ? 1 : 0; }
        sp = e.flag ? 0.7f : 0;
        break;
      case E_SLIME: case E_KSLIME: {
        bool big = (e.type == E_KSLIME);
        float shw = entHW(e), shh = entH(e);
        bool gr = collidesBox(e.x, e.y, e.z - 0.06f, shw, shh);
        if (gr) {
          e.vx = e.vy = 0;
          if (e.t1 <= 0) {
            if (dist < (big ? 40.0f : 16.0f)) {
              e.yawTarget = atan2f(dyp, dxp);
              float s2 = big ? 5.5f : 3.2f;
              e.vx = cosf(e.yawTarget) * s2; e.vy = sinf(e.yawTarget) * s2; e.vz = big ? 10.5f : 7.0f;
              e.t1 = (big ? 1.8f : 1.2f) + random(0, 100) / 100.0f;
            } else e.t1 = 1.0f;
          }
        }
        entPhysics(e, e.vx * dt, e.vy * dt, dt, false, false);
        if (!e.alive) continue;
        e.ph += dt * (gr ? 3.0f : 8.0f);
        if (dist < shw + 0.45f && fabsf(pz - e.z) < shh + 0.3f && e.t2 <= 0) { damagePlayer(big ? 6 : (e.flag == 4 ? 4 : 2)); e.t2 = 1.0f; }
        if (big) {
          int stage = e.hp < 37 ? 3 : (e.hp < 75 ? 2 : (e.hp < 112 ? 1 : 0));
          if (stage > e.flag) {
            e.flag = (uint8_t)stage;
            for (int q = 0; q < 2; q++) { int sl = spawnEntAt(E_SLIME, e.x + (q ? 1.6f : -1.6f), e.y, e.z + 0.5f); if (sl >= 0) ents[sl].flag = 0; }
            setMsg("King Slime gọi đàn!");
          }
        }
        if (e.z < -3) e.alive = false;
        continue; }
      case E_DEMONEYE: case E_EATER: {
        float a = e.ph;
        e.ph += dt * (e.type == E_EATER ? 3.0f : 2.2f);
        if (e.type == E_DEMONEYE && dayB > 0.75f) { e.alive = false; continue; }
        float tx = px + cosf(a) * 3.0f, ty = py + sinf(a * 1.3f) * 3.0f, tz = pz + 1.5f + sinf(a * 0.8f) * 1.2f;
        float s2 = (e.type == E_EATER) ? 4.2f : 3.4f;
        float ex2 = tx - e.x, ey2 = ty - e.y, ez2 = tz - e.z;
        float d2 = sqrtf(ex2 * ex2 + ey2 * ey2 + ez2 * ez2) + 0.001f;
        if (dist > 30) s2 *= 0.3f;
        e.vz = ez2 / d2 * s2;
        entPhysics(e, ex2 / d2 * s2 * dt, ey2 / d2 * s2 * dt, dt, true, false);
        e.yawTarget = atan2f(dyp, dxp);
        if (dist < 0.9f && fabsf(pz + 0.9f - e.z) < 1.4f && e.t2 <= 0) { damagePlayer(e.type == E_EATER ? 5 : 4); e.t2 = 1.0f; }
        continue; }
      case E_BAT: {
        if (e.t1 <= 0) { e.t1 = 0.4f + random(0, 60) / 100.0f; e.yawTarget = random(0, 628) / 100.0f; e.vz = (random(0, 100) - 50) / 25.0f; }
        if (dist < 12) e.yawTarget = atan2f(dyp, dxp) + sinf(e.ph) * 0.8f;
        e.ph += dt * 9.0f;
        float spb = (dist < 12) ? 3.4f : 1.6f;
        entPhysics(e, cosf(e.yaw) * spb * dt, sinf(e.yaw) * spb * dt, dt, true, false);
        if (dist < 0.8f && fabsf(pz + 0.9f - e.z) < 1.3f && e.t2 <= 0) { damagePlayer(2); e.t2 = 1.0f; }
        continue; }
      case E_FISH: {
        if (fluidKindAtP(e.x, e.y, e.z + 0.1f) != 1) { e.alive = false; continue; }
        if (e.t1 <= 0) { e.t1 = 1.5f + random(0, 200) / 100.0f; e.yawTarget += (random(0, 100) - 50) / 40.0f; e.vz = (random(0, 100) - 50) / 60.0f; }
        float nx2 = e.x + cosf(e.yaw) * 1.1f * dt, ny2 = e.y + sinf(e.yaw) * 1.1f * dt, nz2 = e.z + e.vz * dt;
        if (fluidKindAtP(nx2, ny2, nz2 + 0.1f) == 1 && !solidAt((int)floorf(nx2), (int)floorf(ny2), (int)floorf(nz2 + 0.1f))) { e.x = nx2; e.y = ny2; e.z = nz2; }
        else { e.yawTarget += 2.4f; e.vz = -e.vz; e.t1 = 0.3f; }
        e.ph += dt * 8.0f;
        continue; }
      case E_EOC: {
        bool p2 = e.hp < 70;
        if (e.flag == 0) {
          e.vx += (p2 ? 1.0f : 0.7f) * dt;
          float tx = px + cosf(e.vx) * 7.0f, ty = py + sinf(e.vx) * 7.0f, tz = pz + 4.5f + sinf(e.vx * 2) * 1.5f;
          float k = fminf(1.0f, 2.5f * dt);
          e.x += (tx - e.x) * k; e.y += (ty - e.y) * k; e.z += (tz - e.z) * k;
          e.yawTarget = atan2f(dyp, dxp);
          if (e.t1 <= 0) { e.flag = 1; e.t1 = p2 ? 0.8f : 1.1f; }
        } else {
          float ex3 = px - e.x, ey3 = py - e.y, ez3 = (pz + 1) - e.z;
          float d3 = sqrtf(ex3 * ex3 + ey3 * ey3 + ez3 * ez3) + 0.001f;
          float s3 = (p2 ? 15.0f : 11.0f) * dt;
          e.x += ex3 / d3 * s3; e.y += ey3 / d3 * s3; e.z += ez3 / d3 * s3;
          e.yawTarget = atan2f(ey3, ex3);
          if (d3 < 1.7f || e.t1 <= 0) {
            if (d3 < 1.7f) damagePlayer(p2 ? 8 : 5);
            e.flag = 0; e.t1 = (p2 ? 2.2f : 3.5f) + random(0, 20) / 10.0f;
            e.vx = atan2f(e.y - py, e.x - px);
          }
        }
        if (p2 && e.t2 <= 0) { e.t2 = 5.0f; if (countType(E_DEMONEYE) < 3) spawnEntAt(E_DEMONEYE, e.x, e.y, e.z); }
        continue; }
      case E_SKELETRON: {
        bool p2 = e.hp < 85;
        e.vx += dt * (p2 ? 5.0f : 1.6f);
        float k = fminf(1.0f, 2.0f * dt), tx, ty, tz;
        if (!p2) { tx = px + cosf(e.vy) * 5.0f; ty = py + sinf(e.vy) * 5.0f; tz = pz + 3.0f; e.vy += 0.5f * dt; }
        else { tx = px; ty = py; tz = pz + 1.0f; k = fminf(1.0f, 1.2f * dt); }
        e.x += (tx - e.x) * k; e.y += (ty - e.y) * k; e.z += (tz - e.z) * k;
        e.yawTarget = atan2f(dyp, dxp);
        if (!p2 && e.t1 <= 0 && dist < 40) { fireProj(1, e.x, e.y, e.z + 0.5f, px, py, pz + 1.0f, 10, 5); e.t1 = 2.2f; }
        for (int s4 = -1; s4 <= 1; s4 += 2) {
          float a4 = e.vx + (s4 > 0 ? 3.14159f : 0.0f);
          float hx = e.x + cosf(a4) * 2.4f, hy = e.y + sinf(a4) * 2.4f, hz = e.z + 0.2f + sinf(a4 * 2) * 0.3f;
          if (fabsf(hx - px) < 0.9f && fabsf(hy - py) < 0.9f && hz > pz - 0.5f && hz < pz + PH + 0.3f && e.t2 <= 0) { damagePlayer(p2 ? 8 : 6); e.t2 = 0.8f; }
        }
        if (p2 && dist < 1.3f && fabsf(pz + 0.9f - e.z) < 1.4f && e.t2 <= 0) { damagePlayer(9); e.t2 = 0.8f; }
        continue; }
      case E_BLAZE: {
        fl = true;
        e.vx += 0.0f;
        e.yaw += dt * 0.9f;
        e.yawTarget = e.yaw;
        float tx = px + cosf(e.yaw) * 6.0f, ty = py + sinf(e.yaw) * 6.0f, tz = pz + 3.0f + sinf(millis() / 700.0f);
        float mxx = tx - e.x, myy = ty - e.y;
        float dd = sqrtf(mxx * mxx + myy * myy) + 0.001f;
        sp = fminf(3.0f, dd);
        e.vz = fminf(2.5f, fmaxf(-2.5f, (tz - e.z) * 1.5f));
        float ang = atan2f(myy, mxx);
        float mx = cosf(ang) * sp * dt, my = sinf(ang) * sp * dt;
        entPhysics(e, mx, my, dt, true, false);
        if (dist < 24) {
          if (e.flag > 0 && e.t2 <= 0) { fireProj(1, e.x, e.y, e.z + 1.0f, px, py, pz + 1.0f, 9, 4); e.flag--; e.t2 = 0.35f; }
          else if (e.flag == 0 && e.t1 <= 0) { e.flag = 3; e.t1 = 3.5f; }
        }
        e.yaw = fmodf(e.yaw, 6.2831853f);
        e.yawTarget = e.yaw;
        continue; }
      case E_DRAGON: {
        float ex = px - e.x, ey = py - e.y, ez = (pz + 1) - e.z;
        float d = sqrtf(ex * ex + ey * ey + ez * ez) + 0.001f;
        if (e.flag == 0) {
          e.vx += 0.5f * dt;
          e.vy += (17.0f - e.vy) * dt * 1.5f;
          float tx = 0.5f + cosf(e.vx) * e.vy, ty = 0.5f + sinf(e.vx) * e.vy, tz = 19.0f + sinf(e.vx * 2) * 2.0f;
          float k = fminf(1.0f, 3.0f * dt);
          e.x += (tx - e.x) * k; e.y += (ty - e.y) * k; e.z += (tz - e.z) * k;
          e.yawTarget = e.vx + 1.5708f;
          if (e.t2 <= 0 && d < 45) { fireProj(1, e.x, e.y, e.z, px, py, pz + 1.0f, 10, 5); e.t2 = 4.0f + random(0, 30) / 10.0f; }
          if (e.t1 <= 0) { e.flag = 1; e.t1 = 3.0f; }
        } else {
          float s = 13.0f * dt;
          e.x += ex / d * s; e.y += ey / d * s; e.z += ez / d * s;
          e.yawTarget = atan2f(ey, ex);
          if (d < 2.4f || e.t1 <= 0) {
            if (d < 2.4f) damagePlayer(8);
            e.flag = 0; e.t1 = 6.0f + random(0, 40) / 10.0f;
            e.vx = atan2f(e.y - 0.5f, e.x - 0.5f);
            e.vy = sqrtf((e.x - 0.5f) * (e.x - 0.5f) + (e.y - 0.5f) * (e.y - 0.5f));
          }
        }
        continue; }
    }

    float mx = cosf(e.yaw) * sp * dt + e.vx * dt;
    float my = sinf(e.yaw) * sp * dt + e.vy * dt;
    e.vx *= fmaxf(0, 1 - 6 * dt); e.vy *= fmaxf(0, 1 - 6 * dt);
    entPhysics(e, mx, my, dt, fl, true);
    if (!e.alive) continue;
    if (e.z < -3) e.alive = false;

    // animation: bien do va pha buoc chan theo toc do thuc te
    float mvx = e.x - oxx, mvy = e.y - oyy;
    float spd = sqrtf(mvx * mvx + mvy * mvy) / fmaxf(dt, 0.001f);
    e.amp += (fminf(1.0f, spd / 1.6f) - e.amp) * fminf(1.0f, 8.0f * dt);
    e.ph += spd * dt * (e.type == E_ENDER ? 2.2f : 3.8f);
    if (e.ph > 6283.0f) e.ph = fmodf(e.ph, 6.2831853f);
  }
}

void trySpawns(float dt) {
  if (trainMode) return;
  spawnT -= dt;
  if (spawnT > 0) return;
  spawnT = extremeWeather == EXT_BLOOD_MOON ? 1.15f : 2.0f;
  spawnSpecial();
  float ang = random(0, 628) / 100.0f, rr = 9 + random(0, 12);
  int x = (int)floorf(px + cosf(ang) * rr), y = (int)floorf(py + sinf(ang) * rr);
  int zc = (int)floorf(pz), zf;
  if (!floorAt(x, y, imax(1, zc - 8), imin(CZ - 4, zc + 6), zf)) return;
  float fx = x + 0.5f, fy = y + 0.5f;
  int r = random(100);
  if (curDim == 0) {
    bool night = (dayB < 0.45f);
    bool underground = (zf < colHeight(x, y) - 2);
    int bm = biomeAt(x, y);
    int hostile = countType(E_ZOMBIE) + countType(E_SKEL) + countType(E_SPIDER) +
                  countType(E_CREEPER) + countType(E_STRAY) + countType(E_WITCH);
    if (!underground && !night) {
      if (countType(E_PIG) < 4 && getB(x, y, zf - 1) == B_GRASS && r < 60)
        spawnEntAt(E_PIG, fx, fy, (float)zf);
    } else if (hostile < (extremeWeather == EXT_BLOOD_MOON ? 12 : 8)) {
      if (!underground && night && extremeWeather == EXT_BLOOD_MOON && r < 70) {
        if (countType(E_ZOMBIE) < 6) spawnEntAt(E_ZOMBIE, fx, fy, (float)zf);
        else if (countType(E_SKEL) < 6) spawnEntAt(E_SKEL, fx, fy, (float)zf);
      }
      else if (!underground && night && biomeFamily(bm) == BF_SWAMP && countType(E_WITCH) < 2 && r < 28) spawnEntAt(E_WITCH, fx, fy, (float)zf);
      else if (biomeIsSnow(bm) && countType(E_STRAY) < 3 && r < 36) spawnEntAt(E_STRAY, fx, fy, (float)zf);
      else if (countType(E_CREEPER) < 3 && r >= 36 && r < 52) spawnEntAt(E_CREEPER, fx, fy, (float)zf);
      else if (countType(E_SPIDER) < 4 && r >= 52 && r < 72) spawnEntAt(E_SPIDER, fx, fy, (float)zf);
      else if (r < 87) spawnEntAt((r & 1) ? E_ZOMBIE : E_SKEL, fx, fy, (float)zf);
      else if (night && countType(E_ENDER) < 1) spawnEntAt(E_ENDER, fx, fy, (float)zf);
    }
  } else if (curDim == 1) {
    if (r < 55 && countType(E_PIGMAN) < 3) spawnEntAt(E_PIGMAN, fx, fy, (float)zf);
    else if (r < 80 && countType(E_BLAZE) < 2) spawnEntAt(E_BLAZE, fx, fy, (float)zf + 2.0f);
  } else {
    if (countType(E_ENDER) < 5 && r < 70) spawnEntAt(E_ENDER, fx, fy, (float)zf);
  }
}

// ---------- chuyen chieu ----------
void enterEnd() {
  if (!dragonDead) {
    spawnEntAt(E_DRAGON, 0.5f, 0.5f, 19.0f);
    for (int i = 0; i < 3; i++) trySpawns(99);
  }
}

void travel(int nd) {
  if (nd == 1 && curDim == 0) switchDim(1, px / 8.0f, py / 8.0f, 0);
  else if (nd == 0 && curDim == 1) switchDim(0, px * 8.0f, py * 8.0f, 0);
  else if (nd == 2) { switchDim(2, -13.5f, 0.5f, 2); enterEnd(); }
}

// ---------- cap nhat nguoi choi ----------
void updatePlayer(float dt) {
  swingT = fmaxf(0, swingT - dt);
  invul = fmaxf(0, invul - dt);
  hurtFlash = fmaxf(0, hurtFlash - dt);
  portalCool = fmaxf(0, portalCool - dt);
  uint32_t now = millis();

  if (deadUntil) { if (now > deadUntil) respawnPlayer(); return; }

  if (held['4']) yaw += 1.8f * dt;
  if (held['6']) yaw -= 1.8f * dt;
  if (held['*']) pitch += 1.2f * dt;
  if (held['#']) pitch -= 1.2f * dt;
  yaw -= joyX * JOY_SPEED * dt;
  pitch -= joyY * JOY_SPEED * 0.7f * dt;
  if (pitch > 1.2f) pitch = 1.2f;
  if (pitch < -1.2f) pitch = -1.2f;

  // trang thai chat long tai co the
  int fkb = fluidKindAtP(px, py, pz + 0.35f);
  bool wat = (fkb == 1), lav = (fkb == 2);
  float ox0 = px, oy0 = py;

  float fx = cosf(yaw), fy = sinf(yaw), rx = sinf(yaw), ry = -cosf(yaw);
  float mx = 0, my = 0;
  float fwd = (held['2'] ? 1.0f : 0.0f) - (held['8'] ? 1.0f : 0.0f);
  if (held['2']) { mx += fx; my += fy; }
  if (held['8']) { mx -= fx; my -= fy; }
  if (held['3']) { mx += rx; my += ry; }
  if (held['1']) { mx -= rx; my -= ry; }
  bool keyMove = (mx != 0 || my != 0);
  mx += fx * joyF + rx * joyS; my += fy * joyF + ry * joyS;
  fwd += joyF;
  if (fwd > 1) fwd = 1;
  if (fwd < -1) fwd = -1;
  float len = sqrtf(mx * mx + my * my);
  if (len > 0) {
    float base = fly ? 6.0f : 3.8f * (1.0f + 0.06f * skl[3]);
    if (!fly) { if (wat) base *= 0.55f; else if (lav) base *= 0.35f; }
    float mag = keyMove ? 1.0f : fminf(1.0f, len);
    float spd = base * dt / len * mag;
    float nx = px + mx * spd;
    if (!collides(nx, py, pz)) px = nx;
    float ny = py + my * spd;
    if (!collides(px, ny, pz)) py = ny;
  }

  bool headCellWater = (fluidKindAtP(px, py, pz + 1.2f) == 1);
  if (fly) vz = (jumpHeld ? 5.0f : 0.0f) + fwd * sinf(pitch) * 6.0f;
  else if (wat || lav) {
    float target;
    if (wat) target = jumpHeld ? (headCellWater ? 3.4f : 0.8f) : -1.6f;
    else target = jumpHeld ? 1.8f : -0.8f;
    vz += (target - vz) * fminf(1.0f, 6.0f * dt);
    if (wat && jumpHeld && !headCellWater &&
        solidAt((int)floorf(px + cosf(yaw) * 0.55f), (int)floorf(py + sinf(yaw) * 0.55f), (int)floorf(pz + 0.2f))) vz = 6.2f;   // leo len bo
  } else { vz -= 22.0f * dt; if (vz < -20.0f) vz = -20.0f; }

  if (vz != 0) {
    float nz = pz + vz * dt;
    if (collides(px, py, nz)) {
      if (vz < 0) {
        float landZ = floorf(nz) + 1.0f;
        float fd = peakZ - landZ;
        if (!fly && !creative && !wat && !lav && fd > 3.3f) damagePlayer((int)(fd - 3.0f));
        pz = landZ; onGround = !fly; peakZ = pz;
      }
      vz = 0;
    }
    else { pz = nz; onGround = false; }
  }
  if (!fly && vz == 0) onGround = collides(px, py, pz - 0.02f);
  if (onGround || wat || lav || fly) peakZ = pz; else if (pz > peakZ) peakZ = pz;
  if (pz < -8) { respawnPlayer(); return; }

  // animation nguoi choi
  {
    float mvx = px - ox0, mvy = py - oy0;
    float sp = sqrtf(mvx * mvx + mvy * mvy) / fmaxf(dt, 0.001f);
    float tgtA = fminf(1.0f, sp / 3.2f);
    if (!onGround && !wat && !lav) tgtA = 0;
    if (wat || lav) tgtA *= 0.55f;
    if (fly) tgtA *= 0.2f;
    pAmp += (tgtA - pAmp) * fminf(1.0f, 8.0f * dt);
    pIdleT += dt;
    pPh += sp * dt * 4.2f * ((wat || lav) ? 0.65f : 1.0f);
    if (pPh > 6283.0f) pPh = fmodf(pPh, 6.2831853f);
    if (onGround && !pWasGrounded) pLandT = 0.24f;
    pLandT = fmaxf(0.0f, pLandT - dt);
    pWasGrounded = onGround;
    pSwimming = wat || lav;
  }

  // dung nham
  int ft = fluidTouch();
  if (ft & 2) { lavaT -= dt; if (lavaT <= 0) { damagePlayer(4); lavaT = 0.5f; } } else lavaT = 0;
  // ngat tho
  bool headW = (fluidKindAtP(px, py, pz + EYE) == 1);
  if (headW && !creative) {
    air -= dt / 1.5f;
    if (air <= 0) { air = 0; airDmg -= dt; if (airDmg <= 0) { damagePlayer(2); airDmg = 1.0f; } }
  } else { air = fminf(10.0f, air + dt * 6.0f); airDmg = 0; }
  // hoi mau tu nhien
  regenT += dt;
  if (regenT > 4.0f) { regenT = 0; if (hp < 20 && hp > 0) { hp++; hudDirty = true; } }

  // cong
  if (touches(B_PORTAL)) {
    portalT += dt;
    if (portalT > 1.0f && portalCool <= 0) { travel(curDim == 0 ? 1 : 0); return; }
  } else portalT = 0;
  if (touches(B_EPORTAL) && portalCool <= 0) {
    if (curDim == 0) { travel(2); return; }
    if (curDim == 2) { gstate = M_WIN; winT = 0; memset(held, 0, sizeof held); return; }
  }

  // dao / danh / dung
  if (held['0']) {
    float reach = (bestTier(I_SWORD) > 0 || selItem == I_FIRESW || selItem == I_ENDSW) ? 3.4f : 2.7f;
    int e = pickEntity(reach);
    if (e >= 0) {
      mining = false; mineProg = 0;
      if (now - lastAtk > 400) { lastAtk = now; attackEnt(e); }
    } else {
      castRay(false);
      if (tgt.hit) {
        uint8_t b = getB(tgt.hx, tgt.hy, tgt.hz);
        if (!mining || mnX != tgt.hx || mnY != tgt.hy || mnZ != tgt.hz) { mining = true; mnX = tgt.hx; mnY = tgt.hy; mnZ = tgt.hz; mineProg = 0; }
        float bt = breakTime(b);
        if (bt > 0) {
          mineProg += dt / bt;
          if ((now / 300) % 2 == 0 && swingT <= 0) swingT = 0.25f;
          if (mineProg >= 1.0f) finishBreak(mnX, mnY, mnZ);
        }
      } else { mining = false; mineProg = 0; }
    }
  } else { mining = false; mineProg = 0; }
  if (isGun(selItem)) { if (held['5']) fireGun(); }
  else if (held['5'] && now - lastUse > 250) { lastUse = now; useItem(); }
}

// ---------- luu / nap ----------
void saveGame() {
  if (!savingOn) return;
  flushAll();
  uint8_t savedMag[4];
  uint8_t savedCnt[NITEM];
  memcpy(savedMag, gunMag, sizeof savedMag);
  memcpy(savedCnt, cnt, sizeof savedCnt);
  stashGunMags();
  SaveMeta m;
  memset(&m, 0, sizeof m);
  m.magic = SAVE_MAGIC;
  strncpy(m.name, worldName, 15);
  m.seed = gSeed; m.mode = creative ? 1 : 0; m.dim = (uint8_t)curDim; m.dragonDead = dragonDead ? 1 : 0;
  m.playSec = playSec; m.px = px; m.py = py; m.pz = pz; m.yaw = yaw; m.pitch = pitch; m.worldTime = worldTime;
  m.hp = (int16_t)hp; m.kills = (int16_t)kills;
  memcpy(m.cnt, cnt, sizeof cnt);
  memcpy(m.skl, skl, 8); m.xp = (uint16_t)pXp; m.lvl = (uint16_t)pLvl; m.pts = (uint16_t)pPts;
  writeMeta(curSlot, m);
  memcpy(gunMag, savedMag, sizeof savedMag);
  memcpy(cnt, savedCnt, sizeof cnt);
  lastSave = millis();
}

void createWorld(int slot, const char* name, uint32_t seed, bool crea) {
  deleteSlot(slot);
  SaveMeta m;
  memset(&m, 0, sizeof m);
  m.magic = SAVE_MAGIC;
  strncpy(m.name, name, 15);
  m.seed = seed; m.mode = crea ? 1 : 0; m.dim = 0; m.pz = -100; m.hp = 20; m.worldTime = 30; m.lvl = 1;
  if (crea) {
    for (int i = 1; i < NBLOCK; i++) if (isPlaceable(i)) m.cnt[i] = 64;
    for (int i = I_PICK; i < I_PICK + 8; i++) m.cnt[i] = 1;
    m.cnt[I_EYE] = 4; m.cnt[I_FLINT] = 1; m.cnt[I_COOKED] = 20; m.cnt[I_STICK] = 20; m.cnt[I_COAL] = 20;
    m.cnt[I_IRON] = 20; m.cnt[I_DIAM] = 20; m.cnt[I_PEARL] = 10;
    m.cnt[I_BUCKET] = 1; m.cnt[I_WBUCKET] = 1; m.cnt[I_LBUCKET] = 1;
    m.pts = 20; m.cnt[I_FIRESW] = 1; m.cnt[I_ENDSW] = 1; m.cnt[I_PISTOL] = 1; m.cnt[I_RIFLE] = 1; m.cnt[I_SHOTGUN] = 1; m.cnt[I_RAYGUN] = 1; m.cnt[I_AMMO] = 99; m.cnt[I_CELL] = 99;
    m.cnt[I_GOLD] = 40; m.cnt[I_CROWN] = 3; m.cnt[I_SUSEYE] = 3; m.cnt[I_SKULL] = 3;
  }
  writeMeta(slot, m);
}

bool loadGame(int slot) {
  SaveMeta m;
  if (!readMeta(slot, m)) return false;
  tft.fillScreen(K_BLACK);
  vDraw(&tft, 70, 90, "Đang tải thế giới...", K_WHITE);
  curSlot = slot; gSeed = m.seed; creative = (m.mode == 1); curDim = m.dim; dragonDead = (m.dragonDead != 0);
  weather = 0; wxLevel = 0; weatherT = 45; extremeWeather = EXT_NONE; extremeT = 0;
  extremeNextT = 110; extremeDamageT = 0;
  playSec = m.playSec; worldTime = m.worldTime; kills = m.kills; hp = (m.hp <= 0) ? 20 : m.hp;
  memcpy(cnt, m.cnt, sizeof cnt);
  memset(gunMag, 0, sizeof gunMag); gunReloadT = 0; gunReloadId = -1; scopeOn = false;
  loadGunMags();
  memcpy(skl, m.skl, 8); pXp = m.xp; pLvl = m.lvl ? m.lvl : 1; pPts = m.pts;
  strncpy(worldName, m.name, 15); worldName[15] = 0;
  computeStronghold();
  int lx = 0, ly = 0;
  findLand(lx, ly);
  spawnX = lx + 0.5f; spawnY = ly + 0.5f;
  openWorldFile(slot);
  savingOn = true;
  resetCache();
  for (int i = 0; i < MAXE; i++) ents[i].alive = false;
  for (int i = 0; i < MAXP; i++) projs[i].alive = false;
  bool fresh = (m.pz < -50);
  float sx = fresh ? spawnX : m.px, sy = fresh ? spawnY : m.py;
  loadAroundBlocking(((int)floorf(sx)) >> 3, ((int)floorf(sy)) >> 3, true);
  if (fresh) { float z = 14; surfaceSpawn(lx, ly, z); px = spawnX; py = spawnY; pz = z; yaw = 0; pitch = -0.25f; }
  else { px = m.px; py = m.py; pz = m.pz; yaw = m.yaw; pitch = m.pitch; }
  vz = 0; fly = false; deadUntil = 0; invul = 1; portalCool = 2; mining = false; mineProg = 0; camMode = 0;
  air = 10; airDmg = 0; peakZ = pz; pPh = 0; pAmp = 0; pLandT = 0; pIdleT = 0;
  pWasGrounded = false; pSwimming = false; fluidAcc = 0;
  selItem = 0;
  fixSel();
  if (selItem == 0) cycleItem(1);
  helpUntil = 0;
  hudDirty = true;
  lastSave = millis();
  if (curDim == 2) enterEnd();
  else for (int i = 0; i < 3; i++) spawnEntAt(E_PIG, px + random(-6, 7), py + random(-6, 7), pz + 1);
  if (fresh) saveGame();
  menuOpen = false;
  gstate = M_PLAY;
  return true;
}

void gameUpdate(float dt) {
  worldTime += dt;
  playAcc += dt;
  if (playAcc >= 1.0f) { int s = (int)playAcc; playSec += s; playAcc -= s; }
  updatePlayer(dt);
  if (gstate != M_PLAY) return;
  fluidUpdate(dt);
  rsUpdate(dt);
  if (!trainMode) weatherUpdate(dt);
  if (trainMode) trainUpdate(dt);
  gunUpdate(dt);
  if (!deadUntil) { updateEntities(dt); updateProjs(dt); trySpawns(dt); }
  ensureAround(((int)floorf(px)) >> 3, ((int)floorf(py)) >> 3, 2);
  if (millis() - lastSave > 90000UL) saveGame();
}

// ======================================================================
//                    GIAO DIEN KIEU MINECRAFT (WIDGET)
// ======================================================================
void fatalMsg(const char* s) {
  tft.fillScreen(K_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(K_RED);
  tft.setCursor(8, 90);
  tft.print(s);
  while (true) delay(1000);
}

void loadingBar(int pct) {
  tft.drawRect(40, 140, 240, 14, K_WHITE);
  tft.fillRect(42, 142, 236 * pct / 100, 10, C565(90, 200, 70));
}


// bang xam Minecraft (vien den, sang tren-trai, toi duoi-phai)
void mcPanel(Adafruit_GFX* g, int x, int y, int w, int h) {
  g->fillRect(x, y, w, h, K_BLACK);
  g->fillRect(x + 1, y + 1, w - 2, h - 2, C565(198, 198, 198));
  g->drawFastHLine(x + 1, y + 1, w - 2, K_WHITE);
  g->drawFastVLine(x + 1, y + 1, h - 2, K_WHITE);
  g->drawFastHLine(x + 1, y + h - 2, w - 2, C565(85, 85, 85));
  g->drawFastVLine(x + w - 2, y + 1, h - 2, C565(85, 85, 85));
}

// o slot lom
void mcSlot(Adafruit_GFX* g, int x, int y, int s) {
  g->fillRect(x, y, s, s, C565(139, 139, 139));
  g->drawFastHLine(x, y, s, C565(55, 55, 55));
  g->drawFastVLine(x, y, s, C565(55, 55, 55));
  g->drawFastHLine(x, y + s - 1, s, K_WHITE);
  g->drawFastVLine(x + s - 1, y, s, K_WHITE);
}

// nut Minecraft
void mcBtn(Adafruit_GFX* g, int cx, int y, int w, int h, const char* s, bool sel, int ts) {
  int x = cx - w / 2;
  uint16_t face = sel ? C565(112, 128, 190) : C565(112, 112, 112);
  uint16_t lo = sel ? C565(190, 200, 240) : C565(170, 170, 170);
  uint16_t sh = sel ? C565(60, 70, 120) : C565(60, 60, 60);
  g->fillRect(x, y, w, h, K_BLACK);
  g->fillRect(x + 1, y + 1, w - 2, h - 2, face);
  g->drawFastHLine(x + 1, y + 1, w - 2, lo);
  g->drawFastVLine(x + 1, y + 1, h - 2, lo);
  g->drawFastHLine(x + 1, y + h - 2, w - 2, sh);
  g->drawFastVLine(x + w - 2, y + 1, h - 2, sh);
  if (sel) g->drawRect(x, y, w, h, K_WHITE);
  gText(g, cx - textW(s, ts) / 2, y + (h - 16) / 2, s, sel ? C565(255, 255, 160) : C565(235, 235, 235), ts);
}
void uBtn(int cx, int y, int w, const char* s, bool sel) { mcBtn(view, cx, y, w, 26, s, sel, 2); }

// ---------- tim pixel ----------
static const char* HEART_PIX[6] = {".XX.XX.", "XXXXXXX", "XXXXXXX", ".XXXXX.", "..XXX..", "...X..."};
void drawHeartPx(Adafruit_GFX* g, int x, int y, uint16_t cl, uint16_t cr, bool shine) {
  for (int r = 0; r < 6; r++)
    for (int c = 0; c < 7; c++)
      if (HEART_PIX[r][c] == 'X')
        for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) g->drawPixel(x + c + dx, y + r + dy, K_BLACK);
  for (int r = 0; r < 6; r++)
    for (int c = 0; c < 7; c++)
      if (HEART_PIX[r][c] == 'X') g->drawPixel(x + c, y + r, c < 4 ? cl : cr);
  if (shine) g->drawPixel(x + 1, y + 1, C565(255, 190, 190));
}

// ======================= ICON / VAT PHAM =======================
void drawBlockIcon(Adafruit_GFX* g, int id, int x, int y, int s) {
  int tTop = texId((uint8_t)id, 4), tL = texId((uint8_t)id, 3), tR = texId((uint8_t)id, 0);
  int tTop16 = tex16Id((uint8_t)id, 4), tL16 = tex16Id((uint8_t)id, 3), tR16 = tex16Id((uint8_t)id, 0);
  for (int j = 0; j < s; j++) {
    float yf = (j + 0.5f) / s;
    for (int i = 0; i < s; i++) {
      float xf = (i + 0.5f) / s;
      float dx = fabsf(xf - 0.5f);
      if (yf < 0.5f * dx) continue;
      int tid, tid16, tx, ty;
      float shade;
      if (yf < 0.5f - 0.5f * dx) {                  // mat tren
        float u = (4 * yf + 2 * xf - 1) * 0.5f, v = (4 * yf - 2 * xf + 1) * 0.5f;
        tx = (int)(u * 8); ty = (int)(v * 8);
        tid = tTop; tid16 = tTop16; shade = 1.0f;
      } else if (yf < 1.0f - 0.5f * dx) {           // mat ben
        float edge = 0.5f - 0.5f * dx;
        float v = (yf - edge) * 2.0f;
        ty = (int)(v * 8);
        if (xf < 0.5f) { tx = (int)(xf * 16); tid = tL; tid16 = tL16; shade = 0.78f; }
        else { tx = (int)((xf - 0.5f) * 16); tid = tR; tid16 = tR16; shade = 0.58f; }
      } else continue;
      if (tx < 0) tx = 0; if (tx > 7) tx = 7;
      if (ty < 0) ty = 0; if (ty > 7) ty = 7;
      if (tid16 >= 0) {
        int index = texture16ById(tid16).idx[(ty * 2 + 1) * 16 + tx * 2 + 1];
        const uint8_t* color = texture16ById(tid16).pal[index];
        g->drawPixel(x + i, y + j, c565(color[0] * shade, color[1] * shade, color[2] * shade));
        continue;
      }
      uint32_t q = TEXC[tid][ty * 8 + tx];
      g->drawPixel(x + i, y + j, c565(((q >> 16) & 255) * shade, ((q >> 8) & 255) * shade, (q & 255) * shade));
    }
  }
}

// ======================= SPRITE VAT PHAM 16x16 (RGB565, 0xF81F = trong suot) =======================
#define SPR_KEY 0xF81F
#define NSPR 37
static const uint16_t SPR[NSPR][256] = {
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10E6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x7285,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xABE7,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x8B06,0x7285,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x19AD,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x52AC,0x52AC,0x52AC,0x2125,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x52AC,0x52AC,0x52AC,0x52AC,0x2125,0x2125,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x52AC,0x52AC,0x52AC,0x2125,0x2125,0x2125,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x52AC,0x52AC,0x6B6F,0x2125,0x2125,0x2125,0x2125,0x2125,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x52AC,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x1083,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x1083,0x1083,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x6B6F,0x1083,0x1083,0x1083,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x2125,0x1083,0x1083,0x1083,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x2125,0x2125,0x2125,0x2125,0x2125,0x6B6F,0x1083,0x1083,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x2125,0x2125,0x2125,0x2125,0x2125,0x1083,0x1083,0x1083,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0x5ACC,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xC63A,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xCE7B,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0xF7BF,0x8C74,0x8C53,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0x8C74,0x8C53,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0x8C74,0x8C53,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0xCE7B,0x8C74,0x8C53,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF71,0x6AA4,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xF626,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xBC02,0xB3E2,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xBC02,0xB3E2,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xBC02,0xB3E2,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xFE66,0xBC02,0xB3E2,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0xBFFF,0xFFFF,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xBFFF,0xBFFF,0xFFFF,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0xBFFF,0x471C,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xB7BE,0xBFFF,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x1C74,0xF81F,0xF81F,0xF81F,0xF81F,0xB7BE,0xBFFF,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x1CB5,0x1C74,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xBFFF,0xBFFF,0x471C,0x471C,0x471C,0x471C,0x471C,0x471C,0x1CB5,0x1CB5,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0xBFFF,0x471C,0x471C,0x471C,0x471C,0x1CB5,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0xBFFF,0x471C,0x471C,0x1CB5,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0xBFFF,0x1CB5,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1CB5,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x6F57,0x6F57,0x6F57,0x1C6E,0x1C6E,0x1C6E,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x6F57,0x6F57,0x6F57,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x6F57,0x6F57,0x6F57,0xE7FE,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x6F57,0x6F57,0xCFFD,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x6F57,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x0A88,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x0A88,0x0A88,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x0A88,0x0A88,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1C6E,0x1C6E,0x1C6E,0x1C6E,0x0A88,0x0A88,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x4984,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0xC342,0xDBA1,0x4965,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xE3C1,0xBAC1,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xFE46,0xCAE1,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE3C1,0xFE46,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE3C1,0xE3C1,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xE3C1,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xFE46,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE3C1,0xFE46,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE3C1,0xE3C1,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xE3C1,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xFF4E,0xFE46,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xFE26,0xCAE1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF50,0xFF50,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF50,0xFF50,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFD43,0xFD43,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFD43,0xFD43,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFD43,0xFD43,0xFF50,0xFF50,0x1063,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFD43,0xFD43,0xFF50,0xFF50,0xFF50,0xEEAF,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0x1063,0x1063,0xFF50,0xFF50,0x1063,0xFF50,0xEEAF,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFD43,0xFD43,0xFF50,0xFF50,0xFD43,0xFD43,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFE88,0xFE88,0xFD43,0xFD43,0xFD43,0xFD43,0xFD43,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE88,0xFE88,0xFE88,0xFE88,0x1063,0xFD43,0xFD43,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x198C,0x198C,0x198C,0xF81F,0x198C,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x198C,0x198C,0x198C,0x198C,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5F14,0x5F14,0x5F14,0x24AD,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5F14,0x5F14,0x5F14,0x24AD,0x24AD,0x24AD,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x5F14,0x5F14,0xBFFA,0x11E5,0x11E5,0x11E5,0x11E5,0x24AD,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x5F14,0x5F14,0x11E5,0xF7FE,0xF81F,0xF81F,0x11E5,0x11E5,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x5F14,0x24AD,0x11E5,0xF81F,0xF81F,0xF81F,0xF81F,0x11E5,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x24AD,0x24AD,0x11E5,0xF81F,0xF81F,0xF81F,0xF81F,0x11E5,0x24AD,0x24AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x24AD,0x24AD,0x11E5,0x11E5,0xF81F,0xF81F,0x11E5,0x11E5,0x24AD,0x0AE8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x24AD,0x24AD,0x24AD,0x11E5,0x11E5,0x11E5,0x11E5,0x24AD,0x0AE8,0x0AE8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x24AD,0x24AD,0x24AD,0x24AD,0x24AD,0x24AD,0x0AE8,0x0AE8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x24AD,0x24AD,0x24AD,0x24AD,0x0AE8,0x0AE8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0xFD45,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xCE3A,0xD6BC,0xD6BC,0xD6BC,0xD6BC,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xFD45,0xF81F,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFD45,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x7C11,0x1063,0x1883,0x7264,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0x7C11,0x7C11,0x424A,0x424A,0x422A,0xF81F,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0xF81F,0xF81F,0x1063,0x7C11,0x7C11,0x424A,0x424A,0x424A,0x424A,0x2926,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0xF81F,0xF81F,0x1063,0x7C11,0x424A,0x424A,0x424A,0x424A,0x424A,0x2926,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0xF81F,0xF81F,0x1063,0x424A,0x424A,0x424A,0x424A,0x424A,0x422A,0x18C4,0xF81F,0xF81F,0xF81F,0xCE3A,0x94B5,0x1063,0x1063,0x1063,0x1063,0x1063,0x424A,0x424A,0x424A,0x424A,0x2146,0xF81F,0xF81F,0xF81F,0xF81F,0xCE3A,0xD6BC,0xD6BC,0xD6BC,0xD6BC,0xD6BC,0xD6BC,0xD6BC,0x1063,0x424A,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x8C53,0x94B5,0x94B5,0x94B5,0x94B5,0x94B5,0x94B5,0x94B5,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1907,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE7A,0xFE7A,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFE7A,0xFE7A,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFE7A,0xFE7A,0xF4B4,0xF4B4,0xFF1C,0xFF1C,0xFF1C,0xF4B4,0xF4B4,0xF4B4,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xEE19,0xFE7A,0xF4B4,0xFF1C,0xFF1C,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xEC93,0xF81F,0xF81F,0xF81F,0xF81F,0xEE19,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xBAED,0xF81F,0xF81F,0xF81F,0xF81F,0xE473,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xFF1C,0xFF1C,0xFF1C,0xC30E,0xBAED,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF4B4,0xF4B4,0xF4B4,0xFF1C,0xFF1C,0xFF1C,0xF4B4,0xF4B4,0xC30E,0xC30E,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xC30E,0xC30E,0xEF5B,0xE71B,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF4B4,0xF4B4,0xF4B4,0xF4B4,0xC30E,0xC30E,0x1063,0xEF5B,0xE71B,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0x1063,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD48A,0xD48A,0xAB26,0xAB26,0xAB26,0xAB26,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD48A,0xD48A,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xD48A,0xD48A,0xAB26,0xAB26,0xED6D,0xED6D,0xED6D,0xAB26,0xAB26,0xAB26,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xCC4A,0xD48A,0xAB26,0xED6D,0xED6D,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xA306,0xF81F,0xF81F,0xF81F,0xF81F,0xCC4A,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0x61C3,0xF81F,0xF81F,0xF81F,0xF81F,0xA2E6,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xED6D,0xED6D,0xED6D,0x69C3,0x61C3,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xAB26,0xAB26,0xAB26,0xED6D,0xED6D,0xED6D,0xAB26,0xAB26,0x69C3,0x69C3,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0xAB26,0x69C3,0x69C3,0xEF5B,0xE6FA,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xAB26,0xAB26,0xAB26,0xAB26,0x69C3,0x69C3,0x1063,0xEF5B,0xE6FA,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0x1063,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xB5B8,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xB5B8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x422A,0x422A,0x422A,0x422A,0x422A,0x422A,0x422A,0x422A,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xE73E,0xB5B8,0xB5B8,0x7390,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xB5B8,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xB5B8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x3BDE,0x961F,0x961F,0x3BDE,0x3BDE,0x3BDE,0x3BDE,0x3BDE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xE73E,0xB5B8,0xB5B8,0x7390,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x73B0,0x198C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xB5B8,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xB5B8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0xE73E,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFB82,0xFF0A,0xFB82,0xFB82,0xFF0A,0xFB82,0xFB82,0xFB82,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73E,0xB5B8,0xB5B8,0xB5B8,0xB5B8,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xE73E,0xB5B8,0xB5B8,0x7390,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x7390,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x20A3,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x198C,0xAD30,0x9B64,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xB1C2,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xC9E1,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFFF9,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF4F,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xFF4F,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x68E2,0x68E2,0x1063,0x1063,0xFFF9,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x68E2,0x68E2,0xFF4F,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x68E2,0xC9E1,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x59E5,0x3943,0x68E2,0x68E2,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x59E5,0x3943,0x1063,0x1063,0x68E2,0x68E2,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x59E5,0x3943,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x6AC6,0xE587,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x434D,0x8256,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xD47E,0x410E,0x2231,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xDCBF,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x97FE,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xDCBF,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xDCBF,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x18A6,0x18A6,0x1063,0x1063,0x97FE,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x18A6,0x18A6,0xDCBF,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x18A6,0x38AD,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x396A,0x28E7,0x18A6,0x18A6,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x396A,0x28E7,0x1063,0x1063,0x18A6,0x18A6,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x3949,0x28E7,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x32AB,0x7F3B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x19CE,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xADB8,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0x424B,0x424B,0x2926,0xF81F,0xF81F,0xF81F,0x10A5,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x424B,0x424B,0x2926,0xF81F,0xF81F,0xF81F,0x10A5,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0x424B,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0x424B,0x424B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0x1063,0x424B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7AC8,0x51C5,0x51C5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1084,0x1084,0x1084,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xADB8,0x424B,0x424B,0x424B,0x7F3F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x424B,0x424B,0x424B,0x424B,0x424B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x39C8,0xF81F,0xF81F,0x3145,0x7AC8,0x7AC8,0x7AC8,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x7BF1,0x7BF1,0x39C8,0xF81F,0xF81F,0x51C5,0x51C5,0x51C5,0x51C5,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x1063,0xF81F,0xF81F,0xF81F,0x51C5,0x51C5,0x51C5,0x51C5,0x51C5,0x1063,0x39E9,0x39E9,0x424B,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x51C5,0x51C5,0x51C5,0x51C5,0x51C5,0x1063,0x39E9,0x39E9,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x39E9,0x39E9,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x39E9,0x39E9,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xADB8,0xAD78,0x18C4,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x7BF1,0x73D1,0x18C4,0xF81F,0xF81F,0x3945,0x7AC8,0x7AC8,0x7AC8,0x7AC8,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x424B,0x18C4,0xF81F,0xF81F,0x28E4,0x51C5,0x51C5,0x51C5,0x51C5,0x1063,0x7AC8,0x7AC8,0x7AC8,0x7AC8,0x7AC8,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0x28E4,0x51C5,0x51C5,0x51C5,0x51C5,0x424B,0x51C5,0x51C5,0x51C5,0x51C5,0x51C5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x28E4,0x51C5,0x51C5,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x28E4,0x51C5,0x51C5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1084,0x1084,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x85BF,0x85BF,0x85BF,0x85BF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x85BF,0x85BF,0x85BF,0x85BF,0x85BF,0x85BF,0x85BF,0x85BF,0x85BF,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x19F2,0x19F2,0x18E8,0xF81F,0xF81F,0xF81F,0x1084,0xF81F,0x7FF9,0x7FF9,0x7FF9,0x7FF9,0x7FF9,0x7FF9,0xF81F,0xCFFF,0x19F2,0x2233,0x532D,0xF81F,0xF81F,0xF81F,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x19F2,0x19F2,0x18E8,0xF81F,0xF81F,0xF81F,0x1084,0x19F2,0x19F2,0x19F2,0x19F2,0x19F2,0x19F2,0x19F2,0x19F2,0x19F2,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x39E9,0x39E9,0x39E9,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x39E9,0x39E9,0x39E9,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x39E9,0x39E9,0x39E9,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x59C5,0xF81F,0xF81F,0xF81F,0x59C5,0xF81F,0xF81F,0xF81F,0x59C5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xDCEE,0xCBE9,0x8A85,0x1084,0xE50E,0xCBE9,0x8A85,0x1084,0xE50E,0xCBE9,0x8A85,0x10C6,0xF81F,0xF81F,0xF81F,0xF81F,0xC3C8,0xCBE9,0xCBE9,0x1063,0xCBE9,0xCBE9,0xCBE9,0x1063,0xCBE9,0xCBE9,0xCBE9,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xFF31,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x1063,0xFF51,0xE5E8,0xAC04,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x7AE3,0x82E3,0x82E3,0x1063,0x82E3,0x82E3,0x82E3,0x1063,0x82E3,0x82E3,0x82E3,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1063,0x1063,0xF81F,0x1063,0x1063,0x1063,0xF81F,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x528B,0x528B,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x1063,0xBE19,0xBE19,0x1063,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0x360A,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0xFFAD,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0xFFAD,0xFFAD,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0x360A,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFF27,0xFF27,0xFF27,0xFF27,0xFF27,0xFF27,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0x360A,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0xFFAD,0x360A,0xFFAD,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0xFFAD,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8792,0x360A,0x360A,0x360A,0x360A,0x1C06,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1B66,0x1B66,0x1B66,0x1B66,0x1B66,0x1B66,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFF7,0xBFF7,0xBFF7,0xBFF7,0x5EAD,0x1063,0x1063,0x1063,0x1063,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFF7,0xBFF7,0xBFF7,0xBFF7,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5E2C,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFF7,0xBFF7,0xEFFD,0xEFFD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5E2C,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFF7,0xBFF7,0xEFFD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2407,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFF7,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2468,0x2407,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2468,0x2468,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2468,0x2468,0x2468,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2468,0x2468,0x2468,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5EAD,0x5EAD,0x5EAD,0x5EAD,0x2468,0x2468,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5EAD,0x5EAD,0x5EAD,0x2468,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x19CE,0x4554,0x23F1,0x19CE,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x18C4,0x18C4,0x18C4,0x18C4,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194A,0x3A2B,0x3A2B,0x7454,0x7454,0x7454,0x7454,0x3A2B,0x3A2B,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x4ACE,0x84D6,0x84D6,0x84D6,0xA79F,0xA79F,0x84D6,0x84D6,0x84D6,0x4ACE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x4ACE,0x84D6,0xFFFF,0xFFFF,0xA79F,0xA79F,0xA79F,0xA79F,0x84D6,0x4ACE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x428D,0x84D6,0x84D6,0xFFFF,0xA79F,0xA79F,0xA79F,0xA79F,0xA79F,0x84D6,0x84D6,0x4ACE,0xF81F,0xF81F,0xF81F,0xF81F,0x428D,0x84D6,0xA79F,0xA79F,0xA79F,0xA79F,0x6EBE,0x6EBE,0xA79F,0xA79F,0x84D6,0x4ACE,0xF81F,0xF81F,0xF81F,0xF81F,0x428D,0x84D6,0xA79F,0xA79F,0xA79F,0x6EBE,0x6EBE,0x6EBE,0x6EBE,0xA79F,0x84D6,0x4ACE,0xF81F,0xF81F,0xF81F,0xF81F,0x428D,0x84D6,0x84D6,0xA79F,0xA79F,0x6EBE,0x6EBE,0x6EBE,0x6EBE,0x84D6,0x84D6,0x4ACE,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x4ACE,0x84D6,0xA79F,0xA79F,0xA79F,0x6EBE,0x6EBE,0xA79F,0x84D6,0x4ACE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x4ACE,0x84D6,0x84D6,0x84D6,0xA79F,0xA79F,0x84D6,0x84D6,0x84D6,0x4ACE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x4ACE,0x4ACE,0x84D6,0x84D6,0x84D6,0x84D6,0x4ACE,0x4ACE,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x4ACE,0x4ACE,0x4ACE,0x4ACE,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x3166,0xEF7C,0xE73B,0x3167,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xEF7C,0xDEFA,0xEF7C,0x52EE,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xEF7C,0xEF7C,0x6B2D,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xBDF5,0xEF7C,0xEF7C,0x6B2D,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xBDF5,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xBDF5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xEF7C,0xBDF5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x1063,0xF81F,0x1063,0xEF7C,0xBDF5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xDEFA,0xEF7C,0x1063,0xEF7C,0xBDF5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x5ACB,0xEF7C,0xEF7C,0xEF7C,0xBDF5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x5ACB,0xEF7C,0xEF7C,0xEF7C,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xDEFA,0xEF7C,0xEF7C,0xEF7C,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xEF7C,0xEF7C,0xEF7C,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x192A,0xC6BC,0xC6BC,0x1908,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194A,0xBDD7,0xBCA5,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0x1063,0xFF91,0xFE66,0x1063,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFFFF,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1063,0x1063,0xFFFF,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1063,0x1063,0xFF91,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0xFF91,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFE66,0xFE66,0xE968,0xFE66,0xFE66,0x43DE,0xFE66,0xFE66,0xE968,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xFE66,0xFE66,0xA0A4,0xFE66,0xFE66,0x2235,0xFE66,0xFE66,0xA0A4,0xFE66,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0xBC02,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194A,0x194A,0x194A,0x194A,0x194A,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xD67A,0xD67A,0xD67A,0xD67A,0xD67A,0xD67A,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xD67A,0xD67A,0xF77D,0xF77D,0xF77D,0x9958,0x9958,0xF77D,0xD67A,0xD67A,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xCE19,0xD67A,0xC966,0xF77D,0xF77D,0xFFFF,0x9958,0x9958,0x9958,0xC966,0xC966,0xCE39,0xF81F,0xF81F,0xF81F,0xF81F,0xCE19,0xC966,0xC966,0xF77D,0x9958,0xE65F,0xF81F,0xF81F,0x9958,0x9958,0xF77D,0xCE39,0xF81F,0xF81F,0xF81F,0xF81F,0xCE19,0xF77D,0xF77D,0xF77D,0x9958,0xF81F,0xF81F,0xF81F,0xF81F,0x9958,0xF77D,0xCE39,0xF81F,0xF81F,0xF81F,0xF81F,0xCE19,0xC966,0xC966,0xF77D,0x9958,0x9958,0xF81F,0xF81F,0x9958,0x9958,0xC966,0xCE39,0xF81F,0xF81F,0xF81F,0xF81F,0xCE19,0xD67A,0xF77D,0xC966,0xF77D,0x9958,0x9958,0x9958,0x9958,0xC966,0xD67A,0xCE39,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xD67A,0xD67A,0xF77D,0xF77D,0xF77D,0x9958,0x9958,0xF77D,0xD67A,0xD67A,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xD67A,0xD67A,0xD67A,0xD67A,0xD67A,0xD67A,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194A,0xA534,0xA534,0xA534,0xA534,0xA534,0xA534,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xAD53,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xAD53,0xAD53,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73B,0x1883,0xA0E5,0x1883,0xE73B,0xE73B,0x1883,0xA0E5,0x1883,0xAD53,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73B,0x1883,0x1883,0x1883,0xE73B,0xE73B,0x1883,0x1883,0x1883,0xAD53,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xE73B,0x1883,0x1883,0x1883,0xE73B,0xE73B,0x1883,0x1883,0x1883,0xAD53,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73B,0xE73B,0xE73B,0x3987,0x3987,0xE73B,0xE73B,0xAD53,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0xE73B,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xAD53,0x5AEB,0xAD53,0x5AEB,0xAD53,0xAD53,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xAD53,0x5AEB,0xAD53,0x5AEB,0xAD53,0xAD53,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x2904,0x2904,0x2904,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x196B,0x8B48,0xA3A8,0xA3A8,0xA3A8,0x8B48,0x8B48,0x8B48,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x6A24,0x6A24,0xBC8A,0x6A24,0x9346,0x9346,0xBC8A,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x6A24,0x6A24,0x9346,0xBC8A,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0x6A24,0x9346,0x9346,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x6A24,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x1063,0x6A24,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0x1063,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x9346,0x8B06,0xF81F,0xF81F,0xF81F,0xF81F,0x7265,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8B06,0xF81F,0xF81F,0xF81F,0x3943,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1908,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x2926,0x2926,0x2926,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194B,0x8C31,0x94B3,0x94B3,0x94B3,0x8C31,0x8C31,0x8C31,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5ACC,0x5ACC,0xBDD8,0x5ACC,0x8431,0x8431,0xBDD8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x5ACC,0x5ACC,0x8431,0xBDD8,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0x5ACC,0x8431,0x8431,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x5ACC,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x1063,0x5ACC,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0x1063,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x8431,0x7BF0,0xF81F,0xF81F,0xF81F,0xF81F,0x7265,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7BF0,0xF81F,0xF81F,0xF81F,0x3944,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1908,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x3167,0x3167,0x3167,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x194A,0xB597,0xDEDC,0xDEDC,0xDEDC,0xB597,0xB597,0xB597,0x194A,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x94B5,0x94B5,0xF7BF,0x94B5,0xD69B,0xD69B,0xF7BF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x94B5,0x94B5,0xD69B,0xF7BF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0x94B5,0xD69B,0xD69B,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x94B5,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x1063,0x94B5,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0x1063,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD69B,0xBDF9,0xF81F,0xF81F,0xF81F,0xF81F,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBDF9,0xF81F,0xF81F,0xF81F,0x3944,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xF81F,0xF81F,0xF81F,0xF81F,0x1908,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x63F0,0x879D,0x879D,0x879D,0x63F0,0x63F0,0x63F0,0x1A10,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1CB5,0x1CB5,0xBFFF,0x1CB5,0x471C,0x471C,0xBFFF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0x1063,0x1063,0x1CB5,0x1CB5,0x471C,0xBFFF,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0x1CB5,0x471C,0x471C,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x1CB5,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0x1063,0x1CB5,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0x1063,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0x1063,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x7285,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x471C,0x471C,0xF81F,0xF81F,0xF81F,0xF81F,0x6A44,0xABE7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x471C,0xF81F,0xF81F,0xF81F,0x3103,0xA3C7,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1083,0xBC49,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1A10,0x6A87,0xA3C8,0x3A0B,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x5A46,0x5A46,0x1063,0x1063,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x5A46,0xD50C,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x7A85,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xABE7,0x7285,0x1063,0x1063,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x9BA7,0x7285,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x4164,0x9366,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x18A4,0xAD56,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1A10,0x6B4E,0x9CD4,0x322E,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xCE7A,0x632D,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xCE7A,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xCE7A,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xCE7A,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0x5A46,0x5A46,0x1063,0x1063,0xCE7A,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x5A46,0xCE7A,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x632D,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x10A5,0xABE7,0x7285,0x1063,0x1063,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xA3A7,0x7285,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x4164,0x9366,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x18C4,0xE73D,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1A10,0x83F0,0xCE5A,0x428F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFFDF,0x94B5,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFFDF,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xFFDF,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xFFDF,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x5A46,0x5A46,0x1063,0x1063,0xFFDF,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x5A46,0xFFDF,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x94B5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xABE7,0x7285,0x1063,0x1063,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xA3A7,0x7285,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x4184,0x9366,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F},
  {0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x18C4,0x777D,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1A10,0x63F0,0x6E5A,0x22AF,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0x1CB5,0x1084,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xBFFF,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0x1063,0xBFFF,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0x5A46,0x5A46,0x1063,0x1063,0xBFFF,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x5A46,0xBFFF,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0x5A46,0x1CB5,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xABE7,0x7285,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1084,0xABE7,0x7285,0x1063,0x1063,0x5A46,0x5A46,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xA3C7,0x7285,0x1063,0xF81F,0xF81F,0x1063,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x4184,0x9366,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0x1063,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F,0xF81F}
};
// thu tu sprite trong bang
static const uint16_t SPR_ID[NSPR] = {
  I_STICK, I_COAL, I_IRON, I_GOLD, I_DIAM, I_PEARL, I_ROD, I_POWDER,
  I_EYE, I_FLINT, I_PORK, I_COOKED, I_BUCKET, I_WBUCKET, I_LBUCKET, I_FIRESW,
  I_ENDSW, I_PISTOL, I_RIFLE, I_SHOTGUN, I_RAYGUN, I_AMMO, I_CELL, I_GEL,
  I_LENS, I_BONE, I_CROWN, I_SUSEYE, I_SKULL, I_PICK, I_PICK + 1, I_PICK + 2,
  I_PICK + 3, I_SWORD, I_SWORD + 1, I_SWORD + 2, I_SWORD + 3
};
bool drawSprite(Adafruit_GFX* g, int id, int x, int y, int s) {
  int k = -1;
  for (int i = 0; i < NSPR; i++) if (SPR_ID[i] == id) { k = i; break; }
  if (k < 0) return false;
  const uint16_t* p = SPR[k];
  for (int dy = 0; dy < s; dy++) {
    int sy = dy * 16 / s;
    for (int dx = 0; dx < s; dx++) {
      uint16_t c = p[sy * 16 + dx * 16 / s];
      if (c != SPR_KEY) g->drawPixel(x + dx, y + dy, c);
    }
  }
  return true;
}

void drawIcon(Adafruit_GFX* g, int id, int x, int y, int s) {
  if (id >= NBLOCK && drawSprite(g, id, x, y, s)) return;
  if (id >= B_RWIRE && id < NBLOCK && drawRsIcon(g, id, x, y, s)) return;
  if (id >= 1 && id < NBLOCK) { drawBlockIcon(g, id, x, y, s); return; }
  switch (id) {
    case I_STICK:
      for (int k = -1; k <= 1; k++) g->drawLine(x + s - 3 + k, y + 2, x + 3 + k, y + s - 3, C565(150, 110, 60));
      break;
    case I_COAL: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(25, 25, 30)); break;
    case I_IRON: g->fillRect(x + 2, y + s / 3, s - 4, s / 3, C565(215, 215, 225)); break;
    case I_GOLD: g->fillRect(x + 2, y + s / 3, s - 4, s / 3, C565(255, 210, 50)); break;
    case I_DIAM: g->fillTriangle(x + s / 2, y + 1, x + 1, y + s / 2, x + s - 2, y + s / 2, K_CYAN); g->fillTriangle(x + 1, y + s / 2, x + s - 2, y + s / 2, x + s / 2, y + s - 1, C565(40, 190, 200)); break;
    case I_PEARL: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(30, 150, 120)); break;
    case I_ROD: for (int k = -1; k <= 1; k++) g->drawLine(x + s - 3 + k, y + 2, x + 3 + k, y + s - 3, C565(255, 170, 30)); break;
    case I_POWDER: g->fillCircle(x + s / 3, y + s / 2, 2, C565(255, 210, 60)); g->fillCircle(x + s * 2 / 3, y + s / 3, 2, C565(255, 210, 60)); g->fillCircle(x + s / 2, y + s * 2 / 3, 2, C565(255, 190, 40)); break;
    case I_EYE: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(30, 160, 100)); g->fillCircle(x + s / 2, y + s / 2, s / 6, K_BLACK); break;
    case I_FLINT: g->fillRect(x + 2, y + s / 2, s - 4, s / 3, C565(150, 150, 160)); g->fillRect(x + 2, y + 3, s / 3, s / 2, C565(110, 110, 120)); break;
    case I_PORK: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(240, 140, 150)); break;
    case I_COOKED: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(170, 100, 60)); break;
    case I_FIRESW: case I_ENDSW: {
      uint16_t c = (id == I_FIRESW) ? C565(255, 130, 30) : C565(170, 70, 240);
      for (int k = -1; k <= 1; k++) g->drawLine(x + s - 3 + k, y + 2, x + 6 + k, y + s - 7, c);
      g->drawLine(x + 3, y + s - 9, x + 9, y + s - 3, C565(110, 80, 50));
      g->drawPixel(x + s - 4, y + 3, K_WHITE);
    } break;
    case I_PISTOL: g->fillRect(x + 2, y + s / 3, s - 5, s / 4, C565(150, 150, 160)); g->fillRect(x + 3, y + s / 3, s / 4, s / 2, C565(70, 70, 80)); break;
    case I_RIFLE: g->fillRect(x + 1, y + s / 3, s - 2, s / 5, C565(120, 120, 130)); g->fillRect(x + 1, y + s / 3, s / 4, s / 3, C565(110, 80, 50)); g->fillRect(x + s / 2, y + s / 3 + 3, 3, s / 4, C565(60, 60, 70)); break;
    case I_SHOTGUN: g->fillRect(x + 1, y + s / 3, s - 2, 3, C565(130, 130, 140)); g->fillRect(x + 1, y + s / 3 + 3, s - 2, 3, C565(100, 100, 110)); g->fillRect(x + 1, y + s / 3 - 1, s / 3, s / 3 + 3, C565(120, 85, 50)); break;
    case I_RAYGUN: g->fillRect(x + 2, y + s / 3, s - 6, s / 3, C565(60, 190, 230)); g->fillRect(x + s - 5, y + s / 3 + 1, 3, s / 3 - 2, C565(255, 230, 80)); g->fillRect(x + 3, y + s / 3 + s / 3, s / 4, s / 4, C565(60, 60, 70)); break;
    case I_AMMO:
      for (int k = 0; k < 3; k++) { g->fillRect(x + 3 + k * 4, y + s / 3, 3, s / 2, C565(230, 190, 60)); g->fillRect(x + 3 + k * 4, y + s / 3 - 2, 3, 2, C565(190, 120, 60)); }
      break;
    case I_CELL: g->fillRect(x + 3, y + 3, s - 6, s - 5, C565(60, 190, 80)); g->fillRect(x + s / 2 - 2, y + 1, 4, 3, C565(200, 200, 210)); g->drawFastHLine(x + 5, y + s / 2, s - 10, K_WHITE); g->drawFastVLine(x + s / 2, y + s / 2 - 2, 5, K_WHITE); break;
    case I_GEL: g->fillCircle(x + s / 2, y + s / 2 + 1, s / 3, C565(110, 170, 255)); g->drawCircle(x + s / 2, y + s / 2 + 1, s / 3, C565(60, 100, 200)); g->drawPixel(x + s / 2 - 2, y + s / 2 - 2, K_WHITE); break;
    case I_LENS: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(235, 235, 235)); g->fillCircle(x + s / 2, y + s / 2, s / 6, C565(200, 30, 40)); break;
    case I_BONE: g->drawLine(x + 3, y + s - 4, x + s - 4, y + 3, C565(235, 235, 220)); g->drawLine(x + 4, y + s - 4, x + s - 3, y + 3, C565(235, 235, 220)); g->fillCircle(x + 3, y + s - 4, 2, C565(235, 235, 220)); g->fillCircle(x + s - 4, y + 3, 2, C565(235, 235, 220)); break;
    case I_CROWN: {
      uint16_t gd = C565(255, 215, 60);
      g->fillRect(x + 2, y + s / 2, s - 4, s / 3, gd);
      g->fillTriangle(x + 2, y + s / 2, x + s / 4 + 1, y + 2, x + s / 2 - 1, y + s / 2, gd);
      g->fillTriangle(x + s / 4 + 2, y + s / 2, x + s / 2, y + 1, x + s * 3 / 4 - 2, y + s / 2, gd);
      g->fillTriangle(x + s / 2 + 1, y + s / 2, x + s * 3 / 4 - 1, y + 2, x + s - 3, y + s / 2, gd);
      g->fillRect(x + s / 2 - 1, y + s / 2 + 1, 3, 3, C565(80, 140, 255));
    } break;
    case I_SUSEYE: g->fillCircle(x + s / 2, y + s / 2, s / 3, C565(235, 225, 225)); g->fillCircle(x + s / 2, y + s / 2, s / 5, C565(200, 30, 40)); g->drawLine(x + 2, y + s / 2, x + s / 3, y + s / 2, C565(190, 40, 50)); break;
    case I_SKULL: g->fillRect(x + 3, y + 2, s - 6, s / 2 + 2, C565(230, 230, 215)); g->fillRect(x + 5, y + s / 2 + 3, s - 10, s / 4, C565(230, 230, 215)); g->fillRect(x + 5, y + 5, 3, 3, K_BLACK); g->fillRect(x + s - 8, y + 5, 3, 3, K_BLACK); break;
    case I_BUCKET: case I_WBUCKET: case I_LBUCKET: {
      uint16_t ic = C565(205, 205, 215), dk = C565(110, 110, 125);
      uint16_t in = (id == I_WBUCKET) ? C565(60, 120, 240) : (id == I_LBUCKET ? C565(250, 120, 20) : C565(50, 50, 60));
      int w0 = s - 6;
      g->fillRect(x + 3, y + s / 4, w0, s - s / 4 - 2, ic);
      g->fillRect(x + 4, y + s / 4 + 1, w0 - 2, imax(2, s / 5), in);
      g->drawFastVLine(x + 3, y + s / 4, s - s / 4 - 2, K_WHITE);
      g->drawFastVLine(x + 2 + w0, y + s / 4, s - s / 4 - 2, dk);
      g->drawLine(x + 3, y + s / 4, x + s / 2, y + 1, dk);
      g->drawLine(x + s / 2, y + 1, x + 2 + w0, y + s / 4, dk);
    } break;
    default:
      if (id >= I_PICK && id < I_PICK + 4) {
        static const uint16_t tc[4] = {C565(190, 150, 90), C565(150, 150, 162), C565(215, 215, 225), C565(90, 220, 230)};
        uint16_t c = tc[id - I_PICK];
        g->drawLine(x + s / 2, y + 3, x + s / 2 - 1, y + s - 2, C565(120, 90, 50));
        g->fillRect(x + 2, y + 2, s - 4, 4, c);
        g->fillRect(x + 2, y + 4, 3, 4, c); g->fillRect(x + s - 5, y + 4, 3, 4, c);
      } else if (id >= I_SWORD && id < I_SWORD + 4) {
        static const uint16_t tc[4] = {C565(205, 165, 105), C565(175, 175, 190), C565(225, 225, 235), C565(90, 220, 230)};
        uint16_t c = tc[id - I_SWORD];
        for (int k = -1; k <= 1; k++) g->drawLine(x + s - 3 + k, y + 2, x + 6 + k, y + s - 7, c);
        g->drawLine(x + 3, y + s - 9, x + 9, y + s - 3, C565(110, 80, 50));
      }
  }
}

// o vat pham trong slot: icon + so luong (chi hien khi > 1)
void drawSlotItem(Adafruit_GFX* g, int id, int x, int y, int s) {
  drawIcon(g, id, x + 1, y + 1, s - 2);
  if (cnt[id] > 1) {
    char b[6];
    snprintf(b, sizeof b, "%d", cnt[id]);
    gText(g, x + s - 1 - (int)strlen(b) * 6, y + s - 9, b, K_WHITE, 1);
  }
}

// ======================= MENU =======================
void refreshSlots() {
  for (int s = 0; s < WORLD_SLOT_COUNT; s++) {
    SaveMeta m;
    memset(&slotInfo[s], 0, sizeof(SlotInfo));
    if (readMeta(s, m)) {
      slotInfo[s].used = true;
      strncpy(slotInfo[s].name, m.name, 15);
      slotInfo[s].mode = m.mode; slotInfo[s].dim = m.dim; slotInfo[s].playSec = m.playSec; slotInfo[s].seed = m.seed;
    }
  }
}

void beginPano() {
  savingOn = false;
  closeWorldFile();
  gSeed = 20240607; curDim = 0; creative = false; worldTime = 60;
  computeStronghold();
  resetCache();
  for (int i = 0; i < MAXE; i++) ents[i].alive = false;
  for (int i = 0; i < MAXP; i++) projs[i].alive = false;
  loadAroundBlocking(0, 0, false);
  menuStripDirty = true;
}

void mtPress(char key, String& buf, size_t maxLen) {
  int d = key - '0';
  static const char* MAP[10] = {"0 ", "1.,?!-", "2abc", "3def", "4ghi", "5jkl", "6mno", "7pqrs", "8tuv", "9wxyz"};
  const char* m = MAP[d];
  int n = (int)strlen(m);
  bool active = (mt.k >= 0 && millis() - mt.t < 900);
  if (active && mt.k == d && buf.length() > 0) { mt.i = (mt.i + 1) % n; buf.remove(buf.length() - 1); }
  else { if (buf.length() >= maxLen) return; mt.k = d; mt.i = 0; }
  char c = m[mt.i];
  if (mtUpper && c >= 'a' && c <= 'z') c = (char)(c - 32);
  buf += c;
  mt.t = millis();
}

// logo chu khoi: vien den + than xam + vet sang
void logoText(int cx, int y, const char* s) {
  int sz = 4;
  int x = cx - (int)strlen(s) * 3 * sz;
  view->setTextSize(sz);
  view->setTextColor(C565(25, 25, 25));
  for (int oy = -2; oy <= 4; oy += 2) for (int ox = -2; ox <= 4; ox += 2) { view->setCursor(x + ox, y + oy); view->print(s); }
  view->setTextColor(C565(140, 140, 145));
  view->setCursor(x, y); view->print(s);
  view->setTextColor(C565(190, 190, 195));
  view->setCursor(x - 1, y - 1); view->print(s);
  view->setTextColor(C565(135, 135, 140));
  view->setCursor(x + 1, y + 1); view->print(s);
  view->setTextColor(C565(150, 150, 155));
  view->setCursor(x, y); view->print(s);
}

void drawTitleUI() {
  logoText(160, 18, "BLOCKCRAFT");
  float bob = sinf(millis() / 250.0f) * 2.0f;
  uTextC(200, 56 + (int)bob, "Mới: huấn luyện & shader!", K_YELLOW, 1);
  uBtn(160, 96, 200, "Chơi game", menuSel == 0);
  uBtn(160, 132, 200, "Huấn luyện", menuSel == 1);
  uTextC(160, 190, "ESP32-S3 Voxel Engine", C565(200, 200, 200), 1);
  mcBtn(view, 291, 180, 50, 26, "CAL", false, 2);
}

void drawSlotsUI() {
  view->fillRect(0, 0, VW, 24, C565(10, 12, 20));
  uTextC(160, 5, "CHỌN THẾ GIỚI", K_WHITE, 2);
  for (int s = 0; s < WORLD_SLOT_COUNT; s++) {
    int y = 52 + s * 72;
    bool sel = (s == slotSel);
    view->fillRect(16, y, 288, 50, K_BLACK);
    view->drawRect(16, y, 288, 50, sel ? K_WHITE : C565(110, 110, 110));
    if (sel) view->drawRect(17, y + 1, 286, 48, K_WHITE);
    char b[48];
    if (slotInfo[s].used) {
      uText(26, y + 6, slotInfo[s].name, K_WHITE, 2);
      const char* dn = slotInfo[s].dim == 0 ? "Overworld" : (slotInfo[s].dim == 1 ? "Nether" : "The End");
      snprintf(b, sizeof b, "%s | %s | %u phút", slotInfo[s].mode ? "Sáng tạo" : "Sinh tồn", dn, (unsigned)(slotInfo[s].playSec / 60));
      uText(26, y + 30, b, C565(160, 160, 165), 1);
      mcBtn(view, 274, y + 26, 48, 20, (sel && delConfirm) ? "Chắc?" : "Xóa", sel && delConfirm, 2);
    } else {
      uText(26, y + 8, "(Trống)", K_GRAY, 2);
      uText(26, y + 30, "Chạm để tạo thế giới mới", K_GRAY, 1);
    }
  }
}

void drawCreateUI() {
  if (createEditing) { drawKeyboard(); return; }
  view->fillRect(0, 0, VW, 24, C565(10, 12, 20));
  uTextC(160, 5, "TẠO THẾ GIỚI MỚI", K_WHITE, 2);
  const char* lab[3] = {"Tên thế giới", "Seed (để trống = ngẫu nhiên)", "Chế độ"};
  for (int f = 0; f < 4; f++) {
    int y = 34 + f * 42;
    bool sel = (f == createField);
    char b[32];
    if (f <= 1) {
      uText(18, y - 2, lab[f], C565(170, 170, 175), 1);
      view->fillRect(16, y + 14, 288, 26, K_BLACK);
      view->drawRect(16, y + 14, 288, 26, sel ? K_WHITE : C565(110, 110, 110));
      if (f == 0) snprintf(b, sizeof b, "%s%s", createName.c_str(), (createEditing && sel) ? "_" : "");
      else snprintf(b, sizeof b, "%s%s", createSeed.length() ? createSeed.c_str() : "(ngẫu nhiên)", (createEditing && sel) ? "_" : "");
      uText(24, y + 19, b, K_WHITE, 2);
    } else if (f == 2) {
      snprintf(b, sizeof b, "Chế độ: %s", createMode ? "Sáng tạo" : "Sinh tồn");
      mcBtn(view, 160, y + 6, 288, 28, b, sel, 2);
    } else mcBtn(view, 160, y + 6, 288, 28, "TẠO THẾ GIỚI", sel, 2);
  }
}

void drawHelpUI() {
  view->fillRect(0, 0, VW, VH, C565(10, 12, 20));
  uTextC(160, 4, "HUONG DAN", K_WHITE, 2);
  int y = 28;
  uText(10, y, "Can ao goc trai: di chuyen moi huong", K_WHITE, 1); y += 12;
  uText(10, y, "Nut nho canh can ao: tu dong chay", K_WHITE, 1); y += 12;
  uText(10, y, "Vuot man hinh: xoay camera", K_WHITE, 1); y += 12;
  uText(10, y, "Cham: danh / dat / dung / ban", K_WHITE, 1); y += 12;
  uText(10, y, "Giu ngon: dao khoi / danh lien tuc", K_WHITE, 1); y += 12;
  uText(10, y, "Nut lon phai: nhay (sang tao: 2 lan = bay)", K_WHITE, 1); y += 12;
  uText(10, y, "3 nut nho: tam dung / kho do / camera", K_WHITE, 1); y += 18;
  uText(10, y, "MUC TIEU:", K_YELLOW, 1); y += 12;
  uText(10, y, "1 Chat go, che tao cuoc, dao da/quang", K_GRAY, 1); y += 11;
  uText(10, y, "2 Che xo (3 sat): hut nuoc/lava, do lai", K_GRAY, 1); y += 11;
  uText(10, y, "  Nuoc + lava nguon = obsidian -> cong", K_GRAY, 1); y += 11;
  uText(10, y, "3 Danh Blaze (can) + Enderman (ngoc)", K_GRAY, 1); y += 11;
  uText(10, y, "4 Che Mat End, tim phao dai duoi dat", K_GRAY, 1); y += 11;
  uText(10, y, "5 Dat Mat End len 4 khung -> vao The End", K_GRAY, 1); y += 11;
  uText(10, y, "6 Ha Rong Ender de thang game!", K_GRAY, 1);
}

void menuFrame(float dt, bool drawToDisplay) {
  panoYaw += 0.15f * dt;
  renderWorld(0.5f, 0.5f, colHeight(0, 0) + 7.0f, panoYaw, -0.22f, false, false);
  switch (gstate) {
    case M_TITLE: drawTitleUI(); break;
    case M_SLOTS: drawSlotsUI(); break;
    case M_CREATE: drawCreateUI(); break;
    case M_HELP: drawHelpUI(); break;
  }
  if (drawToDisplay) tft.drawRGBBitmap(0, 0, view->getBuffer(), VW, VH);
  static int lastStrip = -1;
  int sk = gstate * 2 + (createEditing ? 1 : 0);
  if (menuStripDirty || lastStrip != sk) {
    lastStrip = sk; menuStripDirty = false;
    if (drawToDisplay) {
      tft.fillRect(0, VH, 320, 240 - VH, K_BLACK);
      if (gstate == M_SLOTS || gstate == M_CREATE || gstate == M_HELP)
        mcBtn(&tft, 60, VH + 3, 104, 26, (gstate == M_CREATE && createEditing) ? "Xong" : "Quay lại", false, 2);
      else vDraw(&tft, 8, VH + 8, "Chạm để chọn", K_GRAY);
    }
  }
}

// ---------- phim cua menu (duoc goi tu cam ung) ----------
void doCreate() {
  uint32_t seed = createSeed.length() ? (uint32_t)strtoul(createSeed.c_str(), NULL, 10) : (uint32_t)esp_random();
  String nm = createName;
  nm.trim();
  if (nm.length() == 0) nm = "Thế giới";
  createWorld(slotSel, nm.c_str(), seed, createMode == 1);
  if (!loadGame(slotSel)) { gstate = M_SLOTS; refreshSlots(); }
}

void titleKey(char lg) {
  if (lg == '2') menuSel = 0;
  else if (lg == '8') menuSel = 1;
  else if (lg == '5') {
    if (menuSel == 0 && tutDone) { refreshSlots(); gstate = M_SLOTS; slotSel = 0; delConfirm = false; menuStripDirty = true; }
    else { startTraining(); return; }
  }
}

void slotsKey(char lg) {
  if (lg == '2') { if (slotSel > 0) slotSel--; delConfirm = false; }
  else if (lg == '8') { if (slotSel < WORLD_SLOT_COUNT - 1) slotSel++; delConfirm = false; }
  else if (lg == '5') {
    if (slotInfo[slotSel].used) { if (!loadGame(slotSel)) refreshSlots(); }
    else {
      gstate = M_CREATE; createField = 0; createEditing = false; createSeed = ""; createMode = 0;
      createName = "Thế giới " + String(slotSel + 1);
    }
  } else if (lg == 'D') {
    if (slotInfo[slotSel].used) {
      if (delConfirm) { deleteSlot(slotSel); refreshSlots(); delConfirm = false; }
      else delConfirm = true;
    }
  } else if (lg == 'B') { gstate = M_TITLE; menuStripDirty = true; }
}

void createKey(char lg, char ph) {
  if (createEditing) {
    char k = TEXT_USES_PRINTED_LABELS ? ph : lg;
    if (createField == 0) {
      if (k >= '0' && k <= '9') mtPress(k, createName, 12);
      else if (k == '*') { utf8Pop(createName); mt.k = -1; }
      else if (k == '#') mtUpper = !mtUpper;
    } else {
      if (k >= '0' && k <= '9') { if (createSeed.length() < 9) createSeed += k; }
      else if (k == '*') { if (createSeed.length()) createSeed.remove(createSeed.length() - 1); }
    }
    if (k == 'D' || k == 'B' || k == 'A') { createEditing = false; mt.k = -1; }
    return;
  }
  if (lg == '2') { if (createField > 0) createField--; }
  else if (lg == '8') { if (createField < 3) createField++; }
  else if (lg == '5') {
    if (createField <= 1) createEditing = true;
    else if (createField == 2) createMode = 1 - createMode;
    else doCreate();
  } else if (lg == 'B') gstate = M_SLOTS;
}

// ======================= HUD TRONG GAME =======================
void drawOverlay(int fps) {
  (void)fps;
  char b[48];
  view->fillRoundRect(2, 2, 116, creative ? 36 : 27, 3, C565(12, 20, 28));
  view->drawRoundRect(2, 2, 116, creative ? 36 : 27, 3, C565(85, 110, 125));
  snprintf(b, sizeof b, "X%d Y%d Z%d", (int)floorf(px), (int)floorf(py), (int)floorf(pz));
  uText(7, 5, b, K_WHITE, 1);
  uText(7, 16, curDim == 0 ? "Overworld" : (curDim == 1 ? "Nether" : "The End"), C565(220, 210, 135), 1);
  if (creative) uText(7, 26, fly ? "Sáng tạo (bay)" : "Sáng tạo", K_CYAN, 1);

  // bong khi tho
  if (air < 9.95f) {
    int nb = (int)ceilf(air);
    for (int i = 0; i < nb; i++) {
      int bx = VW / 2 + 74 - i * 8, by = VH - 46;
      view->drawCircle(bx, by, 3, C565(40, 60, 90));
      view->drawCircle(bx, by, 2, C565(190, 230, 255));
      view->drawPixel(bx - 1, by - 1, K_WHITE);
    }
  }

  if (selItem > 0) {
    if (isGun(selItem)) {
      int gi = selItem - I_PISTOL, ammo = gunAmmoType(selItem);
      snprintf(b, sizeof b, "%s  %d/%d", itemName(selItem), gunMag[gi],
               creative ? 99 : (int)cnt[ammo]);
    }
    else snprintf(b, sizeof b, "%s x%d", itemName(selItem), cnt[selItem]);
    uTextC(VW / 2, VH - 24, b, K_YELLOW, 1);
  }
  // Keep the health row just above the hotbar, like a compact survival HUD.
  for (int i = 0; i < 10; i++) {
    uint16_t red = C565(225, 30, 45), emp = C565(60, 60, 72);
    uint16_t cl = (hp >= 2 * i + 1) ? red : emp;
    uint16_t cr = (hp >= 2 * i + 2) ? red : emp;
    drawHeartPx(view, 5 + i * 9, 190, cl, cr, cl == red);
  }
  if (tgt.hit && !mining) {
    uint8_t tb = getB(tgt.hx, tgt.hy, tgt.hz);
    if (tb > 0 && tb < NBLOCK) {
      if (isWireB(tb)) { char wb[32]; snprintf(wb, sizeof wb, "Bột đá đỏ (%d)", tb - B_RWIRE); uTextC(VW / 2, VH - 42, wb, K_WHITE, 1); }
      else uTextC(VW / 2, VH - 42, BI[tb].name, K_WHITE, 1);
    }
  }
  if (mining && mineProg > 0) {
    int w = (int)(mineProg * 80);
    view->fillRect(VW / 2 - 41, VH - 42, 82, 7, K_BLACK);
    view->fillRect(VW / 2 - 40, VH - 41, w, 5, C565(90, 220, 80));
  }
  drawBossBar();
  drawHudExtra();
  // la ban phao dai khi cam Mat End
  if (selItem == I_EYE && curDim == 0) {
    float bearing = atan2f((float)shy - py, (float)shx - px);
    float rel = bearing - yaw;
    float ax = -sinf(rel), ay = -cosf(rel);
    float cx = VW / 2.0f, cy = 44;
    view->fillTriangle((int)(cx + ax * 14), (int)(cy + ay * 14), (int)(cx - ay * 7 - ax * 6), (int)(cy + ax * 7 - ay * 6),
                       (int)(cx + ay * 7 - ax * 6), (int)(cy - ax * 7 - ay * 6), K_GREEN);
    float dd = sqrtf((shx - px) * (shx - px) + (shy - py) * (shy - py));
    snprintf(b, sizeof b, "Pháo đài %dm", (int)dd);
    uTextC(VW / 2, 66, b, K_GREEN, 1);
  }
  if (camMode == 2) {
    // tay cam vat pham o goc nhin thu nhat: lac khi di, vung khi dao
    view->drawFastHLine(VW / 2 - 6, (int)CYs, 13, K_WHITE);
    view->drawFastVLine(VW / 2, (int)CYs - 6, 13, K_WHITE);
    if (!isGun(selItem)) {
      float bobx = sinf(pPh) * pAmp * 4.0f, boby = fabsf(cosf(pPh)) * pAmp * 4.0f;
      int hx = 232 + (int)bobx, hy = VH - 64 + (int)boby;
      float ax[4] = {hx + 12.0f, hx + 40.0f, hx + 100.0f, hx + 44.0f};
      float ay[4] = {hy + 38.0f, hy + 50.0f, (float)VH + 6, (float)VH + 6};
      fillPoly(ax, ay, 4, C565(222, 170, 130));
      float bx2[4] = {hx + 40.0f, hx + 48.0f, hx + 106.0f, hx + 100.0f};
      float by2[4] = {hy + 50.0f, hy + 46.0f, (float)VH + 6, (float)VH + 6};
      fillPoly(bx2, by2, 4, C565(180, 130, 95));
      if (selItem > 0) drawIcon(view, selItem, hx, hy, 44);
    }
  }
  drawWeaponFx();
  drawTouchHud();
  if (millis() < helpUntil) {
    mcPanel(view, 14, 44, VW - 28, 104);
    gTextN(view, 22, 52, "Can ao trai: di chuyen moi huong", K_MCTXT, 1);
    gTextN(view, 22, 65, "Vuot man hinh: xoay camera", K_MCTXT, 1);
    gTextN(view, 22, 78, "Cham = dat / an / dung / danh   Giu = dao", K_MCTXT, 1);
    gTextN(view, 22, 91, "Nut lon phai = nhay   Hotbar = chon do", K_MCTXT, 1);
    gTextN(view, 22, 104, "3 nut nho: tam dung / kho do / camera", K_MCTXT, 1);
    gTextN(view, 22, 122, "Chat go -> che tao cuoc -> dao quang!", C565(150, 90, 0), 1);
  }
}

// ======================= HOTBAR (kieu Minecraft) =======================
void drawHotbar() {
  hb->fillScreen(C565(24, 24, 28));
  uint8_t lst[NITEM];
  int n = buildList(lst);
  int si = -1;
  for (int i = 0; i < n; i++) if (lst[i] == selItem) si = i;
  int start = 0;
  if (n > 9) { start = si - 4; if (start < 0) start = 0; if (start > n - 9) start = n - 9; }
  hbStart = start;
  int x0 = (320 - 9 * 30) / 2;
  for (int s = 0; s < 9; s++) {
    int x = x0 + s * 30, idx = start + s;
    bool sel = (idx < n && lst[idx] == selItem);
    if (sel) {
      hb->fillRect(x, 1, 29, 30, K_BLACK);
      hb->fillRect(x + 1, 2, 27, 28, K_WHITE);
      hb->fillRect(x + 3, 4, 23, 24, C565(139, 139, 139));
    } else {
      hb->fillRect(x + 1, 3, 27, 27, K_BLACK);
      hb->fillRect(x + 2, 4, 25, 25, C565(139, 139, 139));
      hb->drawFastHLine(x + 2, 4, 25, C565(80, 80, 80));
      hb->drawFastVLine(x + 2, 4, 25, C565(80, 80, 80));
    }
    if (idx < n) {
      drawIcon(hb, lst[idx], x + 6, 7, 16);
      if (cnt[lst[idx]] > 1) {
        char b[6];
        snprintf(b, sizeof b, "%d", cnt[lst[idx]]);
        gText(hb, x + 26 - (int)strlen(b) * 6, 19, b, K_WHITE, 1);
      }
    }
  }
  tft.drawRGBBitmap(0, VH, hb->getBuffer(), 320, 32);
  hudDirty = false;
}

// ======================= KHO DO + CHE TAO (kieu Minecraft) =======================
void invDraw() {
  view->fillScreen(C565(20, 20, 24));
  mcPanel(view, 4, 4, 176, 200);
  mcPanel(view, 184, 4, 132, 200);
  gTextN(view, 11, 3, "Kho đồ", K_MCTXT, 1);
  gTextN(view, 191, 3, "Chế tạo", K_MCTXT, 1);
  mcBtn(view, 104, 4, 72, 16, "Kỹ năng", false, 2);
  mcBtn(view, 168, 4, 18, 16, "X", false, 2);
  mcBtn(view, 268, 4, 22, 16, "^", false, 2);
  mcBtn(view, 294, 4, 22, 16, "v", false, 2);

  uint8_t lst[NITEM];
  int n = buildList(lst);
  if (invCur[0] >= n) invCur[0] = n > 0 ? n - 1 : 0;
  int rs0 = (invCur[0] / 9 >= 8) ? invCur[0] / 9 - 7 : 0;
  for (int q = 0; q < 72; q++) {
    int i = rs0 * 9 + q;
    int c = q % 9, r = q / 9;
    int x = 11 + c * 18, y = 20 + r * 18;
    mcSlot(view, x, y, 18);
    if (i < n) {
      drawSlotItem(view, lst[i], x, y, 18);
      if (lst[i] == selItem) { view->fillRect(x + 1, y + 1, 3, 3, K_YELLOW); }
    }
  }
  if (invPane == 0 && n > 0) {
    int c = invCur[0] % 9, r = invCur[0] / 9 - rs0;
    int x = 11 + c * 18, y = 20 + r * 18;
    view->drawRect(x - 1, y - 1, 20, 20, K_WHITE);
    view->drawRect(x, y, 18, 18, K_WHITE);
  }
  // thong tin
  char b[48];
  if (n > 0) {
    int cur = lst[invCur[0]];
    snprintf(b, sizeof b, "%s  x%d", itemName(cur), cnt[cur]);
    gTextN(view, 11, 166, b, K_MCTXT, 1);
  } else gTextN(view, 11, 166, "(trống)", K_MCTXT, 1);
  snprintf(b, sizeof b, "Đang cầm: %s", selItem > 0 ? itemName(selItem) : "-");
  gTextN(view, 11, 184, b, C565(110, 90, 0), 1);

  // che tao
  const int RR = 5;
  int rs = (invCur[1] >= RR) ? invCur[1] - RR + 1 : 0;
  for (int k = 0; k < RR && rs + k < NREC; k++) {
    int r = rs + k, y = 20 + k * 36, x = 189;
    const Recipe& R = RECIPES[r];
    bool cur = (invPane == 1 && invCur[1] == r), ok = canCraft(r);
    view->fillRect(x, y, 122, 34, cur ? C565(110, 135, 200) : C565(172, 172, 172));
    view->drawRect(x, y, 122, 34, cur ? K_WHITE : C565(90, 90, 90));
    mcSlot(view, x + 3, y + 2, 18);
    drawIcon(view, R.out, x + 4, y + 3, 16);
    if (R.outN > 1) snprintf(b, sizeof b, " x%d", R.outN); else b[0] = 0;
    char nm[40], full[56];
    fitText(itemName(R.out), 94 - textW(b, 1), nm, sizeof nm);
    snprintf(full, sizeof full, "%s%s", nm, b);
    gTextN(view, x + 25, y + 2, full, ok ? C565(0, 110, 0) : C565(120, 40, 40), 1);
    drawIcon(view, R.in1, x + 4, y + 21, 11);
    snprintf(b, sizeof b, "%d", R.n1);
    gTextN(view, x + 17, y + 23, b, cnt[R.in1] >= R.n1 ? K_MCTXT : C565(170, 30, 30), 1);
    if (R.n2) {
      gTextN(view, x + 30, y + 23, "+", K_MCTXT, 1);
      drawIcon(view, R.in2, x + 40, y + 21, 11);
      snprintf(b, sizeof b, "%d", R.n2);
      gTextN(view, x + 53, y + 23, b, cnt[R.in2] >= R.n2 ? K_MCTXT : C565(170, 30, 30), 1);
    }
  }

  tft.drawRGBBitmap(0, 0, view->getBuffer(), VW, VH);
  drawHotbar();
}

void invKey(char lg) {
  uint8_t lst[NITEM];
  int n = buildList(lst);
  if (lg == '2') {
    if (invPane == 0) { if (invCur[0] >= 9) invCur[0] -= 9; }
    else if (invCur[1] > 0) invCur[1]--;
  } else if (lg == '8') {
    if (invPane == 0) { if (invCur[0] + 9 < n) invCur[0] += 9; }
    else if (invCur[1] < NREC - 1) invCur[1]++;
  } else if (lg == '4') {
    if (invPane == 1) invPane = 0;
    else if (invCur[0] % 9 > 0) invCur[0]--;
  } else if (lg == '6') {
    if (invPane == 0) {
      if (invCur[0] % 9 < 8 && invCur[0] + 1 < n) invCur[0]++;
      else invPane = 1;
    }
  } else if (lg == '5') {
    if (invPane == 0) { if (invCur[0] < n) { selItem = lst[invCur[0]]; hudDirty = true; gstate = M_PLAY; tft.fillScreen(K_BLACK); return; } }
    else doCraft(invCur[1]);
  } else if (lg == 'C') { gstate = M_SKILL; skillCur = 0; skillDraw(); return; }
  else if (lg == 'D' || lg == 'B' || lg == 'A') { hudDirty = true; gstate = M_PLAY; tft.fillScreen(K_BLACK); return; }
  invDraw();
}

// ======================= TAM DUNG / THANG =======================

void exitToTitle() {
  gameReturnToLauncher();
  saveGame();
  trainMode = false;
  closeWorldFile();
  savingOn = false;
  beginPano();
  refreshSlots();
  menuOpen = false;
  gstate = M_TITLE;
  menuStripDirty = true;
}


void endWin() {
  switchDim(0, spawnX, spawnY, 1);
  gstate = M_PLAY;
  hudDirty = true;
  saveGame();
}

void winFrame(float dt) {
  winT += dt;
  view->fillScreen(K_BLACK);
  const char* L[] = {"CHÚC MỪNG!", "", "Bạn đã hạ gục Ender Dragon", "và hoàn thành BLOCKCRAFT", "", "Cảm ơn bạn đã chơi!", "", "ESP32-S3 + ST7789", "Raycast / Voxel 3D tự viết", "", "Chạm màn hình để quay lại thế giới"};
  int y0 = VH - (int)(winT * 22);
  for (int i = 0; i < 11; i++) {
    int y = y0 + i * 20;
    if (y > -16 && y < VH) uTextC(160, y, L[i], i == 0 ? K_YELLOW : K_WHITE, i == 0 ? 3 : 1);
  }
  tft.drawRGBBitmap(0, 0, view->getBuffer(), VW, VH);
}

// ======================= VONG LAP KHI CHOI =======================
void playFrame(float dt, int fps) {
  gameUpdate(dt);
  if (gstate != M_PLAY) return;
  float dist = CAM_DIST[camMode], cp = cosf(pitch);
  float cx = px - cosf(yaw) * cp * dist, cy = py - sinf(yaw) * cp * dist, cz = pz + EYE - sinf(pitch) * dist;
  renderWorld(cx, cy, cz, yaw, pitch, true, camMode != 2);
  drawWeather3D();
  drawBolt();
  drawTracers();
  drawGunWorldModel();
  float reach = (bestTier(I_SWORD) > 0 || selItem == I_FIRESW || selItem == I_ENDSW) ? 3.4f : 2.7f;
  int ae = pickEntity(reach);
  if (ae >= 0) {
    Ent& e = ents[ae];
    float h = entHW(e);
    boxOutline(e.x - h, e.y - h, e.z, e.x + h, e.y + h, e.z + entH(e), K_RED);
    tgt.hit = false;
  } else {
    castRay(selItem == I_BUCKET);
    if (tgt.hit) boxOutline((float)tgt.hx, (float)tgt.hy, (float)tgt.hz, tgt.hx + 1.0f, tgt.hy + 1.0f, tgt.hz + 1.0f, K_YELLOW);
  }
  drawOverlay(fps);
  tft.drawRGBBitmap(0, 0, view->getBuffer(), VW, VH);
  if (hudDirty) drawHotbar();
  if (deadUntil) {
    mcPanel(&tft, 60, 80, 200, 60);
    gTextN(&tft, 160 - textW("BẠN ĐÃ CHẾT", 2) / 2, 90, "BẠN ĐÃ CHẾT", C565(170, 20, 20), 2);
    gTextN(&tft, 160 - textW("Đang hồi sinh...", 1) / 2, 114, "Đang hồi sinh...", K_MCTXT, 1);
  }
}

// ======================= PHIM LOGIC (goi tu nut cam ung) =======================
void playKey(char lg) {
  if (deadUntil) return;
  if (trainMode && lg == 'D') { endTraining(); return; }
  uint32_t now = millis();
  if (lg == '7') cycleItem(-1);
  else if (lg == '9') cycleItem(1);
  else if (lg == 'C') camMode = (camMode + 1) % 3;
  else if (lg == 'A') {
    if (creative && now - lastATap < 350) { fly = !fly; vz = 0; }
    else if (!fly && onGround) { vz = 7.2f + 0.6f * skl[4]; onGround = false; trainJumps++; }
    lastATap = now;
  }
  else if (lg == 'D') { gstate = M_INV; invPane = 0; memset(held, 0, sizeof held); invDraw(); }
  else if (lg == 'B') { gstate = M_PAUSE; pauseSel = 0; memset(held, 0, sizeof held); pauseDraw(); }
}

void onPress(char lg, char ph) {
  switch (gstate) {
    case M_TITLE: titleKey(lg); break;
    case M_SLOTS: slotsKey(lg); break;
    case M_CREATE: createKey(lg, ph); break;
    case M_HELP: if (lg == 'B' || lg == '5' || lg == 'A') { gstate = M_TITLE; menuStripDirty = true; } break;
    case M_PLAY: comboKey(lg); playKey(lg); break;
    case M_INV: invKey(lg); break;
    case M_PAUSE: pauseKey(lg); break;
    case M_WIN: if (lg == '5' || lg == 'B') endWin(); break;
    case M_SKILL: skillKey(lg); break;
  }
}

// ======================================================================
//   V3: BIOME, CONG TRINH, HANG DONG, THOI TIET, MOB TERRARIA, BOSS
// ======================================================================
#define VS 56     // o luoi lang
#define DS 64     // o luoi nguc toi (dungeon)
#define MS 72     // o luoi cung dien duoi bien
#define SS 40     // o luoi tau dam

int biomeFamily(int biome) {
  switch (biome) {
    case BIOME_DESERT: return BF_DESERT;
    case BIOME_SNOWY_PLAINS: case BIOME_SNOWY_TAIGA: case BIOME_ICE_SPIKES:
    case BIOME_SNOWY_SLOPES: case BIOME_FROZEN_PEAKS: case BIOME_GROVE: return BF_SNOW;
    case BIOME_CORRUPTION: return BF_CORRUPTION;
    case BIOME_FOREST: case BIOME_BIRCH_FOREST: case BIOME_OLD_GROWTH_BIRCH_FOREST:
    case BIOME_DARK_FOREST: case BIOME_FLOWER_FOREST: case BIOME_PALE_GARDEN:
    case BIOME_CHERRY_GROVE: case BIOME_TAIGA: case BIOME_OLD_GROWTH_PINE_TAIGA:
    case BIOME_OLD_GROWTH_SPRUCE_TAIGA:
    case BIOME_WINDSWEPT_FOREST: return BF_FOREST;
    case BIOME_OCEAN: case BIOME_WARM_OCEAN: case BIOME_LUKEWARM_OCEAN:
    case BIOME_COLD_OCEAN: case BIOME_DEEP_OCEAN: case BIOME_DEEP_COLD_OCEAN:
    case BIOME_DEEP_FROZEN_OCEAN: case BIOME_DEEP_LUKEWARM_OCEAN:
    case BIOME_FROZEN_OCEAN: case BIOME_BEACH: case BIOME_SNOWY_BEACH:
    case BIOME_STONY_SHORE: case BIOME_RIVER: case BIOME_FROZEN_RIVER: return BF_WATER;
    case BIOME_WINDSWEPT_HILLS: case BIOME_WINDSWEPT_GRAVELLY_HILLS:
    case BIOME_MEADOW: case BIOME_JAGGED_PEAKS:
    case BIOME_STONY_PEAKS: return BF_MOUNTAIN;
    case BIOME_BADLANDS: case BIOME_WOODED_BADLANDS: case BIOME_ERODED_BADLANDS: return BF_BADLANDS;
    case BIOME_JUNGLE: case BIOME_SPARSE_JUNGLE: case BIOME_BAMBOO_JUNGLE: return BF_JUNGLE;
    case BIOME_SWAMP: case BIOME_MANGROVE_SWAMP: return BF_SWAMP;
    case BIOME_SAVANNA: case BIOME_SAVANNA_PLATEAU: case BIOME_WINDSWEPT_SAVANNA: return BF_SAVANNA;
    case BIOME_MUSHROOM_FIELDS: return BF_MUSHROOM;
    case BIOME_DRIPSTONE_CAVES: case BIOME_LUSH_CAVES: case BIOME_DEEP_DARK: return BF_CAVE;
    case BIOME_NETHER_WASTES: case BIOME_SOUL_SAND_VALLEY: case BIOME_CRIMSON_FOREST:
    case BIOME_WARPED_FOREST: case BIOME_BASALT_DELTAS: return BF_NETHER;
    case BIOME_SMALL_END_ISLANDS: case BIOME_END_MIDLANDS: case BIOME_END_HIGHLANDS:
    case BIOME_END_BARRENS: case BIOME_THE_END: return BF_END;
    default: return BF_PLAINS;
  }
}

bool biomeIsSnow(int biome) {
  return biomeFamily(biome) == BF_SNOW || biome == BIOME_SNOWY_BEACH ||
         biome == BIOME_FROZEN_OCEAN || biome == BIOME_DEEP_FROZEN_OCEAN ||
         biome == BIOME_FROZEN_RIVER;
}
bool biomeIsDesert(int biome) { return biomeFamily(biome) == BF_DESERT || biomeFamily(biome) == BF_BADLANDS; }
bool biomeIsCorruption(int biome) { return biomeFamily(biome) == BF_CORRUPTION; }
bool biomeHasTrees(int biome) {
  int family = biomeFamily(biome);
  return family == BF_FOREST || family == BF_JUNGLE || family == BF_SWAMP ||
         family == BF_PLAINS || family == BF_SNOW || family == BF_MUSHROOM;
}

const char* biomeName(int biome) {
  static const char* const names[] = {
    "Ocean", "Plains", "Desert", "Windswept Hills", "Forest", "Taiga", "Swamp", "River",
    "Frozen Ocean", "Frozen River", "Snowy Plains", "Mushroom Fields", "Beach", "Jungle",
    "Sparse Jungle", "Stony Shore", "Snowy Beach", "Birch Forest", "Dark Forest", "Snowy Taiga",
    "Old Growth Pine Taiga", "Windswept Forest", "Savanna", "Savanna Plateau", "Badlands",
    "Wooded Badlands", "Small End Islands", "End Midlands", "End Highlands", "End Barrens",
    "Warm Ocean", "Lukewarm Ocean", "Cold Ocean", "Deep Ocean", "Deep Cold Ocean",
    "Deep Frozen Ocean", "Deep Lukewarm Ocean", "Ice Spikes", "Old Growth Birch Forest",
    "Old Growth Spruce Taiga", "Eroded Badlands", "Bamboo Jungle", "Meadow", "Grove",
    "Snowy Slopes", "Frozen Peaks", "Jagged Peaks", "Stony Peaks", "Cherry Grove",
    "Windswept Gravelly Hills", "Windswept Savanna", "Flower Forest", "Sunflower Plains",
    "Mangrove Swamp", "Dripstone Caves", "Lush Caves", "Deep Dark", "Nether Wastes",
    "Soul Sand Valley", "Crimson Forest", "Warped Forest", "Basalt Deltas", "The End",
    "Pale Garden", "Corruption"
  };
  static_assert(sizeof(names) / sizeof(names[0]) == BIOME_COUNT, "Biome names must match biome IDs");
  if (biome < 0 || biome >= BIOME_COUNT) return "Unknown";
  return names[biome];
}

int biomeAt(int x, int y) {
  float a = fbm2(x * 0.0025f, y * 0.0025f, gSeed + 71);
  float t = fbm2(x * 0.003f, y * 0.003f, gSeed + 5);
  float m = fbm2(x * 0.004f + 19, y * 0.004f + 19, gSeed + 73);
  float w = fbm2(x * 0.012f + 40, y * 0.012f + 40, gSeed + 6);
  int variant = (int)(h2(fdiv(x, 32), fdiv(y, 32), gSeed + 74) * 8.0f);

  if (curDim == 1) {
    if (w < 0.2f) return BIOME_BASALT_DELTAS;
    if (w < 0.42f) return BIOME_SOUL_SAND_VALLEY;
    if (w < 0.64f) return BIOME_WARPED_FOREST;
    if (w < 0.84f) return BIOME_CRIMSON_FOREST;
    return BIOME_NETHER_WASTES;
  }
  if (curDim == 2) {
    if (a < 0.3f) return BIOME_SMALL_END_ISLANDS;
    if (a < 0.48f) return BIOME_END_BARRENS;
    if (a < 0.65f) return BIOME_END_MIDLANDS;
    if (a < 0.82f) return BIOME_END_HIGHLANDS;
    return BIOME_THE_END;
  }

  float river = fabsf(fbm2(x * 0.012f + 9, y * 0.012f + 9, gSeed + 75) - 0.5f);
  float h = (float)surfaceH(x, y);
  if (a < 0.23f) {
    if (t < 0.28f) return (variant & 1) ? BIOME_DEEP_FROZEN_OCEAN : BIOME_FROZEN_OCEAN;
    if (t < 0.42f) return (variant & 1) ? BIOME_DEEP_COLD_OCEAN : BIOME_COLD_OCEAN;
    if (t > 0.72f) return BIOME_WARM_OCEAN;
    if (t > 0.58f) return (variant & 1) ? BIOME_DEEP_LUKEWARM_OCEAN : BIOME_LUKEWARM_OCEAN;
    return (variant & 1) ? BIOME_DEEP_OCEAN : BIOME_OCEAN;
  }
  if (river < 0.012f && a > 0.32f) return t < 0.3f ? BIOME_FROZEN_RIVER : BIOME_RIVER;
  if (a < 0.29f) return t < 0.3f ? BIOME_SNOWY_BEACH : (h > 12 ? BIOME_STONY_SHORE : BIOME_BEACH);
  if (h >= 17) {
    if (t < 0.28f) return variant < 3 ? BIOME_FROZEN_PEAKS : BIOME_JAGGED_PEAKS;
    if (t < 0.42f) return variant < 4 ? BIOME_SNOWY_SLOPES : BIOME_GROVE;
    if (h > 19) return variant < 3 ? BIOME_STONY_PEAKS : BIOME_JAGGED_PEAKS;
    if (variant < 2) return BIOME_WINDSWEPT_FOREST;
    return variant < 5 ? BIOME_MEADOW : BIOME_WINDSWEPT_HILLS;
  }
  if (t < 0.26f) return variant < 2 ? BIOME_ICE_SPIKES : (m > 0.55f ? BIOME_SNOWY_TAIGA : BIOME_SNOWY_PLAINS);
  if (t < 0.39f) return m > 0.55f ? BIOME_OLD_GROWTH_SPRUCE_TAIGA : BIOME_SNOWY_PLAINS;
  if (t > 0.7f && m < 0.36f) {
    if (w > 0.78f) return BIOME_ERODED_BADLANDS;
    return m < 0.18f ? BIOME_BADLANDS : (m < 0.28f ? BIOME_WOODED_BADLANDS : BIOME_DESERT);
  }
  if (t > 0.67f && m > 0.66f) return variant < 3 ? BIOME_BAMBOO_JUNGLE : BIOME_JUNGLE;
  if (t > 0.58f && m > 0.7f) return variant < 3 ? BIOME_MANGROVE_SWAMP : BIOME_SWAMP;
  if (t > 0.65f && m > 0.46f) return BIOME_SPARSE_JUNGLE;
  if (t > 0.62f && m < 0.48f) return variant < 3 ? BIOME_WINDSWEPT_SAVANNA : BIOME_SAVANNA;
  if (w > 0.97f && m > 0.66f) return BIOME_DEEP_DARK;
  if (w < 0.04f && m > 0.55f) return BIOME_LUSH_CAVES;
  if (w > 0.88f && m < 0.42f) return BIOME_DRIPSTONE_CAVES;
  if (w > 0.92f && m > 0.7f) return BIOME_MUSHROOM_FIELDS;
  if (w > 0.83f && t > 0.45f && m < 0.65f) return BIOME_CORRUPTION;
  if (w < 0.12f && m > 0.68f) return BIOME_PALE_GARDEN;
  if (variant == 0 && t > 0.42f && m > 0.52f) return BIOME_CHERRY_GROVE;
  if (m > 0.68f) return variant < 2 ? BIOME_DARK_FOREST : BIOME_FOREST;
  if (m > 0.57f) return variant < 2 ? BIOME_OLD_GROWTH_BIRCH_FOREST :
                         (variant < 4 ? BIOME_FLOWER_FOREST : BIOME_BIRCH_FOREST);
  if (t < 0.52f) return variant < 3 ? BIOME_OLD_GROWTH_PINE_TAIGA : BIOME_TAIGA;
  if (t > 0.48f && variant == 0) return BIOME_SUNFLOWER_PLAINS;
  return variant < 2 ? BIOME_SAVANNA_PLATEAU : BIOME_PLAINS;
}
float oceanN(int x, int y) { return fbm2(x * 0.010f, y * 0.010f, gSeed + 3); }

// ---------- LANG ----------
bool villageCell(int gx, int gy, int& cx, int& cy) {
  if (h2(gx, gy, gSeed + 61) >= 0.5f) return false;
  cx = gx * VS + 14 + (int)(h2(gx, gy, gSeed + 60) * (VS - 28));
  cy = gy * VS + 14 + (int)(h2(gx, gy, gSeed + 62) * (VS - 28));
  return true;
}
bool villageOk(int cx, int cy, int& H) {
  if (abs(cx - shx) < 24 && abs(cy - shy) < 24) return false;
  int h = surfaceH(cx, cy);
  if (h < 9 || h > 15) return false;
  if (biomeIsCorruption(biomeAt(cx, cy))) return false;
  H = h;
  return true;
}
bool inVillageFoot(int x, int y, int margin) {
  int gx0 = fdiv(x, VS), gy0 = fdiv(y, VS);
  for (int gx = gx0 - 1; gx <= gx0 + 1; gx++)
    for (int gy = gy0 - 1; gy <= gy0 + 1; gy++) {
      int cx, cy, H;
      if (!villageCell(gx, gy, cx, cy)) continue;
      if (abs(x - cx) > 13 + margin || abs(y - cy) > 13 + margin) continue;
      if (villageOk(cx, cy, H)) return true;
    }
  return false;
}

void applyVillage(int x, int y, uint8_t* c) {
  int gx = fdiv(x, VS), gy = fdiv(y, VS), cx, cy, H;
  if (!villageCell(gx, gy, cx, cy)) return;
  int dx = x - cx, dy = y - cy;
  if (abs(dx) > 13 || abs(dy) > 13) return;
  if (!villageOk(cx, cy, H)) return;
  int bm = biomeAt(cx, cy);
  int family = biomeFamily(bm);
  bool sandy = biomeIsDesert(bm) || bm == BIOME_BEACH || bm == BIOME_SNOWY_BEACH || family == BF_WATER;
  uint8_t top = sandy ? (bm == BIOME_STONY_SHORE ? B_STONE : B_SAND) :
                (biomeIsSnow(bm) ? B_SNOW : (biomeIsCorruption(bm) ? B_EBON : B_GRASS));
  uint8_t sub = sandy ? B_SANDST : (biomeIsCorruption(bm) ? B_EBON : B_DIRT);
  uint8_t wall = biomeIsDesert(bm) ? B_SANDST : (biomeIsSnow(bm) ? B_COBBLE : B_PLANKS);
  for (int z = 2; z < CZ; z++) {
    if (z < H - 4) { if (c[z] == 0 || fluidKind(c[z]) != 0) c[z] = B_STONE; }
    else if (z == H - 1) c[z] = top;
    else if (z < H) c[z] = sub;
    else c[z] = B_AIR;
  }
  int ax = abs(dx), ay = abs(dy);
  if (ax <= 1 || ay <= 1) c[H - 1] = B_COBBLE;                  // duong chinh
  static const int8_t HC[4][2] = {{-8, -8}, {8, -8}, {-8, 8}, {8, 8}};
  for (int k = 0; k < 4; k++)                                   // duong tu cua nha den giua
    if (dy == HC[k][1] && ((HC[k][0] < 0 && dx >= -4 && dx <= -1) || (HC[k][0] > 0 && dx >= 1 && dx <= 4))) c[H - 1] = B_COBBLE;
  if (ax <= 2 && ay <= 2) {                                     // gieng lang
    c[H - 1] = B_COBBLE;
    if (ax <= 1 && ay <= 1) { c[H - 1] = B_WATER; c[H - 2] = B_WATER; }
    else c[H] = B_COBBLE;
    if (ax == 2 && ay == 2) for (int z = H; z <= H + 2; z++) c[z] = B_LOG;
    c[H + 3] = B_PLANKS;
  }
  if ((dx == 4 && dy == 2) || (dx == -4 && dy == -2) || (dx == 2 && dy == -4) || (dx == -2 && dy == 4)) {   // cot den
    for (int z = H; z <= H + 2; z++) c[z] = B_LOG;
    c[H + 3] = B_GLOW;
  }
  for (int k = 0; k < 4; k++) {                                 // 4 can nha
    int lx = dx - HC[k][0], ly = dy - HC[k][1];
    if (abs(lx) > 3 || abs(ly) > 3) continue;
    int doorX = (HC[k][0] < 0) ? 3 : -3;
    int sgn = doorX / 3;
    bool edge = (abs(lx) == 3 || abs(ly) == 3), corner = (abs(lx) == 3 && abs(ly) == 3);
    c[H - 1] = B_PLANKS;
    for (int z = H; z <= H + 2; z++) {
      if (corner) c[z] = B_LOG;
      else if (edge) {
        bool door = (lx == doorX && ly == 0 && z <= H + 1);
        bool win = (!door && z == H + 1 && ((abs(ly) == 3 && lx == 0) || (lx == -doorX && ly == 0)));
        c[z] = door ? B_AIR : (win ? B_GLASS : wall);
      } else c[z] = B_AIR;
    }
    int m = imax(abs(lx), abs(ly));
    for (int q = 0; q < 4; q++) if (m <= 3 - q) c[H + 3 + q] = B_COBBLE;
    if (lx == -sgn * 2 && ly == 2 && h2(cx, cy, gSeed + 70 + k) < 0.75f) c[H] = B_CHEST;
    if (lx == -sgn * 2 && ly == -2) c[H + 2] = B_GLOW;
  }
}

// ---------- NGUC TOI (Skeletron) ----------
bool dungeonCell(int gx, int gy, int& cx, int& cy) {
  if (h2(gx, gy, gSeed + 80) >= 0.4f) return false;
  cx = gx * DS + 16 + (int)(h2(gx, gy, gSeed + 81) * (DS - 32));
  cy = gy * DS + 16 + (int)(h2(gx, gy, gSeed + 82) * (DS - 32));
  return true;
}
void applyDungeon(int x, int y, uint8_t* c) {
  int gx = fdiv(x, DS), gy = fdiv(y, DS), cx, cy;
  if (!dungeonCell(gx, gy, cx, cy)) return;
  int dx = x - cx, dy = y - cy, ax = abs(dx), ay = abs(dy);
  if (dx < -14 || dx > 6 || ay > 6) return;
  if (abs(cx - shx) < 22 && abs(cy - shy) < 22) return;
  if (surfaceH(cx, cy) < 12) return;
  if (dx < -6) {                                    // hanh lang + gieng xuong
    if (ay <= 1) {
      c[3] = B_SBRICK; c[6] = B_SBRICK;
      for (int z = 4; z <= 5; z++) c[z] = (ay == 0) ? B_AIR : B_SBRICK;
      if (dx == -14 && dy == 0) for (int z = 4; z < CZ; z++) c[z] = B_AIR;
    }
    return;
  }
  if (ax > 6 || ay > 6) return;
  bool wall = (ax == 6 || ay == 6);
  for (int z = 3; z <= 9; z++) c[z] = (wall || z == 3 || z == 9) ? B_SBRICK : B_AIR;
  if (dx == -6 && dy == 0) { c[4] = B_AIR; c[5] = B_AIR; }
  if (ax == 3 && ay == 3) for (int z = 4; z <= 8; z++) c[z] = B_SBRICK;
  if (ax == 0 && ay == 0) c[4] = B_OBS;                         // ban tho
  if (ax == 5 && ay == 5) { c[4] = B_SBRICK; c[5] = B_GLOW; }
  if (dx == 5 && dy == 0) c[4] = B_CHEST;
  if (ax == 0 && ay == 5 && dy > 0) c[4] = B_CHEST;
}

// ---------- DUOI BIEN: cung dien prismarine + tau dam ----------
bool monCell(int gx, int gy, int& cx, int& cy) {
  if (h2(gx, gy, gSeed + 90) >= 0.5f) return false;
  cx = gx * MS + 14 + (int)(h2(gx, gy, gSeed + 91) * (MS - 28));
  cy = gy * MS + 14 + (int)(h2(gx, gy, gSeed + 92) * (MS - 28));
  return true;
}
bool shipCell(int gx, int gy, int& cx, int& cy) {
  if (h2(gx, gy, gSeed + 95) >= 0.35f) return false;
  cx = gx * SS + 8 + (int)(h2(gx, gy, gSeed + 96) * (SS - 16));
  cy = gy * SS + 8 + (int)(h2(gx, gy, gSeed + 97) * (SS - 16));
  return true;
}
void applyOcean(int x, int y, uint8_t* c) {
  int gx = fdiv(x, MS), gy = fdiv(y, MS), cx, cy;
  if (monCell(gx, gy, cx, cy)) {
    int dx = x - cx, dy = y - cy, ax = abs(dx), ay = abs(dy);
    if (ax <= 7 && ay <= 7 && oceanN(cx, cy) < 0.34f) {
      for (int z = 3; z < SEA_LEVEL; z++) c[z] = B_WATER;
      if (c[2] == 0 || fluidKind(c[2]) != 0) c[2] = B_STONE;
      c[3] = B_PRISM;
      bool wall = (ax == 7 || ay == 7);
      for (int z = 4; z <= 6; z++) {
        uint8_t t = B_AIR;
        if (wall || (ax == 3 && ay == 3)) t = B_PRISM;
        if (dy == -7 && ax <= 1 && z <= 5) t = B_WATER;        // cua vao ngap nuoc
        c[z] = t;
      }
      c[7] = B_PRISM;
      if (ax == 7 && ay == 7) { c[8] = B_PRISM; c[9] = B_PRISM; }
      if (ax == 5 && ay == 5) c[4] = B_GLOW;
      if (ax == 0 && ay == 0) { c[4] = B_PRISM; c[5] = B_CHEST; }
      if (ax == 5 && ay == 0) c[4] = B_CHEST;
      return;
    }
  }
  gx = fdiv(x, SS); gy = fdiv(y, SS);
  if (shipCell(gx, gy, cx, cy)) {
    int dx = x - cx, dy = y - cy;
    if (abs(dx) <= 4 && abs(dy) <= 2 && surfaceH(cx, cy) <= 6) {
      const int F = 5;
      bool hull = (abs(dy) == 2 || abs(dx) == 4) && !(abs(dx) == 4 && abs(dy) <= 1);
      c[F] = B_PLANKS;
      for (int z = F + 1; z <= F + 2; z++) c[z] = hull ? B_PLANKS : B_WATER;
      if (dx == 0 && dy == 0) for (int z = F + 1; z <= 11; z++) c[z] = B_LOG;
      if (dx == 2 && dy == 0) c[F + 1] = B_CHEST;
    }
  }
}

// ---------- SINH COT 1 CUOT OVERWORLD (v3) ----------
void genOverColumn(int x, int y, uint8_t* c) {
  if (trainMode) { genTrainColumn(x, y, c); return; }
  genOverColumnBase(x, y, c);
  int h = surfaceH(x, y);
  int bm = biomeAt(x, y);
  if (h >= 8 && h <= 22) {
    int family = biomeFamily(bm);
    bool sandy = biomeIsDesert(bm) || bm == BIOME_BEACH || bm == BIOME_SNOWY_BEACH || family == BF_WATER;
    uint8_t topB = sandy ? (bm == BIOME_STONY_SHORE ? B_STONE : B_SAND) :
                   (biomeIsSnow(bm) ? B_SNOW : (family == BF_MOUNTAIN ? B_STONE :
                   (biomeIsCorruption(bm) ? B_EBON : B_GRASS)));
    uint8_t subB = sandy ? B_SANDST : (family == BF_MOUNTAIN ? B_STONE :
                    (biomeIsCorruption(bm) ? B_EBON : B_DIRT));
    if (c[h - 1] != 0 && BI[c[h - 1]].solid) c[h - 1] = topB;
    for (int z = h - 2; z >= h - 4 && z >= 2; z--) if (c[z] == B_DIRT) c[z] = subB;
  }
  if (h >= 9) {                                                  // khe nui / vuc tha hoa
    float rv = fabsf(vn2(x * 0.02f, y * 0.02f, gSeed + 17) - 0.5f);
    bool carve = false;
    int zb = 5;
    if (biomeIsCorruption(bm)) {
      float cv = fabsf(vn2(x * 0.06f, y * 0.06f, gSeed + 16) - 0.5f);
      if (cv < 0.035f) { carve = true; zb = 4 + (int)(cv * 80); }
    } else if (rv < 0.010f && h >= 10) { carve = true; zb = 5 + (int)(rv / 0.010f * 4); }
    if (carve) for (int z = zb; z < h; z++) c[z] = B_AIR;
  }
  for (int z = 4; z < h - 3 && z < CZ - 1; z++)                  // da sang tran hang
    if (c[z] == B_STONE && c[z - 1] == B_AIR && h3(x, y, z, gSeed + 21) < 0.025f) c[z] = B_GLOW;
  if (h >= 3 && h <= 6 && c[h] == B_WATER && h2(x, y, gSeed + 50) < 0.05f) {   // san ho
    int ch = 1 + (int)(h2(x, y, gSeed + 51) * 3.0f);
    for (int z = h; z < h + ch && z < SEA_LEVEL - 1; z++) c[z] = B_CORAL;
  }
  applyOcean(x, y, c);
  applyDungeon(x, y, c);
  applyVillage(x, y, c);
}

// ======================= THONG BAO + THOI TIET =======================
void setMsg(const char* s) {
  strncpy(msgBuf, s, 63);
  msgBuf[63] = 0;
  msgUntil = millis() + 2800;
}

void weatherUpdate(float dt) {
  static int lastBiome = -1;
  int currentBiome = biomeAt((int)floorf(px), (int)floorf(py));
  if (currentBiome != lastBiome) {
    lastBiome = currentBiome;
    char notice[48];
    snprintf(notice, sizeof notice, "Biome: %s", biomeName(currentBiome));
    setMsg(notice);
  }
  flash = fmaxf(0, flash - dt);
  boltLife = fmaxf(0, boltLife - dt);
  if (curDim != 0) {
    weather = 0;
    extremeWeather = EXT_NONE;
    extremeT = 0;
    weatherParticlesReady = false;
    wxLevel += (0.0f - wxLevel) * fminf(1.0f, dt * 0.4f);
    return;
  }
  if (extremeWeather != EXT_NONE) {
    extremeT -= dt;
    if (extremeT <= 0) {
      extremeWeather = EXT_NONE;
      extremeT = 0;
      weather = 0;
      weatherT = 65 + random(70);
      setMsg("Thời tiết cực đoan đã qua");
    } else {
      extremeDamageT -= dt;
      bool exposed = colHeight((int)floorf(px), (int)floorf(py)) <= (int)pz + 2;
      if (extremeDamageT <= 0 && exposed &&
          (extremeWeather == EXT_ACID_RAIN || (extremeWeather == EXT_HEATWAVE && dayB > 0.5f))) {
        damagePlayer(1);
        extremeDamageT = extremeWeather == EXT_ACID_RAIN ? 5.0f : 9.0f;
      }
    }
  } else {
    extremeNextT -= dt;
    if (extremeNextT <= 0) {
      extremeNextT = 120 + random(120);
      int family = biomeFamily(currentBiome);
      bool night = dayB < 0.32f;
      int roll = random(100);
      if (night && roll < 24) {
        extremeWeather = EXT_BLOOD_MOON;
        weather = 0;
        extremeT = 38 + random(18);
        setMsg("TRĂNG MÁU! Quái vật kéo đến!");
      } else if (family == BF_SNOW && roll < 65) {
        extremeWeather = EXT_SNOWSTORM;
        weather = 2;
        extremeT = 32 + random(24);
        setMsg("BÃO TUYẾT! Tầm nhìn giảm mạnh");
      } else if ((family == BF_DESERT || family == BF_BADLANDS) && roll < 65) {
        extremeWeather = EXT_SANDSTORM;
        weather = 2;
        extremeT = 32 + random(24);
        setMsg("BÃO CÁT! Hãy tìm chỗ trú");
      } else if ((family == BF_SWAMP || family == BF_JUNGLE || family == BF_CORRUPTION) && roll < 48) {
        extremeWeather = EXT_ACID_RAIN;
        weather = 1;
        extremeT = 30 + random(25);
        extremeDamageT = 4.0f;
        setMsg("MƯA AXIT! Nấp dưới mái che");
      } else if ((family == BF_DESERT || family == BF_BADLANDS || family == BF_SAVANNA) &&
                 dayB > 0.62f && roll < 40) {
        extremeWeather = EXT_HEATWAVE;
        weather = 0;
        extremeT = 35 + random(25);
        extremeDamageT = 8.0f;
        setMsg("SÓNG NHIỆT! Tìm bóng râm");
      }
    }
    if (extremeWeather == EXT_NONE) {
      weatherT -= dt;
      if (weatherT <= 0) {
        if (weather == 0) {
          int r = random(100);
          if (r < 50) weatherT = 40 + random(60);
          else if (r < 82) { weather = 1; weatherT = 50 + random(60); setMsg("Trời bắt đầu mưa"); }
          else { weather = 2; weatherT = 40 + random(50); setMsg("Giông bão!"); }
        } else { weather = 0; weatherT = 80 + random(120); setMsg("Trời tạnh"); }
      }
    }
  }
  float target = weather == 0 ? 0.0f : (weather == 1 ? 0.6f : 1.0f);
  wxLevel += (target - wxLevel) * fminf(1.0f, dt * 0.4f);
  bool particlesActive = weather > 0 || extremeWeather == EXT_SNOWSTORM ||
                         extremeWeather == EXT_SANDSTORM || extremeWeather == EXT_ACID_RAIN ||
                         extremeWeather == EXT_HEATWAVE;
  if (!particlesActive) weatherParticlesReady = false;
  else {
    bool snow = extremeWeather == EXT_SNOWSTORM ||
                (extremeWeather == EXT_NONE && biomeIsSnow(currentBiome));
    bool sand = extremeWeather == EXT_SANDSTORM;
    bool heat = extremeWeather == EXT_HEATWAVE;
    if (!weatherParticlesReady) {
      for (int i = 0; i < 36; i++) {
        WeatherParticle& p = weatherParticles[i];
        p.x = px + random(-1000, 1001) * 0.01f;
        p.y = py + random(-1000, 1001) * 0.01f;
        p.z = pz + (heat ? random(-100, 450) : random(250, 1400)) * 0.01f;
        p.phase = random(0, 628) * 0.01f;
      }
      weatherParticlesReady = true;
    }
    float wind = sand ? 2.4f : (snow ? 0.45f : 0.9f);
    for (int i = 0; i < 36; i++) {
      WeatherParticle& p = weatherParticles[i];
      p.phase += dt * (0.7f + (i % 5) * 0.13f);
      p.x += (wind + sinf(p.phase) * (snow ? 0.7f : 0.18f)) * dt;
      p.y += cosf(p.phase * 0.73f) * wind * 0.3f * dt;
      if (heat) p.z += (2.1f + 0.4f * sinf(p.phase)) * dt;
      else p.z -= (sand ? 1.4f : (snow ? 2.5f : 12.0f)) * dt;
      if (fabsf(p.x - px) > 13 || fabsf(p.y - py) > 13 ||
          p.z < pz - 2 || p.z > pz + 15) {
        p.x = px + random(-1000, 1001) * 0.01f;
        p.y = py + random(-1000, 1001) * 0.01f;
        p.z = pz + (heat ? random(-100, 450) : random(250, 1400)) * 0.01f;
        p.phase = random(0, 628) * 0.01f;
      }
    }
  }
  if (weather == 2) {
    boltT -= dt;
    if (boltT <= 0) {
      boltT = 5.0f + random(100) / 10.0f;
      float a = random(0, 628) / 100.0f, r = 6 + random(0, 22);
      int bx = (int)floorf(px + cosf(a) * r), by = (int)floorf(py + sinf(a) * r);
      if (chunkAtW(bx, by)) {
        boltX = bx + 0.5f; boltY = by + 0.5f; boltZ = (float)colHeight(bx, by);
        boltLife = 0.35f; flash = 0.35f;
        float dd = sqrtf((boltX - px) * (boltX - px) + (boltY - py) * (boltY - py));
        if (dd < 3.5f && colHeight((int)floorf(px), (int)floorf(py)) <= (int)pz + 2) damagePlayer(6);
      }
    }
  }
}

void drawBolt() {
  if (boltLife <= 0) return;
  float zt = boltZ + 22.0f, px0 = boltX, py0 = boltY;
  for (int k = 0; k < 7; k++) {
    float z1 = zt - (zt - boltZ) * (k + 1) / 7.0f;
    float jx = (k == 6) ? 0 : sinf(k * 12.9f + boltX * 3.1f) * 1.3f, jy = (k == 6) ? 0 : cosf(k * 7.7f + boltY * 2.3f) * 1.3f;
    V3 a, b;
    a.x = px0; a.y = py0; a.z = zt - (zt - boltZ) * k / 7.0f;
    b.x = boltX + jx; b.y = boltY + jy; b.z = z1;
    line3D(a, b, K_WHITE);
    a.x += 0.08f; b.x += 0.08f;
    line3D(a, b, C565(200, 210, 255));
    px0 = b.x - 0.08f; py0 = b.y;
  }
}

void drawWeather3D() {
  if (curDim != 0 || !weatherParticlesReady || wxLevel < 0.08f) return;
  if (colHeight((int)floorf(px), (int)floorf(py)) > (int)pz + 2) return;
  bool snow = extremeWeather == EXT_SNOWSTORM ||
              (extremeWeather == EXT_NONE && biomeIsSnow(biomeAt((int)floorf(px), (int)floorf(py))));
  bool sand = extremeWeather == EXT_SANDSTORM;
  bool acid = extremeWeather == EXT_ACID_RAIN;
  bool heat = extremeWeather == EXT_HEATWAVE;
  int count = 10 + (int)(26.0f * wxLevel);
  static const uint8_t snowColor[3] = {220, 238, 255};
  static const uint8_t rainColor[3] = {115, 160, 220};
  static const uint8_t sandColor[3] = {214, 174, 111};
  static const uint8_t acidColor[3] = {95, 220, 100};
  static const uint8_t heatColor[3] = {245, 174, 95};
  for (int i = 0; i < count; i++) {
    WeatherParticle& p = weatherParticles[i];
    float dx = p.x - camX, dy = p.y - camY, dz = p.z - camZ;
    if (dx * dx + dy * dy + dz * dz > 18.0f * 18.0f) continue;
    if (!los(camX, camY, camZ, p.x, p.y, p.z)) continue;
    if (snow) {
      drawBox(p.x, p.y, p.phase, 0, 0, 0.055f, 0.055f, p.z - 0.055f, p.z + 0.055f, snowColor, 0, true);
    } else if (sand) {
      V3 a = {p.x - 0.35f, p.y + 0.08f, p.z + 0.04f};
      V3 b = {p.x + 0.35f, p.y - 0.08f, p.z - 0.04f};
      line3D(a, b, C565(sandColor[0], sandColor[1], sandColor[2]));
    } else if (heat) {
      V3 a = {p.x, p.y, p.z - 0.22f};
      V3 b = {p.x + sinf(p.phase) * 0.08f, p.y + cosf(p.phase) * 0.08f, p.z + 0.22f};
      line3D(a, b, C565(heatColor[0], heatColor[1], heatColor[2]));
    } else {
      const uint8_t* color = acid ? acidColor : rainColor;
      V3 a = {p.x - 0.035f, p.y, p.z + 0.24f};
      V3 b = {p.x + 0.035f, p.y, p.z - 0.24f};
      line3D(a, b, C565(color[0], color[1], color[2]));
    }
  }
}

bool isBoss(uint8_t t) { return t == E_DRAGON || t == E_KSLIME || t == E_EOC || t == E_SKELETRON; }
float bossMaxHp(uint8_t t) {
  switch (t) { case E_DRAGON: return 120; case E_KSLIME: return 150; case E_EOC: return 140; case E_SKELETRON: return 170; }
  return 20;
}
const char* bossName(uint8_t t) {
  switch (t) { case E_DRAGON: return "ENDER DRAGON"; case E_KSLIME: return "KING SLIME"; case E_EOC: return "EYE OF CTHULHU"; case E_SKELETRON: return "SKELETRON"; }
  return "";
}

void drawBossBar() {
  for (int i = 0; i < MAXE; i++)
    if (ents[i].alive && isBoss(ents[i].type)) {
      int w = (int)(ents[i].hp / bossMaxHp(ents[i].type) * 160);
      if (w < 0) w = 0;
      if (w > 160) w = 160;
      uint16_t col = ents[i].type == E_DRAGON ? C565(190, 40, 220) : (ents[i].type == E_KSLIME ? C565(80, 140, 255) : (ents[i].type == E_EOC ? C565(210, 40, 50) : C565(225, 225, 210)));
      view->fillRect(VW / 2 - 81, 3, 162, 9, K_BLACK);
      view->fillRect(VW / 2 - 80, 4, w, 7, col);
      uTextC(VW / 2, 13, bossName(ents[i].type), K_WHITE, 1);
      break;
    }
  if (millis() < msgUntil) uTextC(VW / 2, 32, msgBuf, K_YELLOW, 1);
}

// ======================= DO RUONG / GIAO DICH / TRIEU HOI =======================
void lootChest(int x, int y, int z) {
  uint32_t hh = hash32((uint32_t)x * 73856093u ^ (uint32_t)y * 19349663u ^ (uint32_t)z * 83492791u ^ gSeed);
  int r = (int)(hh % 100);
  bool deep = (z <= 9 && curDim == 0);
  addItem(I_IRON, 1 + (int)((hh >> 8) % 3));
  if (r < 55) addItem(I_COAL, 2 + (int)((hh >> 12) % 3));
  if (r < 38) addItem(I_GOLD, 1 + (int)((hh >> 14) % 2));
  if (r < 12) addItem(I_DIAM, 1);
  if (r < 18) addItem(I_PEARL, 1);
  if (r < 30) addItem(I_COOKED, 3);
  if (r < 45) addItem(B_RWIRE, 2 + (int)((hh >> 4) % 4));
  if (r < 35) addItem(I_AMMO, 4 + (int)((hh >> 20) % 5));
  if (r > 85) addItem(I_BUCKET, 1);
  if (r > 70 && r < 82) addItem(I_LENS, 2);
  if (deep) { addItem(I_BONE, 2 + (int)((hh >> 16) % 3)); if (r < 40) addItem(I_GEL, 2); }
  setB(x, y, z, B_AIR);
  fixSel();
  hudDirty = true;
  setMsg("Mở rương: nhận vật phẩm!");
}

void tradeVillager() {
  if (!creative && cnt[I_GOLD] < 1) { setMsg("Dân làng: cần 1 Vàng"); return; }
  if (!creative) cnt[I_GOLD]--;
  int r = random(100);
  if (r < 18) { addItem(I_DIAM, 1); setMsg("Đổi được: Kim cương"); }
  else if (r < 45) { addItem(I_IRON, 3); setMsg("Đổi được: 3 Sắt"); }
  else if (r < 62) { addItem(I_BUCKET, 1); setMsg("Đổi được: Xô"); }
  else if (r < 82) { addItem(I_COOKED, 4); setMsg("Đổi được: 4 Thịt chín"); }
  else { addItem(I_FLINT, 1); setMsg("Đổi được: Bật lửa"); }
  fixSel();
  hudDirty = true;
}

bool summonBoss(uint8_t type) {
  if (curDim != 0) { setMsg("Chỉ triệu hồi ở Overworld"); return false; }
  for (int i = 0; i < MAXE; i++) if (ents[i].alive && isBoss(ents[i].type)) { setMsg("Đã có boss rồi!"); return false; }
  float x = px + cosf(yaw) * 7.0f, y = py + sinf(yaw) * 7.0f, z = pz + 6.0f;
  if (type == E_KSLIME) {
    int fz;
    if (floorAt((int)floorf(x), (int)floorf(y), imax(1, (int)pz - 4), imin(CZ - 4, (int)pz + 4), fz)) z = (float)fz + 0.2f;
    else { x = px; y = py; z = pz + 3.0f; }
  }
  int s = spawnEntAt(type, x, y, z);
  if (s < 0) { setMsg("Không đủ chỗ"); return false; }
  setMsg(type == E_KSLIME ? "King Slime xuất hiện!" : (type == E_EOC ? "Eye of Cthulhu thức giấc!" : "Skeletron thức giấc!"));
  return true;
}

// ======================= SINH VAT BO SUNG (sinh them) =======================
bool villageNear(float fx, float fy, int& vx, int& vy, int& vh) {
  int gx0 = fdiv((int)floorf(fx), VS), gy0 = fdiv((int)floorf(fy), VS);
  for (int gx = gx0 - 1; gx <= gx0 + 1; gx++)
    for (int gy = gy0 - 1; gy <= gy0 + 1; gy++) {
      int cx, cy, H;
      if (!villageCell(gx, gy, cx, cy)) continue;
      float dx = cx - fx, dy = cy - fy;
      if (dx * dx + dy * dy > 32.0f * 32.0f) continue;
      if (villageOk(cx, cy, H)) { vx = cx; vy = cy; vh = H; return true; }
    }
  return false;
}

void spawnSpecial() {
  float ang = random(0, 628) / 100.0f, rr = 8 + random(0, 14);
  int x = (int)floorf(px + cosf(ang) * rr), y = (int)floorf(py + sinf(ang) * rr);
  float fx = x + 0.5f, fy = y + 0.5f;
  int r = random(100);
  if (curDim == 0) {
    int vx, vy, vh;                                              // nguoi lang quanh lang
    if (random(100) < 25 && countType(E_VILLAGER) < 3 && villageNear(px, py, vx, vy, vh)) {
      int sx = vx + random(-6, 7), sy = vy + random(-6, 7), fzz;
      if (floorAt(sx, sy, vh - 1, vh + 2, fzz)) spawnEntAt(E_VILLAGER, sx + 0.5f, sy + 0.5f, (float)fzz);
    }
    uint8_t wb = getB(x, y, SEA_LEVEL - 2);                      // sinh vat duoi bien
    if (wb != 255 && fluidKind(wb) == 1) {
      if (countType(E_GUARDIAN) < 2 && r >= 65 && r < 85) spawnEntAt(E_GUARDIAN, fx, fy, SEA_LEVEL - 1.6f);
      else if (countType(E_FISH) < 6 && r < 60) { int s = spawnEntAt(E_FISH, fx, fy, SEA_LEVEL - 1.9f); if (s >= 0) ents[s].flag = (uint8_t)random(3); }
      else if (countType(E_DROWNED) < 2 && r >= 86) spawnEntAt(E_DROWNED, fx, fy, SEA_LEVEL - 1.9f);
      return;
    }
    int zc = (int)floorf(pz), zf;
    if (!floorAt(x, y, imax(1, zc - 8), imin(CZ - 4, zc + 6), zf)) return;
    float fz = (float)zf;
    int bm = biomeAt(x, y);
    bool night = (dayB < 0.45f);
    bool underground = (zf < colHeight(x, y) - 2);
    if (underground) {
      if (countType(E_BAT) < 4 && r < 48) spawnEntAt(E_BAT, fx, fy, fz + 1.5f);
      else if (countType(E_SLIME) < 3 && r >= 60 && r < 78) { int s = spawnEntAt(E_SLIME, fx, fy, fz); if (s >= 0) ents[s].flag = 0; }
      return;
    }
    if (biomeIsCorruption(bm)) {
      if (countType(E_SLIME) < 3 && r < 75) { int s = spawnEntAt(E_SLIME, fx, fy, fz); if (s >= 0) ents[s].flag = 3; }
      return;
    }
    if (!night) {
      if (countType(E_SLIME) < 4 && r < 40) { int s = spawnEntAt(E_SLIME, fx, fy, fz); if (s >= 0) ents[s].flag = biomeIsDesert(bm) ? 1 : (biomeIsSnow(bm) ? 2 : 0); }
    } else if (countType(E_DEMONEYE) < 3 && r < 40) spawnEntAt(E_DEMONEYE, fx, fy, fz + 4.0f);
  } else if (curDim == 1) {
    int zc = (int)floorf(pz), zf;
    if (countType(E_SLIME) < 3 && r < 30 && floorAt(x, y, imax(1, zc - 8), imin(CZ - 4, zc + 6), zf)) {
      int s = spawnEntAt(E_SLIME, fx, fy, (float)zf);
      if (s >= 0) ents[s].flag = 4;
    }
  }
}

// ======================= VE SINH VAT MOI =======================
void drawSlime(const Ent& e) {
  static const uint8_t SC[5][3] = {{80, 140, 255}, {235, 205, 80}, {190, 225, 255}, {170, 70, 220}, {255, 110, 30}};
  static const uint8_t dark[3] = {20, 20, 30}, gold[3] = {255, 215, 60};
  static const MobUvBox outerUv = {0,0,8,8,8}, eyeRUv = {32,0,2,2,2}, eyeLUv = {32,4,2,2,2};
  static const MobUvBox mouthUv = {32,8,1,1,1}, crownUv = {32,16,6,2,6};
  const MobTexture* texture = mobTextureForType(e.type);
  bool big = (e.type == E_KSLIME);
  const uint8_t* col = SC[big ? 0 : (e.flag < 5 ? e.flag : 0)];
  bool em = (!big && e.flag == 4);
  float t = e.hurt > 0 ? 0.55f : 0;
  float hw = entHW(e), hh = entH(e);
  float st = fminf(0.3f, fabsf(e.vz) * 0.025f), jig = 0.07f * sinf(e.ph);
  float wsq = 1.0f - st * 0.5f + jig, hsq = 1.0f + st - jig;
  float top = e.z + hh * hsq;
  drawBox(e.x, e.y, e.yaw, 0, 0, hw * wsq, hw * wsq, e.z, top, col, t, em, texture, &outerUv);
  float ef = hw * wsq + 0.01f;
  drawBox(e.x, e.y, e.yaw, ef, -hw * 0.4f, hw * 0.12f, 0.02f, e.z + hh * hsq * 0.5f, e.z + hh * hsq * 0.72f, dark, 0, false, texture, &eyeRUv);
  drawBox(e.x, e.y, e.yaw, ef, hw * 0.4f, hw * 0.12f, 0.02f, e.z + hh * hsq * 0.5f, e.z + hh * hsq * 0.72f, dark, 0, false, texture, &eyeLUv);
  drawBox(e.x, e.y, e.yaw, ef, 0, hw * 0.15f, 0.02f, e.z + hh * hsq * 0.28f, e.z + hh * hsq * 0.36f, dark, 0, false, texture, &mouthUv);
  if (big) {                                                      // vuong mien vang
    drawBox(e.x, e.y, e.yaw, 0, 0, hw * 0.55f, hw * 0.55f, top, top + 0.3f, gold, 0, false, texture, &crownUv);
    for (int s = -1; s <= 1; s++) drawBox(e.x, e.y, e.yaw, 0, s * hw * 0.42f, 0.08f, 0.08f, top + 0.3f, top + 0.55f, gold, 0, false, texture, &crownUv);
  }
}

void drawDemonEye(const Ent& e) {
  static const uint8_t wh[3] = {235, 230, 225}, rd[3] = {190, 30, 40}, ir[3] = {30, 10, 60};
  static const MobUvBox eyeUv = {0,0,8,8,8}, nerveUv = {0,16,2,2,6};
  const MobTexture* texture = mobTextureForType(E_DEMONEYE);
  float t = e.hurt > 0 ? 0.55f : 0;
  float bob = 0.1f * sinf(e.ph * 2), ang = 0.2f * sinf(e.ph);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.3f, 0.3f, 0, e.z + 0.3f + bob, -0.3f, 0.3f, ang, wh, t, false, texture, &eyeUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.17f, 0.02f, 0.31f, e.z + 0.3f + bob, -0.17f, 0.17f, ang, rd, 0, false, texture, &nerveUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.07f, 0.02f, 0.325f, e.z + 0.3f + bob, -0.07f, 0.07f, ang, ir, 0, false);
  for (int k = 0; k < 3; k++)
    drawBox(e.x, e.y, e.yaw, -0.45f - 0.28f * k, sinf(e.ph * 2 - k) * 0.12f * (k + 1), 0.04f, 0.14f, e.z + 0.26f + bob, e.z + 0.34f + bob, rd, t, false, texture, &nerveUv);
}

void drawEater(const Ent& e) {
  static const uint8_t bd[3] = {70, 45, 95}, jw[3] = {110, 60, 130}, tt[3] = {235, 235, 220}, ey[3] = {240, 220, 60};
  static const MobUvBox headUv = {0,0,8,8,8}, segmentUv = {0,16,6,6,6};
  const MobTexture* texture = mobTextureForType(E_EATER);
  float t = e.hurt > 0 ? 0.55f : 0;
  float open = 0.1f + 0.1f * sinf(e.ph * 3);
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.3f, 0.32f, e.z + 0.2f, e.z + 0.6f, bd, t, false, texture, &headUv);
  drawBox(e.x, e.y, e.yaw, 0.28f, 0, 0.22f, 0.2f, e.z + 0.42f + open, e.z + 0.56f + open, jw, t, false, texture, &segmentUv);
  drawBox(e.x, e.y, e.yaw, 0.28f, 0, 0.22f, 0.2f, e.z + 0.18f - open, e.z + 0.32f - open, jw, t, false, texture, &segmentUv);
  drawBox(e.x, e.y, e.yaw, 0.46f, 0, 0.12f, 0.02f, e.z + 0.33f - open, e.z + 0.40f + open, tt, 0, false);
  drawBox(e.x, e.y, e.yaw, 0.2f, -0.18f, 0.05f, 0.1f, e.z + 0.5f, e.z + 0.56f, ey, 0, true);
  drawBox(e.x, e.y, e.yaw, 0.2f, 0.18f, 0.05f, 0.1f, e.z + 0.5f, e.z + 0.56f, ey, 0, true);
  for (int k = 0; k < 3; k++)
    drawBox(e.x, e.y, e.yaw, -0.4f - 0.3f * k, sinf(e.ph * 2 - k) * 0.1f * (k + 1), 0.12f - 0.03f * k, 0.15f, e.z + 0.26f, e.z + 0.5f - 0.05f * k, bd, t, false, texture, &segmentUv);
}

void drawBat(const Ent& e) {
  static const uint8_t bd[3] = {45, 35, 45};
  static const MobUvBox headUv = {0,0,6,6,6}, bodyUv = {0,16,6,12,6}, wingUv = {42,0,10,16,1}, tipUv = {24,16,8,12,1};
  const MobTexture* texture = mobTextureForType(E_BAT);
  float t = e.hurt > 0 ? 0.55f : 0;
  float fl = sinf(e.ph) * 0.16f;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.1f, 0.12f, e.z + 0.05f, e.z + 0.3f, bd, t, false, texture, &headUv);
  for (int s = -1; s <= 1; s += 2) {
    drawBox(e.x, e.y, e.yaw, 0, s * 0.24f, 0.14f, 0.1f, e.z + 0.2f + fl, e.z + 0.24f + fl, bd, t, false, texture, &bodyUv);
    drawBox(e.x, e.y, e.yaw, 0, s * 0.5f, 0.14f, 0.08f, e.z + 0.2f + fl * 2.2f, e.z + 0.23f + fl * 2.2f, bd, t, false, texture, &((s < 0) ? wingUv : tipUv));
  }
}

void drawFish(const Ent& e) {
  static const uint8_t FC3[3][3] = {{240, 140, 50}, {210, 215, 225}, {230, 80, 70}};
  static const MobUvBox bodyUv = {0,0,2,4,8}, headUv = {0,12,2,4,3}, tailUv = {0,20,1,4,4};
  const MobTexture* texture = mobTextureForType(E_FISH);
  const uint8_t* col = FC3[e.flag % 3];
  float t = e.hurt > 0 ? 0.55f : 0;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.06f, 0.2f, e.z, e.z + 0.17f, col, t, false, texture, &bodyUv);
  drawBox(e.x, e.y, e.yaw, -0.32f, sinf(e.ph) * 0.07f, 0.015f, 0.12f, e.z - 0.02f, e.z + 0.2f, col, t, false, texture, &tailUv);
}

void drawDrowned(const Ent& e) {
  static const uint8_t lg[3] = {40, 90, 110}, bd[3] = {50, 120, 130}, hd[3] = {90, 170, 160};
  const MobTexture* texture = mobTextureForType(E_DROWNED);
  MobHumanUv uv = mobHumanUv(E_DROWNED);
  float t = e.hurt > 0 ? 0.55f : 0;
  float w = 0.1f * sinf(millis() / 260.0f);
  drawHumanoid(e.x, e.y, e.z, e.yaw, lg, bd, hd, hd, e.ph, e.amp, 0.1f, 1.35f + w, 1.35f - w, t, 0, hd, texture, &uv);
}

void drawVillager(const Ent& e) {
  static const uint8_t lg[3] = {90, 60, 40}, rb[3] = {125, 90, 60}, hd[3] = {205, 155, 125}, ns[3] = {180, 125, 95};
  const MobTexture* texture = mobTextureForType(E_VILLAGER);
  MobHumanUv uv = mobHumanUv(E_VILLAGER);
  float t = e.hurt > 0 ? 0.55f : 0;
  drawHumanoid(e.x, e.y, e.z, e.yaw, lg, rb, hd, rb, e.ph, e.amp, 0, 0.9f, 0.9f, t, 0, rb, texture, &uv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.05f, 0.05f, 0.22f, e.z + 1.32f, 0.08f, 0.26f, 0, ns, t, false);
}

void drawEoc(const Ent& e) {
  static const uint8_t wh[3] = {228, 218, 215}, wh2[3] = {170, 60, 60}, rd[3] = {200, 30, 40}, ir[3] = {30, 10, 40};
  static const uint8_t mouth[3] = {90, 10, 20}, tooth[3] = {240, 240, 230};
  const MobTexture* texture = mobTextureForType(E_EOC);
  float tm = millis() / 1000.0f;
  bool p2 = e.hp < 70;
  MobUvBox phaseUv = {0, (uint8_t)(p2 ? 32 : 0), 12, 12, 12};
  float t = e.hurt > 0 ? 0.5f : 0;
  float ang = 0.15f * sinf(tm * 2);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.9f, 0.9f, 0, e.z + 1.0f, -0.9f, 0.9f, ang, p2 ? wh2 : wh, t, false, texture, &phaseUv);
  if (!p2) {
    drawLimb(e.x, e.y, e.yaw, 0, 0, 0.5f, 0.03f, 0.9f, e.z + 1.0f, -0.5f, 0.5f, ang, rd, 0, false);
    drawLimb(e.x, e.y, e.yaw, 0, 0, 0.22f, 0.03f, 0.93f, e.z + 1.0f, -0.22f, 0.22f, ang, ir, 0, false);
  } else {
    drawLimb(e.x, e.y, e.yaw, 0, 0, 0.6f, 0.03f, 0.92f, e.z + 1.0f, -0.55f, 0.1f, ang, mouth, 0, false);
    for (int k = 0; k < 4; k++)
      drawLimb(e.x, e.y, e.yaw, 0, -0.42f + 0.28f * k, 0.05f, 0.04f, 0.95f, e.z + 1.0f, -0.1f, 0.1f, ang, tooth, 0, false);
    drawLimb(e.x, e.y, e.yaw, 0, -0.35f, 0.18f, 0.03f, 0.93f, e.z + 1.0f, 0.25f, 0.6f, ang, rd, 0, true);
    drawLimb(e.x, e.y, e.yaw, 0, 0.35f, 0.18f, 0.03f, 0.93f, e.z + 1.0f, 0.25f, 0.6f, ang, rd, 0, true);
  }
  for (int k = 0; k < 4; k++)                                     // day than kinh phia sau
    drawBox(e.x, e.y, e.yaw, -1.0f - 0.4f * k, sinf(tm * 4 - k) * 0.25f * (k + 1) * 0.5f, 0.1f, 0.22f, e.z + 0.9f - 0.05f * k, e.z + 1.1f - 0.05f * k, rd, t, false);
}

void drawSkeletron(const Ent& e) {
  static const uint8_t bone[3] = {228, 228, 215}, bone2[3] = {200, 200, 188}, sock[3] = {25, 22, 28}, fire[3] = {255, 70, 30};
  static const MobUvBox skullUv = {0,0,8,8,8}, jawUv = {0,16,8,3,8}, handUv = {36,0,4,4,4};
  const MobTexture* texture = mobTextureForType(E_SKELETRON);
  bool p2 = e.hp < 85;
  float t = e.hurt > 0 ? 0.5f : 0;
  float jaw = 0.08f + 0.07f * sinf(millis() / 220.0f);
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.65f, 0.6f, e.z, e.z + 1.2f, bone, t, false, texture, &skullUv);
  drawBox(e.x, e.y, e.yaw, 0.12f, 0, 0.5f, 0.45f, e.z - 0.4f - jaw, e.z - jaw * 0.5f, bone2, t, false, texture, &jawUv);
  drawBox(e.x, e.y, e.yaw, 0.61f, -0.3f, 0.18f, 0.02f, e.z + 0.55f, e.z + 0.9f, p2 ? fire : sock, 0, p2);
  drawBox(e.x, e.y, e.yaw, 0.61f, 0.3f, 0.18f, 0.02f, e.z + 0.55f, e.z + 0.9f, p2 ? fire : sock, 0, p2);
  drawBox(e.x, e.y, e.yaw, 0.61f, 0, 0.07f, 0.02f, e.z + 0.3f, e.z + 0.5f, sock, 0, false);
  for (int s = -1; s <= 1; s += 2) {
    float a = e.vx + (s > 0 ? 3.14159f : 0.0f);
    float hx = e.x + cosf(a) * 2.4f, hy = e.y + sinf(a) * 2.4f, hz = e.z + 0.2f + sinf(a * 2) * 0.3f;
    drawBox(hx, hy, a, 0, 0, 0.3f, 0.3f, hz, hz + 0.55f, bone, t, false, texture, &handUv);
    for (int f = -1; f <= 1; f++) drawBox(hx, hy, a, 0.4f, f * 0.2f, 0.05f, 0.14f, hz + 0.1f, hz + 0.42f, bone2, t, false, texture, &handUv);
  }
}

// ======================================================================
//   V4: KY NANG, VU KHI (KIEM DAC BIET + SUNG)
// ======================================================================
static const char* SK_NAME[8] = {"Kiếm thuật", "Dùng súng", "Thợ mỏ", "Tốc độ", "Nhảy cao", "Giáp", "Lao tới", "Xoay kiếm"};
static const char* SK_DESC[8] = {"+1 sát thương kiếm/cấp", "+1 sát thương, bắn nhanh", "Đào nhanh +15%/cấp", "Chạy nhanh +6%/cấp",
                                 "Nhảy cao hơn", "Giảm 1 sát thương nhận", "Chạm đúp nút tiến", "Chạm đúp nhanh (diện rộng)"};
static const uint8_t SK_MAX[8] = {5, 5, 5, 5, 3, 3, 1, 1};

// ---------- XP / KY NANG ----------
int xpNeed() { return 10 + pLvl * 8; }

void addXp(int n) {
  if (n <= 0) return;
  pXp += n;
  while (pXp >= xpNeed()) {
    pXp -= xpNeed();
    pLvl++;
    pPts++;
    char b[64];
    snprintf(b, sizeof b, "Lên cấp %d! +1 điểm kỹ năng", pLvl);
    setMsg(b);
  }
}

int xpFor(uint8_t t) {
  switch (t) {
    case E_PIG: return 2; case E_ZOMBIE: return 5; case E_SKEL: return 5; case E_ENDER: return 12;
    case E_HUSK: case E_STRAY: case E_SPIDER: return 5; case E_CAVE_SPIDER: case E_CREEPER: return 6;
    case E_WITCH: return 7; case E_GUARDIAN: return 9; case E_PHANTOM: return 8;
    case E_PIGMAN: return 8; case E_BLAZE: return 10; case E_DRAGON: return 150; case E_SLIME: return 3;
    case E_DEMONEYE: return 4; case E_EATER: return 5; case E_BAT: return 2; case E_DROWNED: return 6;
    case E_FISH: return 1; case E_KSLIME: return 60; case E_EOC: return 80; case E_SKELETRON: return 100;
  }
  return 0;
}


void skillKey(char lg) {
  if (lg == '2') { if (skillCur > 0) skillCur--; }
  else if (lg == '8') { if (skillCur < 7) skillCur++; }
  else if (lg == '5') {
    if (pPts > 0 && skl[skillCur] < SK_MAX[skillCur]) { skl[skillCur]++; pPts--; setMsg("Đã học kỹ năng!"); }
  } else if (lg == 'B' || lg == 'C' || lg == 'D' || lg == 'A') { hudDirty = true; gstate = M_PLAY; tft.fillScreen(K_BLACK); return; }
  skillDraw();
}

// ---------- KY NANG CHU DONG ----------
void doDash() {
  float bx = px, by = py;
  for (float d = 0.4f; d <= 4.6f; d += 0.4f) {
    float nx = px + cosf(yaw) * d, ny = py + sinf(yaw) * d;
    if (collides(nx, ny, pz)) break;
    bx = nx; by = ny;
  }
  px = bx; py = by;
  invul = fmaxf(invul, 0.4f);
  pAmp = 1.0f;
  dashCd = 3.0f;
}

void doSpin() {
  for (int i = 0; i < MAXE; i++) {
    Ent& e = ents[i];
    if (!e.alive || e.type == E_VILLAGER) continue;
    float dx = e.x - px, dy = e.y - py;
    if (dx * dx + dy * dy < 3.4f * 3.4f && fabsf(e.z - pz) < 2.2f) hurtEnt(i, weaponDmg() + 3);
  }
  swingT = 0.3f;
  spinCd = 5.0f;
  setMsg("Xoay kiếm!");
}

void comboKey(char lg) {
  static uint32_t t2 = 0, t0 = 0;
  uint32_t now = millis();
  if (deadUntil) return;
  if (lg == '2') { if (now - t2 < 260 && skl[6] > 0 && dashCd <= 0) doDash(); t2 = now; }
  if (lg == '0') { if (now - t0 < 260 && skl[7] > 0 && spinCd <= 0) doSpin(); t0 = now; }
}

// ---------- VU KHI ----------
bool isGun(int id) { return id >= I_PISTOL && id <= I_RAYGUN; }
int gunAmmoType(int id) { return id == I_RAYGUN ? I_CELL : I_AMMO; }
int gunMagCapacity(int id) {
  switch (id) {
    case I_PISTOL: return 12;
    case I_RIFLE: return 30;
    case I_SHOTGUN: return 6;
    case I_RAYGUN: return 20;
    default: return 0;
  }
}
float gunReloadDuration(int id) {
  switch (id) {
    case I_RIFLE: return 1.15f;
    case I_SHOTGUN: return 1.35f;
    case I_RAYGUN: return 1.25f;
    default: return 0.95f;
  }
}
void loadGunMags() {
  for (int i = 0; i < 4; i++) {
    int id = I_PISTOL + i;
    int ammo = gunAmmoType(id);
    int capacity = gunMagCapacity(id);
    if (!creative && cnt[id] == 0) { gunMag[i] = 0; continue; }
    int loaded = creative ? capacity : imin(capacity, (int)cnt[ammo]);
    gunMag[i] = loaded;
    if (!creative) cnt[ammo] -= loaded;
  }
}
void stashGunMags() {
  for (int i = 0; i < 4; i++) {
    int ammo = gunAmmoType(I_PISTOL + i);
    int total = (int)cnt[ammo] + gunMag[i];
    cnt[ammo] = (uint8_t)(total > 99 ? 99 : total);
    gunMag[i] = 0;
  }
}
void startGunReload() {
  if (!isGun(selItem) || gunReloadT > 0 || deadUntil) return;
  int gi = selItem - I_PISTOL;
  int capacity = gunMagCapacity(selItem);
  int ammo = gunAmmoType(selItem);
  if (gunMag[gi] >= capacity) { setMsg("Băng đạn đã đầy"); return; }
  if (!creative && cnt[ammo] == 0) { setMsg("Không còn đạn dự trữ"); return; }
  gunReloadId = selItem;
  gunReloadT = gunReloadDuration(selItem);
  gunCd = fmaxf(gunCd, gunReloadT);
  scopeOn = false;
}
void finishGunReload(int id) {
  if (!isGun(id)) return;
  int gi = id - I_PISTOL;
  int needed = gunMagCapacity(id) - gunMag[gi];
  if (creative) { gunMag[gi] += needed; return; }
  int ammo = gunAmmoType(id);
  int loaded = imin(needed, (int)cnt[ammo]);
  gunMag[gi] += loaded;
  cnt[ammo] -= loaded;
  hudDirty = true;
  if (loaded == 0) setMsg("Không còn đạn dự trữ");
}
int weaponDmg() {
  int d;
  if (selItem == I_FIRESW) d = 8;
  else if (selItem == I_ENDSW) d = 9;
  else d = swordDmg();
  return d + skl[0];
}

void hurtEnt(int idx, int dmg) {
  Ent& e = ents[idx];
  e.hp -= dmg;
  e.hurt = 0.25f;
  float dx = e.x - px, dy = e.y - py, d = sqrtf(dx * dx + dy * dy) + 0.001f;
  if (!isBoss(e.type)) { e.vx += dx / d * 3.0f; e.vy += dy / d * 3.0f; }
  if (e.type == E_PIGMAN) e.flag = 1;
  if (e.type == E_ENDER) e.flag = 1;
  if (e.hp <= 0) killEnt(e);
}

void addTracer(float x0, float y0, float z0, float x1, float y1, float z1, uint16_t col) {
  for (int i = 0; i < 8; i++)
    if (trc[i].life <= 0) {
      trc[i].a.x = x0; trc[i].a.y = y0; trc[i].a.z = z0;
      trc[i].b.x = x1; trc[i].b.y = y1; trc[i].b.z = z1;
      trc[i].life = 0.1f; trc[i].col = col;
      return;
    }
}

void drawTracers() {
  for (int i = 0; i < 8; i++) if (trc[i].life > 0) line3D(trc[i].a, trc[i].b, trc[i].col);
}

// ban 1 tia (hitscan)
void gunShoot(float dx, float dy, float dz, float range, int dmg, bool pierce, uint16_t col) {
  float ox = px, oy = py, oz = pz + EYE - 0.1f;
  uint32_t hitMask = 0;
  float tEnd = range;
  bool stop = false;
  for (float t = 0.4f; t <= range && !stop; t += 0.2f) {
    float x = ox + dx * t, y = oy + dy * t, z = oz + dz * t;
    uint8_t block = getB((int)floorf(x), (int)floorf(y), (int)floorf(z));
    if (block != 255 && solidB(block)) { tEnd = t; break; }
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      if (!e.alive || (hitMask & (1u << i))) continue;
      float hw = entHW(e) + 0.08f;
      if (fabsf(x - e.x) < hw && fabsf(y - e.y) < hw && z > e.z - 0.05f && z < e.z + entH(e) + 0.05f) {
        hitMask |= (1u << i);
        hurtEnt(i, dmg);
        hitMark = 0.2f;
        if (!pierce) { tEnd = t; stop = true; break; }
      }
    }
  }
  float rx = sinf(yaw), ry = -cosf(yaw);
  addTracer(px + cosf(yaw) * 0.5f + rx * 0.3f, py + sinf(yaw) * 0.5f + ry * 0.3f, pz + 1.1f,
            ox + dx * tEnd, oy + dy * tEnd, oz + dz * tEnd, col);
}

void fireGun() {
  if (gunCd > 0 || gunReloadT > 0 || deadUntil) return;
  int id = selItem;
  int gi = id - I_PISTOL, ammo = gunAmmoType(id);
  if (!creative && gunMag[gi] <= 0) {
    if (cnt[ammo] > 0) { setMsg("Băng rỗng - đang nạp"); startGunReload(); }
    else setMsg(id == I_RAYGUN ? "Hết pin năng lượng!" : "Hết đạn!");
    return;
  }
  if (!creative) { gunMag[gi]--; hudDirty = true; }
  float cd = 0.35f, range = 60, spread = 0;
  int dmg = 4, pellets = 1;
  bool pierce = false;
  uint16_t col = C565(255, 220, 110);
  switch (id) {
    case I_PISTOL: col = C565(255, 235, 125); break;
    case I_RIFLE: cd = 0.16f; range = 100; dmg = 6; spread = scopeOn ? 0.0015f : 0.006f; col = C565(255, 170, 55); break;
    case I_SHOTGUN: cd = 0.9f; range = 13; dmg = 3; pellets = 6; spread = 0.09f; col = C565(255, 190, 90); break;
    case I_RAYGUN: cd = 0.5f; range = 80; dmg = 9; pierce = true; col = C565(80, 240, 255); break;
  }
  if (creative) gunMag[gi] = gunMagCapacity(id);
  dmg += (id == I_SHOTGUN) ? skl[1] / 2 : skl[1];
  gunCd = cd * (1.0f - 0.07f * skl[1]);
  gunKick = (id == I_SHOTGUN) ? 1.35f : (id == I_RIFLE ? 0.65f : (id == I_RAYGUN ? 0.8f : 1.0f));
  weaponFxId = id;
  weaponFxT = (id == I_RIFLE) ? 0.10f : (id == I_SHOTGUN ? 0.22f : 0.16f);
  trainShots++;
  pitch += (id == I_SHOTGUN) ? 0.06f : 0.025f;
  for (int p = 0; p < pellets; p++) {
    float sy = yaw + (random(-100, 101) / 100.0f) * spread, sp = pitch + (random(-100, 101) / 100.0f) * spread;
    float cp = cosf(sp);
    gunShoot(cosf(sy) * cp, sinf(sy) * cp, sinf(sp), range, dmg, pierce, col);
  }
}

void weaponSkill() {
  if (deadUntil || (selItem > 0 && weaponSkillCd[selItem] > 0) || gunReloadT > 0) return;
  if (isGun(selItem)) {
    int id = selItem, gi = id - I_PISTOL;
    int shots = 1, dmg = 12;
    float range = 75.0f, spread = 0, cooldown = 4.0f;
    bool pierce = false;
    uint16_t col = C565(255, 240, 120);
    switch (id) {
      case I_PISTOL:
        range = 100; dmg = 15; cooldown = 4.0f; col = C565(255, 245, 160);
        break;
      case I_RIFLE:
        shots = 3; dmg = 9; range = 110; spread = 0.004f; cooldown = 5.0f;
        col = C565(255, 150, 45);
        break;
      case I_SHOTGUN:
        shots = 6; dmg = 6; range = 18; spread = 0.13f; cooldown = 5.5f;
        col = C565(255, 105, 35);
        break;
      case I_RAYGUN:
        shots = 3; dmg = 15; range = 120; pierce = true; cooldown = 6.0f;
        col = C565(70, 235, 255);
        break;
    }
    if (!creative && gunMag[gi] < shots) {
      setMsg("Không đủ đạn cho kỹ năng");
      return;
    }
    if (!creative) {
      gunMag[gi] -= shots;
      hudDirty = true;
    } else gunMag[gi] = gunMagCapacity(id);
    const int pellets = (id == I_SHOTGUN) ? shots : 1;
    for (int p = 0; p < pellets; p++) {
      float sy = yaw + (random(-100, 101) / 100.0f) * spread;
      float sp = pitch + (random(-100, 101) / 100.0f) * spread;
      float cp = cosf(sp);
      gunShoot(cosf(sy) * cp, sinf(sy) * cp, sinf(sp), range, dmg, pierce, col);
    }
    if (id == I_RIFLE) {
      for (int p = 1; p < shots; p++) {
        float sy = yaw + (p == 1 ? -0.012f : 0.012f);
        float cp = cosf(pitch);
        gunShoot(cosf(sy) * cp, sinf(sy) * cp, sinf(pitch), range, dmg, false, col);
      }
    }
    gunCd = (id == I_SHOTGUN) ? 0.95f : 0.42f;
    gunKick = (id == I_SHOTGUN) ? 1.5f : 1.25f;
    pitch = fmaxf(-1.2f, pitch - ((id == I_SHOTGUN) ? 0.10f : 0.035f));
    weaponSkillCd[selItem] = cooldown;
    weaponFxId = id;
    weaponFxT = 0.42f;
    setMsg(id == I_PISTOL ? "Kỹ năng: Quickdraw" :
           id == I_RIFLE ? "Kỹ năng: Burst x3" :
           id == I_SHOTGUN ? "Kỹ năng: Pháo kích" : "Kỹ năng: Tia xuyên phá");
    return;
  }

  const float fx = cosf(yaw), fy = sinf(yaw);
  int hitCount = 0;
  float cooldown = 4.5f;
  if (selItem == I_SWORD) {
    cooldown = 4.0f;
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float dx = e.x - px, dy = e.y - py;
      if (e.alive && e.type != E_VILLAGER && dx * dx + dy * dy < 3.0f * 3.0f &&
          fabsf(e.z - pz) < 2.0f) { hurtEnt(i, 8); hitCount++; }
    }
    setMsg("Kiếm gỗ: Quét vòng");
  } else if (selItem == I_SWORD + 1) {
    cooldown = 4.5f;
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float dx = e.x - px, dy = e.y - py, d = sqrtf(dx * dx + dy * dy);
      float dot = (d > 0.01f) ? (dx * fx + dy * fy) / d : 1.0f;
      if (e.alive && e.type != E_VILLAGER && d < 5.0f && dot > 0.45f &&
          fabsf(e.z - pz) < 2.0f) { hurtEnt(i, 10); hitCount++; }
    }
    setMsg("Kiếm đá: Sóng chấn");
  } else if (selItem == I_SWORD + 2) {
    cooldown = 5.0f;
    invul = fmaxf(invul, 1.2f);
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float dx = e.x - px, dy = e.y - py;
      if (e.alive && e.type != E_VILLAGER && dx * dx + dy * dy < 3.4f * 3.4f &&
          fabsf(e.z - pz) < 2.2f) { hurtEnt(i, 9); hitCount++; }
    }
    setMsg("Kiếm sắt: Đỡ phản công");
  } else if (selItem == I_SWORD + 3) {
    cooldown = 5.5f;
    float ox = px, oy = py, nx = px, ny = py;
    for (float d = 0.25f; d <= 4.0f; d += 0.25f) {
      float tx = ox + fx * d, ty = oy + fy * d;
      if (collides(tx, ty, pz)) break;
      nx = tx; ny = ty;
    }
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float along = (e.x - ox) * fx + (e.y - oy) * fy;
      float side = fabsf((e.x - ox) * fy - (e.y - oy) * fx);
      if (e.alive && e.type != E_VILLAGER && along > 0 && along < 4.5f && side < 0.9f &&
          fabsf(e.z - pz) < 2.0f) { hurtEnt(i, 13); hitCount++; }
    }
    px = nx; py = ny;
    setMsg("Kiếm kim cương: Lướt chém");
  } else if (selItem == I_FIRESW) {
    cooldown = 5.0f;
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float dx = e.x - px, dy = e.y - py, d = sqrtf(dx * dx + dy * dy);
      float dot = (d > 0.01f) ? (dx * fx + dy * fy) / d : 1.0f;
      if (e.alive && e.type != E_VILLAGER && d < 4.8f && dot > 0.2f &&
          fabsf(e.z - pz) < 2.2f) { hurtEnt(i, 11); e.burn = 4.0f; hitCount++; }
    }
    setMsg("Kiếm lửa: Hơi thở rồng");
  } else if (selItem == I_ENDSW) {
    cooldown = 6.0f;
    float ox = px, oy = py, nx = px, ny = py;
    for (float d = 0.3f; d <= 5.0f; d += 0.3f) {
      float tx = ox + fx * d, ty = oy + fy * d;
      if (collides(tx, ty, pz)) break;
      nx = tx; ny = ty;
    }
    px = nx; py = ny;
    hp = imin(20, hp + 3);
    hudDirty = true;
    for (int i = 0; i < MAXE; i++) {
      Ent& e = ents[i];
      float dx = e.x - px, dy = e.y - py;
      if (e.alive && e.type != E_VILLAGER && dx * dx + dy * dy < 3.2f * 3.2f &&
          fabsf(e.z - pz) < 2.2f) { hurtEnt(i, 14); hitCount++; }
    }
    setMsg("Kiếm End: Dịch chuyển");
  } else {
    setMsg("Vũ khí này chưa có kỹ năng");
    return;
  }
  swingT = 0.42f;
  weaponSkillCd[selItem] = cooldown;
  weaponFxId = selItem;
  weaponFxT = 0.48f;
  if (hitCount) hitMark = 0.28f;
}

void gunUpdate(float dt) {
  gunCd = fmaxf(0, gunCd - dt);
  gunKick = fmaxf(0, gunKick - dt * 6.0f);
  if (gunReloadT > 0) {
    gunReloadT = fmaxf(0, gunReloadT - dt);
    if (gunReloadT == 0) {
      finishGunReload(gunReloadId);
      gunReloadId = -1;
    }
  }
  for (int i = 0; i < NITEM; i++) weaponSkillCd[i] = fmaxf(0, weaponSkillCd[i] - dt);
  weaponFxT = fmaxf(0, weaponFxT - dt);
  hitMark = fmaxf(0, hitMark - dt);
  dashCd = fmaxf(0, dashCd - dt);
  spinCd = fmaxf(0, spinCd - dt);
  for (int i = 0; i < 8; i++) if (trc[i].life > 0) trc[i].life -= dt;
}

void drawWeaponFx() {
  if (weaponFxT <= 0) return;
  float phase = constrain(1.0f - weaponFxT / 0.48f, 0.0f, 1.0f);
  float cp = cosf(pitch), sp = sinf(pitch);
  float fx = cosf(yaw) * cp, fy = sinf(yaw) * cp, fz = sp;
  float rx = -sinf(yaw), ry = cosf(yaw);
  float ux = -cosf(yaw) * sp, uy = -sinf(yaw) * sp, uz = cp;
  V3 origin = {px + fx * 0.65f + rx * 0.24f, py + fy * 0.65f + ry * 0.24f, pz + 1.18f + fz * 0.65f - 0.12f};
  bool gunFx = weaponFxId >= I_PISTOL && weaponFxId <= I_RAYGUN;
  uint16_t color = C565(205, 220, 245);
  if (weaponFxId == I_PISTOL) color = C565(255, 230, 120);
  else if (weaponFxId == I_RIFLE) color = C565(255, 155, 55);
  else if (weaponFxId == I_SHOTGUN || weaponFxId == I_FIRESW) color = C565(255, 115, 45);
  else if (weaponFxId == I_RAYGUN) color = C565(65, 235, 255);
  else if (weaponFxId == I_SWORD) color = C565(150, 210, 105);
  else if (weaponFxId == I_SWORD + 1) color = C565(165, 190, 210);
  else if (weaponFxId == I_SWORD + 2) color = C565(235, 240, 255);
  else if (weaponFxId == I_SWORD + 3) color = C565(90, 190, 255);
  else if (weaponFxId == I_ENDSW) color = C565(190, 80, 255);

  if (gunFx) {
    float spread = 0.12f + phase * 0.42f;
    float length = (weaponFxId == I_RAYGUN ? 5.5f : 1.35f) * (1.0f - phase * 0.45f);
    for (int i = -1; i <= 1; i++) {
      float side = spread * i;
      V3 a = origin;
      V3 b = {origin.x + fx * length + rx * side, origin.y + fy * length + ry * side,
              origin.z + fz * length + uz * side * 0.35f};
      line3D(a, b, color);
    }
    return;
  }

  float reach = 1.35f + phase * 0.8f;
  float radius = 0.55f + phase * 0.65f;
  V3 center = {px + fx * reach, py + fy * reach, pz + 1.0f + fz * reach};
  V3 prev = {center.x - rx * radius, center.y - ry * radius, center.z - uz * radius};
  for (int i = 1; i <= 8; i++) {
    float a = 3.1415926f - (3.1415926f * i / 8.0f);
    V3 next = {center.x + rx * cosf(a) * radius,
               center.y + ry * cosf(a) * radius,
               center.z + uz * cosf(a) * radius + sinf(a) * radius * 0.3f};
    line3D(prev, next, color);
    if (weaponFxId == I_FIRESW || weaponFxId == I_ENDSW) {
      V3 branch = {next.x + fx * 0.18f, next.y + fy * 0.18f, next.z + 0.12f};
      line3D(next, branch, weaponFxId == I_FIRESW ? K_YELLOW : C565(220, 155, 255));
    }
    prev = next;
  }
}

// thanh XP, cap, tam ngam, dau hieu trung dan
void drawHudExtra() {
  if (trainMode) drawTrainHud();
  int need = xpNeed();
  view->fillRect(VW / 2 - 91, VH - 5, 182, 4, K_BLACK);
  view->fillRect(VW / 2 - 90, VH - 4, (int)(180.0f * pXp / need), 2, C565(110, 230, 60));
  char b[32];
  snprintf(b, sizeof b, "Lv %d", pLvl);
  uText(100, VH - 12, b, C565(150, 255, 90), 1);
  if (pPts > 0) { snprintf(b, sizeof b, "Kỹ năng +%d (Kho đồ)", pPts); uText(100, VH - 38, b, K_YELLOW, 1); }
  if (isGun(selItem) && scopeOn && camMode == 2) {
    uint16_t ring = C565(18, 22, 30);
    for (int r = 84; r <= 87; r++) view->drawCircle(VW / 2, (int)CYs, r, ring);
    view->drawFastHLine(VW / 2 - 84, (int)CYs, 168, C565(80, 90, 100));
    view->drawFastVLine(VW / 2, (int)CYs - 84, 168, C565(80, 90, 100));
    view->fillCircle(VW / 2, (int)CYs, 2, K_RED);
    uTextC(VW / 2, 20, "SCOPE 2.2x", K_YELLOW, 1);
  } else if (isGun(selItem)) {
    int cx = VW / 2, cy = (int)CYs;
    view->drawFastHLine(cx - 7, cy, 5, K_WHITE); view->drawFastHLine(cx + 3, cy, 5, K_WHITE);
    view->drawFastVLine(cx, cy - 7, 5, K_WHITE); view->drawFastVLine(cx, cy + 3, 5, K_WHITE);
  }
  if (hitMark > 0) {
    int cx = VW / 2, cy = (int)CYs;
    view->drawLine(cx - 6, cy - 6, cx - 3, cy - 3, K_RED); view->drawLine(cx + 6, cy - 6, cx + 3, cy - 3, K_RED);
    view->drawLine(cx - 6, cy + 6, cx - 3, cy + 3, K_RED); view->drawLine(cx + 6, cy + 6, cx + 3, cy + 3, K_RED);
  }
  if (isGun(selItem)) {
    int gi = selItem - I_PISTOL;
    int ammo = (selItem == I_RAYGUN) ? I_CELL : I_AMMO;
    char ammoText[32];
    snprintf(ammoText, sizeof ammoText, "%02d / %02d", gunMag[gi], creative ? 99 : (int)cnt[ammo]);
    view->fillRoundRect(208, 33, 104, 27, 4, C565(12, 16, 22));
    view->drawRoundRect(208, 33, 104, 27, 4, gunMag[gi] ? C565(110, 150, 100) : K_RED);
    uText(213, 37, ammoText, gunMag[gi] ? K_WHITE : K_RED, 1);
    int cap = gunMagCapacity(selItem);
    view->fillRect(213, 51, 94, 4, C565(55, 60, 68));
    int fill = cap > 0 ? 94 * gunMag[gi] / cap : 0;
    if (fill > 0) view->fillRect(213, 51, fill, 4, gunMag[gi] > 2 ? C565(90, 220, 80) : K_RED);
    if (gunReloadT > 0) {
      int elapsed = (int)((1.0f - gunReloadT / gunReloadDuration(gunReloadId)) * 100.0f);
      snprintf(ammoText, sizeof ammoText, "NẠP %d%%", constrain(elapsed, 0, 100));
      uText(213, 60, ammoText, K_YELLOW, 1);
    }
  }
}

void drawGunPoly(const float* x, const float* y, int n, uint16_t face, uint16_t edge) {
  fillPoly(x, y, n, face);
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    view->drawLine((int)x[i], (int)y[i], (int)x[j], (int)y[j], edge);
  }
}

void drawWeaponModel(int id, int x, int y) {
  float progress = gunReloadT > 0 ? 1.0f - gunReloadT / gunReloadDuration(gunReloadId) : 0.0f;
  int drop = gunReloadT > 0 ? (int)(7.0f * sinf(progress * 3.14159f)) : 0;
  y += drop;
  const uint16_t metal = C565(82, 91, 104), light = C565(150, 164, 178);
  const uint16_t dark = C565(32, 38, 48), black = C565(12, 16, 22);
  const uint16_t grip = C565(100, 67, 45), gripHi = C565(150, 105, 68);
  if (id == I_PISTOL) {
    float sx[] = {x + 8.f, x + 36.f, x + 48.f, x + 83.f, x + 91.f, x + 42.f, x + 30.f, x + 10.f};
    float sy[] = {y + 28.f, y + 23.f, y + 28.f, y + 29.f, y + 36.f, y + 40.f, y + 35.f, y + 36.f};
    drawGunPoly(sx, sy, 8, metal, black);
    view->fillRect(x + 28, y + 25, 30, 3, light);
    view->fillRect(x + 68, y + 31, 18, 3, dark);
    float gx[] = {x + 37.f, x + 56.f, x + 52.f, x + 44.f, x + 34.f};
    float gy[] = {y + 37.f, y + 35.f, y + 59.f, y + 64.f, y + 45.f};
    drawGunPoly(gx, gy, 5, grip, black);
    view->drawFastVLine(x + 42, y + 43, 13, gripHi);
    view->fillRect(x + 8, y + 39, 20, 6, dark);
  } else if (id == I_RIFLE) {
    float sx[] = {x + 3.f, x + 35.f, x + 48.f, x + 88.f, x + 112.f, x + 125.f, x + 124.f, x + 82.f, x + 73.f, x + 40.f, x + 30.f, x + 4.f};
    float sy[] = {y + 30.f, y + 24.f, y + 27.f, y + 26.f, y + 28.f, y + 31.f, y + 37.f, y + 39.f, y + 45.f, y + 43.f, y + 39.f, y + 39.f};
    drawGunPoly(sx, sy, 12, metal, black);
    view->fillRect(x + 54, y + 28, 54, 3, light);
    view->fillRect(x + 102, y + 33, 22, 3, dark);
    float stockX[] = {x + 4.f, x + 31.f, x + 36.f, x + 31.f, x + 3.f};
    float stockY[] = {y + 30.f, y + 28.f, y + 43.f, y + 47.f, y + 40.f};
    drawGunPoly(stockX, stockY, 5, grip, black);
    float gripX[] = {x + 43.f, x + 61.f, x + 56.f, x + 48.f, x + 39.f};
    float gripY[] = {y + 40.f, y + 38.f, y + 63.f, y + 68.f, y + 47.f};
    drawGunPoly(gripX, gripY, 5, grip, black);
    float magX[] = {x + 65.f, x + 79.f, x + 77.f, x + 68.f};
    float magY[] = {y + 40.f, y + 39.f, y + 62.f + drop, y + 64.f + drop};
    drawGunPoly(magX, magY, 4, dark, black);
    view->fillRect(x + 46, y + 13, 30, 9, dark);
    view->fillRect(x + 50, y + 10, 22, 4, metal);
    view->drawFastHLine(x + 51, y + 15, 20, light);
    view->fillRect(x + 58, y + 19, 5, 6, black);
    view->fillRect(x + 87, y + 20, 5, 7, dark);
  } else if (id == I_SHOTGUN) {
    float sx[] = {x + 2.f, x + 38.f, x + 49.f, x + 116.f, x + 124.f, x + 122.f, x + 47.f, x + 38.f, x + 4.f};
    float sy[] = {y + 29.f, y + 27.f, y + 28.f, y + 27.f, y + 31.f, y + 40.f, y + 40.f, y + 44.f, y + 39.f};
    drawGunPoly(sx, sy, 9, metal, black);
    view->fillRect(x + 47, y + 29, 68, 3, light);
    view->fillRect(x + 47, y + 36, 68, 3, dark);
    view->fillRect(x + 116, y + 29, 8, 3, black);
    view->fillRect(x + 116, y + 36, 8, 3, black);
    float stockX[] = {x + 4.f, x + 34.f, x + 39.f, x + 35.f, x + 4.f};
    float stockY[] = {y + 29.f, y + 28.f, y + 43.f, y + 47.f, y + 39.f};
    drawGunPoly(stockX, stockY, 5, grip, black);
    float gripX[] = {x + 47.f, x + 63.f, x + 58.f, x + 49.f, x + 42.f};
    float gripY[] = {y + 40.f, y + 39.f, y + 62.f, y + 66.f, y + 47.f};
    drawGunPoly(gripX, gripY, 5, grip, black);
    view->fillRect(x + 77, y + 38, 15, 8, grip);
  } else {
    uint16_t energy = C565(40, 210, 255), glow = C565(120, 245, 255);
    float sx[] = {x + 5.f, x + 34.f, x + 44.f, x + 82.f, x + 104.f, x + 118.f, x + 114.f, x + 80.f, x + 70.f, x + 40.f, x + 29.f, x + 7.f};
    float sy[] = {y + 31.f, y + 25.f, y + 29.f, y + 24.f, y + 27.f, y + 32.f, y + 40.f, y + 43.f, y + 49.f, y + 43.f, y + 40.f, y + 39.f};
    drawGunPoly(sx, sy, 12, C565(55, 70, 88), black);
    view->fillRoundRect(x + 43, y + 29, 42, 11, 3, energy);
    view->drawFastHLine(x + 48, y + 31, 31, glow);
    view->fillRect(x + 87, y + 31, 24, 5, C565(100, 120, 135));
    view->fillCircle(x + 111, y + 34, 5, glow);
    float gx[] = {x + 41.f, x + 59.f, x + 54.f, x + 46.f, x + 37.f};
    float gy[] = {y + 41.f, y + 40.f, y + 63.f, y + 67.f, y + 48.f};
    drawGunPoly(gx, gy, 5, grip, black);
    view->fillRect(x + 60, y + 15, 24, 7, dark);
    view->fillCircle(x + 72, y + 18, 4, energy);
  }
  if (gunReloadT > 0 && progress > 0.20f && progress < 0.72f) {
    view->fillRect(x + 64, y + 54, 12, 18, dark);
    view->drawRect(x + 64, y + 54, 12, 18, light);
  }
}

void drawGunWorldModel() {
  if (!isGun(selItem) || camMode != 2 || scopeOn) return;
  static const uint8_t steel[3] = {82, 91, 104}, steelHi[3] = {155, 168, 182};
  static const uint8_t dark[3] = {30, 36, 45}, wood[3] = {110, 75, 48};
  static const uint8_t skin[3] = {222, 170, 130}, energy[3] = {45, 205, 250};
  float phase = gunReloadT > 0 ? 1.0f - gunReloadT / gunReloadDuration(gunReloadId) : 0.0f;
  float reloadDrop = gunReloadT > 0 ? 0.16f * sinf(phase * 3.14159f) : 0.0f;
  float recoil = gunKick * 0.08f;
  float base = pz + EYE - 0.48f - reloadDrop - recoil;
  float back = 0.62f - recoil;

  drawBox(px, py, yaw, back + 0.10f, 0.40f, 0.12f, 0.14f,
          base + 0.02f, base + 0.17f, skin, 0, false);
  drawBox(px, py, yaw, back + 0.26f, -0.12f, 0.12f, 0.14f,
          base + 0.01f, base + 0.16f, skin, 0, false);

  if (selItem == I_PISTOL) {
    drawBox(px, py, yaw, back + 0.20f, 0.18f, 0.12f, 0.23f, base + 0.18f, base + 0.39f, steel, 0, false);
    drawBox(px, py, yaw, back + 0.53f, 0.18f, 0.055f, 0.24f, base + 0.29f, base + 0.35f, steelHi, 0, false);
    drawBox(px, py, yaw, back + 0.08f, 0.18f, 0.09f, 0.09f, base - 0.12f, base + 0.20f, wood, 0, false);
  } else if (selItem == I_RIFLE) {
    drawBox(px, py, yaw, back + 0.17f, 0.18f, 0.17f, 0.32f, base + 0.18f, base + 0.39f, steel, 0, false);
    drawBox(px, py, yaw, back + 0.61f, 0.18f, 0.075f, 0.49f, base + 0.29f, base + 0.37f, steelHi, 0, false);
    drawBox(px, py, yaw, back - 0.12f, 0.18f, 0.10f, 0.22f, base + 0.17f, base + 0.36f, wood, 0, false);
    drawBox(px, py, yaw, back + 0.18f, 0.18f, 0.10f, 0.10f, base - 0.14f, base + 0.19f, wood, 0, false);
    if (gunReloadT > 0 && phase > 0.20f && phase < 0.72f)
      drawBox(px, py, yaw, back + 0.20f, 0.18f, 0.07f, 0.09f, base - 0.39f, base - 0.15f, dark, 0, false);
    else
      drawBox(px, py, yaw, back + 0.23f, 0.18f, 0.07f, 0.09f, base - 0.22f, base + 0.18f, dark, 0, false);
    drawBox(px, py, yaw, back + 0.13f, 0.18f, 0.07f, 0.14f, base + 0.42f, base + 0.50f, dark, 0, false);
    drawBox(px, py, yaw, back + 0.14f, 0.18f, 0.045f, 0.09f, base + 0.50f, base + 0.56f, steelHi, 0, false);
  } else if (selItem == I_SHOTGUN) {
    drawBox(px, py, yaw, back + 0.14f, 0.18f, 0.16f, 0.31f, base + 0.17f, base + 0.34f, wood, 0, false);
    for (int side = -1; side <= 1; side += 2)
      drawBox(px, py, yaw, back + 0.66f, 0.18f + side * 0.075f, 0.055f, 0.50f,
              base + 0.30f, base + 0.37f, steelHi, 0, false);
    drawBox(px, py, yaw, back + 0.20f, 0.18f, 0.10f, 0.11f, base - 0.13f, base + 0.19f, wood, 0, false);
    drawBox(px, py, yaw, back + 0.36f, 0.18f, 0.13f, 0.15f, base + 0.16f, base + 0.34f, steel, 0, false);
  } else {
    drawBox(px, py, yaw, back + 0.20f, 0.18f, 0.17f, 0.34f, base + 0.17f, base + 0.43f, steel, 0, false);
    drawBox(px, py, yaw, back + 0.60f, 0.18f, 0.10f, 0.42f, base + 0.28f, base + 0.41f, energy, 0, true);
    drawBox(px, py, yaw, back + 0.83f, 0.18f, 0.12f, 0.12f, base + 0.25f, base + 0.44f, energy, 0, true);
    drawBox(px, py, yaw, back + 0.14f, 0.18f, 0.10f, 0.10f, base - 0.14f, base + 0.18f, dark, 0, false);
    drawBox(px, py, yaw, back + 0.18f, 0.18f, 0.09f, 0.12f, base + 0.44f, base + 0.51f, dark, 0, false);
  }
  if (gunKick > 0.65f) {
    uint8_t flash[3] = {255, 205, 80};
    drawBox(px, py, yaw, back + 1.12f, 0.18f, 0.10f, 0.11f,
            base + 0.28f, base + 0.43f, flash, 0, true);
  }
}

// ======================================================================
//   V5: SHADER - troi (mat troi/mat trang/sao/may), anh sang huong,
//       dither, vignette, bloom, color grading, song nuoc, retro
// ======================================================================
void loadCfg() {
  if (!fsOk || !LittleFS.exists("/cfg.bin")) return;
  File f = LittleFS.open("/cfg.bin", "r");
  if (!f) return;
  int v = f.read(), t = f.read();
  f.close();
  if (v >= 0 && v <= 3) shaderMode = v;
  tutDone = (t == 1);
}
void saveCfg() {
  File f = LittleFS.open("/cfg.bin", "w");
  if (!f) return;
  f.write((uint8_t)shaderMode);
  f.write((uint8_t)(tutDone ? 1 : 0));
  f.close();
}

float cl01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }

uint16_t mix565(uint16_t a, uint16_t b, int t) {      // t = 0..256: trong so cua b
  int ar = (a >> 11) & 31, ag = (a >> 5) & 63, ab = a & 31;
  int br = (b >> 11) & 31, bg = (b >> 5) & 63, bb = b & 31;
  int r = ar + (((br - ar) * t) >> 8), g = ag + (((bg - ag) * t) >> 8), bl = ab + (((bb - ab) * t) >> 8);
  return (uint16_t)((r << 11) | (g << 5) | bl);
}

void sunDir(float& lx, float& ly, float& lz) {
  float th = 6.2831853f * fmodf(worldTime, DAYLEN) / DAYLEN;
  lx = cosf(th); ly = 0.35f; lz = sinf(th);
  float inv = 1.0f / sqrtf(lx * lx + ly * ly + lz * lz);
  lx *= inv; ly *= inv; lz *= inv;
}

// anh sang huong: do sang tung mat khoi theo vi tri mat troi / mat trang
void updateShade() {
  static const float N[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
  if (shaderMode == 0 || curDim != 0) { for (int f = 0; f < 6; f++) FSH[f] = FSHADE[f]; return; }
  float lx, ly, lz;
  sunDir(lx, ly, lz);
  float strength = 1.0f;
  if (lz < 0) { lx = -lx; ly = -ly; lz = -lz; strength = 0.3f; }       // anh trang
  strength *= (1.0f - 0.7f * wxLevel);                                    // troi u am: it do bong
  for (int f = 0; f < 6; f++) {
    float d = N[f][0] * lx + N[f][1] * ly + N[f][2] * lz;
    if (d < 0) d = 0;
    FSH[f] = 0.52f + 0.48f * d * strength + 0.12f * (1.0f - strength) * (f == 4 ? 1.0f : 0.5f);
  }
  if (FSH[5] > 0.5f) FSH[5] = 0.5f;
}

bool projDir(float dx, float dy, float dz, float& sx, float& sy) {
  V3 c = toCam(camX + dx, camY + dy, camZ + dz);
  if (c.z < 0.5f) return false;
  sx = CXs + focalNow() * c.x / c.z;
  sy = CYs - focalNow() * c.y / c.z;
  return true;
}

void drawVoxelOrb(float x, float y, float z, float radius, const uint8_t* color, bool bloodMoon) {
  static const float layerScale[5] = {0.52f, 0.84f, 1.0f, 0.84f, 0.52f};
  for (int layer = 0; layer < 5; layer++) {
    float half = radius * layerScale[layer];
    float z0 = z + (layer - 2) * radius * 0.38f;
    drawBox(x, y, 0, 0, 0, half, half, z0, z0 + radius * 0.42f, color, 0, true);
  }
  if (bloodMoon) {
    static const uint8_t shadow[3] = {90, 20, 26};
    drawBox(x + radius * 0.30f, y - radius * 0.14f, 0, 0, 0, radius * 0.55f, radius * 0.76f,
            z - radius * 0.20f, z + radius * 0.34f, shadow, 0, false);
  } else {
    static const uint8_t highlight[3] = {255, 242, 205};
    drawBox(x - radius * 0.24f, y - radius * 0.18f, 0, 0, 0, radius * 0.20f, radius * 0.20f,
            z + radius * 0.16f, z + radius * 0.34f, highlight, 0, true);
  }
}

void drawVoxelCloud(float x, float y, float z, float width, const uint8_t* color) {
  float half = width * 0.5f;
  drawBox(x, y, 0, 0, 0, half, width * 0.19f, z, z + 1.15f, color, 0, false);
  float dx = x - camX, dy = y - camY;
  if (dx * dx + dy * dy < 55.0f * 55.0f) {
    drawBox(x - width * 0.26f, y + width * 0.06f, 0, 0, 0, width * 0.23f, width * 0.15f,
            z + 0.35f, z + 1.55f, color, 0, false);
    drawBox(x + width * 0.28f, y - width * 0.04f, 0, 0, 0, width * 0.21f, width * 0.16f,
            z + 0.25f, z + 1.42f, color, 0, false);
  }
}

// bau troi: sao, mat troi, mat trang, may
void drawSkyShader() {
  float lx, ly, lz;
  sunDir(lx, ly, lz);
  float cover = (curDim == 0) ? wxLevel : 0;
  float night = (curDim == 2) ? 1.0f : (curDim == 0 ? cl01((0.5f - dayB) / 0.3f) : 0.0f);
  if (night > 0.02f) {
    static float SD[72][3];
    static bool init = false;
    if (!init) {
      for (int i = 0; i < 72; i++) {
        float a = h2(i, 7, 99) * 6.2831853f, z = 0.04f + 0.96f * h2(i, 11, 99);
        float r = sqrtf(1.0f - z * z);
        SD[i][0] = cosf(a) * r; SD[i][1] = sinf(a) * r; SD[i][2] = z;
      }
      init = true;
    }
    for (int i = 0; i < 72; i++) {
      float sx, sy;
      if (!projDir(SD[i][0] * 100, SD[i][1] * 100, SD[i][2] * 100, sx, sy)) continue;
      if (sx < 1 || sy < 1 || sx >= VW - 2 || sy >= VH - 2) continue;
      float br = (0.35f + 0.65f * h2(i, 13, 99)) * night * (1.0f - cover * 0.9f) * (0.75f + 0.25f * sinf(millis() * 0.003f + i));
      if (br < 0.08f) continue;
      float v = 255.0f * br;
      uint16_t col = (curDim == 2) ? c565(v * 0.8f, v * 0.55f, v) : c565(v, v, v * 0.95f);
      view->drawPixel((int)sx, (int)sy, col);
      if (i % 5 == 0) { view->drawPixel((int)sx + 1, (int)sy, col); view->drawPixel((int)sx, (int)sy + 1, col); }
    }
  }
  if (curDim == 0 && cover < 0.85f) {
    static const uint8_t sunColor[3] = {255, 205, 120};
    static const uint8_t moonColor[3] = {205, 218, 245};
    static const uint8_t bloodColor[3] = {190, 48, 42};
    if (lz > -0.12f)
      drawVoxelOrb(camX + lx * 80, camY + ly * 80, camZ + lz * 80, 5.0f, sunColor, false);
    if (lz < 0.12f) {
      const uint8_t* moon = extremeWeather == EXT_BLOOD_MOON ? bloodColor : moonColor;
      drawVoxelOrb(camX - lx * 80, camY - ly * 80, camZ - lz * 80, 3.2f, moon,
                   extremeWeather == EXT_BLOOD_MOON);
    }
  }
  if (shaderMode >= 2 && curDim == 0) {                         // may troi
    const float CS = 26.0f;
    float wo = worldTime * 1.5f;
    int gx0 = (int)floorf((camX - wo) / CS), gy0 = (int)floorf(camY / CS);
    float thr = 0.38f + 0.40f * wxLevel;
    static const uint8_t cloudGray[3] = {175, 181, 190};
    static const uint8_t cloudDay[3] = {220, 226, 232};
    uint8_t cloudCol[3];
    float weatherShade = wxLevel * 0.65f;
    for (int c = 0; c < 3; c++) cloudCol[c] = (uint8_t)lf(cloudDay[c], cloudGray[c], weatherShade);
    for (int gx = gx0 - 4; gx <= gx0 + 4; gx++)
      for (int gy = gy0 - 4; gy <= gy0 + 4; gy++) {
        if (h2(gx, gy, gSeed + 120) >= thr) continue;
        float w = 10 + h2(gx, gy, gSeed + 121) * 14;
        float cx = gx * CS + h2(gx, gy, gSeed + 122) * CS + wo, cy = gy * CS + h2(gx, gy, gSeed + 123) * CS;
        V3 c = toCam(cx, cy, 36.0f);
        if (c.z < 2.0f || c.z > 130.0f) continue;
        drawVoxelCloud(cx, cy, 36.0f, w, cloudCol);
      }
  }
}

// ---------- hau ky (post-processing) tren khung hinh ----------
static uint16_t LR[32], LG[64], LB[32];

void buildGrade(int cfk) {
  float lx, ly, lz;
  sunDir(lx, ly, lz);
  float tr = 1, tg = 1, tb = 1;
  if (curDim == 0) {
    float dusk = expf(-(lz * lz) / (0.18f * 0.18f));
    tr += 0.16f * dusk; tg += 0.03f * dusk; tb -= 0.18f * dusk;
    float n = cl01(-lz * 2.5f);
    tr -= 0.16f * n; tg -= 0.06f * n; tb += 0.12f * n;
    tr *= 1 - 0.10f * wxLevel; tg *= 1 - 0.08f * wxLevel; tb *= 1 - 0.04f * wxLevel;
  } else if (curDim == 1) { tr = 1.10f; tg = 0.96f; tb = 0.86f; }
  else { tr = 0.95f; tg = 0.90f; tb = 1.12f; }
  if (cfk == 1) { tr *= 0.6f; tg *= 0.92f; tb *= 1.18f; }
  else if (cfk == 2) { tr *= 1.25f; tg *= 0.8f; tb *= 0.6f; }
  float contrast = (shaderMode == 3) ? 0.0f : 0.35f;
  for (int i = 0; i < 64; i++) {
    float v = i / 63.0f;
    float g = cl01(v * tg);
    g = lf(g, g * g * (3 - 2 * g), contrast);
    if (shaderMode == 3) g = floorf(g * 3.999f) / 3.0f;
    LG[i] = (uint16_t)(((int)(g * 63.0f + 0.5f)) << 5);
    if (i < 32) {
      float vr = i / 31.0f, r = cl01(vr * tr), b = cl01(vr * tb);
      r = lf(r, r * r * (3 - 2 * r), contrast);
      b = lf(b, b * b * (3 - 2 * b), contrast);
      if (shaderMode == 3) { r = floorf(r * 3.999f) / 3.0f; b = floorf(b * 3.999f) / 3.0f; }
      LR[i] = (uint16_t)(((int)(r * 31.0f + 0.5f)) << 11);
      LB[i] = (uint16_t)((int)(b * 31.0f + 0.5f));
    }
  }
}

static inline uint16_t scale565(uint16_t v, int f) {
  int r = ((v >> 11) * f) >> 8, g = (((v >> 5) & 63) * f) >> 8, b = ((v & 31) * f) >> 8;
  return (uint16_t)((r << 11) | (g << 5) | b);
}

void vignettePass() {
  static uint8_t VX[VW], VY[VH];
  static bool init = false;
  if (!init) {
    for (int x = 0; x < VW; x++) { float n = (x - 160) / 160.0f; VX[x] = (uint8_t)(255 * (1 - 0.20f * n * n)); }
    for (int y = 0; y < VH; y++) { float n = (y - 104) / 104.0f; VY[y] = (uint8_t)(255 * (1 - 0.20f * n * n)); }
    init = true;
  }
  uint16_t* buf = view->getBuffer();
  for (int y = 0; y < VH; y++) {
    uint16_t* r = buf + y * VW;
    int vy = VY[y];
    bool full = ((vy * VX[160]) >> 8) < 238;
    for (int seg = 0; seg < 2; seg++) {
      int xa = full ? 0 : (seg == 0 ? 0 : VW - 70);
      int xb = full ? VW : (seg == 0 ? 70 : VW);
      if (full && seg == 1) break;
      for (int x = xa; x < xb; x++) {
        int f = (vy * VX[x]) >> 8;
        if (f < 250) r[x] = scale565(r[x], f);
      }
    }
  }
}

static inline void addGlowPx(uint16_t* p, int ar, int ag, int ab) {
  uint16_t v = *p;
  int r = (v >> 11) + ar, g = ((v >> 5) & 63) + ag, b = (v & 31) + ab;
  if (r > 31) r = 31;
  if (g > 63) g = 63;
  if (b > 31) b = 31;
  *p = (uint16_t)((r << 11) | (g << 5) | b);
}

// bloom gia: diem sang (dung nham, glowstone, mat troi) toa sang quanh no
void bloomPass() {
  static const int8_t K[17][3] = {{0, 0, 6}, {-2, 0, 5}, {2, 0, 5}, {0, -2, 5}, {0, 2, 5}, {-2, -2, 4}, {2, -2, 4}, {-2, 2, 4}, {2, 2, 4},
                                  {-4, 0, 2}, {4, 0, 2}, {0, -4, 2}, {0, 4, 2}, {-4, -4, 1}, {4, -4, 1}, {-4, 4, 1}, {4, 4, 1}};
  uint16_t* buf = view->getBuffer();
  for (int y = 4; y < VH - 4; y += 4)
    for (int x = 4; x < VW - 4; x += 4) {
      uint16_t p = buf[y * VW + x];
      int r = p >> 11, g = (p >> 5) & 63, b = p & 31;
      bool hot = (r >= 27 && g >= 22 && b <= 12) || (r >= 27 && g >= 44 && b <= 20);
      if (!hot) continue;
      for (int k = 0; k < 17; k++) addGlowPx(&buf[(y + K[k][1]) * VW + x + K[k][0]], K[k][2], K[k][2], K[k][2] / 3);
    }
}

void postShader(int cfk) {
  if (shaderMode == 0) return;
  uint16_t* buf = view->getBuffer();
  uint32_t tm = millis();
  if (cfk) {                                                   // song nuoc / hoi nong lava
    float amp = (cfk == 1) ? 2.6f : 1.6f;
    for (int y = 0; y < VH; y++) {
      int sh = (int)(sinf(y * 0.16f + tm * 0.004f) * amp);
      uint16_t* r = buf + y * VW;
      if (sh > 0) memmove(r + sh, r, (VW - sh) * 2);
      else if (sh < 0) memmove(r, r - sh, (VW + sh) * 2);
    }
  }
  if (shaderMode >= 2) bloomPass();
  if (shaderMode >= 2) {                                       // color grading qua bang tra
    buildGrade(cfk);
    int n = VW * VH;
    for (int i = 0; i < n; i++) { uint16_t v = buf[i]; buf[i] = LR[v >> 11] | LG[(v >> 5) & 63] | LB[v & 31]; }
  }
  if (shaderMode == 3) {
    buildGrade(cfk);
    int n = VW * VH;
    for (int i = 0; i < n; i++) { uint16_t v = buf[i]; buf[i] = LR[v >> 11] | LG[(v >> 5) & 63] | LB[v & 31]; }
    for (int y = 1; y < VH; y += 2) {                          // scanline
      uint16_t* r = buf + y * VW;
      for (int x = 0; x < VW; x++) { uint16_t v = r[x]; r[x] = (uint16_t)(((v & 0xF7DE) >> 1) + ((v & 0xE79C) >> 2)); }
    }
  } else vignettePass();
}

// ---------- MENU TAM DUNG (Ky nang + Shader) ----------
void pauseDraw() {
  mcPanel(&tft, 50, 6, 220, 226);
  gTextN(&tft, 160 - textW("TẠM DỪNG", 2) / 2, 12, "TẠM DỪNG", K_MCTXT, 2);
  const char* it[6] = {"Tiếp tục", "Kỹ năng", "Lưu game", "", "", "Lưu và thoát"};
  char cam[24], shd[24];
  snprintf(cam, sizeof cam, "Camera: %s", camMode == 0 ? "Ngôi 3 gần" : (camMode == 1 ? "Ngôi 3 xa" : "Ngôi 1"));
  snprintf(shd, sizeof shd, "Shader: %s", SH_NAME[shaderMode]);
  for (int i = 0; i < 6; i++) {
    int y = 34 + i * 32;
    const char* s = (i == 3) ? cam : (i == 4 ? shd : it[i]);
    mcBtn(&tft, 160, y, 190, 28, s, i == pauseSel, 2);
  }
}

void pauseKey(char lg) {
  if (lg == '2') { if (pauseSel > 0) pauseSel--; }
  else if (lg == '8') { if (pauseSel < 5) pauseSel++; }
  else if (lg == 'B') { gstate = M_PLAY; hudDirty = true; return; }
  else if (lg == '5') {
    if (pauseSel == 0) { gstate = M_PLAY; hudDirty = true; return; }
    if (pauseSel == 1) { gstate = M_SKILL; skillCur = 0; skillDraw(); return; }
    if (pauseSel == 2) saveGame();
    if (pauseSel == 3) camMode = (camMode + 1) % 3;
    if (pauseSel == 4) { shaderMode = (shaderMode + 1) & 3; saveCfg(); }
    if (pauseSel == 5) { exitToTitle(); return; }
  }
  pauseDraw();
}


// ======================================================================
//   V6: TIENG VIET (U8g2_for_Adafruit_GFX + unifont Vietnamese) + SAN HUAN LUYEN
// ======================================================================
static U8G2_FOR_ADAFRUIT_GFX u8g2;
static Adafruit_GFX* u8g2Target = nullptr;
#define VN_FONT u8g2_font_unifont_t_vietnamese2

bool hasUni(const char* s) { for (; *s; s++) if ((uint8_t)*s >= 0x80) return true; return false; }

static void initVietnameseFont(Adafruit_GFX& gfx) {
  if (u8g2Target != &gfx) {
    u8g2.begin(gfx);
    u8g2Target = &gfx;
  }
  u8g2.setFont(VN_FONT);
  u8g2.setFontMode(1);
  u8g2.setFontDirection(0);
}

static int vietnameseGlyphAdvance(uint16_t codepoint) {
  int advance = u8g2_GetGlyphWidth(&u8g2.u8g2, codepoint);
  if (codepoint < 0x80 || advance <= 0) return advance;
  int inkAdvance = u8g2.u8g2.glyph_x_offset + u8g2.u8g2.font_decode.glyph_width + 1;
  return inkAdvance > 0 && inkAdvance < advance ? inkAdvance : advance;
}

static int vietnameseTextWidth(const char* text) {
  u8g2.utf8_state = 0;
  int width = 0;
  for (const uint8_t* p = (const uint8_t*)text; ; p++) {
    uint16_t codepoint = u8g2.utf8_next(*p);
    if (codepoint == 0x0FFFF) break;
    if (codepoint == 0x0FFFE) continue;
    width += vietnameseGlyphAdvance(codepoint);
  }
  return width;
}

int textW(const char* s, int sz) {
  if (sz == 1 && !hasUni(s)) return (int)strlen(s) * 6;
  u8g2.setFont(VN_FONT);
  return vietnameseTextWidth(s);
}
void vDraw(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col) {
  initVietnameseFont(*g);
  u8g2.setForegroundColor(col);

  // y la canh tren cung (Top). U8g2 ve tu baseline nen cong them FontAscent.
  int y_top = y + u8g2.getFontAscent();

  u8g2.utf8_state = 0;
  for (const uint8_t* p = (const uint8_t*)s; ; p++) {
    uint16_t codepoint = u8g2.utf8_next(*p);
    if (codepoint == 0x0FFFF) break;
    if (codepoint == 0x0FFFE) continue;
    int advance = vietnameseGlyphAdvance(codepoint);
    u8g2.drawGlyph(x, y_top, codepoint);
    x += advance;
  }
}

// cat chuoi UTF-8 cho vua be rong maxW (pixel)
void fitText(const char* s, int maxW, char* out, int outSz) {
  strncpy(out, s, outSz - 1);
  out[outSz - 1] = 0;
  int n = (int)strlen(out);
  while (n > 0 && textW(out, 1) > maxW) {
    n--;
    while (n > 0 && (((uint8_t)out[n]) & 0xC0) == 0x80) n--;
    out[n] = 0;
  }
}

void utf8Pop(String& s) {
  int n = (int)s.length();
  if (!n) return;
  n--;
  while (n > 0 && (((uint8_t)s[n]) & 0xC0) == 0x80) n--;
  s.remove(n);
}

// chu co bong do (sz 1 chi ASCII -> font 5x7 goc; con lai -> font tieng Viet 16px)
void gText(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col, int sz) {
  if (sz == 1 && !hasUni(s)) {
    g->setTextSize(1);
    g->setTextColor(K_BLACK);
    g->setCursor(x + 1, y + 1); g->print(s);
    g->setTextColor(col);
    g->setCursor(x, y); g->print(s);
    return;
  }
  vDraw(g, x + 1, y + 1, s, K_BLACK);
  vDraw(g, x, y, s, col);
}
// chu khong bong (tren bang xam)
void gTextN(Adafruit_GFX* g, int x, int y, const char* s, uint16_t col, int sz) {
  if (sz == 1 && !hasUni(s)) {
    g->setTextSize(1);
    g->setTextColor(col);
    g->setCursor(x, y); g->print(s);
    return;
  }
  vDraw(g, x, y, s, col);
}
void uText(int x, int y, const char* s, uint16_t col, int sz) { gText(view, x, y, s, col, sz); }
void uTextC(int cx, int y, const char* s, uint16_t col, int sz) { uText(cx - textW(s, sz) / 2, y, s, col, sz); }


// ---------- BANG KY NANG (tieng Viet) ----------
void skillDraw() {
  view->fillScreen(C565(20, 20, 24));
  mcPanel(view, 4, 4, 312, 204);
  gTextN(view, 12, 5, "Kỹ năng", K_MCTXT, 2);
  char b[64];
  snprintf(b, sizeof b, "Cấp %d  XP %d/%d  Điểm: %d", pLvl, pXp, xpNeed(), pPts);
  gTextN(view, 100, 5, b, C565(0, 100, 0), 1);
  for (int i = 0; i < 8; i++) {
    int y = 24 + i * 18;
    bool cur = (i == skillCur);
    view->fillRect(10, y, 300, 17, cur ? C565(110, 135, 200) : C565(172, 172, 172));
    view->drawRect(10, y, 300, 17, cur ? K_WHITE : C565(90, 90, 90));
    gTextN(view, 15, y, SK_NAME[i], K_MCTXT, 1);
    for (int p = 0; p < SK_MAX[i]; p++) view->fillRect(232 + p * 9, y + 4, 7, 8, p < skl[i] ? C565(60, 200, 60) : C565(100, 100, 100));
    if (pPts > 0 && skl[i] < SK_MAX[i]) mcBtn(view, 296, y + 2, 20, 13, "+", false, 2);
  }
  gTextN(view, 12, 170, SK_DESC[skillCur], C565(40, 40, 120), 1);
  gTextN(view, 12, 188, "Chạm + để học | chạm thanh dưới để đóng", C565(100, 100, 100), 1);
  tft.drawRGBBitmap(0, 0, view->getBuffer(), VW, VH);
  drawHotbar();
}

// ---------- SAN HUAN LUYEN ----------
void genTrainColumn(int x, int y, uint8_t* c) {
  memset(c, 0, CZ);
  for (int z = 0; z < 9; z++) c[z] = (z == 0) ? B_BEDROCK : (z < 7 ? B_STONE : B_DIRT);
  c[9] = B_GRASS;
  if (y == 0 && x >= 5 && x % 5 == 0) c[9] = B_SAND;                          // vach do khoang cach
  if (x >= 3 && x <= 5 && y >= -8 && y <= -6) for (int z = 10; z < 10 + (x - 2); z++) c[z] = B_COBBLE;   // bac thang tap nhay
  if (x == -5 && y >= -2 && y <= 2) for (int z = 10; z <= 12; z++) c[z] = B_PLANKS;                   // tuong tap dao / dat
  if (x == 26 && y >= -5 && y <= 5) for (int z = 10; z <= 13; z++) c[z] = B_COBBLE;                   // bia chan dan
  if (abs(x) == 6 && abs(y) == 6) { for (int z = 10; z <= 12; z++) c[z] = B_LOG; c[13] = B_GLOW; }    // cot den
}

bool trainStep(int i) {
  switch (i) {
    case 0: return trainDist >= 8.0f;
    case 1: return trainTurn >= 3.0f;
    case 2: return trainJumps >= 2;
    case 3: return dummyHits >= 3;
    case 4: return trainShots >= 3;
    case 5: return trainBlocks >= 2;
  }
  return false;
}
bool trainAllDone() { for (int i = 0; i < 6; i++) if (!trainStep(i)) return false; return true; }

void startTraining() {
  trainMode = true; savingOn = false;
  closeWorldFile();
  gSeed = 777; curDim = 0; creative = false; dragonDead = false; worldTime = 60;
  weather = 0; wxLevel = 0; flash = 0; boltLife = 0; weatherT = 999;
  extremeWeather = EXT_NONE; extremeT = 0; extremeNextT = 999; extremeDamageT = 0;
  shx = 9999; shy = 9999;
  resetCache();
  for (int i = 0; i < MAXE; i++) ents[i].alive = false;
  for (int i = 0; i < MAXP; i++) projs[i].alive = false;
  memset(cnt, 0, sizeof cnt); memset(skl, 0, sizeof skl);
  pXp = 0; pLvl = 1; pPts = 0;
  cnt[I_SWORD] = 1; cnt[I_PICK] = 1; cnt[I_PISTOL] = 1; cnt[I_AMMO] = 99; cnt[B_PLANKS] = 30; cnt[B_COBBLE] = 20;
  memset(gunMag, 0, sizeof gunMag); gunReloadT = 0; gunReloadId = -1; scopeOn = false;
  loadGunMags();
  tft.fillScreen(K_BLACK);
  vDraw(&tft, 70, 90, "Đang dựng sân tập...", K_WHITE);
  loadAroundBlocking(0, 0, true);
  px = 0.5f; py = 0.5f; pz = 10; yaw = 0; pitch = -0.2f; vz = 0; fly = false;
  hp = 20; air = 10; invul = 0; deadUntil = 0; camMode = 0; mining = false; mineProg = 0; peakZ = pz;
  pPh = 0; pAmp = 0; pLandT = 0; pIdleT = 0; pWasGrounded = false; pSwimming = false;
  gunCd = 0; gunKick = 0; swingT = 0; kills = 0;
  static const float DP[4][2] = {{8.5f, -3.5f}, {8.5f, 3.5f}, {14.5f, 0.5f}, {22.5f, 0.5f}};
  for (int i = 0; i < 4; i++) {
    int s = spawnEntAt(E_DUMMY, DP[i][0], DP[i][1], 10.0f);
    if (s >= 0) { ents[s].yaw = 3.14159f; ents[s].yawTarget = ents[s].yaw; ents[s].ph = 100; ents[s].hp = 100; }
  }
  trainDist = 0; trainTurn = 0; trainJumps = 0; trainShots = 0; trainBlocks = 0; dummyHits = 0; lastDmg = 0; dmgShow = 0;
  trainFirst = true; trainDoneMsg = false; trainHelpUntil = millis() + 11000;
  selItem = I_SWORD;
  helpUntil = 0;
  memset(held, 0, sizeof held);
  hudDirty = true;
  gstate = M_PLAY;
}

void endTraining() {
  trainMode = false;
  tutDone = true;
  saveCfg();
  closeWorldFile();
  savingOn = false;
  memset(cnt, 0, sizeof cnt); memset(skl, 0, sizeof skl);
  selItem = 0;
  for (int i = 0; i < MAXE; i++) ents[i].alive = false;
  beginPano();
  refreshSlots();
  gstate = M_SLOTS; slotSel = 0; delConfirm = false; menuStripDirty = true;
  memset(held, 0, sizeof held);
}

void trainUpdate(float dt) {
  static float lx = 0, ly = 0, lyaw = 0;
  if (trainFirst) { lx = px; ly = py; lyaw = yaw; trainFirst = false; }
  float d = sqrtf((px - lx) * (px - lx) + (py - ly) * (py - ly));
  if (d < 3.0f) trainDist += d;
  lx = px; ly = py;
  trainTurn += fabsf(yaw - lyaw);
  lyaw = yaw;
  dmgShow = fmaxf(0, dmgShow - dt);
  if (!trainDoneMsg && trainAllDone()) { trainDoneMsg = true; setMsg("Hoàn thành! Chạm Tiếp theo"); }
}

void drawTrainHud() {
  char b[48];
  if (millis() < trainHelpUntil) {
    mcPanel(view, 24, 24, 272, 138);
    gTextN(view, 36, 29, "ĐIỀU KHIỂN (chạm để đóng)", C565(150, 90, 0), 1);
    gTextN(view, 36, 47, "Cần ảo bên trái: đi mọi hướng", K_MCTXT, 1);
    gTextN(view, 36, 63, "Nút nhỏ cạnh cần: tự chạy tới", K_MCTXT, 1);
    gTextN(view, 36, 79, "Vuốt màn hình: xoay camera", K_MCTXT, 1);
    gTextN(view, 36, 95, "Nút Đánh: đánh / đào (giữ)", K_MCTXT, 1);
    gTextN(view, 36, 111, "Nút Đặt: đặt / bắn. Tròn: nhảy", K_MCTXT, 1);
    gTextN(view, 36, 127, "Thanh dưới: chọn đồ. Mũi tên: menu", K_MCTXT, 1);
    gTextN(view, 36, 143, "Nút Tiếp theo: vào game thật", C565(0, 100, 0), 1);
  } else {
    mcPanel(view, 100, 64, 160, 118);
    gTextN(view, 106, 66, "HUẤN LUYỆN", C565(150, 90, 0), 1);
    const char* lb[6] = {"Di chuyển", "Xoay camera", "Nhảy", "Đánh hình nộm x3", "Bắn súng (giữ)", "Đào / đặt khối"};
    for (int i = 0; i < 6; i++) {
      int y = 82 + i * 16;
      bool dn = trainStep(i);
      view->fillRect(106, y + 2, 11, 11, K_BLACK);
      view->fillRect(107, y + 3, 9, 9, dn ? C565(60, 200, 60) : C565(120, 120, 120));
      if (dn) { view->drawLine(108, y + 7, 110, y + 10, K_WHITE); view->drawLine(110, y + 10, 115, y + 4, K_WHITE); }
      gTextN(view, 122, y, lb[i], dn ? C565(0, 100, 0) : K_MCTXT, 1);
    }
  }
  bool blink = trainAllDone() && ((millis() / 400) % 2 == 0);
  mcBtn(view, 180, 36, 140, 24, "Tiếp theo", blink, 2);
  if (dmgShow > 0) {
    snprintf(b, sizeof b, "-%d   Đã đánh: %d", lastDmg, dummyHits);
    uTextC(VW / 2, 66 - (int)((1.6f - dmgShow) * 14), b, K_YELLOW, 1);
  }
}

void drawDummy(const Ent& e) {
  static const uint8_t wood[3] = {140, 105, 60}, straw[3] = {225, 195, 95}, sack[3] = {205, 175, 115}, red[3] = {200, 40, 40}, white[3] = {240, 240, 235};
  static const MobUvBox headUv = {0,0,8,8,8}, bodyUv = {16,16,8,12,4}, armUv = {40,16,4,12,4}, legUv = {0,16,4,12,4};
  const MobTexture* texture = mobTextureForType(E_DUMMY);
  float w = sinf(millis() / 55.0f) * e.hurt * 1.4f;
  drawBox(e.x, e.y, e.yaw, 0, 0, 0.08f, 0.08f, e.z, e.z + 0.7f, wood, 0, false, texture, &legUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.3f, 0.14f, 0, e.z + 0.7f, 0, 0.9f, w, straw, 0, false, texture, &bodyUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.2f, 0.02f, 0.15f, e.z + 0.7f, 0.2f, 0.7f, w, red, 0, false, texture, &armUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.1f, 0.02f, 0.16f, e.z + 0.7f, 0.35f, 0.55f, w, white, 0, false, texture, &armUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.6f, 0.06f, 0, e.z + 1.2f, -0.08f, 0.08f, w, wood, 0, false, texture, &headUv);
  drawLimb(e.x, e.y, e.yaw, 0, 0, 0.17f, 0.17f, 0, e.z + 0.7f, 0.95f, 1.3f, w, sack, 0, false, texture, &headUv);
}
enum { TB_UP, TB_DN, TB_LF, TB_RT, TB_AUTO, TB_JUMP, TB_PAUSE, TB_INV, TB_CAM, TB_PUT, TB_MENU, TB_SCOPE, TB_RELOAD, TB_SKILL, TB_NEXT, TB_N };
const TBtn TBS[TB_N] = {
  {32, 110, 32, 32}, {32, 174, 32, 32}, {0, 142, 32, 32}, {64, 142, 32, 32}, {105, 174, 28, 22},  // D-pad (ẩn) + tự chạy
  {272, 158, 40, 40},                                                                                // nhảy: góc dưới bên phải
  {190, 5, 28, 22}, {220, 5, 28, 22}, {250, 5, 28, 22},                                                // menu con: tạm dừng / kho / camera
  {224, 158, 40, 40}, {282, 5, 28, 22},                                                                   // đặt / bắn ở góc dưới bên phải / menu
  {198, 124, 44, 22}, {254, 124, 56, 22},                                                             // scope / nạp
  {226, 72, 70, 24},                                                                                  // kỹ năng vũ khí
  {110, 36, 140, 24}                                                                                 // "Tiếp theo" (huấn luyện)
};
int tType = 0, tHeld = -1;            // 0 không, 1 nút, 2 vuốt/chạm màn hình, 3 hotbar
uint32_t tStart = 0;
int tSx = 0, tSy = 0, tLx = 0, tLy = 0;
bool tMoved = false, tLong = false, autoRun = false, kbShift = false;
int hbStart = 0;                      // drawHotbar() ghi vào

float stickKx = 0, stickKy = 0;       // vi tri nup can ao (pixel lech tam)
void stickSet(int x, int y) {
  float dx = (float)(x - STK_CX), dy = (float)(y - STK_CY), l = sqrtf(dx * dx + dy * dy);
  if (l > STK_R) { dx *= STK_R / l; dy *= STK_R / l; l = STK_R; }
  stickKx = dx; stickKy = dy;
  float n = l / STK_R, dz = 0.18f;
  if (n < dz || l < 0.001f) { joyS = joyF = 0; return; }
  float mag = (n - dz) / (1.0f - dz);
  joyS = dx / l * mag;
  joyF = -dy / l * mag;                 // keo len = tien
}
bool tbOn(int i) {
  if (i <= TB_RT) return JOY_USE_DPAD;
  if (i == TB_AUTO) return TOUCH_AUTORUN;
  if (i == TB_PAUSE || i == TB_CAM) return menuOpen;
  if (i == TB_INV) return menuOpen && !trainMode;
  if (i == TB_MENU) return true;
  if (i == TB_NEXT) return trainMode;
  if ((i == TB_SCOPE || i == TB_RELOAD) && !isGun(selItem)) return false;
  if (i == TB_SKILL && !(isGun(selItem) || (selItem >= I_SWORD && selItem < I_SWORD + 4) ||
                          selItem == I_FIRESW || selItem == I_ENDSW)) return false;
  return true;
}

void touchRelease() {
  held['1'] = held['2'] = held['3'] = held['8'] = held['0'] = held['5'] = false;
  jumpHeld = false; tHeld = -1; tType = 0; tMoved = tLong = false; autoRun = false; joyS = joyF = 0; stickKx = stickKy = 0;
}

bool hotbarPick(int x) {
  uint8_t lst[NITEM];
  int n = buildList(lst);
  int s = (x - 25) / 30;
  if (x < 25 || s > 8) return false;
  int idx = hbStart + s;
  if (idx >= n) return false;
  selItem = lst[idx];
  if (!isGun(selItem)) scopeOn = false;
  hudDirty = true;
  return true;
}

int pickEntity(float reach);

void tapUse() {
  static uint32_t lastTap = 0;
  uint32_t now = millis();
  if (isGun(selItem)) { fireGun(); lastTap = now; return; }
  float reach = (bestTier(I_SWORD) > 0 || selItem == I_FIRESW || selItem == I_ENDSW) ? 3.4f : 2.7f;
  int e = pickEntity(reach);
  if (e >= 0 && ents[e].type != E_VILLAGER) { if (now - lastAtk > 250) { lastAtk = now; attackEnt(e); } }
  else useItem();
  if (now - lastTap < 320 && skl[7] > 0 && spinCd <= 0) doSpin();
  lastTap = now;
}

void btnDown(int i) {
  tType = 1; tHeld = i;
  switch (i) {
    case TB_UP: autoRun = false; onPress('2', '2'); break;
    case TB_DN: autoRun = false; break;
    case TB_AUTO: autoRun = !autoRun; break;
    case TB_JUMP: onPress('A', 'A'); break;
    case TB_PAUSE: onPress('B', 'B'); break;
    case TB_INV: onPress('D', 'D'); break;
    case TB_CAM: onPress('C', 'C'); break;
    case TB_MENU: menuOpen = !menuOpen; break;
    case TB_PUT:
      lastUse = millis();
      if (isGun(selItem)) fireGun(); else useItem();
      break;
    case TB_SCOPE:
      if (camMode != 2) camMode = 2;
      scopeOn = !scopeOn;
      break;
    case TB_RELOAD:
      startGunReload();
      break;
    case TB_SKILL:
      weaponSkill();
      break;
    case TB_NEXT: endTraining(); tType = 0; tHeld = -1; break;
  }
}

void playDown(int x, int y, uint32_t t) {
  if (deadUntil) return;
  if (trainMode) trainHelpUntil = 0;
  tSx = tLx = x; tSy = tLy = y; tStart = t; tMoved = tLong = false;
  if (y >= 208) { hotbarPick(x); tType = 3; return; }
  if (!JOY_USE_DPAD) {
    int sx0 = x - STK_CX, sy0 = y - STK_CY;
    if (sx0 * sx0 + sy0 * sy0 <= (STK_R + 12) * (STK_R + 12)) { tType = 5; stickSet(x, y); return; }
  }
  for (int i = 0; i < TB_N; i++) {
    if (!tbOn(i)) continue;
    int m = (i >= TB_JUMP && i != TB_NEXT) ? 4 : 0;
    if (i == TB_PUT) m = 0;
    const TBtn& b = TBS[i];
    if (x >= b.x - m && x < b.x + b.w + m && y >= b.y - m && y < b.y + b.h + m) { btnDown(i); return; }
  }
  tType = 2;
}

// ---------- bàn phím ảo ----------
const char* KB[4] = {"1234567890", "qwertyuiop", "asdfghjkl<", "^zxcvbnm_*"};
void kbTap(int x, int y) {
  if (y >= 208) { createEditing = false; return; }
  int r = (y - 62) / 36, c = x / 32;
  if (y < 62 || r > 3 || c > 9) return;
  char k = KB[r][c];
  if (k == '*') { createEditing = false; return; }
  if (k == '<') {
    if (createField == 0) utf8Pop(createName);
    else if (createSeed.length()) createSeed.remove(createSeed.length() - 1);
    return;
  }
  if (createField == 1) { if (k >= '0' && k <= '9' && createSeed.length() < 9) createSeed += k; return; }
  if (k == '^') { kbShift = !kbShift; return; }
  if (createName.length() >= 12) return;
  if (k == '_') k = ' ';
  else if (kbShift && k >= 'a' && k <= 'z') { k -= 32; kbShift = false; }
  createName += k;
}
void drawKeyboard() {
  view->fillRect(0, 0, VW, 24, C565(10, 12, 20));
  uTextC(160, 5, createField == 0 ? "TÊN THẾ GIỚI" : "SEED (CHỈ SỐ)", K_WHITE, 2);
  view->fillRect(8, 28, 304, 28, K_BLACK);
  view->drawRect(8, 28, 304, 28, K_WHITE);
  char b[40];
  snprintf(b, sizeof b, "%s_", createField == 0 ? createName.c_str() : createSeed.c_str());
  uText(14, 33, b, K_WHITE, 2);
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 10; c++) {
      char k = KB[r][c];
      if (createField == 1 && !(k >= '0' && k <= '9') && k != '<' && k != '*') continue;
      char lb[8] = {k, 0, 0, 0, 0, 0, 0, 0};
      if (k == '<') strcpy(lb, "Xóa");
      else if (k == '^') strcpy(lb, "Aa");
      else if (k == '_') strcpy(lb, "_");
      else if (k == '*') strcpy(lb, "OK");
      else if (kbShift && k >= 'a' && k <= 'z') lb[0] = k - 32;
      mcBtn(view, c * 32 + 16, 62 + r * 36, 30, 34, lb, k == '^' && kbShift, 2);
    }
}

// ---------- chạm menu ----------
void invTap(int x, int y) {
  if (y >= 208) { invKey('D'); return; }
  if (y < 22) {
    if (x >= 68 && x <= 140) { invKey('C'); return; }
    if (x >= 158 && x <= 180) { invKey('D'); return; }
    if (x >= 256 && x < 280) { invPane = 1; invKey('2'); return; }
    if (x >= 282 && x < 306) { invPane = 1; invKey('8'); return; }
    return;
  }
  uint8_t lst[NITEM];
  int n = buildList(lst);
  if (x >= 11 && x < 173 && y >= 20 && y < 164) {
    int rs0 = (invCur[0] / 9 >= 8) ? invCur[0] / 9 - 7 : 0;
    int i = (rs0 + (y - 20) / 18) * 9 + (x - 11) / 18;
    if (i < n) { if (invPane == 0 && invCur[0] == i) invKey('5'); else { invPane = 0; invCur[0] = i; invDraw(); } }
    return;
  }
  if (x >= 189 && x < 311 && y >= 20 && y < 200) {
    int rs = (invCur[1] >= 5) ? invCur[1] - 4 : 0;
    int r = rs + (y - 20) / 36;
    if (r < NREC) { if (invPane == 1 && invCur[1] == r) invKey('5'); else { invPane = 1; invCur[1] = r; invDraw(); } }
  }
}

void menuTap(int x, int y) {
  switch (gstate) {
    case M_TITLE:
      if (x >= 266 && y >= 180 && y < 206) { menuStripDirty = true; menuStripDirty = true; return; }
      for (int i = 0; i < 2; i++) {
        int by = 96 + i * 36;
        if (x >= 60 && x <= 260 && y >= by && y <= by + 26) { menuSel = i; titleKey('5'); return; }
      }
      break;
    case M_SLOTS:
      if (y >= 208) { slotsKey('B'); return; }
      for (int s = 0; s < WORLD_SLOT_COUNT; s++) {
        int y0 = 52 + s * 72;
        if (y >= y0 && y < y0 + 50 && x >= 16 && x <= 304) {
          if (slotInfo[s].used && x >= 248 && y >= y0 + 24) { slotSel = s; slotsKey('D'); }
          else { slotSel = s; delConfirm = false; slotsKey('5'); }
          return;
        }
      }
      break;
    case M_CREATE:
      if (createEditing) { kbTap(x, y); return; }
      if (y >= 208) { createKey('B', 'B'); return; }
      if (y < 30) return;
      createField = (y < 78) ? 0 : (y < 118 ? 1 : (y < 158 ? 2 : 3));
      createKey('5', '5');
      break;
    case M_HELP: gstate = M_TITLE; menuStripDirty = true; break;
    case M_PAUSE:
      if (x < 50 || x > 270 || y < 6 || y > 232) { pauseKey('B'); return; }
      for (int i = 0; i < 6; i++) {
        int y0 = 34 + i * 32;
        if (y >= y0 && y < y0 + 30 && x >= 65 && x <= 255) { pauseSel = i; pauseKey('5'); return; }
      }
      break;
    case M_INV: invTap(x, y); break;
    case M_SKILL:
      if (y >= 208) { skillKey('B'); return; }
      if (y >= 24 && y < 168) {
        int i = (y - 24) / 18;
        if (i < 8) { skillCur = i; if (x >= 284) skillKey('5'); else skillDraw(); }
      }
      break;
    case M_WIN: endWin(); break;
  }
}


void tShade(int x, int y, int w, int h) {
  uint16_t* buf = view->getBuffer();
  for (int j = y; j < y + h; j++) {
    if (j < 0 || j >= VH) continue;
    for (int i = x; i < x + w; i++) {
      if (i < 0 || i >= VW) continue;
      uint16_t* p = buf + j * VW + i;
      *p = (*p >> 1) & 0x7BEF;
    }
  }
}
void tShadeCircle(int cx, int cy, int r) {
  uint16_t* buf = view->getBuffer();
  for (int j = -r; j <= r; j++) {
    int y = cy + j;
    if (y < 0 || y >= VH) continue;
    int hw = (int)sqrtf((float)(r * r - j * j));
    for (int x = cx - hw; x <= cx + hw; x++) {
      if (x < 0 || x >= VW) continue;
      uint16_t* p = buf + y * VW + x;
      *p = (*p >> 1) & 0x7BEF;
    }
  }
}
void drawVStick() {
  bool act = (tType == 5);
  uint16_t rc = act ? K_YELLOW : C565(200, 200, 210);
  tShadeCircle(STK_CX, STK_CY, STK_R);
  view->drawCircle(STK_CX, STK_CY, STK_R, rc);
  view->drawCircle(STK_CX, STK_CY, STK_R - 1, rc);
  view->drawCircle(STK_CX, STK_CY, STK_R / 2, C565(130, 130, 140));
  view->fillTriangle(STK_CX, STK_CY - STK_R + 5, STK_CX - 5, STK_CY - STK_R + 12, STK_CX + 5, STK_CY - STK_R + 12, rc);
  view->fillTriangle(STK_CX, STK_CY + STK_R - 5, STK_CX - 5, STK_CY + STK_R - 12, STK_CX + 5, STK_CY + STK_R - 12, rc);
  view->fillTriangle(STK_CX - STK_R + 5, STK_CY, STK_CX - STK_R + 12, STK_CY - 5, STK_CX - STK_R + 12, STK_CY + 5, rc);
  view->fillTriangle(STK_CX + STK_R - 5, STK_CY, STK_CX + STK_R - 12, STK_CY - 5, STK_CX + STK_R - 12, STK_CY + 5, rc);
  int kx = STK_CX + (int)stickKx, ky = STK_CY + (int)stickKy;
  view->fillCircle(kx, ky, 15, act ? C565(255, 240, 120) : C565(225, 225, 235));
  view->drawCircle(kx, ky, 15, act ? K_YELLOW : C565(110, 110, 120));
  view->drawCircle(kx, ky, 8, C565(150, 150, 160));
}
void drawIconBtn(const TBtn& b, int icon, bool on) {
  uint16_t edge = on ? K_YELLOW : C565(185, 202, 210);
  tShade(b.x, b.y, b.w, b.h);
  view->fillRoundRect(b.x, b.y, b.w, b.h, 3, C565(28, 38, 48));
  view->drawRoundRect(b.x, b.y, b.w, b.h, 3, edge);
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
  uint16_t c = on ? K_YELLOW : K_WHITE;
  switch (icon) {
    case 0: // menu
      view->drawFastHLine(cx - 6, cy - 5, 12, c);
      view->drawFastHLine(cx - 6, cy, 12, c);
      view->drawFastHLine(cx - 6, cy + 5, 12, c);
      break;
    case 1: // pause
      view->fillRect(cx - 5, cy - 6, 4, 12, c);
      view->fillRect(cx + 1, cy - 6, 4, 12, c);
      break;
    case 2: // inventory
      view->drawRect(cx - 7, cy - 6, 14, 12, c);
      view->drawFastVLine(cx, cy - 5, 10, c);
      view->drawFastHLine(cx - 6, cy, 12, c);
      break;
    case 3: // camera
      view->drawRect(cx - 7, cy - 4, 14, 10, c);
      view->fillRect(cx - 4, cy - 6, 5, 2, c);
      view->drawCircle(cx, cy + 1, 3, c);
      break;
    case 4: // scope
      view->drawCircle(cx, cy, 6, c);
      view->drawCircle(cx, cy, 2, c);
      view->drawFastHLine(cx - 9, cy, 4, c);
      view->drawFastHLine(cx + 6, cy, 4, c);
      break;
    case 5: // reload
      view->drawCircle(cx, cy, 6, c);
      view->fillTriangle(cx + 2, cy - 8, cx + 8, cy - 8, cx + 7, cy - 2, c);
      view->fillTriangle(cx - 2, cy + 8, cx - 8, cy + 8, cx - 7, cy + 2, c);
      break;
    case 6: // skill
      view->drawLine(cx, cy - 8, cx + 2, cy - 2, c);
      view->drawLine(cx + 2, cy - 2, cx + 8, cy, c);
      view->drawLine(cx + 8, cy, cx + 2, cy + 2, c);
      view->drawLine(cx + 2, cy + 2, cx, cy + 8, c);
      view->drawLine(cx, cy + 8, cx - 2, cy + 2, c);
      view->drawLine(cx - 2, cy + 2, cx - 8, cy, c);
      view->drawLine(cx - 8, cy, cx - 2, cy - 2, c);
      view->drawLine(cx - 2, cy - 2, cx, cy - 8, c);
      break;
  }
}
void drawActionBtn(const TBtn& b, bool on, bool firearm) {
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
  int r = (b.w < b.h ? b.w : b.h) / 2 - 1;
  uint16_t edge = on ? K_YELLOW : (firearm ? C565(255, 173, 105) : C565(225, 225, 235));
  tShadeCircle(cx, cy, r);
  view->drawCircle(cx, cy, r, edge);
  view->drawCircle(cx, cy, r - 1, C565(95, 105, 112));
  if (firearm) {
    view->drawCircle(cx, cy - 3, 7, K_WHITE);
    view->drawCircle(cx, cy - 3, 3, edge);
    view->drawFastHLine(cx - 12, cy - 3, 5, K_WHITE);
    view->drawFastHLine(cx + 8, cy - 3, 5, K_WHITE);
  } else {
    view->drawLine(cx - 8, cy + 8, cx + 7, cy - 9, K_WHITE);
    view->drawLine(cx - 10, cy + 10, cx - 5, cy + 10, edge);
    view->drawLine(cx + 5, cy - 9, cx + 9, cy - 11, edge);
  }
}
void drawPlaceBtn(const TBtn& b, bool on) {
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
  int r = (b.w < b.h ? b.w : b.h) / 2 - 1;
  uint16_t edge = on ? K_YELLOW : C565(225, 225, 235);
  uint16_t top = C565(191, 157, 99);
  uint16_t left = C565(134, 101, 61);
  uint16_t right = C565(164, 121, 69);
  tShadeCircle(cx, cy, r);
  view->drawCircle(cx, cy, r, edge);
  view->drawCircle(cx, cy, r - 1, C565(95, 105, 112));
  view->fillTriangle(cx, cy - 9, cx + 8, cy - 4, cx, cy + 1, top);
  view->fillTriangle(cx, cy - 9, cx - 8, cy - 4, cx, cy + 1, C565(215, 187, 129));
  view->fillTriangle(cx - 8, cy - 4, cx, cy + 1, cx, cy + 10, left);
  view->fillTriangle(cx + 8, cy - 4, cx, cy + 1, cx, cy + 10, right);
  view->drawLine(cx, cy + 1, cx, cy + 10, C565(235, 213, 166));
  view->drawLine(cx - 8, cy - 4, cx, cy + 1, K_WHITE);
  view->drawLine(cx + 8, cy - 4, cx, cy + 1, C565(223, 195, 137));
  view->drawLine(cx, cy - 9, cx, cy + 1, K_WHITE);
}
void drawJumpBtn(const TBtn& b, bool on) {
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2, r = b.w / 2;
  uint16_t c = on ? K_YELLOW : C565(225, 225, 235);
  tShadeCircle(cx, cy, r);
  view->drawCircle(cx, cy, r, c);
  view->drawCircle(cx, cy, r - 1, c);
  view->drawLine(cx - 7, cy - 2, cx, cy - 9, c);
  view->drawLine(cx, cy - 9, cx + 7, cy - 2, c);
  view->drawLine(cx - 7, cy + 5, cx, cy - 2, c);
  view->drawLine(cx, cy - 2, cx + 7, cy + 5, c);
}
void drawMenuArrow(const TBtn& b, bool on) {
  int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
  uint16_t c = on ? K_YELLOW : C565(225, 225, 235);
  tShade(b.x, b.y, b.w, b.h);
  view->drawRoundRect(b.x, b.y, b.w, b.h, 6, c);
  if (!menuOpen) { view->fillRect(cx - 11, cy - 3, 11, 7, c); view->fillTriangle(cx + 11, cy, cx, cy - 8, cx, cy + 8, c); }
  else { view->fillRect(cx, cy - 3, 11, 7, c); view->fillTriangle(cx - 11, cy, cx, cy - 8, cx, cy + 8, c); }
}
void drawTouchHud() {
  view->drawFastHLine((int)CXs - 11, (int)CYs, 23, K_WHITE);       // tam ngam
  view->drawFastVLine((int)CXs, (int)CYs - 11, 23, K_WHITE);
  if (!JOY_USE_DPAD) drawVStick();
  for (int i = 0; i < TB_NEXT; i++) {
    if (!tbOn(i)) continue;
    const TBtn& b = TBS[i];
    bool on = (tHeld == i) || (i == TB_AUTO && autoRun) || (i == TB_MENU && menuOpen);
    if (i == TB_JUMP) { drawJumpBtn(b, on); continue; }
    if (i == TB_PUT) {
      if (isGun(selItem)) drawActionBtn(b, on, true);
      else drawPlaceBtn(b, on);
      continue;
    }
    if (i == TB_PAUSE) { drawIconBtn(b, 1, on); continue; }
    if (i == TB_INV) { drawIconBtn(b, 2, on); continue; }
    if (i == TB_CAM) { drawIconBtn(b, 3, on); continue; }
    if (i == TB_MENU) { drawIconBtn(b, 0, on); continue; }
    if (i == TB_SCOPE) { drawIconBtn(b, 4, on || scopeOn); continue; }
    if (i == TB_RELOAD) { drawIconBtn(b, 5, on || gunReloadT > 0); continue; }
    if (i == TB_SKILL) { drawIconBtn(b, 6, on || weaponSkillCd[selItem] > 0); continue; }
    tShade(b.x, b.y, b.w, b.h);
    view->drawRect(b.x, b.y, b.w, b.h, on ? K_YELLOW : C565(200, 200, 210));
    int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
    uint16_t c = on ? K_YELLOW : K_WHITE;
    switch (i) {
      case TB_UP: view->fillTriangle(cx, cy - 7, cx - 8, cy + 5, cx + 8, cy + 5, c); break;
      case TB_DN: view->fillTriangle(cx, cy + 7, cx - 8, cy - 5, cx + 8, cy - 5, c); break;
      case TB_LF: view->fillTriangle(cx - 7, cy, cx + 5, cy - 8, cx + 5, cy + 8, c); break;
      case TB_RT: view->fillTriangle(cx + 7, cy, cx - 5, cy - 8, cx - 5, cy + 8, c); break;
      case TB_AUTO:
        view->fillTriangle(cx, cy - 8, cx - 6, cy - 2, cx + 6, cy - 2, c);
        view->fillTriangle(cx, cy - 1, cx - 6, cy + 5, cx + 6, cy + 5, c); break;
    }
  }
}


#undef tft

static bool blockCraftReady = false;
static uint32_t blockCraftLastFrame = 0;

bool blockCraftInit() {
  if (blockCraftReady) return true;
  view = new (std::nothrow) FB16(VW, VH);
  hb = new (std::nothrow) FB16(320, 32);
  if (!view || !hb || !view->getBuffer() || !hb->getBuffer() || !blockCraftTft.pixels) {
    Serial.println("Block Craft framebuffer allocation failed");
    return false;
  }
  fsOk = true;
  randomSeed(esp_random());
  genTextures();
  loadCfg();
  mt.k = -1;
  mt.i = 0;
  mt.t = 0;
  refreshSlots();
  beginPano();
  gstate = M_TITLE;
  blockCraftTft.fillScreen(K_BLACK);
  menuFrame(0.016f, true);
  blockCraftLastFrame = millis();
  blockCraftReady = true;
  return true;
}

void blockCraftTick(uint32_t now) {
  if (!blockCraftReady) return;
  float dt = (now - blockCraftLastFrame) / 1000.0f;
  blockCraftLastFrame = now;
  if (dt > 0.05f) dt = 0.05f;
  if (dt < 0.001f) dt = 0.001f;
  if (gstate == M_PLAY) {
    if (TOUCH_TAP_ACT && tType == 2 && !tMoved && !tLong && now - tStart >= TAP_MS) tLong = true;
    held['0'] = TOUCH_TAP_ACT && tType == 2 && tLong && !isGun(selItem);
    held['5'] = tHeld == TB_PUT || (TOUCH_TAP_ACT && tType == 2 && tLong && isGun(selItem));
    held['2'] = autoRun || tHeld == TB_UP;
    held['8'] = tHeld == TB_DN;
    held['1'] = tHeld == TB_LF;
    held['3'] = tHeld == TB_RT;
    jumpHeld = tHeld == TB_JUMP || joySw;
    playFrame(dt, 20);
  } else if (gstate == M_TITLE || gstate == M_SLOTS || gstate == M_CREATE || gstate == M_HELP) {
    menuFrame(dt, true);
  } else if (gstate == M_WIN) {
    winFrame(dt);
  }
}

void blockCraftCopyFrame(uint16_t* destination, uint16_t width, uint16_t height) {
  if (!destination || !blockCraftTft.pixels || !width || !height) return;
  for (uint16_t y = 0; y < height; y++) {
    uint16_t sourceY = (uint32_t)y * BC_DISPLAY_H / height;
    for (uint16_t x = 0; x < width; x++) {
      uint16_t sourceX = (uint32_t)x * BC_DISPLAY_W / width;
      destination[(size_t)y * width + x] = blockCraftTft.pixels[(size_t)sourceY * BC_DISPLAY_W + sourceX];
    }
  }
}

void blockCraftTouchDown(int x, int y, uint32_t now) {
  if (!blockCraftReady) return;
  if (gstate == M_PLAY) playDown(x, y, now);
  else menuTap(x, y);
}

void blockCraftTouchMove(int x, int y, uint32_t now) {
  (void)now;
  if (!blockCraftReady || gstate != M_PLAY) return;
  if (tType == 5) stickSet(x, y);
  if (tType == 2) {
    if (!tMoved && !tLong && abs(x - tSx) + abs(y - tSy) > 10) {
      tMoved = true;
      tLx = x;
      tLy = y;
    }
    if (tMoved || tLong) {
      yaw -= (x - tLx) * TOUCH_SENS;
      pitch -= (y - tLy) * TOUCH_SENS;
      pitch = constrain(pitch, -1.2f, 1.2f);
      tLx = x;
      tLy = y;
    }
  }
}

void blockCraftTouchUp(int x, int y, uint32_t now) {
  (void)x;
  (void)y;
  if (!blockCraftReady) return;
  if (gstate == M_PLAY) {
    if (tType == 1) jumpHeld = false;
    else if (tType == 5) joyS = joyF = stickKx = stickKy = 0;
    else if (tType == 2) {
      if (tLong) held['0'] = held['5'] = false;
      else if (TOUCH_TAP_ACT && !tMoved && now - tStart < TAP_MS && !deadUntil) tapUse();
    }
  }
  touchRelease();
}

void blockCraftStop() {
  if (!blockCraftReady) return;
  if (savingOn) saveGame();
  trainMode = false;
  closeWorldFile();
  savingOn = false;
  touchRelease();
  menuOpen = false;
  beginPano();
  refreshSlots();
  gstate = M_TITLE;
  menuStripDirty = true;
}