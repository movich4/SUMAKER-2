#include "sumaker_v2.h"

#define VELOCIDAD_PIVOTAR 150

void setup() {
  sumaker.parpadear_leds();
  sumaker.giro_random(VELOCIDAD_PIVOTAR);
}

void loop() {
  uint8_t rival_detectado = sumaker.detectar_rival();
  if (rival_detectado) {
    sumaker.adelante(250, 250);
    while (sumaker.limite_detectado() == noDetectado);
    uint8_t lado = sumaker.limite_detectado();
    sumaker.atras(250, 250);
    delay(300);
    if (lado = derecho) {
      sumaker.pivotar_izquierda(VELOCIDAD_PIVOTAR);
    } else if (lado = izquierdo) {
      sumaker.pivotar_derecha(VELOCIDAD_PIVOTAR);
    }
  }
}
