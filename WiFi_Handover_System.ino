#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const char* BS1_BeamA = "Aarjav OnePlus 11";
const char* BS1_BeamB = "Archis iPhone";
const char* BS2_BeamA = "SRMIST";

String currentBS = "None";
String currentBeam = "None";
int currentRSSI = -999;

void displayStatus(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(line2.substring(0, 16));
}

void setup() {
  Wire.begin(4, 5);
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(1000);
  displayStatus("Handover System", "Starting...");
  delay(2000);
}

void loop() {
  displayStatus("Scanning...", "Please wait");

  int n = WiFi.scanNetworks();

  int rssi_bs1a = -999;
  int rssi_bs1b = -999;
  int rssi_bs2a = -999;

  for (int i = 0; i < n; i++) {
    String foundSSID = WiFi.SSID(i);
    int foundRSSI = WiFi.RSSI(i);

    Serial.print("Found: [");
    Serial.print(foundSSID);
    Serial.print("] RSSI: ");
    Serial.println(foundRSSI);

    if (foundSSID == BS1_BeamA) rssi_bs1a = foundRSSI;
    if (foundSSID == BS1_BeamB) rssi_bs1b = foundRSSI;
    if (foundSSID == BS2_BeamA) rssi_bs2a = foundRSSI;
  }

  Serial.println("=== Results ===");
  Serial.print("BS1 BeamA: "); Serial.println(rssi_bs1a);
  Serial.print("BS1 BeamB: "); Serial.println(rssi_bs1b);
  Serial.print("BS2 BeamA: "); Serial.println(rssi_bs2a);

  // Best beam per BS
  int best_bs1 = max(rssi_bs1a, rssi_bs1b);
  String best_bs1_beam = (rssi_bs1a >= rssi_bs1b) ? "BmA" : "BmB";
  String best_bs1_ssid = (rssi_bs1a >= rssi_bs1b) ? String(BS1_BeamA) : String(BS1_BeamB);
  int best_bs2 = rssi_bs2a;
  int hysteresis = 5;

  // Level 1 — Beam switching within BS1
  if (currentBS == "BS1") {
    if (rssi_bs1b > rssi_bs1a + hysteresis && currentBeam == "BmA") {
      currentBeam = "BmB";
      currentRSSI = rssi_bs1b;
      displayStatus("Beam Switch!", String(BS1_BeamB).substring(0, 16));
      delay(1500);
    } else if (rssi_bs1a > rssi_bs1b + hysteresis && currentBeam == "BmB") {
      currentBeam = "BmA";
      currentRSSI = rssi_bs1a;
      displayStatus("Beam Switch!", String(BS1_BeamA).substring(0, 16));
      delay(1500);
    }
  }

  // Level 2 — Cell handover
  if (best_bs2 > best_bs1 + hysteresis) {
    if (currentBS != "BS2") {
      currentBS = "BS2";
      currentBeam = "BmA";
      currentRSSI = best_bs2;
      displayStatus("HANDOVER! BS2", String(BS2_BeamA).substring(0, 16));
      delay(1500);
    }
  } else {
    if (currentBS != "BS1") {
      currentBS = "BS1";
      currentBeam = best_bs1_beam;
      currentRSSI = best_bs1;
      displayStatus("HANDOVER! BS1", best_bs1_ssid.substring(0, 16));
      delay(1500);
    }
  }

  // Update current RSSI
  if (currentBS == "BS1" && currentBeam == "BmA") currentRSSI = rssi_bs1a;
  else if (currentBS == "BS1" && currentBeam == "BmB") currentRSSI = rssi_bs1b;
  else if (currentBS == "BS2") currentRSSI = rssi_bs2a;

  // Show live status
  String activeName = "";
  if (currentBS == "BS1" && currentBeam == "BmA") activeName = String(BS1_BeamA);
  else if (currentBS == "BS1" && currentBeam == "BmB") activeName = String(BS1_BeamB);
  else if (currentBS == "BS2") activeName = String(BS2_BeamA);

  String line1 = activeName.substring(0, 16);
  String line2 = currentBS + " " + currentBeam + " " + String(currentRSSI) + "dB";
  displayStatus(line1, line2);

  WiFi.scanDelete();
  delay(1000);
}
