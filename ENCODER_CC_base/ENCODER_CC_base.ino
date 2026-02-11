// --- DEFINIZIONE PIN ---
int ledpin = 4;       // Pin del LED di segnalazione
int pushbutton = 7;   // Pin del pulsante (input)
int TIP120pin = 9;    // Pin PWM collegato alla base del transistor TIP120 per gestire il motore

// --- VARIABILI DI STATO ---
int val = 0;          // Memorizza lo stato attuale del pulsante (HIGH o LOW)
int lastval = 0;      // Memorizza lo stato del pulsante al ciclo precedente 

int ledstate = 0;     // Stato logico del LED (0 = spento, 1 = acceso)
int motstate = 0;     // Stato logico del motore (0 = fermo, 1 = in funzione)

int vel;             

void setup() {
  Serial.begin(9600);           
  pinMode(ledpin, OUTPUT);      // Imposta il pin del LED come uscita
  pinMode(pushbutton, INPUT);   // Imposta il pin del pulsante come ingresso
  pinMode(TIP120pin, OUTPUT);   // Imposta il pin del motore come uscita
}

void loop() {
  // Legge il valore digitale dal pulsante
  val = digitalRead(pushbutton);
  
  // Serial.println(val);

  // LOGICA DI RILEVAMENTO PRESSIONE (Edge Detection)
  // Controlla se il pulsante è premuto (val == 1) E se prima non lo era (val != lastval)
  if (val == 1 && val != lastval) {
    ledstate = !ledstate;   // Inverte lo stato del LED (se era 0 diventa 1 e viceversa)
    motstate = !motstate;   // Il motore segue lo stato del LED
  
    // --- FASE DI ACCENSIONE (RAMPA DI ACCELERAZIONE) ---
    if (motstate == 1) {
      digitalWrite(ledpin, HIGH); // Accende il LED
      Serial.println("Avvio Motore: Accelerazione...");
      
      // Ciclo for: aumenta la velocità da 0 a 255 (massimo PWM)
      for(vel = 0; vel <= 255; vel++){
        analogWrite(TIP120pin, vel); // Invia il segnale PWM al transistor
        delay(50);                   // Pausa di 50ms tra ogni incremento (totale rampa ~12.7 secondi)
        Serial.print("Velocita': ");
        Serial.println(vel);
      }
    }
    // --- FASE DI SPEGNIMENTO (RAMPA DI DECELERAZIONE) ---
    else if(ledstate == 0){
      digitalWrite(ledpin, LOW);  // Spegne il LED
      Serial.println("Arresto Motore: Decelerazione...");
      
      // Ciclo for: diminuisce la velocità da 255 a 0
      for(vel = 255; vel >= 0; vel--){
        analogWrite(TIP120pin, vel); // Invia il segnale PWM decrescente
        delay(50);                   // Pausa tra ogni decremento
        Serial.print("Velocita': ");
        Serial.println(vel);
      }
    }
  }

  // Aggiorna lastval con il valore attuale per il prossimo ciclo del loop
  lastval = val;

  delay(100);
}