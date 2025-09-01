// Define pin numbers for each source
#define SOURCE_670 32
#define SOURCE_740 33
#define SOURCE_770 25
#define SOURCE_810 26
#define SOURCE_850 27
#define SOURCE_950 14

// Define pin for detector (ADC pin)
#define DETECTOR_PIN 35 // ADC1_CHANNEL_0 on ESP32

// Timing configuration
#define TURN_ON_DELAY 5    // Delay before turning on (ms)
#define MEASURE_DELAY 10   // Time to keep the source on for measurement (ms)
#define TURN_OFF_DELAY 5   // Delay after turning off (ms)

void setup() {
  // Initialize source pins as outputs
  pinMode(SOURCE_670, OUTPUT);
  pinMode(SOURCE_740, OUTPUT);
  pinMode(SOURCE_770, OUTPUT);
  pinMode(SOURCE_810, OUTPUT);
  pinMode(SOURCE_850, OUTPUT);
  pinMode(SOURCE_950, OUTPUT);

  // Initialize detector pin as input
  pinMode(DETECTOR_PIN, INPUT);

  // Ensure all sources are off initially
  turnOffAllSources();

  Serial.begin(115200); // Start serial communication for debugging
}

// Function to measure a specific source
void measureSource(int sourcePin, const char* sourceName, bool is740 = false) {
  turnOffAllSources(); // Ensure all sources are off
  delay(TURN_OFF_DELAY);

  // Turn on the specific source
  if (is740) {
    digitalWrite(sourcePin, HIGH); // Special case: 740 nm is ON when HIGH
  } else {
    digitalWrite(sourcePin, LOW); // Common anodes are ON when LOW
  }

  delay(TURN_ON_DELAY); // Wait for the source to stabilize

  // Read value from the detector
  int detectorValue = analogRead(DETECTOR_PIN);

  // Print the measured value
  Serial.print("Source ");
  Serial.print(sourceName);
  Serial.print(": ");
  Serial.println(detectorValue);

  delay(MEASURE_DELAY); // Keep the source ON for measurement

  // Turn off the source
  if (is740) {
    digitalWrite(sourcePin, LOW); // Special case: 740 nm is OFF when LOW
  } else {
    digitalWrite(sourcePin, HIGH); // Common anodes are OFF when HIGH
  }

  delay(TURN_OFF_DELAY); // Wait before switching to the next source
}

void loop() {
  // Measure each source one by one
  measureSource(SOURCE_670, "670 nm");
  measureSource(SOURCE_740, "740 nm", true); // Special case for 740 nm
  measureSource(SOURCE_770, "770 nm");
  measureSource(SOURCE_810, "810 nm");
  measureSource(SOURCE_850, "850 nm");
  measureSource(SOURCE_950, "950 nm");

  delay(1000); // Wait for 1 second before the next measurement cycle
}

// Function to turn off all sources
void turnOffAllSources() {
  digitalWrite(SOURCE_670, HIGH);
  digitalWrite(SOURCE_740, LOW); // Special case for 740 nm (grounded when ON)
  digitalWrite(SOURCE_770, HIGH);
  digitalWrite(SOURCE_810, HIGH);
  digitalWrite(SOURCE_850, HIGH);
  digitalWrite(SOURCE_950, HIGH);
}
