# Plataforma Móvil Robótica: Control IR y Navegación Autónoma (Arduino)

Desarrollo en dos etapas de un vehículo robótico diferencial basado en **Arduino Uno R3** y puente H **L298N** [0.1.26, 0.1.29, 0.1.45, 0.1.49]. El proyecto evoluciona desde un sistema teleoperado por infrarrojo (**Etapa 1**) hacia una plataforma de navegación autónoma en pasillos mediante fusión de sensores ultrasónicos y giroscopio (**Etapa 2**) [0.1.29, 0.1.50].

## 🛠️ Hardware y Componentes

* **Microcontrolador:** Arduino Uno R3 (ATmega328P) [0.1.26, 0.1.45].
* **Actuadores y Driver:** 2 motorreductores DC (3V–6V) controlados por módulo Doble Puente H **L298N** (señales PWM) [0.1.27, 0.1.46, 0.1.49].
* **Alimentación:** Banco de 2 baterías de ion-litio **18650** (3,7 V c/u, 7,4 V en serie) con distribución regulada de 5 V vía mini protoboard [0.1.43, 0.1.49, 0.1.50].
* **Sensores e Interfaz:**
  * Módulo receptor infrarrojo **CHQ1838** (38 kHz) + Control remoto IR [0.1.29, 0.1.49].
  * **3 sensores ultrasónicos HC-SR04** dispuestos ortogonalmente (frontal, izquierdo y derecho) [0.1.50].
  * Unidad de Medición Inercial **MPU6050** (GY-521, bus I2C) para referencia angular en el eje Z [0.1.47].

![Montaje Físico del Robot Autónomo](images/robot_autonomo.png)
*Montaje final de la plataforma integrando los tres sensores HC-SR04, el giroscopio MPU6050 y el driver L298N [0.1.51].*

## 🔌 Mapa de Conexiones (Etapa Autónoma)

| Pin Arduino | Módulo / Pin | Función |
| :--- | :--- | :--- |
| `D3` | Receptor IR (`OUT`) | Inicio de misión (`Botón 2`) y parada (`Botón 5`) [0.1.50] |
| `D5` / `D7` | L298N (`IN1` / `IN2`) | Control PWM y sentido de giro (Motor izquierdo) [0.1.50] |
| `D10` / `D9` | L298N (`IN3` / `IN4`) | Control PWM y sentido de giro (Motor derecho) [0.1.50] |
| `D2` / `D4` | HC-SR04 Frontal (`TRIG`/`ECHO`) | Detección de paredes en cruces «T» y obstáculos [0.1.50] |
| `D13` / `D8` | HC-SR04 Izquierdo (`TRIG`/`ECHO`) | Detección de apertura izquierda y guía en Tramo 3 [0.1.50] |
| `D11` / `D12` | HC-SR04 Derecho (`TRIG`/`ECHO`) | Guía lateral en Tramo 2 y detección de meta [0.1.50] |
| `A4` / `A5` | MPU6050 (`SDA` / `SCL`) | Lectura angular en tiempo real (bus I2C) [0.1.50] |

## 🚀 Etapas del Proyecto

### 1. Control Remoto Infrarrojo (Teleoperación)
* Decodificación de comandos hexadecimales mediante la biblioteca `IRremote.hpp` (`IrReceiver.decodedIRData.command`) [0.1.37].
* Calibración experimental de ciclo de trabajo (`PWM 210` vs `HIGH`) para corregir desviaciones mecánicas entre motores sin sensores de velocidad, logrando desplazamiento rectilíneo, giros sobre el eje y trayectorias diagonales [0.1.39, 0.1.40].
* Validación previa mediante simulación de circuito en **Tinkercad** [0.1.30, 0.1.33].

![Simulación en Tinkercad](images/simulacion_tinkercad.png)
*Esquema de simulación en Tinkercad para validación de señales de control IR y puente H [0.1.30].*

### 2. Navegación Autónoma en Pasillos (FSM + Control Proporcional)
El algoritmo implementa una **Máquina de Estados Finitos (FSM)** junto a un controlador proporcional direccional (`MPU6050_light.h`) para completar un recorrido de ~55 metros dividido en 3 tramos [0.1.51, 0.1.52]:
* **Arranque controlado sobre alfombra:** Impulso inicial de `1200 ms` a potencia elevada (`PWM 255` y `220`) con corrección giroscópica activa para vencer la fricción inicial [0.1.52].
* **Validación geométrica de cruces en «T»:** Ejecuta giros continuos de `±90°` sin sobrepaso por inercia solo al confirmar simultáneamente pared frontal ($\le 110\text{ cm}$) y apertura lateral ($> 160\text{ cm}$) durante 3 lecturas consecutivas [0.1.52, 0.1.53, 0.1.55].
* **Control híbrido (Giroscopio + Ultrasonido):** Corrige la deriva angular en tramos largos manteniendo distancias guía laterales (`60 cm` a la pared derecha en el Tramo 2; `65 cm` a la izquierda en el Tramo 3) [0.1.51, 0.1.56].
* **Evasión de peatones y meta:** Frena automáticamente y congela su temporizador interno ante obstáculos frontales ($\le 70\text{ cm}$) con pasillo cerrado, y se detiene al detectar el ensanchamiento derecho ($> 180\text{ cm}$) tras 50 segundos en el tramo final [0.1.52, 0.1.56].

![Diagrama de Flujo Autónomo](images/diagrama_flujo.png)
*Lógica de estados y toma de decisiones del sistema autónomo [0.1.54].*

## 🎥 Demostración en Video

En el siguiente video se muestra la plataforma móvil en funcionamiento ejecutando las pruebas de desplazamiento y respuesta ante comandos y obstáculos:

<div align="center">
 
https://github.com/user-attachments/assets/b1a118be-fb22-44d9-a2ee-aefc5d2d5129

</div>


## 📚 Bibliotecas Requeridas (Arduino IDE)

* `IRremote` (v4.x+)
* `MPU6050_light`
* `Wire` (incluida por defecto en Arduino IDE)
