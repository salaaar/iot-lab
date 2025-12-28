#include <SoftwareSerial.h>
 
SoftwareSerial mySerial(3, 2); //SIM800L Tx & Rx is connected to Arduino #3 & #2
  
void setup()
{
  Serial.begin(9600);
  mySerial.begin(9600);
  
  Serial.println("Initializing...");
  delay(1000);
  
  // print ok when test handshake established
  mySerial.println("AT"); 
  updateSerial();

  // print Signal Quality
  mySerial.println("AT+CSQ");
  updateSerial();

  // print sim-card info 
  mySerial.println("AT+CCID"); 
  updateSerial();

  // change mode to text
  mySerial.println("AT+CMGF=1"); 
  updateSerial();

  // send sms
  mySerial.println("AT+CMGS=\"+98xxxxxxxxxx\""); 
  updateSerial();
  mySerial.print("This is from the IOT Lab"); 
  updateSerial();

  mySerial.write(26);
}
  
void loop()
{
}

void updateSerial()
{
  delay(500);
  while (Serial.available())
  {
    mySerial.write(Serial.read());//Forward what Serial received to Software Serial Port
  }
 
  while(mySerial.available())
  {
    Serial.write(mySerial.read());//Forward what Software Serial received to Serial Port
  }
}