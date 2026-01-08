#define PINP1 A3
#define PINP2 A4
#define PINSOL A0

#define PINE1 A1
#define PINE2 A2
int e1, e2 = 0;
int e1v, e2v = 0;

#define fmult 0.5
int p1, p2 = 0;
float f = 0;
float dc = 0;

/*
#include <Servo.h> //how to include a library reference
#define PINSER 9

int spos = 60;
int epos = 110;
Servo myservo;  // create servo object to control a servo
int pos = 0;    // variable to store the servo position
*/

void setup() {
  pinMode(PINP1, INPUT);
  pinMode(PINP2, INPUT);
  pinMode(PINSOL, OUTPUT);
  //myservo.attach(PINSER);
  pinMode(PINE1, INPUT);
  pinMode(PINE2, INPUT);

  Serial.begin(9600);

  //pos = spos;
}

void loop() {
  p1 = constrain(map(analogRead(PINP1), 10, 1013, 0, 100), 0, 100);
  p2 = constrain(map(analogRead(PINP2), 10, 1013, 0, 100), 0, 100);

  Serial.print(p1);
  Serial.print(" ");
  Serial.print(p2);
  Serial.print(" ");

  e1 = analogRead(PINE1);
  Serial.print("   e1: ");
  Serial.print(e1);
  Serial.print(" ");

  e2 = analogRead(PINE2);
  Serial.print(" e2: ");
  Serial.print(e2);
  Serial.print(" ");

  e1v = constrain(map(e1,350,800,0,100),0,100);
  e2v = constrain(map(e2,550,800,0,100),0,100);


  f = -16 + 30 * log((100-e1v) + 3);
  f = f * fmult;
  dc = e2v;

  Serial.print(" f: ");
  Serial.print(f);
  Serial.print(" dc: ");
  Serial.print(dc);
  Serial.print(" ");

  
  digitalWrite(PINSOL, HIGH);
  delay(1000 / f * (dc / 200));

  /*
  for(int i=0;i<=(1000/f*(dc/255));i++){
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    Serial.print(pos);

    Serial.print(" ");
  }
  */

  digitalWrite(PINSOL, LOW);
  delay(1000 / f * (1 - (dc / 200)));


  Serial.println();
}
