
/*
  Minimal ESP32‑CAM web server (snapshot) – set SSID/PASS and open printed URL.
  Based on Espressif examples.
*/
#include "esp_camera.h"
#include <WiFi.h>

// ====== CONFIGURE ======
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

#define CAMERA_MODEL_AI_THINKER
#include "camera_pins.h"

WiFiServer server(80);

void startCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  if(psramFound()){
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_QQVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(false);
  Serial.println();
  startCamera();

  WiFi.begin(ssid, password);
  Serial.printf("Connecting to %s", ssid);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\nReady! Open http://%s/\n", WiFi.localIP().toString().c_str());
  server.begin();
}

void handleClient(WiFiClient& client) {
  // Very simple single-snapshot HTTP response
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) { client.println("HTTP/1.1 500 Failed"); client.stop(); return; }
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: image/jpeg");
  client.println("Connection: close");
  client.printf("Content-Length: %u\r\n\r\n", fb->len);
  client.write(fb->buf, fb->len);
  esp_camera_fb_return(fb);
  client.stop();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    // simple: any request returns a snapshot
    while(client.connected() && !client.available()) delay(1);
    while(client.available()) client.read(); // discard request
    handleClient(client);
  }
}
