#include <Arduino.h>
#include <math.h>

// TP3 etapa 1: se conserva el codigo del TP2 y se adapta el display a 4 digitos.

// Pines conectados a los segmentos del display
#define pinA 33
#define pinB 26
#define pinC 23
#define pinD 22
#define pinE 21
#define pinF 32
#define pinG 25
#define pinDP 27
#define led 2

// Pines que habilitan cada digito del modulo de 4 displays
#define display1 19
#define display2 18
#define display3 17
#define display4 16

// Entrada analogica del divisor con el termistor
#define pinTermistor 34
#define DEBUG_SERIAL 1

const int pinesSegmentos[] = {pinA, pinB, pinC, pinD, pinE, pinF, pinG};
const int pinesDisplays[] = {display1, display2, display3, display4};

unsigned long intervaloMuestreo = 5000;

const int adcMaximo = 4095;
const float resistenciaFija = 10000.0;
const float resistenciaNominal = 10000.0;
const float temperaturaNominal = 25.0;
const float betaTermistor = 3435.0;
const bool ntcEntreAdcYGnd = true;  // true: 3.3V-R1-ADC-NTC-GND

const byte blanco = 10;
const byte grado = 11;

const byte simbolos[12][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}, // 9
  {0, 0, 0, 0, 0, 0, 0}, // blanco
  {1, 1, 0, 0, 0, 1, 1}  // grados: A B F G
};

volatile byte digitosDisplay[4] = {blanco, blanco, 0, 0};
volatile bool puntosDisplay[4] = {false, false, false, false};
volatile byte displayActivo = 0;

hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

void apagarDisplays() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(pinesDisplays[i], LOW);
  }
}

void escribirSegmentos(byte n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(pinesSegmentos[i], simbolos[n][i]);
  }
}

void mostrarTemperatura(float temperatura) {
  if (temperatura < 0) temperatura = 0;
  if (temperatura > 99.9) temperatura = 99.9;

  int temperaturaDecimas = round(temperatura * 10.0);
  int parteEntera = temperaturaDecimas / 10;
  int decimal = temperaturaDecimas % 10;

  byte nuevos[4] = {
    parteEntera >= 10 ? (byte)(parteEntera / 10) : blanco,
    (byte)(parteEntera % 10),
    (byte)decimal,
    grado
  };

  bool nuevosPuntos[4] = {false, true, false, false};

  portENTER_CRITICAL(&timerMux);
  for (int i = 0; i < 4; i++) {
    digitosDisplay[i] = nuevos[i];
    puntosDisplay[i] = nuevosPuntos[i];
  }
  portEXIT_CRITICAL(&timerMux);
}

// Interrupcion del timer: multiplexa los 4 digitos
void IRAM_ATTR onTimer() {
  byte indice;
  byte numero;
  bool punto;

  portENTER_CRITICAL_ISR(&timerMux);
  indice = displayActivo;
  numero = digitosDisplay[indice];
  punto = puntosDisplay[indice];
  displayActivo = (displayActivo + 1) % 4;
  portEXIT_CRITICAL_ISR(&timerMux);

  apagarDisplays();
  escribirSegmentos(numero);
  digitalWrite(pinDP, punto ? HIGH : LOW);
  digitalWrite(pinesDisplays[indice], HIGH);
}

int leerADC() {
  long suma = 0;

  for (int i = 0; i < 10; i++) {
    suma += analogRead(pinTermistor);
    delayMicroseconds(200);
  }

  return suma / 10;
}

float calcularResistenciaNTC(int lecturaADC) {
  if (lecturaADC <= 0 || lecturaADC >= adcMaximo) {
    return NAN;
  }

  if (ntcEntreAdcYGnd) {
    return resistenciaFija * ((float)lecturaADC / (adcMaximo - lecturaADC));
  }

  return resistenciaFija * ((float)(adcMaximo - lecturaADC) / lecturaADC);
}

float convertirADCaCelsius(int lecturaADC) {
  float resistenciaNTC = calcularResistenciaNTC(lecturaADC);

  if (isnan(resistenciaNTC)) {
    return NAN;
  }

  float temperaturaK = 1.0 / ((1.0 / (temperaturaNominal + 273.15)) + (log(resistenciaNTC / resistenciaNominal) / betaTermistor));

  return temperaturaK - 273.15;
}

void actualizarTemperatura() {
  int lecturaADC = leerADC();
  float resistenciaNTC = calcularResistenciaNTC(lecturaADC);
  float temperatura = convertirADCaCelsius(lecturaADC);
  float voltajeADC = lecturaADC * 3.3 / adcMaximo;

  if (!isnan(temperatura)) {
    mostrarTemperatura(temperatura);
  }

#if DEBUG_SERIAL
  Serial.print("t(ms): ");
  Serial.print(millis());
  Serial.print(" | ADC: ");
  Serial.print(lecturaADC);
  Serial.print(" | Vadc: ");
  Serial.print(voltajeADC, 2);
  Serial.print(" V | Rntc: ");
  Serial.print(resistenciaNTC);
  Serial.print(" ohm | Temp: ");
  Serial.print(temperatura);
  Serial.println(" C");
  Serial.flush();
#endif
}

void setup() {
#if DEBUG_SERIAL
  Serial.begin(115200);
  delay(1000);
  Serial.println("TP3 - Display 4 digitos + NTC");
#endif

  for (int i = 0; i < 7; i++) {
    pinMode(pinesSegmentos[i], OUTPUT);
  }
  pinMode(pinDP, OUTPUT);
  digitalWrite(pinDP, LOW);

  for (int i = 0; i < 4; i++) {
    pinMode(pinesDisplays[i], OUTPUT);
    digitalWrite(pinesDisplays[i], LOW);
  }

  pinMode(led, OUTPUT);
  pinMode(pinTermistor, INPUT);

  analogReadResolution(12);
  analogSetPinAttenuation(pinTermistor, ADC_11db);

  mostrarTemperatura(0.0);

  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 5000, true);
  timerAlarmEnable(timer);
}

void loop() {
  static unsigned long ultimaMuestra = 0;
  unsigned long ahora = millis();

  if (ultimaMuestra == 0 || ahora - ultimaMuestra >= intervaloMuestreo) {
    ultimaMuestra = ahora;
    actualizarTemperatura();
  }
}
