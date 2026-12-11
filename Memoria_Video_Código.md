<p align="center">
  <img src="imagenes/logo-fiuba.png" alt="Logo FIUBA" width="100%">
</p>

# Juego interactivo "Simón Dice"

## Memoria del Trabajo Final - TA134 Taller de Sistemas Embebidos

Autores: Tomás Antonio Lotierzo, Joaquín Alvarez, José Valls  
Padrones: 113495, 112327, 108024  
Curso-Grupo: 1-06  
Docentes: Dr. Ing. Ariel Lutenberg, Ing. Juan Manuel Cruz  
Fecha: 2.º cuatrimestre de 2026

> Estado del documento: esqueleto para evaluación preliminar. Las marcas `[COMPLETAR]` indican información pendiente.

---

## Índice

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Objetivo del trabajo](#11-objetivo-del-trabajo)
  - [1.2 Motivación e impacto](#12-motivación-e-impacto)
  - [1.3 Alcance del prototipo](#13-alcance-del-prototipo)
- [Capítulo 2: Introducción específica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.2 Casos de uso](#22-casos-de-uso)
  - [2.3 Componentes y protocolos utilizados](#23-componentes-y-protocolos-utilizados)
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Hardware](#31-hardware)
  - [3.2 Firmware](#32-firmware)
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas funcionales del hardware](#41-pruebas-funcionales-del-hardware)
  - [4.2 Pruebas funcionales del firmware](#42-pruebas-funcionales-del-firmware)
  - [4.3 Pruebas de integración](#43-pruebas-de-integración)
  - [4.4 Cumplimiento de requisitos](#44-cumplimiento-de-requisitos)
  - [4.5 Mediciones](#45-mediciones)
  - [4.6 Documentación del desarrollo](#46-documentación-del-desarrollo)
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
  - [5.1 Resultados obtenidos](#51-resultados-obtenidos)
- [Capítulo 6: Bibliografía y referencias](#capítulo-6-bibliografía-y-referencias)

---

# Capítulo 1: Introducción general

## 1.1 Objetivo del trabajo

El objetivo del trabajo fue diseñar e implementar una versión del juego de memoria "Simón Dice" como sistema embebido sobre la placa NUCLEO-F103RB. El sistema se diseñó para generar secuencias aleatorias de luces y sonidos, leer las respuestas del jugador y gestionar niveles de dificultad y puntajes.

Como objetivo secundario, se propuso almacenar el historial de puntajes y el puntaje récord en una memoria EEPROM externa.

## 1.2 Motivación e impacto

El trabajo combinó un juego clásico con un diseño embebido que integra entradas digitales y analógicas, actuadores, comunicación serie y persistencia de datos.

## 1.3 Alcance del prototipo

El alcance del prototipo comprende:

- Un juego con cuatro LED de colores y cuatro pulsadores, con secuencias de hasta 30 pasos.
- Dos niveles de dificultad: fácil (1000 ms de encendido y 500 ms de pausa) y difícil (400 ms de encendido y 200 ms de pausa).
- Un menú interactivo en una pantalla LCD de 16x2, navegado con un *joystick*.
- Sonidos generados con un *buzzer* pasivo.
- Persistencia de puntajes en una memoria EEPROM externa.

---

# Capítulo 2: Introducción específica

## 2.1 Requisitos del sistema

La tabla 2.1 presenta los requisitos definidos en la propuesta. Su cumplimiento se analiza en la sección 4.4.

Tabla 2.1: Requisitos del sistema

| Grupo | ID | Descripción |
| :--- | :---: | :--- |
| Lógica del juego | 1.1 | Generación de una secuencia pseudoaleatoria de colores. |
| | 1.2 | Ingreso de la secuencia con cuatro pulsadores asociados a los LED. |
| | 1.3 | Evaluación de cada pulsación en tiempo real. |
| | 1.4 | Aumento del nivel y de la longitud del patrón ante un acierto. |
| | 1.5 | Detención de la partida, indicación del error y presentación de estadísticas ante un fallo. |
| | 1.6 | Reproducción del patrón completo en cada ronda en modo fácil. |
| | 1.7 | Reproducción del patrón completo a mayor velocidad en modo difícil. |
| Interfaz audiovisual | 2.1 | Un color y un tono específico para cada LED. |
| | 2.2 | Encendido temporizado de los LED durante la secuencia. |
| | 2.3 | Encendido de cada LED mientras se mantiene presionado su pulsador. |
| | 2.4 | Antirrebote por *software* en todos los pulsadores. |
| | 2.5 | Lectura de entradas sin pérdida de pulsaciones rápidas. |
| Control analógico | 3.1 | *Joystick* analógico conectado al ADC. |
| | 3.2 | Navegación del menú solo con movimientos horizontales. |
| Pantalla LCD | 4.1 | Pantalla LCD de 16x2 con el estado de la partida, las configuraciones y los puntajes. |
| | 4.2 | Mensaje de bienvenida al iniciar. |
| | 4.3 | Menú principal para elegir la dificultad y consultar las marcas. |
| | 4.4 | Nivel actual visible durante la partida. |
| Menú | 5.1 | Navegación con *joystick* y pulsadores de selección. |
| | 5.2 | Cursor sobre la opción activa. |
| | 5.3 | Retorno al menú al perder. |
| Audio | 6.1 | *Buzzer* pasivo accionado por PWM. |
| | 6.2 | Un tono distinto para cada pulsador o color. |
| | 6.3 | Tono grave ante un error. |
| | 6.4 | Tonos cortos al interactuar con el menú. |
| Dificultad | 7.1 | Dos configuraciones: fácil (lenta) y difícil (rápida). |
| Persistencia | 8.1 | Almacenamiento del puntaje récord en la EEPROM. |
| | 8.2 | Almacenamiento de los últimos puntajes en la EEPROM. |
| | 8.3 | Consulta de puntajes desde el menú, fuera de una partida. |
| | 8.4 | Opción de menú para borrar el récord. |
| Robustez | 9.1 | Inicio con los LED y el audio inactivos. |
| | 9.2 | Aviso en pantalla ante fallas, sin bloqueo del sistema. |

### 2.1.1 Cambios de requisitos durante el trabajo

La tabla 2.2 registra los cambios respecto de la propuesta.

Tabla 2.2: Cambios de requisitos

| ID | Cambio | Justificación |
| :---: | :--- | :--- |
| 5.1 | La confirmación se realiza con la tecla verde y el pulsador del *joystick* permite volver atrás. | No se creyó necesario agregar otro botón que sólo se utilizaría en el menú, se decidió además utilizar el pulsador del joystick para utilizarlo lo más que se pueda. |
| 6.4 | No se implementaron los tonos del menú. | `[COMPLETAR]` |
| 8.2 | Se guardan los tres mejores puntajes en lugar de los últimos. | Se hizo un ranking de los mejores puntajes |
| 9.2 | No se implementó el aviso de falla en pantalla. | `[COMPLETAR]` |

## 2.2 Casos de uso

Las tablas 2.3 a 2.5 describen los tres casos de uso principales.

Tabla 2.3: Caso de uso 1, inicio de partida

| Elemento | Definición |
| :--- | :--- |
| Disparador | El jugador desea elegir la dificultad e iniciar una partida. |
| Precondiciones | El sistema está inicializado, la pantalla LCD muestra el menú principal y los LED y el *buzzer* están inactivos. |
| Flujo principal | El jugador se desplaza con el *joystick* y confirma con la tecla verde. El sistema genera la secuencia, inicializa el puntaje y muestra el nivel 1. |
| Flujos alternativos | El pulsador del *joystick* permite salir de la selección de dificultad. |

Tabla 2.4: Caso de uso 2, ejecución de ronda y validación

| Elemento | Definición |
| :--- | :--- |
| Disparador | Comienza una ronda de una partida activa. |
| Precondiciones | La dificultad está seleccionada y la secuencia acumulada está disponible. |
| Flujo principal | El sistema agrega un color, reproduce la secuencia y compara cada pulsación del jugador. Cuando el jugador completa la secuencia, el sistema incrementa el nivel y actualiza la pantalla LCD. |
| Flujos alternativos | Una tecla incorrecta o más de 10 s sin ingresar un color finalizan la partida. |

Tabla 2.5: Caso de uso 3, cierre de partida y registro de récord

| Elemento | Definición |
| :--- | :--- |
| Disparador | El jugador comete un error o se agota el tiempo. |
| Precondiciones | Hay una partida en ejecución con una condición de fallo. |
| Flujo principal | El sistema señaliza el error, muestra el puntaje, lo compara con el récord de la EEPROM y actualiza el récord si corresponde. Luego de 3 s, regresa al menú. |
| Flujos alternativos | Si el récord no se supera, se conserva el vigente. Si se completan los 30 niveles, se muestra el mensaje de victoria. |

## 2.3 Componentes y protocolos utilizados

### 2.3.1 Placa NUCLEO-F103RB

La placa se basa en un microcontrolador STM32F103RBT6 (ARM Cortex-M3), con 128 KB de memoria Flash y 20 KB de RAM. El reloj del sistema se configuró en 64 MHz.

<p align="center">
  <img src="imagenes/NUCLEO-L053R8.JPG" alt="NUCLEO-L053R8" width="100%">
</p>

### 2.3.2 Pantalla LCD 16x2

Se utilizó una pantalla LCD alfanumérica de dos líneas de 16 caracteres, conectada en forma paralela y alimentada con 5 V.

<p align="center">
  <img src="imagenes/LCD.jpg" alt="LCD" width="100%">
</p>

### 2.3.3 Memoria EEPROM 24C02

La 24C02 es una memoria no volátil de 2 kbit (256 bytes) con interfaz I2C.

<p align="center">
  <img src="imagenes/EEPROM.png" alt="EEPROM" width="100%">
</p>

### 2.3.4 *buzzer* pasivo

Buzzer pasivo genérico que genera los sonidos del juego. Se utilizó un amplificador Nmos para aumentar el volumen del mismo.

<p align="center">
  <img src="imagenes/BUZZER.jpg" alt="BUZZER" width="100%">
</p>

### 2.3.5 LED de juego

Los cuatro LED, que se muestran en la figura 2.1, forman el patrón que el jugador debe reconocer y reproducir.

<p align="center">
  <img src="imagenes/LED.jpg" alt="LED" width="100%">
</p>

Figura 2.1: LED de juego.

### 2.3.6 Pulsadores y pulsador del *joystick*

La figura 2.2 muestra los pulsadores y el *joystick*. Cada pulsador representa uno de los colores que se deben reproducir en el juego. El *joystick* se utilizó para navegar por el menú, como desafío del trabajo y porque resulta la opción de navegación más natural para el jugador.

<p align="center">
  <img src="imagenes/JOYSTICK.jpg" alt="JOYSTCICK" width="100%">
</p>
<p align="center">
  <img src="imagenes/PULSADOR.jpg" alt="PULSADOR" width="100%">
</p>

Figura 2.2: Pulsadores y *joystick*.

---

# Capítulo 3: Diseño e implementación

## 3.1 Hardware

### 3.1.1 Diagrama en bloques

La figura 3.1 muestra la arquitectura de *hardware* prevista.

```mermaid
flowchart LR
    BTN["Teclado matricial 4x4<br/>(4 teclas de juego)"] -->|GPIO| MCU["NUCLEO-F103RB"]
    SEL["Pulsador del joystick (ESC)"] -->|GPIO| MCU
    JOY["Joystick analógico"] -->|ADC| MCU
    MCU -->|GPIO| LED["4 LED de colores"]
    MCU -->|PWM| BUZ["Buzzer pasivo"]
    MCU <-->|I2C| EEP["EEPROM 24C02"]
    MCU -->|"paralelo"| LCD["LCD 16x2"]
```

Figura 3.1: Diagrama en bloques del sistema.

### 3.1.2 Asignación de pines

La tabla 3.1 presenta la asignación de pines del proyecto.

Tabla 3.1: Asignación de pines

| Pin del microcontrolador | Etiqueta | Configuración | Función |
| :---: | :---: | :--- | :--- |
| PA10 | D2 | Entrada con *pull-down* | Pulsador verde |
| PB5 | D4 | Entrada con *pull-down* | Pulsador rojo |
| PB4 | D5 | Entrada con *pull-down* | Pulsador amarillo |
| PB6 | D10 | Entrada con *pull-down* | Pulsador azul |
| PB10 | D6 | Salida | LED verde |
| PA8 | D7 | Salida | LED rojo |
| PA9 | D8 | Salida | LED amarillo |
| PC7 | D9 | Salida | LED azul |
| PA1 | A1 | ADC1_IN1 | Eje horizontal del *joystick* |
| PB8 | SCL | I2C1 | Reloj del bus I2C |
| PB9 | SDA | I2C1 | Datos del bus I2C |
| PA0 | A0 | PWM (TIM2_CH1) | *Buzzer* |

### 3.1.3 Esquema eléctrico

El esquema eléctrico se presentará en la figura 3.2.

`[COMPLETAR: figura 3.2, diagrama eléctrico]`

### 3.1.4 Placa base y cableado

La figura 3.3 muestra el prototipo en *protoboard* utilizado en las primeras pruebas.

<p align="center"><img src="imagenes/prototipo.jpeg" width="1000"></p>

Figura 3.3: Prototipo inicial en *protoboard* con la placa NUCLEO-F103RB, el teclado matricial, el *joystick* y la pantalla LCD.

<!-- Reemplazar por la placa final cuando esté lista. -->

### 3.1.5 Problemas encontrados y decisiones de diseño

`[COMPLETAR: problemas encontrados y decisiones de diseño]`

<!-- Definir el contenido con el resto del grupo. -->

## 3.2 Firmware

### 3.2.1 Arquitectura: ejecutivo cíclico y Event-Triggered System

El *firmware* se diseñó como un sistema *bare metal* del tipo *Event-Triggered System*, con un *tick* de 1 ms generado por SysTick y tareas no bloqueantes. La figura 3.4 muestra el flujo de información entre las tareas.

```mermaid
flowchart LR
    TICK["SysTick 1 ms"] --> APP["app_update()"]
    APP --> S["task_sensor<br/>Escrutar"]
    S -->|cola de eventos| Y["task_system<br/>Procesar"]
    Y -->|interfaz de eventos| A["task_actuator<br/>Actuar"]
    Y <--> M["EEPROM"]
    Y --> D["LCD"]
```

Figura 3.4: Arquitectura de tareas del *firmware*.

### 3.2.2 Módulos de software

La tabla 3.2 resume los módulos del *firmware*.

Tabla 3.2: Módulos del firmware

| Módulo | Responsabilidad | Período |
| :--- | :--- | :---: |
| `app.c` | Inicialización, ejecutivo cíclico y medición de tiempos. | 1 ms |
| `task_sensor.c` | Antirrebote de pulsadores y lectura del *joystick*. | 1 ms |
| `task_system.c` | Lógica del juego y del menú. | 1 ms |
| `task_actuator.c` | Control de los LED y del *buzzer*. | 1 ms |
| `display.c` | Control de la pantalla LCD. | 1ms |
| `eeprom.c` | Control de la memoria EEPROM. | 1ms |

### 3.2.3 Máquinas de estado

La lógica de `task_system.c` se organizó en dos modos de operación: SET_UP (menú y puntajes) y NORMAL (partida). La figura 3.5 muestra su máquina de estados. En el diagrama, NEXT y BACK corresponden al *joystick*, OK a la tecla verde y ESC al pulsador del *joystick*.

```mermaid
stateDiagram-v2
    [*] --> SET_UP
    state SET_UP {
        [*] --> WELCOME
        WELCOME --> DIFFICULT : 2 s
        DIFFICULT --> RECORD : NEXT
        RECORD --> DIFFICULT : BACK
        RECORD --> HISTORY : NEXT
        HISTORY --> RECORD : BACK
        DIFFICULT --> EASY : OK
        EASY --> HARD : NEXT
        HARD --> EASY : BACK
        EASY --> DIFFICULT : ESC
        HARD --> DIFFICULT : ESC
        RECORD --> ERASED : OK
        ERASED --> RECORD : OK (borra) o ESC
        HISTORY --> SAVED_1 : OK
        SAVED_1 --> SAVED_2 : NEXT
        SAVED_2 --> SAVED_1 : BACK
        SAVED_2 --> SAVED_3 : NEXT
        SAVED_3 --> SAVED_2 : BACK
        SAVED_1 --> HISTORY : ESC
        SAVED_2 --> HISTORY : ESC
        SAVED_3 --> HISTORY : ESC
    }
    state NORMAL {
        [*] --> START
        START --> MOSTRAR_SEC
        MOSTRAR_SEC --> TEMP_COLOR : fin de pausa
        TEMP_COLOR --> MOSTRAR_SEC : fin de color
        MOSTRAR_SEC --> LEER_SEC : fin de secuencia
        LEER_SEC --> MOSTRAR_SEC : nivel completado
        LEER_SEC --> GAME_OVER : error o 10 s
        MOSTRAR_SEC --> WIN : 30 niveles superados
    }
    SET_UP --> NORMAL : OK en EASY o HARD
    NORMAL --> SET_UP : 3 s tras WIN o GAME_OVER
```

Figura 3.5: Modos de operación y máquina de estados del sistema.

La figura 3.6 muestra la máquina de estados prevista para el antirrebote de cada pulsador.

```mermaid
stateDiagram-v2
    [*] --> UP
    UP --> FALLING : pulsado
    FALLING --> UP : rebote
    FALLING --> DOWN : estable (envía evento)
    DOWN --> RISING : soltado
    RISING --> DOWN : rebote
    RISING --> UP : estable (envía evento)
```

Figura 3.6: Máquina de estados del antirrebote.

#### Detalle de la máquina de estados del sistema (`task_system`)

La figura 3.5 se complementa con las siguientes tablas. Los eventos del menú se corresponden con las entradas físicas así:

| Evento del diagrama | Evento del código | Entrada física |
| :--- | :--- | :--- |
| NEXT | `EV_SYS_JOY_RIGHT` | *Joystick* a la derecha |
| BACK | `EV_SYS_JOY_LEFT` | *Joystick* a la izquierda |
| OK | `EV_SYS_GREEN_OFF` | Pulsador verde (al soltar) |
| ESC | `EV_SYS_JOY_SW_OFF` | Pulsador del *joystick* (al soltar) |

Tabla 3.7: Eventos del menú y su entrada física.

| Parámetro | Fácil | Difícil |
| :--- | :---: | :---: |
| LED encendido al mostrar un color | 1000 mS | 400 mS |
| Pausa entre colores | 500 mS | 200 mS |

Tabla 3.8: Tiempos de la secuencia según la dificultad.

Valores comunes: bienvenida 2000 mS, pausa antes de mostrar cada secuencia 1000 mS, tiempo máximo para ingresar cada color 10000 mS, mensaje de fin de partida 3000 mS, 30 niveles y 100 puntos por nivel completado (máximo 3000 puntos).

| Estado | Evento / condición | Acción | Estado siguiente |
| :--- | :--- | :--- | :--- |
| WELCOME | Transcurren 2000 ticks | Ignora todos los eventos mientras tanto | DIFFICULT |
| DIFFICULT | NEXT | Ninguna | RECORD |
| DIFFICULT | OK | Ninguna | EASY |
| EASY | NEXT | Ninguna | HARD |
| EASY | ESC | Ninguna | DIFFICULT |
| EASY | OK | Dificultad = fácil | START |
| HARD | BACK | Ninguna | EASY |
| HARD | ESC | Ninguna | DIFFICULT |
| HARD | OK | Dificultad = difícil | START |
| RECORD | NEXT | Ninguna | HISTORY |
| RECORD | BACK | Ninguna | DIFFICULT |
| RECORD | OK | Ninguna | ERASED |
| ERASED | OK | `scores_clear()` (borra el top 3) | RECORD |
| ERASED | ESC | Ninguna | RECORD |
| HISTORY | BACK | Ninguna | RECORD |
| HISTORY | OK | Ninguna | SAVED_1 |
| SAVED_1 | NEXT | Ninguna | SAVED_2 |
| SAVED_1 | ESC | Ninguna | HISTORY |
| SAVED_2 | NEXT | Ninguna | SAVED_3 |
| SAVED_2 | BACK | Ninguna | SAVED_1 |
| SAVED_2 | ESC | Ninguna | HISTORY |
| SAVED_3 | BACK | Ninguna | SAVED_2 |
| SAVED_3 | ESC | Ninguna | HISTORY |

Tabla 3.9: Estados, eventos y acciones del menú (SET_UP). Cualquier otro evento se consume y se descarta.

| Estado | Evento / condición | Acción | Estado siguiente |
| :--- | :--- | :--- | :--- |
| START | Automático (1 tick) | Fija los tiempos según la dificultad, genera 30 colores aleatorios (semilla `HAL_GetTick()`), `nivel = 1`, `tick = 1000`, apaga los LED y descarta eventos pendientes | MOSTRAR_SEC |
| MOSTRAR_SEC | `nivel > 30` | Calcula y guarda el puntaje (`scores_add`), apaga los LED, `tick = 3000` | WIN |
| MOSTRAR_SEC | Quedan colores por mostrar y `tick > 0` | Decrementa `tick` (pausa) | MOSTRAR_SEC |
| MOSTRAR_SEC | Quedan colores por mostrar y `tick = 0` | Enciende el LED del color; `tick` = tiempo encendido | TEMP_COLOR |
| MOSTRAR_SEC | Secuencia completa | Descarta eventos, `nivel_leido = 0`, `tick = 10000` | LEER_SEC |
| TEMP_COLOR | `tick > 0` | Decrementa `tick` | TEMP_COLOR |
| TEMP_COLOR | `tick = 0` | Apaga LED y *buzzer*, avanza al siguiente color, `tick` = pausa | MOSTRAR_SEC |
| LEER_SEC | Botón de color presionado | Enciende su LED y su tono | LEER_SEC |
| LEER_SEC | Botón soltado, color correcto | Apaga LED y tono, `nivel_leido++`, reinicia `tick = 10000` | LEER_SEC |
| LEER_SEC | Color correcto y `nivel_leido ≥ nivel` | `nivel++`, `tick = 1000` | MOSTRAR_SEC |
| LEER_SEC | Botón soltado, color incorrecto | Puntaje = (`nivel` − 1) × 100, `scores_add`, tono GAME_OVER, `tick = 3000` | GAME_OVER |
| LEER_SEC | `tick = 0` (10 s sin respuesta) | Ídem anterior | GAME_OVER |
| WIN / GAME_OVER | `tick > 0` | Muestra el mensaje final; ignora eventos | Sin cambio |
| WIN / GAME_OVER | `tick = 0` | Apaga LED (y tono en GAME_OVER), descarta eventos | DIFFICULT |

Tabla 3.10: Estados, eventos y acciones del juego (NORMAL). El color se evalúa al **soltar** el pulsador. Los eventos del *joystick* durante el juego se descartan. Si el puntaje es mayor al tercero guardado se almacena, y si supera al primero la pantalla muestra «NUEVO RECORD!» en lugar de «GAME OVER».

#### Interacción entre tareas

```mermaid
flowchart LR
    S[task_sensor] -->|EV_SYS_*| Q[(Cola de eventos<br/>16 posiciones)]
    J[task_joystick] -->|EV_SYS_JOY_*| Q
    Q --> SYS[task_system]
    SYS -->|EV_LED_*| A[task_actuator]
    SYS -->|EV_BUZZER_*| B[task_buzzer]
    SYS -->|put_event_task_display| D[task_display]
    SYS <-->|scores_add / get / clear| SC[scores]
    SC --> E[eeprom]
```

Figura 3.13: Flujo de eventos entre las tareas.

`task_sensor` y `task_joystick` solo producen eventos; `task_system` es la única que los consume (uno por tick) y decide qué ordenar a las tareas de salida (LED, *buzzer* y LCD).`

### 3.2.4 Modos de operación

La tabla 3.3 describe los modos de operación.

Tabla 3.3: Modos de operación

| Modo | Descripción |
| :--- | :--- |
| SET_UP | Es el modo inicial. Incluye la bienvenida, la selección de dificultad, el récord, los tres mejores puntajes y el borrado. |
| NORMAL | Genera y reproduce la secuencia, lee las teclas y registra el puntaje. Cada nivel completado suma puntos. |

### 3.2.5 Persistencia en EEPROM

El módulo `scores` guarda los tres mejores puntajes en la memoria 24C02 mediante I2C. Ofrece las funciones `scores_init()`, `scores_add()`, `scores_get()`, `scores_get_record()` y `scores_clear()`.

### 3.2.6 Acondicionamiento de la entrada analógica

La figura 3.7 muestra el procesamiento previsto para el *joystick*.

```mermaid
flowchart LR
    J["Joystick (PA1)"] --> ADC["ADC1<br/>12 bits"] --> F["Filtro de<br/>promedio"] --> Z["Zona muerta"] --> E["Evento<br/>izquierda / derecha"]
```

Figura 3.7: Procesamiento de la señal del *joystick*.

`[COMPLETAR: método de adquisición (polling, interrupción o DMA), largo del filtro y umbrales en cuentas]`

<!-- Completa Joaquín, autor del código. -->

---

# Capítulo 4: Ensayos y resultados

## 4.1 Pruebas funcionales del hardware

La tabla 4.1 resume los ensayos de *hardware*.

Tabla 4.1: Ensayos de hardware

| Ensayo | Procedimiento | Resultado esperado | Resultado obtenido | Estado |
| :--- | :--- | :--- | :--- | :---: |
| LED | Encendido individual. | Encendido del color correcto. | Realizado. | 🟢 |
| Pulsadores | Lectura del nivel lógico. | Nivel bajo al presionar. | Realizado. | 🟢 |
| *Joystick* | Lectura en el centro y en los extremos. | Valores diferenciables. | Realizado. | 🟢 |
| *Buzzer* | Generación de cada tono. | Frecuencia correcta. | Realizado. | 🟢 |
| LCD | Escritura de texto. | Texto legible. | Realizado. | 🟢 |
| EEPROM | Escritura, apagado y lectura. | Conservación del dato. | Parcial: el dato solo se conserva mientras el equipo está encendido. | 🟡 |

`[COMPLETAR: fotografías del prototipo funcional]`

## 4.2 Pruebas funcionales del firmware

La tabla 4.2 resume los ensayos de *firmware*.

Tabla 4.2: Ensayos de firmware

| Ensayo | Resultado | Estado |
| :--- | :--- | :---: |
| Antirrebote de pulsadores | Realizado. | 🟢 |
| Lectura y filtrado del *joystick* | Realizado. | 🟢 |
| Generación de la secuencia pseudoaleatoria | Realizado en *protoboard*. | 🟢 |
| Validación de la secuencia y del tiempo límite | Realizado en *protoboard*. | 🟢 |
| Diferencia de velocidad entre los modos fácil y difícil | Realizado. | 🟢 |
| Navegación del menú | Realizado en *protoboard*. | 🟢 |
| Persistencia en EEPROM tras cortar la alimentación | Realizado | 🟢 |
| Entrada y salida del modo de bajo consumo | No realizado. | 🔴 |

`[COMPLETAR: fotografías del prototipo]`

## 4.3 Pruebas de integración

La tabla 4.3 resume los ensayos de integración.

Tabla 4.3: Ensayos de integración

| Caso de uso | Prueba | Resultado |
| :---: | :--- | :--- |
| 1 | Encendido, navegación del menú e inicio de partida. | Realizado. |
| 2 | Partida de varios niveles en ambas dificultades. | Realizado. |
| 3 | Error, nuevo récord y consulta tras reiniciar el equipo. | No realizado. |

Video del funcionamiento: `[COMPLETAR: enlace]`

## 4.4 Cumplimiento de requisitos

La tabla 4.4 resume el cumplimiento de los requisitos de la tabla 2.1. Referencias: 🟢 cumplido, 🟡 parcial, 🔴 no cumplido y N/A no aplica.

Tabla 4.4: Cumplimiento de requisitos

| ID | Requisito | Hardware | Firmware |
| :---: | :--- | :---: | :---: |
| 1.1 | Generación de una secuencia pseudoaleatoria de colores. | N/A | 🟢 |
| 1.2 | Ingreso de la secuencia con cuatro pulsadores asociados a los LED. | 🟢 | 🟢 |
| 1.3 | Evaluación de cada pulsación en tiempo real. | N/A | 🟢 |
| 1.4 | Aumento del nivel y de la longitud del patrón ante un acierto. | N/A | 🟢 |
| 1.5 | Detención de la partida, indicación del error y presentación de estadísticas ante un fallo. | N/A | 🟢 |
| 1.6 | Reproducción del patrón completo en cada ronda en modo fácil. | N/A | 🟢 |
| 1.7 | Reproducción del patrón completo a mayor velocidad en modo difícil. | N/A | 🟢 |
| 2.1 | Un color y un tono específico para cada LED. | 🟢 | 🟢 |
| 2.2 | Encendido temporizado de los LED durante la secuencia. | 🟢 | 🟢 |
| 2.3 | Encendido de cada LED mientras se mantiene presionado su pulsador. | 🟢 | 🟢 |
| 2.4 | Antirrebote por *software* en todos los pulsadores. | N/A | 🟢 |
| 2.5 | Lectura de entradas sin pérdida de pulsaciones rápidas. | 🟢 | |
| 3.1 | *Joystick* analógico conectado al ADC. | 🟢 | 🟢 |
| 3.2 | Navegación del menú solo con movimientos horizontales. | 🟢 | 🟢 |
| 4.1 | Pantalla LCD de 16x2 con el estado de la partida, las configuraciones y los puntajes. | 🟢 | 🟢 |
| 4.2 | Mensaje de bienvenida al iniciar. | 🟢 | 🟢 |
| 4.3 | Menú principal para elegir la dificultad y consultar las marcas. | 🟢 | 🟢 |
| 4.4 | Nivel actual visible durante la partida. | 🟢 | 🟢 |
| 5.1 | Navegación con *joystick* y pulsadores de selección. | 🟢 | 🟢 |
| 5.2 | Cursor sobre la opción activa. | 🟢 | 🟢 |
| 5.3 | Retorno al menú al perder. | 🟢 | 🟢 |
| 6.1 | *Buzzer* pasivo accionado por PWM. | 🟢 | 🟢 |
| 6.2 | Un tono distinto para cada pulsador o color. | 🟢 | 🟢 |
| 6.3 | Tono grave ante un error. | 🟢 | 🟢 |
| 6.4 | Tonos cortos al interactuar con el menú. | 🔴 | 🔴 |
| 7.1 | Dos configuraciones: fácil (lenta) y difícil (rápida). | N/A | 🟢 |
| 8.1 | Almacenamiento del puntaje récord en la EEPROM. | 🟡 | 🟢 |
| 8.2 | Almacenamiento de los últimos puntajes en la EEPROM. | 🟡 | 🟡 |
| 8.3 | Consulta de puntajes desde el menú, fuera de una partida. | 🟢 | 🟢 |
| 8.4 | Opción de menú para borrar el récord. | 🟢 | 🟢 |
| 9.1 | Inicio con los LED y el audio inactivos. | 🟢 | 🟢 |
| 9.2 | Aviso en pantalla ante fallas, sin bloqueo del sistema. | N/A | 🔴 |

`[COMPLETAR: motivos de los requisitos no cumplidos o cumplidos parcialmente]`

## 4.5 Mediciones

### 4.5.1 Consola y Build Analyzer

Las tablas 4.5 y 4.6 y las figuras 4.1 y 4.2 resumen la compilación en configuración Debug del 10/12/2026.

Tabla 4.5: Uso de memoria por secciones

| Sección | Tamaño | Región |
| :--- | :---: | :--- |
| `.isr_vector` | 268 B | FLASH |
| `.text` | 35,59 KB | FLASH |
| `.rodata` | 2,44 KB | FLASH |
| `.ARM`, `.init_array`, `.fini_array` | 16 B | FLASH |
| `.data` | 188 B | RAM (copia inicial en FLASH) |
| `.bss` | 1,29 KB | RAM |
| `._user_heap_stack` | 1,5 KB | RAM |

Tabla 4.6: Uso de memoria por regiones

| Región | Total | Usado | Libre | Usado (%) |
| :--- | :---: | :---: | :---: | :---: |
| RAM | 20 KB | 2,97 KB | 17,03 KB | 14,84 |
| FLASH | 128 KB | 38,49 KB | 89,51 KB | 30,07 |

<p align="center"><img src="imagenes/build_regiones.jpeg" width="500"></p>

Figura 4.1: Build Analyzer, uso por regiones.

<p align="center"><img src="imagenes/build_secciones.jpeg" width="500"></p>

Figura 4.2: Build Analyzer, detalle por secciones.

### 4.5.2 Tiempos de ejecución (WCET)

Los tiempos se obtuvieron con la vista Live Expressions. La tabla 4.7 los resume y las figuras 4.3 y 4.4 muestran las lecturas.

Tabla 4.7: Tiempos de ejecución por tarea

| Tarea | Nombre | BCET (µs) | WCET (µs) | C/T (T = 1000 µs) |
| :---: | :--- | :---: | :---: | :---: |
| 0 | task_sensor_update | 15 | 15 | 0,015 |
| 1 | task_joystick_update | 3 | 3 | 0,003 |
| 2 | task_display_update | 2 | 78 | 0,078 |
| 3 | task_system_update | 4 | 99 | 0,099 |
| 4 | task_actuator_update | 7 | 7 | 0,007 |
| 5 | task_buzzer_update | 2 | 2 | 0,002 |
| Total | | | 204 | 0,204 |

<p align="center"><img src="imagenes/wcet_1.jpeg" width="500"></p>

Figura 4.3: Mediciones de las tareas 0 a 2.

<p align="center"><img src="imagenes/wcet_2.jpeg" width="500"></p>

Figura 4.4: Mediciones de las tareas 2 a 5.

### 4.5.3 Factor de uso de la CPU

El factor de uso se calculó según la ecuación (4.1), donde C es el peor tiempo de ejecución y T es el período de cada tarea.

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i} \qquad (4.1)$$

El resultado preliminar fue U = 204 µs / 1000 µs = 0.204, significa que el uso maximo de CPU es de 20.4% para ejecutar las tareas del sistema, y permanece libre el porcentaje restante. Por lo tanto, cumple con el margen U < 1.

### 4.5.4 Consumo

A partir de las mediciones obtenidas, se verificó que la incorporación del modo Sleep en el lazo principal redujo el consumo de corriente del microcontrolador en la línea de 3,3 V de 30,1 mA a 14,8 mA. Mientras que en la línea de 5 V, el consumo descendió de 37,5 mA a 22,5 mA.

Tabla 4.8: Medidas del consumo de la placa

| Condición de Alimentación | Modo de Trabajo | Consumo Medido (mA) | Observaciones |
| :--- | :--- | :--- | :--- |
| 3.3V | Normal (Sin bajo consumo) | 30.1 | Sistema activo, todos los periféricos encendidos evaluando condiciones. |
| 3.3V | Sleep (Bajo consumo) | 14.8 | CPU en Sleep, interrupciones habilitadas. Esperando Wake-Up. |
| 5V | Normal (Sin bajo consumo) | 37.5 | Sistema activo, alimentado desde pin de 5V. |
| 5V | Sleep (Bajo consumo) | 22.5 | CPU en Sleep, alimentado desde pin de 5V. |


<p align="center"><img src="imagenes/Modo NORMAL 3.3V.jpeg" width="500"></p>
Figura 4.6: Medición de corriente en JP6 (Modo NORMAL)

<p align="center"><img src="imagenes/Modo SLEEP 3.3V.jpeg" width="500"></p>
Figura 4.7: Medición de corriente en JP6 (Modo SLEEP)

<p align="center"><img src="imagenes/Modo NORMAL 5V.jpeg" width="500"></p>
Figura 4.8: Medición de corriente en JP5 (Modo NORMAL)

<p align="center"><img src="imagenes/Modo SLEEP 5V.jpeg" width="500"></p>
Figura 4.9: Medición de corriente en JP5 (Modo SLEEP)

## 4.6 Documentación del desarrollo

La tabla 4.9 resume el estado de la documentación.

Tabla 4.9: Documentación del desarrollo

| Elemento | Estado | Ubicación |
| :--- | :---: | :--- |
| Propuesta | Realizado | `Propuesta.md` |
| Informe de avance | Realizado | `Informe_de_Avance.md` |
| Esquema eléctrico | Pendiente | `[COMPLETAR]` |
| Código fuente | Realizado | `[COMPLETAR]` |
| Video | Pendiente | `[COMPLETAR]` |
| Memoria | Esqueleto | `Memoria_Video_Código.md` |

---

# Capítulo 5: Conclusiones

## 5.1 Resultados obtenidos

Se aplicaron los contenidos de la materia mediante la programación del juego "Simón Dice" en una placa NUCLEO-F103RB con código no bloqueante.

<!-- Ampliar las conclusiones. -->

---

## Capítulo 6: Uso de herramientas de inteligencia artificial

En este trabajo se utilizo herramientas de inteligencia artificial (IA) para la generación y correciones del codigo. Se uso para el funcionamiento del buzzer, comunicación en I2C para la memoria EEPROM, y correciones en algunos aspectos del sistema. Se evaluó el codigo en cada etapa previamente antes de implementarse al proyecto.

---

# Capítulo 7: Bibliografía y referencias

[1] STMicroelectronics, "STM32F103x8": https://www.alldatasheet.com/html-pdf/201586/STMICROELECTRONICS/STM32F103X8/1948/1/STM32F103X8.html

[2] STMicroelectronics, "UM1724: STM32 Nucleo-64 boards user manual": https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf

[3] STMicroelectronics, "EEPROM 24C02": https://www.alldatasheet.com/datasheet-pdf/pdf/23727/STMICROELECTRONICS/24C02.html

[4] Crystalfontz America, Inc. "LCD1602A": https://www.alldatasheet.com/view.jsp?Searchword=Lcd1602a&gad_source=1&gad_campaignid=1434060638&gclid=CjwKCAiAuOnYBhA1EiwAH9Hv_Dbi5-b_O64gFgXvS7n_gbVUgwN-oV2F_1wc-lpUrgJYwrd8d2VZSRoCMHoQAvD_BwE

[5] A. Lutenberg, P. Gomez y E. Pernia, "A Beginner's Guide to Designing Embedded System Applications on Arm Cortex-M Microcontrollers". Arm Education Media: https://www.arm.com/resources/education/books/designing-embedded-systems
