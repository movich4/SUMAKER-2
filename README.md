# SUMAKER 2

Robot de sumo basado en ESP32, pensado para que resulte fácil de fabricar y para reutilizar su electrónica en otros proyectos. Las propias placas de circuito impreso forman el chasis: la inferior se encarga de la alimentación y la potencia, y la superior, del control.

![Vista general del Sumaker 2](Imagenes/General.png)

Después del éxito que tuvo el Sumaker V1 en la primera edición de la **Fira Maker de Lleida**, me decidí a crear una segunda versión. Aquí comparto la documentación, el código, los esquemas, los archivos Gerber y las piezas imprimibles para quienes quieran construirlo.

**Autor: Movich4.** Este README adapta el documento [Presentacion.odt](Presentacion.odt), con correcciones de ortografía y redacción. El documento y los archivos originales también se incluyen en el repositorio.

## Archivos del proyecto

| Carpeta o archivo | Contenido |
| --- | --- |
| [Arduino/Sumaker_v2](Arduino/Sumaker_v2) | Programa para el funcionamiento autónomo y sus archivos auxiliares. |
| [Arduino/Sumaker_v2_ps3](Arduino/Sumaker_v2_ps3) | Programa de control mediante un mando PS3 y sus archivos auxiliares. |
| [esquemas](esquemas) | Esquemas eléctricos de las placas de control y potencia en PDF. |
| [gerber](gerber) | Archivos Gerber comprimidos para fabricar las dos PCB. |
| [STL](STL) | Pala, separador y soportes de los motores para impresión 3D. |
| [Imagenes](Imagenes) | Imágenes del robot, las placas y las conexiones. |
| [Presentacion.odt](Presentacion.odt) | Documento original del proyecto. |

Para descargar todo el proyecto, utiliza **Code → Download ZIP** en GitHub o clona este repositorio:

```sh
git clone https://github.com/movich4/SUMAKER-2.git
```

## De la V1 a la V2

La primera versión utilizaba placas Arduino Nano y módulos NRF24.

![Comparación entre las versiones del Sumaker](Imagenes/documentacion/comparacion-v2-v1.png)

La segunda versión debía cumplir estos requisitos:

- **Ser fácil de soldar:** utilizar módulos y componentes de montaje pasante (*through-hole*), evitando tener que soldar componentes SMD durante el montaje.
- **Utilizar módulos ESP32** por su precio, disponibilidad y conectividad.
- **Aprovechar las PCB como chasis**, con una placa inferior de alimentación y potencia y otra superior de control, de forma similar a algunos drones.
- **Permitir usar la PCB de control como placa de expansión del ESP32**, también en proyectos ajenos al robot.
- **Reutilizar las mismas PCB en distintos robots**, por ejemplo, una minicargadora teledirigida tipo Bobcat. También tenía intención de diseñar algún robot con patas, cuadrúpedo o hexápodo.

Estas imágenes muestran la idea de reutilizar las placas en una minicargadora. Los archivos STL incluidos en este repositorio corresponden al Sumaker; no se incluyen los diseños de la minicargadora.

![Minicargadora que reutiliza la electrónica](Imagenes/documentacion/minicargadora.png)

![Vista inferior de la minicargadora](Imagenes/documentacion/minicargadora-inferior.png)

## PCB de control

![Placa de control](Imagenes/pcb_control.png)

Los pines del ESP32 se conectan a hileras de pines de tipo servo, con señal, alimentación y GND. Junto a algunos de los pines GPIO hay pads a los que llegan las entradas y salidas del robot. Esto facilita asignarlas a los pines previstos mediante jumpers o, si se prescinde de las hileras de pines, mediante puentes de soldadura.

También es posible asignar esas entradas y salidas a otros pines utilizando cables con conectores Dupont. La placa está diseñada para ofrecer la máxima flexibilidad.

El Sumaker puede utilizarse de dos formas: **como robot autónomo o como robot radiocontrolado (RC)**. Para el uso RC se pueden omitir muchos componentes: el módulo de ultrasonidos, los sensores de borde del dohyo —la pista de sumo—, los LED y las resistencias y jumpers asociados a esos dispositivos.

