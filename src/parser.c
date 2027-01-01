#include "parser.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static const struct {
  const char *alias;
  const char *verb;
} VERB_ALIASES[] = {
    {"examine", "look"}, {"inspect", "look"}, {"take", "get"},
    {"grab", "get"},     {"shut", "close"},   {"inv", "inventory"},
    {"i", "inventory"},
};

static const char *const PREPOSITIONS[] = {
    "to", "with", "in", "into", "under", "on", "at", "from",
};

static const char *normalize_verb(const char *word) {
  for (size_t i = 0; i < sizeof(VERB_ALIASES) / sizeof(VERB_ALIASES[0]); i++) {
    if (strcmp(word, VERB_ALIASES[i].alias) == 0) {
      return VERB_ALIASES[i].verb;
    }
  }
  return word;
}

static bool is_preposition(const char *word) {
  for (size_t i = 0; i < sizeof(PREPOSITIONS) / sizeof(PREPOSITIONS[0]); i++) {
    if (strcmp(word, PREPOSITIONS[i]) == 0) {
      return true;
    }
  }
  return false;
}

static bool is_article(const char *word) {
  return strcmp(word, "a") == 0 || strcmp(word, "an") == 0 ||
         strcmp(word, "the") == 0;
}

// Read one lowercase word, keeping punctuation inside names such as "key-card".
static const char *next_word(const char *input, char word[COMMAND_INPUT_SIZE]) {
  while (isspace((unsigned char)*input)) {
    input++;
  }

  size_t length = 0;
  while (*input && !isspace((unsigned char)*input)) {
    word[length++] = (char)tolower((unsigned char)*input);
    input++;
  }
  while (length > 0 && strchr(".,!?", word[length - 1])) {
    length--;
  }
  word[length] = '\0';
  return input;
}

Command parse_command(const char *input) {
  Command command = {0};
  // Bound every word before scanning, including a single word filling the
  // input.
  size_t length = 0;
  while (length < COMMAND_INPUT_SIZE && input[length]) {
    length++;
  }
  if (length == COMMAND_INPUT_SIZE) {
    return command;
  }

  char word[COMMAND_INPUT_SIZE];
  char *object = command.direct_object;
  while (*input) {
    input = next_word(input, word);
    if (!*word) {
      continue;
    }

    if (!*command.verb) {
      snprintf(command.verb, sizeof(command.verb), "%s", normalize_verb(word));
    } else if (!*command.preposition && is_preposition(word)) {
      snprintf(command.preposition, sizeof(command.preposition), "%s", word);
      // A leading preposition introduces the direct object, as in "talk to".
      if (*command.direct_object) {
        object = command.indirect_object;
      }
    } else if (!is_article(word)) {
      // The final word of each phrase is the likely noun after its modifiers.
      snprintf(object, COMMAND_INPUT_SIZE, "%s", word);
    }
  }
  return command;
}
