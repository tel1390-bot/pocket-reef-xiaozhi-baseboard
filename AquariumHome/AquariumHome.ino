#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <math.h>

// Ported to XIAOZHI AI BASEBOARD V1 + ESP32-S3 N16R8 (pocket-reef V30).
// ST7789 240x240 on the baseboard: SCK=21, MOSI=47, CS=41, DC=40, RST=45, BLK=42.
// BOOT stays on GPIO0; the baseboard WS2812 (GPIO48), INMP441 and MAX98357A
// are not used by this firmware and are left untouched.
constexpr uint8_t PIN_TFT_SCK  = 21;
constexpr uint8_t PIN_TFT_MOSI = 47;
constexpr uint8_t PIN_TFT_CS   = 41;
constexpr uint8_t PIN_TFT_DC   = 40;
constexpr uint8_t PIN_TFT_RST  = 45;
constexpr uint8_t PIN_TFT_BLK  = 42;
struct Bounds;
struct Wander;
constexpr int W = 240, H = 240;
constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
constexpr uint16_t EYE_INK = rgb(226, 217, 139);
constexpr uint16_t FIN_INK = rgb(195, 222, 214);
Adafruit_ST7789 screen(&SPI, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);
GFXcanvas16 canvas(W, H);

struct Fish {
  float x, y, speed, phase;
  int direction;
  uint8_t scale;
  uint16_t color;
  uint32_t nextSpit;
  uint8_t burstRemaining;
};
Fish fish[] = {
  { 12, 145, 17, 0.1f,  1, 2, rgb(169, 220, 215), 0, 0},
  {116,  70, 15, 4.8f, -1, 1, rgb(208, 197, 232), 0, 0}
};
struct Bubble { float x, y, speed, phase; uint8_t radius; };
Bubble bubbles[3];
struct MouthBubble { float x, y, vx, speed, age, phase; bool active; };
MouthBubble mouthBubbles[24] = {};
// BOOT 投喂：从水面撒下的鱼食颗粒，缓慢下沉，生物靠近即吃掉
struct Food { float x, y, vx, sink, phase; bool active; };
Food foods[48] = {};
uint32_t foodDropUntil = 0;
uint32_t emittedBubbles = 0;
uint32_t lastFrame = 0, lastLog = 0, frames = 0;
struct Wander { float x, y, vx, vy, tx, ty; uint32_t next; int direction; };
Wander swimmers[3] = {};
uint32_t avoidedMoves = 0, edgePasses = 0;
float crabX = 178, crabY = 220;
int crabDirection = -1;
float crabSpeed = 20;
uint32_t nextCrabChoice = 0;
bool canMove(int i, float x, float y);
#include "PhoneControl.h"
struct Bounds { float left, right, top, bottom; };
Bounds swimBounds(int i, float x, float y) {
  return i < 2 ? Bounds{x, x + (i == 0 ? 84 : 42), y - 10, y + (i == 0 ? 27 : 19)}
               : Bounds{x - 18, x + 18, y - 17, y + 17};
}
bool swimOverlap(int i, float x, float y, int j, float ox, float oy) {
  Bounds a = swimBounds(i, x, y), b = swimBounds(j, ox, oy);
  if (a.right < 0 || a.left >= W || b.right < 0 || b.left >= W) return false;
  constexpr float gap = 6;
  return a.left < b.right + gap && a.right + gap > b.left &&
         a.top < b.bottom + gap && a.bottom + gap > b.top;
}
bool bodiesOverlap(Bounds a, Bounds b, float gap = 6) {
  if (a.right < 0 || a.left >= W || b.right < 0 || b.left >= W) return false;
  return a.left < b.right + gap && a.right + gap > b.left &&
         a.top < b.bottom + gap && a.bottom + gap > b.top;
}
Bounds crabBounds(float x) { return {x - 1, x + 37, crabY, crabY+15}; }
bool bottomRoom(Bounds body) {
  if(seamBlocks(3,body.left+1,body.top))return false;
  for (int j = 0; j < 3; ++j)
    if (fishVisible(j) && bodiesOverlap(body, swimBounds(j, swimmers[j].x, swimmers[j].y))) return false;
  return true;
}
void updateBottom(float dt, float t) {
  if (!fishInTank(3) || seamControlled(3)) return;
  uint32_t now = (uint32_t)(t * 1000);
  if (!nextCrabChoice || (int32_t)(now - nextCrabChoice) >= 0) {
    crabSpeed = random(18, 29);
    if (nextCrabChoice && crabX > 8 && crabX + 38 < W - 8 && random(0, 3) == 0) crabDirection = -crabDirection;
    nextCrabChoice = now + random(3500, 8000);
  }
  float cy=fminf(220,crabY+16*dt);
  if(bottomRoom({crabX-1,crabX+37,cy,cy+15}))crabY=cy;
  float cx = crabX + crabDirection * crabSpeed * dt;
  if (finishAtEdge(3, cx)) return;
  // 缸壁：螃蟹同样撞到外沿回头（右侧跨屏时由 finishAtEdge 接管）
  if (crabDirection < 0 && cx < 1) { cx = 1; crabDirection = 1; }
  if (crabDirection > 0 && cx > W - 37) { cx = W - 37; crabDirection = -1; }
  if (bottomRoom(crabBounds(cx))) crabX = cx;
  else crabDirection = -crabDirection;
}
bool canMove(int i, float x, float y) {
  if(seamBlocks(i,x,y))return false;
  Bounds body = swimBounds(i, x, y);
  if (fishVisible(3) && bodiesOverlap(body, crabBounds(crabX))) return false;
  for (int j = 0; j < 3; ++j) {
    if (j != i && fishVisible(j) && swimOverlap(i, x, y, j, swimmers[j].x, swimmers[j].y)) return false;
  }
  return true;
}
void updateSwimmers(float dt, uint32_t now) {
  const float speeds[] = {17, 15, 13};
  float desiredY[3] = {};
  for (int i = 0; i < 3; ++i) {
    if (!fishInTank(i) || seamControlled(i)) continue;
    Wander &m = swimmers[i];
    if (!m.direction) m.direction = 1;
    if (!m.next || (int32_t)(now - m.next) >= 0) {
      int bodyWidth = i == 0 ? 84 : i == 1 ? 42 : 36;
      if (m.next && m.x > 8 && m.x + bodyWidth < W - 8 && random(0, 3) == 0) m.direction = -m.direction;
      m.vx = speeds[i] * (0.85f + random(0, 31) / 100.0f);
      float targetY = random(i < 2 ? 24 : 28, i < 2 ? 183 : 203);
      // Vary depth freely around a preferred composition: small above, large below.
      if (i == 0) targetY = targetY * 0.4f + 145 * 0.6f;
      if (i == 1) targetY = targetY * 0.4f + 70 * 0.6f;
      m.ty = targetY;
      m.next = now + random(4500, 10000);
    }
    // 有鱼食时游向最近的一颗；接近后放开方向，避免一直冲到边界回绕
    if (now <= foodDropUntil) {
      Food *nearest = nullptr;
      float best = 1e9f;
      int bodyWidth = i == 0 ? 84 : i == 1 ? 42 : 36;
      float centerX = m.x + bodyWidth / 2.0f;
      for (auto &q : foods) {
        if (!q.active) continue;
        float d = fabsf(q.x - centerX) + fabsf(q.y - m.y) * 0.6f;
        if (d < best) { best = d; nearest = &q; }
      }
      if (nearest) {
        m.ty = nearest->y - 10;
        float dx = nearest->x - centerX;
        if (fabsf(dx) > 14) {
          // 距离较远才朝鱼食转向
          m.direction = dx > 0 ? 1 : -1;
          m.next = now + random(700, 1200); // 短暂保持，到点后重新决策
        } else {
          // 已接近鱼食：交给正常随机游动，避免撞墙式来回穿越
          m.next = 0;
        }
      }
    }
    desiredY[i] = fmaxf(-8, fminf(8, (m.ty - m.y) * 0.35f));
  }
  // Predict approaching bodies, including the full tail and wave envelope.
  // Separate vertically early; keep horizontal motion only while there is room.
  for (int i = 0; i < 3; ++i) for (int j = i + 1; j < 3; ++j) {
    if (!fishInTank(i) || !fishInTank(j) || seamControlled(i) || seamControlled(j)) continue;
    Wander &a = swimmers[i], &b = swimmers[j];
    Bounds ba = swimBounds(i, a.x, a.y), bb = swimBounds(j, b.x, b.y);
    bool closeX = ba.left < bb.right + 52 && ba.right + 52 > bb.left;
    float centerA = a.y + (i < 2 ? 8.5f : 0), centerB = b.y + (j < 2 ? 8.5f : 0);
    float delta = centerB - centerA;
    if (closeX && fabsf(delta) < 57) {
      float sign = delta >= 0 ? 1.0f : -1.0f;
      float push = (57 - fabsf(delta)) * 0.6f;
      desiredY[i] -= sign * push;
      desiredY[j] += sign * push;
    }
  }
  for (int i = 0; i < 3; ++i) {
    if (!fishInTank(i) || seamControlled(i)) continue;
    Wander &m = swimmers[i];
    float blend = 1.0f - expf(-dt * 2);
    float target = fmaxf(-13, fminf(13, desiredY[i]));
    m.vy += (target - m.vy) * blend;
    float y = fmaxf(i < 2 ? 24 : 28, fminf(fmaxf(i < 2 ? 182 : 202,m.y), m.y + m.vy * dt));
    if (canMove(i, m.x, y)) m.y = y;
    else { m.vy = 0; avoidedMoves++; }
    // 缸壁：撞到外沿就回头。ESP32 左边缘始终是缸壁；右边缘跨屏时由
    // finishAtEdge 交给手机（上面 continue），未跨屏时同样是缸壁。
    int leftPad = i == 2 ? 18 : 0;
    int rightPad = i == 0 ? 84 : i == 1 ? 42 : 18;
    float x = m.x + m.direction * (m.vx > 0 ? m.vx : speeds[i]) * dt;
    if (finishAtEdge(i, x)) continue;
    bool bounced = false;
    if (m.direction < 0 && x < leftPad) { x = leftPad; m.direction = 1; m.next = 0; bounced = true; }
    if (m.direction > 0 && x > W - rightPad) { x = W - rightPad; m.direction = -1; m.next = 0; bounced = true; }
    if (canMove(i, x, m.y)) { m.x = x; if (bounced) edgePasses++; }
    else avoidedMoves++;
  }
}

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println("REEF_LINK_STABLE_V31 boot: large fish below, small fish above, simple octopus, white crab; fish, octopus and crab bubbles; avoidance and wall bounce");
  pinMode(PIN_TFT_BLK, OUTPUT);
  digitalWrite(PIN_TFT_BLK, HIGH);
  SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);
  screen.init(W, H, SPI_MODE0);
  screen.setSPISpeed(10000000);
  screen.setRotation(2);
  screen.fillScreen(ST77XX_BLACK);
  if (!canvas.getBuffer()) {
    Serial.println("REEF_LINK_STABLE_V31 framebuffer allocation failed");
    screen.setTextColor(ST77XX_WHITE);
    screen.setCursor(10, 30);
    screen.print("Framebuffer error");
    while (true) delay(1000);
  }
  canvas.setTextWrap(false);
  for (auto &b : bubbles) {
    b = {(float)random(10, 231), (float)random(12, 221),
         (float)random(9, 19), random(0, 628) / 100.0f, (uint8_t)random(1, 3)};
  }
  swimmers[0].x = fish[0].x; swimmers[0].y = fish[0].y; swimmers[0].direction = 1;
  swimmers[1].x = fish[1].x; swimmers[1].y = fish[1].y; swimmers[1].direction = -1;
  swimmers[2].x = 113; swimmers[2].y = 204;
  lastFrame = millis();
  fish[0].nextSpit = lastFrame + 900;
  fish[1].nextSpit = lastFrame + 2200;
  phoneSetup();
}

