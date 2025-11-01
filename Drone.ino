const int motor1Pin1 = D0;
const int motor1Pin2 = D1;

const int trigPin = D5;
const int echoPin = D6;


const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 8;
int dutyCycle = 200;


float kp = 2, ki = 0.1, kd = 3;

float initialDistance = 50, inputDistance = 100;
int initialDutyCycle = initialDistance * 255 / 200; //min duty cycle of 64

float previousError = 0, currentError = 0, integralError = 0;

int T = 10;
long currentTime = 0, lastSampleTime = 0;

void setup() {

  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  //configure LED PWM functionalities
  ledcSetup(pwmChannel, freq, resolution);

  //attach the channel to the GPIO to be controlled
  ledcAttachPin(motor1Pin2, pwmChannel);

  Serial.begin(9600);
}

void loop() {


  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);
  ledcWrite(pwmChannel, dutyCycle);

  currentTime = millis();
  if (currentTime - lastSampleTime >= T) {
    lastSampleTime = millis();
    float distance = readDistance();

    currentError = inputDistance - distance;


    float Ts = T / 1000.0;
    integralError += currentError * Ts;
    float controlAction = kp * currentError + ki * integralError + kd * (currentError - previousError) / Ts;

    if (controlAction > 200) controlAction = 200; //max distance
    else if (controlAction < 50) controlAction = 50; //min distance

    previousError = currentError;
    dutyCycle = controlAction * 255 / 200;


    ledcWrite(pwmChannel, dutyCycle);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm, Error: ");
    Serial.print(currentError);
    Serial.print(", PWM: ");
    Serial.println(dutyCycle);
  }
  delay(10);
}


float readDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  float duration = pulseIn(echoPin, HIGH);
  float distance = (duration * 0.0343) / 2;

  return distance;
}
