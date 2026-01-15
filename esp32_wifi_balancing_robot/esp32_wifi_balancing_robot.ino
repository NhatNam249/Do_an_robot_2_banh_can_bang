/*
 * esp32_wifi_balancing_robot.ino
 *
 * Hardware: ESP32 + XY-160D + DC Motors + Encoder + MPU6050
 * Features: Auto-Calibration + Deadzone Compensation + Wifi App
 */

#include <Wire.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <Arduino.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// Các file thư viện cá nhân (giữ nguyên cấu trúc project của bạn)
#include "Control.h"
#include "MPU6050.h"
#include "Motors.h"
#include "defines.h"
#include "globals.h"

// =============================================================================
// >>> KHU VỰC CẤU HÌNH (USER SETTINGS) - CHỈNH TẠI ĐÂY <<<
// =============================================================================

// 1. BÙ VÙNG CHẾT (DEADZONE): 
// Giá trị PWM tối thiểu để bánh xe bắt đầu lăn được (thường từ 20 đến 50 tùy motor)
// Nếu thấy bánh xe không quay khi nghiêng nhẹ -> TĂNG số này lên.
#define MIN_PWM_DEADZONE  35.0f 

// 2. TĂNG LỰC P (P-GAIN BOOSTER):
// Nhân hệ số Kp lên để phù hợp với Motor DC tải nặng.
// Nếu xe yếu, dễ đổ -> TĂNG. Nếu xe rung lắc dữ dội -> GIẢM.
#define KP_MULTIPLIER     20.0f 

// =============================================================================

float angle_for_safety = 0; // Biến lọc chậm dùng cho cơ chế ngắt an toàn

// Các tham số Wifi & WebServer
const char* PARAM_FADER1  = "fader1";
const char* PARAM_FADER2  = "fader2";
const char* PARAM_PUSH1   = "push1";
const char* PARAM_PUSH2   = "push2";
const char* PARAM_PUSH3   = "push3";
const char* PARAM_PUSH4   = "push4";
const char* PARAM_TOGGLE1 = "toggle1";
const char* PARAM_FADER3  = "fader3";
const char* PARAM_FADER4  = "fader4";
const char* PARAM_FADER5  = "fader5";
const char* PARAM_FADER6  = "fader6";

/* Wifi Credentials */
String sta_ssid     = "Tiep BK";
String sta_password = "talama1998love";

unsigned long previousMillis = 0;
AsyncWebServer server(80);

// --- HÀM KHỞI TẠO IMU ---
static void initMPU6050() {
  MPU6050_setup();
  delay(500);
  MPU6050_calibrate();
}

static void notFound(AsyncWebServerRequest *request) {
  request->send(404, "text/plain", "Not found");
}

