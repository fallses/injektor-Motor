#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define injectorPin D5
#define pumpPin     D6
#define button1     D4
#define button2     D3
#define button3     D2

bool running = false;
int presetMode = 0;
int tahanMs = 0;

int preset1_durasi = 4;   int preset1_pulse = 25;
int preset2_durasi = 4;   int preset2_pulse = 50;
int preset3_durasi = 4;   int preset3_pulse = 75;

const char* ssid     = "InjectorTester";
const char* password = "bisma123";

ESP8266WebServer server(80);

String buatHalaman() {
  String statusTeks = running ? ("Preset " + String(presetMode) + " sedang berjalan...") : "Standby";
  String warna      = running ? "#f59e0b" : "#10b981";

  String html = R"rawhtml(
<!DOCTYPE html><html lang='id'><head>
<meta charset='UTF-8'>
<meta name='viewport' content='width=device-width, initial-scale=1.0'>
<title>Injector Tester</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body { font-family: 'Segoe UI', sans-serif; background: #0f172a; color: #e2e8f0; min-height: 100vh; padding: 20px; }
  h1 { text-align: center; font-size: 22px; font-weight: 600; color: #38bdf8; margin-bottom: 6px; letter-spacing: 1px; }
  .subtitle { text-align: center; font-size: 13px; color: #64748b; margin-bottom: 20px; }

  .status-box { background: #1e293b; border-radius: 12px; padding: 14px; text-align: center; margin-bottom: 16px; border: 1px solid #334155; }
  .status-label { font-size: 12px; color: #64748b; margin-bottom: 4px; }
  .status-val { font-size: 16px; font-weight: 600; }
  .dot { display: inline-block; width: 8px; height: 8px; border-radius: 50%; margin-right: 6px; }

  .preset-grid { display: flex; gap: 10px; margin-bottom: 16px; }
  .btn-preset { flex: 1; padding: 14px 6px; border: none; border-radius: 12px; font-size: 14px; font-weight: 600; cursor: pointer; transition: opacity .2s, transform .1s; letter-spacing: 0.3px; }
  .btn-preset:active { opacity: 0.8; transform: scale(0.97); }
  .btn-p1 { background: #0ea5e9; color: #fff; }
  .btn-p2 { background: #8b5cf6; color: #fff; }
  .btn-p3 { background: #f59e0b; color: #fff; }
  .btn-preset.aktif { box-shadow: 0 0 0 3px #fff3, 0 0 16px 2px currentColor; }

  .btn-stop { width: 100%; padding: 13px; border: none; border-radius: 12px; background: #ef4444; color: #fff; font-size: 14px; font-weight: 600; cursor: pointer; margin-bottom: 20px; letter-spacing: 0.3px; }
  .btn-stop:active { opacity: 0.8; }
  .btn-stop:disabled { background: #334155; color: #64748b; cursor: not-allowed; }

  .divider { font-size: 11px; color: #475569; text-align: center; margin-bottom: 14px; display: flex; align-items: center; gap: 10px; }
  .divider::before, .divider::after { content: ''; flex: 1; height: 1px; background: #334155; }

  .card { background: #1e293b; border-radius: 14px; padding: 18px; margin-bottom: 14px; border: 1px solid #334155; }
  .card-title { font-size: 14px; font-weight: 600; color: #38bdf8; margin-bottom: 14px; display: flex; align-items: center; gap: 8px; }
  .badge { color: #fff; border-radius: 6px; padding: 2px 8px; font-size: 11px; }
  .b1 { background: #0ea5e9; } .b2 { background: #8b5cf6; } .b3 { background: #f59e0b; }
  .row { display: flex; gap: 12px; }
  .field { flex: 1; }
  label { font-size: 12px; color: #94a3b8; display: block; margin-bottom: 6px; }
  input[type=number] { width: 100%; background: #0f172a; border: 1px solid #334155; border-radius: 8px; padding: 10px 12px; color: #e2e8f0; font-size: 15px; outline: none; transition: border .2s; }
  input[type=number]:focus { border-color: #38bdf8; }
  .hint { font-size: 11px; color: #475569; margin-top: 5px; }
  .btn-simpan { width: 100%; margin-top: 20px; background: linear-gradient(135deg, #0ea5e9, #6366f1); border: none; border-radius: 10px; padding: 14px; color: #fff; font-size: 15px; font-weight: 600; cursor: pointer; }
  .btn-simpan:active { opacity: 0.85; }
  .footer { text-align: center; font-size: 11px; color: #334155; margin-top: 20px; }
  .notif { display:none; background:#10b981; color:#fff; text-align:center; padding:10px; border-radius:10px; margin-bottom:14px; font-size:13px; font-weight:600; }
</style>
</head><body>

<h1>⚙ Injector Tester</h1>
<p class='subtitle'>Wemos D1 Mini — Panel Kontrol</p>

<div class='status-box'>
  <div class='status-label'>Status</div>
  <div class='status-val'>
    <span class='dot' style='background:)rawhtml";

  html += warna + "'></span>" + statusTeks;
  html += R"rawhtml(
  </div>
</div>

<div class='preset-grid'>
)rawhtml";

  // Tombol preset dengan highlight jika aktif
  String aktif1 = (running && presetMode == 1) ? " aktif" : "";
  String aktif2 = (running && presetMode == 2) ? " aktif" : "";
  String aktif3 = (running && presetMode == 3) ? " aktif" : "";

  html += "<form method='POST' action='/jalankan' style='flex:1'><button class='btn-preset btn-p1" + aktif1 + "' name='preset' value='1'>▶ Preset 1<br><small style='font-weight:400;font-size:11px'>" + String(preset1_durasi) + "s / " + String(preset1_pulse) + " pulse</small></button></form>";
  html += "<form method='POST' action='/jalankan' style='flex:1'><button class='btn-preset btn-p2" + aktif2 + "' name='preset' value='2'>▶ Preset 2<br><small style='font-weight:400;font-size:11px'>" + String(preset2_durasi) + "s / " + String(preset2_pulse) + " pulse</small></button></form>";
  html += "<form method='POST' action='/jalankan' style='flex:1'><button class='btn-preset btn-p3" + aktif3 + "' name='preset' value='3'>▶ Preset 3<br><small style='font-weight:400;font-size:11px'>" + String(preset3_durasi) + "s / " + String(preset3_pulse) + " pulse</small></button></form>";

  html += R"rawhtml(
</div>

<form method='POST' action='/stop'>
)rawhtml";

  html += running ? "<button class='btn-stop'>⏹ Stop</button>" : "<button class='btn-stop' disabled>⏹ Stop</button>";

  html += R"rawhtml(
</form>

<div class='divider'>Pengaturan Preset</div>

<div id='notif' class='notif'>✓ Preset berhasil disimpan!</div>

<form method='POST' action='/simpan'>
)rawhtml";

  String badgeClass[3] = {"b1", "b2", "b3"};
  int durasi[3]  = {preset1_durasi, preset2_durasi, preset3_durasi};
  int pulse[3]   = {preset1_pulse,  preset2_pulse,  preset3_pulse};

  for (int i = 1; i <= 3; i++) {
    html += "<div class='card'>";
    html += "<div class='card-title'><span class='badge " + badgeClass[i-1] + "'>P" + String(i) + "</span> Preset " + String(i) + "</div>";
    html += "<div class='row'>";
    html += "<div class='field'><label>Durasi (detik)</label>";
    html += "<input type='number' name='p" + String(i) + "_durasi' value='" + String(durasi[i-1]) + "' min='1' max='60'>";
    html += "<div class='hint'>Durasi total siklus</div></div>";
    html += "<div class='field'><label>Jumlah Pulse</label>";
    html += "<input type='number' name='p" + String(i) + "_pulse' value='" + String(pulse[i-1]) + "' min='1' max='500'>";
    html += "<div class='hint'>Berapa kali menyala</div></div>";
    html += "</div></div>";
  }

  html += R"rawhtml(
  <button type='submit' class='btn-simpan'>💾 Simpan Semua Preset</button>
</form>
<div class='footer'>192.168.4.1 — InjectorTester</div>

<script>
  if (window.location.search.includes('saved=1')) {
    var n = document.getElementById('notif');
    n.style.display = 'block';
    setTimeout(function(){ n.style.display = 'none'; }, 3000);
  }
</script>
</body></html>
)rawhtml";

  return html;
}

// ===================== HANDLER =====================
void handleRoot() {
  server.send(200, "text/html", buatHalaman());
}

void handleSimpan() {
  if (server.hasArg("p1_durasi")) preset1_durasi = server.arg("p1_durasi").toInt();
  if (server.hasArg("p1_pulse"))  preset1_pulse  = server.arg("p1_pulse").toInt();
  if (server.hasArg("p2_durasi")) preset2_durasi = server.arg("p2_durasi").toInt();
  if (server.hasArg("p2_pulse"))  preset2_pulse  = server.arg("p2_pulse").toInt();
  if (server.hasArg("p3_durasi")) preset3_durasi = server.arg("p3_durasi").toInt();
  if (server.hasArg("p3_pulse"))  preset3_pulse  = server.arg("p3_pulse").toInt();

  Serial.println("--- Preset diupdate via WiFi ---");
  server.sendHeader("Location", "/?saved=1");
  server.send(303);
}

void handleJalankan() {
  if (server.hasArg("preset") && !running) {
    int p = server.arg("preset").toInt();
    if (p >= 1 && p <= 3) {
      presetMode = p;
      Serial.print("START via Web: Preset "); Serial.println(p);

      // Nyalakan pompa dulu
      Serial.println("Pompa menyala...");
      digitalWrite(pumpPin, HIGH);
      delay(2000);

      running = true;
      Serial.print("Preset "); Serial.print(p); Serial.println(" START");
    }
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleStop() {
  if (running) {
    running = false;
    digitalWrite(injectorPin, LOW);
    digitalWrite(pumpPin, LOW);
    Serial.println("STOP via Web");
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

// ===================== SETUP =====================
void setup() {
  pinMode(injectorPin, OUTPUT);
  pinMode(pumpPin, OUTPUT);
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);

  digitalWrite(injectorPin, LOW);
  digitalWrite(pumpPin, LOW);

  Serial.begin(115200);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP: "); Serial.println(WiFi.softAPIP());

  server.on("/",        handleRoot);
  server.on("/simpan",  HTTP_POST, handleSimpan);
  server.on("/jalankan", HTTP_POST, handleJalankan);
  server.on("/stop",    HTTP_POST, handleStop);
  server.begin();

  Serial.println("=== Injector Tester Ready ===");
}

// ===================== FUNGSI INJEKTOR =====================
void tungguLepas(int pin) {
  while (digitalRead(pin) == LOW) delay(50);
  delay(100);
}

bool cekStop(int stopButton) {
  if (digitalRead(stopButton) == LOW) {
    tahanMs += 50;
    if (tahanMs >= 3000) {
      tahanMs = 0;
      Serial.println("Long press 3 detik -> STOP");
      tungguLepas(stopButton);
      return true;
    }
  } else {
    tahanMs = 0;
  }
  return false;
}

bool safeDelay(int ms, int stopButton) {
  int elapsed = 0;
  while (elapsed < ms) {
    delay(50);
    elapsed += 50;
    server.handleClient();
    if (cekStop(stopButton)) return true;
  }
  return false;
}

void mulaiPreset(int preset) {
  int stopBtn = (preset == 1) ? button1 : (preset == 2) ? button2 : button3;
  tahanMs = 0;
  tungguLepas(stopBtn);

  Serial.println("Pompa menyala...");
  digitalWrite(pumpPin, HIGH);

  if (safeDelay(2000, stopBtn)) {
    digitalWrite(pumpPin, LOW);
    return;
  }

  Serial.print("Preset "); Serial.print(preset); Serial.println(" START");
  presetMode = preset;
  running = true;
}

void kedipInjektor(int jumlah, int totalWaktu, int stopButton) {
  int delayWaktu = totalWaktu / (jumlah * 2);

  for (int i = 0; i < jumlah; i++) {
    digitalWrite(injectorPin, HIGH);
    if (safeDelay(delayWaktu, stopButton)) {
      digitalWrite(injectorPin, LOW);
      digitalWrite(pumpPin, LOW);
      running = false;
      return;
    }

    digitalWrite(injectorPin, LOW);
    if (safeDelay(delayWaktu, stopButton)) {
      digitalWrite(pumpPin, LOW);
      running = false;
      return;
    }

    Serial.print("Pulse ke: "); Serial.println(i + 1);
  }
}

// ===================== LOOP =====================
void loop() {
  server.handleClient();

  if (digitalRead(button1) == LOW && !running) { delay(50); mulaiPreset(1); }
  if (digitalRead(button2) == LOW && !running) { delay(50); mulaiPreset(2); }
  if (digitalRead(button3) == LOW && !running) { delay(50); mulaiPreset(3); }

  if (running) {
    int stopBtn = (presetMode == 1) ? button1 : (presetMode == 2) ? button2 : button3;
    if (presetMode == 1) kedipInjektor(preset1_pulse, preset1_durasi * 1000, stopBtn);
    if (presetMode == 2) kedipInjektor(preset2_pulse, preset2_durasi * 1000, stopBtn);
    if (presetMode == 3) kedipInjektor(preset3_pulse, preset3_durasi * 1000, stopBtn);
  }
}
