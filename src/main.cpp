// #include <WiFi.h>
// #include <Firebase_ESP_Client.h>
// #include <NTPClient.h>
// #include <WiFiUdp.h>

// // ================== WIFI ==================
// // #define WIFI_SSID "D.villa Da Nang"
// // #define WIFI_PASSWORD "iloveyou"
// // #define WIFI_SSID "Anh Wan 2.4"
// // #define WIFI_PASSWORD "anhquan117"
// #define WIFI_SSID "AnhWan-IoT"
// #define WIFI_PASSWORD "11071998"

// // ================== FIREBASE ==================
// #define FIREBASE_HOST "https://project-hieu-default-rtdb.asia-southeast1.firebasedatabase.app/"
// #define FIREBASE_API_KEY "AIzaSyA07dzwtOkl6JmoPm0NwtO0BaT_dTGNKTU"

// // ================== PUMP ==================
// const int pinMotor = 25;
// const int pinRelay = 26;
// const int pinLamp1 = 27;
// const int pinLamp2 = 14;

// // PWM
// #define PWM_CHANNEL 0
// #define PWM_FREQ 5000
// #define PWM_RESOLUTION 8

// #define READ_INTERVAL 10000

// FirebaseData fbdo;
// FirebaseAuth auth;
// FirebaseConfig config;

// WiFiUDP ntpUDP;
// NTPClient timeClient(ntpUDP, "pool.ntp.org", 7 * 3600, 60000);

// // ================== FIREBASE DATA ==================
// int speed_watering = 0;
// int time_hour = 0;
// int time_minute = 0;
// int toggle_watering = 0;
// int time_watering = 0;
// int toggle_lamp = 0;
// int hour_start = 0;
// int minute_start = 0;
// int hour_end = 0;
// int minute_end = 0;

// // ================== PUMP CONTROL ==================
// bool isPumpRunning = false;

// unsigned long pumpStartTime = 0;
// unsigned long pumpDuration = 0;
// int lastRunHour = -1;
// int lastRunMinute = -1;
// int lastLightHourStart = -1;
// int lastLightMinuteStart = -1;
// int lastLightHourEnd = -1;
// int lastLightMinuteEnd = -1;

// // ======================================================
// // START PUMP
// // ======================================================
// void startPump(int pwmSpeed, int durationMinute)
// {

//   digitalWrite(pinRelay, HIGH);
//   if (digitalRead(pinRelay) == HIGH)
//   {
//     Serial.println("======================");
//     Serial.println("VAN BAT");
//   }
//   else
//   {
//     Serial.println(".");
//     delay(500);
//   }

//   ledcWrite(PWM_CHANNEL, pwmSpeed);

//   isPumpRunning = true;

//   pumpStartTime = millis();

//   pumpDuration = durationMinute * 60 * 1000;

//   Serial.println("======================");
//   Serial.println("PUMP ON");
//   Serial.print("PWM: ");
//   Serial.println(pwmSpeed);

//   Serial.print("Duration: ");
//   Serial.print(durationMinute);
//   Serial.println(" minute");
//   Serial.println("======================");
// }

// // ======================================================
// // STOP PUMP
// // ======================================================
// void stopPump()
// {

//   ledcWrite(PWM_CHANNEL, 0);
//   delay(500);
//   digitalWrite(pinRelay, LOW);
//   if (digitalRead(pinRelay) == LOW)
//   {
//     Serial.println("======================");
//     Serial.println("VAN TAT");
//   }
//   else
//   {
//     Serial.println("======================");
//     delay(500);
//   }

//   isPumpRunning = false;
//   lastRunHour = -1;
//   lastRunMinute = -1;

//   Serial.println("======================");
//   Serial.println("PUMP OFF");
//   Serial.println("======================");
// }

// // ======================================================
// // SETUP
// // ======================================================
// void setup()
// {

//   Serial.begin(115200);

//   pinMode(pinMotor, OUTPUT);

//   // PWM setup
//   ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
//   ledcAttachPin(pinMotor, PWM_CHANNEL);
//   ledcWrite(PWM_CHANNEL, 0);
//   pinMode(pinRelay, OUTPUT);
//   digitalWrite(pinRelay, LOW);
//   pinMode(pinLamp1, OUTPUT);
//   pinMode(pinLamp2, OUTPUT);
//   digitalWrite(pinLamp1, LOW);
//   digitalWrite(pinLamp2, LOW);

