
#define injectorPin D5
#define button1 D1
#define button2 D2
#define button3 D3

bool running = false;
int presetMode = 0;

void setup() {

  pinMode(injectorPin, OUTPUT);

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.println("=== Injector Tester Ready ===");

}

void loop() {

  // Preset 1
  if (digitalRead(button1) == LOW) {
    Serial.println("Preset 1 START (25 pulse looping)");
    presetMode = 1;
    running = true;
    }

  // Preset 2
  if (digitalRead(button2) == LOW) {
    Serial.println("Preset 2 START (50 pulse looping)");
    presetMode = 2;
    running = true;
    delay(00);
  }

  // Stop / Reset
  if (digitalRead(button3) == LOW) {
    Serial.println("STOP / RESET");
    running = false;
    digitalWrite(injectorPin, LOW);
    delay(00);
  }

  // Jalankan preset jika aktif
  if (running) {

    if (presetMode == 1) {
      kedipInjektor(25, 4000);
    }

    if (presetMode == 2) {
      kedipInjektor(50, 4000);
    }

  }

}

void kedipInjektor(int jumlah, int totalWaktu) {

  int delayWaktu = totalWaktu / (jumlah * 2);

  for (int i = 0; i < jumlah; i++) {

    // cek tombol stop saat proses
    if (digitalRead(button3) == LOW) {
      Serial.println("STOP ditekan saat proses");
      running = false;
      digitalWrite(injectorPin, LOW);
      return;
    }

    Serial.print("Pulse ke: ");
    Serial.println(i + 1);

    digitalWrite(injectorPin, HIGH);
    delay(delayWaktu);

    digitalWrite(injectorPin, LOW);
    delay(delayWaktu);
  }

}
