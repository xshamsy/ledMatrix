// this sample code provided by www.programmingboss.com
/*#define RXp2 3
#define TXp2 1
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXp2, TXp2);
}
void loop() {
    Serial.println("Message Received: ");
      delay(1500);

    Serial.println(Serial2.readString());
}*/

/*void setup() {
  Serial.begin(9600);
}
void loop() {
  Serial.println("Hello Boss");
  delay(1000);
}*/

// this sample code provided by www.programmingboss.com
#define RXp2 3
#define TXp2 1
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXp2, TXp2);
}
void loop() {
    Serial2.println("hello boss: ");
      delay(1500);
}






