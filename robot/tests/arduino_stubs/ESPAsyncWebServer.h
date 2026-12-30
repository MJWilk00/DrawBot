#pragma once
#include <Arduino.h>
enum AwsEventType { WS_EVT_CONNECT, WS_EVT_DISCONNECT, WS_EVT_PING, WS_EVT_PONG, WS_EVT_ERROR, WS_EVT_DATA };
enum { WS_TEXT = 1 };
enum { HTTP_GET = 1 };
struct AwsFrameInfo {
  uint8_t message_opcode;
  uint32_t num;
  uint8_t final, masked, opcode;
  uint64_t len;
  uint8_t mask[4];
  uint64_t index;
};
struct AsyncWebSocketClient;
struct AsyncWebSocket {
  typedef std::function<void(AsyncWebSocket*, AsyncWebSocketClient*, AwsEventType, void*, uint8_t*, size_t)> Handler;
  explicit AsyncWebSocket(const char*);
  void onEvent(Handler);
  int textAll(const char*);
  size_t count() const;
  bool availableForWriteAll();
  void cleanupClients(uint16_t maxClients = 8);
};
struct AsyncWebServerRequest {
  void send(int code, const char* type, const uint8_t* content, size_t length);
};
struct AsyncWebServer {
  explicit AsyncWebServer(uint16_t);
  void addHandler(AsyncWebSocket*);
  void on(const char*, int, std::function<void(AsyncWebServerRequest*)>);
  void begin();
};
