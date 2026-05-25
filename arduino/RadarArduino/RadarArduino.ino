#include <Servo.h>

#define trigPin 9
#define echoPin 10

long duration;
int distance;
Servo myservo;

// Calcula la distancia mediante el tiempo de vuelo del pulso ultrasónico
int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Genera un pulso de 10us para activar el sensor
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Mide el tiempo de respuesta del eco
  duration = pulseIn(echoPin, HIGH);
  
  // Convierte el tiempo a distancia en cm (velocidad del sonido: 0.034 cm/us)
  distance = duration * 0.034 / 2;
  return distance;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myservo.attach(11);
  Serial.begin(9600);
}

void loop() {
  // Barrido del servo de 15 a 165 grados
  for (int i = 15; i <= 165; i++) {
    myservo.write(i);
    delay(15);
    calculateDistance();
    
    // Transmisión de datos por puerto serial con formato: "ángulo,distancia."
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
  
  // Retorno del servo de 165 a 15 grados
  for (int i = 165; i >= 15; i--) {
    myservo.write(i);
    delay(15);
    calculateDistance();
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}