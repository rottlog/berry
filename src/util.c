#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include "util.h"

#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

void init_ui() {
  struct termios ui;
  tcgetattr(STDIN_FILENO, &ui);
  ui.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &ui);
}

void reset_ui() {
  struct termios ui;
  tcgetattr(STDIN_FILENO, &ui);
  ui.c_lflag |= (ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &ui);
}

void move_cursor(int index) {
  bprint("\033[%d;1H", index);
  fflush(stdout);
}

int get_ws(int v) {
  struct winsize ws;
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
  if (v != 1) {
    return ws.ws_row;
  } else {
    return ws.ws_col;
  }
}

void get_info(char *cmd, char *curr) {
  FILE *fp;
  char ls[PATH_MAX];

  snprintf(ls, sizeof(ls), "ls -l 2>/dev/null '%s'", curr);
  fp = popen(ls, "r");

  fgets(cmd, PATH_MAX, fp);
  cmd[strcspn(cmd, "\n")] = 0;

  pclose(fp);
}

void bwarn(char *msg) {
  strncpy(warning_msg, msg, sizeof(warning_msg));
  w_active = 1;
}

void bprint(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  vprintf(fmt, ap);

  va_end(ap);
}

void bexit(const char *fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);

  va_end(ap);

  exit(1);
}
