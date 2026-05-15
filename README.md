# Tecnicas Digitales II - TP3

Proyecto desarrollado con ESP32 y PlatformIO para la materia Tecnicas Digitales II.

Este trabajo continua lo realizado en TP1 y TP2:

- TP1: multiplexacion de displays de 7 segmentos con timer por hardware.
- TP2: medicion de temperatura con termistor NTC y ADC del ESP32.
- TP3 etapa 1: reemplazo de dos displays individuales por un modulo de 4 digitos de 7 segmentos.

## Descripcion

El programa mide temperatura usando un divisor resistivo con un termistor NTC 103 de 10K y muestra el resultado en un display de 4 digitos de 7 segmentos.

El formato de visualizacion previsto es:

```text
25.3 grados -> 25.3°
```

La distribucion del display es:

- Digito 1: decena de la temperatura.
- Digito 2: unidad de la temperatura y punto decimal encendido.
- Digito 3: decimal de la temperatura.
- Digito 4: simbolo de grados.

El simbolo de grados se arma encendiendo los segmentos:

```text
A, B, F y G
```

## Hardware utilizado

- ESP32 DOIT DevKit V1.
- Modulo de 4 digitos de 7 segmentos.
- 8 resistencias limitadoras para segmentos A-G y DP.
- 4 transistores NPN para habilitar los digitos.
- 4 resistencias de base para los transistores.
- Termistor NTC 103 de 10K.
- Resistencia fija R1 de 10K.
- Capacitor de filtrado de 100 nF.
- Protoboard y cableado.

## Conexion del sensor

El sensor de temperatura se mantiene igual que en TP2:

```text
3.3V -> R1 10K -> GPIO34 -> NTC 10K -> GND
```

El capacitor de 100 nF va conectado entre el nodo de medicion y GND:

```text
GPIO34 -> C1 100 nF -> GND
```

## Pines usados

### Segmentos

| Segmento | GPIO ESP32 |
|---|---:|
| A | GPIO33 |
| B | GPIO26 |
| C | GPIO23 |
| D | GPIO22 |
| E | GPIO21 |
| F | GPIO32 |
| G | GPIO25 |
| DP | GPIO27 |

### Habilitacion de digitos

| Digito | GPIO ESP32 |
|---|---:|
| D1 | GPIO19 |
| D2 | GPIO18 |
| D3 | GPIO17 |
| D4 | GPIO16 |

### Entrada analogica

| Funcion | GPIO ESP32 |
|---|---:|
| ADC termistor | GPIO34 |

## Funcionamiento del codigo

El codigo conserva la logica del TP2:

1. Lee el ADC del ESP32 por `GPIO34`.
2. Promedia 10 muestras para reducir ruido.
3. Calcula la resistencia del NTC.
4. Convierte la resistencia a temperatura usando el modelo Beta.
5. Muestra la temperatura en el display de 4 digitos.

La multiplexacion de los 4 digitos se realiza con un hardware timer. Esto evita depender del `loop()` principal para refrescar el display.

## Valores del termistor

```cpp
const float resistenciaFija = 10000.0;
const float resistenciaNominal = 10000.0;
const float temperaturaNominal = 25.0;
const float betaTermistor = 3435.0;
```

## Diagrama de conexion

![Conexion GPIO ESP32 a display de 4 digitos](docs/conexion_gpio_display_4_digitos.png)

## Compilacion

Este proyecto esta preparado para PlatformIO.

Placa configurada:

```ini
[env:esp32doit-devkit-v1]
platform = espressif32
board = esp32doit-devkit-v1
framework = arduino
monitor_speed = 115200
```

Para compilar:

```powershell
platformio run
```

O usando el ejecutable local de PlatformIO:

```powershell
& 'C:\Users\Ghost77\.platformio\penv\Scripts\platformio.exe' run
```

Para cargar en la ESP32:

```powershell
platformio run --target upload
```

## Estado actual

Implementado:

- Lectura de temperatura por ADC.
- Conversion a grados Celsius.
- Multiplexacion de 4 digitos.
- Punto decimal en el segundo digito.
- Decimal en el tercer digito.
- Simbolo de grados en el cuarto digito.
- Salida de diagnostico por monitor serie.

Pendiente para las siguientes etapas del TP3:

- Control PWM de motor o LED equivalente.
- Buzzer de alarma.
- Pulsador de parada de emergencia.
- Mensaje `-PE-` en el display.
- Cambio de brillo del display entre modo normal y modo alarma.

