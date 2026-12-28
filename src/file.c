#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include "berry.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int max_words;
static int max_units;

void get_bflist() {
  if (berry.dir_change) {
    struct dirent *de;
    struct stat info;

    DIR *dr = opendir(berry.dir);

    berry.dir_change = FALSE;
    berry.index = 1;

    chdir(berry.dir);

    int i = 1;
    while ((de = readdir(dr)) != NULL) {
      if (de->d_name[0] != '.') {
        strncpy(berry.list[i], de->d_name, sizeof(berry.list[i]));

        if (strlen(de->d_name) > max_words) {
          max_words = strlen(de->d_name);
        }

        stat(de->d_name, &info);
        if (S_ISREG(info.st_mode)) {
          char unit[UNIT_MAX];
          get_unit(info.st_size, unit);

          strncpy(berry.unit[i], unit, sizeof(berry.unit[i]));
        }
        i++;
      }
    }
    berry.index_max = i;

    closedir(dr);
    fetch_dir();

    bwarn("Loaded directory.");
  } else {
    fetch_dir();
  }
}

void fetch_dir() {
  struct stat info;

  bprint("%s%s%s%s\n", BOLD_H, DIR_H, berry.dir, END_H);
  for (int i = 1; i < berry.index_max; i++) {
    if ((berry.index_max < (get_ws(ROW) - 1)) || (i >= berry.index && i < berry.index + (get_ws(ROW) - 2))) {
      bprint_dir(i);
    }
  }

  if (!status.warning) {
    char bar[PATH_MAX + 256];
    if (berry.index != 1) {
      stat(berry.curr, &info);
      if (S_ISREG(info.st_mode)) {
        char cmd[PATH_MAX];
        get_info(cmd, berry.curr);

        snprintf(bar, sizeof(bar), "%d/%d %s", berry.index, berry.index_max - 1, cmd);
      } else {
        snprintf(bar, sizeof(bar), "%d/%d %s", berry.index, berry.index_max - 1, berry.curr);
      }
    } else {
      snprintf(bar, sizeof(bar), "Empty.");
    }
    bwarn(bar);
  }
}

void bprint_dir(int index) {
  struct stat info;

  stat(berry.list[index], &info);
  if (S_ISDIR(info.st_mode)) {

    lstat(berry.list[index], &info);
    if (S_ISLNK(info.st_mode))
      berry.emoji ? bprint("⛓ %s", LNKD_H) : bprint(LNKD_H);
    else
      berry.emoji ? bprint("📁%s", DIR_H) : bprint(DIR_H);
    
    if (berry.index == index) {
      bprint(CURR_H);
      strncpy(berry.curr, berry.list[index], NAME_MAX);
    }

    bprint("%s/%s\n", berry.list[index], END_H);
  } else {
    int align = (max_words - strlen(berry.list[index])) +
                (max_units - strlen(berry.unit[index]));

    lstat(berry.list[index], &info);
    if (S_ISLNK(info.st_mode))
      berry.emoji ? bprint("🔗%s", LNK_H) : bprint(LNK_H);
    else if (info.st_mode & S_IXUSR)
      berry.emoji ? bprint("⚙ %s", USER_H) : bprint(USER_H);
    else
      berry.emoji ? bprint("📄") : NULL;
    
    if (berry.index == index) {
      bprint(CURR_H);
      strncpy(berry.curr, berry.list[index], NAME_MAX);
    }

    bprint("%s%s\n", berry.list[index], END_H);
  }
}

void check_file() {
  struct stat info;

  stat(berry.curr, &info);
  if (!status.executing && !status.removing && !status.renaming) {
    if (S_ISDIR(info.st_mode)) {
      if (access(berry.curr, R_OK) == 0) {
        get_bdir(berry.curr);
        berry.index = 1;
      } else {
        bwarn("Permission denied.");
      }
    } else {
      if (berry.editor) {
        snprintf(berry.exec_cmd, PATH_MAX, "%s %s", berry.editor_name, berry.curr);
        status.executing = TRUE;
      } else {
        bwarn("Could not find editor. [see 'berry -h' to learn how to set it.]");
      }
    }
  } else {
    if (status.removing) {
      if (S_ISDIR(info.st_mode)) {
        if (rmdir(berry.curr) == 0) {
          berry.dir_change = TRUE;
        } else {
          bwarn("Could not remove directory.");
        }
      } else {
        FILE *fp;

        if ((fp = fopen(berry.curr, "r"))) {
          if (remove(berry.curr) == 0)
            berry.dir_change = TRUE;

          fclose(fp);
        } else {
          bwarn("Could not delete file.");
        }
      }
      status.removing = FALSE;
    } else if (status.renaming) {
      if ((rename(berry.curr, berry.ren) == 0)) {
        berry.dir_change = TRUE;
      } else {
        bwarn("Could not rename.");
      }
      status.renaming = FALSE;
    }
    status.executing = FALSE;
  }
}

void get_unit(int st_size, char *unit) {
  if (st_size < 1000)
    snprintf(unit, UNIT_MAX, "%d B", st_size);
  else if (st_size >= 1000 && st_size < 1000000)
    snprintf(unit, UNIT_MAX, "%.1f K", (float)st_size / 1000);
  else if (st_size >= 1000000 && st_size < 1000000000)
    snprintf(unit, UNIT_MAX, "%.1f M", (float)st_size / 1000000);
  else
    snprintf(unit, UNIT_MAX, "%.1f G", (float)st_size / 1000000000);

  if (strlen(unit) > max_units)
    max_units = strlen(unit);
}

void get_bdir(char *path) {
  DIR *dr = opendir(path);

  if (dr) {
    char *curr = realpath(path, NULL);
    strncpy(berry.dir, curr, PATH_MAX);
    free(curr);

    berry.dir_change = TRUE;

    closedir(dr);
  } else {
    bexit("Could not find directory.\n");
  }
}
