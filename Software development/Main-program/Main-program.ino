// ============================================================
// Flight computer code for Loris Azamberti's amateur rocket
// ============================================================
// On-board hardware:
//   - Main microcontroller             : Arduino Nano
//   - Barometric pressure/temperature  : BMP388 (I2C, address 0x77)
//   - Gyroscope + accelerometer (IMU)  : MPU-6050 (I2C)
//   - RGB LED                          : status display
//   - Red LED                          : "parachute armed" indicator
//   - Buzzer                           : audible status and recovery beacon
//   - SG90 servo                       : parachute release mechanism
//
// Based on original code by: Floren Gazpoz
// Original source: https://www.youtube.com/watch?v=kQMwcyX4gC0
//
// Flight sequence:
//   1. setup(): arm the parachute, check sensors, calibrate the IMU,
//      then block until liftoff is detected.
//   2. loop(): detect apogee from barometric altitude and deploy the
//      parachute, with a minimum-time guard and a maximum-time backup.
//
// FIX #1: apogee tracking starts from the altitude measured at liftoff
// instead of 0 m, so a pressure offset can never trigger an early deployment.
// ============================================================

// ---------------- LIBRARIES ----------------

#include <MPU6050_tockn.h>
#include <Wire.h>
//#include <SPI.h>   // Needed only if SD logging is re-enabled
//#include <SD.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP3XX.h>
#include <Servo.h>

// ---------------- OBJECTS ----------------
Adafruit_BMP3XX bme;     // BMP388 barometer (the "bme" name is inherited from the original code)
MPU6050 mpu6050(Wire);
Servo monservo;          // Parachute release servo
//File myFile;           // SD log file (logging disabled)

// ---------------- FLIGHT VARIABLES ----------------
float acc = 0;           // Total acceleration magnitude, in g
float al = 0;            // Last recorded altitude peak, used to track the apogee (set at liftoff, FIX #1)
float apo = 0;           // Apogee: highest altitude reached so far, in m (set at liftoff, FIX #1)
int it = 0;              // Descent confirmation counter; the parachute deploys once it exceeds 15
int fonc = 1;            // Sensor check state: 1 = not yet checked, 2 = check passed
int lancement = 0;       // Number of high-acceleration samples seen; liftoff is confirmed at 5
float frequence = 20;    // Delay at the end of each loop, in ms (the actual loop period is longer
                         // because sensor reads and serial output also take time)

// Reference pressure in hPa, used for every altitude calculation in flight.
// Update it on launch day with the pressure measured on the launch field.
const float PRESSION_REF = 1022.8;

// Flight-time limits, measured from liftoff. Update these from each OpenRocket simulation.
const unsigned long TEMPS_MAX_VOL = 9000;  // Backup deployment time (9 s): the parachute opens even if no apogee is detected
const unsigned long TEMPS_MIN_VOL = 3000;  // Apogee detection is ignored before this time (3 s) to prevent early deployment
unsigned long tDecollage = 0;              // Liftoff time (millis())

// ---------------- PIN DEFINITIONS ----------------

const int PIN_SD_CS = 10;      // SD card chip-select pin (unused while SD logging is disabled)
const int parachuteArme = 2;   // Red "parachute armed" LED: HIGH while armed, LOW once deployed
const int redPin = 3;          // RGB LED channels
const int greenPin = 4;
const int bluePin = 5;
const int BROCHE_BUZZER = 6;
// The servo signal is on pin 7 (see monservo.attach() in setup()).

// ---------------- ACCELERATION AXES ----------------
// Latest accelerometer readings, in g
float ax = 0;
float ay = 0;
float az = 0;


// Set the RGB LED color (each channel 0-255).
// Note: on the Nano, only pins 3 and 5 support PWM, so the green
// channel (pin 4) is either fully on or fully off.
void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}

// Success signal: two short green flashes with matching beeps.
void bipSucces() {
  for (int i = 0; i < 1; i++) {   // Runs once; raise the limit to repeat the pattern
    setColor(0, 255, 0);
    digitalWrite(BROCHE_BUZZER, HIGH);
    delay(100);

    setColor(0, 0, 0);
    digitalWrite(BROCHE_BUZZER, LOW);
    delay(100);

    setColor(0, 255, 0);
    digitalWrite(BROCHE_BUZZER, HIGH);
    delay(100);

    setColor(0, 0, 0);
    digitalWrite(BROCHE_BUZZER, LOW);
  }
}

// Error signal: three beeps while the LED stays solid red.
void bipErreur() {
  for (int i = 0; i < 3; i++) {
    setColor(255, 0, 0);
    digitalWrite(BROCHE_BUZZER, HIGH);
    delay(200);

    setColor(255, 0, 0);
    digitalWrite(BROCHE_BUZZER, LOW);
    delay(200);
  }
}

