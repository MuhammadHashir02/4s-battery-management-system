// ESP8266 demo: replay stored samples to four ThingSpeak fields.
#include <ThingSpeak.h>
#include <ESP8266WiFi.h>
float  bat1[57]={86.5,86.65,87.04,87.58,88.12,88.66,89.2,89.74,90.28,90.82,91.36,91.9,92.44,92.98,93.52,92.06,94.6,95.14,95.68,96.22,96.76,97.3,97.84,98.38,98.92,99.46,100,100,100,100,100,99.11,98.32,97.33,96.44,95.55,94.66,93.77,92.88,91.99,91.1,90.21,89.32,88.43,87.54,86.65,87.04,87.58,88.12,88.66,89.2,89.74,90.28,90.82,91.36,91.9,92.44};
float bat2[57]={100,99.11,98.32,97.33,96.44,95.55,94.66,93.77,92.88,91.99,91.1,90.21,89.32,88.43,87.54,86.65,86.5,87.04,87.58,88.12,88.66,89.2,89.74,90.28,90.82,91.36,91.9,92.44,92.98,93.52,92.06,94.6,95.14,95.68,96.22,96.76,97.3,97.84,98.38,98.92,99.46,100,99.11,98.32,97.33,96.44,95.55,94.66,93.77,92.88,91.99,91.1,90.21,89.32,88.43,87.54,86.65};
float bat3[57]={100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,99.11,98.32,97.33,96.44,95.55,94.66,93.77,92.88,91.99,91.1,90.21,89.32,88.43,87.54,86.65,86.5,87.04,87.58,88.12,88.66,89.2,89.74,90.28,90.82,91.36,91.9,92.44,92.98,93.52,92.06,94.6,95.14,95.68,96.22,96.76,97.3,97.84,98.38,98.92,99.46,100};
float bat4[57]={100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100,100};
  

const char ssid[] = "YOUR_WIFI_NAME";
const char password[] = "YOUR_WIFI_PASSWORD";

unsigned long time1;
long i;
unsigned long time1_old;
char thingSpeakAddress[] = "api.thingspeak.com";
unsigned long channelID = 0; // Set your ThingSpeak channel ID.

const char writeAPIKey[] = "YOUR_WRITE_API_KEY";
const unsigned long postingInterval = 120L * 1000L;
unsigned int dataFieldOne = 1;                            // Field to write temperature data
unsigned int dataFieldTwo = 2;                       // Field to write temperature data
unsigned int dataFieldThree = 3;
unsigned int dataFieldfour = 4;
// Field to write elapsed time data
unsigned int aField = 6;                             //Field to hold first constant of the thermistor calibration                
unsigned int bField = 7;                             //Field to hold second constant of the thermistor calibration
unsigned int cField = 8;                             //Field to hold third constant of the thermistor calibration

// Global variables
// These constants are device specific.  You need to get them from the manufacturer or determine them yourself.
float aConst = 2.25E-02;   
float bConst = -0.003422894649;
float cConst = 0.00001518485044;

unsigned long lastConnectionTime = 0;
long lastUpdateTime = 0; 
WiFiClient client;
void setup() {

Serial.begin(9600);
Serial.println("Start");
connectWiFi();
time1_old = millis();
// Read the constants at startup.

}
void loop() {
  time1 = millis();
  
  
  if(time1-time1_old>30000 && i < 57)
  {
    time1_old=time1;
    float get_bat_1=bat1[i];
    float get_bat_2=bat2[i];
    float get_bat_3=bat3[i];
    float get_bat_4=bat4[i];
    
    ThingSpeak.setField(dataFieldOne , get_bat_1 );
     ThingSpeak.setField(dataFieldTwo , get_bat_2 );
      ThingSpeak.setField(dataFieldThree , get_bat_3);
       ThingSpeak.setField(dataFieldfour , get_bat_4);
    int writeSuccess = ThingSpeak.writeFields( channelID, writeAPIKey );
    
    
    i++;
    }
   
    
}
void connectWiFi(){
    WiFi.begin( ssid, password );
    
      while (WiFi.status() != WL_CONNECTED) 
     {
            delay(500);
            Serial.print(".");
     }
      Serial.println("");
      Serial.println("WiFi connected");
    
    Serial.println( "Connected" );
    Serial.println(WiFi.localIP());
    ThingSpeak.begin( client );
}
