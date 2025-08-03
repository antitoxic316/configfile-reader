#ifndef _CONFIG_FILE_H_
#define _CONFIG_FILE_H_

#include <stdio.h>

typedef enum {
  UNDEFINED_OPTION,
  WRONG_VALUE,
  NO_ERROR
} syntax_err_type;

typedef struct ConfOptionRule_ ConfOptionRule;
typedef struct ConfOption_ ConfOption;
typedef struct ConfFileSyntaxErr_ ConfFileSyntaxErr;
typedef struct ProgramConfig_ ProgramConfig;



struct ConfOption_ {
  char *name;
  char **vals;
  ConfOption opts[];
};

struct ConfFileSyntaxErr_ {
  int errc;
  char **errv;
  syntax_err_type err_type;
};

struct ConfOptionRule_ {
  char *name; // utf-8 string ending with null char
  char **allwd_vals; // regex pattern string
  ConfOptionRule allwd_opts[];
};

struct ProgramConfig_ {
  ConfOption *opts;
};

const ConfOptionRule valid_options[] = {
  {"test", {"",}, // no value
    {
      {"child-test", {"opt2", "opt1"}, NULL}, // enum option
      {"child-test2", {"opt3", "opt4"}, NULL}, // enum option
    }
  },
  {"test2", {"01-10"}, // numeric option
    {
      {"child-test", {"",}, NULL}, //flag option
    }
  },
  {"test-no-child", {"val1", "val2"}, NULL}
};

extern ProgramConfig program_conf;

// returns 0 if everything is ok, non zero otherwise
int config_file_test_syntax(FILE *conf_fd, ConfFileSyntaxErr *err_detail);

void config_file_log_syntax_errors(ConfFileSyntaxErr *err_detail);

int config_file_read(FILE *conf_fd, ConfFileSyntaxErr *err);

#endif