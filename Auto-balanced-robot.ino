#include <PID_v1.h>
#include <MPU6050_tockn.h>
#include <Wire.h>

//volatile long EncR=0;
//volatile long EncL=0;

MPU6050 mpu6050(Wire);

double setpoint;
double input, output;
double Kp=40, Ki=5, Kd=0.1;
unsigned long pidtime=10;

PID myPID(&input, &output, &setpoint, Kp, Ki, Kd, DIRECT);

void setup() {
  //Serial.begin(9600);

  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);

  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);

  pinMode(12, OUTPUT);
  digitalWrite(12, HIGH);
  
  //pinMode(2, INPUT);
  //pinMode(4, INPUT);
  //attachInterrupt(digitalPinToInterrupt(2), EncoderR, RISING);
  //pinMode(3, INPUT);
  //pinMode(8, INPUT);
  //attachInterrupt(digitalPinToInterrupt(3), EncoderL, RISING);

  mpu6050.update();
  setpoint=-1.0;
  
  myPID.SetSampleTime(pidtime);
  myPID.SetOutputLimits(-450, 450);
  myPID.SetMode(AUTOMATIC);
}

unsigned long t1;
//int targetR=10;
//int targetL=10;
//int r1, r2, l1, l2;

void loop() {
  if((millis()-t1)>=pidtime){
    mpu6050.update();
    input=mpu6050.getAngleX();

    myPID.Compute();

    int pwm=constrain(map(abs(output), 0, 450, 0, 255), 0, 255);
    //constrain(abs(output), 0, 255);

    /*Serial.print("x: ");
    Serial.println(input);
    Serial.print("\tout: ");
    Serial.println(output);
    Serial.print("\tpwm: ");
    Serial.println(pwm);*/
    

    if(output>0){
      back(pwm, pwm);
    } 
    else if(output<0){
      fwd(pwm, pwm);
    } 
    else{
      brake();
    }
    t1=millis();
  }
}

/*void fwd1(int v){
  analogWrite(5, v);
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
}

void back1(int v){
  analogWrite(5, v);
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
}

void back2(int v){
  analogWrite(9, v);
  digitalWrite(10, HIGH);
  digitalWrite(11, LOW);
}

void fwd2(int v){
  analogWrite(9, v);
  digitalWrite(10, LOW);
  digitalWrite(11, HIGH);
}

void brake1(){
  analogWrite(5, 0);
}

void brake2(){
  analogWrite(9, 0);
}*/

void fwd(int vr, int vl){
  analogWrite(5, vr);
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);

  analogWrite(9, vl);
  digitalWrite(10, LOW);
  digitalWrite(11, HIGH);
}

void back(int vr, int vl){
  analogWrite(5, vr);
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);

  analogWrite(9, vl);
  digitalWrite(10, HIGH);
  digitalWrite(11, LOW);
}

void brake(){
  analogWrite(5, 0);

  analogWrite(9, 0);
}

/*void EncoderR(){
  if(digitalRead(2)>digitalRead(4)){
    EncR++;
  }
  else{
    EncR--;
  }
}

void EncoderL(){
  if(digitalRead(3)>digitalRead(8)){
    EncL--;
  }
  else{
    EncL++;
  }
}*/
