#include <DHT.h>

// -------- PIN DEFINITIONS --------
int irMorning = 2;
int irAfternoon = 3;
int irNight = 4;

int button = 5;

int buzzer = 6;
int greenLED = 7;
int redLED = 8;

// -------- DHT11 --------
#define DHTPIN 9
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// -------- TIME SETTINGS --------
unsigned long slotTime = 180000; // 3 minutes

// -------- VARIABLES --------
int stage = 0;
bool medicineTaken = false;

// -------- FUNCTIONS --------

void wrongAlert(int sensorPin)
{
  while(digitalRead(sensorPin) == LOW)
  {
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);
  }

  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
}

void correctAlert()
{
  digitalWrite(greenLED, HIGH);
  delay(1500);
  digitalWrite(greenLED, LOW);
}

void missedAlert()
{
  digitalWrite(redLED, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(5000);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
}

void setup()
{
  Serial.begin(9600);

  pinMode(irMorning, INPUT);
  pinMode(irAfternoon, INPUT);
  pinMode(irNight, INPUT);

  pinMode(button, INPUT_PULLUP);

  pinMode(buzzer, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  dht.begin();
}

void loop()
{

  // -------- READ DHT11 --------
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if(!isnan(humidity) && !isnan(temperature))
  {
    Serial.print("TEMP:");
    Serial.println(temperature);

    Serial.print("HUM:");
    Serial.println(humidity);
  }

  delay(2000);

  unsigned long startTime = millis();
  medicineTaken = false;

  if(stage == 0) Serial.println("Checking MORNING");
  if(stage == 1) Serial.println("Checking AFTERNOON");
  if(stage == 2) Serial.println("Checking NIGHT");

  while(millis() - startTime < slotTime)
  {

    if(stage == 0)
    {
      if(digitalRead(irMorning) == LOW)
      {
        if(!medicineTaken && digitalRead(button) == LOW)
        {
          Serial.println("MORNING : TAKEN");
          correctAlert();
          medicineTaken = true;
        }
        else if(medicineTaken)
        {
          Serial.println("EXCESS MEDICINE WARNING");
          wrongAlert(irMorning);
        }
      }

      if(digitalRead(irAfternoon) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irAfternoon);
      }

      if(digitalRead(irNight) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irNight);
      }
    }

    if(stage == 1)
    {
      if(digitalRead(irAfternoon) == LOW)
      {
        if(!medicineTaken && digitalRead(button) == LOW)
        {
          Serial.println("AFTERNOON : TAKEN");
          correctAlert();
          medicineTaken = true;
        }
        else if(medicineTaken)
        {
          Serial.println("EXCESS MEDICINE WARNING");
          wrongAlert(irAfternoon);
        }
      }

      if(digitalRead(irMorning) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irMorning);
      }

      if(digitalRead(irNight) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irNight);
      }
    }

    if(stage == 2)
    {
      if(digitalRead(irNight) == LOW)
      {
        if(!medicineTaken && digitalRead(button) == LOW)
        {
          Serial.println("NIGHT : TAKEN");
          correctAlert();
          medicineTaken = true;
        }
        else if(medicineTaken)
        {
          Serial.println("EXCESS MEDICINE WARNING");
          wrongAlert(irNight);
        }
      }

      if(digitalRead(irMorning) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irMorning);
      }

      if(digitalRead(irAfternoon) == LOW)
      {
        Serial.println("WRONG COMPARTMENT");
        wrongAlert(irAfternoon);
      }
    }

  }

  if(!medicineTaken)
  {
    if(stage == 0) Serial.println("MORNING : MISSED");
    if(stage == 1) Serial.println("AFTERNOON : MISSED");
    if(stage == 2) Serial.println("NIGHT : MISSED");

    missedAlert();
  }

  stage++;

  if(stage > 2)
  stage = 0;

  delay(2000);
}