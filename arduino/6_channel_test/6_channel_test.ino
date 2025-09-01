// Define pin for the specific source to test
#define TEST_SOURCE_PIN 32 // Replace with the pin number of the source you are testing
#define DETECTOR_PIN 35    // ADC1_CHANNEL_0 on ESP32

// Timing configuration
#define TURN_ON_DELAY 5    // Delay before turning on (ms)
#define MEASURE_TIME 100 // Time to measure (ms)
#define TURN_OFF_DELAY 5   // Delay after turning off (ms)

#define VREF 3300          // Reference voltage in millivolts (3.3V)
#define ADC_RESOLUTION 4095 // 12-bit ADC resolution (0 to 4095)

const char* TEST_SOURCE_NAME = "950"; // Replace with the name of the wavelength you are testing

void setup() {
  // Initialize the source pin as output
  pinMode(TEST_SOURCE_PIN, OUTPUT);

  // Initialize the detector pin as input
  pinMode(DETECTOR_PIN, INPUT);

  // Ensure the source is off initially
  turnOffSource();

  Serial.begin(115200); // Start serial communication for debugging
}

// Function to measure the test source
void measureTestSource() {
  turnOffSource(); // Ensure the source is off
  delay(TURN_OFF_DELAY);

  // Turn on the test source
  digitalWrite(TEST_SOURCE_PIN, HIGH); // Assuming common anode, ON when LOW
  delay(TURN_ON_DELAY); // Wait for the source to stabilize

  unsigned long startTime = millis();

  // Measure for the specified time
  //Serial.println("Measurement started:");
  while (millis() - startTime < MEASURE_TIME) {
    unsigned long detectorValue = analogRead(DETECTOR_PIN); // Read ADC value
    unsigned long voltage = (detectorValue * VREF) / ADC_RESOLUTION; // Convert to millivolts

    unsigned long elapsedTime = millis() - startTime; // Elapsed time in milliseconds

    // Print measurement data
    Serial.print(elapsedTime);
    Serial.print(",");
    //Serial.print(TEST_SOURCE_NAME);
    //Serial.print(",");
    Serial.println(detectorValue); // Voltage in millivolts
    //Serial.println(" mV");

    delay(100); // Small delay between readings (adjust as needed)
  }

  turnOffSource(); // Turn off the source after measurement
  delay(TURN_OFF_DELAY);
}

// Function to turn off the test source
void turnOffSource() {
  digitalWrite(TEST_SOURCE_PIN, LOW); // Assuming common anode, OFF when HIGH
}

void loop() {
  measureTestSource(); // Measure the test source

  // Optional delay between measurement cycles
  //delay(1000); // Adjust as needed for testing
}