void drawPlants(float t) {
  const int roots[] = {15, 32, 62, 164, 199, 220};
  for (int i = 0; i < 6; ++i) {
    int height = 46 + (i * 17) % 44;
    int px = roots[i], py = 228;
    for (int h = 3; h <= height; h += 3) {
      float sway = sinf(h * 0.24f + t * 1.1f + i) * (0.7f + h * 0.035f);
      int x = roots[i] + (int)sway, y = 228 - h;
      canvas.drawLine(px, py, x, y, i % 3 ? rgb(45, 94, 76) : rgb(39, 76, 72));
      if (h % 12 == 0) canvas.drawLine(x, y, x + ((h / 12) % 2 ? 3 : -3), y - 4, rgb(45, 94, 76));
      px = x; py = y;
    }
  }
  for (int i = 0; i < 36; ++i)
    canvas.drawPixel((i * 37 + 11) % W, 229 + (i * 7) % 10, i % 3 ? 0x2104 : 0x4208);
}

void drawOctopus(float t) {
  int cx = (int)swimmers[2].x;
  int cy = (int)(swimmers[2].y + sinf(t * 1.1f) * 2);
  // A few character strokes, with no mascot face or filled body.
  canvas.setTextSize(1);
  canvas.setTextColor(rgb(144, 203, 212));
  canvas.setCursor(cx - 15, cy - 12); canvas.print(" ___ ");
  canvas.setCursor(cx - 15, cy - 4); canvas.print("(~~~)");
  for (int arm = 0; arm < 4; ++arm) {
    int root = cx - 9 + arm * 6;
    int px = root, py = cy + 4;
    for (int seg = 1; seg <= 4; ++seg) {
      int x = root + (int)(sinf(t * 2.2f - seg * 0.7f + arm) * seg * 0.45f);
      int y = cy + 4 + seg * 2;
      canvas.drawLine(px, py, x, y, rgb(196, 221, 218));
      px = x; py = y;
    }
  }
}

