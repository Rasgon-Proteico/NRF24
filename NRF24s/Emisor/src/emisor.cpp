#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <Adafruit_ADXL345_U.h>
/*
  VCC  -> 3.3V
  CE  -> Pin 9
  CSN -> Pin 10
  SCK -> Pin 13
  MOSI-> Pin 11
  MISO-> Pin 12
*/

// Crea un objeto para el acelerómetro
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();

RF24 radio(9, 10);  // Pines CE, CSN
const byte direccion[6] = "00001"; // Dirección del "pipe" de comunicación

// Define una estructura para empaquetar los datos del acelerómetro.
struct PaqueteDeDatos {
  float x;
  float y;
  float z;
};

void setup() {
  Serial.begin(9600);
  Serial.println("Iniciando emisor...");

  if (!accel.begin()) {
    Serial.println("ADXL not founded");
    while (1) delay(10); 
  }

  radio.begin();
  // Establece la potencia de transmisión al máximo para mayor alcance
  radio.setPALevel(RF24_PA_HIGH);
  // Abre un "pipe" de escritura a la dirección definida
  radio.openWritingPipe(direccion);
  // Pone el módulo en modo de transmisión
  radio.stopListening();

  Serial.println("Emisor listo para enviar datos.");
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  // Crea una instancia de nuestra estructura de datos
  PaqueteDeDatos datos;

  datos.x = event.acceleration.x;
  datos.y = event.acceleration.y;
  datos.z = event.acceleration.z;

  // Imprime los valores para ver que sean los recibidos
  Serial.print("Enviando -> ");
  Serial.print("X: "); Serial.print(datos.x);
  Serial.print(" | Y: "); Serial.print(datos.y);
  Serial.print(" | Z: "); Serial.println(datos.z);

  // Se envía la dirección de memoria de la estructura (&datos) y su tamaño (sizeof(datos)).
  if (radio.write(&datos, sizeof(datos))) {
    Serial.println("Paquete enviado con éxito.");
  } else {
    Serial.println("Fallo al enviar el paquete.");
  }

  delay(1000);
}