### Ferrita y filtrado

Debajo del ESP32 hay una ferrita en la conexión de GND que incorporé para intentar reducir parte del ruido de los motores y del convertidor buck. La alimentación positiva pasa por el regulador LDO del módulo ESP32.

Fue una solución empírica que me funcionó, sin una validación técnica específica. También se puede puentear. Si rediseñara la placa, probablemente la omitiría y optimizaría los planos de masa. Últimamente hago mis diseños en cuatro capas, lo que permite dedicar la segunda a GND sin un gran incremento del coste de fabricación.

### LED, pulsador y ultrasonidos

Los **LED 3 y 4** se conectan a los sensores de borde del dohyo mediante jumpers y permiten comprobar que detectan correctamente. Si se retiran esos puentes, los LED se pueden conectar a otros GPIO libres.

Los **LED 1 y 2** están conectados en paralelo y sirven, por ejemplo, para visualizar la cuenta atrás cuando el inicio del combate tiene un retardo. La PCB también incorpora un pulsador de inicio.

El módulo de ultrasonidos se puede montar doblando sus pines y soldándolo directamente a la PCB. Lo ideal es atornillar provisionalmente la placa a la pala antes de soldarlo, para que los transductores queden bien alineados con sus orificios.

![Detalle de las conexiones y el montaje](Imagenes/conexiones.jpeg)

### Mando de control

Existen distintas posibilidades de control remoto, como un teléfono, un mando de consola o un mando propio basado en ESP32, cada una con su programación y sus requisitos de compatibilidad. **El programa RC incluido aquí es para un mando PS3.**

En mi caso utilicé clones de mandos PS3, aunque hay muchos modelos y no todos son compatibles. Conviene comprobar el mando concreto antes de comprar varios. Otra posibilidad es diseñar un mando propio con ESP32, que puede ser sencillo y económico.

Para uso personal, un mando original puede ser una buena opción. En un evento público por el que pasan cientos de niños, también hay que tener en cuenta el desgaste y los golpes que recibirá.

Compré mandos de varios colores e imprimí la pala de cada robot del mismo color que su mando, para identificar fácilmente cada pareja.

Un posible proyecto futuro sería aprovechar los mandos incompatibles: diseñar una PCB con ESP32 que encaje en sus carcasas y reutilice las botoneras, la batería, los joysticks y tantos componentes como sea posible.

## PCB de alimentación y potencia

![Placa de alimentación y potencia](Imagenes/pcb_power.png)

En esta placa se suelda una hilera de pines hembra para conectar la PCB de control y facilitar su desmontaje. También aloja los portabaterías, el BMS, el controlador de los motores, el interruptor general y un pulsador para reactivar el BMS después de sustituir las baterías agotadas.

### Baterías y BMS

El BMS protege las baterías frente a una descarga excesiva. En la primera versión no tuve en cuenta que el modelo utilizado cortaba la alimentación por baja tensión y no se reactivaba simplemente al cambiar las baterías. Habitualmente estos módulos se montan dentro de un pack y se reactivan al aplicar una tensión de carga.

La solución que incorporé fue un pulsador que une momentáneamente el GND de la batería con el GND de salida del BMS. En la primera versión hacía ese puente con un cable. Este comportamiento corresponde al BMS utilizado; hay que comprobar el funcionamiento y las conexiones del modelo que se monte.

Si rediseñara esta parte, probablemente estudiaría una solución con un integrado que combine una referencia de tensión y un comparador con histéresis.

**La PCB no incorpora protección contra inversión de polaridad.** Es necesario comprobar la orientación de las baterías y de los módulos antes de conectar la alimentación. En el diseño original prioricé la simplicidad y me preocupaba que añadir un diodo o un MOSFET entre la batería y el BMS alterase su funcionamiento; esa fue una decisión de este diseño, no una imposibilidad general de añadir protección.

