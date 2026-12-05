![Logo FIUBA](img/logo_fiuba.png)

*Figura 1: Escudo de la Facultad de Ingeniería de la Universidad de Buenos Aires (FIUBA).*

# Analizador de Espectro de Audio en Tiempo Real con FHT

**Materia:** Taller de Sistemas Embebidos (TA134) — 2.º Cuatrimestre 2026  
**Curso:** [A COMPLETAR: Curso y docente a cargo]  
**Integrantes:**
- [MAIZARES, BRUNO] — Padrón: [A COMPLETAR]
- [SORROZA, FAUSTO] — Padrón: [A COMPLETAR]
- [CINGOLANI, CAMILO] — Padrón: [112.744]


**Plataforma:** STMicroelectronics NUCLEO-F103RB (ARM Cortex-M3)  
**Fecha de entrega:** 11/12/2026  

---

## 1. Objetivo y Motivación

En esta sección se describe el propósito general del trabajo y las razones técnicas que motivaron su desarrollo.

El presente trabajo consiste en el diseño e implementación de un analizador de espectro de audio en tiempo real basado en el microcontrolador STM32F103RB. El sistema adquiere una señal de audio analógica por entrada de línea (conector de 3,5 mm), la digitaliza a una frecuencia de muestreo de 16 kHz (cubriendo un ancho de banda útil de 0 Hz a 8 kHz) y calcula su contenido espectral mediante la transformada rápida de Hartley, FHT (*Fast Hartley Transform*), implementada en aritmética de punto fijo. Los resultados se agrupan en ocho bandas de frecuencia y se visualizan de manera simultánea en una matriz de LEDs RGB direccionables de 8×8, en una pantalla local OLED (*Organic Light-Emitting Diode*) y a través de telemetría inalámbrica *Bluetooth Low Energy* (BLE).

La motivación del desarrollo radica en demostrar que es posible ejecutar procesamiento digital de señales (DSP, *Digital Signal Processing*) determinístico en un microcontrolador de recursos limitados sin unidad de punto flotante (FPU, *Floating-Point Unit*), reemplazando bancos de filtros analógicos fijos o soluciones cerradas por una arquitectura *bare-metal* reconfigurable, de bajo consumo y bajo costo.

---

## 2. Hardware Obligatorio y Adicional

En esta sección se detallan los componentes electrónicos seleccionados para el prototipo final. De acuerdo con los lineamientos de la cátedra, el montaje definitivo se realiza sobre placa perforada soldada tipo *shield*, prescindiendo por completo de *protoboards* y cables *Dupont*.

### 2.1. Hardware obligatorio

- **Placa de desarrollo:** STMicroelectronics NUCLEO-F103RB, basada en el microcontrolador STM32F103RBT6 (núcleo ARM Cortex-M3 operando a 72 MHz mediante reloj externo en modo *bypass*, 128 KB de memoria Flash y 20 KB de SRAM).
- **Interfaz de entrada del usuario:** un bloque *DIP-Switch* de 4 posiciones para selección de modo de operación y perfil de visualización, un pulsador táctil de confirmación y un potenciómetro lineal de 10 kΩ para el ajuste analógico de ganancia (con capacitor de filtrado de 100 nF).
- **Indicadores locales:** LED integrado `LD2` para estado normal (*heartbeat*), LED rojo de 5 mm para indicación visual de falla y un *buzzer* activo de 5 V comandado mediante un transistor NPN BC547 para alerta sonora.

### 2.2. Hardware adicional

- **Etapa de acondicionamiento de audio:** conector *jack* estéreo hembra de 3,5 mm, red resistiva sumadora de canales (dos resistencias de 10 kΩ al 1 %), capacitor de acople de 4,7 µF, divisor de polarización a 1,65 V (dos resistencias de 4,7 kΩ al 1 %), filtro pasabajos *anti-aliasing* RC de primer orden ($R = 2,2\ \text{k}\Omega$, $C = 10\ \text{nF}$, $f_c \approx 7,2\ \text{kHz}$) y dos diodos *Schottky* de protección (BAT42) hacia 3,3 V y GND.
- **Visualización espectral:** matriz LED RGB WS2812B de 8×8 alimentada por una fuente externa regulada de 5 V / 2 A (con capacitor electrolítico de desacoplo de 470 µF y resistencia serie de 330 Ω en la línea de datos).
- **Adaptación de nivel lógico:** circuito integrado SN74AHCT125N para elevar la señal PWM (*Pulse-Width Modulation*) de 800 kHz desde 3,3 V a 5 V con flancos rápidos compatibles con el protocolo WS2812B.
- **Pantalla local:** módulo OLED monocromático de 0,96 pulgadas (controlador SSD1306, resolución 128×64 píxeles) con interfaz I2C (*Inter-Integrated Circuit*) operando a 3,3 V y 400 kHz.
- **Comunicación inalámbrica:** módulo *Bluetooth Low Energy* HM-10 con interfaz UART (*Universal Asynchronous Receiver-Transmitter*) a niveles lógicos de 3,3 V.

