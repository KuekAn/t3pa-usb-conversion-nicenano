#include <Arduino.h>
#include "Adafruit_TinyUSB.h"

Adafruit_USBD_HID usb_hid;

uint8_t const hid_report_desc[] = {
  TUD_HID_REPORT_DESC_GAMEPAD()
};

// ---- Calibration (from your measurements) ----
// Edit MIN variable(s) to calibrate unpressed pedals, should all show 0% consistently when idle
// Edit MAX variable(s) to calibrate fully pressed pedals, should each show 100% consistently when fully pressed
#define THROTTLE_MIN 640
#define THROTTLE_MAX 3020

#define BRAKE_MIN    480
#define BRAKE_MAX    3200

#define CLUTCH_MIN   540
#define CLUTCH_MAX   3040

#define DEADZONE     30   // ADC counts

// ---- Helper functions ----
int clamp(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

int apply_deadzone(int v, int center, int dz) {
  if (abs(v - center) < dz) return center;
  return v;
}

void setup() {
  analogReadResolution(12);

  Serial.begin(115200);

  // ---- USB identity ---- , but kinda doesn't work.
  // TinyUSBDevice.setManufacturerDescriptor("Enter Your Name if you so choose");
  //TinyUSBDevice.setProductDescriptor("Your Pedal Name");

  usb_hid.setReportDescriptor(hid_report_desc, sizeof(hid_report_desc));
  usb_hid.begin();

  while (!TinyUSBDevice.mounted()) {
    delay(100);
  }
}

void loop() {
  hid_gamepad_report_t report = { 0 };

  int throttle = analogRead(A6); //P0.02
  int brake    = analogRead(A4); //P0.29
  int clutch   = analogRead(A7); //A7 is the pin right below VCC, also known as P0.31

  // Clamp to calibrated range
  throttle = clamp(throttle, THROTTLE_MIN, THROTTLE_MAX);
  brake    = clamp(brake,    BRAKE_MIN,    BRAKE_MAX);
  clutch   = clamp(clutch,   CLUTCH_MIN,   CLUTCH_MAX);

  // Normalize to 0–100%
  // Only for Serial Monitor calibration purposes. Not used in actual game input
  int throttle_pct = map(throttle, THROTTLE_MIN, THROTTLE_MAX, 0, 100);
  int brake_pct    = map(brake,    BRAKE_MIN,    BRAKE_MAX,    0, 100);
  int clutch_pct   = map(clutch,   CLUTCH_MIN,   CLUTCH_MAX,   0, 100);

  // Map to HID (-127 … +127)
  // This is used for game input. It's what the game will read.
  report.x = map(throttle_pct, 0, 100, -127, 127);
  report.y = map(brake_pct,    0, 100, -127, 127);
  report.z = map(clutch_pct,   0, 100, -127, 127);

  usb_hid.sendReport(0, &report, sizeof(report));

  // Instructions to print to your Serial Monitor
  Serial.print("T: "); Serial.print(throttle_pct);
  Serial.print("%  B: "); Serial.print(brake_pct);
  Serial.print("%  C: "); Serial.println(clutch_pct);

  delay(2);
}
