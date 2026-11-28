#include "Arduino.h"
#include "sumaker_v2.h"
/********************************************************************************************************* 
  sumaker_v2.cpp - Libreria para el robot Sumaker versión 2
  
  Rev.1 (04/2024)
  
  David Morreres Viladegut

**********************************************************************************************************/

Sumaker::Sumaker()                                                       // CONSTRUCTOR
  
{
  // configurar los pines como entradas o salidas
  pinMode(pin_led, OUTPUT);
  pinMode(pin_leds_traseros, OUTPUT);

  ledcSetup(canal_pwm_motor_derecho, frecuencia, resolucion);           //iniciar parametros del pwm de los motores 
  ledcAttachPin(pin_pwm_motor_derecho, canal_pwm_motor_derecho);
  ledcSetup(canal_pwm_motor_izquierdo, frecuencia, resolucion);
  ledcAttachPin(pin_pwm_motor_izquierdo, canal_pwm_motor_izquierdo);
  
  pinMode(pin_motor_derecho_1, OUTPUT);
  pinMode(pin_motor_derecho_2, OUTPUT);
  pinMode(pin_motor_izquierdo_1, OUTPUT);
  pinMode(pin_motor_izquierdo_2, OUTPUT);

  pinMode(pin_sensor_derecho, INPUT);
  pinMode(pin_sensor_izquierdo, INPUT);

  pinMode(pin_echo, INPUT);
  pinMode(pin_trigger, OUTPUT);
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES DE MOVIMIENTO ************************************************************************
//******************************************************************************************************************************************************
void Sumaker::adelante(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  digitalWrite(pin_motor_derecho_1, HIGH);
  digitalWrite(pin_motor_derecho_2, LOW);
  digitalWrite(pin_motor_izquierdo_1, HIGH);
  digitalWrite(pin_motor_izquierdo_2, LOW);
  ledcWrite(canal_pwm_motor_derecho, PWM_derecho);          // Funcion que se usa en esp32 en vez de analogWrite
  ledcWrite(canal_pwm_motor_izquierdo, PWM_izquierdo);
}

void Sumaker::atras(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  digitalWrite(pin_motor_derecho_1, LOW);
  digitalWrite(pin_motor_derecho_2, HIGH);
  digitalWrite(pin_motor_izquierdo_1, LOW);
  digitalWrite(pin_motor_izquierdo_2, HIGH);
  ledcWrite(canal_pwm_motor_derecho, PWM_derecho);          
  ledcWrite(canal_pwm_motor_izquierdo, PWM_izquierdo);
}

void Sumaker::parar() {
  digitalWrite(pin_motor_izquierdo_1, LOW);
  digitalWrite(pin_motor_izquierdo_2, LOW);
  digitalWrite(pin_motor_derecho_1, LOW);
  digitalWrite(pin_motor_derecho_2, LOW);
  digitalWrite(pin_pwm_motor_izquierdo, LOW);
  digitalWrite(pin_pwm_motor_derecho, LOW);
}

void Sumaker::pivotar_derecha(uint8_t velocidad) {
  digitalWrite(pin_motor_derecho_1, LOW);
  digitalWrite(pin_motor_derecho_2, HIGH);
  digitalWrite(pin_motor_izquierdo_1, HIGH);
  digitalWrite(pin_motor_izquierdo_2, LOW);
  ledcWrite(canal_pwm_motor_derecho, velocidad);          
  ledcWrite(canal_pwm_motor_izquierdo, velocidad);
}

void Sumaker::pivotar_izquierda(uint8_t velocidad) {
  digitalWrite(pin_motor_derecho_1, HIGH);
  digitalWrite(pin_motor_derecho_2, LOW);
  digitalWrite(pin_motor_izquierdo_1, LOW);
  digitalWrite(pin_motor_izquierdo_2, HIGH);
  ledcWrite(canal_pwm_motor_derecho, velocidad);          
  ledcWrite(canal_pwm_motor_izquierdo, velocidad);


}

void Sumaker::giro_random(uint8_t velocidad){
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
  digitalWrite(pin_trigger, LOW);            //para generar un pulso limpio ponemos a LOW 4us
  delayMicroseconds(4);
  digitalWrite(pin_trigger, HIGH);           //generamos Trigger (disparo) de 10us
  delayMicroseconds(10);
  digitalWrite(pin_trigger, LOW);

  duracion = pulseIn(pin_echo, HIGH, 6000);  //medimos el tiempo entre pulsos en microsegundos limitado a 6ms. Si llegamos a los 6ms sin detectar nada devuelve 0.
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
  if(digitalRead(pin_sensor_derecho)){
    return derecho;
  }
  else if(digitalRead(pin_sensor_izquierdo)){
    return izquierdo;
  }
  else{
    return noDetectado;
  }
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES CON LEDS *****************************************************************************
//******************************************************************************************************************************************************

void Sumaker::encender_led(){
  digitalWrite(pin_led, HIGH);
}

void Sumaker::apagar_led(){
  digitalWrite(pin_led, LOW);
}

void Sumaker::encender_leds_traseros(){
  digitalWrite(pin_leds_traseros, HIGH);
}

void Sumaker::apagar_leds_traseros(){
  digitalWrite(pin_leds_traseros, LOW);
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