---

## 3. Programación Obligatoria y Adicional

En esta sección se presenta la arquitectura de *firmware* diseñada para garantizar el cumplimiento de las restricciones de tiempo real.

### 3.1. Programación obligatoria

- **Arquitectura *Bare-Metal Event-Triggered*:** organizada bajo el patrón *Escrutar–Procesar–Actuar* sobre un *Super-Loop* sincronizado por la interrupción del temporizador `SysTick` cada 1 ms, sin funciones bloqueantes (`HAL_Delay` ni lazos de espera activa).
- **Máquina de estados finitos (FSM, *Finite State Machine*):** implementada en `task_system` para gestionar los modos de operación `NORMAL`, `SET_UP` y `FALLA`, junto con FSMs dedicadas para antirrebote de entradas y control no bloqueante de periféricos.
- **Bajo consumo energético:** ingreso automático al modo *Sleep* del núcleo ARM mediante la instrucción `__WFI()` (*Wait For Interrupt*) al finalizar el barrido de tareas de cada *tick* de 1 ms.
- **Instrumentación de tiempos:** medición en tiempo de ejecución de *WCET* (*Worst-Case Execution Time*), *BCET* (*Best-Case Execution Time*) y *LET* (*Last Execution Time*) mediante el contador de ciclos del módulo *DWT* (*Data Watchpoint and Trace*).

### 3.2. Programación adicional

- **Adquisición de audio por hardware:** el temporizador `TIM3` dispara el conversor analógico-digital `ADC1` a exactamente 16 kHz; las muestras se transfieren automáticamente a un doble *buffer* circular de 512 elementos mediante el canal 1 de *DMA1* (*Direct Memory Access*), notificando a la CPU cada 256 muestras (16 ms) sin intervención por muestra.
- **Procesamiento espectral optimizado:** cálculo de FHT de 256 puntos en punto fijo (`int16_t`) y estimación de magnitud mediante el algoritmo *Alpha Max Beta Min*, escalonado en pasos dentro de `task_dsp` para respetar el presupuesto temporal de 1 ms.
- **Controladores no bloqueantes con DMA:** generación de trenes de pulsos para la matriz WS2812B con `TIM1_CH1` + DMA, refresco paginado del OLED SSD1306 mediante `I2C1_TX` + DMA y transmisión de telemetría hacia el HM-10 mediante `USART1_TX` + DMA.
- **Persistencia en memoria no volátil:** almacenamiento de parámetros de configuración (ganancia, brillo máximo y perfil de visualización) en una página dedicada de la memoria Flash interna del microcontrolador al confirmar cambios en modo `SET_UP`.

---

## 4. Descripción del Comportamiento y *Statechart*

En esta sección se detalla la lógica de operación del analizador de espectro. El comportamiento global se divide en tres estados principales coordinados por `task_system`:

1. **Modo `NORMAL`:** el sistema adquiere la señal de audio de forma continua, ejecuta la FHT, aplica el escalado logarítmico en ocho bandas y actualiza la matriz WS2812B, el display OLED (mostrando el modo activo y la frecuencia pico) y la telemetría por BLE. Si se detecta saturación sostenida (*clipping*) en la entrada del ADC o una condición de error interno, transiciona al modo `FALLA`.
2. **Modo `SET_UP`:** al accionar el *DIP-Switch* `DIP_SW0`, el equipo pausa la representación espectral normal y habilita un menú de configuración en la pantalla OLED. El usuario ajusta la ganancia mediante el potenciómetro (`ADC2`) y el perfil de visualización mediante los *DIP-Switches* auxiliares. Al presionar el botón de confirmación (`BTN_OK`), los parámetros se guardan en memoria Flash interna y el sistema retorna a `NORMAL` al desactivar `DIP_SW0`.
3. **Modo `FALLA`:** ante una condición de saturación (clipping) en la entrada del ADC, el sistema detiene la visualización normal del espectro, activa el buzzer de alerta y muestra un aviso de saturación en la pantalla OLED (reportando también el estado vía BLE). El retorno automático al modo NORMAL se produce cuando la señal vuelve dentro del rango admisible del ADC, o bien transiciona al modo SET_UP si el usuario acciona DIP_SW0.

