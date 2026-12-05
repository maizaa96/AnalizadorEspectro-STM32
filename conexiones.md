# Manual de Conexionado Físico — Analizador de Espectro

Este manual documenta de forma exhaustiva el cableado hacia la protoboard (y posterior montaje en *shield* perforado) basándose estrictamente en el esquemático de los conectores de extensión Arduino (**CN5**, **CN6**, **CN8** y **CN9**) de la placa **STM32 NUCLEO-F103RB**, en total correspondencia con `AnalizadorEspectro.ioc`.

> **Ventaja de diseño:** Todas las señales externas del proyecto están mapeadas exclusivamente en los conectores Arduino, evitando el uso de pines Morpho (`CN7`/`CN10`) y preservando `USART2` (`PA2`/`PA3`) para depuración por ST-Link y `SWD` (`PA13`/`PA14`/`PB3`) para programación *on-chip*.

---

## 1. Bloque Entradas Analógicas (Audio y Potenciómetro)

Todas las entradas analógicas ingresan por el conector **CN8** y deben mantenerse estrictamente dentro del rango de **$0\text{ V}$ a $3{,}3\text{ V}$**.

| Componente / Señal | Pin MCU | Conector Físico | Pin / Etiqueta | Notas de Conexión |
| :--- | :--- | :--- | :--- | :--- |
| **Audio acondicionado** (`ADC1_IN0`) | `PA0` | **CN8** (Arduino) | Pin 1 (`A0`) | Salida de la etapa de acondicionamiento: jack $3{,}5\text{ mm}$, suma L+R, acople capacitivo, divisor resistivo a $1{,}65\text{ V}$ de *offset*, filtro RC pasa-bajos anti-*aliasing* y diodos Schottky de protección a $3{,}3\text{ V}$ y `GND`. |
| **Potenciómetro ganancia** (`ADC2_IN1`) | `PA1` | **CN8** (Arduino) | Pin 2 (`A1`) | Pin central (cursor) de un potenciómetro lineal de $10\text{ k}\Omega$ (`B10K`). Extremos conectados a `3V3` y `GND`; agregar un capacitor cerámico de $100\text{ nF}$ entre el cursor y `GND` para filtrar ruido mecánico. |

---

## 2. Bloque Matriz LED WS2812B 8×8 + Buffer `SN74AHCT125N`

Dado que `PA8` entrega lógica de $3{,}3\text{ V}$ y la matriz WS2812B alimentada a $5\text{ V}$ requiere un umbral mínimo de $3{,}5\text{ V}$ para un `1` lógico, la señal PWM de $800\text{ kHz}$ pasa primero por un canal del integrado **`SN74AHCT125N` (DIP-14)**.

| Componente / Señal | Pin MCU | Conector Físico | Pin / Etiqueta | Notas de Conexión |
| :--- | :--- | :--- | :--- | :--- |
| **PWM Datos** (`TIM1_CH1`) | `PA8` | **CN9** (Arduino) | Pin 8 (`D7`) | Conectar al **Pin 2 (`1A`)** del `SN74AHCT125N`. |
| **Habilitación Buffer** (`1OE`) | — | Protoboard | Pin 1 del IC | Conectar fijo a `GND` (habilitación activa en bajo). |
| **Salida Buffer** (`1Y`) $\rightarrow$ `DIN` | — | Protoboard | Pin 3 del IC | Conectar en serie con una **resistencia de $330\,\Omega$** hacia el pin `DIN` de la matriz WS2812B. |
| **Alimentación `SN74AHCT125N`** | — | Protoboard | Pines 14 y 7 | **Pin 14 (`VCC`)** a `+5V_EXT` con capacitor de desacoplo de $100\text{ nF}$ a `GND`; **Pin 7 (`GND`)** a `GND`. Conectar a `GND` las entradas de los 3 canales sin usar (pines 4, 5, 9, 10, 12 y 13) para evitar pines flotantes. |
| **Alimentación Matriz 8×8** | — | Fuente externa | `5V` y `GND` | Directo a fuente externa de **$5\text{ V}$ / $2\text{–}3\text{ A}$** con un capacitor electrolítico de **$470\,\mu\text{F}$ a $1000\,\mu\text{F}$ ($16\text{ V}$)** en paralelo entre `5V` y `GND` lo más cerca posible de la matriz. |

---

## 3. Bloque Display OLED 0,96" (`SSD1306` I2C)

Bus `I2C1` configurado en *Fast Mode* ($400\text{ kHz}$) operando nativamente a $3{,}3\text{ V}$.

| Pin OLED | Pin MCU | Conector Físico | Pin / Etiqueta | Notas de Conexión |
| :--- | :--- | :--- | :--- | :--- |
| **SCL** | `PB8` | **CN5** (Arduino) | Pin 10 (`D15`) | Línea de reloj I2C1. |
| **SDA** | `PB9` | **CN5** (Arduino) | Pin 9 (`D14`) | Línea de datos I2C1. |
| **VCC** | — | **CN6** (Arduino) | Pin 4 (`3V3`) | Alimentación lógica de $3{,}3\text{ V}$. |
| **GND** | — | **CN6** / **CN5** | `GND` | Referencia común de tierra. |

> **Nota I2C en STM32F1:** Los pines `I2C1` operan en modo *open-drain* sin pull-up interno. Los módulos OLED SSD1306 comerciales ya suelen integrar resistencias *pull-up* a `VCC`; si tu módulo no las trae, agregar dos resistencias de $4{,}7\text{ k}\Omega$ entre `SCL`/`SDA` y `+3.3V`.

---