void creatureBubbles(uint32_t now, float t) {
  static uint32_t nextOctopus = 2700, nextCrab = 1400;
  static uint8_t crabBurst = 0;
  bool crab = (int32_t)(now - nextCrab) >= 0;
  bool octopus = (int32_t)(now - nextOctopus) >= 0;
  for (int kind = 0; kind < 2; ++kind) {
    if (!(kind == 0 ? crab : octopus) || !fishInTank(kind == 0 ? 3 : 2)) continue;
    float x = kind == 0 ? crabX + 17 : swimmers[2].x + 16;
    float y = kind == 0 ? crabY+4 : swimmers[2].y + sinf(t * 1.1f) * 2 - 1;
    bool visible = x > 5 && x < W - 5;
    if (visible) for (auto &b : mouthBubbles) {
      if (b.active) continue;
      b = {x, y, 2.0f, (float)random(18, 25), 0, t + kind, true};
      emittedBubbles++;
      break;
    }
    if (kind == 0) {
      if (visible) { crabBurst = (crabBurst + 1) % 2; nextCrab = now + (crabBurst ? 500 : random(4000, 6500)); }
      else nextCrab = now + 800;
    } else nextOctopus = now + (visible ? random(6000, 9500) : 800);
  }
}

// 点一下 BOOT：在水面随机撒 12 颗鱼食，持续 45 秒内生物会追逐吃掉
void dropFood(uint32_t now) {
  int x = random(60, W - 60);
  int dropped = 0;
  for (auto &q : foods) {
    if (q.active) continue;
    q = {(float)(x + random(-14, 15)), (float)random(8, 30),
         (random(0, 200) - 100) / 10.0f, (float)random(35, 65) / 10.0f,
         random(0, 628) / 100.0f, true};
    if (++dropped >= 12) break;
  }
  foodDropUntil = now + 45000;
  Serial.printf("REEF_BOOT_FEED dropped=%d at_x=%d\n", dropped, x);
}
// 鱼食下沉、漂流；生物嘴部靠近即吃掉
void updateFood(float dt, float t, uint32_t now) {
  if (now > foodDropUntil) { for (auto &q : foods) q.active = false; return; }
  for (auto &q : foods) {
    if (!q.active) continue;
    q.y += q.sink * dt;
    q.x += (q.vx + sinf(t * 1.6f + q.phase) * 3) * dt;
    if (q.y > 224 || q.x < 1 || q.x > W - 1) { q.active = false; continue; }
    for (int i = 0; i < 4; ++i) {
      if (!fishVisible(i)) continue;
      // 按身体覆盖范围判断，鱼身扫过即吃掉（比只判嘴部更容易吃到）
      float left, right, top, bottom;
      if (i == 3) { left = crabX; right = crabX + 38; top = crabY; bottom = crabY + 16; }
      else {
        int bw = i == 0 ? 84 : i == 1 ? 42 : 36;
        left = swimmers[i].x - (i == 2 ? 18 : 0);
        right = left + bw;
        top = swimmers[i].y - (i == 2 ? 17 : 10);
        bottom = swimmers[i].y + (i == 0 ? 27 : i == 1 ? 19 : 17);
      }
      if (q.x >= left - 3 && q.x <= right + 3 && q.y >= top - 3 && q.y <= bottom + 3) {
        q.active = false;
        emittedBubbles++;
        break;
      }
    }
  }
}
void drawFood() {
  for (auto &q : foods) {
    if (!q.active) continue;
    canvas.drawPixel((int)q.x, (int)q.y, EYE_INK);
    canvas.drawPixel((int)q.x + 1, (int)q.y, EYE_INK);
  }
}

