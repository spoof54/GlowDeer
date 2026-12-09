// FACULTATIF : le WiFi maison et MQTT se règlent dans l'appli GlowEyes (section « Réseau maison & Home Assistant »).
// Ce fichier sert seulement à pré-remplir ces réglages au premier démarrage : le copier en secrets.h et le remplir.
// secrets.h n'est jamais versionné (.gitignore).
#pragma once
#define WIFI_SSID   "MonWifi"
#define WIFI_MDP    "motdepasse"
#define MQTT_HOTE   "192.168.1.10"     // adresse de Home Assistant (broker Mosquitto)
#define MQTT_PORT   1883
#define MQTT_UTIL   "gloweyes"         // utilisateur MQTT (créé dans HA : Paramètres > Personnes > Utilisateurs)
#define MQTT_MDP    "motdepasse"
// #define OTA_MDP  "motdepasse"       // facultatif : protège la mise à jour ArduinoOTA par le WiFi