//   // ================== WIFI ==================
//   WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

//   Serial.print("Connecting WiFi");

//   while (WiFi.status() != WL_CONNECTED)
//   {
//     delay(500);
//     Serial.print(".");
//   }

//   Serial.println();
//   Serial.println("WiFi Connected");

//   // ================== FIREBASE ==================
//   config.database_url = FIREBASE_HOST;
//   config.api_key = FIREBASE_API_KEY;

//   auth.user.email = "mam4ch333@gmail.com";
//   auth.user.password = "1171998";

//   Firebase.reconnectWiFi(true);

//   Firebase.begin(&config, &auth);

//   // ================== NTP ==================
//   timeClient.begin();
//   timeClient.update();

//   Serial.println("READY");
// }

// // ======================================================
// // READ FIREBASE
// // ======================================================
// void handleFirebaseData()
// {

//   if (!Firebase.ready())
//     return;

//   if (Firebase.RTDB.get(&fbdo,
//                         "/users/8X1c0EIZCqfbppVCy5VNz1Mk5wl1/"))
//   {
//     String pathPump = "ho_boi/";

//     String pathLamp = "den_ho_boi/";

//     FirebaseJson json = fbdo.jsonObject();

//     FirebaseJsonData jsonData;

//     // toggle_watering
//     if (json.get(jsonData, pathPump + "toggle_watering"))
//     {
//       toggle_watering = jsonData.intValue;
//     }
//     // speed_watering
//     if (json.get(jsonData, pathPump + "speed_watering"))
//     {
//       speed_watering = jsonData.intValue;
//     }

//     // time_hour
//     if (json.get(jsonData, pathPump + "time_hour"))
//     {
//       time_hour = jsonData.intValue;
//     }

//     // time_minute
//     if (json.get(jsonData, pathPump + "time_minute"))
//     {
//       time_minute = jsonData.intValue;
//     }

//     // time_watering
//     if (json.get(jsonData, pathPump + "time_watering"))
//     {
//       time_watering = jsonData.stringValue.toInt();
//     }

//     if (json.get(jsonData, pathLamp + "toggle"))
//     {
//       toggle_lamp = jsonData.intValue;
//     }
//     if (json.get(jsonData, pathLamp + "hour_start"))
//     {
//       hour_start = jsonData.intValue;
//     }
//     if (json.get(jsonData, pathLamp + "minute_start"))
//     {
//       minute_start = jsonData.intValue;
//     }
//     if (json.get(jsonData, pathLamp + "hour_end"))
//     {
//       hour_end = jsonData.intValue;
//     }
//     if (json.get(jsonData, pathLamp + "minute_end"))
//     {
//       minute_end = jsonData.intValue;
//     }

//     // ================== DEBUG ==================
//     Serial.println("========== FIREBASE ==========");

//     Serial.print("speed_watering: ");
//     Serial.println(speed_watering);

//     Serial.print("time_hour: ");
//     Serial.println(time_hour);

//     Serial.print("time_minute: ");
//     Serial.println(time_minute);

//     Serial.print("time_watering: ");
//     Serial.println(time_watering);

//     Serial.print("toggle_watering: ");
//     Serial.println(toggle_watering);

//     Serial.print("toggle: ");
//     Serial.println(toggle_lamp);

//     Serial.print("hour_start: ");
//     Serial.println(hour_start);

//     Serial.print("minute_start: ");
//     Serial.println(minute_start);

//     Serial.print("hour_end: ");
//     Serial.println(hour_end);

//     Serial.print("minute_end: ");
//     Serial.println(minute_end);
//     // ================== GET TIME ==================
//     timeClient.update();

//     int nowHour = timeClient.getHours();
//     int nowMinute = timeClient.getMinutes();

//     Serial.print("Current Time: ");
//     Serial.print(nowHour);
//     Serial.print(":");
//     Serial.println(nowMinute);

//     // ================== CHECK SCHEDULE ==================
//     if (toggle_watering == 1 && !isPumpRunning)
//     {

//       if (nowHour == time_hour &&
//           nowMinute == time_minute &&
//           !(lastRunHour == nowHour &&
//             lastRunMinute == nowMinute))
//       {