## 4. Bloque Bluetooth BLE (`HM-10`)

Comunicación serie asíncrona cruzada en `USART1` ($9600\text{ baudios}$), dejando completamente libre `USART2` (`PA2`/`PA3`) para la consola USB del ST-Link.

| Pin HM-10 | Pin MCU | Conector Físico | Pin / Etiqueta | Notas de Conexión |
| :--- | :--- | :--- | :--- | :--- |
| **RXD** (Recibe) | `PA9` | **CN5** (Arduino) | Pin 1 (`D8`) | Conectar `USART1_TX` del STM32 al pin **RXD** del HM-10. |
| **TXD** (Transmite) | `PA10` | **CN9** (Arduino) | Pin 3 (`D2`) | Conectar `USART1_RX` del STM32 al pin **TXD** del HM-10. |
| **VCC** | — | **CN6** (Arduino) | Pin 5 (`5V`) o Pin 4 (`3V3`) | Si el HM-10 viene montado en placa adaptadora con regulador (`3.6V–6V`), conectar a `5V`; si es el módulo sin regulador, usar `3V3`. Las líneas TX/RX operan a $3{,}3\text{ V}$ en ambos casos. |
| **GND** | — | **CN6** / **CN5** | `GND` | Referencia común de tierra. |

---

## 5. Bloque Entradas de Usuario (Pulsador y DIP-Switch)

Todas las entradas están configuradas con **resistencia *pull-up* interna habilitada** en el STM32 (**activas en bajo / `RESET`**). Conectar un terminal de cada pulsador o llave al pin indicado y el otro terminal directamente a **`GND`**.

| Etiqueta (`User Label`) | Pin MCU | Conector Físico | Pin / Etiqueta | Función |
| :--- | :--- | :--- | :--- | :--- |
| **`BTN_OK`** | `PB4` | **CN9** (Arduino) | Pin 6 (`D5`) | Pulsador táctil de confirmación (`SET_UP` / rearme de `FALLA`). |
| **`DIP_SW0`** | `PB5` | **CN9** (Arduino) | Pin 5 (`D4`) | Llave 0: selector de modo (`NORMAL` / `SET_UP`). |
| **`DIP_SW1`** | `PB10` | **CN9** (Arduino) | Pin 7 (`D6`) | Llave 1: perfil de visualización / ecualización (bit 0). |
| **`DIP_SW2`** | `PC7` | **CN5** (Arduino) | Pin 2 (`D9`) | Llave 2: perfil de visualización / ecualización (bit 1). |
| **`DIP_SW3`** | `PB6` | **CN5** (Arduino) | Pin 3 (`D10`) | Llave 3: habilitación de telemetría / reserva. |

---

## 6. Bloque Salidas Digitales (Alertas e Indicadores)

Todas las salidas digitales son **activas en alto (`SET`)**.

| Etiqueta (`User Label`) | Pin MCU | Conector Físico | Pin / Etiqueta | Notas de Conexión |
| :--- | :--- | :--- | :--- | :--- |
| **`LD2`** (LED Verde) | `PA5` | **CN5** (Arduino) | Pin 6 (`D13`) | Integrado en la NUCLEO (*heartbeat* de modo `NORMAL`). No requiere cableado externo. |
| **`BUZZER`** | `PA6` | **CN5** (Arduino) | Pin 5 (`D12`) | Conectar a una **resistencia de $1\text{ k}\Omega$** $\rightarrow$ Base de transistor NPN `BC547`. Emisor a `GND`. Colector al pin `-` del buzzer activo de $5\text{ V}$; pin `+` del buzzer a `5V` (`CN6`). |
| **`LED_FALLA`** | `PA7` | **CN5** (Arduino) | Pin 4 (`D11`) | Conectar a una **resistencia limitadora de $330\,\Omega$** $\rightarrow$ Ánodo (`+`) del LED rojo de $5\text{ mm}$; Cátodo (`-`) a `GND`. |

---

## 7. Bloque Alimentación y Tierras (Power)

| Línea | Origen / Conector | Pines Específicos | Qué alimenta |
| :--- | :--- | :--- | :--- |
| **`+3.3V`** | **CN6** (Arduino) | Pin 4 (`3V3`) | Etapa analógica de audio (divisor $1{,}65\text{ V}$ y diodos de protección), potenciómetro de $10\text{ k}\Omega$ y display OLED SSD1306. |
| **`+5V` (Nucleo)** | **CN6** (Arduino) | Pin 5 (`5V`) | Buzzer activo de $5\text{ V}$ (vía `BC547`) y módulo HM-10 (si lleva placa reguladora). |
| **`+5V_EXT`** | Fuente externa ($5\text{ V}$ / $2\text{–}3\text{ A}$) | Borne positivo (`+`) | **Exclusivamente** para la matriz WS2812B 8×8 y el Pin 14 (`VCC`) del `SN74AHCT125N`. |
| **`GND` (Común)** | **CN6** / **CN5** + Fuente externa | CN6: Pines 6 y 7 · CN5: Pin 7 | **Unificar todas las tierras en un mismo nodo común:** NUCLEO + riel negativo de protoboard + borne negativo (`-`) de la fuente externa de $5\text{ V}$. |

> **¡ATENCIÓN — Seguridad eléctrica!**
> **Nunca** conectes el positivo de la fuente externa (`+5V_EXT`) al pin `5V` de **CN6** mientras la NUCLEO esté conectada por USB a la PC. Uní **únicamente las masas (`GND`)** entre ambas fuentes para compartir referencia sin dañar el regulador de la placa ni el puerto USB.