En la figura 2 se presenta el diagrama de estados (*Statechart*) correspondiente a la tarea principal del sistema.

```mermaid
stateDiagram-v2
    state check_init <<choice>>
    [*] --> check_init : Power ON / app_init(), cargar_flash()
    check_init --> MODO_NORMAL : [dip_sw0 == false]
    check_init --> MODO_SET_UP : [dip_sw0 == true]

    state MODO_NORMAL {
        [*] --> ADQUISICION_ACTIVA
        ADQUISICION_ACTIVA : ADQUISICION_ACTIVA
        ADQUISICION_ACTIVA : entry / put_actuator_status_led(RUN, true)
        ADQUISICION_ACTIVA : entry / put_actuator_buzzer(false)
        ADQUISICION_ACTIVA : do / Esperar buffer DMA (256 muestras)

        PROCESAR_FHT : PROCESAR_FHT
        PROCESAR_FHT : do / Ejecutar FHT 256 pts + Alpha Max Beta Min

        ACTUALIZAR_SALIDAS : ACTUALIZAR_SALIDAS
        ACTUALIZAR_SALIDAS : entry / put_actuator_matrix(ESPECTRO)
        ACTUALIZAR_SALIDAS : entry / put_actuator_oled(MODO_NORMAL)
        ACTUALIZAR_SALIDAS : entry / put_actuator_bt(TELEMETRIA_ON)

        ADQUISICION_ACTIVA --> PROCESAR_FHT : EV_DSP_BUF_READY
        PROCESAR_FHT --> ACTUALIZAR_SALIDAS : EV_DSP_DONE
        ACTUALIZAR_SALIDAS --> ADQUISICION_ACTIVA : Tick 1 ms
    }

    state MODO_SET_UP {
        [*] --> EDITAR_PARAMETROS
        EDITAR_PARAMETROS : EDITAR_PARAMETROS
        EDITAR_PARAMETROS : entry / put_actuator_status_led(RUN, false)
        EDITAR_PARAMETROS : entry / put_actuator_matrix(OFF)
        EDITAR_PARAMETROS : entry / put_actuator_oled(MODO_SETUP)
        EDITAR_PARAMETROS : do / Leer ADC2 (ganancia) y DIP_SW1..3

        GUARDAR_FLASH : GUARDAR_FLASH
        GUARDAR_FLASH : entry / pausar_tim3_adc()
        GUARDAR_FLASH : do / escribir_config_flash()
        GUARDAR_FLASH : exit / reanudar_tim3_adc()
        GUARDAR_FLASH : exit / put_actuator_oled(GUARDADO_OK)

        EDITAR_PARAMETROS --> GUARDAR_FLASH : EV_SYS_BTN_OK
        GUARDAR_FLASH --> EDITAR_PARAMETROS : EV_FLASH_OK
    }

    state MODO_FALLA {
        [*] --> ALERTA_SATURACION
        ALERTA_SATURACION : ALERTA_SATURACION
        ALERTA_SATURACION : entry / put_actuator_status_led(RUN, false)
        ALERTA_SATURACION : entry / put_actuator_buzzer(true)
        ALERTA_SATURACION : entry / put_actuator_matrix(OFF)
        ALERTA_SATURACION : entry / put_actuator_oled(MODO_FALLA)
        ALERTA_SATURACION : entry / put_actuator_bt(ALERTA_FALLA)
        ALERTA_SATURACION : do / Monitorear nivel de entrada ADC1
        ALERTA_SATURACION : exit / put_actuator_buzzer(false)
    }

    MODO_NORMAL --> MODO_SET_UP : EV_SYS_SETUP_ON [dip_sw0 == true]
    MODO_SET_UP --> MODO_NORMAL : EV_SYS_SETUP_OFF [dip_sw0 == false] / aplicar_nueva_config()

    MODO_NORMAL --> MODO_FALLA : [flag_clipping == true]
    MODO_FALLA --> MODO_NORMAL : [flag_clipping == false]
    MODO_FALLA --> MODO_SET_UP : EV_SYS_SETUP_ON [dip_sw0 == true]
```

