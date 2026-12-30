#pragma once
struct WiFiClass {
  bool softAP(const char* ssid, const char* passphrase = nullptr);
};
extern WiFiClass WiFi;
