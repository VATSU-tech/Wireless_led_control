#include <Arduino.h>
#include <WebLed.h>

WebLed webLed(WebLed::Config("VATSU-LED", "123456789", 80));

void setup() {
  Serial.begin(115200);
  webLed.addLed("LAMPE 1", D4);
  webLed.addLed("LAMPE 2", D1);
  webLed.begin();
  Serial.print("Adresse IP : ");
  Serial.println(webLed.ip());
}

void loop() {
  webLed.handle();
}
