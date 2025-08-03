#include "config_file.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static char *str_trim(char *str){
  char *res;

  int juice_len = 0;
  int juice_start = 0;
  int juice_end;

  char *str_p = str;

  uint8_t juice_started = 0;
  int i = 0;
  while(str_p[i]){
    if(str_p[i] == ' ' && juice_started){
      juice_len = i - juice_start;
      juice_end = i;
    }
    else if(str_p[i] != ' ' && !juice_started){
      juice_started = 1;
      juice_start = i;
    }
    i++;
  }

  if(juice_len == 0){
    return "";
  }

  res = malloc(juice_len);
  res = memcpy(res, str+juice_start, juice_len);

  return res;
}

int config_file_test_syntax(FILE *conf_file, ConfFileSyntaxErr *err){
  char *line = NULL;
  size_t len = 0;
  size_t read;

  if(!conf_file){
    return EXIT_FAILURE;
  }

  int8_t seen_root_opt = 0;

  while((read = getline(&line, &len, conf_file)) != 1) {
    for(int i = 0; i < read; i++){
      if(len == 0){
        // unexpected syntax
      }

      char *optname = strtok(line, ":");
      if(!optname){
        // unexpected syntax
      }
      optname = str_trim(optname);

      uint8_t is_name_valid = 0;
      for(int i = 0; i < ){
        ConfOptionRule *rule = &(valid_options[i]);
        if(!strcmp(rule, optname)){
          is_name_valid = 1;
          break;
        }
      }
      if(!is_name_valid){
        // not valid name, return error or ignore
      }

      // here it would be good to just set the value in the config
      // maybe i should do the cheking right at the config_file_read function
  }
}

int config_file_read(FILE *conf_file, ConfFileSyntaxErr *err){
  int ret;

  ret = config_file_test_syntax(conf_file, err);

  if(!ret) return ret;
}