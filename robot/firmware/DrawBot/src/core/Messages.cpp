#include "Messages.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace drawbot {
namespace {

// Enough JSON for flat messages: finds "key" followed by a colon and a text.
bool textValue(const char* json, const char* key, char* out, size_t size) {
  const size_t n = strlen(key);
  for (const char* p = strchr(json, '"'); p; p = strchr(p + 1, '"')) {
    if (strncmp(p + 1, key, n) != 0 || p[n + 1] != '"') continue;
    const char* v = p + n + 2;
    while (*v == ' ') v++;
    if (*v != ':') continue;
    v++;
    while (*v == ' ') v++;
    if (*v != '"') return false;
    const char* end = strchr(++v, '"');
    if (!end || size_t(end - v) >= size) return false;
    memcpy(out, v, end - v);
    out[end - v] = 0;
    return true;
  }
  return false;
}

// Appends text and never writes past the end.
class Writer {
 public:
  Writer(char* out, size_t size) : out_(out), left_(size) { if (size) out[0] = 0; }
  void add(const char* format, ...) {
    va_list args;
    va_start(args, format);
    const int n = vsnprintf(out_, left_, format, args);
    va_end(args);
    const size_t used = n < 0 ? 0 : (size_t(n) < left_ ? size_t(n) : (left_ ? left_ - 1 : 0));
    out_ += used;
    left_ -= used;
  }

 private:
  char* out_;
  size_t left_;
};

int to255(float v) { return v <= 0 ? 0 : v >= 1 ? 255 : int(v * 255 + 0.5f); }

}  // namespace

Messages::Reply Messages::receive(const char* json, bool remote, uint32_t nowMs) {
  if (remote) {
    heardAt_ = nowMs;
    watching_ = true;
  }
  char type[16], a[24], b[24];
  if (!textValue(json, "type", type, sizeof type)) return Reply::None;

  if (strcmp(type, "hello") == 0) return Reply::Info;
  if (strcmp(type, "stop") == 0) {
    robot_.stop();
  } else if (strcmp(type, "start") == 0) {
    robot_.start(nowMs);
  } else if (strcmp(type, "set_color") == 0) {
    ColorName c;
    if (textValue(json, "color", a, sizeof a) && colorFromText(a, c)) robot_.selectColor(c);
  } else if (strcmp(type, "learn") == 0) {
    if (!textValue(json, "what", a, sizeof a)) return Reply::None;
    if (strcmp(a, "paper") == 0) robot_.learnPaper();
    if (strcmp(a, "line") == 0) robot_.learnLine();
  } else if (strcmp(type, "test_straight") == 0) {
    robot_.testStraight(nowMs);
  } else if (strcmp(type, "attachment") == 0) {
    if (textValue(json, "id", a, sizeof a) && textValue(json, "action", b, sizeof b))
      robot_.runAttachment(a, b);
  } else {
    return Reply::None;  // ping, or something newer than this program
  }
  return Reply::Status;
}

void Messages::disconnected() {
  watching_ = false;
  robot_.stop();
}

void Messages::update(uint32_t nowMs) {
  if (watching_ && nowMs - heardAt_ > robot_.config().linkTimeoutMs) disconnected();
}

void Messages::writeInfo(char* out, size_t size) const {
  Writer w(out, size);
  // Without "colors" the page offers red, blue, green and black by itself.
  w.add("{\"type\":\"info\",\"name\":\"DrawBot\",\"version\":1,\"attachments\":[");
  for (int i = 0; i < robot_.attachmentCount(); i++) {
    const Attachment& a = robot_.attachment(i);
    w.add("%s{\"id\":\"%s\",\"name\":\"%s\",\"actions\":[", i ? "," : "", a.id(), a.title());
    for (int k = 0; k < a.actionCount(); k++)
      w.add("%s{\"id\":\"%s\",\"name\":\"%s\"}", k ? "," : "", a.action(k).id, a.action(k).title);
    w.add("]}");
  }
  w.add("]}");
}

void Messages::writeStatus(char* out, size_t size) const {
  const LineView& v = robot_.view();
  Writer w(out, size);
  w.add("{\"type\":\"status\",\"state\":\"%s\",\"target\":\"%s\",\"seen\":\"%s\",\"rgb\":[%d,%d,%d]",
        stateText(robot_.state()), colorText(robot_.color()), v.seen, to255(v.rgb.r), to255(v.rgb.g), to255(v.rgb.b));
  if (robot_.distanceMm() == DistanceSensor::kNothingInRange) w.add(",\"distance_cm\":null");
  else w.add(",\"distance_cm\":%d", (robot_.distanceMm() + 5) / 10);
  w.add(",\"match\":%d", int(v.match * 100 + 0.5f));
  if (robot_.fault()[0]) w.add(",\"error\":\"%s\"", robot_.fault());
  bool any = false;
  for (int i = 0; i < robot_.attachmentCount(); i++) {
    const Attachment& a = robot_.attachment(i);
    if (a.finished() < 0) continue;
    w.add("%s\"%s\":\"%s\"", any ? "," : ",\"attachments\":{", a.id(), a.action(a.finished()).id);
    any = true;
  }
  w.add(any ? "}}" : "}");
}

}  // namespace drawbot
