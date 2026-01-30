#include <ArduinoIoTCloud.h>           // Arduino IoT Cloud library
#include <Arduino_ConnectionHandler.h> // Connection handler library

const char DEVICE_LOGIN_NAME[]  = "DEVICE_LOGIN_NAME_PLACEHOLDER"; // Device login name

const char SSID[]               = SECRET_SSID;          // Network SSID (name)
const char PASS[]               = SECRET_OPTIONAL_PASS; // Network password (use for WPA, or use as key for WEP)
const char DEVICE_KEY[]  = SECRET_DEVICE_KEY;           // Secret device password


CloudLight Pump;     // Cloud variable for Pump
int Distance_Value;  // Cloud variable for Distance_Value
int USG_Value;       // Cloud variable for USG_Value
int Water_Level;     // Cloud variable for Water_Level

/**
@Brief Initializes the properties defined in the Thing
@Param none
@Return none
*/
void initProperties(){
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);                      // Set the device login name
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);                     // Set the device secret key
  ArduinoCloud.addProperty(Pump, Permission::Read);                // Add Pump property
  ArduinoCloud.addProperty(Distance_Value, Permission::Read);      // Add Distance_Value property
  ArduinoCloud.addProperty(USG_Value, Permission::Read);           // Add USG_Value property
  ArduinoCloud.addProperty(Water_Level, Permission::Read);         // Add Water_Level property
}

/**
@Brief Create the network connection object
@Param wiFiSSID - WiFi SSID
@Param wiFiPassword - WiFi Password
@Return WiFiConnectionHandler object
*/
WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