// Recovery beacon, used after parachute deployment: red flashes and beeps
// that gradually lengthen from 50 ms to 400 ms, then start over.
// WARNING: this function never returns.
void bipsiren() {
  int duree = 50;   // Current on/off duration, in ms

  while (true) {
    setColor(255, 0, 0);
    digitalWrite(BROCHE_BUZZER, HIGH);
    delay(duree);

    setColor(0, 0, 0);
    digitalWrite(BROCHE_BUZZER, LOW);
    delay(duree);

    duree += 20;
    if (duree > 400) {
      duree = 50;
    }
  }
}


/* ============================================================
   PARACHUTE / SERVO CONTROL FUNCTIONS
   ============================================================ */

// Lock the parachute in place, light the "armed" LED, and confirm with a success signal.
void armementduparachute() {
  monservo.write(70);   // 70° = locked position
  digitalWrite(parachuteArme, HIGH);
  bipSucces();
}

// Release the parachute, then start the recovery beacon.
// WARNING: never returns, because bipsiren() loops forever.
void ouvertureduparachute() {
  monservo.write(170);  // 170° = release position
  delay(5000);          // Give the servo and parachute time to deploy before the beacon starts
  bipsiren();
}

/* ============================================================
   SETUP: INITIALIZATION, ARMING, SENSOR CHECKS, LAUNCH DETECTION
   ============================================================ */

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(parachuteArme, OUTPUT);
  pinMode(BROCHE_BUZZER, OUTPUT);
  monservo.attach(7);

  Serial.begin(115200);
  Wire.begin();
  mpu6050.begin();
  armementduparachute();
  digitalWrite(parachuteArme, HIGH);   // Redundant: armementduparachute() already sets this
  delay(2000);

  // TODO: add red LED blinking here


  // ---- Barometer check ----
  // On failure: error signal, then halt with the LED orange.
  if (!bme.begin_I2C(0x77)) {
    bipErreur();
    Serial.print("BMP");
    setColor(255, 100, 0);
    while (1);
  }

  // ---- SD card check (disabled, untested) ----
  // On failure: error signal, then halt with the LED magenta.
  //if (!SD.begin(PIN_SD_CS)) {
    //bipErreur();
    //Serial.println(F("SD"));
    //setColor(255, 0, 255);
    //while (1);
  //}
  //myFile = SD.open("vol.csv", FILE_WRITE);
  //if (!myFile) {
    //bipErreur();
    //Serial.println(F("SD fichier"));
    //setColor(255, 0, 255);
    //while (1);
  //}
  //myFile.println(F("t_s,altitude_m,pression_Pa,accZ_g"));   // CSV header
  //myFile.close();

  // ---- IMU calibration ----
  // LED light blue during calibration. The rocket must stay perfectly still.
  setColor(0, 100, 255);

  mpu6050.calcGyroOffsets(true);

  delay(1000);

  // ---- Sensor sanity check ----
  // At rest, the accelerometer should read about 1 g (gravity only), and the
  // barometer should return a positive altitude.
  // Note: the altitude test uses standard sea-level pressure (1013.25 hPa), so it
  // can fail near sea level on a high-pressure day, when the computed altitude
  // drops below 0.
  // On failure: error signal, then halt with the LED blue.
  mpu6050.update();
  ax = mpu6050.getAccX();
  ay = mpu6050.getAccY();
  az = mpu6050.getAccZ();
  acc = sqrt(ax*ax + ay*ay + az*az);

  if (acc > 0.8 and acc < 1.2 and bme.readAltitude(1013.25) > 0 and fonc == 1) {
    fonc += 1;
    Serial.println(fonc);
    bipSucces();
  }
  else if (fonc == 1) {
    Serial.print(acc);
    bipErreur();
    setColor(0, 0, 255);
    Serial.print("broken");
    while (1);
  }

  // Startup banner
  Serial.println(F(R"ART(
   _                                            _    __ _ _      _   _            _ _   _
  | |_  __ ___ _____   __ _   __ _ ___  ___  __| |  / _| (_)__ _| |_| |_  __ __ _(_) |_| |_
  | ' \/ _` \ V / -_) / _` | / _` / _ \/ _ \/ _` | |  _| | / _` | ' \  _| \ V  V / |  _| ' \
  |_||_\__,_|\_/\___| \__,_| \__, \___/\___/\__,_| |_| |_|_\__, |_||_\__|  \_/\_/|_|\__|_||_|
                            |___/                         |___/

    ░███    ░█████████ ░████████                   ░████     ░██
    ░██░██         ░██  ░██    ░██                 ░██ ░██  ░████
  ░██  ░██       ░██   ░██    ░██                ░██ ░████   ░██
  ░█████████    ░███    ░████████      ░██████    ░██░██░██   ░██
  ░██    ░██   ░██      ░██     ░██               ░████ ░██   ░██
  ░██    ░██  ░██       ░██     ░██                ░██ ░██    ░██
  ░██    ░██ ░█████████ ░█████████                  ░████   ░██████
  )ART"));

  // ---- Wait for liftoff ----
  // Blocks until 5 samples exceed 1.8 g. The samples do not need to be
  // consecutive, so a few bumps during handling can add up toward the count.
  while (lancement < 5) {
    mpu6050.update();
    ax = mpu6050.getAccX();
    ay = mpu6050.getAccY();
    az = mpu6050.getAccZ();
    acc = sqrt(ax*ax + ay*ay + az*az);
    Serial.println(acc);
    if (acc > 1.8) {
      lancement += 1;
    }
  }
  tDecollage = millis();   // Liftoff confirmed: start the flight timer

  // ---- FIX #1: apogee reference at liftoff ----
  // Start peak tracking from the altitude measured at liftoff instead of 0 m,
  // so that whatever the pressure entered, the descent counter can never run
  // while the rocket is still climbing.
  al = bme.readAltitude(PRESSION_REF);
  apo = al;
}


