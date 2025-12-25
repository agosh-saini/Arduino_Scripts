#define DAC_PIN A0 // Define the DAC pin
#define ADC_PIN A1 // Define the pin for ADC input

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);

  // Configure the ADC pin
  pinMode(ADC_PIN, INPUT);

  // Configure built in LED
  pinMode(LED_BUILTIN, OUTPUT);

  // Prompt the user to start the process
  Serial.println("Enter '1 <voltage> <time in seconds>' to set voltage and read back.");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');

    Serial.print("Input: ");
    Serial.println(input);

    if (input.startsWith("1 ")) {
      // Parse the input to extract the voltage and time
      int space1 = input.indexOf(' ');
      int space2 = input.indexOf(' ', space1 + 1);

      float voltage = input.substring(space1 + 1, space2).toFloat();
      int duration = input.substring(space2 + 1).toInt();

      Serial.print("Voltage: ");
      Serial.print(voltage);
      Serial.print(" V | Duration: ");
      Serial.print(duration);
      Serial.println(" s");

      if (voltage >= 0 && voltage <= 5 && duration > 0) {
        Serial.println("Setting voltage and reading back...");

        // Calculate DAC output value for the desired voltage
        int dacValue = (voltage / 5) * 255; // Scale voltage (0-5V) directly to 0-255 for analogWrite
        analogWrite(DAC_PIN, dacValue);

        unsigned long startTime = millis();

        while (millis() - startTime < duration * 1000) {
          // Read the voltage on the ADC pin
          int adcValue = analogRead(ADC_PIN);
          float currentVoltage = (adcValue / 1023.0) * 5; // Assuming a 5V reference

          // Print the output voltage and the read voltage
          Serial.print("Output Voltage: ");
          Serial.print(voltage);
          Serial.print(" V | Read Voltage: ");
          Serial.print(currentVoltage);
          Serial.print(" V | Elapsed Time: ");
          Serial.print((millis() - startTime) / 1000.0, 2);
          Serial.println(" s");

          delay(500); // Delay to avoid spamming the serial monitor
        }

        // Stop the DAC output after the duration
        analogWrite(DAC_PIN, 0);
        Serial.println("Voltage set duration complete.");

        // Read back the final voltage from ADC
        int finalAdcValue = analogRead(ADC_PIN);
        float finalVoltage = (finalAdcValue / 1023.0) * 5.0;
        Serial.print("Final Voltage Read: ");
        Serial.print(finalVoltage);
        Serial.println(" V");
        Serial.println("Enter '1 <voltage> <time in seconds>' to start again.");
      } else {
        Serial.println("Invalid parameters. Ensure voltage is between 0 and 5V and time is positive.");
      }
    } else {
      Serial.println("Invalid command. Use '1 <voltage> <time in seconds>'.");
    }
  }
}