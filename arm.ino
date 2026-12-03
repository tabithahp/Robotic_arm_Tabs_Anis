#include <ESP32Servo.h>
#include <wire.h>
#include <ArduinoBLE.h>

// Custom UUIDs (just made up, keep them matching on both sketches)
BLEService ledService("19b10000-e8f2-537e-4f6c-d104768a1214");
BLEByteCharacteristic ledCharacteristic("19b10001-e8f2-537e-4f6c-d104768a1214",
                                        BLERead | BLEWrite);


Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40); //servo board

Servo SERVOb; //base servo, larger tourque
Servo SERVOs; //shoulder servo, larger tourque
Servo SERVOa; //arm servo
Servo SERVOw; //Wrist servo
Servo SERVOwr; //rotational wrist servo
Servo SERVOg; //servo gripper

const uint8_t base     = 0;
const uint8_t shoulder = 1;
const uint8_t elbow    = 2; //assignments to channels on the board
const uint8_t wrist  = 3;
const uint8_t wristR  = 4;
const uint8_t gripper  = 5;

ServoMin = 600;
servoMax = 2400;


void setup() {
  Serial.begin(115200);
  Wire.begin(); //esp32 uses A4 and A5 as SCL and SDA no assignment needed

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);  //nominal internal oscillator
  pwm.setPWMFreq(50);                    //standard 50 Hz servo frame
  delay(10);
  
  for (uint8_t ch = 0; ch < 6; ch++) { //home all servos
    setAngle(ch, 90);
  }
  delay(1000);

    if (!BLE.begin()) {
    Serial.println("Starting BLE failed!");
    while (1);
  }

  BLE.setLocalName("Arm-Peripheral");
  BLE.setAdvertisedService(ledService);
  ledService.addCharacteristic(ledCharacteristic);
  BLE.addService(ledService);
  ledCharacteristic.writeValue(0);

  BLE.advertise();
  Serial.println("Peripheral advertising, waiting for connections...");

}

void loop() {


}
