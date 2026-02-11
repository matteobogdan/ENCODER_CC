// --- PIN ---
int ledpin = 4;
int pushbutton = 7;
int TIP120pin = 9;
int potPin = A0;
int encoderPin = 2; // Assicurati che l'encoder sia sul pin 2

// --- VARIABILI ---
int val = 0;
int lastval = 0;
int motstate = 0;
int lastEncoderState = LOW;
const int foriDisco = 20; 
const int tempoMisura = 100; // Tempo di lettura per ogni step (ms)

void setup() {
  Serial.begin(9600);
  pinMode(ledpin, OUTPUT);
  pinMode(pushbutton, INPUT);
  pinMode(TIP120pin, OUTPUT);
  pinMode(encoderPin, INPUT_PULLUP); // Pullup per stabilizzare il segnale
  
  Serial.println("SISTEMA PRONTO - Premere pulsante per rampa e test RPM");
}

void loop() {
  val = digitalRead(pushbutton);

  if (val == HIGH && val != lastval) {
    motstate = !motstate;    

    if (motstate == 1) {
      digitalWrite(ledpin, HIGH);
      int maxVel = map(analogRead(potPin), 0, 1023, 0, 255);
      
      Serial.print("--- INIZIO RAMPA FINO A: "); Serial.println(maxVel);

      // CICLO FOR: Ogni singolo step da 0 a maxVel
      for(int vel = 0; vel <= maxVel; vel++) {
        analogWrite(TIP120pin, vel); // Imposta la velocità attuale
        
        // --- MISURAZIONE VELOCITA' IN QUESTO STEP ---
        int impulsi = 0;
        unsigned long startMicros = millis();
        
        // Conta gli impulsi per soli 100ms per non rallentare troppo la rampa
        while (millis() - startMicros < tempoMisura) {
          int currentState = digitalRead(encoderPin);
          if (currentState == HIGH && lastEncoderState == LOW) {
            impulsi++;
          }
          lastEncoderState = currentState;
        }

        // Calcolo RPM adattato ai 100ms:
        // (impulsi * 10 per arrivare a 1 sec) * 60 secondi / fori disco
        float rpm = (impulsi * (1000 / tempoMisura) * 60.0) / foriDisco;

        // --- STAMPA OGNI SINGOLO STATO ---
        Serial.print("PWM: "); Serial.print(vel);
        Serial.print(" | Impulsi: "); Serial.print(impulsi);
        Serial.print(" | RPM: "); Serial.println(rpm);
      }
      Serial.println("--- RAMPA COMPLETATA ---");

    } else {
      // Spegnimento immediato o rampa di discesa
      digitalWrite(ledpin, LOW);
      analogWrite(TIP120pin, 0);
      Serial.println("MOTORE FERMO");
    }
  }

  lastval = val;
  delay(50);
}