//         lastRunHour = nowHour;
//         lastRunMinute = nowMinute;

//         int pwmSpeed = 0;

//         switch (speed_watering)
//         {

//         case 0:
//           pwmSpeed = 135;
//           break;

//         case 1:
//           pwmSpeed = 195;
//           break;

//         case 2:
//           pwmSpeed = 255;
//           break;

//         default:
//           pwmSpeed = 0;
//         }

//         startPump(pwmSpeed, time_watering);
//       }
//     }
//     if (toggle_lamp == 1)
//     {
//       if (hour_start == nowHour && minute_start == nowMinute && !(lastLightHourStart == nowHour && lastLightMinuteStart == nowMinute))
//       {
//         lastLightHourStart = nowHour;
//         lastLightMinuteStart = nowMinute;
//         digitalWrite(pinLamp1, HIGH);
//         digitalWrite(pinLamp2, HIGH);
//         if (digitalRead(pinLamp1) == HIGH && digitalRead(pinLamp2) == HIGH)
//         {
//           Serial.println("=====================");
//           Serial.println("LAMP ON");
//           Serial.println("=====================");
//         }
//         lastLightHourEnd = -1;
//         lastLightMinuteEnd = -1;
//       }
//       if (hour_end == nowHour && minute_end == nowMinute && !(lastLightHourEnd == nowHour && lastLightMinuteEnd == nowMinute))
//       {
//         lastLightHourEnd = nowHour;
//         lastLightMinuteEnd = nowMinute;
//         digitalWrite(pinLamp1, LOW);
//         digitalWrite(pinLamp2, LOW);
//         if (digitalRead(pinLamp1) == LOW && digitalRead(pinLamp2) == LOW)
//         {
//           Serial.println("=====================");
//           Serial.println("LAMP OFF");
//           Serial.println("=====================");
//         }
//         lastLightHourStart = -1;
//         lastLightMinuteStart = -1;
//       }
//     }
//   }
//   else
//   {

//     Serial.print("Firebase Error: ");
//     Serial.println(fbdo.errorReason());
//   }
// }

// // ======================================================
// // LOOP
// // ======================================================
// void loop()
// {

//   static unsigned long lastRead = 0;

//   // ================== AUTO STOP PUMP ==================
//   if (isPumpRunning)
//   {

//     if (millis() - pumpStartTime >= pumpDuration)
//     {

//       stopPump();
//     }
//   }

//   // ================== READ FIREBASE ==================
//   if (millis() - lastRead >= READ_INTERVAL)
//   {

//     handleFirebaseData();

//     lastRead = millis();
//   }
//   delay(100);
// }

#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <time.h>

// ================== WIFI ==================
// #define WIFI_SSID "AnhWan-IoT"
// #define WIFI_PASSWORD "11071998"
#define WIFI_SSID "D.villa Da Nang"
#define WIFI_PASSWORD "iloveyou"
// #define WIFI_SSID "Anh Wan 2.4"
// #define WIFI_PASSWORD "anhquan117"
// #define WIFI_SSID "My Home"
// #define WIFI_PASSWORD "Highlands##0824"

// ================== FIREBASE ==================
#define FIREBASE_HOST "https://project-hieu-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define FIREBASE_API_KEY "AIzaSyA07dzwtOkl6JmoPm0NwtO0BaT_dTGNKTU"
#define USER_PARENT_PATH "/users/8X1c0EIZCqfbppVCy5VNz1Mk5wl1"

// ================== PUMP & LAMPS ==================
const int pinMotor = 25;
const int pinRelay = 26;
const int pinLamp1 = 27;
const int pinLamp2 = 13;

// PWM
#define PWM_CHANNEL 0
#define PWM_FREQ 5000
#define PWM_RESOLUTION 8

FirebaseData fbdo_stream; // Dành riêng cho việc lắng nghe Stream
FirebaseAuth auth;
FirebaseConfig config;

// WiFiUDP ntpUDP;
// NTPClient timeClient(ntpUDP, "pool.ntp.org", 7 * 3600, 60000);

// ================== FIREBASE DATA ==================
int speed_watering = 0;
int time_hour_morning = 0;
int time_minute_morning = 0;
int time_hour_night = 0;
int time_minute_night = 0;
bool toggle_watering_morning = 0;
bool toggle_watering_night = 0;
int time_watering_morning = 0;
int time_watering_night = 0;
int toggle_lamp = 0;
int hour_start = 0;
int minute_start = 0;
int hour_end = 0;
int minute_end = 0;

