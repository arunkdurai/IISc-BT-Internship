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
#define TURN_ON_DELAY 2    // Delay before turning on (ms)
#define MEASURE_DELAY 10   // Time to keep the source on for measurement (ms)
#define TURN_OFF_DELAY 2   // Delay after turning off (ms)
#define NUM_READINGS 10    // Number of readings per wavelength

// Reference voltage for ADC (3.3V for ESP32)
#define VREF 3300  // 3.3V in millivolts (for mV output)

// Matrix to store readings (6 wavelengths, NUM_READINGS rows)
unsigned long readings[6][NUM_READINGS];

// Function to print current timestamp
unsigned long getTime() {
  return millis();  // Get the current time in milliseconds
}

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

// Function to measure a specific source and store readings
void measureSource(int sourcePin, const char* sourceName, int sourceIndex, bool is740 = false) {
  turnOffAllSources(); // Ensure all sources are off
  delay(TURN_OFF_DELAY);

  // Turn on the specific source
  if (is740) {
    digitalWrite(sourcePin, HIGH); // Special case: 740 nm is ON when HIGH
  } else {
    digitalWrite(sourcePin, LOW); // Common anodes are ON when LOW
  }

  delay(TURN_ON_DELAY); // Wait for the source to stabilize
  unsigned long startTime = getTime();  // Record the start time

  // Print the start time and the measured values separated by commas
  Serial.print(startTime);
  Serial.print(", ");

  // Take multiple readings while the source is on
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[sourceIndex][i] = analogRead(DETECTOR_PIN);  // Read value from the detector
    unsigned long voltage = (readings[sourceIndex][i] * VREF) / 4095;  // Convert ADC value to millivolts
    Serial.print(voltage);  // Print each voltage value in mV
    if (i < NUM_READINGS - 1) {
      Serial.print(", ");  // Separate values with commas
    }
    delay(MEASURE_DELAY / NUM_READINGS); // Delay between readings to distribute time evenly
  }
  Serial.println();  // Move to the next line after printing all readings

  // Turn off the source
  if (is740) {
    digitalWrite(sourcePin, LOW); // Special case: 740 nm is OFF when LOW
  } else {
    digitalWrite(sourcePin, HIGH); // Common anodes are OFF when HIGH
  }

  //delay(TURN_OFF_DELAY); // Wait before switching to the next source
}

void loop() {
  // Measure each source one by one
  measureSource(SOURCE_670, "670 nm", 0);
  measureSource(SOURCE_740, "740 nm", 1, true); // Special case for 740 nm
  measureSource(SOURCE_770, "770 nm", 2);
  measureSource(SOURCE_810, "810 nm", 3);
  measureSource(SOURCE_850, "850 nm", 4);
  measureSource(SOURCE_950, "950 nm", 5);

  //delay(1000); // Wait for 1 second before the next measurement cycle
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
