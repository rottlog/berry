#include <limits.h>

#include "util.h"
#include "file.h"

enum keys {
  /* Alphabet Keys */
  KEY_A           = 97,
  KEY_B           = 98,
  KEY_C           = 99,
  KEY_D           = 100,
  KEY_E           = 101,
  KEY_F           = 102,
  KEY_G           = 103,
  KEY_H           = 104,
  KEY_I           = 105,
  KEY_J           = 106,
  KEY_K           = 107,
  KEY_L           = 108,
  KEY_M           = 109,
  KEY_N           = 110,
  KEY_O           = 111,
  KEY_P           = 112,
  KEY_Q           = 113,
  KEY_R           = 114,
  KEY_S           = 115,
  KEY_T           = 116,
  KEY_U           = 117,
  KEY_V           = 118,
  KEY_W           = 119,
  KEY_X           = 120,
  KEY_Y           = 121,
  KEY_Z           = 122,
  /* Special Keys */
  KEY_ESC         = 27,
  KEY_ENTER       = 10,
  /* Arrow Keys */
  KEY_ARROW_UP    = 65,
  KEY_ARROW_DOWN  = 66,
  KEY_ARROW_RIGHT = 67,
  KEY_ARROW_LEFT  = 68,
};

enum actions {
  AC_QUIT     = KEY_Q,
  AC_UPPER_D  = KEY_ARROW_LEFT,
  AC_SELECT_S = KEY_ARROW_RIGHT,
  AC_DELETE   = KEY_D,
  AC_SELECT   = KEY_ENTER,
  AC_RENAME   = KEY_N,
  AC_EXECUTE  = KEY_E,
  AC_ESC      = KEY_ESC,
  AC_UP       = KEY_ARROW_UP,
  AC_DOWN     = KEY_ARROW_DOWN
};

#define ROW   0
#define COL   1

#define TRUE  1
#define FALSE 0
