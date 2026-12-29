
#include <esp_arduino_version.h>

// Left motor
const int ENA = 14;
const int IN1 = 27;
const int IN2 = 26;

// Right motor
const int IN3 = 25;
const int IN4 = 33;
const int ENB = 32;

// PWM settings
const int PWM_FREQUENCY = 1000;
const int PWM_RESOLUTION = 8;

#if ESP_ARDUINO_VERSION_MAJOR < 3
const int LEFT_PWM_CHANNEL = 0;
const int RIGHT_PWM_CHANNEL = 1;
#endif

void setupPWM()
{
#if ESP_ARDUINO_VERSION_MAJOR >= 3

  ledcAttach(ENA, PWM_FREQUENCY, PWM_RESOLUTION);
  ledcAttach(ENB, PWM_FREQUENCY, PWM_RESOLUTION);

#else

  ledcSetup(LEFT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
  ledcSetup(RIGHT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);

  ledcAttachPin(ENA, LEFT_PWM_CHANNEL);
  ledcAttachPin(ENB, RIGHT_PWM_CHANNEL);

#endif
}

void leftPWM(int duty)
{
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(ENA, duty);
#else
  ledcWrite(LEFT_PWM_CHANNEL, duty);
#endif
}

void rightPWM(int duty)
{
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(ENB, duty);
#else
  ledcWrite(RIGHT_PWM_CHANNEL, duty);
#endif
}

void stopMotors()
{
  leftPWM(0);
  rightPWM(0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setup()
{
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  setupPWM();

  stopMotors();

  Serial.println("Motor test ready");
}

void loop()
{
  // LEFT MOTOR FORWARD
  Serial.println("Left motor forward");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  leftPWM(180);
  delay(1500);

  stopMotors();
  delay(1000);

  // LEFT MOTOR BACKWARD
  Serial.println("Left motor backward");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  leftPWM(180);
  delay(1500);

  stopMotors();
  delay(1000);

  // RIGHT MOTOR FORWARD
  Serial.println("Right motor forward");
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  rightPWM(180);
  delay(1500);

  stopMotors();
  delay(1000);

  // RIGHT MOTOR BACKWARD
  Serial.println("Right motor backward");
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  rightPWM(180);
  delay(1500);

  stopMotors();
  delay(3000);
}
