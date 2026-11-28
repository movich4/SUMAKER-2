/******************************************************************************************

 Programa para manejar el robot bobcat con un mando no original de ps3 

******************************************************************************************/

#include <Ps3Controller.h>
#include "bobcat.h"

#define DEBUG 0  //Si esta a 1 muestra por el serial los valores obtenidos del joystick izquierdo, potencia y pwm de cada motor

#define MAX_POT_MOT_DER 150  //Desde aqui se puede ajustar la velocidad del motor mas rapido para que a tope el robot vaya recto.
#define MAX_POT_MOT_IZQ 150  //En mi caso el motor izquierdo es mas rapido que el derecho

#define GIRO 0.50  //Con este valor se consigue suavizar el giro para que sea mas controlable. 1 seria 100% de giro y 0 no giraria

int player = 3;  //Asignamos que led vamos a encender en el mando tras haber efectuado la coxion
unsigned long anterior_millis;

void setup() {
  Serial.begin(115200);
  //Ps3.begin("a0:5a:5a:a0:12:4a");            // MAC del mando azul
  Ps3.begin("04:04:04:04:04:04");              //MAC del mando rojo
  Ps3.attach(notify);              //Se asigna una funcion para los eventos
  Ps3.attachOnConnect(onConnect);  //Funcion que se ejecuta cuando se establece la conexion
  anterior_millis = millis();
}

void loop() {
  if (!Ps3.isConnected()) {
    return;
  }

  delay(2000);
}

void notify() {
  if (millis() > (anterior_millis + 5)) {
    anterior_millis = millis();

    int x_joystick_izq = 0;
    int y_joystick_izq = 0;
    int x_joystick_der = 0;
    int y_joystick_der = 0;
    int potencia_motor_derecho = 0;
    int potencia_motor_izquierdo = 0;
    int pwm_motor_derecho = 0;
    int pwm_motor_izquierdo = 0;

    /////////////// capturamos los datos de los joystick ///////////////
    x_joystick_izq = Ps3.data.analog.stick.lx;  // X del joystick izquierdo
    y_joystick_izq = Ps3.data.analog.stick.ly;  // Y del joystick izquierdo
    x_joystick_der = Ps3.data.analog.stick.rx;  // X del joystick derecho
    y_joystick_der = Ps3.data.analog.stick.ry;  // Y del joystick derecho

    ////////////////////////////////////////////////// Manejo de motores //////////////////////////////////////////////////////////

    /////////////// si los dos joystick estan centrados ///////////////
    if (y_joystick_izq == 0 && x_joystick_izq == 0) {  // paramos los motores
      bobcat.parar_motores();
    }

    /////////////////////// si estamos pivotando //////////////////////
    else if (y_joystick_izq == 0) {
      if (x_joystick_izq < 0) {                       // si el joystick derecho esta hacia la derecha pivotamos hacia la derecha
        bobcat.pivotar_derecha(abs(x_joystick_izq)/2);  // enviamos el valor absoluto porque si no seria un n. negativo
      } else {
        bobcat.pivotar_izquierda(x_joystick_izq/2);  // si el joystick derecho esta hacia la izquierda pivotamos hacia la izquierda
      }
    }

    /////////// codigo que combina ambos ejes para correr y girar a la vez /////////////
    else {
      if (y_joystick_izq < 0) {  //si vamos hacia adelante mapeamos la potencia en funcion de los valores optenidos en el eje Y
        potencia_motor_derecho = map(y_joystick_izq, 0, -128, 0, MAX_POT_MOT_DER);
        potencia_motor_izquierdo = map(y_joystick_izq, 0, -128, 0, MAX_POT_MOT_IZQ);
      }

      else if (y_joystick_izq > 0) {  //si vamos atras, mas de lo mismo...
        potencia_motor_derecho = map(y_joystick_izq, 0, 127, 0, MAX_POT_MOT_DER);
        potencia_motor_izquierdo = map(y_joystick_izq, 0, 127, 0, MAX_POT_MOT_IZQ);
      }

      pwm_motor_derecho = potencia_motor_derecho;
      pwm_motor_izquierdo = potencia_motor_izquierdo;

      if (x_joystick_izq < 0) {  // si giramos hacia la derecha le restamos potencia al motor derecho
        pwm_motor_derecho = pwm_motor_derecho - map(x_joystick_izq, 0, -128, 0, potencia_motor_derecho * GIRO);
      } else if (x_joystick_izq > 0) {  // si giramos hacia la izquierda le restamos potencia al motor izquierdo
        pwm_motor_izquierdo = pwm_motor_izquierdo - map(x_joystick_izq, 0, 127, 0, potencia_motor_izquierdo * GIRO);
      }

      if (y_joystick_izq < 0) {  //si vamos hacia adelante...
        bobcat.adelante(pwm_motor_izquierdo, pwm_motor_derecho);
      }

      else if (y_joystick_izq > 0) {  //si vamos atras...
        bobcat.atras(pwm_motor_izquierdo, pwm_motor_derecho);
      }
    }

    ///////////////////////////////////////////////////////////////manejo de servos /////////////////////////////////////////////////////////////////////////
    if (y_joystick_der < -10) {
      bobcat.bajar_pala();
    }

    if (y_joystick_der > 10) {
      bobcat.subir_pala();
    }

    if (x_joystick_der < -10) {
      bobcat.recoger_pala();
    }

    if (x_joystick_der > 10) {
      bobcat.bascular_pala();
    }

    if (DEBUG) {
      Serial.print("y=  ");
      Serial.print(y_joystick_izq);
      Serial.print("    x=  ");
      Serial.print(x_joystick_izq);
      Serial.print("\t\t");
      Serial.print(potencia_motor_izquierdo);
      Serial.print('\t');
      Serial.print(potencia_motor_derecho);
      Serial.print('\t');
      Serial.print(pwm_motor_izquierdo);
      Serial.print('\t');
      Serial.println(pwm_motor_derecho);
    }
    //Serial.print("y=  "); Serial.print(y_joystick_der); Serial.print("    x=  "); Serial.println(x_joystick_der);
  }
}

void onConnect() {
  if (DEBUG) Serial.println("conectado");
  Ps3.setPlayer(player);  // Encendemos el led del mando
  bobcat.encender_led();  // Cuando se conecta con el controlador se prende el led de la devkit v1
}
