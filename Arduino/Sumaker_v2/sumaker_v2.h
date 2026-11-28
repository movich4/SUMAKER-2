/********************************************************************************************************* 
  sumaker_v2.h - Libreria para el robot Sumaker versión 2
  
  Rev.1 (04/2024)
  
  David Morreres Viladegut

**********************************************************************************************************/

#ifndef Sumaker_v2_h
#define Sumaker_v2_h

#include <Arduino.h>

#define pin_led                             2  //Led del modulo DEVKITV1
#define pin_leds_traseros                   4

#define pin_pwm_motor_derecho               13  //pines del TB6612
#define pin_motor_derecho_1                 26
#define pin_motor_derecho_2                 27
#define pin_pwm_motor_izquierdo             32
#define pin_motor_izquierdo_1               25
#define pin_motor_izquierdo_2               33

#define pin_sensor_derecho                  39  //pines de los sensores de suelo
#define pin_sensor_izquierdo                36

#define pin_echo                            34  //pines del modulo de ultrasonidos HC-SR04
#define pin_trigger                         14 

const int canal_pwm_motor_derecho =   14;         //asignacion de los canales pwm para cada motor
const int canal_pwm_motor_izquierdo = 15;
const int frecuencia = 1000;                      //configuracion de la frecuencia y resolucion del pwm de los motores
const int resolucion = 8;

#define MIN_MOT_DER 50
#define MIN_MOT_IZQ 50
#define MAX_MOT_DER 255
#define MAX_MOT_IZQ 255

enum limites_pista{
  noDetectado,
  derecho,
  izquierdo  
};


class Sumaker
{
  public:
    Sumaker();				                    // Constructor
     
  //funciones con leds
    void encender_led();                    //led del DEVKITV1
    void apagar_led();
    void encender_leds_traseros();
    void apagar_leds_traseros(); 
    void parpadear_leds(); 

  //funciones de movimiento
    void adelante(uint8_t, uint8_t);  
    void atras(uint8_t, uint8_t);
    void parar();
    void pivotar_derecha(uint8_t);
    void pivotar_izquierda(uint8_t);
    void giro_random(uint8_t);

  //funciones de deteccion
    bool detectar_rival();                      //ultrasonidos
    uint8_t limite_detectado();            //sensores de reflexion

  private:
 
    
  //declaracion de variables privadas
    

  //declaracion de metodos privados
    

};

extern Sumaker sumaker;

#endif
