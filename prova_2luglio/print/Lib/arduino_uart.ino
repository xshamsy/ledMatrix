void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);

}
void loop() {
  if(Serial1.available()>0) {
      Serial.println("Message Received: ");
      Serial.println(Serial1.readString()); 
     /* if(message.indexOf("GET /red/on") >= 0) 
        digitalWrite(8, HIGH);
      else if(message.indexOf("GET /red/off") >= 0) 
        digitalWrite(8, LOW);
  //}*/
  }
   
}