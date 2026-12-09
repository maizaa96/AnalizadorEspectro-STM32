# Manual de conexionado físico - Analizador de espectro

Guía de cableado hacia la protoboard (y después al shield en placa perforada) usando los conectores Arduino (CN5, CN6, CN8 y CN9) de la STM32 NUCLEO-F103RB.

## 1. Entradas analógicas (Audio y potenciómetro)

Entran por CN8. Las tensiones tienen que quedar siempre entre 0 V y 3,3 V.

| Señal / Componente | Pin MCU | Conector | Pin / Etiqueta | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| Audio acondicionado (ADC1_IN0) | PA0 | CN8 | Pin 1 (A0) | Salida de la etapa de audio: jack 3,5 mm, suma L+R, capacitor de acople, divisor a 1,65 V, filtro RC pasa-bajos y diodos Schottky de protección a 3,3 V y GND. |
| Potenciómetro de ganancia (ADC2_IN1) | PA1 | CN8 | Pin 2 (A1) | Cursor (pata central) de un potenciómetro lineal de 10 kΩ (B10K). Extremos a 3,3 V y GND, con un capacitor cerámico de 100 nF entre el cursor y GND para filtrar ruido. |

## 2. Matriz LED WS2812B 8x8 y buffer SN74AHCT125N

Como PA8 saca 3,3 V y la matriz alimentada a 5 V pide al menos 3,5 V para detectar un 1 lógico, la señal PWM de 800 kHz pasa primero por un canal del SN74AHCT125N (DIP-14).

| Señal / Componente | Pin MCU | Conector | Pin / Etiqueta | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| Datos PWM (TIM1_CH1) | PA8 | CN9 | Pin 8 (D7) | Va al pin 2 (1A) del SN74AHCT125N. |
| Habilitación (1OE) | - | Protoboard | Pin 1 del IC | Fijo a GND (se habilita en bajo). |
| Salida buffer (1Y) a DIN | - | Protoboard | Pin 3 del IC | Sale por una resistencia de 330 Ω en serie hasta el pin DIN de la matriz. |
| Alimentación SN74AHCT125N | - | Protoboard | Pines 14 y 7 | Pin 14 (VCC) a +5V_EXT con un capacitor de 100 nF a GND. Pin 7 a GND. Conectar a GND las entradas sin usar (pines 4, 5, 9, 10, 12 y 13) para que no queden flotando. |
| Alimentación matriz 8x8 | - | Fuente externa | 5V y GND | Directo a la fuente externa de 5 V (2 a 3 A), con un capacitor electrolítico de 470 µF a 1000 µF (16 V) en paralelo cerca de la matriz. |

## 3. Display LCD 16x2 con adaptador I2C (PCF8574)

Usa I2C1 en Standard Mode (100 kHz) y se alimenta con 5 V. Los pines PB8 y PB9 del STM32F103RB son tolerantes a 5 V (FT), por lo que se conectan directo al módulo.

| Pin LCD I2C | Pin MCU | Conector | Pin / Etiqueta | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| SCL | PB8 | CN5 | Pin 10 (D15) | Reloj I2C1 (100 kHz). |
| SDA | PB9 | CN5 | Pin 9 (D14) | Datos I2C1. |
| VCC | - | CN6 | Pin 5 (5V) | Alimentación de 5 V (requerida para contraste y backlight). |
| GND | - | CN6 / CN5 | GND | Tierra común. |

El módulo adaptador PCF8574 ya incluye resistencias pull-up internas en SCL y SDA (dirección I2C habitual: 0x27 o 0x3F).

## 4. Bluetooth BLE (HM-10)

Va por USART1 a 9600 baudios con TX y RX cruzados, así queda libre USART2 (PA2/PA3) para depurar por el USB del ST-Link.

| Pin HM-10 | Pin MCU | Conector | Pin / Etiqueta | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| RXD | PA9 | CN5 | Pin 1 (D8) | TX del STM32 al RXD del HM-10. |
| TXD | PA10 | CN9 | Pin 3 (D2) | RX del STM32 al TXD del HM-10. |
| VCC | - | CN6 | Pin 5 (5V) o Pin 4 (3V3) | Si viene en placa con regulador (3,6 V a 6 V), alimentar con 5V. Si es el módulo sin regulador, usar 3V3. En ambos casos TX y RX trabajan a 3,3 V. |
| GND | - | CN6 / CN5 | GND | Tierra común. |

