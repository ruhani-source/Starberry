/*
Program logic:
1. Phone / RemoteXY controls the car via bluetooth communication (Joystick X, Joystick Y, ON/OFF switch) 
2. ESP32 receives commands calculates, motor speeds and sends electical signals to the motor driver.
3. Motor driver receives signals (Direction pins + PWM speed signals)
4. Wheels move (forward, left, right, backward)
*/

//remember to enable debug logging to Serial at 115200
//#define REMOTEXY__DEBUGLOG    

// RemoteXY select connection mode and include library 
#define REMOTEXY_MODE__ESP32CORE_BLE

#include <BLEDevice.h>

// RemoteXY connection settings
#define REMOTEXY_BLUETOOTH_NAME "RemoteXY"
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

//Joystick position: Down = -100, Center = 0 and Up = 100
// In motor control code, y represents the trottle
// Positive Y -> forward
// Negative Y -> backward
// Zero Y -> no forward/backward movement
 

////////////////////////END RemoteXY include//////////////////////////


// RIGHT motor (L298N channel A)
const int ENA = 14;
const int IN1 = 27;
const int IN2 = 26;

// LEFT motor (L298N channel B)
const int ENB = 32;
const int IN3 = 25;
const int IN4 = 33;

//PWM configurations --- PWM controls the average power delivering to a device
const int PWM_FREQUENCY = 1000;  // PWM frequency = 1000 Hz so each PWM cycle lasts 1ms (modify this au besoin)
const int PWM_RESOLUTION = 8;    // resolution determines how many distinct PWM duty-cycle levels are available. 8-bit resolution: 2^8 = 256 which gives us values from 0 to 255 
                                 // so PWM value of 255 equals to 100 % duty cycle


//Compatibility mechanism   
//Different versions of the ESP32 Arduino core use different PWM APIs.
//Rather than forcing the code to work with only one version, this checks which version is installed. 
//Conditional compilation allows a program to support different hardware library versions                            
#include <esp_arduino_version.h>

#if ESP_ARDUINO_VERSION_MAJOR < 3
const int LEFT_PWM_CHANNEL = 0;
const int RIGHT_PWM_CHANNEL = 1;
#endif


// If one motor turns in the wrong physical direction, change its setting to true
const bool LEFT_MOTOR_INVERTED = false;    
const bool RIGHT_MOTOR_INVERTED = true;   // invert left physical wheel (ignore this variable name)

// PWM Initialization
void initializePWM()
{
#if ESP_ARDUINO_VERSION_MAJOR >= 3

  ledcAttach(ENA, PWM_FREQUENCY, PWM_RESOLUTION); //attaches PWM functionality to the ENA pin
  ledcAttach(ENB, PWM_FREQUENCY, PWM_RESOLUTION);

#else // older API

  ledcSetup(LEFT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION); //configures a PWM channel
  ledcSetup(RIGHT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION); 

  ledcAttachPin(ENA, LEFT_PWM_CHANNEL); //connects that channel to the physical GPIO pin
  ledcAttachPin(ENB, RIGHT_PWM_CHANNEL);

#endif
}

//PWM Outup functions 
void setLeftPWM(int duty)
{
  duty = constrain(duty, 0, 255);

#if ESP_ARDUINO_VERSION_MAJOR >= 3

  ledcWrite(ENA, duty);

#else

  ledcWrite(LEFT_PWM_CHANNEL, duty);

#endif
}

void setRightPWM(int duty)
{
  duty = constrain(duty, 0, 255); //This limits the value to the allowed range to protect the PWM output from receiving values outside its intended range

#if ESP_ARDUINO_VERSION_MAJOR >= 3

  ledcWrite(ENB, duty);

#else

  ledcWrite(RIGHT_PWM_CHANNEL, duty);

#endif
}

//note: left and right funtions are seperate because motors can have different speed which is essential for steering

