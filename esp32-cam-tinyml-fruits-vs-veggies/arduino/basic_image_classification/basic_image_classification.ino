
/*
  ESP32‑CAM + Edge Impulse TinyML
  - Captures a frame, converts to 96x96 grayscale
  - Runs inference with your Edge Impulse Arduino library
  - Prints class probabilities on Serial and serves last snapshot

  Steps:
  1) Export your Edge Impulse project as Arduino library (.zip)
  2) Unzip into /libs and add that folder to Arduino library search path
  3) Replace the include below with your library's header name
*/

#include "esp_camera.h"
#include <WiFi.h>

// ====== REPLACE with your actual EI header ======
#include <your_project_inferencing.h>  // <-- change this! e.g. #include <Fruit_vs_Veggies_inferencing.h>

// ====== WiFi ======
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

#define CAMERA_MODEL_AI_THINKER
#include "../camera_web_server/camera_pins.h"

WiFiServer server(80);

static uint8_t resized[96*96]; // grayscale
static uint8_t latest_jpeg[60*1024]; // buffer for last snapshot (tune if needed)
static size_t latest_len = 0;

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
  config.pixel_format = PIXFORMAT_JPEG; // we'll also request GRAYSCALE fb later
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
    Serial.printf("Camera init failed 0x%x\n", err);
  }
}

// naive downscale from grayscale buffer
void downsample_gray(const uint8_t* src, int sw, int sh, uint8_t* dst, int dw, int dh) {
  for (int y = 0; y < dh; y++) {
    for (int x = 0; x < dw; x++) {
      int sx = x * sw / dw;
      int sy = y * sh / dh;
      dst[y*dw + x] = src[sy*sw + sx];
    }
  }
}

bool capture_to_gray96(uint8_t* out96) {
  // request a framebuffer in grayscale
  sensor_t * s = esp_camera_sensor_get();
  s->set_framesize(s, FRAMESIZE_QVGA);
  s->set_pixformat(s, PIXFORMAT_GRAYSCALE);

  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) return false;

  // fb->buf is GRAYSCALE, width*height bytes
  downsample_gray(fb->buf, fb->width, fb->height, out96, 96, 96);
  esp_camera_fb_return(fb);
  return true;
}

void run_inference() {
  if (!capture_to_gray96(resized)) {
    Serial.println("Failed to capture frame");
    return;
  }

  // Copy into EI signal buffer (expects float or raw depending on library)
  // We'll fill a float buffer 0..255 normalized 0..1
  static float input_buf[96*96];
  for (size_t i = 0; i < 96*96; i++) {
    input_buf[i] = resized[i] / 255.0f;
  }

  signal_t signal;
  int err = numpy::signal_from_buffer(input_buf, 96*96, &signal);
  if (err) {
    Serial.println("Failed to create signal");
    return;
  }

  ei_impulse_result_t result = { 0 };
  EI_IMPULSE_ERROR ei_err = run_classifier(&signal, &result, false);
  if (ei_err != EI_IMPULSE_OK) {
    Serial.printf("run_classifier error %d\n", ei_err);
    return;
  }

  Serial.println("=== Classification ===");
  for (size_t i = 0; i < result.classification_count; i++) {
    ei_classification_t c = result.classification[i];
    Serial.printf("  %s: %.2f%%\n", c.label, c.value * 100.0f);
  }
}

void capture_latest_jpeg() {
  sensor_t * s = esp_camera_sensor_get();
  s->set_pixformat(s, PIXFORMAT_JPEG);
  s->set_framesize(s, FRAMESIZE_QVGA);
  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) return;
  latest_len = (fb->len < sizeof(latest_jpeg)) ? fb->len : sizeof(latest_jpeg);
  memcpy(latest_jpeg, fb->buf, latest_len);
  esp_camera_fb_return(fb);
}

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println("\nESP32‑CAM TinyML");

  startCamera();

  WiFi.begin(ssid, password);
  Serial.printf("WiFi connecting to %s", ssid);
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.printf("\nReady: http://%s/\n", WiFi.localIP().toString().c_str());
  server.begin();
}

void loop() {
  // run inference periodically
  static unsigned long last = 0;
  if (millis() - last > 2000) { // every ~2s
    last = millis();
    run_inference();
    capture_latest_jpeg();
  }

  WiFiClient client = server.available();
  if (client) {
    while(client.connected() && !client.available()) delay(1);
    while(client.available()) client.read(); // discard request

    // serve latest snapshot
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: image/jpeg");
    client.println("Connection: close");
    client.printf("Content-Length: %u\r\n\r\n", (unsigned)latest_len);
    if (latest_len) client.write(latest_jpeg, latest_len);
    client.stop();
  }
}
