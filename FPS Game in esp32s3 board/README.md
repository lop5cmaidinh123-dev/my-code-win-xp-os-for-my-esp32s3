# Blockcraft FPS for ESP32-S3

Voxel survival FPS for an ESP32-S3 and a landscape 320x240 ST7789 display. The
world uses palette-indexed 16x16 pixel-art textures for its main blocks, with
procedural fallback textures for other blocks. The HUD includes a nine-slot
Minecraft-style hotbar and an area banner for sea, plains, desert, corruption,
caves, Nether, and The End. The first-person gun has distinct pixel-art weapon
models built from 3D voxel parts, recoil, and a muzzle flash. Rifle fire reaches
100 world units. The touch HUD adds fire, reload, and 2.2x scope controls, plus
a magazine/reserve counter and reload animation.

Block texture data is stored in `src/block_textures.h` and
`src/block_textures_extra.h`. The supplied texture set adds prismarine variants,
coral, chest faces, sandstone faces, Ebonstone, and animated still/flowing water.
Mob skin atlases from the supplied data are stored in `src/block_textures_mobs.h`
and mapped onto the 3D mob models. Texture sampling keeps palettes compact and
applies distance fog and lighting during rendering. The world generator includes
the vanilla biome set plus the game's custom corruption biome. Additional 3D
enemies include spiders, creepers, and strays. Husk, Phantom, Cave Spider, and
Eater spawning is disabled. The world menu provides two save slots; world and
settings data use LittleFS. Other procedural mobs include witches in swamp
biomes and guardians in ocean water, with distinct attacks, health, and drops.
The overworld has expanded vertical terrain: broad, jagged mountain ranges
rise to snowy or stony peaks, while large cave systems and deep caverns extend
farther below the surface with occasional water and lava pockets.
Weather particles, lightning, clouds, sun/moon, weapon skill arcs, and damage
feedback are rendered as world-space 3D geometry rather than flat screen-space
effects.
The overworld also has rare extreme-weather events: blood moons increase
hostile spawns, snow and sand storms reduce visibility, acid rain and heatwaves
can hurt exposed players, and each event has matching lightweight screen and
sky effects. Buildings provide shelter from damaging weather.

## Display and gamepad wiring

- ST7789: CS GPIO10, RESET GPIO9, DC GPIO8, MOSI GPIO11, SCK GPIO12
- XPT2046 touch (required): CLK GPIO4, DIN GPIO5, DO GPIO6, CS GPIO7
- Optional 1.77-inch ST7735: SCK GPIO15, MOSI GPIO17, CS GPIO40, DC GPIO42;
  RESET and backlight to 3.3V, SDO unconnected. The firmware drives this display
  with software SPI, separate from the main TFT and touch wiring.
- Analog joystick: X GPIO1, Y GPIO2, switch GPIO13
- Buttons: attack GPIO14, use/fire GPIO16, previous GPIO18, next GPIO21,
  inventory GPIO38, menu GPIO39, look/camera GPIO41

The 1.77-inch display wiring assumes an ST7735 controller and an ESP32-S3 board
that exposes GPIO15, GPIO17, GPIO40, and GPIO42. Confirm the controller and pin
availability for your exact module before connecting it; other display
controllers need a driver change.

