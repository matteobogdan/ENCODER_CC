int ledpin = 4;
int pushbutton = 7;
int TIP120pin = 9; 
int potPin = A0;    // Pin analogico per il potenziometro 

int val = 0;
int lastval = 0;
int ledstate = 0;
int motstate = 0;
int vel;

void setup() {
  Serial.begin(9600);
  pinMode(ledpin, OUTPUT);
  pinMode(pushbutton, INPUT);
  pinMode(TIP120pin, OUTPUT);
  // Il pin A0 non richiede pinMode perché è analogico di default
}

void loop() {
  val = digitalRead(pushbutton);

  // Rileva la pressione del pulsante 
  if (val == 1 && val != lastval) {
    ledstate = !ledstate;   
    motstate = !motstate;    

    if (motstate == 1) {
      // 1. Leggi il potenziometro e mappa il valore 
      int maxVel = map(analogRead(potPin), 0, 1023, 0, 255); 
      
      digitalWrite(ledpin, HIGH);
      // 2. Rampa di accelerazione fino al valore impostato dal potenziometro 
      for(vel = 0; vel <= maxVel; vel++){
        analogWrite(TIP120pin, vel);
        delay(30); 
        Serial.println(vel);
      }
    } 
    else {
      // Recupero la velocità attuale per la rampa di discesa
      int currentVel = map(analogRead(potPin), 0, 1023, 0, 255);
      
      digitalWrite(ledpin, LOW);
      // 3. Rampa di frenata (Slide 16)
      for(vel = currentVel; vel >= 0; vel--){
        analogWrite(TIP120pin, vel);
        delay(30);
        Serial.println(vel);
      }
    }
  }

  lastval = val;
  delay(50);
}