## 5. Entradas de usuario (Pulsador y DIP-Switch)

Todas usan pull-up interno del micro (activas en bajo / RESET). Una pata va al pin de la Nucleo y la otra directo a GND.

| Etiqueta | Pin MCU | Conector | Pin / Etiqueta | Función |
| :--- | :--- | :--- | :--- | :--- |
| BTN_OK | PB4 | CN9 | Pin 6 (D5) | Pulsador de confirmación en SET_UP (guardado en Flash). |
| DIP_SW0 | PB5 | CN9 | Pin 5 (D4) | Llave 0: selector de modo (NORMAL / SET_UP). |
| DIP_SW1 | PB10 | CN9 | Pin 7 (D6) | Llave 1: perfil de visualización (bit 0). |
| DIP_SW2 | PC7 | CN5 | Pin 2 (D9) | Llave 2: perfil de visualización (bit 1). |
| DIP_SW3 | PB6 | CN5 | Pin 3 (D10) | Llave 3: reservada (sin uso en esta versión). |

## 6. Salidas digitales (Alertas e indicadores)

Todas son activas en alto (SET).

| Etiqueta | Pin MCU | Conector | Pin / Etiqueta | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| LD2 | PA5 | CN5 | Pin 6 (D13) | Integrado en la Nucleo (heartbeat en modo NORMAL). No lleva cableado externo. |
| BUZZER | PA6 | CN5 | Pin 5 (D12) | Resistencia de 1 kΩ a la base de un BC547, emisor a GND y colector al negativo del buzzer de 5 V. El positivo del buzzer va a 5V (CN6). |
| LED_FALLA | PA7 | CN5 | Pin 4 (D11) | Resistencia de 330 Ω al ánodo (+) del LED rojo de 5 mm, cátodo (-) a GND. |

## 7. Alimentación y tierras

| Línea | Origen | Pines | Qué alimenta |
| :--- | :--- | :--- | :--- |
| +3,3 V | CN6 | Pin 4 (3V3) | Etapa analógica (divisor de 1,65 V y diodos) y potenciómetro de 10 kΩ. |
| +5 V (Nucleo) | CN6 | Pin 5 (5V) | Display LCD 16x2 I2C, buzzer de 5 V (por BC547) y HM-10 (si trae regulador). |
| +5V_EXT | Fuente externa (5 V / 2-3 A) | Borne positivo (+) | Solo la matriz WS2812B 8x8 y el pin 14 (VCC) del SN74AHCT125N. |
| GND (Común) | CN6 / CN5 + Fuente externa | CN6: pines 6 y 7 / CN5: pin 7 | Unir todas las tierras en un mismo nodo: Nucleo, riel negativo de la protoboard y negativo (-) de la fuente externa. |

Importante: nunca unir el positivo de la fuente externa (+5V_EXT) con el pin 5V de CN6 mientras la Nucleo esté enchufada por USB a la PC. Solo se unen las tierras (GND) para compartir referencia sin dañar la placa ni el USB.

## 8. Configuración de periféricos y DMA (STM32CubeMX)

Resumen de los parámetros configurados en `AnalizadorEspectro.ioc` (reloj del sistema en 72 MHz, reloj de ADC en 12 MHz y Stack en `0x800`).

**Canales de DMA1 y prioridades NVIC:**

| Canal DMA1 | Periférico | Modo / Ancho | Prioridad DMA / NVIC | Función |
| :--- | :--- | :--- | :--- | :--- |
| Canal 1 | ADC1 | Circular, 16 bits | High / 1 | Doble buffer de 512 muestras de audio a 32 kHz. |
| Canal 2 | TIM1_CH1 | Normal, 16 bits | High / 1 | Trama PWM de 800 kHz hacia la matriz WS2812B. |
| Canal 4 | USART1_TX | Normal, 8 bits | Low / 4 | Envío no bloqueante de telemetría al HM-10. |
| Canal 6 | I2C1_TX | Normal, 8 bits | Low / 2 | Envío no bloqueante hacia el display LCD 16x2 I2C (PCF8574). |

**Parámetros clave de periféricos:**

