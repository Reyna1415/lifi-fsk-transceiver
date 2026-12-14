# Simulación de Li-Fi con Modulación y Demodulación FSK

*(Read this in [English](README.md))*

Prototipo de comunicación óptica inalámbrica (Li-Fi) que utiliza luz visible para transmitir datos digitales. El sistema emplea modulación por desplazamiento de frecuencia (FSK) para enviar texto desde una PC a través de una lámpara LED de alta potencia, siendo recibido y decodificado por un panel fotovoltaico y un microcontrolador ESP8266.

## Descripción

El proyecto simula la tecnología Li-Fi creando un enlace de comunicación óptica punto a punto. Un Arduino Mega 2560 toma caracteres desde el monitor serial y los transmite mediante una lámpara LED, alternando entre dos frecuencias (1 kHz y 10 kHz) generadas por temporizadores 555. En el extremo receptor, un panel fotovoltaico capta la luz, un circuito analógico demodula la señal FSK y la convierte de nuevo a pulsos digitales, los cuales son interpretados por un ESP8266 para mostrar el mensaje original en una pantalla LCD.

## Características principales

- **Modulación FSK:** Uso de dos frecuencias (1 kHz para '0' y 10 kHz para '1') para representar datos binarios.
- **Transmisión por luz visible:** Uso de una lámpara LED de alta potencia como transductor de salida.
- **Recepción óptica:** Uso de un panel fotovoltaico como transductor de entrada.
- **Demodulación analógica:** Filtro pasa-bajos, detector de envolvente y comparador con amplificador operacional LM324.
- **Protocolo de comunicación:** Trama personalizada con 7 bits de inicio ('1'), 8 bits de datos ASCII y 7 bits de parada ('0').

## Lista de Componentes (Bill of Materials - BOM)

Esta es la lista detallada de hardware y componentes electrónicos utilizados para construir el sistema de comunicación Li-Fi con modulación FSK. La lista está dividida por las etapas principales del sistema.

### 1. Etapa Transmisora (Modulador)
*Circuito encargado de generar las frecuencias, seleccionar los bits y transmitir la luz.*

| Cantidad | Componente | Descripción / Notas |
| :---     | :---       | :--- |
| 1 | Arduino Mega 2560 | Microcontrolador que lee el puerto serial y envía los bits. |
| 2 | Circuito Integrado 555 | Temporizadores para generar las frecuencias de 1 kHz y 10 kHz. |
| 1 | Multiplexor 74153 | Selecciona la frecuencia (1k o 10k) según el bit enviado por el Arduino. |
| 1 | Transistor TIP31 (o 2N2222) | Transistor de potencia para acoplar la señal a la lámpara LED. |
| 1 | Lámpara LED de alta potencia | Transductor de salida (foco de linterna LED). |
| 1 | Resistencia 1 kΩ | R4 / R6 (Temporizadores 555). |
| 1 | Resistencia 220 Ω | R5 / R10 (Temporizadores 555). |
| 1 | Resistencia 10 kΩ | R7 (Base del transistor TIP31). |
| 2 | Capacitor 0.1 µF (100 nF) | C13 / C14 (Temporizadores 555). |
| - | Cables, protoboard | Para el montaje del circuito. |

### 2. Etapa Receptora (Demodulador)
*Circuito encargado de captar la luz, filtrar la señal y reconstruir los datos digitales.*

| Cantidad | Componente | Descripción / Notas |
| :---     | :---       | :--- |
| 1 | NodeMCU ESP8266 | Microcontrolador que decodifica la señal y la muestra en la LCD. |
| 1 | Panel fotovoltaico | Transductor de entrada (recibe la luz modulada). |
| 1 | Amplificador Operacional LM324 | Utilizado como comparador para reconstruir la señal digital. |
| 1 | Transistor 2N2222 | Amplificador de corriente para la señal del panel solar (Q2). |
| 1 | Potenciómetro 10 kΩ | RV1 (Regula la sensibilidad de recepción del panel). |
| 1 | Diodo (1N4148 o similar) | Detector de envolvente. |
| 1 | Resistencia 10 kΩ | R2 (Circuito del transductor). |
| 1 | Resistencia 1 kΩ | R1 / Divisor de voltaje del comparador. |
| 1 | Resistencia 560 Ω | Divisor de voltaje del comparador (junto con la de 1k). |
| 1 | Resistencia 330 Ω | Filtro pasa-bajos. |
| 1 | Resistencia 100 kΩ | Detector de envolvente (resistencia de descarga). |
| 2 | Capacitor 100 nF (0.1 µF) | Filtro pasa-bajos. |
| 1 | Capacitor 1 µF | Detector de envolvente. |
| 1 | LCD 16x2 | Pantalla para visualizar el texto recibido. |

### 3. Extras y Notas de Conexión
- **Alimentación:** Dos fuentes de alimentación para el Arduino (5V) y para el ESP8266 (5V vía micro-USB).
- **Frecuencias (TX):** El temporizador 555 con capacitor de **0.1 µF** genera la frecuencia de **1 kHz**. El temporizador con capacitor de **1 µF** genera la de **10 kHz**.
- **Pines del Arduino (TX):** El pin digital 8 (`dataPin` en el código) se conecta a la entrada de selección (pin 14 / A) del multiplexor 74153.
- **Pines del ESP8266 (RX):** El pin D7 (GPIO 13) se conecta a la salida del comparador LM324. La pantalla LCD se conecta a los pines D6, D5, D1, D2, D3 y D4.

