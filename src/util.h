#include <stdio.h>
#include <limits.h>
#include <stdarg.h>

#define CLEAR_H "\033c"
#define CURRE_H "\033[?25h"
#define CURHI_H "\033[?25l"
#define BOLD_H  "\033[1m"
#define CURR_H  "\033[7m\033[1m"
#define USER_H  "\033[32m"
#define DIR_H   "\033[34m"
#define LNKD_H  "\033[36m"
#define LNK_H   "\033[96m"
#define END_H   "\033[0m"

#define QUIT  113
#define UDIR  68
#define SDIR  67
#define DEL   100
#define SEL   10
#define REN   110
#define ESC   27
#define UP    65
#define DOWN  66

#define ROW   0
#define COL   1

#define TRUE  1
#define FALSE 0

extern char host[HOST_NAME_MAX];
extern char user[LOGIN_NAME_MAX];

extern char execute_cmd[PATH_MAX]; extern int e_active;
extern char warning_msg[1024]; extern int w_active;

extern char editor[PATH_MAX];
extern char bar[PATH_MAX];

void init_ui(); void reset_ui();
void move_cursor(int index);

int get_ws(int v);

void get_info(char *cmd, char *curr);
void bwarn(char *msg);
void bprint(const char *fmt, ...);
void wbprint(const char *fmt, ...);
void bexit(const char *fmt, ...);