// ================== PUMP CONTROL ==================
bool isPumpRunning = false;
unsigned long pumpStartTime = 0;
unsigned long pumpDuration = 0;

int lastRunHourMorning = -1;
int lastRunMinuteMorning = -1;
int lastRunHourNight = -1;
int lastRunMinuteNight = -1;
int lastLightHourStart = -1;
int lastLightMinuteStart = -1;
int lastLightHourEnd = -1;
int lastLightMinuteEnd = -1;

// ======================================================
// START PUMP
// ======================================================
void startPump(int pwmSpeed, int durationMinute)
{
  digitalWrite(pinRelay, HIGH);
  Serial.println("======================");
  Serial.println("VAN BAT");

  ledcWrite(PWM_CHANNEL, pwmSpeed);
  isPumpRunning = true;
  pumpStartTime = millis();
  pumpDuration = (unsigned long)durationMinute * 60UL * 1000UL;
  Serial.println("PUMP ON");
  Serial.print("PWM: ");
  Serial.println(pwmSpeed);
  Serial.print("Duration: ");
  Serial.print(durationMinute);
  Serial.println(" minute");
  Serial.println("======================");
}

// ======================================================
// STOP PUMP
// ======================================================
void stopPump()
{
  ledcWrite(PWM_CHANNEL, 0);
  delay(200);
  digitalWrite(pinRelay, LOW);

  isPumpRunning = false;
  lastRunHourMorning = -1;
  lastRunMinuteMorning = -1;
  lastRunHourNight = -1;
  lastRunMinuteNight = -1;

  Serial.println("======================");
  Serial.println("PUMP & VAN OFF");
  Serial.println("======================");
}

