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

// ADC characteristics
#define ADC_RESOLUTION 4095 // 12-bit ADC resolution
#define REF_VOLTAGE 3.3     // Reference voltage (V)

// Wavelength array
const char* wavelengths[6] = {"670 nm", "740 nm", "770 nm", "810 nm", "850 nm", "950 nm"};
int sourcePins[6] = {SOURCE_670, SOURCE_740, SOURCE_770, SOURCE_810, SOURCE_850, SOURCE_950};
unsigned long measurements[6]; // Array to store voltage measurements in millivolts

void setup() {
  // Initialize source pins as outputs
  for (int i = 0; i < 6; i++) {
    pinMode(sourcePins[i], OUTPUT);
  }

  // Initialize detector pin as input
  pinMode(DETECTOR_PIN, INPUT);

  // Ensure all sources are off initially
  turnOffAllSources();

  Serial.begin(115200); // Start serial communication for debugging
}

// Function to measure a specific source and return its voltage in millivolts
unsigned long measureSource(int sourcePin, bool is740 = false) {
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

  // Convert ADC value to voltage in millivolts
  unsigned long voltage = (detectorValue * REF_VOLTAGE) / ADC_RESOLUTION * 1000; // Convert to millivolts

  delay(MEASURE_DELAY); // Keep the source ON for measurement

  // Turn off the source
  if (is740) {
    digitalWrite(sourcePin, LOW); // Special case: 740 nm is OFF when LOW
  } else {
    digitalWrite(sourcePin, HIGH); // Common anodes are OFF when HIGH
  }

  delay(TURN_OFF_DELAY); // Wait before switching to the next source

  return voltage; // Return the measured voltage in millivolts
}

void loop() {
  // Print the start time
  unsigned long startTime = millis();
  
  // Measure each source and store the voltage in millivolts
  for (int i = 0; i < 6; i++) {
    measurements[i] = measureSource(sourcePins[i], (i == 1)); // Special case for 740 nm
  }

  // Print the start time and data in millivolts separated by commas
  Serial.print(startTime);
  Serial.print(", ");
  for (int i = 0; i < 6; i++) {
    Serial.print(measurements[i]); // Print voltage in millivolts
    if (i < 5) Serial.print(", ");
  }
  Serial.println();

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
