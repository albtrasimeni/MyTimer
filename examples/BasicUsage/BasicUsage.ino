/**
 * @file BasicUsage.ino
 * @brief Esempio di utilizzo della libreria MyTimer con gestione priorità.
 * * In questo scenario, gestiamo due LED su un Arduino Nano:
 * - LED 1: Alta priorità, lampeggio veloce (200ms).
 * - LED 2: Priorità standard, lampeggio lento (1000ms).
 */

#include <MyTimer.h>

// Definizione dei pin per Arduino Nano
const int LED1_PIN = 2; // LED ad alta priorità
const int LED2_PIN = 3; // LED a priorità standard

// Istanza dei timer
MyTimer timerLed1;
MyTimer timerLed2;

void setup() {
    Serial.begin(9600);
    
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);

    // Avviamo il primo timer: 200ms, Priorità 10 (Alta)
    timerLed1.start(200, 10);
    
    // Avviamo il secondo timer: 1000ms, Priorità 1 (Bassa)
    timerLed2.start(1000, 1);

    Serial.println("Sistema MyTimer avviato...");
    Serial.print("Intervallo LED2 impostato a: ");
    Serial.print(timerLed2.getInterval());
    Serial.println(" ms");
}

void loop() {
    // Controllo LED 1 (Priorità Alta)
    if (timerLed1.check()) {
        digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
        // Nota: Il metodo check() applica automaticamente la logica Anti-Drift
    }

    // Controllo LED 2 (Priorità Bassa)
    if (timerLed2.check()) {
        digitalWrite(LED2_PIN, !digitalRead(LED2_PIN));
        
        // Esempio d'uso dei log: mostriamo la priorità sulla seriale
        Serial.print("Switch LED 2 avvenuto. Priorità task: ");
        Serial.println(timerLed2.getPriority());
    }

    // Esempio di utilizzo del metodo remaining()
    // Se volessimo sapere quanto manca al prossimo scatto del LED lento:
    /*
    unsigned long restano = timerLed2.remaining();
    if (restano > 0 && restano % 100 == 0) {
        // Logica per display o feedback
    }
    */
}