/* ============================================================
   MAIN LOOP: APOGEE DETECTION AND PARACHUTE DEPLOYMENT
   ============================================================ */

void loop() {
  setColor(255, 255, 0);   // Yellow = in flight
  mpu6050.update();

  // ----------------------------------------------------------------------------
  // Sensor readings
  // ----------------------------------------------------------------------------

  ax = mpu6050.getAccX();
  ay = mpu6050.getAccY();
  az = mpu6050.getAccZ();
  acc = sqrt(ax*ax + ay*ay + az*az);


  float altitude = bme.readAltitude(PRESSION_REF);  // Same reference pressure as at liftoff

  // ----------------------------------------------------------------------------
  // Maximum flight time (backup)
  // Deploys the parachute after TEMPS_MAX_VOL even if no apogee has been detected.
  // ----------------------------------------------------------------------------


  if (millis() - tDecollage >= TEMPS_MAX_VOL) {
    digitalWrite(parachuteArme, LOW);
    ouvertureduparachute();   // Never returns
  }


  // ----------------------------------------------------------------------------
  // Minimum flight time
  // Apogee detection stays inactive until TEMPS_MIN_VOL, so that pressure
  // disturbances during the powered phase cannot trigger an early deployment.
  // ----------------------------------------------------------------------------

  bool volAssezLong = (millis() - tDecollage >= TEMPS_MIN_VOL);

  // ----------------------------------------------------------------------------
  // Apogee detection from barometric altitude
  // ----------------------------------------------------------------------------

  // Record a new peak only when the altitude rises more than 2 m above the
  // previous one, which filters out sensor noise.
  if (altitude > (al + 2)) {
    al = altitude;
    apo = al;
  }

  // Count samples taken more than 2 m below the apogee. Samples that are not
  // below it reduce the count, so isolated noisy readings cancel out.
  if ((altitude + 2) < apo && volAssezLong) {
    it++;
  }
  else if (it > 0) {
    it--;
  }

  // Descent confirmed: deploy the parachute.
  if (it > 15) {
    digitalWrite(parachuteArme, LOW);
    ouvertureduparachute();   // Never returns, so the two resets below are never reached
    it = 0;
    apo = 0;
  }

  // ----------------------------------------------------------------------------
  // Serial output of flight data (for ground testing)
  // ----------------------------------------------------------------------------

  Serial.print(F("alt : "));
  Serial.print(altitude, 2);
  Serial.println(F(" m"));

  Serial.print(F("apo : "));
  Serial.print(apo, 2);
  Serial.println(F(" m"));

  Serial.print(F("it  : "));
  Serial.println(it);

  // ----------------------------------------------------------------------------
  // SD card logging (disabled, untested)
  // Appends one CSV line per loop: time, altitude, pressure (Pa), Z acceleration (g).
  // ----------------------------------------------------------------------------

  //myFile = SD.open("vol.csv", FILE_WRITE);
  //if (myFile) {
    //myFile.print(duree, 2);
    //myFile.print(',');
    //myFile.print(altitude, 2);
    //myFile.print(',');
    //myFile.print(bme.pressure, 1);
    //myFile.print(',');
    //myFile.println(az, 3);
    //myFile.close();
  //}


  delay(frequence);
}