#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200112L
#endif

#include "berry.h"

#include <dirent.h>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <termios.h>
#include <unistd.h>

#define CONFIG_MAX 128

char dir[PATH_MAX] = ".";
int dir_change = TRUE;

char f_curr[NAME_MAX];
char f_ren[NAME_MAX];
char f_list[INDEX_MAX][PATH_MAX];
char f_unit[INDEX_MAX][NAME_MAX];
int f_index = 1;
int m_index = 1;

char host[HOST_NAME_MAX];
char user[LOGIN_NAME_MAX];

char max_words[NAME_MAX];
char max_units[NAME_MAX];

char editor[PATH_MAX];
char bar[PATH_MAX];

char execute_cmd[PATH_MAX];
int e_active;
char warning_msg[1024];
int w_active;

char config_path[PATH_MAX];
int config_valid;

int has_editor = FALSE;
int has_chafa = FALSE;
int has_config = FALSE;
int has_emoji = FALSE;

int is_removing = FALSE;
int is_renaming = FALSE;
int is_running = TRUE;

static void init();
static void set_keys();
static void check_current();
static void get_config_file();

static void get_config_file() {
  FILE *fp;

  if (strlen(config_path) != 0) {
    if ((fp = fopen(config_path, "r"))) {
      has_config = TRUE;
    } else {
      bexit("Could not find configuration file.\n");
    }
  } else {
    struct passwd *passwdEnt = getpwuid(getuid());
    char *home = passwdEnt->pw_dir;

    if ((fp = fopen(strcat(home, "/.config/berry/config"), "r"))) {
      has_config = TRUE;
    }
  }
  if (has_config) {
    char buf[256];

    while (fgets(buf, 256, fp) != NULL) {
      if (strstr(buf, "[berry.config]"))
        config_valid = TRUE;

      if (config_valid) {
        if (strstr(buf, "chafa_enable = y"))
          has_chafa = TRUE;
        else if (strstr(buf, "emoji_enable = y"))
          has_emoji = TRUE;
        else if (strstr(buf, "editor = ")) {
          sscanf(buf + strlen("editor = "), "%s", editor);
          has_editor = TRUE;
        }
      }
    }

    fclose(fp);
  }
}

static void init() {
  init_ui();

  while (is_running) {
    bprint(CLEAR_H);
    get_bflist(dir);

    if (e_active)
      system(execute_cmd);

    bprint(CURHI_H);

    if (w_active) {
      move_cursor(get_ws(ROW));

      bprint("%s%s%s%s", BOLD_H, DIR_H, warning_msg, END_H);
      w_active = FALSE;
    }

    move_cursor(f_index + 1);
    set_keys();
  }

  reset_ui();
  bprint("%s%s", CLEAR_H, CURRE_H);
}

static void set_keys() {
  char c;
  read(STDIN_FILENO, &c, 1);

  switch (c) {
  case AC_UP:
    if (f_index != 1)
      f_index--;
    break;
  case AC_DOWN:
    if ((f_index + 1) != m_index)
      f_index++;
    break;
  case AC_SELECT:
    check_current();
    break;
  case AC_SELECT_S:
    check_current();
    break;
  case AC_DELETE:
    if (m_index != 1) {
      struct stat info;

      stat(f_curr, &info);
      if (S_ISDIR(info.st_mode)) {
        bwarn("Are you sure you want to delete this directory? [ENTER]");
      } else {
        bwarn("Are you sure you want to delete this file? [ENTER]");
      }
      is_removing = TRUE;
    }
    break;
  case AC_RENAME:
    if (m_index != 1) {
      struct stat info;

      move_cursor(get_ws(ROW));
      bprint("\033[2K%sRename to: ", DIR_H);

      char buf[NAME_MAX];
      reset_ui();
      scanf("%s", f_ren);
      init_ui();
      stat(f_curr, &info);
      if (S_ISDIR(info.st_mode)) {
        bwarn("Are you sure you want to rename this directory? [ENTER]");
      } else {
        bwarn("Are you sure you want to rename this file? [ENTER]");
      }

      is_renaming = TRUE;
    }
    break;
  case AC_EXECUTE:
    if (m_index != 1) {
      struct stat info;

      stat(f_curr, &info);
      if (info.st_mode & S_IXUSR) {
        char sh[PATH_MAX];

        snprintf(sh, sizeof(sh), "exec 2>/dev/null ./%s &", f_curr);
        system(sh);
      }
    }
    break;
  case AC_UPPER_D:
    e_active = FALSE;
    if (strcmp(dir, "/") != 0) {
      get_bdir(strcat(dir, "/../"));
    }
    f_index = 1;
    break;
  case AC_ESC:
    e_active = FALSE;
    break;
  case AC_QUIT:
    is_running = FALSE;
    break;
  }
}

static void check_current() {
  struct stat info;

  const char *ext = strrchr(f_curr, '.');
  stat(f_curr, &info);
  if (m_index != 1) {
    if (S_ISDIR(info.st_mode)) {
      check_dir();
    } else if (ext != NULL && ((strcmp(ext, ".png") == 0) || (strcmp(ext, ".webp") == 0) || (strcmp(ext, ".jpg") == 0) || (strcmp(ext, ".jpeg") == 0)) && is_removing != TRUE && is_renaming != TRUE) {
      if (has_chafa != FALSE && !(system("which chafa > /dev/null 2>&1"))) {
        snprintf(execute_cmd, sizeof(execute_cmd), "chafa -s %dx%d --align right '%s'", get_ws(COL) / 2, get_ws(ROW) / 2, f_curr);
        e_active = TRUE;
      } else {
        bwarn("Could not find chafa. [see 'berry -h' to learn how to set it.]");
      }
    } else if (S_ISREG(info.st_mode)) {
      check_file();
    }
  }
}

int main(int argc, char *argv[]) {
  char c;
  while ((c = getopt(argc, argv, "hp:c:")) != -1) {
    switch (c) {
    case 'h':
      bexit("usage: berry [-p PATH] [-c CONFIG] [-h]\n");
      break;
    case 'p':
      strncpy(dir, optarg, sizeof(dir));
      break;
    case 'c':
      strncpy(config_path, optarg, sizeof(config_path));
      break;
    }
  }

  get_bdir(dir);

  getlogin_r(user, sizeof(user));
  gethostname(host, sizeof(host));

  get_config_file();

  init();
}
