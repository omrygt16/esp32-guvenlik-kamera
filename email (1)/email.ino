// UNUTMAYIN BU KOD HALA GELİŞTİRME AŞAMASINDA OLUP BİTMİŞ HALİ DEĞİLDİR



#include <WiFi.h>
#include <ESP_Mail_Client.h>
#include "esp_camera.h"

// ===== WiFi =====
#define WIFI_SSID "wifi ssid niz"
#define WIFI_PASSWORD "wifi şifreniz"

// ===== Mail =====
SMTPSession smtp;
#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465
#define AUTHOR_EMAIL "sizineposta@gmail.com"
#define AUTHOR_PASSWORD "GMAİL UYGULAMA ŞİFRENİZ"
#define RECIPIENT_MAIL "sizineposta@gmail.com"

// ===== ESP32-CAM Pinleri =====
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ===== PIR Sensorun bağlı olduğu pin =====
#define PIR_PIN 13

bool motionDetected = false;

void setup() {
  Serial.begin(115200);
  delay(2000);

  pinMode(PIR_PIN, INPUT);

  // Kamera config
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
  config.frame_size = FRAMESIZE_SVGA;
  config.jpeg_quality = 12;
  config.fb_count = 1;

  esp_camera_init(&config);

  // WiFi bağlantısı
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("WiFi baglaniyor...");
  while (WiFi.status() != WL_CONNECTED) { 
    Serial.print("."); 
    delay(500);
  }
  Serial.println("\nWiFi baglandi Kaptan!");
}

void loop() {
  motionDetected = digitalRead(PIR_PIN);

  if (motionDetected) {
    Serial.println("Hareket algilandi! 5 saniye bekleniyor Kaptan...");
    delay(5000); // <<< BURADA 5 SANİYE BEKLİYOR >>>

    Serial.println("Foto cekiliyor...");

    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Foto cekilemedi!");
      return;
    }

    SMTP_Message msg;
    msg.sender.name = "ESP32-CAM";
    msg.sender.email = AUTHOR_EMAIL;
    msg.subject = "HAREKET TESPİTİ - Foto";
    msg.addRecipient("Kaptan", RECIPIENT_MAIL);
    msg.text.content = "Kaptan, odanda hareket algilandi. Foto asagida.";

    SMTP_Attachment att;
    att.descr.filename = "foto.jpg";
    att.descr.mime = "image/jpeg";
    att.blob.data = fb->buf;
    att.blob.size = fb->len;
    msg.addAttachment(att);

    ESP_Mail_Session session;
    session.server.host_name = SMTP_HOST;
    session.server.port = SMTP_PORT;
    session.login.email = AUTHOR_EMAIL;
    session.login.password = AUTHOR_PASSWORD;

    smtp.debug(1);
    if (!smtp.connect(&session)) {
      Serial.println("SMTP baglanamadi!");
      esp_camera_fb_return(fb);
      return;
    }

    if (!MailClient.sendMail(&smtp, &msg)) {
      Serial.println("Mail gonderilemedi!");
    } else {
      Serial.println("Mail gonderildi Kaptan!");
    }

    esp_camera_fb_return(fb);

    delay(30000); // Spam engelleme 30 sn
  }

  delay(500);
}
