/*
Teclado MUsical com ESP32
*/

// Frequência das notas na quinta oitava
#define C  523
#define D  587
#define E  659
#define F  698
#define G  784
#define A  880
#define B  988

#define C_PIN 23
#define D_PIN 22
#define E_PIN 21
#define F_PIN 19
#define G_PIN 18
#define A_PIN 5
#define B_PIN 4
#define BUZZER_PIN 25
#define LED_PIN 2

void setup() {
  Serial.begin(115200);

  int pins[7] = {C_PIN, D_PIN, E_PIN, F_PIN, G_PIN, A_PIN, B_PIN};
  
  for (int i = 0; i < 7; i++) {
    pinMode(pins[i], INPUT_PULLUP);
  }
  
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Display 7 segmentos
  pinMode(26, OUTPUT); // 1
  pinMode(27, OUTPUT); // 6
  pinMode(12, OUTPUT); // 7
  pinMode(33, OUTPUT); // 2
  pinMode(1, OUTPUT); // 3
  pinMode(13, OUTPUT); // 4
  pinMode(32, OUTPUT); // 5

  Serial.println("Teclado Musical iniciado!");
}

void loop() {
  int notes[7] = {C, D, E, F, G, A, B};
  int pins[7]  = {C_PIN, D_PIN, E_PIN, F_PIN, G_PIN, A_PIN, B_PIN};

  // Array com as funções para exibir cada nota no display
  void (*display[7])() = {displayC, displayD, displayE, displayF, displayG, displayA, displayB};

  String names[7] = {"C", "D", "E", "F", "G", "A", "B"};
  bool somePressured = false;

  for (int i = 0; i < 7; i++) {
    if (digitalRead(pins[i]) == LOW) {
      delay(20); // debounce
      if (digitalRead(pins[i]) == LOW) {
        tone(BUZZER_PIN, notes[i], 100);

        digitalWrite(LED_PIN, HIGH); // acende LED integrado ao tocar nota
        display[i]();

        Serial.print("Tocando nota: ");
        Serial.println(names[i]);

        somePressured = true;
        break;
      }
    }
  }

  if (!somePressured) {
    noTone(BUZZER_PIN);
    digitalWrite(12, LOW);
    digitalWrite(LED_PIN, LOW);
    clearDisplay();
  }
}

void displayC() {
  digitalWrite(26, HIGH);
  digitalWrite(33, LOW);
  digitalWrite(1, LOW);
  digitalWrite(13, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, LOW);
}

void displayD() {
  digitalWrite(26, HIGH);
  digitalWrite(33, HIGH);
  digitalWrite(1, HIGH);
  digitalWrite(13, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, LOW);
}

void displayE() {
  digitalWrite(26, HIGH);
  digitalWrite(33, LOW);
  digitalWrite(1, LOW);
  digitalWrite(13, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, HIGH);
}

void displayF() {
  digitalWrite(26, HIGH);
  digitalWrite(33, LOW);
  digitalWrite(1, LOW);
  digitalWrite(13, LOW);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, HIGH);
}

void displayG() {
  digitalWrite(26, HIGH);
  digitalWrite(33, LOW);
  digitalWrite(1, HIGH);
  digitalWrite(13, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, HIGH);
}

void displayA() {
  digitalWrite(26, HIGH);
  digitalWrite(33, HIGH);
  digitalWrite(1, HIGH);
  digitalWrite(13, LOW);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, HIGH);
}

void displayB() {
  digitalWrite(26, HIGH);
  digitalWrite(33, HIGH);
  digitalWrite(1, HIGH);
  digitalWrite(13, HIGH);
  digitalWrite(32, HIGH);
  digitalWrite(27, HIGH);
  digitalWrite(12, HIGH);
}

void clearDisplay() {
  digitalWrite(26, LOW);
  digitalWrite(33, LOW);
  digitalWrite(1, LOW);
  digitalWrite(13, LOW);
  digitalWrite(32, LOW);
  digitalWrite(27, LOW);
  digitalWrite(12, LOW);
}