float dynamicValue(int16_t rawValue, float exponent) {
  if (abs(rawValue) < 10) return 0;

  float normalize = (float)rawValue / 512.0;

  float sign = (normalize > 0) ? 1.0 : -1.0;

  return pow(fabs(normalize), exponent) * sign;
}

void motionMotor(int R, int L, int speed) {
  digitalWrite(pinENA, HIGH);
  digitalWrite(pinENB, HIGH);
  
  if (speed < 0) {
    analogWrite(L, -speed);
    analogWrite(R, 0);
  } else if (speed > 0) {
    analogWrite(R, speed);
    analogWrite(L, 0);
  } else {
    analogWrite(L, 0);
    analogWrite(R, 0);
  }
}
