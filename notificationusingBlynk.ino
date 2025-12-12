
#define BLYNK_TEMPLATE_ID "TMPL3cYN5uuXF"
#define BLYNK_TEMPLATE_NAME "FIRE SENSOR"
#define BLYNK_AUTH_TOKEN "qL8HKXKS4TsSSaz5kYzTvaUzKrNL5CyY"


#define BLYNK_PRINT Serial

#define led D4
#define pir  D1


#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;

#define DHT_11PIN  D0
#define trigPin D2
#define echoPin D3



char ssid[] = "Mr.lonely";
char pass[] = "antony....";

void setup()

{

  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  pinMode(led,OUTPUT);
  pinMode(pir,INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
}

void loop()

{
  Blynk.run();
  DHT.read(DHT_11PIN);
  Blynk.virtualWrite(V1,DHT.temperature);
  Blynk.virtualWrite(V3,DHT.humidity);
  int pir_value = digitalRead(pir);
  Serial.println(pir_value);
  if(pir_value == 1)
  Blynk.logEvent("buglar","Someone has entered your house be alert");
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  long duration = pulseIn(echoPin, HIGH);
  // Calculating the distance
  int distance = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.println(distance);
  Blynk.virtualWrite(V4,distance);
}

BLYNK_WRITE(V0)

{
  int stat = param.asInt();
  digitalWrite(led,1-stat);
}
