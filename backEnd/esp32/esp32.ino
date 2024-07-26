//ESP8266 libraries
/*
#include <ESP8266mDNS.h>
#include <ESP8266WiFi.h>
*/

//Esp32 libraries
#include <WiFi.h>
#include <ESPmDNS.h>

#include "webpage.h" //contains the string webpage
#include "credentials.h" //the "ssid" and "password" variables are in this file


WiFiServer server(80);

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  
  //così posso trovare la scheda anche all'indirizzo
  // http://esp32.local/
  //if (MDNS.begin("esp32")) {
    //Serial.println("Abilito: http://esp32.local/");
//}
  
  server.begin();
}

void loop(){
  WiFiClient client = server.available();   // Listen for incoming clients
  if (client) {    
    String header;
    String currentLine = ""; 
    while (client.connected()) {
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        //Serial.write(c); 
        header += c;
        if (c == '\n') {
          if (currentLine.length() == 0) {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            if(header[5] == ' ') {
              for(int i=5; i<41; i++) {
                header[i]='0';
              }
            }
            Serial.println();
            
            //Print LED matrix
            for(int i=5; i<41; i++) {
              Serial.print(header[i]);
            }

            int writtenBytes = client.write(webpage);
            //Serial.println();
            //Serial.println(writtenBytes);

            // Break out of the while loop
            break;
            
            
          } else {
            currentLine = "";  
          }
          
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }  
    client.stop();
    //Serial.println("Client disconnected.");    
  }
}
