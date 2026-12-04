// Commandes communes à Home Assistant (MQTT) et à l'appli web GlowDeer : même JSON des deux côtés.
//   yeux : {"state":"ON"|"OFF", "brightness":8..255, "effect":"brun"|..., "color":{"r":..,"g":..,"b":..}}
//   nez  : {"state":"ON"|"OFF", "brightness":1..255, "effect":"pulsation"|..., "color":{"r":..,"g":..,"b":..}}
#pragma once
#include <ArduinoJson.h>

void etatYeux();                     // publication MQTT (reseau.h), vide sans réseau
void etatNez();

void commandeYeux(JsonVariantConst d) {
  if (d["effect"].is<const char*>()) {
    for (int i = 0; i < NB_TEINTES; i++) if (strcmp(d["effect"], TEINTE_NOM[i]) == 0) choisirTeinte(i);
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
  d["effect"] = teinteIdx >= 0 ? TEINTE_NOM[teinteIdx] : "personnalisée";
}

// animation : {"style": 0..2 ou "réaliste"…, "vivacite": 30..200, "amplitude": 40..140, "clignement": 30..250, "pupille": 70..130}
void etatAnim();
void commandeAnim(JsonVariantConst d) {
  if (d["style"].is<int>()) A.style = constrain(d["style"].as<int>(), 0, NB_STYLES - 1);
  else if (d["style"].is<const char*>()) for (int i = 0; i < NB_STYLES; i++) if (strcmp(d["style"], STYLE_NOMS[i]) == 0) A.style = i;
  if (d["vivacite"].is<int>()) A.vivacite = constrain(d["vivacite"].as<int>(), 30, 200);
  if (d["amplitude"].is<int>()) A.amplitude = constrain(d["amplitude"].as<int>(), 40, 140);
  if (d["clignement"].is<int>()) A.clignement = constrain(d["clignement"].as<int>(), 30, 250);
  if (d["pupille"].is<int>()) A.pupille = constrain(d["pupille"].as<int>(), 70, 130);
  R2.prochain = 0; E.prochainRegard = 0;                                // nouveau regard tout de suite
  sauver(); etatAnim();
}

void remplirAnim(JsonObject d) {
  d["style"] = A.style; d["style_nom"] = STYLE_NOMS[A.style];
  d["vivacite"] = A.vivacite; d["amplitude"] = A.amplitude; d["clignement"] = A.clignement; d["pupille"] = A.pupille;
}

void remplirNez(JsonObject d) {
  d["state"] = N.on ? "ON" : "OFF"; d["brightness"] = N.lum; d["color_mode"] = "rgb";
  d["color"]["r"] = N.r; d["color"]["g"] = N.g; d["color"]["b"] = N.b; d["effect"] = NEZ_EFFETS[N.effet];
}
