#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include <string.h>

#include "../core/Messages.h"
#include "PageHtml.h"

// The robot's own Wi-Fi network, the control page, and its messages at /ws.
// Libraries: "ESP Async WebServer" and "Async TCP", both by ESP32Async.
//
// The library calls onEvent from another task, so that only puts messages in a
// queue. The robot itself is touched only from update(), in the main loop.
class WifiLink {
 public:
  explicit WifiLink(drawbot::Messages& messages) : messages_(messages), server_(80), socket_("/ws") {}

  bool begin(const char* name, const char* password) {
    queue_ = xQueueCreate(16, sizeof(Item));
    if (!queue_ || !WiFi.softAP(name, password)) return false;
    socket_.onEvent([this](AsyncWebSocket*, AsyncWebSocketClient*, AwsEventType type, void* arg,
                           uint8_t* data, size_t length) { onEvent(type, arg, data, length); });
    server_.addHandler(&socket_);
    server_.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
      request->send(200, "text/html; charset=utf-8", reinterpret_cast<const uint8_t*>(kPageHtml),
                    sizeof(kPageHtml) - 1);
    });
    server_.begin();
    return true;
  }

  void update(uint32_t nowMs) {
    if (closed_) {
      closed_ = false;
      messages_.disconnected();
    }
    Item item;
    while (queue_ && xQueueReceive(queue_, &item, 0) == pdTRUE) {
      const drawbot::Messages::Reply reply = messages_.receive(item.text, true, nowMs);
      if (reply == drawbot::Messages::Reply::Info) sendInfo();
      if (reply != drawbot::Messages::Reply::None) sendStatus();
    }
    if (nowMs - statusAt_ >= 200) {
      statusAt_ = nowMs;
      sendStatus();
      socket_.cleanupClients();
    }
  }

 private:
  struct Item {
    char text[128];
  };

  void onEvent(AwsEventType type, void* arg, uint8_t* data, size_t length) {
    if (type == WS_EVT_DISCONNECT) closed_ = true;
    if (type != WS_EVT_DATA) return;
    const AwsFrameInfo* info = static_cast<AwsFrameInfo*>(arg);
    // Every message is short, so ignore anything split up or too long.
    if (!info->final || info->index != 0 || info->len != length || info->opcode != WS_TEXT) return;
    Item item;
    if (length >= sizeof item.text) return;
    memcpy(item.text, data, length);
    item.text[length] = 0;
    xQueueSend(queue_, &item, 0);
  }

  void sendInfo() {
    messages_.writeInfo(text_, sizeof text_);
    socket_.textAll(text_);
  }
  void sendStatus() {
    if (socket_.count() == 0 || !socket_.availableForWriteAll()) return;
    messages_.writeStatus(text_, sizeof text_);
    socket_.textAll(text_);
  }

  drawbot::Messages& messages_;
  AsyncWebServer server_;
  AsyncWebSocket socket_;
  QueueHandle_t queue_ = nullptr;
  volatile bool closed_ = false;
  uint32_t statusAt_ = 0;
  char text_[768];
};