// --- SETUP ---
void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();
  Serial.println("*ESP32 Balancing Robot - DC Motor Tuned*");
  Serial.println("----------------------------------------");

  // IO Setup
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  pinMode(PIN_WIFI_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  // Hardware Init
  Wire.begin();
  initMPU6050();
  Motors_init();

  // =============================================================
  // TỰ ĐỘNG CÂN CHỈNH GÓC (AUTO CALIBRATION) - 3 GIÂY
  // =============================================================
  Serial.println("\n>>> GIU XE THANG DUNG TRONG 3 GIAY DE CAN CHINH <<<");
  
  // Nháy đèn báo hiệu
  for(int i=0; i<3; i++){
    digitalWrite(PIN_LED, HIGH); delay(100);
    digitalWrite(PIN_LED, LOW); delay(100);
  }
  
  float sum_angle = 0;
  int sample_count = 0;
  unsigned long start_calib = millis();
  
  // Lấy mẫu trong 2.5 giây
  while (millis() - start_calib < 2500) {
    if (MPU6050_newData()) {
      MPU6050_read_3axis();
      float raw_angle = MPU6050_getAngle(0.005); 
      // Do cảm biến lắp ngược/xoay nên lấy giá trị âm
      sum_angle += (-raw_angle); 
      sample_count++;
      delay(5); 
    }
  }

  if (sample_count > 0) {
    // Lưu góc lệch vào biến toàn cục (trong globals.cpp)
    angle_offset = sum_angle / sample_count; 
  }
  
  Serial.print(">>> XONG. Offset: ");
  Serial.println(angle_offset);
  Serial.println(">>> BAT DAU!");
  
  digitalWrite(PIN_BUZZER, HIGH); delay(200); digitalWrite(PIN_BUZZER, LOW);
  // =============================================================

  // Wifi & Hostname Setup
  char chip_id[15];
  snprintf(chip_id, 15, "%04X", (uint16_t)(ESP.getEfuseMac() >> 32));
  String hostname = "esp32brobot-" + String(chip_id);

  WiFi.mode(WIFI_STA);
  WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
  Serial.print("Connecting Wifi");
  
  unsigned long currentMillis = millis();
  previousMillis = currentMillis;
  while (WiFi.status() != WL_CONNECTED && currentMillis - previousMillis <= 8000) {
    delay(500); Serial.print("."); currentMillis = millis();
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected: " + WiFi.localIP().toString());
    digitalWrite(PIN_WIFI_LED, HIGH);
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(hostname.c_str());
    Serial.println("\nWiFi AP Mode: " + WiFi.softAPIP().toString());
    digitalWrite(PIN_WIFI_LED, LOW);
  }

  // Web Server Setup
  server.on("/", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputValue;
    String inputMessage;
    OSCnewMessage = 1;

    // Các tham số điều khiển từ App (Giữ nguyên logic cũ)
    if (request->hasParam(PARAM_FADER1)) {              
      OSCpage = 1; OSCfader[0] = request->getParam(PARAM_FADER1)->value().toFloat();
    }
    else if (request->hasParam(PARAM_FADER2)) {        
      OSCpage = 1; OSCfader[1] = request->getParam(PARAM_FADER2)->value().toFloat();
    }
    else if (request->hasParam(PARAM_TOGGLE1)) {
      OSCpage = 1; OSCtoggle[0] = request->getParam(PARAM_TOGGLE1)->value().equals("1") ? 1 : 0;
    }
    // Tham số PID Tuning từ Page 2
    else if (request->hasParam(PARAM_FADER3)) { OSCpage = 2; OSCfader[0] = request->getParam(PARAM_FADER3)->value().toFloat(); }
    else if (request->hasParam(PARAM_FADER4)) { OSCpage = 2; OSCfader[1] = request->getParam(PARAM_FADER4)->value().toFloat(); }
    else if (request->hasParam(PARAM_FADER5)) { OSCpage = 2; OSCfader[2] = request->getParam(PARAM_FADER5)->value().toFloat(); }
    else if (request->hasParam(PARAM_FADER6)) { OSCpage = 2; OSCfader[3] = request->getParam(PARAM_FADER6)->value().toFloat(); }
    
    request->send(200, "text/text", "");
  });

  server.begin();
  
  // Default PID setup
  OSCfader[0] = 0.5f; OSCfader[1] = 0.5f; OSCfader[2] = 0.5f; OSCfader[3] = 0.5f;
  ArduinoOTA.begin();
}

