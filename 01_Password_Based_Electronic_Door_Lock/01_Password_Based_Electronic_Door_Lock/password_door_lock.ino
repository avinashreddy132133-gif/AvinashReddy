
#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int lockPin = 10;
const int greenLED = 11;
const int redLED = 12;
const int buzzer = 13;

String password = "1234";
String entered = "";

void setup() {
  pinMode(lockPin, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(lockPin, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);

  Serial.begin(9600);
  Serial.println("Enter Password:");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '#') {
      if (entered == password) {
        Serial.println("Correct Password");
        digitalWrite(lockPin, HIGH);
        digitalWrite(greenLED, HIGH);
        tone(buzzer, 1000, 200);

        delay(5000);

        digitalWrite(lockPin, LOW);
        digitalWrite(greenLED, LOW);
      }
      else {
        Serial.println("Wrong Password");
        digitalWrite(redLED, HIGH);
        tone(buzzer, 500, 1000);
        delay(1000);
        digitalWrite(redLED, LOW);
        noTone(buzzer);
      }

      entered = "";
      Serial.println("Enter Password:");
    }
    else if (key == '*') {
      entered = "";
      Serial.println("Password Cleared");
    }
    else {
      entered += key;
      Serial.print("*");
    }
  }
}
