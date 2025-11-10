// --- Pin Definitions ---
int pirPin = 2;        // PIR sensor output pin
int ledPin = 9;        // LED connected to digital pin 9
int tempPin = A0;      // TMP36 connected to analog pin A0

// --- Variables ---
int motionDetected = 0;
float temperatureC = 0;

void setup() {
  pinMode(pirPin, INPUT);    // PIR sensor input
  pinMode(ledPin, OUTPUT);   // LED output
  Serial.begin(9600);        // Serial monitor for readings
}

void loop() {
  // Read PIR sensor
  motionDetected = digitalRead(pirPin);

  // Read TMP36 temperature sensor
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * (5.0 / 1024.0);   // Convert analog value to voltage
  temperatureC = (voltage - 0.5) * 100.0;         // Convert voltage to Celsius

  // Display readings on Serial Monitor
  Serial.print("Motion: ");
  Serial.print(motionDetected);
  Serial.print(" | Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  // --- LED Control Logic ---
  if (motionDetected == HIGH) {
    // Object detected -> Keep LED ON continuously while object is present
    digitalWrite(ledPin, HIGH);
    Serial.println("Object Detected - LED ON");
  }
  else if (temperatureC < 30.0) {
    // High temperature condition -> Turn ON LED
    digitalWrite(ledPin, HIGH);
    Serial.println("High Temperature - LED ON");
  }
  else {
    // No motion and temperature normal -> LED OFF
    digitalWrite(ledPin, LOW);
    Serial.println("No Object / Normal Temp - LED OFF");
  }

  delay(200);  // Short delay for sensor stability
}


