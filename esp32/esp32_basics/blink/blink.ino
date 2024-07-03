uint8_t ledpin = 1;
//RX 3
//TX 1
void setup() {
  Serial.begin(9600);
  pinMode(ledpin, OUTPUT);
}


void loop() {
  digitalWrite(ledpin, HIGH);  // turn the LED on (HIGH is the voltage level)
  delay(1000);                      // wait for a second
  digitalWrite(ledpin, LOW);  // turn the LED on (HIGH is the voltage level)
  delay(1000); 
}