// left motor control
void setLeftMotor(int speed) //function receives the speed interprets that command and translates it into the electrical signals needed by the motor driver
{                            //speed = 100 -> Full forward, speed = 50 -> Forward at approximately half PWM duty, speed = 0 -> Stop, Speed = -100 -> Full Reverse
  speed = constrain(speed, -100, 100); // limits speed to range (-100 to 100) 
  
  if (LEFT_MOTOR_INVERTED) //***hardware-specific adjustment if motor is installed physically opposite to the other one 
  {
    speed = -speed;
  }

  // Direction control ( +/- speed determines direction)
  if (speed > 0)
  {
    // Forward
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (speed < 0)
  {
    // Backward
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else
  {
    // Stop
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
  //PWm signal only needs magnitude: abs(speed) determines PWM duty 
  //map function converts a number from one range to another
  //formula: PWM = (speed magnitude x 255) / 100
  int duty = map(abs(speed), 0, 100, 0, 255);

  setLeftPWM(duty); //sends duty cycle to the ESP32 PWM hardware
}

//right motor
void setRightMotor(int speed)
{
  speed = constrain(speed, -100, 100);

  if (RIGHT_MOTOR_INVERTED)
  {
    speed = -speed;
  }

  if (speed > 0)
  {
    // Forward
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (speed < 0)
  {
    // Backward
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else
  {
    // Stop
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  int duty = map(abs(speed), 0, 100, 0, 255);

  setRightPWM(duty);
}

// Stop both motors
// This function doesn't read the joystick or calculate speed
// Use cases: the switch is off, joystick is centered, the kart starts up, bluetooth disconnects or an error occurs
void stopMotors()
{
  //This removes the PWM output, so the motors receive no commanded PWM power
  setLeftPWM(0); 
  setRightPWM(0);
 //set the direction inputs to their stop configuration
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

//Joystick speed calculation
/*
void controlMotors()
{
  // Read joystick values
  int throttle = RemoteXY.joystick_01_y; //Throttle controls forward/backward movement
  int steering = RemoteXY.joystick_01_x; //Steering controls left/right turning

  // Differential steering
  //This works because adding steering to one motor and subtracting it from the other creates a speed difference
  int leftSpeed = throttle + steering;
  int rightSpeed = throttle - steering;

  // Normalize to preserve the ratio between motors
  // The joystick values can range from -100 to 100 but adding throttle and steering can produce motor commands outside that range
  // Scaling down both motors proportionally allows the car to turn in the intended direction while staying within the motor-control limits.
  int maxSpeed = max(abs(leftSpeed), abs(rightSpeed));

  if (maxSpeed > 100)
  {
    leftSpeed = leftSpeed * 100 / maxSpeed;
    rightSpeed = rightSpeed * 100 / maxSpeed;
  }

  // Send commands to motors
  setLeftMotor(rightSpeed);  // Channel A -> physical RIGHT
  setRightMotor(leftSpeed);  // Channel B -> physical LEFT
}

*/
/*

// Joystick speed calculation
void controlMotors()
{
  // Read joystick values
  int throttle = RemoteXY.joystick_01_y;
  int steering = RemoteXY.joystick_01_x;

  // Dead zone: ignore small variations on the X axis
  const int DEAD_ZONE = 20;

  if (steering >= -DEAD_ZONE && steering <= DEAD_ZONE)
  {
    steering = 0;
  }

  // Differential steering
  int leftSpeed = throttle + steering;
  int rightSpeed = throttle - steering;

  // Normalize to preserve the ratio between motors
  int maxSpeed = max(abs(leftSpeed), abs(rightSpeed));

  if (maxSpeed > 100)
  {
    leftSpeed = leftSpeed * 100 / maxSpeed;
    rightSpeed = rightSpeed * 100 / maxSpeed;
  }

  // Send commands to motors
  setLeftMotor(rightSpeed);   // Physical RIGHT
  setRightMotor(leftSpeed);   // Physical LEFT
}
*/


// Joystick speed calculation
void controlMotors()
{
  // Read joystick values
  int throttle = RemoteXY.joystick_01_y;
  int steering = RemoteXY.joystick_01_x;

  // Dead zone: ignore small variations on the X axis
  const int DEAD_ZONE = 35;

  if (steering >= -DEAD_ZONE && steering <= DEAD_ZONE)
  {
    steering = 0;
  }

  // Reduce steering sensitivity
  const float STEERING_FACTOR = 0.35;

  steering = steering * STEERING_FACTOR;

  // Limit steering to prevent the inner wheel from stopping
  // while the car is moving forward or backward
  if (throttle != 0)
  {
    int maxSteering = abs(throttle) * 0.70;

    steering = constrain(steering, -maxSteering, maxSteering);
  }

  // Differential steering
  int leftSpeed = throttle + steering;
  int rightSpeed = throttle - steering;

  // Limit each motor speed independently
  leftSpeed = constrain(leftSpeed, -100, 100);
  rightSpeed = constrain(rightSpeed, -100, 100);

  // Send commands to motors
  setLeftMotor(rightSpeed);   // Physical RIGHT
  setRightMotor(leftSpeed);   // Physical LEFT
}



//Arduino program structure for initialization
void setup()
{
  Serial.begin(115200); //initializes the ESP32's USB serial communication to communicate with serial monitor

  // Configure motor direction pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set direction pins to a safe initial state
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Initialize PWM before using it
  initializePWM();

  // Start with motors disabled helps prevent unexpected movement during startup
  stopMotors();

  // Initialize RemoteXY BLE
  RemoteXY_Init();

  Serial.println("RC Car initialized!");
  Serial.println("Waiting for Bluetooth connection...");
}

// Arduino program structure for continuous operation
void loop() 
{ 
   
  // Process RemoteXY communication
  RemoteXYEngine.handler();

  // Safety: Stop if disconnected OR switch is OFF
  if (RemoteXY.connect_flag == 0 || RemoteXY.switch_01 == 0)
  {
    stopMotors();
  }
  else
  {
    // Process joystick and control motors
    controlMotors();
  }

  // Give RemoteXY a chance to process communication while avoiding an uncontrolled, excessively rapid loop.
  RemoteXYEngine.delay(20);
  
  // use the RemoteXY structure for data transfer
  // do not call delay(), use instead RemoteXYEngine.delay() 

}

