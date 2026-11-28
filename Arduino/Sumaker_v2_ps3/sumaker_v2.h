/********************************************************************************************************* 
  sumaker_v2.h - Libreria para el robot Sumaker versión 2
  
  Rev.1 (04/2024)
  
  David Morreres 

**********************************************************************************************************/

#ifndef Sumaker_v2_h
#define Sumaker_v2_h

#include <Arduino.h>

// pines led
const uint8_t PIN_LED =                             2;
const uint8_t PIN_LEDS_TRASEROS =                   4;

// pines del TB6612
const uint8_t PIN_PWM_MOTOR_DERECHO =              13;  
const uint8_t PIN_MOTOR_DERECHO_1 =                26;
const uint8_t PIN_MOTOR_DERECHO_2 =                27;
const uint8_t PIN_PWM_MOTOR_IZQUIERDO =            32;
const uint8_t PIN_MOTOR_IZQUIERDO_1 =              25;
const uint8_t PIN_MOTOR_IZQUIERDO_2 =              33;

//pines de los sensores de suelo
const uint8_t PIN_SENSOR_DERECHO =                 39;  
const uint8_t PIN_SENSOR_IZQUIERDO =               36;

//pines del modulo de ultrasonidos HC-SR04
const uint8_t PIN_ECHO =                           34;  
const uint8_t PIN_TRIGGER =                        14; 

//configuracion PWM
const int CANAL_PWM_MOTOR_DERECHO =                4;         
const int CANAL_PWM_MOTOR_IZQUIERDO =              3;
const int FRECUENCIA =                          1000;                     
const int RESOLUCION =                             8;

enum limites_pista{
  NO_DETECTADO,
  DERECHO,
  IZQUIERDO  
};


class Sumaker
{
  public:
    Sumaker();				                      // Constructor
     
  //funciones con leds
    void encender_led();                    //led del DEVKITV1
    void apagar_led();
    void encender_leds_traseros();
    void apagar_leds_traseros(); 
    void parpadear_leds(); 

  //funciones de movimiento
    void adelante(uint8_t, uint8_t);  
    void atras(uint8_t, uint8_t);
    void parar_motores();
    void pivotar_derecha(uint8_t);
    void pivotar_izquierda(uint8_t);
    void giro_random(uint8_t);

  //funciones de deteccion
    bool detectar_rival();                   //ultrasonidos
    uint8_t limite_detectado();              //sensores reflectivos 

};

extern Sumaker sumaker;

#endif
