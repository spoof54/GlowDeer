// Commandes communes à Home Assistant (MQTT) et à l'appli web GlowEyes : même JSON des deux côtés.
//   yeux : {"state":"ON"|"OFF", "brightness":8..255, "effect":"brun"|...|"arc-en-ciel", "color":{"r":..,"g":..,"b":..}}
//   nez  : {"state":"ON"|"OFF", "brightness":1..255, "effect":"pulsation"|..., "color":{"r":..,"g":..,"b":..}}
#pragma once
#include <ArduinoJson.h>

void etatYeux();                     // publication MQTT (reseau.h), vide sans réseau
void etatNez();

void commandeYeux(JsonVariantConst d) {
  if (d["effect"].is<const char*>()) {
    for (int i = 0; i < NB_TEINTES; i++) if (strcmp(d["effect"], TEINTE_NOM[i]) == 0) choisirTeinte(i);
    if (strcmp(d["effect"], "arc-en-ciel") == 0) choisirArcEnCiel();
  } else if (d["color"].is<JsonObjectConst>()) choisirRGB(d["color"]["r"], d["color"]["g"], d["color"]["b"]);
  if (d["brightness"].is<int>()) { E.lum = constrain(d["brightness"].as<int>(), 8, 255); if (E.yeuxOn && !E.endormi) luminosite(E.lum); }
  if (d["state"].is<const char*>()) allumerYeux(strcmp(d["state"], "ON") == 0);
  sauver(); etatYeux();
}

void commandeNez(JsonVariantConst d) {
  if (d["effect"].is<const char*>()) for (int i = 0; i < NB_NEZ_EFFETS; i++) if (strcmp(d["effect"], NEZ_EFFETS[i]) == 0) N.effet = i;
  if (d["color"].is<JsonObjectConst>()) { N.r = d["color"]["r"]; N.g = d["color"]["g"]; N.b = d["color"]["b"]; }
  if (d["brightness"].is<int>()) N.lum = constrain(d["brightness"].as<int>(), 1, 255);
  if (d["state"].is<const char*>()) N.on = strcmp(d["state"], "ON") == 0;
  sauver(); etatNez();
}

void remplirYeux(JsonObject d) {
  uint8_t c[3]; couleurYeux(c);
  d["state"] = E.yeuxOn ? "ON" : "OFF"; d["brightness"] = E.lum; d["color_mode"] = "rgb";
  d["color"]["r"] = c[0]; d["color"]["g"] = c[1]; d["color"]["b"] = c[2];
  d["effect"] = teinteIdx >= 0 ? TEINTE_NOM[teinteIdx] : teinteIdx == TEINTE_ARC ? "arc-en-ciel" : "personnalisée";
}

// animation : {"caractere": 0..2 ou "calme" | "normal" | "vif", "style": 0..2 ou "réaliste" | "manga" | "chibi"}
void etatAnim();
void commandeAnim(JsonVariantConst d) {
  if (d["caractere"].is<int>()) choisirCaractere(d["caractere"].as<int>());
  else if (d["caractere"].is<const char*>())
    for (int i = 0; i < NB_CARACTERES; i++) if (strcmp(d["caractere"], CARACTERES[i].nom) == 0) choisirCaractere(i);
  if (d["style"].is<int>()) A.style = constrain(d["style"].as<int>(), 0, NB_STYLES - 1);
  else if (d["style"].is<const char*>()) for (int i = 0; i < NB_STYLES; i++) if (strcmp(d["style"], STYLES[i]) == 0) A.style = i;
  R2.prochain = 0;                                                      // nouveau regard tout de suite
  sauver(); etatAnim();
}

void remplirAnim(JsonObject d) {
  d["caractere"] = A.caractere; d["caractere_nom"] = CARACTERES[A.caractere].nom; d["style"] = A.style; d["style_nom"] = STYLES[A.style];
}

void remplirNez(JsonObject d) {
  d["state"] = N.on ? "ON" : "OFF"; d["brightness"] = N.lum; d["color_mode"] = "rgb";
  d["color"]["r"] = N.r; d["color"]["g"] = N.g; d["color"]["b"] = N.b; d["effect"] = NEZ_EFFETS[N.effet];
}
