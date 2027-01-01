#include "parser.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void check(const char *input, const char *verb, const char *direct,
                  const char *preposition, const char *indirect) {
  Command command = parse_command(input);
  assert(strcmp(command.verb, verb) == 0);
  assert(strcmp(command.direct_object, direct) == 0);
  assert(strcmp(command.preposition, preposition) == 0);
  assert(strcmp(command.indirect_object, indirect) == 0);
}

int main(void) {
  check("", "", "", "", "");
  check(" \t\r\n ", "", "", "", "");
  check("LOOK", "look", "", "", "");
  check("examine desk", "look", "desk", "", "");
  check("  InSpEcT\tAT  the old desk! ", "look", "desk", "at", "");
  check("get key", "get", "key", "", "");
  check("take a brass key from the top drawer", "get", "key", "from", "drawer");
  check("grab an apple", "get", "apple", "", "");
  check("open the door.", "open", "door", "", "");
  check("close window", "close", "window", "", "");
  check("shut the window", "close", "window", "", "");
  check("inventory", "inventory", "", "", "");
  check("inv", "inventory", "", "", "");
  check("I", "inventory", "", "", "");
  check("talk to the tall man", "talk", "man", "to", "");
  check("use a key-card on an old lock", "use", "key-card", "on", "lock");
  check("use pen with paper", "use", "pen", "with", "paper");
  check("look in box", "look", "box", "in", "");
  check("look into box", "look", "box", "into", "");
  check("look under bed", "look", "bed", "under", "");
  check("look at", "look", "", "at", "");
  check("use key with the", "use", "key", "with", "");
  check("look the", "look", "", "", "");
  check("use key on door with handle", "use", "key", "on", "handle");
  check("WAVE", "wave", "", "", "");
  check("n", "n", "", "", "");
  check("north", "north", "", "", "");

  char input[COMMAND_INPUT_SIZE + 1];
  memset(input, 'x', sizeof(input));
  input[COMMAND_INPUT_SIZE - 1] = '\0';
  check(input, input, "", "", "");
  memcpy(input, "get ", 4);
  check(input, "get", input + 4, "", "");
  input[COMMAND_INPUT_SIZE - 1] = 'x';
  input[COMMAND_INPUT_SIZE] = '\0';
  check(input, "", "", "", "");

  puts("Parser tests passed");
  return 0;
}
