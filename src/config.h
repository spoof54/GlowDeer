// Réglages du renne aux yeux animés. Tout ce qui se change sans toucher au code est ici.
#pragma once

// ---- Câblage ------------------------------------------------------------------------
// Les deux écrans partagent SCL, SDA, DC, RST, BLK, VCC et GND ; seul CS est séparé.
// La carte se choisit dans platformio.ini (env supermini, xiao_c3, xiao_s3 ou esp32).
#if defined(CARTE_XIAO_C3)             // Seeed XIAO ESP32-C3 : chargeur de batterie intégré (≈ 380 mA)
#define CARTE_NOM  "xiao_c3"
#define PIN_SCLK    8   // D8
#define PIN_MOSI   10   // D10
#define PIN_DC      5   // D3
#define PIN_RST     6   // D4
#define PIN_CS_G   21   // D6
#define PIN_CS_D   20   // D7
#define PIN_BL      7   // D5
#define PIN_NEZ     2   // D0
#define PIN_PIR    -1   // 4 (D2) si un AM312 est branché
#define PIN_VBAT   -1   // 3 (D1) si le pont 220k/220k de mesure batterie est câblé
#elif defined(CARTE_XIAO_S3)           // Seeed XIAO ESP32-S3 : chargeur intégré lent (≈ 100 mA), plutôt pour une petite LiPo
#define CARTE_NOM  "xiao_s3"
#define PIN_SCLK    7   // D8
#define PIN_MOSI    9   // D10
#define PIN_DC      4   // D3
#define PIN_RST     5   // D4
#define PIN_CS_G    2   // D1
#define PIN_CS_D    3   // D2
#define PIN_BL      6   // D5
#define PIN_NEZ    43   // D6
#define PIN_PIR    -1   // 44 (D7) si un AM312 est branché
#define PIN_VBAT   -1   // 1 (D0) si le pont 220k/220k de mesure batterie est câblé
#elif defined(CARTE_ESP32)             // ESP32 classique (DevKit 30/38 broches, WROOM) + module de charge TP4056
#define CARTE_NOM  "esp32"
#define PIN_SCLK   18
#define PIN_MOSI   23
#define PIN_DC     16
#define PIN_RST    17
#define PIN_CS_G    5
#define PIN_CS_D   22
#define PIN_BL      4
#define PIN_NEZ    13
#define PIN_PIR    -1   // 27 si un AM312 est branché
#define PIN_VBAT   -1   // 34 si le pont 100k/100k de mesure batterie est câblé
#else                                  // ESP32-S3 Super Mini ou toute carte ESP32-S3 (+ module de charge TP4056)
#define CARTE_NOM  "supermini"
#define PIN_SCLK   12   // SCL des deux écrans
#define PIN_MOSI   11   // SDA des deux écrans
#define PIN_DC      4
#define PIN_RST     5
#define PIN_CS_G   10   // écran de l'œil gauche (gauche du renne)
#define PIN_CS_D    9   // écran de l'œil droit
#define PIN_BL      6   // BLK / BL des deux écrans (rétroéclairage, PWM)
#define PIN_PIR    -1   // 7 si un détecteur AM312 est branché (réveil au passage), -1 sinon
#define PIN_VBAT   -1   // 1 si le pont 100k/100k de mesure batterie est câblé, -1 sinon
#define PIN_NEZ     2   // DIN de la LED WS2812B du nez (résistance 330 Ω en série), -1 sans nez lumineux
#endif

// ---- Écrans ------------------------------------------------------------------------
#define SPI_FREQ        40000000   // 80000000 possible si les fils font moins de 10 cm
#define ENVOI_COMMUN    1          // 1 : une seule image envoyée aux deux écrans à la fois (miroir fait par l'écran droit) ;
                                   // 0 : deux envois, miroir calculé (si l'œil droit affiche n'importe quoi)
#define ROTATION_G      2          // 0..3, par quart de tour : régler avec l'écran de test
#define ROTATION_D      2          // (flèche verte vers le haut de la tête)
#define SENS_G          1          // 1 / -1 : inverser si la pupille part vers l'arrière quand elle devrait aller devant
#define SENS_D         -1
#define LUMINOSITE      190        // 0..255
#define ECRAN_TEST_S    4          // durée de l'écran de test à la mise sous tension (0 = aucun)

// ---- Style de l'œil ----------------------------------------------------------------------
// 2 = réaliste : iris brun texturé qui glisse sur un blanc d'œil fixe (croissant blanc en haut à l'arrière, comme la
//     pièce blanche d'origine), reflets de cornée, paupières à bord arrondi. Textures : outils/oeil_realiste.py puis
//     outils/exporter_textures.py (régénère src/textures_oeil.h)
// 1 = « créateur » : grand œil sombre qui remplit la fenêtre, reflet en arc
// 0 = dessin animé : blanc d'œil + iris bleu plus petit
#define STYLE           2          // au premier démarrage ; ensuite l'appli ou Home Assistant le change
#define TEINTE_YEUX     0          // style 2 : 0 brun, 1 noisette, 2 vert, 3 bleu, 4 gris, 5 violet, 6 rose, 7 or

