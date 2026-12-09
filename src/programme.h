// Programmation horaire : jusqu'à NB_PLAGES plages où le renne est allumé (yeux + nez), éteint en dehors.
// L'heure vient d'Internet (NTP) avec le WiFi maison, sinon du téléphone à chaque ouverture de l'appli GlowEyes ;
// elle tient ensuite toute seule, veille profonde comprise, mais se perd si on coupe l'interrupteur.
// Le renne n'agit qu'au début et à la fin d'une plage : entre les deux, on peut toujours l'allumer ou l'éteindre à la main.
// Seul (sans WiFi maison ni point d'accès allumé), il dort en veille profonde jusqu'au début de la plage suivante.
#pragma once
#include <time.h>
#include <sys/time.h>

struct Plage { uint8_t jours; uint16_t debut, fin; };   // jours : bit 0 = lundi … bit 6 = dimanche ; minutes depuis minuit
struct {
  bool actif = false; uint8_t n = 0; Plage p[NB_PLAGES];
  char tz[48] = FUSEAU;                                  // fuseau au format POSIX
  int8_t dernier = -1;                                   // dernier état voulu appliqué (-1 = aucun)
  uint32_t tVerif = 0;
} P;

void etatProg();

bool heureConnue() { return time(nullptr) > 1735689600; }   // après le 01/01/2025

static bool dansPlage(const Plage& p, const tm& t) {
  if (p.debut == p.fin || !p.jours) return false;
  const int j = (t.tm_wday + 6) % 7, hier = (j + 6) % 7, m = t.tm_hour * 60 + t.tm_min;
  if (p.debut < p.fin) return (p.jours >> j & 1) && m >= p.debut && m < p.fin;
  return ((p.jours >> j & 1) && m >= p.debut) || ((p.jours >> hier & 1) && m < p.fin);   // passe minuit
}

static int voulu(time_t quand) {
  tm t; localtime_r(&quand, &t);
  for (int i = 0; i < P.n; i++) if (dansPlage(P.p[i], t)) return 1;
  return 0;
}

int programmeVoulu() {                                   // -1 : pas de programmation (ou heure inconnue), 0 éteint, 1 allumé
  if (!P.actif || P.n == 0 || !heureConnue()) return -1;
  return voulu(time(nullptr));
}

uint32_t secondesAvantAllumage() {                       // 0 si aucune plage dans les 8 jours
  if (programmeVoulu() != 0) return 0;
  const time_t t0 = time(nullptr);
  for (uint32_t s = 60 - t0 % 60; s < 8 * 86400UL; s += 60) if (voulu(t0 + s)) return s;
  return 0;
}

static void appliquerProgramme(int v) {
  Serial.printf("programmation : %s\n", v ? "allumage" : "extinction");
  allumerYeux(v); N.on = v;
  sauver(); etatYeux(); etatNez();
}

void programmeBoucle(uint32_t t) {
  if (t - P.tVerif < 2000) return;
  P.tVerif = t;
  const int v = programmeVoulu();
  if (v >= 0 && v != P.dernier) appliquerProgramme(v);
  P.dernier = v;
}

void appliquerFuseau() { setenv("TZ", P.tz, 1); tzset(); }

void programmeSauver() {
  prefs.putBool("p_on", P.actif); prefs.putUChar("p_n", P.n); prefs.putBytes("p_pl", P.p, sizeof(P.p)); prefs.putString("p_tz", P.tz);
}

void programmeCharger() {
  P.actif = prefs.getBool("p_on", false); P.n = min<int>(prefs.getUChar("p_n", 0), NB_PLAGES);
  if (prefs.getBytes("p_pl", P.p, sizeof(P.p)) != sizeof(P.p)) P.n = 0;
  String tz = prefs.getString("p_tz", FUSEAU); strlcpy(P.tz, tz.c_str(), sizeof(P.tz));
  appliquerFuseau();
}

void reglerHeure(time_t t) {                             // heure envoyée par le téléphone
  if (t < 1735689600) return;
  timeval tv = {t, 0}; settimeofday(&tv, nullptr);
  P.tVerif = 0;                                          // réévaluer tout de suite
}

// {"actif": true, "tz": "CET-1CEST,…", "plages": [{"j": 127, "d": 960, "f": 1380}, …]}
void commandeProg(JsonVariantConst d) {
  if (d["actif"].is<bool>()) P.actif = d["actif"];
  if (d["tz"].is<const char*>()) { strlcpy(P.tz, d["tz"], sizeof(P.tz)); appliquerFuseau(); }
  if (d["plages"].is<JsonArrayConst>()) {
    P.n = 0;
    for (JsonVariantConst pl : d["plages"].as<JsonArrayConst>()) {
      if (P.n >= NB_PLAGES) break;
      P.p[P.n++] = {uint8_t(pl["j"] | 127), uint16_t(constrain(pl["d"] | 0, 0, 1439)), uint16_t(constrain(pl["f"] | 0, 0, 1439))};
    }
  }
  P.dernier = -1; P.tVerif = 0;
  programmeSauver(); etatProg();
}

void remplirProg(JsonObject d) {
  d["actif"] = P.actif; d["tz"] = P.tz; d["heure"] = heureConnue() ? (uint32_t)time(nullptr) : 0;
  d["voulu"] = programmeVoulu();
  JsonArray a = d["plages"].to<JsonArray>();
  for (int i = 0; i < P.n; i++) { JsonObject o = a.add<JsonObject>(); o["j"] = P.p[i].jours; o["d"] = P.p[i].debut; o["f"] = P.p[i].fin; }
}
