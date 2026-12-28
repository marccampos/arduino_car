#include <Wire.h>
#include <MPU6050_light.h>
#include <IRremote.hpp>

MPU6050 mpu(Wire);

const int IR_PIN = 3;
const int IN1 = 5, IN2 = 7, IN3 = 10, IN4 = 9; // Motores calibrados
const int TRIG_FRONT = 2, ECHO_FRONT = 4;
const int TRIG_IZQ = 13, ECHO_IZQ = 8;
const int TRIG_DER = 11, ECHO_DER = 12;

// --- PARÁMETROS ---
const int velBaseIzq = 210, velBaseDer = 180;
const float listaGiros[3] = {90.0, -90.0, -90.0}; // 1° Izq, 2° Der, 3° Der
const unsigned long tiemposMin[3] = {4000, 18000, 50000}; // Bloqueo anti-falsos por tramo

bool enMarcha = false;
int paso = 0; // 0: Tramo 5m, 1: Tramo 20m, 2: Tramo 30m, 3: Espera 5s, 4: Parada final 1m
float anguloObjetivo = 0.0;
unsigned long inicioPaso = 0;
int contador = 0;

void setup() {
  Wire.begin();
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_FRONT, OUTPUT); pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_IZQ, OUTPUT);   pinMode(ECHO_IZQ, INPUT);
  pinMode(TRIG_DER, OUTPUT);   pinMode(ECHO_DER, INPUT);
  detener();

  while (mpu.begin() != 0) {}
  delay(1000);
  mpu.calcOffsets();
}

void loop() {
  mpu.update();

  // Control IR: Botón 2 (Iniciar) | Botón 5 (Freno)
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      uint32_t cmd = IrReceiver.decodedIRData.command;
      if (cmd == 0x46) { // Iniciar
        anguloObjetivo = mpu.getAngleZ();
        cruzarAlfombra();
        paso = 0;
        contador = 0;
        inicioPaso = millis();
        enMarcha = true;
      } else if (cmd == 0x40) { // Detener
        enMarcha = false;
        detener();
      }
    }
    IrReceiver.resume();
  }

  if (!enMarcha) return;

  long dFront = medir(TRIG_FRONT, ECHO_FRONT);
  long dIzq   = medir(TRIG_IZQ, ECHO_IZQ);
  long dDer   = medir(TRIG_DER, ECHO_DER);

  // Pausa automática si se cruza un peatón (en pasos 0 a 3)
  if (paso <= 3 && dFront > 5 && dFront <= 70 && dIzq <= 160 && dDer <= 160) {
    detener();
    inicioPaso += 25;
    delay(25);
    return;
  }

  // Piloto automático único (Giroscopio + escudo lateral en ambas paredes)
  conducirRecto(dIzq, dDer);

  // Espera a terminar cualquier giro antes de leer condiciones
  if (abs(mpu.getAngleZ() - anguloObjetivo) >= 12.0) { delay(20); return; }

  // --- LÓGICA UNIFICADA DE LOS 5 PASOS ---
  if (paso == 0 || paso == 1) { // Cruces en T (1° Izq, 2° Der)
    long dLateral = (paso == 0) ? dIzq : dDer;
    if ((millis() - inicioPaso >= tiemposMin[paso]) && dFront <= 110 && dLateral > 160) {
      if (++contador >= 3) {
        anguloObjetivo += listaGiros[paso];
        paso++; contador = 0; inicioPaso = millis();
      }
    } else contador = 0;
  }
  else if (paso == 2) { // Detectar ensanchamiento derecho tras 50s
    if ((millis() - inicioPaso >= tiemposMin[2]) && dDer > 180) {
      if (++contador >= 3) {
        paso = 3; contador = 0; inicioPaso = millis();
      }
    } else contador = 0;
  }
  else if (paso == 3) { // Avanzar 5s extra y hacer el 3° giro (Derecha)
    if (millis() - inicioPaso >= 10000) {
      anguloObjetivo += listaGiros[2]; // -90° Derecha
      paso = 4; contador = 0;
    }
  }
  else if (paso == 4) { // Detenerse cuando el frontal marque <= 100 cm (1m)
    if (dFront > 5 && dFront <= 100) {
      if (++contador >= 3) { detener(); enMarcha = false; }
    } else contador = 0;
  }

  delay(20);
}

void cruzarAlfombra() {
  unsigned long t0 = millis();
  while (millis() - t0 < 1200) {
    mpu.update();
    int corr = constrain((int)((mpu.getAngleZ() - anguloObjetivo) * 5.0), -100, 100);
    analogWrite(IN1, constrain(255 + corr, 120, 255)); digitalWrite(IN2, LOW);
    analogWrite(IN3, constrain(220 - corr, 120, 255)); digitalWrite(IN4, LOW);
    delay(15);
  }
}

void conducirRecto(long dIzq, long dDer) {
  float error = mpu.getAngleZ() - anguloObjetivo;
  int corr = constrain((int)(error * 4.5), -170, 170);

  // Escudo lateral activo en ambos lados (< 55 cm) cuando va recto
  if (abs(error) < 12.0) {
    if (dIzq > 2 && dIzq < 55) corr += (55 - dIzq) * 2;
    if (dDer > 2 && dDer < 55) corr -= (55 - dDer) * 2;
  }

  analogWrite(IN1, constrain(velBaseIzq + corr, 0, 255)); digitalWrite(IN2, LOW);
  analogWrite(IN3, constrain(velBaseDer - corr, 0, 255)); digitalWrite(IN4, LOW);
}

long medir(int trig, int echo) {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long d = pulseIn(echo, HIGH, 20000);
  return (d == 0) ? 999 : d * 0.034 / 2;
}

void detener() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

