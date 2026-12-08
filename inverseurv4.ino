
#include <Keyboard.h>

// ========================================
// MANETTE DE TRANSMISSION
// ARDUINO LEONARDO
// ========================================

// TOUCHES HID

#ifndef KEY_F13
#define KEY_F13 0xF0
#endif

#ifndef KEY_F14
#define KEY_F14 0xF1
#endif

#ifndef KEY_F15
#define KEY_F15 0xF2
#endif

// Pavé numérique 5
const uint8_t TOUCHE_PARKING = KEY_KP_DOT;

// ========================================
// CAPTEURS
// ========================================

const byte capteurs[] = {
  A0, A1, A2, A3, A10
};

const char* noms[] = {
  "RECULER 1 - A0",
  "NEUTRE - A1",
  "PARKING 1 - A2",
  "RECULER 2 - A3",
  "PARKING 2 - A10"
};

const byte NOMBRE = 5;

// ========================================
// PARAMETRES
// ========================================

const int SEUIL = 134;

const unsigned long DEBOUNCE = 30;
const unsigned long DEBUG_INTERVAL = 500;

// ========================================
// MEMOIRE CAPTEURS
// ========================================

bool lecturePrecedente[NOMBRE] = {};
bool etatStable[NOMBRE] = {};

unsigned long changement[NOMBRE] = {};

// ========================================
// MEMOIRE COMMANDES
// ========================================

bool ancienParking = false;
bool ancienAvancer = false;
bool ancienNeutre = false;
bool ancienReculer = false;

unsigned long dernierDebug = 0;

// ========================================
// LECTURE CAPTEURS
// ========================================

bool lireCapteur(byte index) {

  return analogRead(capteurs[index]) < SEUIL;
}

// ========================================
// ANTI-REBOND
// ========================================

void actualiserCapteurs() {

  unsigned long maintenant = millis();

  for (byte i = 0; i < NOMBRE; i++) {

    bool lecture = lireCapteur(i);

    if (lecture != lecturePrecedente[i]) {

      lecturePrecedente[i] = lecture;
      changement[i] = maintenant;
    }

    if (maintenant - changement[i] >= DEBOUNCE) {

      etatStable[i] = lecture;
    }
  }
}

// ========================================
// ENVOI TOUCHES
// ========================================

void envoyerTouche(uint8_t touche, const char* nom) {

  Serial.print("[CLAVIER] ");
  Serial.println(nom);

  Keyboard.write(touche);
}

// ========================================
// ENVOI PARKING
// ========================================

void envoyerParking() {

  Serial.println("[CLAVIER] PARKING - NUMPAD 5");

  Keyboard.press(TOUCHE_PARKING);

  delay(100);

  Keyboard.release(TOUCHE_PARKING);
}

// ========================================
// DIAGNOSTIC SERIE
// ========================================

void afficherDebug() {

  unsigned long maintenant = millis();

  if (maintenant - dernierDebug < DEBUG_INTERVAL) {
    return;
  }

  dernierDebug = maintenant;

  Serial.println();
  Serial.println("======= DIAGNOSTIC =======");

  for (byte i = 0; i < NOMBRE; i++) {

    Serial.print(noms[i]);
    Serial.print(" : ");

    Serial.print(analogRead(capteurs[i]));

    Serial.print(" | ");

    Serial.println(
      etatStable[i] ? "ACTIVE" : "RELACHE"
    );
  }

  Serial.print("PARKING : ");
  Serial.println(ancienParking ? "ACTIF" : "INACTIF");

  Serial.println("==========================");
}

// ========================================
// CONFIGURATION
// ========================================

void setup() {

  Serial.begin(115200);

  for (byte i = 0; i < NOMBRE; i++) {

    pinMode(capteurs[i], INPUT);

    bool etat = lireCapteur(i);

    lecturePrecedente[i] = etat;
    etatStable[i] = etat;

    changement[i] = millis();
  }

  // Clavier USB actif en permanence

  Keyboard.begin();

  // Initialisation sans touche automatique

  ancienParking = etatStable[2] && etatStable[4];

  ancienAvancer = etatStable[0] && etatStable[4];

  ancienNeutre = etatStable[1];

  ancienReculer = etatStable[0] && etatStable[3];

  Serial.println();
  Serial.println("==============================");
  Serial.println(" MANETTE DE TRANSMISSION");
  Serial.println(" ARDUINO LEONARDO");
  Serial.println(" PARKING : NUMPAD 5");
  Serial.println("==============================");
}

// ========================================
// BOUCLE PRINCIPALE
// ========================================

void loop() {

  actualiserCapteurs();

  // ======================================
  // DETECTION DES COMBINAISONS
  // ======================================

  bool parking =
    etatStable[2] && etatStable[4];

  bool avancer =
    etatStable[0] && etatStable[4];

  bool neutre =
    etatStable[1];

  bool reculer =
    etatStable[0] && etatStable[3];

  // ======================================
  // DETECTION DES NOUVEAUX APPUIS
  // ======================================

  bool nouvelAvancer =
    avancer && !ancienAvancer;

  bool nouvelNeutre =
    neutre && !ancienNeutre;

  bool nouvelReculer =
    reculer && !ancienReculer;

  bool changementParking =
    parking != ancienParking;

  // ======================================
  // PARKING PRIORITAIRE
  // ======================================

  if (changementParking) {

    if (parking) {

      Serial.println("[PARKING] ACTIVATION");

    } else {

      Serial.println("[PARKING] DESACTIVATION");
    }

    envoyerParking();
  }

  // ======================================
  // AUTRES COMMANDES
  // ======================================

  else if (!parking) {

    // NEUTRE

    if (nouvelNeutre) {

      envoyerTouche(KEY_F14, "NEUTRE - F14");
    }

    // RECULER

    else if (nouvelReculer) {

      envoyerTouche(KEY_F15, "RECULER - F15");
    }

    // AVANCER

    else if (nouvelAvancer) {

      envoyerTouche(KEY_F13, "AVANCER - F13");
    }
  }

  // ======================================
  // MEMORISATION
  // ======================================

  ancienParking = parking;

  ancienAvancer = avancer;

  ancienNeutre = neutre;

  ancienReculer = reculer;

  // ======================================
  // DEBUG
  // ======================================

  afficherDebug();
}
