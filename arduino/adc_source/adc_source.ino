// Define the GPIO pins for the 24 sources
#define NUM_SOURCES 24
const int source_pins[NUM_SOURCES] = {
    4, 5, 6, 7, 15, 16, 17, 18, 8, 3, 46, 9,
    10, 11, 12, 13, 14, 1, 2, 37, 36, 35, 0, 45
};

// Variable to store the reference start time
unsigned long start_time_ms;

void setup() {
    // Initialize Serial communication for printing
    Serial.begin(115200);
    
    // Initialize GPIO pins for each source
    for (int i = 0; i < NUM_SOURCES; i++) {
        pinMode(source_pins[i], OUTPUT); // Set pins as output
        digitalWrite(source_pins[i], LOW); // Set initial state to OFF
    }

    // Capture the reference start time in milliseconds
    start_time_ms = millis();
}

void print_time_and_source(int source_number) {
    // Calculate elapsed time in milliseconds
    unsigned long elapsed_time_ms = millis() - start_time_ms; 
    Serial.print(elapsed_time_ms);
    Serial.print(",");
    Serial.println(source_number); // Print the time and source number
}

void loop() {
    // Turn on each source one by one, print time and source, then turn off immediately
    for (int i = 0; i < NUM_SOURCES; i++) {
        digitalWrite(source_pins[i], HIGH); // Turn on the source (LED)
        print_time_and_source(i + 1);       // Print the time and source number
        digitalWrite(source_pins[i], LOW);  // Turn off the source (LED)
        //delay(100);                         // Delay 100 ms before turning on the next source
    }

    // Turn off all sources and print the "all off" state (Source 25)
    for (int i = 0; i < NUM_SOURCES; i++) {
        digitalWrite(source_pins[i], LOW);  // Turn off all sources
    }
    print_time_and_source(NUM_SOURCES + 1); // Print for source 25 (all off state)
}
