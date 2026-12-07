#include "wifi_app.h"
#include <WiFi.h>

static const char* AP_SSID = "Robot_ESP32";
static const char* AP_PASS = "robot1234";

void iniciarAccessPoint()
{
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    WiFi.setSleep(false);
}