*Figura 2: Diagrama de estados (Statechart) de la máquina de estados principal (`task_system`).*

---

## 5. Pruebas de Integración (Video)

En esta sección se documentan los casos de uso verificados sobre el prototipo físico integrado. En el video de demostración se exhiben las siguientes pruebas funcionales:

1. Encendido inicial, lectura de configuración almacenada en memoria Flash y verificación de operación en modo `NORMAL`.
2. Inyección de tonos puros de prueba (por ejemplo, 500 Hz, 2 kHz y 6 kHz) y señal musical, comprobando la correspondencia entre las bandas encendidas en la matriz WS2812B, la frecuencia pico en el OLED y la trama recibida por *Bluetooth* en un dispositivo móvil.
3. Ingreso al modo `SET_UP`, modificación de parámetros con el potenciómetro y confirmación de guardado persistente tras un reinicio de alimentación.
4. Inducción controlada de saturación en la entrada para validar el pasaje al modo `FALLA`, la activación del LED rojo y del *buzzer*, y la posterior recuperación.

**Enlace al video de demostración:** [A COMPLETAR: insertar link al video de YouTube o Google Drive con acceso público]

---

## 6. Esquema Eléctrico y Vistas de Cableado

En esta sección se especifica la asignación de periféricos, canales de DMA y pines del microcontrolador, junto con los esquemáticos y fotografías del montaje final.

En la tabla 1 se resume la distribución de los canales de `DMA1` del STM32F103RB, diseñada para evitar conflictos entre periféricos de alta demanda.

*Tabla 1: Asignación de canales de DMA1 en el microcontrolador STM32F103RBT6.*

| Canal DMA1 | Periférico asignado | Modo y ancho de dato | Función en el sistema |
| :--- | :--- | :--- | :--- |
<<<<<<< HEAD
| Canal 1 | `ADC1` | Circular, *Half-Word* (16 bits) | Doble *buffer* de 512 muestras de audio a 16 kHz. |
=======
| Canal 1 | `ADC1` | Circular, *Half-Word* (16 bits) | Doble *buffer* de 512 muestras de audio a 32 kHz. |
>>>>>>> 29abc6d97b0c0d0c812c243d2cd2b3d2623f65fb
| Canal 2 | `TIM1_CH1` | Normal, *Half-Word* (16 bits) | Envío de señal PWM a 800 kHz hacia la matriz WS2812B. |
| Canal 4 | `USART1_TX` | Normal, *Byte* (8 bits) | Transmisión no bloqueante de telemetría hacia el HM-10. |
| Canal 6 | `I2C1_TX` | Normal, *Byte* (8 bits) | Envío paginado de comandos y datos hacia el OLED SSD1306. |

En la tabla 2 se detalla el mapeo completo de pines (*pinout*) utilizado en la placa NUCLEO-F103RB, preservando los pines dedicados a depuración (`SWD`) y al puerto serie virtual del *ST-Link* (`USART2`).

*Tabla 2: Asignación de pines (pinout) de la placa NUCLEO-F103RB.*

| Pin MCU | Conector Arduino | Función configurada | Módulo / Señal conectada |
| :--- | :--- | :--- | :--- |
| `PA0` | `A0` | `ADC1_IN0` | Entrada de audio acondicionada (1,65 V de *offset*). |
| `PA1` | `A1` | `ADC2_IN1` | Cursor del potenciómetro de ganancia (10 kΩ). |
| `PA2`, `PA3` | *ST-Link* | `USART2_TX / RX` | Reservado para *Virtual COM* de depuración. |
| `PA5` | `D13` | `GPIO_Output` | LED integrado `LD2` (indicador modo `NORMAL`). |
| `PA6` | `D12` | `GPIO_Output` | Control de *buzzer* activo (vía transistor BC547). |
| `PA7` | `D11` | `GPIO_Output` | LED rojo indicador de modo `FALLA`. |
| `PA8` | `D7` | `TIM1_CH1` | Salida PWM hacia 74AHCT125N y `DIN` de WS2812B. |
| `PA9`, `PA10` | `D8`, `D2` | `USART1_TX / RX` | Comunicación UART con módulo BLE HM-10. |
| `PB8`, `PB9` | `D15`, `D14` | `I2C1_SCL / SDA` | Bus I2C (400 kHz) hacia display OLED SSD1306. |
| `PB4` | `D5` | `GPIO_Input` (*Pull-Up*) | Pulsador de confirmación (`BTN_OK`). |
| `PB5` | `D4` | `GPIO_Input` (*Pull-Up*) | `DIP_SW0`: selector de modo (`NORMAL` / `SET_UP`). |
| `PB10`, `PC7`, `PB6` | `D6`, `D9`, `D10` | `GPIO_Input` (*Pull-Up*) | `DIP_SW1` a `DIP_SW3`: configuración y perfiles. |
| `PA13`, `PA14`, `PB3` | *SWD* | `SWDIO`, `SWCLK`, `SWO` | Reservado para programación y depuración *on-chip*. |

