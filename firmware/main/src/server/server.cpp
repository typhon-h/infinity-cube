#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "server.h"
#include <ESPmDNS.h>

#include "routes/backdoor.server.h"
#include "routes/base.server.h"
#include "routes/led.server.h"

#include "../../userpreferences.h"
#include "../../debug.h"

AsyncWebServer server(PORT); // Reference to web server

/**
 * @brief Connect to network and assign routes
 *
 */
void server_setup()
{
  if (connectWifi())
  {
    MDNS.begin(DEVICE_MDNS);

    server.begin(); // Async so determines best core to run on based on load

    MDNS.addService("http", "tcp", PORT);

    // Define routes
    backdoor_routes(&server);
    base_routes(&server);
    led_routes(&server);
  }
}

/**
 * @brief Boot a SoftAP server
 *
 * @return true if successful, false otherwise
 */
boolean connectSoftAP()
{
  WiFi.mode(WIFI_AP); // Set WiFi mode to Access Point

  bool state = WiFi.softAP(DEVICE_NAME);

  if (state)
  {
    DEBUG("Access Point Enabled\n");
    DEBUG("IP address: ");
    DEBUG("%s\n", WiFi.softAPIP().toString().c_str());
  }
  else
  {
    DEBUG("Something went wrong...\n");
    DEBUG("Could not initialise Access Point\n");
  }

  return state;
}

/**
 * @brief Establish WIFI connection - Boots SoftAP if credentials invalid
 *
 * @return true if successful, false otherwise
 */
boolean connectWifi()
{
  boolean state = true;

  WiFi.mode(WIFI_STA);

  preferences.begin(DEVICE_NAME, READ_ONLY);
  WiFi.begin(preferences.getString(SSID_PREF, ""), preferences.getString(PASSWORD_PREF, ""));
  preferences.end();

  DEBUG("\nConnecting to WiFi\n");
  // Wait for connection
  DEBUG("Connecting...");

  int i = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    DEBUG(".");

    if (i > 20)
    {
      state = false;
      break;
    }
    i++;
  }

  if (state)
  {
    DEBUG("\nConnected to ");
    DEBUG("%s\n", WiFi.SSID());
    DEBUG("IP address: ");
    DEBUG("%s\n", WiFi.localIP().toString().c_str());
  }
  else
  {
    DEBUG("Connection Failed\n\n");
    WiFi.disconnect();

    state = connectSoftAP();
  }
  delay(100);
  return state;
}