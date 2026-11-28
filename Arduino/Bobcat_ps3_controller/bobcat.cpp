
/********************************************************************************************************* 
  Bobcat.cpp - Libreria para el primer mod del robot Sumaker. Se trata de una pequeña Bobcat manejada
  con un clon de un mando de ps3.
  
  Rev.1 (04/2024)
  
  movich4 

**********************************************************************************************************/

#include "bobcat.h"
#include <ESP32Servo.h>

//******************************************************************************************************************************************************
//***************************************************** CONSTRUCTOR ************************************************************************************
//******************************************************************************************************************************************************
Bobcat::Bobcat()      
  
{
  configurar_pines();
  iniciar_servos();
  iniciar_pwm_motores();
  servos_a_posicion_inicial();
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES DE INICIALIZACION ********************************************************************
//******************************************************************************************************************************************************

////////////////////////////////////////// configurar pines ////////////////////////////////////////
void Bobcat::configurar_pines(){
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_MOTOR_DERECHO_1, OUTPUT);
  pinMode(PIN_MOTOR_DERECHO_2, OUTPUT);
  pinMode(PIN_MOTOR_IZQUIERDO_1, OUTPUT);
  pinMode(PIN_MOTOR_IZQUIERDO_2, OUTPUT);
}

////////////////////////////////////////// iniciar_servos ///////////////////////////////////////////
void Bobcat::iniciar_servos() {

  posicion_servo_derecho =        1500;              // Asignamos unos angulos iniciales a las variables que contienen las posiciones
  posicion_servo_izquierdo =      1500;              //de cada servo
  posicion_servo_pala =           1720;

  ESP32PWM::allocateTimer(0);                   //Se usa para el pwm de los servos
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);

  servo_pala.setPeriodHertz(50);                // Standard 50hz servo
  servo_derecho.setPeriodHertz(50);
  servo_izquierdo.setPeriodHertz(50);

  servo_derecho.attach(PIN_SERVO_DERECHO);
  servo_izquierdo.attach(PIN_SERVO_IZQUIERDO);
  servo_pala.attach(PIN_SERVO_PALA);
}

///////////////////////////////////////// iniciar_pwm_motores ///////////////////////////////////////
void Bobcat::iniciar_pwm_motores(){
  ledcSetup(CANAL_PWM_MOTOR_DERECHO, FRECUENCIA, RESOLUCION);           //iniciar parametros del pwm de los motores 
  ledcAttachPin(PIN_PWM_MOTOR_DERECHO, CANAL_PWM_MOTOR_DERECHO);
  ledcSetup(CANAL_PWM_MOTOR_IZQUIERDO, FRECUENCIA, RESOLUCION);
  ledcAttachPin(PIN_PWM_MOTOR_IZQUIERDO, CANAL_PWM_MOTOR_IZQUIERDO);
}


//******************************************************************************************************************************************************
//***************************************************** FUNCIONES DE MANIOBRAS ************************************************************************
//******************************************************************************************************************************************************

////////////////////////////////////////// adelante ////////////////////////////////////////////////
void Bobcat::adelante(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  PWM_derecho = constrain(PWM_derecho, 0, 255);
  PWM_izquierdo = constrain(PWM_izquierdo, 0, 255);

  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, HIGH);

  ledcWrite(CANAL_PWM_MOTOR_DERECHO, PWM_derecho);          // Funcion que se usa en esp32 en vez de analogWrite
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, PWM_izquierdo);
}

////////////////////////////////////////// atras ///////////////////////////////////////////////////
void Bobcat::atras(uint8_t PWM_izquierdo, uint8_t PWM_derecho) {
  PWM_derecho = constrain(PWM_derecho, 0, 255);
  PWM_izquierdo = constrain(PWM_izquierdo, 0, 255);

  digitalWrite(PIN_MOTOR_DERECHO_1, HIGH);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);

  ledcWrite(CANAL_PWM_MOTOR_DERECHO, PWM_derecho);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, PWM_izquierdo);
}

////////////////////////////////////////// parar_motores ///////////////////////////////////////////
void Bobcat::parar_motores() {
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_PWM_MOTOR_IZQUIERDO, LOW);
  digitalWrite(PIN_PWM_MOTOR_DERECHO, LOW);
}