En la figura 3 se muestra el esquema eléctrico completo del sistema, incluyendo la etapa analógica de entrada, la adaptación de nivel para la matriz y las conexiones de alimentación.

![Esquema Eléctrico](img/esquema_electrico.png)

*Figura 3: [A COMPLETAR: insertar imagen del esquema eléctrico completo].*

En la figura 4 se presentan las vistas superior e inferior del prototipo físico soldado en placa perforada.

![Prototipo Soldado](img/prototipo_soldado.png)

*Figura 4: [A COMPLETAR: insertar fotografías del prototipo final soldado sin protoboard ni cables Dupont].*

---

## 7. *Console & Build Analyzer*

En esta sección se informa la ocupación de memoria del *firmware* compilado en STM32CubeIDE, discriminada por secciones de código y datos.

En la figura 5 se observa la salida de consola de compilación y el análisis de uso de memoria Flash y SRAM obtenido mediante *Build Analyzer*.

![Build Analyzer](img/build_analyzer.png)

*Figura 5: [A COMPLETAR: insertar captura de pantalla de Console y Build Analyzer en STM32CubeIDE].*

Los valores de ocupación resultantes se resumen a continuación:

- **Sección `text` (código y constantes en Flash):** [A COMPLETAR] bytes.
- **Sección `data` (variables globales/estáticas inicializadas):** [A COMPLETAR] bytes.
- **Sección `bss` (variables globales/estáticas no inicializadas):** [A COMPLETAR] bytes.
- **Uso total de memoria FLASH:** [A COMPLETAR] KB / 128 KB ([A COMPLETAR] %).
- **Uso total de memoria RAM:** [A COMPLETAR] KB / 20 KB ([A COMPLETAR] %).

---

## 8. Medición de Tiempos (*WCET*)

En esta sección se presentan los tiempos de ejecución en el peor caso (*WCET*) medidos para cada tarea del *Super-Loop* mediante el contador de ciclos *DWT* (`cycle_counter_get_time_us()`), con el reloj del sistema operando a 72 MHz y *semihosting* deshabilitado.

Como referencia preliminar de viabilidad, en pruebas aisladas previas el núcleo de cálculo de la FHT de 256 puntos más la aproximación *Alpha Max Beta Min* arrojó un tiempo de ejecución de 335,38 µs a 72 MHz. En la tabla 3 se consolidan los resultados finales medidos sobre el sistema integrado.

*Tabla 3: Tiempos de ejecución en el peor caso (WCET) y períodos de las tareas del sistema.*

| Tarea | Rol en arquitectura | Período $T_i$ (ms) | *WCET* medido $C_i$ (µs) | Observaciones |
| :--- | :--- | :---: | :---: | :--- |
| `task_sensor` | Escrutar | 1 | [A COMPLETAR] | Lectura con antirrebote de botón, *DIP-Switches* y `ADC2`. |
| `task_dsp` | Procesar (Señal) | 16 *(escalonado en ticks de 1 ms)* | [A COMPLETAR] | FHT de 256 puntos, *Alpha Max Beta Min* y 8 bandas. |
| `task_system` | Procesar (Control) | 1 | [A COMPLETAR] | FSM principal, lógica de menú y gestión de Flash. |
| `task_matrix` | Actuar (WS2812B) | 16 | [A COMPLETAR] | Armado de *buffer* PWM y disparo de `TIM1_CH1` DMA. |
| `task_oled` | Actuar (SSD1306) | 1 *(paginado)* | [A COMPLETAR] | Envío de 1 página por *tick* mediante `I2C1` DMA. |
| `task_bt` | Actuar (HM-10) | 200 | [A COMPLETAR] | Formateo ASCII y disparo de `USART1` DMA. |
| `task_actuator` | Actuar (Alertas) | 1 | [A COMPLETAR] | Control no bloqueante de LEDs y *buzzer*. |
| **Total *Super-Loop*** | **Ciclo completo** | **1** | **[A COMPLETAR]** | **Debe resultar estrictamente menor a 1000 µs.** |

