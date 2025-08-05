//-----------------------------------------------------
//Universidad del Valle de Guatemala
//BE3029- Electrónica Digital 2
//Victor Soto
//7/21/25
//Ejemplo: Hola Mundo
//Mcu:ESP32 dev kit
//-----------------------------------------------------

//-----------------------------------------------------
//Librerias
//-----------------------------------------------------
//-----------------------------------------------------
#include <Arduino.h>
#include <stdint.h>

//-----------------------------------------------------
// Definiciones
//-----------------------------------------------------


const int LEDPins[4]={15,2,4,16};
const int LEDPins2[4]={13,12,14,27};

#define LEDC 25
#define BTNI 21
#define BTND 18

int cont;
int cont2;
int acu;

int modo;
int verificacion;

//-----------------------------------------------------
// Variables de anti-rebote
//--------------------------------------------------

// Prototipo de funciones
//--------------------------------------------------

// put function declarations here:
void ContadorBinario2(void);
void ContadorBinario(void);
void IRAM_ATTR BTNI_ISR(void);
void IRAM_ATTR BTND_ISR(void);
void IRAM_ATTR BTNM_ISR(void);

void initTMR0(void);
hw_timer_t *MiRelojito = NULL; 
void IRAM_ATTR TMR0_ISR(void){
  cont2++;
}
void initBoton1(void);
volatile bool btn1pressed;
volatile uint32_t lastISRbtn1=0;



volatile bool btn2pressed;
volatile uint32_t lastISRbtn2 = 0;
void initBoton2(void);


//-----------------------------------------------------
// Variables globales
//--------------------------------------------------


//-----------------------------------------------------
// Configuración
//--------------------------------------------------

void IRAM_ATTR BTNI_ISR(void){
  uint32_t tiempoActual = millis();
  if (tiempoActual - lastISRbtn1 > 150) {
    btn1pressed = true;
    cont++;
    lastISRbtn1 = tiempoActual;
  }
}

void IRAM_ATTR BTND_ISR(void){
  uint32_t tiempoActual2 = millis();
  if (tiempoActual2 - lastISRbtn2 > 150) {
    btn2pressed = true;
    cont--;
    lastISRbtn2 = tiempoActual2;
  }
}
void setup() {
  Serial.begin(115200);
  // put your setup code here, to run once:
  //Pines de LED configurados como salida
  pinMode(LEDPins[0],OUTPUT);
  pinMode(LEDPins[1],OUTPUT);
  pinMode(LEDPins[2],OUTPUT);
  pinMode(LEDPins[3],OUTPUT);
  pinMode(LEDPins2[0],OUTPUT);
  pinMode(LEDPins2[1],OUTPUT);
  pinMode(LEDPins2[2],OUTPUT);
  pinMode(LEDPins2[3],OUTPUT);
  pinMode(LEDC,OUTPUT);
  //Pin de boton como entrada con pullup
  initBoton1();
  initBoton2();
  //Leds apagadas
  for (int i=0; i<4;i++){
    digitalWrite(LEDPins[i],LOW);
  }
  for (int i=0; i<4;i++){
    digitalWrite(LEDPins2[i],LOW);
  }
  cont=0;
  cont2=0;
  modo=2;
  initTMR0();
}

//-----------------------------------------------------
// Loop infinito
//--------------------------------------------------
void loop() {
  if (btn1pressed){
    btn1pressed = false;
  }
  if(btn2pressed){
    btn2pressed=false;
  }
  
  ContadorBinario2();
  ContadorBinario();
  if(cont==cont2){
    cont2=0;
    Serial.println("Contador Reiniciado");

    if(digitalRead(LEDC)==HIGH){
      digitalWrite(LEDC,LOW);
      Serial.println("LED apagado");
    }
    else{
      digitalWrite(LEDC,HIGH);
      Serial.println("LED encendido");
    }
  }
   if(touchRead(T8)<40){
    cont2=0;
    Serial.println("Contador Reiniciado Por Sensor Capacitivo");
   }
  Serial.print("Contador:");
  Serial.println(cont);
  Serial.print("Contador 2:");
  Serial.println(cont2);
  delay(500);
}

//-----------------------------------------------------
// Otras funciones
//--------------------------------------------------
void ContadorBinario(void){
  if(cont>15){
    cont=0;
  }
  if(cont<0){
    cont=15;
  }
  digitalWrite(LEDPins[0], (cont >> 0) & 1);
  digitalWrite(LEDPins[1], (cont >> 1) & 1);
  digitalWrite(LEDPins[2], (cont >> 2) & 1);
  digitalWrite(LEDPins[3], (cont >> 3) & 1);
}
void ContadorBinario2(void){
  if(cont2>15){
    cont2=0;
  }
  if(cont2<0){
    cont2=15;
  }
  digitalWrite(LEDPins2[0], (cont2 >> 0) & 1);
  digitalWrite(LEDPins2[1], (cont2 >> 1) & 1);
  digitalWrite(LEDPins2[2], (cont2 >> 2) & 1);
  digitalWrite(LEDPins2[3], (cont2 >> 3) & 1);
}

void initBoton1(void){
  pinMode(BTNI,INPUT);
  attachInterrupt(BTNI,&BTNI_ISR,RISING);
}
void initBoton2(void){
  pinMode(BTND,INPUT);
  attachInterrupt(BTND,&BTND_ISR,RISING);
}
void initTMR0(void){
  //Paso 2, configurar timer 0, con prescaler 80 y flanco de subida
  MiRelojito = timerBegin(0, 80 , true);
  //Paso 3 configurar Handler ISR
  timerAttachInterrupt(MiRelojito, &TMR0_ISR, true);
  //Paso 4 configurar alarma
  timerAlarmWrite(MiRelojito,250000, true);
  //Paso 5 iniciarl alarma
  timerAlarmEnable(MiRelojito);
}