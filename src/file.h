#include <limits.h>

#define INDEX_MAX  (1 << 14)
#define UNIT_MAX   256

extern char dir[PATH_MAX];
extern int dir_change;

extern char f_curr[NAME_MAX];
extern char f_ren[NAME_MAX];
extern char f_list[INDEX_MAX][PATH_MAX];
extern char f_unit[INDEX_MAX][NAME_MAX];
extern int f_index; extern int m_index;

extern char max_words[NAME_MAX];
extern char max_units[NAME_MAX];

extern int has_editor;
extern int has_emoji;

extern int is_removing;
extern int is_renaming;

void fetch_dir();
void check_file(); void check_dir();
void bprint_dir(int index);
void get_bdir(char *path);
void get_unit(int st_size, char *unit);
void get_bflist(char *dir);
