#include <SoftwareSerial.h>
// Create a software serial object for communication with the GSM module
SoftwareSerial gsm(10, 9);  // RX, TX pins (you can change these)
void setup() {
  // Initialize the serial communications
  Serial.begin(9600);       // Serial monitor communication
  gsm.begin(9600);          // GSM module communication
  delay(1000);  // Wait for a moment
  Serial.println("Initializing GSM module...");
  gsm.println("AT");         // Check if the GSM module is responding
  delay(1000);
  gsm.println("AT+CMGF=1");   // Set SMS mode to text
  delay(1000);
  gsm.println("AT+CSCS=\"GSM\"");  // Set character set
  delay(1000);
  gsm.println("AT+CMGS=\"+919959306157\"");  // Replace with recipient's phone number
  delay(1000);
  gsm.print("Hello from Arduino!"); // The SMS text message
  delay(1000);
  gsm.write(26);  // ASCII code of CTRL+Z, to send the SMS
  delay(1000);
  Serial.println("SMS sent!");
}

void loop() {
  // Do nothing in the loop
}