---

## 9. Factor de Uso ($U$)

En esta sección se calcula el factor de utilización de la CPU a partir de los valores de *WCET* ($C_i$) y los períodos efectivos ($T_i$) registrados en la tabla 3, empleando la ecuación de utilización para sistemas de tiempo real:

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

Reemplazando los valores experimentales medidos en la expresión anterior se obtiene:

$$U = \text{[A COMPLETAR: desarrollo numérico]} = \text{[A COMPLETAR]} \ \%$$

[A COMPLETAR: breve análisis interpretando el margen de tiempo libre disponible para que el microcontrolador permanezca en modo Sleep.]

---

## 10. Medición de Consumo

En esta sección se evalúa el consumo de corriente del sistema completo, comparando la operación continua sin gestión de energía frente a la estrategia de bajo consumo mediante la instrucción `__WFI()` en el *Super-Loop*.

En la tabla 4 se presentan las mediciones obtenidas en las líneas de alimentación de 3,3 V (microcontrolador y periféricos lógicos, medidos sobre el puente `JP6` de la NUCLEO-F103RB) y 5 V (fuente externa de la matriz WS2812B).

*Tabla 4: Consumo de corriente medido en distintos escenarios de operación.*

| Escenario de medición | Riel 3,3 V (MCU + lógica) | Riel 5 V (Matriz WS2812B) | Potencia total estimada |
| :--- | :---: | :---: | :---: |
| Modo `NORMAL` sin `__WFI()` | [A COMPLETAR] mA | [A COMPLETAR] mA | [A COMPLETAR] mW |
| Modo `NORMAL` con `__WFI()` | [A COMPLETAR] mA | [A COMPLETAR] mA | [A COMPLETAR] mW |
| Modo `SET_UP` con `__WFI()` | [A COMPLETAR] mA | [A COMPLETAR] mA | [A COMPLETAR] mW |

En la figura 6 se adjuntan las evidencias fotográficas de las mediciones realizadas con instrumental de laboratorio.

![Medición de Consumo](img/medicion_consumo.png)

*Figura 6: [A COMPLETAR: insertar fotografías del amperímetro / osciloscopio durante el ensayo de consumo].*

---

## 11. Uso de Herramientas de Inteligencia Artificial

En esta sección se declara el uso de herramientas de Inteligencia Artificial (IA) durante el desarrollo del trabajo, conforme a las pautas de transparencia de la cátedra.

Durante la elaboración del trabajo se emplearon asistentes de IA generativa como apoyo en las etapas de análisis de arquitectura (verificación de conflictos de pines y canales de DMA1 en el STM32F103RB), estructuración de la documentación en formato *Markdown* y *Mermaid*, y revisión de patrones de programación no bloqueante. Todas las decisiones de diseño eléctrico, el código implementado y las mediciones experimentales fueron verificados y validados por los integrantes del grupo sobre el hardware real.

---

## 12. Bibliografía

[1] STMicroelectronics, *RM0008 Reference Manual: STM32F101xx, STM32F102xx, STM32F103xx, STM32F105xx and STM32F107xx advanced Arm-based 32-bit MCUs*, Rev. 21, 2021.

[2] STMicroelectronics, *UM1724 User Manual: STM32 Nucleo-64 boards (MB1136)*, Rev. 14, 2020.

[3] Worldsemi, *WS2812B Intelligent Control LED Integrated Light Source Datasheet*, 2019.

[4] Solomon Systech, *SSD1306: 128 x 64 Dot Matrix OLED/PLED Segment/Common Driver with Controller Datasheet*, Rev. 1.1, 2008.

[5] Texas Instruments, *SN74AHCT125 Quadruple Bus Buffer Gates with 3-State Outputs Datasheet*, Rev. N, 2023.

<<<<<<< HEAD
[6] R. N. Bracewell, "The Fast Hartley Transform," *Proceedings of the IEEE*, vol. 72, no. 8, pp. 1010–1018, Aug. 1984.
=======
[6] R. N. Bracewell, "The Fast Hartley Transform," *Proceedings of the IEEE*, vol. 72, no. 8, pp. 1010–1018, Aug. 1984.
>>>>>>> 29abc6d97b0c0d0c812c243d2cd2b3d2623f65fb
