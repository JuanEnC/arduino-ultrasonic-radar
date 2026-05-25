# Sistema de Radar Ultrasónico 2D

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Processing](https://img.shields.io/badge/Processing-006699?style=for-the-badge&logo=processing&logoColor=white)
![Status](https://img.shields.io/badge/Status-Completado-success?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)

Este proyecto consiste en un sistema de radar bidimensional a corta distancia capaz de escanear el entorno físico, detectar obstáculos dentro de un rango de 40 cm y mapear espacialmente la telemetría adquirida en tiempo real a través de una interfaz gráfica de usuario (GUI). 

El hardware está gobernado por una placa **Arduino Uno** que controla el movimiento angular y procesa las señales de eco, mientras que la capa de visualización se ejecuta en el entorno de **Processing** mediante la comunicación serial sincrónica.

---

## Características Principales

* **Escaneo Automatizado:** Barrido continuo de 15° a 165° y viceversa mediante control por hardware.
* **Interfaz Gráfica Interactiva:** Recreación visual del rastro del radar mediante técnicas de desvanecimiento por buffer de pantalla (Motion Blur).
* **HUD Informativo en Tiempo Real:** Visualización directa del ángulo de inclinación, la distancia medida en centímetros y el indicador de proximidad (*In Range / Out of Range*).
* **Filtro de Descarte Dinámico:** Discriminación inteligente de ruidos u objetos fuera del alcance visual configurable (fijado a 40 cm).

---

## Materiales Requeridos

| Componente | Cantidad | Descripción |
| :--- | :---: | :--- |
| **Arduino Uno (o compatible)** | 1 | Microcontrolador principal de adquisición de datos. |
| **Sensor Ultrasónico HC-SR04** | 1 | Transductor acústico para cálculo de tiempo de vuelo (ToF). |
| **Micro Servomotor (SG90 o similar)** | 1 | Actuador mecánico para el direccionamiento del sensor. |
| **Placa de pruebas (Protoboard)** | 1 | Matriz de conexiones temporales. |
| **Cables de conexión (Jumpers)** | Múltiples | Cables tipo Macho-Macho / Macho-Hembra. |
| **Estructura de acople** | 1 | Soporte físico para fijar el sensor HC-SR04 sobre el eje del servo. |

---

## Conexiones Físicas

> [!IMPORTANT]
> Asegúrate de desenergizar la placa Arduino Uno antes de realizar cualquier modificación o conexión en el circuito para prevenir daños en los pines I/O.

| Componente de Entrada/Salida | Pin del Componente | Pin Digital/Poder en Arduino Uno | Color de Cable Sugerido |
| :--- | :--- | :--- | :--- |
| **Sensor HC-SR04** | VCC | 5V | Rojo |
| | GND | GND | Negro |
| | TRIG | Pin Digital 9 | Naranja |
| | ECHO | Pin Digital 10 | Verde |
| **Servomotor** | VCC | 5V | Rojo |
| | GND | GND | Marrón / Negro |
| | PWM (Señal) | Pin Digital 11 | Amarillo |

---

## Estructura del Repositorio

La arquitectura del proyecto separa estrictamente la capa de ejecución de firmware de la aplicación gráfica:

```text
radar-ultrasonico/
├── README.md
├── arduino/
│   └── RadarArduino/
│       └── RadarArduino.ino       # Código fuente para el microcontrolador
├── processing/
│   └── RadarProcessing/
│       └── RadarProcessing.pde    # Código fuente de la interfaz gráfica (GUI)
└── assets/
    └── esquema_conexiones.png     # Diagramas y recursos visuales
```
## Configuración y Despliegue

### Requisitos Previos

* Descargar e instalar el Arduino IDE.
* Descargar e instalar Processing 4.

### Pasos para la Ejecución

#### 1. Carga del Firmware (Arduino)

1. Conecta tu placa Arduino Uno a la computadora mediante el cable USB.
2. Abre el archivo `arduino/RadarArduino/RadarArduino.ino` en el IDE de Arduino.
3. Selecciona la placa adecuada en **Herramientas > Placa > Arduino Uno**.
4. Selecciona el puerto COM asignado en **Herramientas > Puerto**.
5. Presiona **Subir** (Upload) para compilar y grabar el software en la memoria flash.

> [!NOTE]
> Toma nota del número de puerto serial asignado por el sistema operativo (ej. `COM3` en Windows o `/dev/ttyUSB0` en entornos Unix), ya que se utilizará en la capa gráfica.

#### 2. Lanzamiento del Dashboard (Processing)

1. Abre el software Processing.
2. Carga el archivo `processing/RadarProcessing/RadarProcessing.pde`.
3. Localiza la función `setup()` y modifica la siguiente línea con el identificador de tu puerto serial:
```java
myPort = new Serial(this, "COM7", 9600); // Reemplaza "COM7" por tu puerto activo
```
4. Haz clic en el botón **Presentar / Ejecutar (Run)** situado en la esquina superior izquierda. La ventana del radar se desplegará de inmediato.

## Principio de Funcionamiento

El flujo lógico del sistema opera de forma cíclica estructurándose bajo el siguiente esquema:

1. El bucle principal de Arduino incrementa o decrementa la posición del servo en pasos de 1°.
2. En cada paso, el pin `TRIG` emite un tren de pulsos ultrasónicos de 40 kHz. El tiempo transcurrido hasta recibir el retorno por el pin `ECHO` se convierte a distancia lineal en centímetros mediante la relación de velocidad física $d = \frac{t \times 0.034}{2}$.
3. Los datos son formateados como una trama serial estructurada: `[Ángulo],[Distancia].` (por ejemplo, `90,25.`).
4. Processing detecta la interrupción del buffer al encontrar el carácter delimitador (`.`), parsea los valores enteros y actualiza las coordenadas polares en la proyección bidimensional de la interfaz.

## Licencia

Este proyecto está bajo la Licencia MIT. Consulta el archivo para más detalles.