En algunas vistas 3D aparece un BMS con forma parecida a un ocho. Finalmente lo descarté por su tamaño y utilicé un modelo circular, del tipo que se puede buscar como **«BMS 2S 18650»**.

![Ejemplo del formato circular del BMS utilizado](Imagenes/documentacion/bms-circular.png)

**Comprueba que las conexiones del BMS coincidan con la serigrafía de la PCB.** El formato o el nombre comercial por sí solos no garantizan esa coincidencia.

En el centro de la placa hay una ranura para pasar una tira de velcro y sujetar las baterías, que quedan orientadas hacia abajo.

### Convertidor buck

Si el convertidor tiene una salida ajustable, **ajústala a 5 V antes de ensamblar y alimentar el robot**. Si es de salida fija de 5 V, comprueba igualmente la orientación y las conexiones antes de montarlo.

## Fabricación y montaje

Los archivos para fabricar las placas son:

- **Control:** [esquema PDF](esquemas/Schematic_Sumaker-Control-v2.pdf) y [Gerber ZIP](gerber/Gerber_Sumaker-Control-v2.zip).
- **Potencia:** [esquema PDF](esquemas/Schematic_Sumaker-Power-v2.pdf) y [Gerber ZIP](gerber/Gerber_Sumaker-Power-v2.zip).

En [STL](STL) se encuentran la pala, el separador y las cuatro piezas de soporte de los motores: superior e inferior, para el lado derecho y el izquierdo.

Antes de fabricar, revisa los esquemas y contrasta los módulos que vayas a utilizar con las huellas y la serigrafía de las placas. El material compartido no incluye una lista de compra completa con referencias de todos los componentes ni un perfil de impresión 3D.

## Programas Arduino

Se incluyen dos programas independientes. Abre el archivo `.ino` de la variante elegida y conserva sus archivos `sumaker_v2.h` y `sumaker_v2.cpp` en la misma carpeta:

| Variante | Archivo principal | Uso |
| --- | --- | --- |
| Autónoma | [Sumaker_v2.ino](Arduino/Sumaker_v2/Sumaker_v2.ino) | Detección del rival mediante ultrasonidos y del borde mediante sensores de suelo. |
| RC con PS3 | [Sumaker_v2_ps3.ino](Arduino/Sumaker_v2_ps3/Sumaker_v2_ps3.ino) | Control de los motores con los joysticks del mando. |

El código corresponde a un ESP32 y utiliza la API PWM antigua de Arduino-ESP32 (`ledcSetup` y `ledcAttachPin`). Esas funciones se eliminaron en la versión 3.0: para conservar el código tal como está, utiliza un entorno de la serie 2.x; para una versión 3.x será necesario adaptarlo. Consulta la [guía oficial de migración de Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/2.x_to_3.0.html). No se ha verificado una versión exacta del entorno durante esta publicación.

La variante PS3 requiere la biblioteca que proporciona `Ps3Controller.h`, disponible en [esp32-ps3](https://github.com/jvpernis/esp32-ps3). Sigue sus instrucciones de emparejamiento y ajusta la dirección utilizada en `Ps3.begin(...)` a la configuración de tu mando. La dirección que aparece en el programa corresponde al montaje original.

### Observaciones sobre el código compartido

Los programas se publican tal como estaban en la carpeta original. No se han compilado ni probado en hardware durante la preparación de este repositorio.

En el programa autónomo hay dos condiciones escritas como `if (lado = derecho)` y `else if (lado = izquierdo)`. El operador `=` asigna un valor; si la intención es comparar el lado detectado, debe utilizarse `==`. Conviene revisar estas condiciones antes de probar el funcionamiento autónomo.

En la variante PS3, el `loop()` comprueba si existe conexión, pero no ordena detener los motores cuando se pierde. Antes de utilizarla, revisa y prueba el comportamiento ante una desconexión del mando.

---

Si te animas a fabricar un par, es un proyecto entretenido de construir y que a los niños les gusta mucho.

**Movich4**
