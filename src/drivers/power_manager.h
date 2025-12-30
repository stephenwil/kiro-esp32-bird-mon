/*
 * Power Manager - Battery and Power State Management
 * 
 * Handles battery monitoring, power state transitions, and sleep management
 * for the ESP32 Bird Tracker system.
 */

#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/adc.h"
#include "../config/hardware_config.h"
#include "../config/system_config.h"

class PowerManager {
public:
  PowerManager();
  ~PowerManager();
  
  // Initialization and configuration
  bool initialize();
  bool isInitialized() const { return initialized; }
  void shutdown();
  
  // Power state management
  void updatePowerState();
  PowerState getCurrentPowerState() const { return currentPowerState; }
  bool enterSleepMode();
  bool enterDeepSleep(uint64_t sleep_time_us);
  bool wakeUp();
  bool shouldWakeUp();
  
  // Battery monitoring
  uint16_t getBatteryVoltage();
  uint8_t getBatteryPercentage();
  bool isLowBattery();
  bool isCriticalBattery();
  bool isExternalPowerConnected();
  
  // Power optimization
  void enablePeripheral(uint8_t peripheral);
  void disablePeripheral(uint8_t peripheral);
  void setCPUFrequency(uint32_t frequency);
  void optimizeForBatteryLife();
  void optimizeForPerformance();
  
  // Sleep configuration
  void setSleepTimeout(uint32_t timeout_ms);
  void setWakeInterval(uint32_t interval_ms);
  void enableWakeOnMotion(bool enable);
  void enableWakeOnTimer(bool enable);
  
  // Status and diagnostics
  uint32_t getUptime() const;
  uint32_t getTotalSleepTime() const { return totalSleepTime; }
  uint32_t getSleepCycles() const { return sleepCycles; }
  float getAveragePowerConsumption() const;
  const char* getLastError() const { return lastError; }

private:
  // Internal state
  bool initialized;
  PowerState currentPowerState;
  PowerState previousPowerState;
  uint32_t sleepTimeout;
  uint32_t wakeInterval;
  uint32_t lastActivityTime;
  uint32_t lastBatteryCheck;
  uint32_t totalSleepTime;
  uint32_t sleepCycles;
  uint16_t lastBatteryVoltage;
  bool externalPowerDetected;
  bool wakeOnMotionEnabled;
  bool wakeOnTimerEnabled;
  char lastError[MAX_ERROR_MESSAGE];
  
  // Internal methods
  bool configurePowerPins();
  bool configureADC();
  uint16_t readBatteryVoltage();
  bool checkExternalPower();
  void updateBatteryStatus();
  void logPowerStateChange(PowerState newState);
  void setError(const char* error);
  
  // Power management constants
  static const uint32_t BATTERY_CHECK_INTERVAL = 30000;    // 30 seconds
  static const uint32_t POWER_STATE_UPDATE_INTERVAL = 1000; // 1 second
  static const uint16_t ADC_SAMPLES = 10;                   // ADC averaging samples
  static const uint32_t DEFAULT_SLEEP_TIMEOUT = 30000;     // 30 seconds
  static const uint32_t DEFAULT_WAKE_INTERVAL = 300000;    // 5 minutes
  
  // Peripheral control flags
  enum PeripheralFlags {
    PERIPHERAL_CAMERA = 0x01,
    PERIPHERAL_GPS = 0x02,
    PERIPHERAL_SD_CARD = 0x04,
    PERIPHERAL_WIFI = 0x08,
    PERIPHERAL_BLUETOOTH = 0x10
  };
  
  uint8_t enabledPeripherals;
};

#endif // POWER_MANAGER_H