#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>

/*
  VCC  -> 3.3V
  CE  -> Pin 9
  CSN -> Pin 10
  SCK -> Pin 13
  MOSI-> Pin 11
  MISO-> Pin 12
*/



RF24 radio(9, 10);  // Pines CE, CSN
const byte direccion[6] = "00001"; 

// Misma estructura que en el emisor
struct PaqueteDeDatos {
  float x;
  float y;
  float z;
};

void setup() {
  Serial.begin(9600);
  Serial.println("Iniciando receptor...");

  radio.begin();
  radio.setPALevel(RF24_PA_HIGH);
  radio.openReadingPipe(0, direccion);
  //Pone el módulo en recepción
  radio.startListening();

  Serial.println("Receptor listo, esperando paquetes...");
}

void loop() {
  if (radio.available()) {
    // para que sirva como "contenedor" para los datos entrantes.
    PaqueteDeDatos datos;

    radio.read(&datos, sizeof(datos));

    Serial.print("Paquete recibido -> ");
    Serial.print("X: "); Serial.print(datos.x);
    Serial.print(" | Y: "); Serial.print(datos.y);
    Serial.print(" | Z: "); Serial.println(datos.z);
  }
}