////////////////////////////////////////// pivotar_derecha /////////////////////////////////////////
void Bobcat::pivotar_derecha(uint8_t velocidad) {
  velocidad = constrain(velocidad, 0, 255);
  
  digitalWrite(PIN_MOTOR_DERECHO_1, HIGH);
  digitalWrite(PIN_MOTOR_DERECHO_2, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, LOW);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, HIGH);
  ledcWrite(CANAL_PWM_MOTOR_DERECHO, velocidad);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, velocidad);
}

////////////////////////////////////////// pivotar_izquierda ///////////////////////////////////////
void Bobcat::pivotar_izquierda(uint8_t velocidad) {
  velocidad = constrain(velocidad, 0, 255);
  digitalWrite(PIN_MOTOR_DERECHO_1, LOW);
  digitalWrite(PIN_MOTOR_DERECHO_2, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_1, HIGH);
  digitalWrite(PIN_MOTOR_IZQUIERDO_2, LOW);
  ledcWrite(CANAL_PWM_MOTOR_DERECHO, velocidad);          
  ledcWrite(CANAL_PWM_MOTOR_IZQUIERDO, velocidad);

}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES CON SERVOS ***************************************************************************
//******************************************************************************************************************************************************
void Bobcat::servos_a_posicion_inicial(){
  servo_pala.writeMicroseconds(posicion_servo_pala);
  servo_derecho.writeMicroseconds(posicion_servo_derecho);
  servo_izquierdo.writeMicroseconds(posicion_servo_izquierdo);
}

void Bobcat::subir_pala(){
  if( posicion_servo_derecho < MAXIMO_SERVO_DERECHO){
    posicion_servo_derecho += 8;
    servo_derecho.writeMicroseconds(posicion_servo_derecho);
  }
  if( posicion_servo_izquierdo > MINIMO_SERVO_IZQUIERDO){ 
    posicion_servo_izquierdo -= 8;
    servo_izquierdo.writeMicroseconds(posicion_servo_izquierdo);
  }
  Serial.print(posicion_servo_izquierdo); Serial.print('\t'); Serial.println(posicion_servo_derecho);
}

void Bobcat::bajar_pala(){
  Serial.print("bajar pala"); Serial.print('\t'); Serial.print(millis()); Serial.print('\t');
  if( posicion_servo_derecho > MINIMO_SERVO_DERECHO){
    posicion_servo_derecho -= 8;
    servo_derecho.writeMicroseconds(posicion_servo_derecho);
  }
  if( posicion_servo_izquierdo < MAXIMO_SERVO_IZQUIERDO){ 
    posicion_servo_izquierdo += 8;
    servo_izquierdo.writeMicroseconds(posicion_servo_izquierdo);
  }
  Serial.print(posicion_servo_izquierdo); Serial.print('\t'); Serial.println(posicion_servo_derecho);
}

void Bobcat::recoger_pala(){
  Serial.print("recoger pala"); Serial.print('\t'); Serial.print(millis()); Serial.print('\t');
  if( posicion_servo_pala > MINIMO_SERVO_PALA){
    posicion_servo_pala -= 5;
    servo_pala.writeMicroseconds(posicion_servo_pala);
    //Serial.println(posicion_servo_pala);
  }
}

void Bobcat::bascular_pala(){
  Serial.print("bascular pala"); Serial.print('\t'); Serial.print(millis()); Serial.print('\t');
  if( posicion_servo_pala < MAXIMO_SERVO_PALA){
    posicion_servo_pala += 5;
    servo_pala.writeMicroseconds(posicion_servo_pala);
    //Serial.println(posicion_servo_pala);
  }
}

//******************************************************************************************************************************************************
//***************************************************** FUNCIONES CON LEDS *****************************************************************************
//******************************************************************************************************************************************************

void Bobcat::encender_led(){
  digitalWrite(PIN_LED, HIGH);
}

void Bobcat::apagar_led(){
  digitalWrite(PIN_LED, LOW);
}

Bobcat bobcat = Bobcat();                //Se declara el objeto Bobcat