| Periférico | Configuración en `.ioc` | Notas |
| :--- | :--- | :--- |
| TIM3 | Prescaler = 8, Period = 249, Trigger = Update | Dispara ADC1 a 32 kHz exactos (72 MHz / 2250). |
| TIM1 (CH1) | Prescaler = 0, Period = 89, PA8 en Medium Speed | Genera PWM a 800 kHz (72 MHz / 90) para WS2812B. |
| ADC1 / ADC2 | 12 bits, Sampling Time = 71,5 ciclos | ADC1 disparado por TIM3 (PA0); ADC2 por software (PA1). |
| I2C1 | Standard Mode (100 kHz), NVIC EV y ER en prioridad 2 | Límite máximo del PCF8574; interrupciones habilitadas para DMA. |
| USART1 | Asíncrono, 9600 baudios, NVIC en prioridad 3 | Comunicación BLE con HM-10 (PA9/PA10). |
| Reservados | USART2 (PA2/PA3) y SWD (PA13/PA14/PB3) | Libres para Virtual COM y depuración por ST-Link. |



# Mapa de Pines del Proyecto Analizador de Espectro

A continuación se detalla el conexionado físico (Pinout) diseñado para la placa de desarrollo **STM32 NUCLEO-F103RB**. La asignación de entradas y salidas digitales se encuentra mapeada en el archivo `Core/Inc/board.h`.

## 1. Tabla de Entradas (Inputs)

| Componente | Puerto / Pin STM32 | Estado Lógico Activo | Notas |
| :--- | :--- | :--- | :--- |
| **Botón OK (`BTN_OK`)** | `GPIOB`, `PIN_4` | `RESET` (Bajo) | Conector Arduino `D5`. Usa resistencia pull-up interna. |
| **DIP Switch 0 (`DIP_SW0`)** | `GPIOB`, `PIN_5` | `RESET` (Bajo) | Conector Arduino `D4`. Selector de modo (`NORMAL` / `SET_UP`). |
| **DIP Switch 1 (`DIP_SW1`)** | `GPIOB`, `PIN_10` | `RESET` (Bajo) | Conector Arduino `D6`. Selección de perfil de visualización (bit 0). |
| **DIP Switch 2 (`DIP_SW2`)** | `GPIOC`, `PIN_7` | `RESET` (Bajo) | Conector Arduino `D9`. Selección de perfil de visualización (bit 1). |
| **DIP Switch 3 (`DIP_SW3`)** | `GPIOB`, `PIN_6` | `RESET` (Bajo) | Conector Arduino `D10`. Configuración / reserva. |
| **ADC: Entrada de Audio** | `GPIOA`, `PIN_0` | Analógico (`ADC1_IN0`) | Conector Arduino `A0`. Audio acondicionado con offset de 1,65 V (muestreo a 32 kHz por DMA). |
| **ADC: Potenciómetro Ganancia** | `GPIOA`, `PIN_1` | Analógico (`ADC2_IN1`) | Conector Arduino `A1`. Ajuste analógico de ganancia (potenciómetro de 10 kΩ). |

## 2. Tabla de Salidas (Outputs)

| Componente | Puerto / Pin STM32 | Estado Lógico Activo | Notas |
| :--- | :--- | :--- | :--- |
| **LED_RUN (`LD2`)** | `GPIOA`, `PIN_5` | `SET` (Alto) | Conector Arduino `D13`. **LD2 integrado** en la placa Nucleo (indicador de modo `NORMAL`). |
| **Buzzer** | `GPIOA`, `PIN_6` | `SET` (Alto) | Conector Arduino `D12`. Alarma sonora vía transistor BC547, se activa en `MODO_FALLA`. |
| **Matriz LED WS2812B (Datos)** | `GPIOA`, `PIN_8` | PWM (`TIM1_CH1`) | Conector Arduino `D7`. Señal PWM a 800 kHz por DMA hacia buffer `SN74AHCT125N` y pin `DIN`. |

---
**Nota sobre I2C y UART:** Adicionalmente, los pines de `I2C1` (display LCD 16×2 con adaptador `PCF8574` en *Standard Mode* a 100 kHz) se configuran en `PB8` (`SCL`, `D15`) y `PB9` (`SDA`, `D14`, ambos tolerantes a 5 V). La comunicación Bluetooth con el módulo HM-10 utiliza `USART1` en `PA9` (`TX`, `D8`) y `PA10` (`RX`, `D2`) a 9600 baudios, dejando libre `USART2` en `PA2` (`TX`) y `PA3` (`RX`) para depuración por el Virtual COM del ST-Link.
