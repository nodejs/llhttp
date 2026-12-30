#include <stdio.h>
#include <string.h>

#include "llhttp.h"

static int on_message_complete(llhttp_t* parser) {
  (*(int*) parser->data)++;
  return 0;
}

static int check_reset(llhttp_type_t type, llhttp_type_t direction) {
  llhttp_t parser;
  llhttp_settings_t settings;
  int messages = 0;

  llhttp_settings_init(&settings);
  settings.on_message_complete = on_message_complete;
  llhttp_init(&parser, type, &settings);
  parser.data = &messages;

  for (int i = 0; i < 3; i++) {
    const char* message = direction == HTTP_REQUEST ?
        "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n" :
        "HTTP/1.1 204 No Content\r\n\r\n";

    if (llhttp_execute(&parser, message, strlen(message)) != HPE_OK ||
        llhttp_get_type(&parser) != direction || messages != i + 1) {
      fprintf(stderr, "failed to parse message %d with type %d\n", i, type);
      return 1;
    }

    llhttp_reset(&parser);
    if (llhttp_get_type(&parser) != type || parser.data != &messages ||
        parser.settings != &settings) {
      fprintf(stderr, "reset did not restore parser type %d or settings\n", type);
      return 1;
    }
    if (type == HTTP_BOTH) {
      direction = direction == HTTP_REQUEST ? HTTP_RESPONSE : HTTP_REQUEST;
    }
  }
  return 0;
}

int main(void) {
  return check_reset(HTTP_BOTH, HTTP_REQUEST) ||
         check_reset(HTTP_BOTH, HTTP_RESPONSE) ||
         check_reset(HTTP_REQUEST, HTTP_REQUEST) ||
         check_reset(HTTP_RESPONSE, HTTP_RESPONSE);
}
