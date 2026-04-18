HardwareSerial printer(2);

void setup() {
  Serial.begin(115200);
  printer.begin(115200, SERIAL_8N1, 16, 17);

  delay(3000);

  Serial.println("Ready. Type command:");
}

void loop() {

  // Send from Serial Monitor → SKR
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    printer.print(cmd);
    printer.print("\r\n");

    Serial.print("Sent: ");
    Serial.println(cmd);
  }

  // Read SKR response → Serial Monitor
  while (printer.available()) {
    Serial.write(printer.read());
  }
}