
/********************************************************************************************************* 
  sumaker_v2.cpp - Libreria para el robot Sumaker versión 2
  
  Rev.1 (04/2024)
  
  David Morreres 

**********************************************************************************************************/

#include "Arduino.h"
#include "sumaker_v2.h"


Sumaker::Sumaker()                                                       // CONSTRUCTOR
  
{
  // configurar los pines como entradas o salidas
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_LEDS_TRASEROS, OUTPUT);

  ledcSetup(CANAL_PWM_MOTOR_DERECHO, FRECUENCIA, RESOLUCION);           //iniciar parametros del pwm de los motores 
  ledcAttachPin(PIN_PWM_MOTOR_DERECHO, CANAL_PWM_MOTOR_DERECHO);
  ledcSetup(CANAL_PWM_MOTOR_IZQUIERDO, FRECUENCIA, RESOLUCION);
  ledcAttachPin(PIN_PWM_MOTOR_IZQUIERDO, CANAL_PWM_MOTOR_IZQUIERDO);
  
  pinMode(PIN_MOTOR_DERECHO_1, OUTPUT);
  pinMode(PIN_MOTOR_DERECHO_2, OUTPUT);
  pinMode(PIN_MOTOR_IZQUIERDO_1, OUTPUT);
  pinMode(PIN_MOTOR_IZQUIERDO_2, OUTPUT);

  pinMode(PIN_SENSOR_DERECHO, INPUT);
  pinMode(PIN_SENSOR_IZQUIERDO, INPUT);

  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_TRIGGER, OUTPUT);
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES DE MOVIMIENTO ************************************************************************
//******************************************************************************************************************************************************
void Sumaker::adelante(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  PWM_derecho = constrain(PWM_derecho, 0, 255);
  PWM_izquierdo = constrain(PWM_izquierdo, 0, 255);

  digitalWrite(PIN_MOTOR_DERECHO_1, HIGH);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);

  ledcWrite(CANAL_PWM_MOTOR_DERECHO, PWM_derecho);          // Funcion que se usa en esp32 en vez de analogWrite
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, PWM_izquierdo);
}

void Sumaker::atras(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  PWM_derecho = constrain(PWM_derecho, 0, 255);
  PWM_izquierdo = constrain(PWM_izquierdo, 0, 255);

  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, HIGH);

  ledcWrite(CANAL_PWM_MOTOR_DERECHO, PWM_derecho);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, PWM_izquierdo);
}

void Sumaker::parar_motores() {
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_PWM_MOTOR_IZQUIERDO, LOW);
  digitalWrite(PIN_PWM_MOTOR_DERECHO, LOW);
}

void Sumaker::pivotar_derecha(uint8_t velocidad) {
  velocidad = constrain(velocidad, 0, 255);
  
  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);
  ledcWrite(CANAL_PWM_MOTOR_DERECHO, velocidad);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, velocidad);
}

void Sumaker::pivotar_izquierda(uint8_t velocidad) {
  velocidad = constrain(velocidad, 0, 255);
  digitalWrite(PIN_MOTOR_DERECHO_1, HIGH);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, HIGH);
  ledcWrite(CANAL_PWM_MOTOR_DERECHO, velocidad);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, velocidad);


}

void Sumaker::giro_random(uint8_t velocidad){
  velocidad = constrain(velocidad, 0, 255);
  if(random(2)){                                //se genera un numero random que puede ser 0 o 1, si es 0 giramos a izquierdas y si es 1 a derechas
    pivotar_derecha(velocidad);
  }
  else{
    pivotar_izquierda(velocidad);
  }
}

//******************************************************************************************************************************************************
//***************************************************** FUNCION DE DETECCION ***************************************************************************
//******************************************************************************************************************************************************

// Funcion que devuelve true si ha detectado un objeto a menos de 40cm, en caso contrario devuelve false. Esto se hace así para minimizar el tiempo de
// muestreo y para que no detecte objetos cercanos fuera de la pista
bool Sumaker::detectar_rival() {
  long duracion;
  long distanciaCm;
  digitalWrite(PIN_TRIGGER, LOW);            //para generar un pulso limpio ponemos a LOW 4us
  delayMicroseconds(4);
  digitalWrite(PIN_TRIGGER, HIGH);           //generamos Trigger (disparo) de 10us
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);

  duracion = pulseIn(PIN_ECHO, HIGH, 6000);  //medimos el tiempo entre pulsos en microsegundos limitado a 6ms. Si llegamos a los 6ms sin detectar nada devuelve 0.
  distanciaCm = (duracion * 10 / 292 / 2);   //convertimos a distancia, en cm
  if(distanciaCm == 0){
    distanciaCm = 50;
  }
  if (distanciaCm < 40) {
    encender_led();
    return true;
  } else {
    apagar_led();
    return false;
  }
}

uint8_t Sumaker::limite_detectado(){
  if(digitalRead(PIN_SENSOR_DERECHO)){
    return DERECHO;
  }
  else if(digitalRead(PIN_SENSOR_IZQUIERDO)){
    return IZQUIERDO;
  }
  else{
    return NO_DETECTADO;
  }
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES CON LEDS *****************************************************************************
//******************************************************************************************************************************************************

void Sumaker::encender_led(){
  digitalWrite(PIN_LED, HIGH);
}

void Sumaker::apagar_led(){
  digitalWrite(PIN_LED, LOW);
}

void Sumaker::encender_leds_traseros(){
  digitalWrite(PIN_LEDS_TRASEROS, HIGH);
}

void Sumaker::apagar_leds_traseros(){
  digitalWrite(PIN_LEDS_TRASEROS, LOW);
}

void Sumaker::parpadear_leds() {
  for (uint8_t i = 0; i < 5; i++) {
    delay(700);
    for (uint8_t a = 0; a < 3; a++) {
      encender_leds_traseros();
      delay(50);
      apagar_leds_traseros();
      delay(50);
    }
  }
}

Sumaker sumaker = Sumaker();                //Se declara el objeto sumaker