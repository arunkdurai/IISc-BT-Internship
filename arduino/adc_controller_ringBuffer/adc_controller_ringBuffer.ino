#define NUM_ADC_CHANNELS 17
#define BUFFER_SIZE 100  // Adjust based on the required buffer size

const int adc_pins[NUM_ADC_CHANNELS] = {
    1, 2, 3, 4, 5, 6, 7, 8, 11, 12, 13, 14, 15, 16, 17, 18, 19
};

struct RingBuffer {
    unsigned long timestamps[BUFFER_SIZE];
    int data[BUFFER_SIZE][NUM_ADC_CHANNELS];
    int head = 0;
    int tail = 0;
    bool full = false;

    void push(unsigned long timestamp, int* readings) {
        timestamps[head] = timestamp;
        for (int i = 0; i < NUM_ADC_CHANNELS; i++) {
            data[head][i] = readings[i];
        }
        head = (head + 1) % BUFFER_SIZE;
        if (full) {
            tail = (tail + 1) % BUFFER_SIZE;
        }
        full = (head == tail);
    }

    bool isEmpty() {
        return (!full && (head == tail));
    }

    void pop() {
        if (!isEmpty()) {
            tail = (tail + 1) % BUFFER_SIZE;
            full = false;
        }
    }

    void printContents() {
        int index = tail;
        while (index != head) {
            Serial.print(timestamps[index]);
            for (int i = 0; i < NUM_ADC_CHANNELS; i++) {
                Serial.print(",");
                Serial.print(data[index][i]);
            }
            Serial.println();
            index = (index + 1) % BUFFER_SIZE;
            if (!full && index == head) break;
        }
    }
};

RingBuffer buffer;
unsigned long currentMillis;

void setup() {
    Serial.begin(115200);
    for (int i = 0; i < NUM_ADC_CHANNELS; i++) {
        pinMode(adc_pins[i], INPUT);
    }
}

void loop() {
    currentMillis = millis();

    // Collect ADC readings
    int readings[NUM_ADC_CHANNELS];
    for (int i = 0; i < NUM_ADC_CHANNELS; i++) {
        readings[i] = analogRead(adc_pins[i]);
        delay(2);
    }

    // Push data to the ring buffer
    buffer.push(currentMillis, readings);

    // Print contents of the buffer for debugging (optional)
    buffer.printContents();

    // Adjust delay for sampling rate
    delay(10);
}
