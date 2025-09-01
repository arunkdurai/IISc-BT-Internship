// Define pin numbers for each source
#define SOURCE_670 32
#define SOURCE_740 33
#define SOURCE_770 24
#define SOURCE_810 26
#define SOURCE_850 28
#define SOURCE_950 31

// Define pin for detector (ADC pin)
#define DETECTOR_PIN A0 // Use analog input A0 on Mega

// Timing configuration
#define TURN_ON_DELAY 5     // Delay before turning on (ms)
#define MEASURE_TIME 10000  // Time to measure for each source (ms)
#define TURN_OFF_DELAY 5    // Delay after turning off (ms)

#define VREF 5000           // Reference voltage in millivolts (5V on Arduino Mega)
#define ADC_RESOLUTION 1023 // 10-bit ADC resolution (0 to 1023)

unsigned long globalStartTime;  // To track the time since the start of the program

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
  globalStartTime = millis(); // Record the start time of the program
}

// Function to measure baseline with all sources off
void measureBaseline() {
  turnOffAllSources(); // Ensure all sources are off
  delay(TURN_OFF_DELAY); // Wait for stabilization

  unsigned long startTime = millis();
  //Serial.println("Baseline measurement:");

  // Measure for 10 seconds
  while (millis() - startTime < MEASURE_TIME) {
    unsigned int detectorValue = analogRead(DETECTOR_PIN);
    unsigned long voltage = (detectorValue * VREF) / ADC_RESOLUTION;

    unsigned long currentTime = millis() - globalStartTime;
    Serial.print(currentTime);
    Serial.print(",Baseline,");
    Serial.println(detectorValue); // Print voltage in millivolts
  }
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

  unsigned long startTime = millis();

  // Measure for 10 seconds
  while (millis() - startTime < MEASURE_TIME) {
    unsigned int detectorValue = analogRead(DETECTOR_PIN);
    unsigned long voltage = (detectorValue * VREF) / ADC_RESOLUTION;

    unsigned long currentTime = millis() - globalStartTime;
    Serial.print(currentTime);
    Serial.print(",");
    Serial.print(sourceName);
    Serial.print(",");
    Serial.println(detectorValue); // Print voltage in millivolts
  }

  // Turn off the source after measurement
  if (is740) {
    digitalWrite(sourcePin, LOW); // Special case: 740 nm is OFF when LOW
  } else {
    digitalWrite(sourcePin, HIGH); // Common anodes are OFF when HIGH
  }
}

// Main loop
void loop() {
  measureBaseline();          // Measure baseline with all sources off
  measureSource(SOURCE_670, "670 nm");
  measureSource(SOURCE_740, "740 nm", true);
  measureSource(SOURCE_770, "770 nm");
  measureSource(SOURCE_810, "810 nm");
  measureSource(SOURCE_850, "850 nm");
  measureSource(SOURCE_950, "950 nm");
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