// --- LOOP CHÍNH ---
void loop() {
  ArduinoOTA.handle();

  if (OSCnewMessage) {
    OSCnewMessage = 0;
    processOSCMsg();
  }

  timer_value = micros();

  if (MPU6050_newData()) {
    MPU6050_read_3axis();

    dt = (timer_value - timer_old) * 0.000001f;
    timer_old = timer_value;
    if (dt <= 0.0f) return;

    updateEncoders(dt);
    angle_adjusted_Old = angle_adjusted;

    // 1. TÍNH GÓC NGHIÊNG THỰC TẾ
    float MPU_sensor_angle = MPU6050_getAngle(dt);
    // Góc thực = -Góc Cảm Biến - Offset (Do Auto-Calib)
    angle_adjusted = -MPU_sensor_angle - angle_offset;

    // 2. BỘ LỌC
    angle_adjusted_filtered = angle_adjusted_filtered * 0.9f + angle_adjusted * 0.1f;
    angle_for_safety = angle_for_safety * 0.99f + angle_adjusted * 0.01f;

    // 3. TÍNH TỐC ĐỘ XE
    actual_robot_speed = (speed_M1 + speed_M2) / 2;
    int16_t angular_velocity = (int16_t)((angle_adjusted - angle_adjusted_Old) * 25.0f);
    int16_t estimated_speed = (int16_t)(-actual_robot_speed + angular_velocity);
    estimated_speed_filtered = estimated_speed_filtered * 0.9f + (float)estimated_speed * 0.1f;

    // 4. POSITION CONTROL (Điều khiển vị trí)
    if (positionControlMode) {
      motor1_control = (int16_t)positionPDControl(steps1, target_steps1, Kp_position, Kd_position, (float)speed_M1);
      motor2_control = (int16_t)positionPDControl(steps2, target_steps2, Kp_position, Kd_position, (float)speed_M2);
      throttle = (motor1_control + motor2_control) / 2;
      throttle = constrain(throttle, -190, 190);
      steering = (float)(motor2_control - motor1_control);
      steering = constrain(steering, -50, 50);
    }

    // 5. SPEED CONTROL (Điều khiển tốc độ -> Góc mục tiêu)
    target_angle = speedPIControl(dt, estimated_speed_filtered, (float)throttle, Kp_thr, Ki_thr);
    target_angle = constrain(target_angle, -max_target_angle, max_target_angle);

    // =========================================================================
    // 6. STABILITY CONTROL (Điều khiển cân bằng) - QUAN TRỌNG
    // =========================================================================
    
    // Tự động tăng Kp nếu giá trị hiện tại quá thấp (chưa chỉnh qua App)
    float Kp_effective = Kp;
    if (Kp_effective < 2.0f) Kp_effective = Kp * KP_MULTIPLIER; 

    control_output = stabilityPDControl(dt, angle_adjusted, target_angle, Kp_effective, Kd);

    // BÙ DEADZONE (VÙNG CHẾT): Giúp xe thắng ma sát tĩnh ngay lập tức
    if (control_output > 0.1f) {
      control_output += MIN_PWM_DEADZONE;
    } 
    else if (control_output < -0.1f) {
      control_output -= MIN_PWM_DEADZONE;
    }

    control_output = constrain(control_output, -MAX_CONTROL_OUTPUT, MAX_CONTROL_OUTPUT);
    // =========================================================================

    // 7. MOTOR MIXING
    motor1 = (int16_t)(control_output + steering + throttle);
    motor2 = (int16_t)(control_output - steering + throttle);
    motor1 = constrain(motor1, -MAX_CONTROL_OUTPUT, MAX_CONTROL_OUTPUT);
    motor2 = constrain(motor2, -MAX_CONTROL_OUTPUT, MAX_CONTROL_OUTPUT);

    // 8. SAFETY CHECK & OUTPUT
    const int angle_ready = 60; // Góc an toàn (+/- 60 độ)
    
    if (angle_for_safety < (float)angle_ready && angle_for_safety > (float)-angle_ready) {
      setMotorSpeedM1(motor1);
      setMotorSpeedM2(motor2);
    } else {
      // Tắt motor khi xe đổ
      setMotorSpeedM1(0);
      setMotorSpeedM2(0);
      PID_errorSum = 0;
      
      // Reset về Gain dựng xe
      Kp = KP_RAISEUP; Kd = KD_RAISEUP;
      Kp_thr = KP_THROTTLE_RAISEUP; Ki_thr = KI_THROTTLE_RAISEUP;
      
      steps1 = 0; steps2 = 0;
      positionControlMode = false; OSCmove_mode = false;
      throttle = 0; steering = 0;
    }

    // Khôi phục Gain User khi xe đã đứng thẳng
    if ((angle_adjusted < 10) && (angle_adjusted > -10)) {
      Kp = Kp_user; Kd = Kd_user;
      Kp_thr = Kp_thr_user; Ki_thr = Ki_thr_user;
    } 
  }

  // Debug ra màn hình để theo dõi
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 250) {
    Serial.print("Offset: "); Serial.print(angle_offset);
    Serial.print(" | Goc: "); Serial.print(angle_adjusted);
    Serial.print(" | PWM Out: "); Serial.println(motor1); 
    lastPrint = millis();
  }
}

// --- XỬ LÝ LỆNH TỪ APP WIFI ---
void processOSCMsg() {
  if (OSCpage == 1) { // Trang điều khiển
    if (modifing_control_parameters) {
      OSCfader[0] = 0.5f; OSCfader[1] = 0.5f;
      OSCtoggle[0] = 0; mode = 0;
      modifing_control_parameters = false;
    }
    // Xử lý di chuyển
    throttle = (int16_t)((OSCfader[0] - 0.5f) * max_throttle);
    steering = OSCfader[1] - 0.5f;
    if (steering > 0) steering = (steering * steering + 0.5f * steering) * max_steering;
    else steering = (-steering * steering + 0.5f * steering) * max_steering;
  }
  else if (OSCpage == 2) { // Trang Settings PID
    if (!modifing_control_parameters) {
      for (uint8_t i = 0; i < 4; i++) OSCfader[i] = 0.5f;
      OSCtoggle[0] = 0;
      modifing_control_parameters = true;
    }
    // Cập nhật PID từ App
    // Lưu ý: Giá trị từ App (0.0 - 1.0) sẽ nhân với hằng số trong defines.h
    Kp_user      = KP * 2.0f * OSCfader[0];
    Kd_user      = KD * 2.0f * OSCfader[1];
    Kp_thr_user  = KP_THROTTLE * 2.0f * OSCfader[2];
    Ki_thr_user  = KI_THROTTLE * 2.0f * OSCfader[3];

    while (OSCtoggle[0] == 1) { // Nút tắt robot
      setMotorSpeedM1(0); setMotorSpeedM2(0); delay(10);
    }
  }
}