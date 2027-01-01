#ifndef PARSER_H
#define PARSER_H

#define COMMAND_INPUT_SIZE 128

typedef struct {
  char verb[COMMAND_INPUT_SIZE];
  char direct_object[COMMAND_INPUT_SIZE];
  char preposition[COMMAND_INPUT_SIZE];
  char indirect_object[COMMAND_INPUT_SIZE];
} Command;

// Parse a null-terminated input string. Missing components are empty strings.
// Inputs longer than COMMAND_INPUT_SIZE - 1 bytes return an empty command.
Command parse_command(const char *input);

#endif
