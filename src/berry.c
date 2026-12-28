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

Berry berry;
Status status;

typedef struct {
  char path[PATH_MAX];
  int valid;
  int has;
} Config;

static Config config;

static void init();
static void set_keys();
static void check_current();
static void get_config_file();

static void get_config_file() {
  FILE *fp;

  if (strlen(config.path) != 0) {
    if ((fp = fopen(config.path, "r"))) {
      config.has = TRUE;
    } else {
      bexit("Could not find configuration file.\n");
    }
  } else {
    struct passwd *passwdEnt = getpwuid(getuid());
    char *home = passwdEnt->pw_dir;

    if ((fp = fopen(strcat(home, "/.config/berry/config"), "r"))) {
      config.has = TRUE;
    }
  }
  if (config.has) {
    char buf[256];

    while (fgets(buf, 256, fp) != NULL) {
      if (strstr(buf, "[berry.config]"))
        config.valid = TRUE;

      if (config.valid) {
        if (strstr(buf, "chafa_enable = y"))
          berry.chafa = TRUE;
        else if (strstr(buf, "emoji_enable = y"))
          berry.emoji = TRUE;
        else if (strstr(buf, "editor = ")) {
          sscanf(buf + strlen("editor = "), "%s", berry.editor_name);
          berry.editor = TRUE;
        }
      }
    }

    fclose(fp);
  }
}

static void init() {
  init_ui();

  status.running = TRUE;

  while (status.running) {
    bprint(CLEAR_H);

    get_bflist();

    if (status.executing)
      system(berry.exec_cmd);

    bprint(CURHI_H);

    if (status.warning) {
      move_cursor(get_ws(ROW));

      bprint("%s%s%s%s", BOLD_H, DIR_H, berry.warn_msg, END_H);
      status.warning = FALSE;
    }

    move_cursor(berry.index + 1);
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
    if (berry.index != 1)
      berry.index--;
    break;
  case AC_DOWN:
    if ((berry.index + 1) != berry.index_max)
      berry.index++;
    break;
  case AC_SELECT:
    check_current();
    break;
  case AC_SELECT_S:
    check_current();
    break;
  case AC_DELETE:
    if (berry.index != 1) {
      struct stat info;

      stat(berry.curr, &info);
      if (S_ISDIR(info.st_mode)) {
        bwarn("Are you sure you want to delete this directory? [ENTER]");
      } else {
        bwarn("Are you sure you want to delete this file? [ENTER]");
      }
      status.removing = TRUE;
    }
    break;
  case AC_RENAME:
    if (berry.index_max != 1) {
      struct stat info;

      move_cursor(get_ws(ROW));
      bprint("\033[2K%sRename to: ", DIR_H);

      reset_ui();
      scanf("%s", berry.ren);
      init_ui();
      stat(berry.curr, &info);
      if (S_ISDIR(info.st_mode)) {
        bwarn("Are you sure you want to rename this directory? [ENTER]");
      } else {
        bwarn("Are you sure you want to rename this file? [ENTER]");
      }

      status.renaming = TRUE;
    }
    break;
  case AC_EXECUTE:
    if (berry.index_max != 1) {
      struct stat info;

      stat(berry.curr, &info);
      if (info.st_mode & S_IXUSR) {
        char sh[PATH_MAX];
        snprintf(sh, sizeof(sh), "exec 2>/dev/null ./%s", berry.curr);
        system(sh);
      }
    }
    break;
  case AC_UPPER_D:
    status.executing = FALSE;
    if (strcmp(berry.dir, "/") != 0) {
      get_bdir(strcat(berry.dir, "/../"));
    }
    berry.index = 1;
    break;
  case AC_ESC:
    status.executing = FALSE;
    break;
  case AC_QUIT:
    status.running = FALSE;
    break;
  }
}

static void check_current() {
  struct stat info;

  const char *ext = strrchr(berry.curr, '.');
  stat(berry.curr, &info);
  if (berry.index_max != 1) {
    if (S_ISDIR(info.st_mode)) {
      check_file();
    } else if (ext != NULL && ((strcmp(ext, ".png") == 0) || (strcmp(ext, ".webp") == 0) || (strcmp(ext, ".jpg") == 0) || (strcmp(ext, ".jpeg") == 0)) && !status.removing && !status.renaming) {
      if (!berry.chafa && !(system("which chafa > /dev/null 2>&1"))) {
        snprintf(berry.exec_cmd, PATH_MAX, "chafa -s %dx%d --align right '%s'", get_ws(COL) / 2, get_ws(ROW) / 2, berry.curr);
        status.executing = TRUE;
      } else {
        bwarn("Could not find chafa. [see 'berry -h' to learn how to set it.]");
      }
    } else if (S_ISREG(info.st_mode)) {
      check_file();
    }
  }
}

void bwarn(char *msg) {
  strncpy(berry.warn_msg, msg, sizeof(berry.warn_msg));
  status.warning = TRUE;
}

int main(int argc, char *argv[]) {
  char c;
  while ((c = getopt(argc, argv, "hp:c:")) != -1) {
    switch (c) {
    case 'h':
      bexit("usage: berry [-p PATH] [-c CONFIG] [-h]\n");
      break;
    case 'p':
      strncpy(berry.dir, optarg, sizeof(berry.dir));
      break;
    case 'c':
      strncpy(config.path, optarg, sizeof(config.path));
      break;
    }
  }

  if (strlen(berry.dir) == 0)
    get_bdir(".");
  else
    get_bdir(berry.dir);

  get_config_file();

  berry.index = 1;
  berry.index_max = 1;

  init();
}
