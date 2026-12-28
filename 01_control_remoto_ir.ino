#include <IRremote.hpp>

const int IR_PIN = 3;   // Pin de señal del receptor IR
const int IN1 = 10;      // Control motor izquierdo (PWM)
const int IN2 = 9;      // Control motor izquierdo (PWM)
const int IN3 = 5;      // Control motor derecho (PWM)
const int IN4 = 7;      // Control motor derecho (PWM)

void setup() {
  Serial.begin(9600);
  
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  detener();
}

void loop() {
  if (IrReceiver.decode()) {
    uint32_t comando = IrReceiver.decodedIRData.command;
    Serial.print("Código recibido (Hex): 0x");
    Serial.println(comando, HEX);
    switch (comando) {
      case 0x46:
        avanzar();
        break;
      case 0x15:
        retroceder();
        break;
      case 0x44:
        giroizquierda();
        break;
      case 0x43:
        giroderecha();
        break;
      case 0x47:
        diagonalDerecha();
        break;
      case 0x45:
        diagonalIzquierda();
        break;
      case 0x7:
        diagonalIzquierda_abajo();
        break;
      case 0x9:
        diagonalDerecha_abajo();
        break;
      case 0x40:
        detener();
        break;
      default:
        break;
    } 
    IrReceiver.resume();
  }
}

void avanzar() {
  analogWrite(IN1, 210);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void retroceder() {
  digitalWrite(IN1, LOW);
  analogWrite(IN2, 210);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void giroderecha() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void giroizquierda() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void diagonalDerecha() {
  //ADELANTE
  avanzar();
  //DELAY
  delay(30);
  //AVANZAR CON DISTINTAS VELOCIDADES
  analogWrite(IN1, 190);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

}

void diagonalIzquierda() {
  //ADELANTE
  avanzar();
  //DELAY
  delay(30);
  //AVANZAR CON DISTINTAS VELOCIDADES
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void diagonalIzquierda_abajo() {
  //ADELANTE
  retroceder();
  //DELAY
  delay(30);
  //AVANZAR CON DISTINTAS VELOCIDADES
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void diagonalDerecha_abajo(){
  //ADELANTE
  retroceder();
  //DELAY
  delay(30);
  //AVANZAR CON DISTINTAS VELOCIDADES
  digitalWrite(IN1, LOW);
  analogWrite(IN2, 190);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}

void detener() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}






