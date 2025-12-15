// Define pins for the ultrasonic sensor
const int trigPin = 11;
const int echoPin = 12;

// Define variables for duration and distance
long duration;
int distance;

void setup() {
  // Initialize the serial monitor
  Serial.begin(9600);

  // Set the trigPin as OUTPUT and echoPin as INPUT
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Clear the trigPin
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
  Serial.println(" cm");

  // Check if distance is less than the threshold (e.g., 20 cm)
  if (distance < 20) {
    Serial.println("Alert! Object is too close!");
  }

  // Small delay between measurements
  delay(500);
}