## Arquitectura del sistema

### 1. Transmisor (Modulador)
El flujo de la señal es el siguiente:
1. **Generación de frecuencias:** Dos circuitos integrados 555 en configuración astable generan señales cuadradas de 1 kHz y 10 kHz.
2. **Selección (Multiplexor):** Un multiplexor 74153 recibe ambas frecuencias y selecciona una según el bit enviado por el Arduino.
3. **Transductor:** Un transistor TIP31 acopla la señal seleccionada a la lámpara LED, modulando la intensidad de la luz.

### 2. Receptor (Demodulador)
El flujo de la señal es el inverso:
1. **Recepción:** El panel fotovoltaico capta la luz modulada y la convierte en una señal eléctrica.
2. **Filtrado y Envolvente:** Un filtro pasa-bajos (frecuencia de corte ~4.8 kHz) y un detector de envolvente (diodo, capacitor y resistencia) extraen el nivel de voltaje de la señal.
3. **Comparación:** Un amplificador operacional LM324 compara la señal con un voltaje de referencia (3.2 V) para determinar si el bit recibido es un '1' (10 kHz) o un '0' (1 kHz).
4. **Decodificación:** El ESP8266 lee la salida del comparador, decodifica los bits según el protocolo y muestra el carácter ASCII en la LCD.

## Protocolo de comunicación

Para sincronizar el envío y recepción de datos, se diseñó una trama específica:

| Secuencia | Bits | Descripción |
|-----------|------|-------------|
| Inicio | 7 bits en '1' | Indica el comienzo de un carácter |
| Datos | 8 bits | Código ASCII del carácter (ej. 'a' = 01100001) |
| Fin | 7 bits en '0' | Indica el final del carácter |

*Ejemplo para la letra 'a':* `111111110110000100000000`

## Dependencias y Librerías

**Para el Nodo Transmisor (Arduino Mega):**
- No requiere librerías externas (usa el core estándar de Arduino).

**Para el Nodo Receptor (ESP8266):**
- `LiquidCrystal` (Incluida en el IDE de Arduino)

## Fórmulas empleadas

Para el diseño de los circuitos analógicos, se utilizaron las siguientes ecuaciones:

### 1. Generador de frecuencias (Temporizador 555 en configuración Astable)
Para generar las frecuencias de 1 kHz y 10 kHz, se utilizó la fórmula del oscilador 555:

$$
f = \frac{1}{0.693 \cdot C \cdot (R_1 + 2R_2)}
$$

Donde:
- \(f\) = frecuencia de oscilación
- \(C\) = valor del capacitor
- \(R_1, R_2\) = valores de las resistencias

*Sustituyendo para obtener 10 kHz:*
$$
f = \frac{1}{0.693 \cdot 0.1\mu F \cdot (1k\Omega + 2(220\Omega))} \approx 10.02 \text{ kHz}
$$

*Sustituyendo para obtener 1 kHz:*
$$
f = \frac{1}{0.693 \cdot 0.1\mu F \cdot (1k\Omega + \frac{2(220\Omega)}{2})} \approx 1.002 \text{ kHz}
$$

### 2. Filtro pasa-bajos (Demodulador)
Para recuperar la señal de baja frecuencia en el receptor, se diseñó un filtro RC con una frecuencia de corte de aproximadamente 4.8 kHz:

$$
f_c = \frac{1}{2\pi R C} = \frac{1}{2\pi (330\Omega)(100nF)} \approx 4.8 \text{ kHz}
$$

### 3. Divisor de voltaje (Comparador LM324)
Para establecer el voltaje de referencia del comparador en 3.2 V, se utilizó un divisor de tensión:

$$
V_{out} = V_{in} \left( \frac{R_2}{R_1 + R_2} \right) = 5V \left( \frac{1k\Omega}{560\Omega + 1k\Omega} \right) = 3.2 \text{ V}
$$

## Esquemáticos del Hardware

### Circuito Modulador (Transmisor)
A continuación se muestra el diseño del circuito modulador (temporizadores 555, multiplexor 74153 y etapa de potencia):

![Circuito Modulador](hardware/lifi-fsk-mod.svg)

*[Descargar archivo fuente de KiCad (.kicad_sch)](hardware/kicad_source/lifi-fsk-mod.kicad_sch)*

### Circuito Demodulador (Receptor)
Diseño del circuito receptor (panel fotovoltaico, filtro pasa-bajos, detector de envolvente y comparador):

![Circuito Demodulador](hardware/lifi-fsk-demod.svg)

*[Descargar archivo fuente de KiCad (.kicad_sch)](hardware/kicad_source/lifi-fsk-demod.kicad_sch)*

## Video Demonstración

https://www.youtube.com/watch?v=vPeGyEbOtBY

## Estructura del repositorio

```text
.
├── README.md
├── README-es.md
├── hardware/
│   ├── lifi-fsk-mod.svg  
│   ├── lifi-fsk-demod.svg 
│   └── kicad_source/             
│       ├── lifi-fsk-mod.kicad_sch
│       └── lifi-fsk-demod.kicad_sch
└── firmware/
    ├── TX_Telecomm/
    │   └── TX_Telecomm.ino
    └── RX_Telecomm/
        └── RX_Telecomm.ino
