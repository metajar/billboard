#include <M5StickCPlus2.h>
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "netdev.live";
const char* password = "password123";

// MQTT broker settings
const char* mqtt_server = "192.168.0.250";
const int mqtt_port = 1883;
const char* mqtt_topic = "IOT";

WiFiClient espClient;
PubSubClient client(espClient);

String lastMessage = "";

void setup_wifi() {
  M5.Lcd.println("Connecting WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    M5.Lcd.print(".");
  }
  
  M5.Lcd.println("\nWiFi connected");
  M5.Lcd.println(WiFi.localIP());
}

void printWrapped(String text, int charsPerLine) {
  while (text.length() > 0) {
    if (text.length() <= charsPerLine) {
      M5.Lcd.println(text);
      break;
    }
    
    // Find last space within the line limit
    int breakPoint = charsPerLine;
    for (int i = charsPerLine; i >= 0; i--) {
      if (text.charAt(i) == ' ') {
        breakPoint = i;
        break;
      }
    }
    
    M5.Lcd.println(text.substring(0, breakPoint));
    text = text.substring(breakPoint + 1);
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  lastMessage = "";
  for (unsigned int i = 0; i < length; i++) {
    lastMessage += (char)payload[i];
  }
  
  Serial.printf("Message on [%s]: %s\n", topic, lastMessage.c_str());
  
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(0, 0);
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(GREEN);
  M5.Lcd.println("MQTT Message:");
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(2);
  M5.Lcd.println();
  
  int charsPerLine = M5.Lcd.width() / 12;  // ~20 chars at size 2
  printWrapped(lastMessage, charsPerLine);
}

void reconnect() {
  while (!client.connected()) {
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setCursor(0, 0);
    M5.Lcd.println("Connecting MQTT...");
    
    String clientId = "M5Stick-" + String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      M5.Lcd.println("Connected!");
      client.subscribe(mqtt_topic);
      M5.Lcd.printf("Subscribed: %s\n", mqtt_topic);
      M5.Lcd.println("\nWaiting for msgs...");
    } else {
      M5.Lcd.printf("Failed, rc=%d\n", client.state());
      M5.Lcd.println("Retry in 5s...");
      delay(5000);
    }
  }
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  
  M5.Lcd.setRotation(3);
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(0, 0);
  M5.Lcd.setTextColor(WHITE);
  
  Serial.begin(115200);
  
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  
  delay(1000);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  
  M5.update();
  delay(10);
}