// ======================================================
// CALLBACK KHI CÓ DỮ LIỆU THAY ĐỔI TRÊN FIREBASE (STREAM)
// ======================================================
// ======================================================
// CALLBACK XỬ LÝ STREAM - TỐI ƯU CHO CẢ THAY ĐỔI CẢ CỤM VÀ ĐƠN LẺ
// ======================================================
void streamCallback(FirebaseStream data)
{
  Serial.println("\n========== STREAM DATA CHANGED ==========");
  Serial.print("Stream Path: ");
  Serial.println(data.streamPath());
  Serial.print("Data Path: ");
  Serial.println(data.dataPath());
  Serial.print("Data Type: ");
  Serial.println(data.dataType());

  String dataPath = data.dataPath();

  // ----------------------------------------------------
  // TRƯỜNG HỢP A: Dữ liệu trả về dạng JSON (Thay đổi cả cụm hoặc lúc vừa kết nối)
  // ----------------------------------------------------
  if (data.dataType() == "json")
  {
    String garden = "vuon_ho_boi";
    FirebaseJson json = data.jsonObject();
    FirebaseJsonData jsonData;

    // 1. Nếu thay đổi từ gốc "/"
    if (dataPath == "/" || dataPath == "")
    {
      if (json.get(jsonData, "vuon_ho_boi/speed_watering"))
        speed_watering = jsonData.intValue;

      if (json.get(jsonData, "vuon_ho_boi/toggle_watering_morning"))
        toggle_watering_morning = jsonData.boolValue;
      if (json.get(jsonData, "vuon_ho_boi/time_hour_morning"))
        time_hour_morning = jsonData.intValue;
      if (json.get(jsonData, "vuon_ho_boi/time_minute_morning"))
        time_minute_morning = jsonData.intValue;
      if (json.get(jsonData, "vuon_ho_boi/time_watering_morning"))
        time_watering_morning = jsonData.stringValue.toInt();

      if (json.get(jsonData, "vuon_ho_boi/toggle_watering_night"))
        toggle_watering_night = jsonData.boolValue;
      if (json.get(jsonData, "vuon_ho_boi/time_hour_night"))
        time_hour_night = jsonData.intValue;
      if (json.get(jsonData, "vuon_ho_boi/time_minute_night"))
        time_minute_night = jsonData.intValue;
      if (json.get(jsonData, "vuon_ho_boi/time_watering_night"))
        time_watering_night = jsonData.stringValue.toInt();

      if (json.get(jsonData, "den_ho_boi/toggle"))
        toggle_lamp = jsonData.intValue;
      if (json.get(jsonData, "den_ho_boi/hour_start"))
        hour_start = jsonData.intValue;
      if (json.get(jsonData, "den_ho_boi/minute_start"))
        minute_start = jsonData.intValue;
      if (json.get(jsonData, "den_ho_boi/hour_end"))
        hour_end = jsonData.intValue;
      if (json.get(jsonData, "den_ho_boi/minute_end"))
        minute_end = jsonData.intValue;
    }
    // 2. Nếu chỉ thay đổi cụm "/ho_boi"
    else if (dataPath == "/vuon_ho_boi")
    {
      if (json.get(jsonData, "speed_watering"))
        speed_watering = jsonData.intValue;

      if (json.get(jsonData, "toggle_watering_morning"))
        toggle_watering_morning = jsonData.boolValue;
      if (json.get(jsonData, "time_hour_morning"))
        time_hour_morning = jsonData.intValue;
      if (json.get(jsonData, "time_minute_morning"))
        time_minute_morning = jsonData.intValue;
      if (json.get(jsonData, "time_watering_morning"))
        time_watering_morning = jsonData.stringValue.toInt();

      if (json.get(jsonData, "toggle_watering_night"))
        toggle_watering_night = jsonData.boolValue;
      if (json.get(jsonData, "time_hour_night"))
        time_hour_night = jsonData.intValue;
      if (json.get(jsonData, "time_minute_night"))
        time_minute_night = jsonData.intValue;
      if (json.get(jsonData, "time_watering_night"))
        time_watering_night = jsonData.stringValue.toInt();
    }
    // 3. Nếu chỉ thay đổi cụm "/den_ho_boi"
    else if (dataPath == "/den_ho_boi")
    {
      if (json.get(jsonData, "toggle"))
        toggle_lamp = jsonData.intValue;
      if (json.get(jsonData, "hour_start"))
        hour_start = jsonData.intValue;
      if (json.get(jsonData, "minute_start"))
        minute_start = jsonData.intValue;
      if (json.get(jsonData, "hour_end"))
        hour_end = jsonData.intValue;
      if (json.get(jsonData, "minute_end"))
        minute_end = jsonData.intValue;
    }
  }
  // ----------------------------------------------------
  // TRƯỜNG HỢP B: Bạn chỉ cập nhật 1 GIÁ TRỊ ĐƠN LẺ (DataType là int, string, bool...)
  // ----------------------------------------------------
  else
  {
    // Ép kiểu dữ liệu về String/Int tùy thuộc vào biến
    if (dataPath == "/vuon_ho_boi/toggle_watering_morning")
      toggle_watering_morning = data.boolData();
    else if (dataPath == "/vuon_ho_boi/speed_watering")
      speed_watering = data.intData();
    else if (dataPath == "/vuon_ho_boi/time_hour_morning")
      time_hour_morning = data.intData();
    else if (dataPath == "/vuon_ho_boi/time_minute_morning")
      time_minute_morning = data.intData();
    else if (dataPath == "/vuon_ho_boi/time_watering_morning")
      time_watering_morning = data.stringData().toInt();

    if (dataPath == "/vuon_ho_boi/toggle_watering_night")
      toggle_watering_night = data.boolData();
    else if (dataPath == "/vuon_ho_boi/time_hour_night")
      time_hour_night = data.intData();
    else if (dataPath == "/vuon_ho_boi/time_minute_night")
      time_minute_night = data.intData();
    else if (dataPath == "/vuon_ho_boi/time_watering_night")
      time_watering_night = data.stringData().toInt();

    else if (dataPath == "/den_ho_boi/toggle")
      toggle_lamp = data.intData();
    else if (dataPath == "/den_ho_boi/hour_start")
      hour_start = data.intData();
    else if (dataPath == "/den_ho_boi/minute_start")
      minute_start = data.intData();
    else if (dataPath == "/den_ho_boi/hour_end")
      hour_end = data.intData();
    else if (dataPath == "/den_ho_boi/minute_end")
      minute_end = data.intData();
  }

  // IN KẾT QUẢ ĐỂ KIỂM TRA
  Serial.println("------------ TRẠNG THÁI HIỆN TẠI ------------");
  Serial.printf("speed_watering: %d ", speed_watering);
  Serial.printf("Schedule Pump Morning: %02d:%02d\n | time_watering_morning: %d | toggle_watering_morning: %d\n", time_hour_morning, time_minute_morning, time_watering_morning, toggle_watering_morning);
  Serial.printf("Schedule Pump Night: %02d:%02d\n | time_watering_night: %d | toggle_watering_night: %d\n", time_hour_night, time_minute_night, time_watering_night, toggle_watering_night);

  Serial.printf("toggle_lamp: %d | Start: %02d:%02d | End: %02d:%02d\n", toggle_lamp, hour_start, minute_start, hour_end, minute_end);
  Serial.println("=============================================");
}