void drawCrab(float t) {
  int x = (int)crabX;
  int y = (int)crabY;
  canvas.setTextSize(1);
  const char *claws = sinf(t * 4.5f) > 0 ? "Y(oo)Y" : ">(oo)<";
  for (int c = 0; c < 6; ++c) {
    canvas.setCursor(x + c * 6, y);
    canvas.setTextColor(ST77XX_WHITE);
    canvas.write(claws[c]);
  }
  // Six tiny angled legs, with alternating sideways steps.
  for (int leg = 0; leg < 3; ++leg) {
    int step = sinf(t * 6 + leg * 2) > 0 ? 1 : -1;
    int root = x + 9 + leg * 6;
    canvas.drawLine(root, y + 8, root - 3 + step, y + 12, ST77XX_WHITE);
    canvas.drawLine(root + 2, y + 8, root + 4 + step, y + 13, ST77XX_WHITE);
  }
}

// 顶部状态栏：8x8 单色天气图标（WMO 天气代码）
const uint8_t ICON_SUN[8]     = {0x00,0x24,0x18,0x7E,0x7E,0x18,0x24,0x00};
const uint8_t ICON_CLOUD[8]   = {0x00,0x18,0x3C,0x7E,0xFF,0xFF,0x00,0x00};
const uint8_t ICON_RAIN[8]    = {0x00,0x18,0x3C,0x7E,0xFF,0x00,0x24,0x00};
const uint8_t ICON_SNOW[8]    = {0x00,0x18,0x3C,0x7E,0xFF,0x00,0x28,0x7C};
const uint8_t ICON_THUNDER[8] = {0x00,0x18,0x3C,0x7E,0xFF,0x08,0x1C,0x10};
const uint8_t ICON_FOG[8]     = {0x00,0x18,0x3C,0x7E,0xFF,0x00,0x7E,0x00};
const uint8_t* weatherIcon(int code) {
  if (code == 0) return ICON_SUN;
  if (code == 1 || code == 2) return ICON_CLOUD;
  if (code == 3 || code == 45 || code == 48) return ICON_FOG;
  if (code >= 51 && code <= 67) return ICON_RAIN;
  if (code >= 71 && code <= 77) return ICON_SNOW;
  if (code >= 80 && code <= 82) return ICON_RAIN;
  if (code >= 85 && code <= 86) return ICON_SNOW;
  if (code >= 95) return ICON_THUNDER;
  return ICON_CLOUD;
}
// 字号整体放大一倍：8x8 图标放大成 16x16，5x7 字体用 setTextSize(2)
void drawIcon2(int x, int y, const uint8_t *icon) {
  for (int row = 0; row < 8; ++row) {
    uint8_t bits = icon[row];
    for (int col = 0; col < 8; ++col)
      if (bits & (0x80 >> col)) canvas.fillRect(x + col * 2, y + row * 2, 2, 2, ST77XX_WHITE);
  }
}
void drawDegree2(int x, int y) { canvas.drawCircle(x + 2, y + 4, 2, ST77XX_WHITE); }
void drawAmbientBar() {
  canvas.fillRect(0, 0, W, 20, ST77XX_BLACK);
  canvas.setTextSize(2);
  canvas.setTextColor(ST77XX_WHITE);
  canvas.setCursor(3, 2);
  canvas.print(ambientClockText());
  if (ambientWeatherCode < 0) {
    canvas.setCursor(W - 51, 2);
    canvas.print("WX--");
    return;
  }
  char cur[8], rng[16];
  snprintf(cur, sizeof(cur), "%d", ambientTemp);
  snprintf(rng, sizeof(rng), "%d-%d", ambientLow, ambientHigh);
  int blockW = 60 + (int)strlen(cur) * 12 + (int)strlen(rng) * 12;
  int x = W - 3 - blockW, y = 2;
  drawIcon2(x, y, weatherIcon(ambientWeatherCode));
  x += 19;
  canvas.setCursor(x, y); canvas.print(cur);
  x += strlen(cur) * 12;
  drawDegree2(x, y); x += 7;
  canvas.setCursor(x, y); canvas.print("C");
  x += 15;
  canvas.setCursor(x, y); canvas.print(rng);
  x += strlen(rng) * 12;
  drawDegree2(x, y); x += 7;
  canvas.setCursor(x, y); canvas.print("C");
}

