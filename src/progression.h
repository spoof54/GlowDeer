// Progression d'une mise à jour sur les deux yeux : anneau de la couleur des yeux qui se remplit, pourcentage au centre,
// flèche de téléchargement. Vert à la fin si tout va bien, rouge en cas d'échec (puis les yeux reviennent).
// Dessin direct sur les écrans (pas de sprite : la mise à jour en ligne libère sa mémoire). Inclus par main.cpp.
#pragma once

static int progPct = -1;
static uint16_t progCoul = TFT_WHITE;
static bool progYeux = false;                                          // yeux visibles avant la mise à jour
static LGFX_Device* progEcran(int k) { return k == 0 ? (LGFX_Device*)&ecranG : (LGFX_Device*)&ecranD; }

static void progArc(LGFX_Device* e, int de, int a, uint16_t c) {       // portion d'anneau de de % à a %, depuis midi
  if (a <= de) return;
  float a0 = 270 + de * 3.6f, a1 = 270 + a * 3.6f;
  if (a0 >= 360) { a0 -= 360; a1 -= 360; }
  if (a1 <= 360) e->fillArc(120, 120, 112, 98, a0, a1, c);
  else { e->fillArc(120, 120, 112, 98, a0, 360, c); e->fillArc(120, 120, 112, 98, 0, a1 - 360, c); }
}

static void progTexte(LGFX_Device* e, int p) {
  e->fillRect(52, 104, 136, 44, TFT_BLACK);
  e->setFont(&fonts::FreeSansBold18pt7b); e->setTextDatum(textdatum_t::middle_center); e->setTextColor(TFT_WHITE);
  e->drawString(String(p) + "%", 120, 126);
}

void progressionDebut() {
  if (progPct >= 0) return;
  progYeux = yeuxVisibles();
  majNez(0, false);
  communFin();
  ecranG.wakeup(); ecranD.wakeup();
  uint8_t c[3]; couleurYeux(c);
  const int m = max(1, max((int)c[0], max((int)c[1], (int)c[2])));
  progCoul = lgfx::color565(c[0] * 255 / m, c[1] * 255 / m, c[2] * 255 / m);   // teinte des yeux, à pleine intensité
  for (int k = 0; k < 2; k++) {
    LGFX_Device* e = progEcran(k);
    e->startWrite();
    e->fillScreen(TFT_BLACK);
    e->fillArc(120, 120, 112, 98, 0, 360, 0x2124);                     // anneau éteint
    e->fillRect(114, 58, 12, 20, 0xBDF7); e->fillTriangle(102, 76, 138, 76, 120, 94, 0xBDF7);   // flèche vers le bas
    e->fillRoundRect(96, 164, 48, 6, 3, 0xBDF7);
    progTexte(e, 0);
    e->endWrite();
  }
  progPct = 0;
  luminosite(max<int>(E.lum, 80));
}

void progression(int p) {
  if (progPct < 0) progressionDebut();
  p = constrain(p, 0, 100);
  if (p <= progPct) return;
  for (int k = 0; k < 2; k++) {
    LGFX_Device* e = progEcran(k);
    e->startWrite(); progArc(e, progPct, p, progCoul); progTexte(e, p); e->endWrite();
  }
  progPct = p;
}

void progressionFin(bool ok) {
  if (progPct < 0) return;
  for (int k = 0; k < 2; k++) {
    LGFX_Device* e = progEcran(k);
    e->startWrite();
    e->fillArc(120, 120, 112, 98, 0, 360, ok ? 0x2EA9 : 0xE8E4);          // vert ou rouge
    if (ok) progTexte(e, 100);
    else { e->fillRect(52, 104, 136, 44, TFT_BLACK); e->setTextColor(0xE8E4); e->drawString("!", 120, 126); }
    e->endWrite();
  }
  progPct = -1;
  if (ok) { delay(600); return; }                                      // le redémarrage suit
  delay(1500);
  if (progYeux) ouvrirYeux();                                          // échec : les yeux reviennent comme avant
  else { luminosite(0); ecranG.sleep(); ecranD.sleep(); }
}
