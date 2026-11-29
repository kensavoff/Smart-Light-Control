#define BLYNK_TEMPLATE_ID "TMPL3T-WrANYN"
#define BLYNK_TEMPLATE_NAME "Smart Light"
#define BLYNK_AUTH_TOKEN "tbTMlVGPx7HGWrTHoMyHpLonrTLyhQJA"
#define PIR_PIN D7
#define LED_PIN D2

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[]= "Kevin";
char pass[]= "qwerty1234";

//const int ledpin= D1;
unsigned long duration= 2000;
unsigned long timerun= 0;
int value=0;

BLYNK_WRITE(V0){
  value= param.asInt();
  //digitalWrite(ledpin,value);
}
void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  
  //pinMode(ledpin,OUTPUT);
  //digitalWrite(ledpin,LOW);
  Blynk.begin(BLYNK_AUTH_TOKEN,ssid,pass);

  
}

void loop() {
  Blynk.run();
  Serial.println("Val");
  Serial.println(digitalRead(PIR_PIN));

  int motion= digitalRead(PIR_PIN);
  static int lastmotion= LOW;

  if (value==1){
    digitalWrite(LED_PIN, HIGH);
  }
  else{
    if(motion==HIGH && lastmotion==LOW){
      digitalWrite(LED_PIN,HIGH);
      timerun=millis();
    }
    if(millis()-timerun>duration){
      digitalWrite(LED_PIN,LOW);

    }
  }
  lastmotion=motion;
}
