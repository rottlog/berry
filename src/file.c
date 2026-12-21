#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200112L
#endif

#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include "file.h"
#include "util.h"

#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void get_bflist(char *dir) {
  if (dir_change != FALSE) {
    struct dirent *de;
    struct stat info;

    DIR *dr = opendir(dir);

    strncpy(max_words, "0", sizeof(max_words));
    dir_change = FALSE;
    f_index = 1;
    chdir(dir);

    int i = 1;
    while ((de = readdir(dr)) != NULL) {
      if (de->d_name[0] != '.') {
        strncpy(f_list[i], de->d_name, sizeof(f_list[i]));

        if (strlen(de->d_name) > strlen(max_words)) {
          strncpy(max_words, de->d_name, sizeof(max_words));
        }

        stat(de->d_name, &info);
        if (S_ISREG(info.st_mode)) {
          char unit[UNIT_MAX];
          get_unit(info.st_size, unit);

          strncpy(f_unit[i], unit, sizeof(f_unit[i]));
        }
        i++;
      }
    }
    m_index = i;

    closedir(dr);
    fetch_dir();

    bwarn("Loaded directory.");
  } else
    fetch_dir();
}

void fetch_dir() {
  struct stat info;

  bprint("%s%s@%s", USER_H, user, host);
  bprint("%s%s %s%s\n", BOLD_H, DIR_H, dir, END_H);
  for (int i = 1; i < m_index; i++) {
    if ((m_index < (get_ws(ROW) - 1)) ||
        (i >= f_index && i < f_index + (get_ws(ROW) - 2))) {
      bprint_dir(i);
    }
  }

  if (w_active != TRUE) {
    if (m_index != 1) {
      stat(f_curr, &info);
      if (S_ISREG(info.st_mode)) {
        char cmd[PATH_MAX];
        get_info(cmd, f_curr);

        snprintf(bar, sizeof(bar), "%d/%d %s", f_index, m_index - 1, cmd);
      } else {
        snprintf(bar, sizeof(bar), "%d/%d %s", f_index, m_index - 1, f_curr);
      }
    } else {
      snprintf(bar, sizeof(bar), "Empty.");
    }
    bwarn(bar);
  }
}

void bprint_dir(int index) {
  struct stat info;

  stat(f_list[index], &info);
  if (S_ISDIR(info.st_mode)) {

    lstat(f_list[index], &info);
    if (S_ISLNK(info.st_mode))
      has_emoji ? bprint("⛓ %s", LNKD_H) : bprint(LNKD_H);
    else
      has_emoji ? bprint("📁%s", DIR_H) : bprint(DIR_H);

    if (f_index == index) {
      bprint(CURR_H);
      strncpy(f_curr, f_list[index], sizeof(f_curr));
    }

    bprint("%s/%s\n", f_list[index], END_H);
  } else {
    int align = (strlen(max_words) - strlen(f_list[index])) + (strlen(max_units) - strlen(f_unit[index]));

    lstat(f_list[index], &info);
    if (S_ISLNK(info.st_mode))
      has_emoji ? bprint("🔗%s", LNK_H) : bprint(LNK_H);
    else if (info.st_mode & S_IXUSR)
      has_emoji ? bprint("⚙ %s", USER_H) : bprint(USER_H);
    else
      has_emoji ? bprint("📄") : NULL;

    if (f_index == index) {
      bprint(CURR_H);
      strncpy(f_curr, f_list[index], sizeof(f_curr));
    }

    bprint("%s%*c %s%s\n", f_list[index], align, ' ', f_unit[index], END_H);
  }
}

void check_dir() {
  if (is_removing != TRUE && is_renaming != TRUE) {
    if (access(f_curr, R_OK) == 0) {
      get_bdir(f_curr);
      f_index = 1;
    } else {
      bwarn("Permission denied.");
    }
  } else if (is_removing != FALSE) {
    if (rmdir(f_curr) == 0) {
      dir_change = TRUE;
    } else {
      bwarn("Could not remove directory.");
    }
    is_removing = FALSE;
  } else if (is_renaming != FALSE) {
    if ((rename(f_curr, f_ren) == 0)) {
      dir_change = TRUE;
    } else {
      bwarn("Could not rename directory.");
    }
    is_renaming = FALSE;
  }
}

void check_file() {
  if (e_active != TRUE && is_removing != TRUE && is_renaming != TRUE) {
    if (has_editor) {
      snprintf(execute_cmd, sizeof(execute_cmd), "%s %s", editor, f_curr);
      e_active = TRUE;
    } else {
      bwarn("Could not find editor. [see 'berry -h' to learn how to set it.]");
    }
  } else {
    if (is_removing != FALSE) {
      FILE *fp;

      if ((fp = fopen(f_curr, "w"))) {
        remove(f_curr);
        fclose(fp);

        dir_change = TRUE;
      } else {
        bwarn("Could not delete file.");
      }
      is_removing = FALSE;
    } else if (is_renaming != FALSE) {
      if ((rename(f_curr, f_ren) == 0)) {
        dir_change = TRUE;
      } else {
        bwarn("Could not rename file.");
      }
      is_renaming = FALSE;
    }
    e_active = FALSE;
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

  if (strlen(unit) > strlen(max_units))
    strncpy(max_units, unit, sizeof(max_units));
}

void get_bdir(char *path) {
  DIR *dr = opendir(dir);

  if (dr) {
    char *curr = realpath(path, NULL);
    strncpy(dir, curr, sizeof(dir));
    free(curr);

    dir_change = TRUE;

    closedir(dr);
  } else {
    bexit("Could not find directory.\n");
  }
}