// ---- Animation (premier démarrage, en % ; réglable ensuite dans l'appli) ----------------
#define ANIM_VIVACITE   100        // 30..200 : fréquence des mouvements du regard
#define ANIM_AMPLITUDE  100        // 40..140 : jusqu'où l'œil regarde
#define ANIM_CLIGNEMENT 100        // 30..250 : fréquence des clignements
#define ANIM_PUPILLE    100        // 70..130 : taille de la pupille
#define CR_FOND         0x07, 0x09, 0x10   // presque noir bleuté (œil noir d'origine)
#define CR_IRIS         0x12, 0x1E, 0x36   // bleu nuit très sombre
#define CR_IRIS_BAS     0x26, 0x46, 0x78   // bleu plus clair en bas de l'iris (comme sur les photos du créateur)
#define CR_IRIS_R       96
#define CR_PUPILLE_R    58
#define CR_REGARD_MAX   16                 // l'œil remplit la fenêtre : petits mouvements seulement

// ---- Dessin de l'œil, style 0 (pixels ; 7,4 px par mm, fenêtre visible ≈ Ø235 px) ------
#define CENTRE_X        120
#define CENTRE_Y        120
#define IRIS_R          58
#define PUPILLE_R       27
#define REGARD_MAX      34         // déplacement maxi de l'iris
#define COUL_BLANC      0xF2, 0xE8, 0xD4
#define COUL_IRIS       0x3A, 0x52, 0x70
#define COUL_IRIS_BORD  0x16, 0x20, 0x2C
#define COUL_IRIS_CLAIR 0x5E, 0x7E, 0xA2
#define COUL_PAUPIERE   0xCD, 0xB6, 0xA7   // beige des coupelles (PLA Geeetech beige)
#define COUL_CILS       0x4A, 0x2A, 0x1C

// ---- Nez lumineux (valeurs du premier démarrage, modifiables ensuite dans Home Assistant) ---------
#define NEZ_ALLUME      1
#define NEZ_COULEUR_R   255
#define NEZ_COULEUR_V   12
#define NEZ_COULEUR_B   0
#define NEZ_LUMINOSITE  140        // 0..255 (rouge plein = 12 mA environ)
#define NEZ_EFFET       1          // 0 fixe, 1 pulsation, 2 clignote, 3 scintille, 4 arc-en-ciel

// ---- GlowDeer : point d'accès WiFi + appli web de pilotage (web.h) ---------------------
#define PA_ACTIF        1            // 0 = pas de point d'accès
#define PA_NOM          "GlowDeer"   // nom du WiFi à choisir sur le téléphone
#define PA_MDP          "glowdeer"   // 8 caractères minimum ; "" = WiFi ouvert (déconseillé : n'importe quel voisin pilote le renne)
#define BATTERIE_EXTERNE 1          // 1 = alimenté par une batterie externe USB (power bank) : réglable aussi dans l'appli
                                     // jamais de veille profonde ni de point d'accès coupé, sinon la batterie se coupe (courant trop faible)
#define PA_DUREE_MIN    20           // coupé après 20 min sans téléphone connecté (≈ 80 mA économisés) ; 0 = toujours allumé
                                     // pour le rallumer : éteindre / rallumer le renne, ou un passage devant l'AM312

// ---- Réseau maison + Home Assistant (réglés dans l'appli ; src/secrets.h facultatif pour pré-remplir) ---
#define NOM_RESEAU      "glowdeer"   // nom sur le réseau : http://glowdeer.local, OTA pio run -t upload --upload-port glowdeer.local
#ifndef VERSION_RENNE                // le workflow de publication la donne depuis l'étiquette Git (v1.4 -> "1.4")
#define VERSION_RENNE   "1.4.1"
#endif
#define DEPOT_GITHUB    "spoof54/GlowDeer"   // mises à jour en ligne : releases de ce dépôt ("" = aucune)

// ---- Programmation horaire ----------------------------------------------------------------
#define NB_PLAGES       4
#define FUSEAU          "CET-1CEST,M3.5.0,M10.5.0/3"   // France (heure d'été comprise) ; réglable dans l'appli

// ---- Économie d'énergie --------------------------------------------------------------
#define VEILLE_S        90         // avec PIR : s'endort après ce délai sans passage (veille profonde si ni réseau maison
                                   // ni point d'accès allumé ; sinon yeux et nez éteints mais toujours joignable)
#define VBAT_COUPURE_MV 3400       // avec mesure batterie : ferme les yeux et dort sous ce seuil
