/*
 * Power Manager Implementation
 */

#include "power_manager.h"

PowerManager::PowerManager() 
  : initialized(false)
  , currentPowerState(POWER_ACTIVE)
  , previousPowerState(POWER_ACTIVE)
  , sleepTimeout(DEFAULT_SLEEP_TIMEOUT)
  , wakeInterval(DEFAULT_WAKE_INTERVAL)
  , lastActivityTime(0)
  , lastBatteryCheck(0)
  , totalSleepTime(0)
  , sleepCycles(0)
  , lastBatteryVoltage(0)
  , externalPowerDetected(false)
  , wakeOnMotionEnabled(true)
  , wakeOnTimerEnabled(true)
  , enabledPeripherals(0xFF) {
  memset(lastError, 0, sizeof(lastError));
}

PowerManager::~PowerManager() {
  shutdown();
}

bool PowerManager::initialize() {
  if (initialized) {
    return true;
  }
  
  Serial.println("Initializing power manager...");
  
  // Configure power management pins
  if (!configurePowerPins()) {
    setError("Power pin configuration failed");
    return false;
  }
  
  // Configure ADC for battery monitoring
  if (!configureADC()) {
    setError("ADC configuration failed");
    return false;
  }
  
  // Set initial power state
  currentPowerState = POWER_ACTIVE;
  lastActivityTime = millis();
  lastBatteryCheck = millis();
  
  // Check for external power
  externalPowerDetected = checkExternalPower();
  
  // Read initial battery voltage
  lastBatteryVoltage = readBatteryVoltage();
  
  initialized = true;
  Serial.println("Power manager initialized successfully");
  Serial.printf("Battery voltage: %d mV, External power: %s\n", 
                lastBatteryVoltage, externalPowerDetected ? "Yes" : "No");
  
  return true;
}

bool PowerManager::configurePowerPins() {
  // Configure battery monitoring pin
  pinMode(BATTERY_ADC_PIN, INPUT);
  
  // Configure external power detection pin
  pinMode(EXTERNAL_PWR_PIN, INPUT_PULLUP);
  
  // Configure power LED pin
  pinMode(POWER_LED_PIN, OUTPUT);
  digitalWrite(POWER_LED_PIN, HIGH); // Turn on power LED
  
  return true;
}

bool PowerManager::configureADC() {
  // Configure ADC for battery voltage reading
  adc1_config_width(ADC_WIDTH_BIT_12);
  adc1_config_channel_atten(ADC1_CHANNEL_5, ADC_ATTEN_DB_11); // GPIO33 = ADC1_CHANNEL_5
  
  return true;
}

void PowerManager::shutdown() {
  if (initialized) {
    digitalWrite(POWER_LED_PIN, LOW); // Turn off power LED
    initialized = false;
    Serial.println("Power manager shutdown");
  }
}

void PowerManager::updatePowerState() {
  if (!initialized) {
    return;
  }
  
  uint32_t currentTime = millis();
  
  // Update battery status periodically
  if (currentTime - lastBatteryCheck >= BATTERY_CHECK_INTERVAL) {
    updateBatteryStatus();
    lastBatteryCheck = currentTime;
  }
  
  // Check for external power changes
  bool externalPower = checkExternalPower();
  if (externalPower != externalPowerDetected) {
    externalPowerDetected = externalPower;
    Serial.printf("External power %s\n", externalPower ? "connected" : "disconnected");
  }
  
  // Determine new power state
  PowerState newState = currentPowerState;
  
  if (isCriticalBattery() && !externalPowerDetected) {
    newState = POWER_CRITICAL;
  } else if (externalPowerDetected) {
    newState = POWER_EXTERNAL;
  } else if (currentTime - lastActivityTime >= sleepTimeout) {
    newState = POWER_SLEEP;
  } else {
    newState = POWER_ACTIVE;
  }
  
  // Update power state if changed
  if (newState != currentPowerState) {
    logPowerStateChange(newState);
    previousPowerState = currentPowerState;
    currentPowerState = newState;
  }
}

bool PowerManager::enterSleepMode() {
  if (!initialized) {
    return false;
  }
  
  Serial.println("Entering sleep mode...");
  
  // Disable non-essential peripherals
  disablePeripheral(PERIPHERAL_CAMERA);
  disablePeripheral(PERIPHERAL_WIFI);
  
  // Configure wake sources
  if (wakeOnTimerEnabled) {
    esp_sleep_enable_timer_wakeup(wakeInterval * 1000); // Convert ms to microseconds
  }
  
  if (wakeOnMotionEnabled) {
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_13, 1); // PIR sensor wake
  }
  
  // Enter light sleep
  uint32_t sleepStart = millis();
  esp_light_sleep_start();
  uint32_t sleepDuration = millis() - sleepStart;
  
  // Update sleep statistics
  totalSleepTime += sleepDuration;
  sleepCycles++;
  
  Serial.printf("Woke up after %d ms\n", sleepDuration);
  
  // Re-enable peripherals
  enablePeripheral(PERIPHERAL_CAMERA);
  
  return true;
}

