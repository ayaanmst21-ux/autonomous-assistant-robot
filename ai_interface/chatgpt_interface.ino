#include "config.h"
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

// ── Wi-Fi + API credentials loaded from config.h ─────────────────────────────
// Never hardcode credentials here — see config.example.h for setup instructions
const char* ssid     = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* apiKey   = OPENAI_API_KEY;

// ── OpenAI API settings ───────────────────────────────────────────────────────
const String apiUrl = "/v1/chat/completions";
String finalPayload = "";
bool initialPrompt  = true;

WiFiClientSecure client;

void setup() {
    Serial.begin(115200);

    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print('.');
        delay(1000);
    }
    Serial.println("\nConnected!");
    Serial.println("Type a message and press Enter:");

    client.setInsecure();  // Bypass SSL certificate verification (ESP8266 limitation)
}

void loop() {
    if (Serial.available() > 0) {
        String prompt = Serial.readStringUntil('\n');
        prompt.trim();

        if (prompt.length() == 0) return;

        Serial.print("YOU: ");
        Serial.println(prompt);
        chatGptCall(prompt);
    }
    delay(1);
}

void chatGptCall(String payload) {
    if (!client.connect("api.openai.com", 443)) {
        Serial.println("Connection to OpenAI failed");
        return;
    }

    // Build request — maintain conversation history for multi-turn context
    String requestPayload;
    if (initialPrompt) {
        requestPayload = "{\"model\":\"gpt-3.5-turbo\",\"messages\":[{\"role\":\"user\",\"content\":\"" + payload + "\"}]}";
        initialPrompt = false;
    } else {
        requestPayload = finalPayload + ",{\"role\":\"user\",\"content\":\"" + payload + "\"}]}";
    }

    // Send HTTP POST request
    client.println("POST " + apiUrl + " HTTP/1.1");
    client.println("Host: api.openai.com");
    client.println("Authorization: Bearer " + String(apiKey));
    client.println("Content-Type: application/json");
    client.println("Content-Length: " + String(requestPayload.length()));
    client.println("Connection: close");
    client.println();
    client.println(requestPayload);

    // Read response headers
    String responseHeader = "";
    String responseBody   = "";

    while (client.connected()) {
        String line = client.readStringUntil('\n');
        responseHeader += line + "\n";
        if (line == "\r") break;  // End of headers
    }

    // Read response body
    while (client.available()) {
        responseBody += client.readString();
    }

    // Parse and print the assistant's reply
    if (responseHeader.indexOf("HTTP/1.1 200 OK") != -1) {
        DynamicJsonDocument jsonDoc(2048);
        DeserializationError error = deserializeJson(jsonDoc, responseBody);

        if (error) {
            Serial.print("JSON parse error: ");
            Serial.println(error.c_str());
            client.stop();
            return;
        }

        String outputText = jsonDoc["choices"][0]["message"]["content"];
        outputText.trim();
        Serial.print("R2-D2: ");
        Serial.println(outputText);

        // Append assistant reply to conversation history
        String returnResponse = "{\"role\":\"assistant\",\"content\":\"" + outputText + "\"}";
        finalPayload = removeEndBracket(finalPayload) + "," + returnResponse;

    } else {
        Serial.println("API error: " + responseHeader);
    }

    client.stop();
    delay(2000);  // Avoid hitting OpenAI rate limits
}

// Helper: strip the closing ]} from the accumulated conversation payload
String removeEndBracket(String original) {
    return original.substring(0, original.length() - 2);
}