void streamTimeoutCallback(bool timeout)
{
  if (timeout)
  {
    Serial.println("\nStream timeout, resuming...");
  }
}

// ======================================================
// SETUP
// ======================================================
void setup()
{
  Serial.begin(115200);
  Serial.println("=============\nESP RESET\n=============");

  // Cấu hình các chân Relay và Đèn
  pinMode(pinMotor, OUTPUT);
  pinMode(pinRelay, OUTPUT);
  pinMode(pinLamp1, OUTPUT);
  pinMode(pinLamp2, OUTPUT);

  digitalWrite(pinRelay, LOW);
  digitalWrite(pinLamp1, LOW);
  digitalWrite(pinLamp2, LOW);

  // PWM setup
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(pinMotor, PWM_CHANNEL);
  ledcWrite(PWM_CHANNEL, 0);

  // ================== WIFI ==================
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  // ================== FIREBASE ==================
  config.database_url = FIREBASE_HOST;
  config.api_key = FIREBASE_API_KEY;
  auth.user.email = "mam4ch333@gmail.com";
  auth.user.password = "1171998";
  Firebase.signUp(&config, &auth, "mam4ch333@gmail.com", "1171998");

  Firebase.reconnectWiFi(true);
  Firebase.begin(&config, &auth);

  while (!Firebase.ready())
  {
    delay(100);
  }

  // KÍCH HOẠT ĐƯỜNG TRUYỀN STREAM (LẮNG NGHE LÀM MỚI LIÊN TỤC)
  if (!Firebase.RTDB.beginStream(&fbdo_stream, USER_PARENT_PATH))
  {
    Serial.printf("Stream begin error: %s\n", fbdo_stream.errorReason().c_str());
  }

  // Đăng ký hàm xử lý khi dữ liệu thay đổi
  Firebase.RTDB.setStreamCallback(&fbdo_stream, streamCallback, streamTimeoutCallback);

  // ================== NTP ==================
  configTime(7 * 3600, 0, "pool.ntp.org");

  struct tm timeinfo;

  // Serial.print("Đang đồng bộ thời gian");

  // while (!getLocalTime(&timeinfo))
  // {
  //   Serial.print(".");
  //   delay(500);
  // }

  // Serial.println("\nĐồng bộ thời gian thành công");
  // timeClient.begin();
  // timeClient.update();

  Serial.println("HỆ THỐNG ĐÃ SẴN SÀNG (STREAMING...)");
}

// ======================================================
// LOOP
// ======================================================
void loop()

