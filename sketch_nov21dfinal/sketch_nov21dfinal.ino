#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// Choose two Arduino pins to use for software serial
int RXPin = 4;
int TXPin = 3;
SoftwareSerial gsm(10, 11);
int GPSBaud = 9600;
double b;
double c;
const int trigPin = 7;
const int echoPin = 6;
long duration;
int distance;
// Create a TinyGPS++ object
TinyGPSPlus gps;

// Create a software serial port called "gpsSerial"
SoftwareSerial gpsSerial(RXPin, TXPin);

void setup()
{
  // Start the Arduino hardware serial port at 9600 baud
  Serial.begin(9600);
  gsm.begin(9600); 
  // Start the software serial port at the GPS's default baud
  gpsSerial.begin(GPSBaud);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

}

void loop()
{
  // This sketch displays information every time a new sentence is correctly encoded.
  while (gpsSerial.available() > 0)
    if (gps.encode(gpsSerial.read()))
      displayInfo();

  // If 5000 milliseconds pass and there are no characters coming in
  // over the software serial port, show a "No GPS detected" error
  if (millis() > 5000 && gps.charsProcessed() < 10)
  {
    Serial.println("No GPS detected");
    while(true);
  }
}

void displayInfo()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Trigger the sensor by sending a HIGH pulse for 10 microseconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin, which returns the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);

  // Calculate the distance in cm (speed of sound is 34300 cm/s)
  distance = duration * 0.034 / 2;

  // Print the distance to the Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println("cm");

  // Check if distance is less than the threshold (e.g., 20 cm)
  if (distance < 20) {
    Serial.println("Alert! Object is too close!");
  
  if (gps.location.isValid())
  {
    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);
    b=gps.location.lat();
    c=gps.location.lng();
  Serial.print(b);
  Serial.print(c);
  Serial.println("Initializing GSM module...");
  gsm.println("AT");         // Check if the GSM module is responding
  delay(1000);
  gsm.println("AT+CMGF=1");   // Set SMS mode to text
  delay(1000);
  gsm.println("AT+CSCS=\"GSM\"");  // Set character set
  delay(1000);
  gsm.println("AT+CMGS=\"+919959306157\"");  // Replace with recipient's phone number
  delay(1000);
  gsm.print("i am from GSM");
  delay(1000);
  gsm.print("latitude:");
  gsm.print(b);
  delay(1000);
  gsm.print("longitude:");
  gsm.print(c); // The SMS text message
  delay(1000);
  gsm.write(26);  // ASCII code of CTRL+Z, to send the SMS
  delay(1000);
  Serial.println("SMS sent!");
    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);
  }}
  else
  {
    Serial.println("Location: Not Available");
  }
  Serial.println();
  delay(1000);
}