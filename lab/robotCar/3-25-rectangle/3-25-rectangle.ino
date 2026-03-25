/*
  THIS IS THE SCRIPT FOR RUNNING THE ROBO-CAR IN ME472. 

  EVENTUALLY, WRITE LARGER FUNCTIONS TO CONTROL THE CAR AT A HIGHER LEVEL WITH _SOME_ ABSTRACTION
*/

// motor pins 
// left motor 
#define HbridgePin1A     A5
#define HbridgePin2A     A4
#define HbridgePin12EN   10 // use enable pin for tuning via AnalogWrite
// right motor 
#define HbridgePin3A     5 
#define HbridgePin4A     4 
#define HbridgePin34EN   9 // use enable pin for tuning via AnalogWrite
#define wiperPOT         A7 // analog pin for le wiper
// mechanical switch
#define impact 2
// optical switch
#define seen 3
// reflect
#define reflect ("AGH")


volatile byte impactState = LOW; // bumper mechanical interrupt for impact

/*
  PINS IN USE!
  EXISTING FEATURES
    LEFT MOTOR
      PIN A5 - HbridgePin1A
      PIN A4 - HbridgePin2A
      PIN 10 - HbridgePin12EN
    RIGHT MOTOR
      PIN 5 - HbridgePin3A
      PIN 4 - HbridgePin4A
      PIN 9 - HbridgePin34EN

  COMING SOON!
    MECHANICAL SWITCH
      PIN 2
    OPTICAL SWITCH
      PIN 3
    REFLECTOR SENSOR
      PIN SUS
*/

// tuning for straight driving (may vary)
  int pedal_value = 95; // % of motor output 
  int throttle = map(pedal_value, 0, 100, 0, 255);

void setup() { // RUNS ONCE
  
  // motor config
  pinMode(HbridgePin1A, OUTPUT);
  pinMode(HbridgePin2A, OUTPUT);
  pinMode(HbridgePin12EN, OUTPUT);
  pinMode(HbridgePin3A, OUTPUT);
  pinMode(HbridgePin4A, OUTPUT);
  pinMode(HbridgePin34EN, OUTPUT);
  // wiperPOT
  pinMode(wiperPOT, INPUT); 
  // mechanical switch
  pinMode(impact, INPUT);

  Serial.begin(9600); // kick off le serial

  // mechanical interrupt config
  attachInterrupt(digitalPinToInterrupt(impact), bumper_check, RISING);

}


void loop() { // RUNS 4-EVER
  // mechanical interrupt
  

  // rectangle
  int straight_time = 100; // 900ms
  int turn_time = 100; // really close to 90deg turn  (1000ms)
  
  // pot ingestion
  int potValue = analogRead(wiperPOT);
  Serial.print("We have a pot value of ");
  Serial.print(potValue);
  Serial.println("");

  int potValScale = map(potValue, 0, 1023, 0, 100);
  int left_wheel_speed = 255 * (potValScale/100); // 255 * the % that the pot is turned
  throttle = throttle * (potValScale/100);

  // spit out scaled wiper value   
  Serial.print("We have a pot scale of ");
  Serial.print(potValScale);
  Serial.println("");

  // spit out whether pressed
  Serial.print("We have an impact state of ");
  Serial.print(impactState);
  Serial.println("");


  // line 1
  // forward 1
  right_wheel_throttled(LOW, HIGH, throttle); // asking for half of right wheel input (128 / 255) ~= 2!
  left_wheel_throttled(HIGH, LOW, left_wheel_speed); // turn down left motor to fix turning issue 
  delay(straight_time);
  // turn 1 
  left_wheel_throttled(HIGH, LOW, 0); // turn down left motor to fix turning issue 
  delay(turn_time);
  
  // line 2
  // forward 2
  left_wheel_throttled(HIGH, LOW, left_wheel_speed); // turn down left motor to fix turning issue 
  delay(straight_time);
  // turn 2 
  left_wheel_throttled(HIGH, LOW, 0); 
  delay(turn_time);

  // line 3
  // forward 3
  left_wheel_throttled(HIGH, LOW, left_wheel_speed); // turn down left motor to fix turning issue 
  delay(straight_time);
  // turn 3 
  left_wheel_throttled(HIGH, LOW, 0); 
  delay(turn_time);

  // line 4
  // forward 4
  left_wheel_throttled(HIGH, LOW, left_wheel_speed); // turn down left motor to fix turning issue 
  delay(straight_time);
  // turn 4 
  left_wheel_throttled(HIGH, LOW, 0); 
  delay(turn_time);

}

/*
  THINGS TO WRITE:
  1. mechanical switch interrupt - front bumper on D2
  - detect crash and stop wheels 
  2. optical interrupt - pre-collision on D3 (~8cm within object)
  - reduce speed on detection
  - moving any existing functions from D3 to D5
  3. timing with millis()
  - remove any delay() from program
  - get present time and compare to odler time to get desired delay 
  4. powering of reflecting object sensor 
  - figure out how to interact with this later
*/

// mechanical
void bumper_check() 
{
    impactState != impactState;
    deadstop();
  }
}

void deadstop() 
{
    analogWrite(HbridgePin12EN, 0);
    analogWrite(HbridgePin34EN, 0);

}

// throttled commands
void right_wheel_throttled(bool threeA, bool fourA, int active) // put args in here 
{
  digitalWrite(HbridgePin3A, threeA);
  digitalWrite(HbridgePin4A, fourA);
  analogWrite(HbridgePin34EN, active);

}

void left_wheel_throttled(bool oneA, bool twoA, int active) 
{ // put args in here 
  digitalWrite(HbridgePin1A, oneA);
  digitalWrite(HbridgePin2A, twoA);
  analogWrite(HbridgePin12EN, active);

}

// non-throttled commands
void right_wheel(bool threeA, bool fourA, bool active) // put args in here 
{
  digitalWrite(HbridgePin3A, threeA);
  digitalWrite(HbridgePin4A, fourA);
  digitalWrite(HbridgePin34EN, active);

}
void left_wheel(bool oneA, bool twoA, bool active) 
{ // put args in here 
  digitalWrite(HbridgePin1A, oneA);
  digitalWrite(HbridgePin2A, twoA);
  digitalWrite(HbridgePin12EN, active);

}




