#include <Servo.h> //Servo bibliotheek toevoegen

Servo myServo; // Servo-object

const int switchPin1 = 2; // mijn studentnummer
const int switchPin2 = 3;
const int switchPin3 = 4;
 
const int ledRed = 11; 
const int ledGreen = 10; 

const int servo = 5;
const int piezoPin = 9;

int switchState1 = 0; 
int switchState2 = 0;
int switchState3 = 0;
int switchCheck1 = 0;
int switchCheck2 = 0;
int switchCheck3 = 0;
 
//pincode memory
int mem1 = 0;
int mem2 = 0;
int mem3 = 0;
int counter = 0; // telt ingevoerde cijfers of invoerpogingen

void setup() {
  Serial.begin(9600);
  myServo.attach(5);   // verbindt de servo met Arduino's digitale pin 6


  pinMode(switchPin1, INPUT);
  pinMode(switchPin2, INPUT);
  pinMode(switchPin3, INPUT);
  pinMode(ledRed, OUTPUT);
  pinMode(ledGreen, OUTPUT);
}

void loop() {
  switchState1 = digitalRead(switchPin1);  // de digitale status van de pin,(dat kan 1 of 0 zijn)
 
 
  if (switchState1 != switchCheck1) {// de code alleen wordt uitgevoerd als de schakelaar van status is veranderd
    if (switchState1 == HIGH) {//als de knop is ingedrukt
      if (counter == 0) {  // als 1 keer wordt ingerudkt 
        mem1 = 1;   // wordt mem1 op 1 gezet
      }
      if (counter == 1) {
        mem2 = 1;
      }
      if (counter == 2) {
        mem3 = 1;
      }
      counter++; //De counter wordt met 1 verhoogd bij elke knopdruk
      Serialschrijf();
    }
  }
  switchCheck1 = switchState1;  // huidige stand opslagen in switchCheck1 (om de volgende keer te detecteren of de status is veranderd)
 
  switchState2 = digitalRead(switchPin2);
 
  if (switchState2 != switchCheck2) {
    if (switchState2 == HIGH) {
      if (counter == 0) {
        mem1 = 2;
      }
      if (counter == 1) {
        mem2 = 2;
      }
      if (counter == 2) {
        mem3 = 2;
      }
      counter++;
      Serialschrijf();
    }
  }
  switchCheck2 = switchState2;
 
 
  switchState3 = digitalRead(switchPin3);
 
  if (switchState3 != switchCheck3) {
    if (switchState3 == HIGH) {
      if (counter == 0) {
        mem1 = 3;
      }
      if (counter == 1) {
        mem2 = 3;
      }
      if (counter == 2) {
        mem3 = 3;
      }
      counter++;
      Serialschrijf();
    }
  }
  switchCheck3 = switchState3;
 
  if (counter == 3) {
    if (mem1 == 1 && mem2 == 3 && mem3 == 1)  //code goed geraden 
    
    
    {
      digitalWrite(ledGreen, HIGH);
      delay(3000);
      digitalWrite(ledGreen, LOW);
      tone(9, 200);  // tweede gtal is een frequentie
      delay(1000);
      noTone(9); 
      delay(1000);
      tone(9, 2000); 
      delay(1000);
      noTone(9);
      delay(1000);
      tone(9, 4000);
      delay(1000);
      noTone(9);
      myServo.write(180);  
      codeReset();
 
    } else  // code fout
    {
      digitalWrite(ledRed, HIGH);
      delay(500);
      digitalWrite(ledRed, LOW);
      delay(500);
      digitalWrite(ledRed, HIGH);
      delay(500);
      digitalWrite(ledRed, LOW);
      delay(500);
      digitalWrite(ledRed, HIGH);
      delay(500);
      digitalWrite(ledRed, LOW);
 
      tone(9, 100);
      delay(1000);
      noTone(9);
 
      myServo.write(0);
      delay(200);
      codeReset();
    }
  }
}
 
void Serialschrijf() {//om de seriele monitor de goeien dingen te laten zien
  Serial.print("counter: ");
  Serial.println(counter);
  Serial.print("memory: ");
  Serial.print(mem1);
  Serial.print("-");
  Serial.print(mem2);
  Serial.print("-");
  Serial.println(mem3);
}
void codeReset() {
  mem1 = 0;
  mem2 = 0;
  mem3 = 0;
  counter = 0;
  noTone(9);
}
 
