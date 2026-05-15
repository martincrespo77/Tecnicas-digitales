# Plan TP3 - Etapa 1: Display de 4 digitos

## Punto de partida

El TP2 usa la medicion de temperatura con NTC y muestra el resultado en dos displays de 7 segmentos multiplexados con dos transistores.

En el TP3 se cambia ese conjunto por un modulo de 4 digitos de 7 segmentos, como el esquema de referencia. Los segmentos siguen compartidos, pero ahora hay cuatro lineas de habilitacion, una por cada digito.

El TP3 completo tambien pide control por temperatura con PWM, motor, buzzer y pulsador. Eso queda para una etapa posterior. En esta primera etapa solo se adapta la visualizacion.

## Cambio de hardware

Se mantienen del TP2:

- ESP32.
- Lineas de segmentos A-G.
- Resistencias limitadoras de segmentos.
- Sensor NTC conectado al ADC.
- Timer por hardware para multiplexacion.
- Codigo de lectura de temperatura.
- Conversion ADC a grados Celsius.

Se agregan:

- Dos transistores mas para habilitar los digitos 3 y 4.
- Dos resistencias de base mas para esos transistores.
- Modulo de 4 digitos de 7 segmentos.

## Pines iniciales propuestos

Segmentos:

- A: GPIO33
- B: GPIO26
- C: GPIO23
- D: GPIO22
- E: GPIO21
- F: GPIO32
- G: GPIO25
- DP: GPIO27

Habilitacion de digitos:

- Digito 1: GPIO19
- Digito 2: GPIO18
- Digito 3: GPIO17
- Digito 4: GPIO16

Sensor:

- ADC termistor: GPIO34

## Criterio de software

- El timer multiplexa los 4 digitos.
- El `loop()` lee la temperatura cada 5 segundos.
- La temperatura se muestra con un decimal y simbolo de grados.
- El punto decimal se enciende en el digito 2 para separar entero y decimal.
- El digito 4 muestra el simbolo de grados usando los segmentos A, B, F y G.
- No se implementa todavia motor, buzzer, pulsador ni PWM de control.

Ejemplo:

```text
25.3 grados -> display: 25.3°
 9.8 grados -> display: _9.8°
```

## Pendiente para siguientes etapas

- Agregar salida PWM para motor o LED equivalente.
- Agregar buzzer.
- Agregar pulsador de parada de emergencia.
- Agregar mensajes especiales en display, por ejemplo `-PE-`.
- Ajustar brillo de display por PWM segun estado normal o alarma.