{
  if (Firebase.ready())
  {
    if (!Firebase.RTDB.readStream(&fbdo_stream))
    {
      Serial.printf(
          "Stream error: %s\n",
          fbdo_stream.errorReason().c_str());
    }

    if (fbdo_stream.streamTimeout())
    {
      Serial.println("Stream timeout");
    }
  }

  // long rssi = WiFi.RSSI();

  // Serial.print("RSSI: ");
  // Serial.print(rssi);
  // Serial.println(" dBm");
  // Cập nhật thời gian thực từ Internet liên tục (Dòng tiêu thụ rất nhỏ qua UDP)
  static unsigned long lastTimeUpdate = 0;
  if (millis() - lastTimeUpdate >= 5000)
  { // Cứ 5 giây cập nhật thời gian 1 lần thay vì chạy liên tục trong loop
    lastTimeUpdate = millis();
    struct tm timeinfo;
    int nowHour = 0;
    int nowMinute = 0;

    if (getLocalTime(&timeinfo))
    {
      nowHour = timeinfo.tm_hour;
      nowMinute = timeinfo.tm_min;

      Serial.printf("Time now: %02d:%02d\n",
                    nowHour,
                    nowMinute);

      // code hẹn giờ của bạn
    }
    //     timeClient.update();

    // int nowHour = timeClient.getHours();
    // int nowMinute = timeClient.getMinutes();

    // ================== KIỂM TRA LỊCH HẸN GIỜ BƠM ==================
    if (toggle_watering_morning == 1 && !isPumpRunning)
    {
      if (nowHour == time_hour_morning && nowMinute == time_minute_morning && !(lastRunHourMorning == nowHour && lastRunMinuteMorning == nowMinute))
      {
        lastRunHourMorning = nowHour;
        lastRunMinuteMorning = nowMinute;

        int pwmSpeed = 0;
        switch (speed_watering)
        {
        case 0:
          pwmSpeed = 135;
          break;
        case 1:
          pwmSpeed = 195;
          break;
        case 2:
          pwmSpeed = 255;
          break;
        default:
          pwmSpeed = 0;
        }
        startPump(pwmSpeed, time_watering_morning);
      }
    }
    else if (toggle_watering_morning == 1 && !isPumpRunning)
    {
      stopPump();
    }

    if (toggle_watering_night == 1 && !isPumpRunning)
    {
      if (nowHour == time_hour_night && nowMinute == time_minute_night && !(lastRunHourNight == nowHour && lastRunMinuteNight == nowMinute))
      {
        lastRunHourNight = nowHour;
        lastRunMinuteNight = nowMinute;

        int pwmSpeed = 0;
        switch (speed_watering)
        {
        case 0:
          pwmSpeed = 135;
          break;
        case 1:
          pwmSpeed = 195;
          break;
        case 2:
          pwmSpeed = 255;
          break;
        default:
          pwmSpeed = 0;
        }
        startPump(pwmSpeed, time_watering_night);
      }
    }
    else if (toggle_watering_night == 1 && !isPumpRunning)
    {
      stopPump();
    }

    // ================== KIỂM TRA LỊCH HẸN GIỜ ĐÈN ==================
    if (toggle_lamp == 1)
    {
      // Bật đèn
      if (hour_start == nowHour && minute_start == nowMinute && !(lastLightHourStart == nowHour && lastLightMinuteStart == nowMinute))
      {
        lastLightHourStart = nowHour;
        lastLightMinuteStart = nowMinute;
        digitalWrite(pinLamp1, HIGH);
        delay(150); // Trễ 150ms cho dòng điện ổn định trở lại
        digitalWrite(pinLamp2, HIGH);
        if (digitalRead(pinLamp1) == HIGH && digitalRead(pinLamp2) == HIGH)
        {
          Serial.println("=====================\nLAMP ON\n=====================");
        }
        lastLightHourEnd = -1;
        lastLightMinuteEnd = -1;
      }
      // Tắt đèn
      if (hour_end == nowHour && minute_end == nowMinute && !(lastLightHourEnd == nowHour && lastLightMinuteEnd == nowMinute))
      {
        lastLightHourEnd = nowHour;
        lastLightMinuteEnd = nowMinute;
        digitalWrite(pinLamp1, LOW);
        delay(150);
        digitalWrite(pinLamp2, LOW);
        if (digitalRead(pinLamp1) == LOW && digitalRead(pinLamp2) == LOW)
        {
          Serial.println("=====================\nLAMP OFF\n=====================");
        }
        lastLightHourStart = -1;
        lastLightMinuteStart = -1;
      }
    }
    else if (toggle_lamp == 0)
    {

      digitalWrite(pinLamp1, LOW);
      delay(150);
      digitalWrite(pinLamp2, LOW);
      if (digitalRead(pinLamp1) == LOW && digitalRead(pinLamp2) == LOW)
      {
        Serial.println("=====================\nLAMP OFF\n=====================");
      }
      lastLightHourStart = -1;
      lastLightMinuteStart = -1;
    }
  }

  // ================== TỰ ĐỘNG TẮT BƠM KHI HẾT THỜI GIAN ==================
  if (isPumpRunning)
  {
    if (millis() - pumpStartTime >= pumpDuration)
    {
      stopPump();
    }
  }
}