void loop() {
  uint32_t now = millis();
  phoneTick(now);
  now = millis();
  if (now - lastFrame < 75) { delay(1); return; }
  float dt = fminf((now - lastFrame) / 1000.0f, 0.25f);
  lastFrame = now;
  float t = now / 1000.0f;
  if (feedRequested) { feedRequested = false; dropFood(now); }
  canvas.fillScreen(ST77XX_BLACK);
  drawPlants(t);
  updateFood(dt, t, now);
  updateBottom(dt, t);
  updateSwimmers(dt, now);
  if (fishVisible(2)) drawOctopus(t);
  if (fishVisible(3)) drawCrab(t);
  creatureBubbles(now, t);
  drawFood();
  for (auto &b : bubbles) {
    b.y -= b.speed * dt;
    if (b.y < -4) { b.y = 225; b.x = random(10, 231); }
    int x = (int)(b.x + sinf(t * 1.4f + b.phase) * 3);
    canvas.drawCircle(x, (int)b.y, b.radius, b.radius > 1 ? 0x5AEB : 0x3186);
  }
  for (auto &b : mouthBubbles) {
    if (!b.active) continue;
    b.age += dt;
    b.y -= b.speed * dt;
    b.x += b.vx * expf(-b.age * 0.8f) * dt;
    if (b.y < -5 || b.age > 9) { b.active = false; continue; }
    int radius = b.age < 0.7f ? 1 : (b.age < 2.2f ? 2 : 3);
    int x = (int)(b.x + sinf(b.age * 2.2f + b.phase) * fminf(b.age, 2.0f));
    canvas.drawCircle(x, (int)b.y, radius, b.age < 3.5f ? 0xBDF7 : 0x6B6D);
  }
  for (auto &f : fish) {
    if (!fishVisible(&f - fish)) continue;
    constexpr int chars = 7;
    int width = chars * 6 * f.scale;
    Wander &motion = swimmers[&f - fish];
    f.x = motion.x; f.y = motion.y;
    f.direction = motion.direction;
    float baseY = f.y + sinf(t * 0.7f + f.phase) * 5
                      + sinf(t * 1.4f + f.phase * 1.3f) * 1.5f;
    const char *body = f.direction > 0 ? "><(((o>" : "<o)))><";
    canvas.setTextColor(f.color);
    canvas.setTextSize(f.scale);
    // A travelling wave runs from head towards tail; the head stays steadier.
    for (int c = 0; c < chars; ++c) {
      int fromHead = f.direction > 0 ? chars - 1 - c : c;
      float amplitude = 0.4f + fromHead * 0.32f;
      float wave = sinf(t * 4.0f - fromHead * 0.8f + f.phase) * amplitude;
      canvas.setCursor((int)(f.x + c * 6 * f.scale), (int)(baseY + wave));
      uint16_t ink = body[c] == 'o' ? EYE_INK : (fromHead >= 5 ? FIN_INK : f.color);
      canvas.setTextColor(ink);
      canvas.write(body[c]);
    }
    int finX = (int)f.x + width / 2;
    int finY = (int)(baseY + sinf(t * 4.0f - 3 * 0.8f + f.phase) * 1.36f) + 7 * f.scale;
    canvas.drawLine(finX, finY, finX + (sinf(t * 5 + f.phase) > 0 ? 2 : -2), finY + 2, FIN_INK);
    float mouthX = f.direction > 0 ? f.x + width - 2 * f.scale : f.x;
    float mouthY = baseY + sinf(t * 4.0f + f.phase) * 0.4f + 3 * f.scale;
    if ((int32_t)(now - f.nextSpit) >= 0) {
      if (mouthX > 5 && mouthX < W - 5) {
        if (!f.burstRemaining) f.burstRemaining = random(2, 4);
        for (auto &b : mouthBubbles) {
          if (b.active) continue;
          b = {mouthX + f.direction * 3, mouthY, f.direction * 7.0f,
               (float)random(18, 26), 0, f.phase, true};
          emittedBubbles++;
          break;
        }
        --f.burstRemaining;
        f.nextSpit = now + (f.burstRemaining ? 420 : random(3500, 6000));
      } else {
        f.nextSpit = now + 400;
      }
    }
  }
  drawAmbientBar();
  screen.drawRGBBitmap(0, 0, canvas.getBuffer(), W, H);
  frames++;
  if (now - lastLog > 5000) {
    lastLog = now;
    Serial.printf("REEF_LINK_STABLE_V31 alive frames=%lu uptime=%lu freeheap=%lu emitted=%lu avoided=%lu wraps=%lu\n",
                  (unsigned long)frames, (unsigned long)now, (unsigned long)ESP.getFreeHeap(),
                  (unsigned long)emittedBubbles, (unsigned long)avoidedMoves, (unsigned long)edgePasses);
  }
}
