

#define pinENA 12
#define pinA1 14
#define pinA2 27

#define pinENB 33
#define pinB1 26
#define pinB2 25

void initialSetup() {
  // Used pinMode
  pinMode(pinENA, OUTPUT);
  pinMode(pinA1, OUTPUT);
  pinMode(pinA2, OUTPUT);

  pinMode(pinENB, OUTPUT);
  pinMode(pinB1, OUTPUT);
  pinMode(pinB2, OUTPUT);
}

ControllerPtr myControllers[BP32_MAX_GAMEPADS];



// This callback gets called any time a new gamepad is connected.
// Up to 4 gamepads can be connected at the same time.
void onConnectedController(ControllerPtr ctl) {
    bool foundEmptySlot = false;
    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == nullptr) {
            Serial.printf("CALLBACK: Controller is connected, index=%d\n", i);
            // Additionally, you can get certain gamepad properties like:
            // Model, VID, PID, BTAddr, flags, etc.
            ControllerProperties properties = ctl->getProperties();
            Serial.printf("Controller model: %s, VID=0x%04x, PID=0x%04x\n", ctl->getModelName().c_str(), properties.vendor_id,
                           properties.product_id);
            myControllers[i] = ctl;
            foundEmptySlot = true;
            break;
        }
    }
    if (!foundEmptySlot) {
        Serial.println("CALLBACK: Controller connected, but could not found empty slot");
    }
}

void onDisconnectedController(ControllerPtr ctl) {
    bool foundController = false;

    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
        if (myControllers[i] == ctl) {
            Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
            myControllers[i] = nullptr;
            foundController = true;
            break;
        }
    }

    if (!foundController) {
        Serial.println("CALLBACK: Controller disconnected, but not found in myControllers");
    }
}

void dumpGamepad(ControllerPtr ctl) {
    Serial.printf(
        "idx=%d, buttons: 0x%04x, axis L: %4d, %4d, "
        "misc: 0x%02x\n",
        ctl->index(),        // Controller Index
        // ctl->dpad(),         // D-pad
        ctl->buttons(),      // bitmask of pressed buttons
        // ctl->axisX(),        // (-511 - 512) left X Axis
        ctl->axisY(),        // (-511 - 512) left Y axis
        // ctl->axisRX(),       // (-511 - 512) right X axis
        ctl->axisRY(),       // (-511 - 512) right Y axis
        // ctl->brake(),        // (0 - 1023): brake button
        // ctl->throttle(),     // (0 - 1023): throttle (AKA gas) button
        ctl->miscButtons()  // bitmask of pressed "misc" buttons
        // ctl->gyroX(),        // Gyro X
        // ctl->gyroY(),        // Gyro Y
        // ctl->gyroZ(),        // Gyro Z
        // ctl->accelX(),       // Accelerometer X
        // ctl->accelY(),       // Accelerometer Y
        // ctl->accelZ()        // Accelerometer Z
    );
}

void processGamepad(ControllerPtr ctl) {
  int joystickY = ctl->axisY(); // Analog kiri axis Y
  int joystickRY = ctl->axisRY(); // Analog kanan axis Y
  bool XPressed = ctl->buttons() == 0x0001; // Button X

  float moveY = dynamicValue(joystickY, 1.0) * -1;
  float moveRY = dynamicValue(joystickRY, 1.0) * -1;

  motionMotor(pinA1, pinA2, moveY);
  motionMotor(pinB1, pinB2, moveRY);
  
  dumpGamepad(ctl);
}

void processControllers() {
    for (auto myController : myControllers) {
        if (myController && myController->isConnected() && myController->hasData()) {
            if (myController->isGamepad()) {
                processGamepad(myController);
            } else {
                Serial.println("Unsupported controller");
            }
        }
    }
}