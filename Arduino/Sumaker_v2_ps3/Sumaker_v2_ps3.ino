/******************************************************************************************

 Programa para manejar el robot Sumaker con un mando no original de ps3 

******************************************************************************************/

#include <Ps3Controller.h>
#include "sumaker_v2.h"

#define DEBUG 0                               //Si esta a 1 muestra por el serial los valores obtenidos de los joystick, potencia y pwm de cada motor

#define MAX_POT_MOT_DER     255               //Desde aqui se puede ajustar la velocidad del motor mas rapido para que a tope el robot vaya recto.
#define MAX_POT_MOT_IZQ     250               //En mi caso el motor izquierdo es mas rapido que el derecho

#define GIRO                0.75              //Con este valor se consigue suavizar el giro para que sea mas controlable. 1 seria 100% de giro y 0 no giraria   

int player = 3;                               //Asignamos que led vamos a encender en el mando tras haber efectuado la coxion 


void setup() {
  if(DEBUG)Serial.begin(115200);
  Ps3.attach(notify);
  Ps3.attachOnConnect(onConnect);
  Ps3.begin("a0:5a:5a:a0:12:4a");            // MAC del mando azul
  //Ps3.begin("04:04:04:04:04:04");              //MAC del mando rojo
}

void loop() {

  if(!Ps3.isConnected()){
    return;
  }
  delay(2000);
}

void notify()
{
  int x_joystick = 0;
  int y_joystick = 0;
  int potencia_motor_derecho = 0;
  int potencia_motor_izquierdo = 0;
  int pwm_motor_derecho = 0;
  int pwm_motor_izquierdo = 0;

  /////////////// Leemos los datos de los joystick ///////////////       
  x_joystick = Ps3.data.analog.stick.rx;        // X del joystick derecho            
  y_joystick = Ps3.data.analog.stick.ly;        // Y del joystick izquierdo
  
  ////////////////////////////////////////////////// Manejo de motores //////////////////////////////////////////////////////////

  /////////////// si los dos joystick estan centrados ///////////////
  if(y_joystick == 0 && x_joystick == 0){               // paramos los motores
    sumaker.parar_motores();
  }

  /////////////////////// si estamos pivotando //////////////////////
  else if(y_joystick == 0){                             
    if(x_joystick < 0){                                 // si el joystick derecho esta hacia la derecha pivotamos hacia la derecha
      sumaker.pivotar_derecha(abs(x_joystick));          // enviamos el valor absoluto porque si no seria un n. negativo
    }
    else{                                               
      sumaker.pivotar_izquierda(x_joystick);       // si el joystick derecho esta hacia la izquierda pivotamos hacia la izquierda
    }
  }

  /////////// codigo que combina ambos ejes para correr y girar a la vez /////////////
  else{
    if(y_joystick < 0){                              //si vamos hacia adelante mapeamos la potencia en funcion de los valores optenidos en el eje Y
      potencia_motor_derecho = map(y_joystick, 0, -128, 0, MAX_POT_MOT_DER);
      potencia_motor_izquierdo = map(y_joystick, 0, -128, 0, MAX_POT_MOT_IZQ);
    }

    else if(y_joystick > 0){                         //si vamos atras, mas de lo mismo...
      potencia_motor_derecho = map(y_joystick, 0, 127, 0, MAX_POT_MOT_DER);
      potencia_motor_izquierdo = map(y_joystick, 0, 127, 0, MAX_POT_MOT_IZQ);
    }

    pwm_motor_derecho = potencia_motor_derecho;
    pwm_motor_izquierdo = potencia_motor_izquierdo;

    if(x_joystick < 0){                                                             // si giramos hacia la derecha le restamos potencia al motor derecho
      pwm_motor_derecho = pwm_motor_derecho - map(x_joystick, 0, -128, 0, potencia_motor_derecho * GIRO);
    }
    else if(x_joystick > 0){                                                        // si giramos hacia la izquierda le restamos potencia al motor izquierdo
      pwm_motor_izquierdo = pwm_motor_izquierdo - map(x_joystick, 0, 127, 0, potencia_motor_izquierdo * GIRO);
    }

    if(y_joystick < 0){                              //si vamos hacia adelante...
      sumaker.adelante(pwm_motor_izquierdo, pwm_motor_derecho);
    }

    else if(y_joystick > 0){                         //si vamos atras...
      sumaker.atras(pwm_motor_izquierdo, pwm_motor_derecho);  
    }
  }

  if(DEBUG){
    Serial.print("y=  "); Serial.print(y_joystick); Serial.print("    x=  "); Serial.print(x_joystick); Serial.print("\t\t");
    Serial.print(potencia_motor_izquierdo); Serial.print('\t'); Serial.print(potencia_motor_derecho); Serial.print('\t'); Serial.print(pwm_motor_izquierdo); Serial.print('\t');Serial.println(pwm_motor_derecho);
  }  
}


void onConnect(){      
    Serial.println("Conectado.");    
    Ps3.setPlayer(player);                       //Encendemos el led del mando
    sumaker.encender_led();                      // Cuando se conecta con el controlador se prende el led de la devkit v1
}

