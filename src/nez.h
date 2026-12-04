// Nez lumineux : une LED WS2812B dans le museau, sous le nez imprimé en translucide. Inclus par main.cpp.
#pragma once

static const char* const NEZ_EFFETS[] = {"fixe", "pulsation", "clignote", "scintille", "arc-en-ciel"};
static const int NB_NEZ_EFFETS = 5;

struct {
  bool on = NEZ_ALLUME;
  uint8_t r = NEZ_COULEUR_R, g = NEZ_COULEUR_V, b = NEZ_COULEUR_B, lum = NEZ_LUMINOSITE, effet = NEZ_EFFET;
  uint32_t dernierRGB = 0xFFFFFFFF;
  float scint = 1;
} N;

static void roue(float h, uint8_t& r, uint8_t& g, uint8_t& b) {      // teinte 0..1 -> couleur pure
  float x = h * 6; int i = int(x) % 6; float f = x - floorf(x);
  uint8_t p = 0, q = lroundf(255 * (1 - f)), u = lroundf(255 * f);
  switch (i) { case 0: r = 255; g = u; b = p; break; case 1: r = q; g = 255; b = p; break; case 2: r = p; g = 255; b = u; break;
               case 3: r = p; g = q; b = 255; break; case 4: r = u; g = p; b = 255; break; default: r = 255; g = p; b = q; }
}

void majNez(uint32_t t, bool visible) {
#if PIN_NEZ >= 0
  float k = 1; uint8_t r = N.r, g = N.g, b = N.b;
  switch (N.effet) {
    case 1: k = 0.30f + 0.70f * sq(0.5f + 0.5f * sinf(t * (2 * PI / 1800.f))); break;               // respire
    case 2: k = (t % 900) < 450 ? 1.f : 0.05f; break;                                                // clignote
    case 3: if (random(100) < 18) N.scint = random(55, 101) / 100.f; k = N.scint; break;            // bougie
    case 4: roue((t % 6000) / 6000.f, r, g, b); break;                                               // arc-en-ciel
  }
  if (!N.on || !visible) k = 0;
  const float s = k * N.lum / 255.f;
  uint8_t R = lroundf(r * s), G = lroundf(g * s), B = lroundf(b * s);
  uint32_t v = (R << 16) | (G << 8) | B;
  if (v != N.dernierRGB) { rgbLedWrite(PIN_NEZ, R, G, B); N.dernierRGB = v; }
#endif
}
