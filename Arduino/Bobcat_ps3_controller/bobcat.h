/********************************************************************************************************* 
  Bobcat.h - Libreria para el primer mod del robot Sumaker. Se trata de una pequeña Bobcat manejada
  con un clon de un controlador de ps3
  
  Rev.1 (04/2024)
  
  movich4

**********************************************************************************************************/

#ifndef Bobcat_h
#define Bobcat_h

#include <Arduino.h>
#include <ESP32Servo.h>

// pines led
const uint8_t PIN_LED =                             2;

// pines del TB6612
const uint8_t PIN_PWM_MOTOR_DERECHO =              32;  
const uint8_t PIN_MOTOR_DERECHO_1 =                25;
const uint8_t PIN_MOTOR_DERECHO_2 =                33;
const uint8_t PIN_PWM_MOTOR_IZQUIERDO =            13;
const uint8_t PIN_MOTOR_IZQUIERDO_1 =              26;
const uint8_t PIN_MOTOR_IZQUIERDO_2 =              27;

//configuracion PWM para los motores
const int CANAL_PWM_MOTOR_DERECHO =                14;         
const int CANAL_PWM_MOTOR_IZQUIERDO =              15;
const int FRECUENCIA =                           1000;                     
const int RESOLUCION =                              8;

// pines de los servos
const uint8_t PIN_SERVO_IZQUIERDO =                18;            
const uint8_t PIN_SERVO_DERECHO =                  19;
const uint8_t PIN_SERVO_PALA =                     21;

//limites de los servos
const int MINIMO_SERVO_IZQUIERDO =                950;          
const int MAXIMO_SERVO_IZQUIERDO =               2108;
const int MINIMO_SERVO_DERECHO =                  800;
const int MAXIMO_SERVO_DERECHO =                 2000;
const int MINIMO_SERVO_PALA =                     830;
const int MAXIMO_SERVO_PALA =                    2200;

class Bobcat
{
  public:
    Bobcat();				                      // Constructor

  //funciones con leds
    void encender_led();
    void apagar_led();
     
  //funciones de maniobra
    void adelante(uint8_t, uint8_t);  
    void atras(uint8_t, uint8_t);
    void parar_motores();
    void pivotar_derecha(uint8_t);
    void pivotar_izquierda(uint8_t);

  //funciones de la pala
    void subir_pala();
    void bajar_pala();
    void recoger_pala();
    void bascular_pala();

  private:
    //declaracion de Servos
    Servo servo_pala;
    Servo servo_derecho;
    Servo servo_izquierdo;

    //variables privadas
    int posicion_servo_derecho;
    int posicion_servo_izquierdo;
    int posicion_servo_pala;

    //funciones privadas
    void configurar_pines();
    void iniciar_servos();
    void iniciar_pwm_motores();
    void servos_a_posicion_inicial();

    
};

extern Bobcat bobcat;

#endif
