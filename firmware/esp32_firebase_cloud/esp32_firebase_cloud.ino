#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <time.h>

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define API_KEY "YOUR_FIREBASE_API_KEY"
#define DATABASE_URL "YOUR_FIREBASE_RTDB_URL"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

String data;

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;
const int daylightOffset_sec = 0;

String getTimeStamp()
{
  struct tm timeinfo;

  if(!getLocalTime(&timeinfo))
  {
    return "Time Error";
  }

  char buffer[30];
  strftime(buffer, sizeof(buffer), "%H:%M:%S", &timeinfo);

  return String(buffer);
}

String getDate()
{
  struct tm timeinfo;

  if(!getLocalTime(&timeinfo))
  {
    return "DateError";
  }

  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d", &timeinfo);

  return String(buffer);
}

void setup()
{

Serial.begin(115200);
Serial2.begin(9600, SERIAL_8N1, 16, 17);  

WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

while (WiFi.status() != WL_CONNECTED)
{
  delay(500);
}

configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

config.api_key = API_KEY;
config.database_url = DATABASE_URL;

Firebase.signUp(&config, &auth, "", "");
Firebase.begin(&config, &auth);
Firebase.reconnectWiFi(true);

}

void loop()
{

if (Serial2.available())
{

data = Serial2.readStringUntil('\n');
data.trim();

String date = getDate();


// -------- TEMPERATURE --------
if (data.startsWith("TEMP:"))
{
  String temp = data.substring(5);
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/0_Environment/Temperature",temp);
}


// -------- HUMIDITY --------
else if (data.startsWith("HUM:"))
{
  String hum = data.substring(4);
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/0_Environment/Humidity",hum);
}


// -------- MORNING TAKEN --------
else if (data == "MORNING : TAKEN")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/2_Morning/Status","Taken");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/2_Morning/Time",getTimeStamp());
}


// -------- AFTERNOON TAKEN --------
else if (data == "AFTERNOON : TAKEN")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/3_Afternoon/Status","Taken");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/3_Afternoon/Time",getTimeStamp());
}


// -------- NIGHT TAKEN --------
else if (data == "NIGHT : TAKEN")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/4_Night/Status","Taken");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/4_Night/Time",getTimeStamp());
}


// -------- MISSED --------
else if (data == "MORNING : MISSED")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/2_Morning/Status","Missed");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/2_Morning/Time",getTimeStamp());
}

else if (data == "AFTERNOON : MISSED")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/3_Afternoon/Status","Missed");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/3_Afternoon/Time",getTimeStamp());
}

else if (data == "NIGHT : MISSED")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/4_Night/Status","Missed");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/4_Night/Time",getTimeStamp());
}


// -------- WRONG MEDICINE --------
else if (data == "WRONG COMPARTMENT")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/1_Alert","Wrong Medicine");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/1_AlertTime",getTimeStamp());
}


// -------- EXCESS MEDICINE --------
else if (data == "EXCESS MEDICINE WARNING")
{
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/1_Alert","Excess Medicine");
  Firebase.RTDB.setString(&fbdo,"/MedicineBox/"+date+"/1_AlertTime",getTimeStamp());
}

}

}