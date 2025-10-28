#include <PDM.h>

// Buffer to read samples into
short sampleBuffer[256];
volatile int samplesRead;

void setup() {
  Serial.begin(9600);
  while (!Serial);
  
  // Configure the data receive callback
  PDM.onReceive(onPDMdata);
  
  // Initialize PDM with one channel (mono) at 16 kHz
  if (!PDM.begin(1, 16000)) {
    Serial.println("Failed to start PDM!");
    while (1);
  }
}

void loop() {
  if (samplesRead) {
    // Calculate RMS (root mean square) for sound level
    long sum = 0;
    for (int i = 0; i < samplesRead; i++) {
      sum += (long)sampleBuffer[i] * sampleBuffer[i];
    }
    int rms = sqrt(sum / samplesRead);
    
    // Output to serial
    Serial.println(rms);
    
    samplesRead = 0;
  }
}

void onPDMdata() {
  int bytesAvailable = PDM.available();
  PDM.read(sampleBuffer, bytesAvailable);
  samplesRead = bytesAvailable / 2; // 16-bit, 2 bytes per sample
}