The five-point touch calibration runs only when no valid calibration is saved;
it repeats until the maximum error is 10 px or less. The AI Hoi OS Windows
XP-inspired shell uses the supplied Bliss Shiba wallpaper, an XP-style user login and PIN
screen, two swipeable desktop pages with matching glossy app icons, a Start
menu, Luna-blue app title bars, and a single-row XP-style bottom taskbar with
a green Start button, app tabs, quick Terminal access, and a clock. Apps
open in matching framed windows with minimize and close controls; their
taskbar button restores a minimized window. Block Craft opens full-screen with
a title bar containing only a close button. Desktop app icons are arranged in
vertical columns. The clock opens quick settings; tap its Wi-Fi row to scan
nearby networks, select one, enter its password, and connect or disconnect.
Successful connections are saved in NVS and attempted again after reboot.
Gemini and Google share the saved Wi-Fi credentials. App icons use the
supplied transparent RGB565 artwork in
`src/app_icons.h`. Tap Start or swipe up on the
desktop to open the XP-style Start menu; swipe horizontally to change desktop
pages. Text-entry screens use a four-row
QWERTY keyboard modeled on the supplied reference. The demo PIN is fixed at
`1234`; it is not a security feature.
Block Craft, Code, Terminal, Google Search, Gemini, and Settings remain
connected to their firmware features. Quick settings provides Wi-Fi controls;
Settings can toggle the mockup's Bluetooth indicator, dim the rendered display, switch between
Vietnamese and English, show display and wallpaper details, and lock the
screen. Language changes are saved in NVS and applied after a restart.
Vietnamese text keeps its diacritics using a glyph fallback backed by the
bundled U8g2 Vietnamese fonts. Brightness is software dimming, saved in NVS;
it does not control the hardware backlight. Routine successes do not generate
pop-up notifications. Actual operation failures use the Windows error dialog;
after a panic, watchdog reset, or brownout, the OS reports the reset after
login.
On first use, connect to Wi-Fi from the clock's quick settings or open Gemini
**Thiết lập** to enter Wi-Fi credentials and a Gemini API key, then tap
**Lưu & kết nối** to verify both Wi-Fi and the Gemini API. Ask questions in the
chat box and tap **Gửi**. The app uses certificate-verified HTTPS and
synchronizes the device clock before connecting. Recent conversation context and messages stay
in RAM; Wi-Fi credentials and the API key can be stored in device NVS. To build
with a firmware-provided key, copy `include/secrets.example.h` to
`include/secrets.h`, replace the placeholder, and rebuild. The local
`secrets.h` is ignored by Git; the firmware-provided key is used only when no
key is already saved in NVS. Anyone who obtains the firmware can extract an
embedded key, so use a restricted key and revoke it if the firmware is shared.
NVS storage is not encrypted by this app, so protect physical access to the
device. Leaving the API-key field blank when saving settings preserves an
existing saved key. Do not upload firmware with **Erase All Flash** if you
need to keep the NVS credentials.
App changes use a buffered slide animation; the transition buffers use PSRAM.
Without PSRAM, the apps still work but transitions are immediate.
The Doge pet remains on the desktop with its left/right animations from
`src/dog_animations_lr.h`: tap to pet it, hold to feed it, and drag it around;
it also wanders and sleeps. Its bond and hunger are saved in NVS.
The **Blender 3D** mini app opens full-screen with a Blender-inspired dark
workspace: top menus and tools, a central 3D viewport, a right-side scene list
and transform panel, and a bottom timeline. Its startup splash offers **New
Scene**, **Open Recent**, or **Continue**; use **File** to reopen it. The title
bar has only a close button. This is a lightweight editor, not the full desktop
Blender application. **ADD**, **SEL**, and **DEL** manage up to four objects;
**OBJ** cycles cube, sphere, and cone; **MAT** cycles colors. **MODE** cycles
camera, move, rotate, scale, vertex-edit, and light controls. Drag the viewport
to adjust the active mode; **AX** chooses X/Y/Z and **-**/**+** make precise
adjustments. The compact X/Y/Z/scale rows in the right panel select a transform
channel; use **-**/**+** to adjust it. In vertex mode, tap a visible vertex
before dragging or using **-**/**+**. **PAUSE**/**AUTO** toggle camera rotation.
**S1** cycles three scene slots; **SAVE** and **LOAD** store or restore the
complete scene, including transform values, in LittleFS.
The City game uses an original low-poly player model with facial and clothing
details, separate body parts, and an animated walk cycle.
The Code app has an on-screen keyboard and local, lightweight interpreters for
a subset of Python and C/C++. Tap **PY**/**C/C++** to select a language, **DEMO**
to load an example, **RUN** to execute it on the ESP32-S3, and **SAVE** to keep
the source across reboots (`.py` or `.cpp` for new files). The supported subset
includes numeric variables and arithmetic, comparisons and logical operators,
compound assignments and C/C++ increment/decrement operators, Python
`if`/`elif`/`else`, `while` and
`for ... in range(...)`, and C/C++ `if`/`else`, `while`, and classic `for`
loops. Python uses indentation; C/C++ blocks require braces. `break` and
`continue` work inside loops. Output supports Python `print(...)` and C/C++
`printf(...)` or `cout << ...`. Programs are limited to 1200 source characters,
128 executed simple statements, 100 iterations per loop, and 420 output
characters. This is not a full compiler or language runtime: functions other
than a C/C++ `main()` wrapper, imports, libraries, strings as general-purpose
values, and arbitrary C/C++/Python programs are not supported.
Terminal accepts a small set of commands including `help`, `clear`, `game`,
`wifi`, and `browser`. The Google app uses a native LVGL search screen and
fetches Google Search results over certificate-verified HTTPS, reusing the
Wi-Fi settings saved for Gemini. It does not render web pages or support Google
account sign-in. The optional small TFT shows system branding.

The ST7789 and XPT2046 use separate SPI buses. The supplied game is configured
for the touchscreen; an optional joystick can be enabled with `PAD_ENABLE` in
`src/main.ino`.

The XPT2046 resistive touch controller reports one touch point at a time; true
simultaneous multi-touch requires a multi-touch capacitive controller/display.
Tap a target to attack or use the selected item; press and hold on the game
view to mine blocks (or continuously fire a selected gun). The cube button
places/uses the selected item, or fires when a gun is selected. Tap the menu
icon to reveal pause, inventory, and camera icons; tap it again to hide them.
The menu stays open while selecting one of these actions. Gun controls for scope,
reload, and weapon skills use icons as well. Empty magazines begin reloading
automatically when fired; reserve ammo is shown beside the loaded rounds.
Jump and place/fire buttons sit together in the lower-right corner; scope and
reload are directly above them when a gun is selected.

The **SKILL** touch button appears for guns and swords. Each weapon has its own
cooldown and attack: pistol quickdraw, rifle three-round burst, shotgun blast,
raygun piercing beam, and distinct sword sweeps, shockwaves, counter, dash,
fire cone, or End teleport strike. The skill button shows its remaining
cooldown. Weapon-specific hit and skill effects are drawn around the reticle.

## Build and upload from VS Code

Open this project folder in VS Code with the PlatformIO IDE extension installed.
Connect the ESP32-S3 with a USB data cable, then run **Terminal > Run Task >
ESP32-S3: Upload firmware**. This task builds the project and uploads it; it is
also the default **Ctrl+Shift+B** task. To build without uploading, run
**ESP32-S3: Build firmware** instead.

The upload port is left on automatic detection so a stale COM port is not
selected. If automatic detection does not find the board, identify its port in
PlatformIO's Devices view and set `upload_port = COMx` under the environment in
`platformio.ini`. The project requires Adafruit GFX, Adafruit ST7789,
XPT2046_Touchscreen, U8g2_for_Adafruit_GFX, ArduinoJson, and an ESP32-S3
partition layout with LittleFS enabled.

## Bluetooth mouse and keyboard on Windows

Bluetooth advertising starts automatically when the ESP32 boots. For first
pairing, open **PC Control** from the second desktop page or the Start menu,
then in Windows open **Settings > Bluetooth & devices > Add device >
Bluetooth** and select **ESP32 PC Control**. Keep the ESP32 powered on and
Bluetooth enabled. Once Windows reports that it is connected, drag on the
touchpad area to move the cursor; tap it or use the left/right click buttons
to click. The on-screen QWERTY keyboard sends letters, numbers, Space, Tab,
Backspace, and Enter as Bluetooth HID keystrokes. Shift toggles uppercase. The
keyboard sends ASCII using a US QWERTY layout; Vietnamese diacritics are not
sent directly.

The **BT** button in PC Control opens Bluetooth management. Use **Ghep moi /
Noi lai** to resume advertising if Windows cannot find the device, or **Ngat
ket noi** to stop advertising. If Windows has a stale pairing, remove
**ESP32 PC Control** from its Bluetooth device list and pair it again. The USB
connection is for power/upload and is not used to send mouse or keyboard input.