bool PowerManager::enterDeepSleep(uint64_t sleep_time_us) {
  if (!initialized) {
    return false;
  }
  
  Serial.printf("Entering deep sleep for %llu microseconds...\n", sleep_time_us);
  
  // Configure wake sources
  esp_sleep_enable_timer_wakeup(sleep_time_us);
  
  if (wakeOnMotionEnabled) {
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_13, 1);
  }
  
  // Enter deep sleep (this will reset the ESP32)
  esp_deep_sleep_start();
  
  // This line should never be reached
  return false;
}

bool PowerManager::shouldWakeUp() {
  if (!initialized) {
    return false;
  }
  
  // Check if we should wake up from sleep mode
  return (currentPowerState == POWER_SLEEP) && 
         (millis() % wakeInterval < POWER_STATE_UPDATE_INTERVAL);
}

uint16_t PowerManager::getBatteryVoltage() {
  if (!initialized) {
    return 0;
  }
  
  return lastBatteryVoltage;
}

uint8_t PowerManager::getBatteryPercentage() {
  if (!initialized) {
    return 0;
  }
  
  // Convert voltage to percentage (simplified linear mapping)
  if (lastBatteryVoltage >= BATTERY_MAX_VOLTAGE) {
    return 100;
  } else if (lastBatteryVoltage <= BATTERY_MIN_VOLTAGE) {
    return 0;
  } else {
    uint16_t range = BATTERY_MAX_VOLTAGE - BATTERY_MIN_VOLTAGE;
    uint16_t current = lastBatteryVoltage - BATTERY_MIN_VOLTAGE;
    return (uint8_t)((current * 100) / range);
  }
}

bool PowerManager::isLowBattery() {
  return initialized && (lastBatteryVoltage <= LOW_BATTERY_WARNING);
}

bool PowerManager::isCriticalBattery() {
  return initialized && (lastBatteryVoltage <= BATTERY_MIN_VOLTAGE);
}

bool PowerManager::isExternalPowerConnected() {
  return initialized && externalPowerDetected;
}

uint16_t PowerManager::readBatteryVoltage() {
  if (!initialized) {
    return 0;
  }
  
  uint32_t adcSum = 0;
  
  // Take multiple samples for accuracy
  for (int i = 0; i < ADC_SAMPLES; i++) {
    adcSum += adc1_get_raw(ADC1_CHANNEL_5);
    delay(10);
  }
  
  uint32_t adcAverage = adcSum / ADC_SAMPLES;
  
  // Convert ADC reading to voltage (mV)
  // ADC reading is 12-bit (0-4095) for 0-3.3V with 11dB attenuation
  // With voltage divider (assuming 2:1 ratio for battery monitoring)
  uint16_t voltage = (adcAverage * 3300 * 2) / 4095;
  
  return voltage;
}

bool PowerManager::checkExternalPower() {
  if (!initialized) {
    return false;
  }
  
  // Read external power detection pin (active low)
  return digitalRead(EXTERNAL_PWR_PIN) == LOW;
}

void PowerManager::updateBatteryStatus() {
  lastBatteryVoltage = readBatteryVoltage();
  
  // Update power LED based on battery status
  if (isCriticalBattery()) {
    // Blink rapidly for critical battery
    digitalWrite(POWER_LED_PIN, (millis() / 200) % 2);
  } else if (isLowBattery()) {
    // Blink slowly for low battery
    digitalWrite(POWER_LED_PIN, (millis() / 1000) % 2);
  } else {
    // Solid on for normal battery
    digitalWrite(POWER_LED_PIN, HIGH);
  }
}

void PowerManager::logPowerStateChange(PowerState newState) {
  const char* stateNames[] = {"ACTIVE", "SLEEP", "DEEP_SLEEP", "CRITICAL", "EXTERNAL"};
  
  Serial.printf("Power state change: %s -> %s\n", 
                stateNames[currentPowerState], stateNames[newState]);
}

void PowerManager::enablePeripheral(uint8_t peripheral) {
  enabledPeripherals |= peripheral;
}

void PowerManager::disablePeripheral(uint8_t peripheral) {
  enabledPeripherals &= ~peripheral;
}

void PowerManager::setSleepTimeout(uint32_t timeout_ms) {
  sleepTimeout = timeout_ms;
}

void PowerManager::setWakeInterval(uint32_t interval_ms) {
  wakeInterval = interval_ms;
}

uint32_t PowerManager::getUptime() const {
  return millis() / 1000; // Convert to seconds
}

void PowerManager::setError(const char* error) {
  strncpy(lastError, error, sizeof(lastError) - 1);
  lastError[sizeof(lastError) - 1] = '\0';
  Serial.print("Power Manager Error: ");
  Serial.println(error);
}