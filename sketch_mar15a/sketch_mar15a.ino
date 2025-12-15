#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// Choose two Arduino pins to use for software serial
int RXPin = 4;
int TXPin = 3;
SoftwareSerial gsm(10, 11);
int GPSBaud = 9600;
double b;
double c;
const int trigPin = 9;
const int echoPin = 10;
const int vibrationPin = 8; // Digital pin for vibration sensor D0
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
  gpsSerial.begin(GPSBaud); // Start the software serial port at the GPS's default baud
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(vibrationPin, INPUT); // Set vibration sensor pin as input
}

void loop()
{
  // Handle GPS data
  while (gpsSerial.available() > 0)
    if (gps.encode(gpsSerial.read()))
      displayInfo();

  // Check for "No GPS detected" error
  if (millis() > 5000 && gps.charsProcessed() < 10)
  {
    Serial.println("No GPS detected");
    while(true);
  }

  // Read vibration sensor data
  if (digitalRead(vibrationPin) == HIGH) // Detect if vibration occurs
  {
    Serial.println("Vibration detected!");
    sendAlert();
  }
}

void displayInfo()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Trigger ultrasonic sensor
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echoPin
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println("cm");

  // Check distance threshold
  if (distance < 20)
  {
    Serial.println("Alert! Object is too close!");
    sendAlert();
  }
}

void sendAlert()
{
  if (gps.location.isValid())
  {
    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);
    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    b = gps.location.lat();
    c = gps.location.lng();

    Serial.println("Initializing GSM module...");
    gsm.println("AT");         // Check if GSM module is responding
    delay(1000);
    gsm.println("AT+CMGF=1");   // Set SMS mode to text
    delay(1000);
    gsm.println("AT+CSCS=\"GSM\"");  // Set character set
    delay(1000);
    gsm.println("AT+CMGS=\"+919959306157\"");  // Replace with recipient's phone number
    delay(1000);
    gsm.print("Alert! Vibration or proximity detected.");
    gsm.print(" Latitude: ");
    gsm.print(b);
    gsm.print(" Longitude: ");
    gsm.print(c); // SMS message content
    delay(1000);
    gsm.write(26);  // ASCII code for CTRL+Z to send the SMS
    delay(1000);
    Serial.println("SMS sent!");
  }
  else
  {
    Serial.println("GPS location not available.");
  }
}
