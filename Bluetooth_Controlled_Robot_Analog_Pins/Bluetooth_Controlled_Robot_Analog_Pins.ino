#include <AFMotor.h>
#include <SoftwareSerial.h>

// Use analog pins as RX and TX
SoftwareSerial mySerial(A0, A1); // RX, TX

AF_DCMotor motor1(1);
AF_DCMotor motor3(3);
char state;

void setup()
{
  mySerial.begin(9600); 
   // Start communication on A0 (RX), A1 (TX)
  motor1.setSpeed(255);
  motor3.setSpeed(255);
  Stop();
}

void loop() 
{
  if(mySerial.available() > 0) 
  {     
    state = mySerial.read(); 
    mySerial.println(state);
  }
  
  if((state=='F')||(state=='1')) //Forward
  {
    Forward(); 
  }

  else if((state=='B')||(state=='2')) // Backward
  {
    Backward(); 
  }

  else if((state=='R')||(state=='3')) //Right
  {
    Right();
  }

  else if((state=='L')||(state=='4')) //Left
  {
    Left(); 
  }

  else if(state=='C') //Clockwise Rotate
  {
   Clockwise();
  }

  else if(state=='A') // Anti-Clockwise Rotate
  {
   AntiClockwise();
  }

  else if((state=='S')||(state=='0')) //Stop
  {
    Stop(); 
  }
}

// Motor control functions
void Forward()
{
  motor1.run(FORWARD);
  motor3.run(FORWARD);
}

void Backward()
{
  motor1.run(BACKWARD);
  motor3.run(BACKWARD);
}

void Right()
{
  motor1.run(FORWARD);
  motor3.run(RELEASE);
}

void Left()
{
  motor1.run(RELEASE);
  motor3.run(FORWARD);
}

void Stop()
{
  motor1.run(RELEASE);
  motor3.run(RELEASE);
}

void Clockwise()
{
 motor1.run(FORWARD);
 motor3.run(BACKWARD); 
}

void AntiClockwise()
{
 motor1.run(BACKWARD);
 motor3.run(FORWARD);
}
