
#define REMOTEXY_MODE__SOFTSERIAL

#include <SoftwareSerial.h>

// RemoteXY connection settings 
#define REMOTEXY_SERIAL_RX 2
#define REMOTEXY_SERIAL_TX 3
#define REMOTEXY_SERIAL_SPEED 9600
#define REMOTEXY_ACCESS_PASSWORD "Starberry"


#include <RemoteXY.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 65 bytes V19 
  { 255,3,0,0,0,58,0,19,0,0,0,83,116,97,114,98,101,114,114,121,
  0,31,2,106,200,200,84,1,1,2,0,5,22,92,60,60,132,21,47,47,
  32,2,26,31,2,30,24,44,22,21,23,40,18,0,2,26,31,31,79,78,
  0,79,70,70,0 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  int8_t joystick_01_x; // from -100 to 100
  int8_t joystick_01_y; // from -100 to 100
  uint8_t switch_01; // =1 if switch ON and =0 if OFF, from 0 to 1

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////




//Moteur 1 -- droite
int motor1Pin1 = 27; //antihoraire?
int motor1Pin2 = 26; //horaire?
int enable1Pin = 14;

//Moteur 2 -- gauche
int moteur2Pin1 = 25;
int moteur2Pin2 = 33;
int enable2Pin = 32;

// paramètres communs aux 2 moteurs -- à modifier au besoin 
const int freq = 30000;
const int pwmChannel_1 = 0; //pr moteur1
const int pwmChannel_2 = 0; //pr moteur2

const int resolution = 8; //nb de bits qui fixe l'intervalle de variation du pwm (avec 8 bits, le dutycycle peut varier de 0 à 255)
int dutyCycle1 = 170; //valeur qui controle la vitesse du moteur1
int dutyCycle2 = 170; //valeur qui controle la vitesse du moteur2



void setup() {
  // put your setup code here, to run once:

 RemoteXY_Init (); 

pinMode (motor1Pin1, OUTPUT);
pinMode (motor1Pin2, OUTPUT);
pinMode (enable1Pin, OUTPUT);

pinMode (moteur2Pin1, OUTPUT);
pinMode (moteur2Pin2, OUTPUT);
pinMode (enable2Pin, OUTPUT);

ledcSetup(pwmchannel_1, freq, resolution);
ledcSetup(pwmchannel_2, freq, resolution);

ledcAttachPin(enable1Pin, pwmChannel_1);
ledcAttachPin(enable2Pin, pwmChannel_2);
ledcWrite(pwmChannel_1, dutyCycle1);
ledcWrite(pwmChannel_2, dutyCycle2);

}

void loop() {
  RemoteXYEngine.handler ();  
  // put your main code here, to run repeatedly:
  // Move motor forward
  
 if(switch_01)
  {
    if(joystick_01_x == 0)
    {
      // À modifier les dutycycles ici
      if(joystick_01_y > 0) // x = 0 et y >0 --> avancer
      {
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        dutyCycle1 = (joystick_01_y / 100) * 255;
        dutyCycle2 = (joystick_01_y / 100) * 255;
        delay(1000);
      }
      if(joystick_01_y < 0)
      {
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        dutyCycle1 = abs(joystick_01_y / 100) * 255;
        dutyCycle2 = abs(joystick_01_y / 100) * 255;

        delay(1000);
      }
    }

    //PIN1 --> ANTIHORAIRE    PIN2 --> HORAIRE
    // Logique : pour tourner selon les valeurs reçues du remoteXY (cercle xy), on change les ratios 
    // des vitesses des moteurs 
    // Ex: pr aller en avant et à droite (diagonale), on augmente la vitesse du moteur gauche et on diminue
    // celui de droite
    if(joystick_01_x != 0)
    {
      // À fusionner des parties du code qui se répètent
      if(joystick_01_y > 0 && joystick_01_x > 0) //vers haut droite
      {
        //PARTIE AVANCER
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        dutyCycle1 = (joystick_01_y / 100) * 255;
        dutyCycle2 = (joystick_01_y / 100) * 255;

        dutyCycle1 -= (joystick_01_x / 100) * 255; 
        dutyCycle2 += (joystick_01_x / 100) * 255;
        delay(1000);

        //utiliser constraint() ? chat le suggere!
      }

       else if(joystick_01_y > 0 && joystick_01_x < 0) //vers haut gauche
      {
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        dutyCycle1 = (joystick_01_y / 100) * 255;
        dutyCycle2 = (joystick_01_y / 100) * 255;

        dutyCycle1 += abs(joystick_01_x / 100) * 255; 
        dutyCycle2 -= abs(joystick_01_x / 100) * 255;
        delay(1000);
         //utiliser constraint() ? chat le suggere!
      }
      else if(joystick_01_y < 0 && joystick_01_x > 0) //vers bas droite
      {
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        dutyCycle1 = abs(joystick_01_y / 100) * 255;
        dutyCycle2 = abs(joystick_01_y / 100) * 255;

        dutyCycle1 += abs(joystick_01_x / 100) * 255; 
        dutyCycle2 -= abs(joystick_01_x / 100) * 255;
        delay(1000);
         //utiliser constraint() ? chat le suggere!
      }

      else if (joystick_01_y < 0 && joystick_01_x < 0) //vers bas gauche
      {
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        dutyCycle1 = abs(joystick_01_y / 100) * 255;
        dutyCycle2 = abs(joystick_01_y / 100) * 255;

        dutyCycle1 -= abs(joystick_01_x / 100) * 255; 
        dutyCycle2 += abs(joystick_01_x / 100) * 255;
        delay(1000);
         //utiliser constraint() ? chat le suggere!
      }


    }

    //À la sortie des conditions
    ledcWrite(pwmChannel_1, dutyCycle1);
    ledcWrite(pwmChannel_2, dutyCycle2);

  
  }
  //ajouter

}
