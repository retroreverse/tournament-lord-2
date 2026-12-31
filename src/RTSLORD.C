#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   RTSLORD.C                                                             *
 *                                                                         *
 *   The main object of T-LORD 2, the second game of the door on one       *
 *   system (RTSLORD2.DLL for Worldgroup NT):                              *
 *   start-up, the module interface block, the hot-key menus and the       *
 *   game's input routine, the player and configuration files, the         *
 *   fight screens and the jabber room.  This part of the file holds       *
 *   the start-up date text, the module interface block, the variables     *
 *   of all three objects (the other two use them through lord.h) and      *
 *   the prototypes of the file's own functions; the functions follow      *
 *   in address order.                                                     *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   RTSLORD.C                                                             *
 *                                                                         *
 *   The main object of the door game (RTSLORD2.DLL for The Major BBS):    *
 *   start-up, the module interface block, the hot-key menus and the       *
 *   game's input routine, the player and configuration files, the         *
 *   fight screens and the jabber room.  This part of the file holds       *
 *   the start-up date text, the module interface block, the variables     *
 *   of all three objects (the other two use them through lord.h) and      *
 *   the prototypes of the file's own functions; the functions follow      *
 *   in address order.                                                     *
 *                                                                         *
 **************************************************************************/
#endif

#define RTSLORD_OWNER

#include "gcomm.h"
#include "majorbbs.h"
#ifdef GCWINNT
#include "LORD.H"
#include "RTSLORD.H"
#else
#include "lord.h"
#include "rtslord.h"
#endif

/*--- prototypes of the file's own (STATIC) functions, in code order --------*/

STATIC void save_player_record(void);
#ifdef GCWINNT
STATIC int convert_player_records(void);
#endif
STATIC void load_config_file(void);
#ifdef GCWINNT

STATIC void send_string_to_channel(char *text);
STATIC char *pad_text_to_width(char *text, int width);
STATIC int show_question_page(char *fname);
#else
STATIC void register_in_mpsclunc(int modnum_arg, char* name);
STATIC void send_string_to_channel(char* text);
STATIC char* pad_text_to_width(char* text, int width);
STATIC int show_question_page(char* fname);
#endif
STATIC void new_day_rotation(void);
STATIC int turn_notice(void);
STATIC void show_opponent_fight_status(void);
STATIC int town_square_extra_commands(void);
STATIC int quit_to_fields_answer(void);
STATIC void prompt_for_scream(void);
STATIC int clear_and_show_menu(void);
STATIC int daily_entry_to_realm(void);
STATIC int new_player_name_entry(void);
STATIC int join_game_question(void);
STATIC int resume_saved_state(void);
STATIC char find_player_by_userid(void);
STATIC int jabber_attack_answer(void);
STATIC int slaughter_menu_command(void);
STATIC int other_places_command(void);
#ifdef GCWINNT
STATIC void announce_to_other_players(char *text);
#else
STATIC void announce_to_other_players(char* text);
#endif
STATIC void find_next_matching_name(void);
#ifdef GCWINNT
STATIC void read_record_from_file(char *rec_buf, char *path, int recno);
#else
STATIC void read_record_from_file(char* rec_buf, char* path, int recno);
#endif
STATIC int dispatch_screen_by_state(void);

/*--- the file's variables, in data-layout order (ds5:0000 on) ------------*/

/*
First the initialised data in source order: the pointer to the date text
and the module interface block.  The variables without an initialiser
follow from ds5:0041 to ds5:9E1B; the literals of the code start at
ds5:9E1C.
*/

#ifdef GCWINNT
char *lord_date = "02/06/97"; /* ds5:0000  build date text           */
#else
char* lord_date = "07/05/97"; /* ds5:0000  build date text           */
#endif

struct module lord_module = { /* callbacks and description registered with the host */
    /* ds5:0004  module interface block     */
    "",                              /*   name, from RTSLORD2.MDF at init    */
    game_logon_routine,              /*   user logon supplemental routine    */
    game_input_routine,              /*   input routine if selected          */
    NULL,                            /*   status-input routine               */
    redisplay_prompt_for_user,       /*   "injoth" routine for this module   */
    game_logoff_routine,             /*   user logoff supplemental routine   */
    (void (*)())game_hangup_routine, /*   hangup routine (lost carrier)  */
    NULL,                            /*   midnight cleanup routine           */
    NULL,                            /*   delete-account routine             */
    game_shutdown_routine            /*   finish-up (sys shutdown) routine   */
};

#ifdef GCWINNT
short ver_major;                 /* ds5:0042  version, major part (init)   */
short ver_minor;                 /* ds5:0044  version, minor part (init)   */
short barmaid_mate;              /* ds5:0046  barmaid's mate; -1 at 2:00B5   */
short bard_mate;                 /* ds5:0048  bard's mate; 0 at 2:00BB       */
short file_line;                 /* ds5:004A  a counter                      */
#else
char align_0041;                 /* ds5:0041  alignment filler, never touched */
int ver_major;                   /* ds5:0042  version, major part (init)   */
int ver_minor;                   /* ds5:0044  version, minor part (init)   */
int barmaid_mate;                /* ds5:0046  barmaid's mate; -1 at 2:00B5   */
int bard_mate;                   /* ds5:0048  bard's mate; 0 at 2:00BB       */
int file_line;                   /* ds5:004A  a counter                      */
#endif
char trace;                      /* ds5:004C  sysop trace flag (1 = on)   */
#ifdef GCWINNT
char finish_shown;               /* ds5:004E  a word set to 1 at 2:545B      */
#else
char align_004D;                 /* ds5:004D  alignment filler, never touched */
int finish_shown;                /* ds5:004E  a word set to 1 at 2:545B      */
#endif
struct slot3 warrior_ranks[400]; /* ds5:0050  table of 400 entries of 3 bytes*/
struct slot3 field_ranks[400];   /* ds5:0500  table of 400 entries of 3 bytes*/
struct slot3 inn_ranks[400];     /* ds5:09B0  table of 400 entries of 3 bytes*/
struct slot3 hero_ranks[400];    /* ds5:0E60  table of 400 entries of 3 bytes*/
char buf1310[255];               /* ds5:1310  text buffer of 255 bytes       */
char buf140f[255];               /* ds5:140F  text buffer of 255 bytes       */
char buf150e[255];               /* ds5:150E  text buffer of 255 bytes       */
char buf160d[255];               /* ds5:160D  text buffer of 255 bytes       */
#ifdef GCWINNT
struct chan *chan_base_a;        /* ds5:170C  channel records, one per line*/
struct chan *chan_base_b;        /* ds5:1710  a second array of channels  */
struct chan *chan_a;             /* ds5:1714  pointer to the current channel */
struct chan *chan_b;             /* ds5:1718  a second channel record      */
struct chan *oth_chan;           /* ds5:171C  chan_base_a+othusn, 2:0222     */
#else
struct chan* chan_base_a;        /* ds5:170C  channel records, one per line*/
struct chan* chan_base_b;        /* ds5:1710  a second array of channels  */
struct chan* chan_a;             /* ds5:1714  pointer to the current channel */
struct chan* chan_b;             /* ds5:1718  a second channel record      */
struct chan* oth_chan;           /* ds5:171C  chan_base_a+othusn, 2:0222     */
#endif
long today_num;                  /* ds5:1720  today's day number (today()) */
#ifdef GCWINNT
short top_acct;                  /* ds5:1724  list index of top player    */
#else
int top_acct;                    /* ds5:1724  list index of top player    */
#endif
char unused_buf1726[256];        /* ds5:1726  256-byte buffer, never touched */
struct cfg lordcfg;              /* ds5:1826  configuration record of LORDCFG*/
#ifndef GCWINNT
char align_2871;                 /* ds5:2871  alignment filler, never touched */
#endif
struct lent lordlist[400];       /* ds5:2872  list of 400 entries of 0x4A  */
char buf9c12[256];               /* ds5:9C12  text buffer of 256 bytes       */
#ifdef GCWINNT
char *plrblock;                  /* ds5:9D12  the player records, one per line*/
struct plyr *curplr;             /* ds5:9D16  the current player record    */
struct plyr *othplr;             /* ds5:9D1A  another player record        */
#else
char* plrblock;                  /* ds5:9D12  the player records, one per line*/
struct plyr* curplr;             /* ds5:9D16  the current player record    */
struct plyr* othplr;             /* ds5:9D1A  another player record        */
#endif
struct enemy enemyrec;           /* ds5:9D1E  record of LENEMY.DAT           */
#ifdef GCWINNT
short modnum;                    /* ds5:9E0E  register_module result         */
#else
char align_9E0D;                 /* ds5:9E0D  alignment filler, never touched */
int modnum;                      /* ds5:9E0E  register_module result         */
#endif
char unused_9E10[4];             /* ds5:9E10  four bytes, never touched */
#ifdef GCWINNT
FILE *msgfp;                     /* ds5:9E14  opnmsg result                  */
short last_acct;                 /* ds5:9E18  number of the last account  */
short acct_cnt;                  /* ds5:9E1A  accounts that hold a name   */
#else
FILE* msgfp;                     /* ds5:9E14  opnmsg result                  */
int last_acct;                   /* ds5:9E18  number of the last account  */
int acct_cnt;                    /* ds5:9E1A  accounts that hold a name   */
#endif

#ifdef GCWINNT
/*
Copies a Pascal-style string (a length byte, then the characters, no
terminator; the data files evidently come from a Pascal program) into
a C string.  The text is copied from src, then cut off after len
characters.  Returns dst.  Callers pass the record's length byte as len
and the address of the characters that follow it as src.
*/
/* Copy a length-delimited Pascal string into the caller's NUL-terminated
 * buffer. */
char *pascal_to_c_string(           /* Pascal string to C string            */
                         char *dst, /*   buffer that receives the text      */
#else
/*
Copies a Pascal-style string (a length byte, then the characters, no
terminator; the data files evidently come from a Pascal program) into
a C string.  The text is copied from src, then cut off after len
characters.  Returns dst.  Callers pass the record's length byte as len
and the address of the characters that follow it as src.
*/
/* Copy a length-delimited Pascal string into the caller's NUL-terminated
 * buffer. */
char* pascal_to_c_string(           /* Pascal string to C string            */
                         char* dst, /*   buffer that receives the text      */
#endif
                         unsigned char
                             len,   /*   length byte of the Pascal string   */
#ifdef GCWINNT
                         char *src) /*   first character of the Pascal text */
#else
                         char* src) /*   first character of the Pascal text */
#endif
{
  strcpy(dst, src);
  dst[len] = '\0';
  return (dst);
}

#ifdef GCWINNT
/*
Returns text padded for a column: the text is cut or extended to width
visible characters.  Colour codes in the text take up room in the string
but not on the screen, so the width asked of the padding routine is
widened by the number of characters the codes occupy.  The result is
built in a work buffer, passed through the colour-code translator and
returned.
*/
/* Pad or trim a display column by visible width, then translate colour
 * codes. */
char *pad_colored_text(            /* pad text to a visible width          */
                       char *text, /*   text, may hold colour codes        */
#else
/*
Returns text padded for a column: the text is cut or extended to width
visible characters.  Colour codes in the text take up room in the string
but not on the screen, so the width asked of the padding routine is
widened by the number of characters the codes occupy.  The result is
built in a work buffer, passed through the colour-code translator and
returned.
*/
/* Pad or trim a display column by visible width, then translate colour
 * codes. */
char* pad_colored_text(            /* pad text to a visible width          */
                       char* text, /*   text, may hold colour codes        */
#endif
                       int width)  /*   visible width wanted               */
{
  buf150e[0] = '\0';
  /* colour codes = whole length less the visible length */
  strcpy(buf150e,
         pad_text_to_width(
             text, strlen(text) - strlen(strip_color_codes(text)) + width));
  return (colour_to_ansi_buf1(buf150e));
}

#ifdef GCWINNT
/*
Loads PLAYER.DAT into the in-memory player list (lordlist) when the
module starts.  The file is a series of sizeof(struct chan)-byte records (the same
layout as the per-channel record).  For every record it fills one list
entry: the two names (converted from Pascal strings), the level and the
other figures the list screens show, and it remembers which entry
holds the top player (top_acct) and the entries with the special
values -3 and -2 (barmaid_mate and bard_mate).  If the account is
online right now, the live copy of its record is used instead of the
stored one.

A record with a level outside 1 to 12 is taken to mean the file is
damaged: reading stops there, the good records before it are copied to
PLAYER.BAK and that copy is put in place of PLAYER.DAT (the file copy
helper opens its first file to read and its second to write; the rest
of the damaged file is lost).  last_acct ends as the number of the last
account (the count minus one), acct_cnt as the number of accounts
with a name; both are -1 when there is no PLAYER.DAT.
*/
#else
/*
Loads PLAYER.DAT into the in-memory player list (lordlist) when the
module starts.  The file is a series of 0xEC-byte records (the same
layout as the per-channel record).  For every record it fills one list
entry: the two names (converted from Pascal strings), the level and the
other figures the list screens show, and it remembers which entry
holds the top player (top_acct) and the entries with the special
values -3 and -2 (barmaid_mate and bard_mate).  If the account is
online right now, the live copy of its record is used instead of the
stored one.

A record with a level outside 1 to 12 is taken to mean the file is
damaged: reading stops there, the good records before it are copied to
PLAYER.BAK and that copy is put in place of PLAYER.DAT (the file copy
helper opens its first file to read and its second to write; the rest
of the damaged file is lost).  last_acct ends as the number of the last
account (the count minus one), acct_cnt as the number of accounts
with a name; both are -1 when there is no PLAYER.DAT.
*/
#endif
/* Load PLAYER.DAT into the player list, preferring live records for online
 * accounts. */
void load_player_file(void) /* load PLAYER.DAT into the list        */
{
#ifdef GCWINNT
  do {
    FILE *fp;
    FILE *bakfp;
    long recsz;
    struct chan rec;
    char buf[30];
    char path[80], bakpath[80];
#else
  FILE* fp; /* open stream for this operation */
  volatile int cnt; /* (sic) counts records copied, never read; written
                       volatile only so the compiler keeps the
                       counter the original code increments */
  FILE* bakfp; /* backup file stream */
  long recsz; /* record size in bytes */
  struct chan rec; /* record buffer */
  char buf[30]; /* buffer used while loading player records */
  char path[80], bakpath[80]; /* pathname used for the file operation */
#endif

#ifdef GCWINNT
    /* nothing loaded yet; -1 means no entry of that kind found */
    acct_cnt = 0;
    barmaid_mate = -1;
    bard_mate = -1;
    sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
    fp = fopen(path, "rb");
    if (fp == NULL) {
      /* no player file: no accounts at all */
      last_acct = -1;
      acct_cnt = -1;
      top_acct = -1;
      return;
    }
    /* one record per account, sizeof(struct chan) bytes each, read until end of file */
    recsz = sizeof(struct chan);
    last_acct = 0;
    while (fread(&rec, (unsigned)recsz, 1, fp)) {
      if ((rec.level < 1) | (rec.level > 12)) {
        /* bad level: the file is damaged from here on; keep only
         the records before it (steps below) */
        last_acct--;
        goto repair; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (repair). */
      } else {
        /* a live player of this account: take the live record */
        for (othusn = 0; othusn < nterms; othusn++) {
          othplr = ptrblok(plrblock, othusn);
          oth_chan = chan_base_a + othusn;
          if (strlen(strip_color_codes(othplr->name)) > 2 &&
              othplr->acct == last_acct) {
            memcpy(&rec, oth_chan, sizeof(struct chan));
          }
        }
        /* the BBS user-id of this record, as a C string */
        pascal_to_c_string(buf, rec.userid_len, rec.userid);
        /* remember which accounts are wed to the barmaid (-3) and
         to the bard (-2) in the spouse field */
        if (rec.spouse == -3) {
          barmaid_mate = last_acct;
        }
        if (rec.spouse == -2) {
          bard_mate = last_acct;
        }
        /* track the account with the highest +0xE3 figure */
        if (lordlist[top_acct].player_kills < rec.player_kills) {
          top_acct = last_acct;
        }
        /* fill the list entry unless the account is excluded (the
         test routine decides) */
        if (!find_player_by_account(last_acct)) {
          strcpy(lordlist[last_acct].userid, buf);
          pascal_to_c_string(buf, rec.name_len, rec.name);
          strcpy(lordlist[last_acct].name, buf);
          if (strlen(buf) > 1) {
            acct_cnt++;
          }
          /* copy the figures the list screens show */
          /* the figures that the lists show are copied from the
           record */
          lordlist[last_acct].experience = rec.experience;
          lordlist[last_acct].dragon_kills = rec.dragon_kills;
          lordlist[last_acct].romance_count = rec.romance_count;
          lordlist[last_acct].sex = rec.sex;
          lordlist[last_acct].level = rec.level;
          lordlist[last_acct].player_kills = rec.player_kills;
          lordlist[last_acct].skill_class = rec.skill_class;
          lordlist[last_acct].room_rented = rec.room_rented;
          lordlist[last_acct].dead = rec.dead;
          lordlist[last_acct].dk_skill = rec.dk_skill;
          lordlist[last_acct].mystic_skill = rec.mystic_skill;
          lordlist[last_acct].thief_skill = rec.thief_skill;
          lordlist[last_acct].player_kills = rec.player_kills;
          lordlist[last_acct].spouse = rec.spouse;
        }
        /* one more player in the list */
        last_acct++;
#else
  /* nothing loaded yet; -1 means no entry of that kind found */
  acct_cnt = 0;
  barmaid_mate = -1;
  bard_mate = -1;
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
  fp = fopen(path, "rb");
  if (fp == NULL) {
    /* no player file: no accounts at all */
    last_acct = -1;
    acct_cnt = -1;
    top_acct = -1;
    return;
  }
  /* one record per account, 0xEC bytes each, read until end of file */
  recsz = 236;
  last_acct = 0;
  while (fread(&rec, (unsigned)recsz, 1, fp)) {
    if ((rec.level < 1) | (rec.level > 12)) {
      /* bad level: the file is damaged from here on; keep only
         the records before it (steps below) */
      last_acct--;
      fclose(fp);
      sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
      sprintf(bakpath, "RTSLORD%s\\PLAYER.BAK", GAME_NO);
      if (file_exists(path) == 0) {
        goto done;
#endif
      }
#ifndef GCWINNT
      /* read the file again from the start and copy the good
         records into PLAYER.BAK */
      fp = fopen(path, "rb");
      bakfp = fopen(bakpath, "wb");
      recsz = 236;
      cnt = 0; /* records copied; never read (sic) */
      goto copy;
    } else {
      /* a live player of this account: take the live record */
      for (othusn = 0; othusn < nterms; othusn++) {
        othplr = ptrblok(plrblock, othusn);
        oth_chan = chan_base_a + othusn;
        if (strlen(strip_color_codes(othplr->name)) > 2 &&
            othplr->acct == last_acct) {
          memcpy(&rec, oth_chan, 0xEC);
        }
      }
      /* the BBS user-id of this record, as a C string */
      pascal_to_c_string(buf, rec.userid_len, rec.userid);
      /* remember which accounts are wed to the barmaid (-3) and
         to the bard (-2) in the spouse field */
      if (rec.spouse == -3) {
        barmaid_mate = last_acct;
      }
      if (rec.spouse == -2) {
        bard_mate = last_acct;
      }
      /* track the account with the highest +0xE3 figure */
      if (lordlist[top_acct].player_kills < rec.player_kills) {
        top_acct = last_acct;
      }
      /* fill the list entry unless the account is excluded (the
         test routine decides) */
      if (!find_player_by_account(last_acct)) {
        strcpy(lordlist[last_acct].userid, buf);
        pascal_to_c_string(buf, rec.name_len, rec.name);
        strcpy(lordlist[last_acct].name, buf);
        if (strlen(buf) > 1) {
          acct_cnt++;
        }
        /* copy the figures the list screens show */
        /* the figures that the lists show are copied from the
           record */
        lordlist[last_acct].experience = rec.experience;
        lordlist[last_acct].dragon_kills = rec.dragon_kills;
        lordlist[last_acct].romance_count = rec.romance_count;
        lordlist[last_acct].sex = rec.sex;
        lordlist[last_acct].level = rec.level;
        lordlist[last_acct].player_kills = rec.player_kills;
        lordlist[last_acct].skill_class = rec.skill_class;
        lordlist[last_acct].room_rented = rec.room_rented;
        lordlist[last_acct].dead = rec.dead;
        lordlist[last_acct].dk_skill = rec.dk_skill;
        lordlist[last_acct].mystic_skill = rec.mystic_skill;
        lordlist[last_acct].thief_skill = rec.thief_skill;
        lordlist[last_acct].player_kills = rec.player_kills;
        lordlist[last_acct].spouse = rec.spouse;
      }
      /* one more player in the list */
      last_acct++;
#endif
    }
#ifdef GCWINNT
    fclose(fp);
    break;
  repair:
    fclose(fp);

    sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
    sprintf(bakpath, "RTSLORD%s\\PLAYER.BAK", LORD_INSTANCE);
    if (file_exists(path) == 0) {
#else
  }
  fclose(fp);
  goto done;
copy:
  /* write records to PLAYER.BAK until the first bad one */
  while (fread(&rec, (unsigned)recsz, 1, fp)) {
    if ((rec.level < 1) | (rec.level > 12)) {
#endif
      break;
    }
#ifdef GCWINNT
    /* read the file again from the start and copy the good
         records into PLAYER.BAK */
    fp = fopen(path, "rb");
    bakfp = fopen(bakpath, "wb");
    recsz = sizeof(struct chan);

    /* write records to PLAYER.BAK until the first bad one */
    while (fread(&rec, (unsigned)recsz, 1, fp)) {
      if ((rec.level < 1) | (rec.level > 12)) {
        break;
      }
      fwrite(&rec, (unsigned)recsz, 1, bakfp);
    }
    /* replace the damaged file with the good part (copy bakpath over path) */
    fclose(fp);
    fclose(bakfp);
    copy_file(bakpath, path);

  } while (0);

#else
    fwrite(&rec, (unsigned)recsz, 1, bakfp);
    cnt++;
  }
  /* replace the damaged file with the good part (copy bakpath over path) */
  fclose(fp);
  fclose(bakfp);
  copy_file(bakpath, path);
done:
#endif
  /* sysop trace line, then back from the count to the last number */
  if (trace == 1) {
    prf("Build says there are %s accounts", l2as((long)last_acct));
  }
  last_acct--;
}

#ifdef GCWINNT
/*
Tests whether a file exists by opening it for reading.  Returns 1 when
it can be opened, 0 when it cannot.  (sic) The file pointer is closed
even when the open failed.
*/
#else
/*
Tests whether a file exists by opening it for reading.  Returns 1 when
it can be opened, 0 when it cannot.  (sic) The file pointer is closed
even when the open failed.
*/
#endif
/* Tests whether a file exists by opening it for reading. */
char file_exists(            /* does the file exist?                 */
#ifdef GCWINNT
                 char *path) /*   file name                          */
#else
                 char* path) /*   file name                          */
#endif
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif

  fp = fopen(path, "rb");
  if (fp == NULL) {
    fclose(fp);
    return (0);
  }
  fclose(fp);
  return (1);
}

#ifdef GCWINNT
/*
Fills the list entry of the current player's account (lordlist) from the
current channel's record (chan_a): both names, the level and the other
figures the list screens show.  Called after the record was changed, so
that the list agrees with it.  With trace set it reports the copy
on the sysop's screen.
*/
#else
/*
Fills the list entry of the current player's account (lordlist) from the
current channel's record (chan_a): both names, the level and the other
figures the list screens show.  Called after the record was changed, so
that the list agrees with it.  With trace set it reports the copy
on the sysop's screen.
*/
#endif
/* Refresh the player list entry from the current channel's live record. */
void refresh_list_from_chan_a(void) /* update the list from channel A       */
{
  /* copy the figures that the lists show into the list entry */
  lordlist[curplr->acct].sex = chan_a->sex;
  lordlist[curplr->acct].experience = chan_a->experience;
  lordlist[curplr->acct].romance_count = chan_a->romance_count;
  lordlist[curplr->acct].level = chan_a->level;
  lordlist[curplr->acct].skill_class = chan_a->skill_class;
  lordlist[curplr->acct].room_rented = chan_a->room_rented;
  lordlist[curplr->acct].dead = chan_a->dead;
  lordlist[curplr->acct].thief_skill = chan_a->thief_skill;
  lordlist[curplr->acct].mystic_skill = chan_a->mystic_skill;
  lordlist[curplr->acct].dk_skill = chan_a->dk_skill;
  lordlist[curplr->acct].dragon_kills = chan_a->dragon_kills;
  lordlist[curplr->acct].player_kills = chan_a->player_kills;
  lordlist[curplr->acct].spouse = chan_a->spouse;
  /* remember the player's screen, then turn the names into C strings */
  curplr->user_substt = usrptr->substt;
  pascal_to_c_string(lordlist[curplr->acct].name, chan_a->name_len,
                     chan_a->name);
  pascal_to_c_string(lordlist[curplr->acct].userid, chan_a->userid_len,
                     chan_a->userid);
  if (trace == 1) {
    prf("Copying to w # %s", l2as((long)curplr->acct));
    outprf(usrnum);
  }
}

#ifdef GCWINNT
/*
Formats a number with a comma between each group of three digits
(1234567 becomes 1,234,567).  The digits are taken from the end of the
decimal text and appended to a work buffer, a comma after every third
one, and the buffer is reversed.  A number of fewer than four digits is
returned as it is.  (sic) The result lives in the function's own stack
frame and is only good until the next call.
*/
/* Formats a number with a comma between each group of three digits (1234567
 * becomes 1,234,567). */
char *format_with_commas(          /* number with thousands commas         */
#else
/*
Formats a number with a comma between each group of three digits
(1234567 becomes 1,234,567).  The digits are taken from the end of the
decimal text and appended to a work buffer, a comma after every third
one, and the buffer is reversed.  A number of fewer than four digits is
returned as it is.  (sic) The result lives in the function's own stack
frame and is only good until the next call.
*/
/* Formats a number with a comma between each group of three digits (1234567
 * becomes 1,234,567). */
char* format_with_commas(          /* number with thousands commas         */
#endif
                         long num) /*   the number                         */
{
#ifdef GCWINNT
  int i, grp;
  char done;
#else
  int i, grp, done;
#endif
  char tmp[30];
  char out[30]; /* formatted number containing thousands separators */

  /* a number of fewer than four digits needs no commas */
  done = 0;
  strcpy(out, l2as(num));
  if (strlen(out) < 4) {
    return (out);
  }
  /* build the digits from the last one, a comma after each three */
  strcpy(tmp, l2as(num));
  i = strlen(tmp);
  grp = -1;
  out[0] = '\0';
  do {
    append_character(out, tmp[i]);
    i--;
    grp++;
    if (grp == 3 && i > -1) {
      append_character(out, ',');
      grp = 0;
    }
    if (i < 0) {
      done = 1;
    }
  } while (done == 0);
  /* the text was built backwards: turn it round */
  return (reverse_text(out));
}

#ifdef GCWINNT
/*
Like refresh_list_from_chan_a but for the second channel (chan_b), the account
whose number is kept in the player record at +0x277.  The record at
+0x243 is not touched here.  (sic) The sysop trace line prints the
current player's account number (+0x22D), not the one that was copied.
*/
#else
/*
Like refresh_list_from_chan_a but for the second channel (chan_b), the account
whose number is kept in the player record at +0x277.  The record at
+0x243 is not touched here.  (sic) The sysop trace line prints the
current player's account number (+0x22D), not the one that was copied.
*/
#endif
/* Refresh the player list entry from the secondary channel's record. */
void refresh_list_from_chan_b(void) /* update the list from channel B       */
{
  /* copy the figures that the lists show into the list entry */
  lordlist[curplr->acct_b].sex = chan_b->sex;
  lordlist[curplr->acct_b].experience = chan_b->experience;
  lordlist[curplr->acct_b].romance_count = chan_b->romance_count;
  lordlist[curplr->acct_b].level = chan_b->level;
  lordlist[curplr->acct_b].skill_class = chan_b->skill_class;
  lordlist[curplr->acct_b].room_rented = chan_b->room_rented;
  lordlist[curplr->acct_b].dead = chan_b->dead;
  lordlist[curplr->acct_b].dragon_kills = chan_b->dragon_kills;
  lordlist[curplr->acct_b].thief_skill = chan_b->thief_skill;
  lordlist[curplr->acct_b].mystic_skill = chan_b->mystic_skill;
  lordlist[curplr->acct_b].dk_skill = chan_b->dk_skill;
  lordlist[curplr->acct_b].spouse = chan_b->spouse;
  /* turn the names into C strings */
  pascal_to_c_string(lordlist[curplr->acct_b].name, chan_b->name_len,
                     chan_b->name);
  pascal_to_c_string(lordlist[curplr->acct_b].userid, chan_b->userid_len,
                     chan_b->userid);
  if (trace == 1) {
    prf("Copying to w # %s", l2as((long)curplr->acct));
    outprf(usrnum);
  }
}

#ifdef GCWINNT
/*
Points chan_a (the module's record for this user's channel) and curplr
(the player block entry for this channel) at the current user.
*/
#else
/*
Points chan_a (the module's record for this user's channel) and curplr
(the player block entry for this channel) at the current user.
*/
#endif
/* Select the channel and player records used to handle the current caller. */
void select_current_user(void) /* select the current user's records    */
{
  chan_a = chan_base_a + usrnum;
  curplr = ptrblok(plrblock, usrnum);
}

#ifdef GCWINNT
/*
Adds the current user's record (chan_a) to PLAYER.DAT and the list.
If the file does not exist it is created with this record as account
0.  Otherwise the list is searched for a free entry (a name shorter
than two characters, left by a deleted account) and the record is
stored there; when there is none the record is appended to the file
as a new account.  Either way the account number goes into the player
record (+0x22D), the names go into the list and the player's name
fields, and the list entry is refreshed (refresh_list_from_chan_a).
*/
#else
/*
Adds the current user's record (chan_a) to PLAYER.DAT and the list.
If the file does not exist it is created with this record as account
0.  Otherwise the list is searched for a free entry (a name shorter
than two characters, left by a deleted account) and the record is
stored there; when there is none the record is appended to the file
as a new account.  Either way the account number goes into the player
record (+0x22D), the names go into the list and the player's name
fields, and the list entry is refreshed (refresh_list_from_chan_a).
*/
#endif
/* Adds the current user's record (chan_a) to PLAYER.DAT and the list. */
void add_player_account(void) /* add the current account              */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  long recsz; /* record size in bytes */
  int i;
  long pos; /* byte offset of the new account in the file */
  int slot; /* index of the selected slot */
  char buf[100]; /* character name converted from the stored Pascal string */
  char path[80]; /* pathname used for the file operation */

  /* one more named account will exist when this call is done */
  acct_cnt++;
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
  if (!file_exists(path)) {
    /* no file yet: this record becomes account 0 */
    fp = fopen(path, "wb");
#ifdef GCWINNT
    recsz = sizeof(struct chan);
    fwrite(chan_a, (unsigned)recsz, 1, fp);
#else
    fwrite(chan_a, sizeof(struct chan), 1, fp);
#endif
    fclose(fp);
    /* it is the only account, and so the top one so far */
    last_acct = 0;
    top_acct = 0;
#ifdef GCWINNT
    curplr->acct = last_acct;
#else
    curplr->acct = 0;
#endif
    /* the names: game name into the player and the list, BBS
       user-id into the list */
    pascal_to_c_string(buf, chan_a->name_len, chan_a->name);
    strcpy(curplr->name, buf);
    strcpy(lordlist[curplr->acct].name, buf);
    strcpy(lordlist[curplr->acct].userid, usaptr->userid);
    refresh_list_from_chan_a();
  } else {
    /* the file exists: look for a free list entry, one left by a
       deleted account (the loop stops at the first one found) */
    slot = last_acct;
    for (i = 0; i <= last_acct && slot == last_acct; i++) {
      if (strlen(lordlist[i].name) < 2) {
        slot = i;
      }
    }
    if (slot != last_acct) {
      /* reuse the free slot: set the numbers and names, refresh
         the list entry and write the record into the file */
      curplr->acct = slot;
      pascal_to_c_string(buf, chan_a->name_len, chan_a->name);
      strcpy(curplr->name, buf);
      strcpy(lordlist[curplr->acct].name, buf);
      strcpy(lordlist[curplr->acct].userid, usaptr->userid);
      refresh_list_from_chan_a();
      save_player_record();
    } else {
      /* none free: append a new account at the end of the file,
         the position being account number times record size */
      last_acct = last_acct + 1;
      fp = fopen(path, "a+b");
#ifdef GCWINNT
      recsz = sizeof(struct chan);
      pos = (long)last_acct * recsz;
#else
      recsz = 236;
      pos = (long)last_acct * sizeof(struct chan);
#endif
      fseek(fp, pos, 0);
      fwrite(chan_a, (unsigned)recsz, 1, fp);
      fclose(fp);
      curplr->acct = last_acct;
      pascal_to_c_string(buf, chan_a->name_len, chan_a->name);
      strcpy(curplr->name, buf);
      strcpy(lordlist[curplr->acct].name, buf);
      strcpy(lordlist[curplr->acct].userid, usaptr->userid);
      refresh_list_from_chan_a();
    }
  }
}

#ifdef GCWINNT
/*
Writes the current user's record (chan_a) back to its slot in
PLAYER.DAT, at the byte position account number times sizeof(struct chan).  An account
number beyond the last known account is refused with an error line on
the sysop's screen.  Does nothing when PLAYER.DAT is missing.
*/
#else
/*
Writes the current user's record (chan_a) back to its slot in
PLAYER.DAT, at the byte position account number times 0xEC.  An account
number beyond the last known account is refused with an error line on
the sysop's screen.  Does nothing when PLAYER.DAT is missing.
*/
#endif
/* Save the current channel's player record in its PLAYER.DAT slot. */
STATIC void save_player_record(void) /* save the current account             */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  long recsz; /* record size in bytes */
  long pos; /* byte offset of the current player's record */
  char path[80]; /* pathname used for the file operation */

  select_current_user();
  if (curplr->acct > last_acct) {
    /* (sic) the text says "people playing" but the number is the
       count of accounts */
    prf(colour_to_ansi_buf1("`  `4ERROR: `2Cannot save account # %d - "
                            "there are only %d people playing!!?\n"),
        curplr->acct, last_acct);
  } else {
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
    if (file_exists(path)) {
      fp = fopen(path, "r+b");
#ifdef GCWINNT
      recsz = sizeof(struct chan);
      pos = (long)curplr->acct * recsz;
#else
      recsz = 236;
      pos = (long)curplr->acct * sizeof(struct chan);
#endif
      fseek(fp, pos, 0);
      fwrite(chan_a, (unsigned)recsz, 1, fp);
      fclose(fp);
    }
  }
}

#ifdef GCWINNT
/*
Loads the sysop configuration (LORDCFG.DAT, the record lordcfg) when the
module starts.  When the file does not exist it is created from the
defaults set here: the preset texts, the limits and the settings the
sysop editor changes later.  (sic) The
failed open is followed by an fclose of the null pointer.
*/
#else
/*
Loads the sysop configuration (LORDCFG.DAT, the record lordcfg) when the
module starts.  When the file does not exist it is created from the
defaults set here: the preset texts, the limits and the settings the
sysop editor changes later.  (sic) The
failed open is followed by an fclose of the null pointer.
*/
#endif
/* Loads the sysop configuration (LORDCFG.DAT, the record lordcfg) when the
 * module starts. */
STATIC void load_config_file(void) /* load or create LORDCFG.DAT           */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  char path[80]; /* pathname used for the file operation */

#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\LORDCFG.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\LORDCFG.DAT", GAME_NO);
#endif
  fp = fopen(path, "rb");
  if (fp == NULL) {
    /* no configuration file yet: create it from the defaults */
    fclose(fp);
    fp = fopen(path, "wb");
    lordcfg.game_days = 0;
    lordcfg.last_maint_day = 0L;
    lordcfg.forest_per_day = 15L;
    lordcfg.player_per_day = 4L;
    lordcfg.transfers_per_day = 3L;
    lordcfg.transfer_limit = 100000L;
    lordcfg.max_players = 400;
    lordcfg.ad_days = 5;
    lordcfg.credit_rate = 60;
    lordcfg.inactive_days = 15L;
    lordcfg.unused_text[0] = '\0';
    /* default key names: SYSOP for the sysop and free-play keys
       (and a third key text that is never read), CRIPPLE, NOLORD */
    strcpy(lordcfg.sysop_key, "SYSOP");
    strcpy(lordcfg.free_key, "SYSOP");
    strcpy(lordcfg.unused_key, "SYSOP");
    strcpy(lordcfg.crippled_key, "CRIPPLE");
    strcpy(lordcfg.banned_key, "NOLORD");
    /* the level cap, the tournament length and its prize text (a
       free month of access); two numbers are never read */
    lordcfg.crippled_level = 5;
    lordcfg.unused_0x0A2 = 0;
    lordcfg.unused_0x0A4 = 1;
    lordcfg.tourney_days = 90L;
    strcpy(lordcfg.tourney_prize, "`0Free month of `%cool `0access!");
    /* five empty text fields and the rest of the numbers */
    lordcfg.unused_0x100 = 0;
    lordcfg.unused_0x102 = 0;
    lordcfg.unused_0x104 = -1;
    lordcfg.unused_0x106 = -1;
    strcpy(lordcfg.strip_word_1, "");
    strcpy(lordcfg.strip_word_2, "");
    strcpy(lordcfg.strip_word_3, "");
    strcpy(lordcfg.strip_word_4, "");
    strcpy(lordcfg.strip_word_5, "");
    lordcfg.swear_public = 1;
    lordcfg.swear_mail = 0;
    lordcfg.kid_age = 12;
    /* the long text field (it ends the record) starts empty */
    stzcpy(lordcfg.unused_long_text, "\0", 3785);
    lordcfg.reg_code = 0L;
#ifdef GCWINNT
    fwrite(&lordcfg, sizeof(struct cfg), 1, fp);
    fclose(fp);
#else
    fwrite(&lordcfg, 0x104B, 1, fp);
#endif
  } else {
    /* the file exists: read the record as it is */
#ifdef GCWINNT
    fread(&lordcfg, sizeof(struct cfg), 1, fp);
#else
    fread(&lordcfg, 0x104B, 1, fp);
  }
  fclose(fp);
}

/*
Registers the game with the main-menu list of another module.  If the
file MPSWALL.DLL can be found, one line (the module number, spaces and
the module's name) is appended to MPSCLUNC.DAT, which is opened for
reading and writing or, when it does not exist yet, created.  Without
that other module nothing happens.  Called once from init__rtslord.
*/
/* Registers the game with the main-menu list of another module. */
STATIC void
register_in_mpsclunc(                /* add the game to MPSCLUNC.DAT         */
                     int modnum_arg, /*   module number from register_module */
                     char* name)     /*   module name (description)          */
{
  FILE* fp;
  int found;
  struct fndblk fb;

  found = fnd1st(&fb, "mpswall.dll", 0);
  if (found) {
    if ((fp = fopen("mpsclunc.dat", "r+a")) == NULL &&
        (fp = fopen("mpsclunc.dat", "wa")) == NULL) {
      return;
    }
    fseek(fp, 0L, SEEK_END);
    fprintf(fp, "%d        ;%s\n", modnum_arg, name);
#endif
    fclose(fp);
  }
}

#ifdef GCWINNT
/*
Module start-up, the one export of the DLL.  It sets the version
words (1 and 26), seeds the random number generator and checks that the
saying file GOODSAY.DAT is installed (catastro if it is not).  It
registers the module with the BBS under the description from the MDF
file, tells the operator the game has started with one of five greetings
chosen at random, and lists the game in the add-on list file
IGMLIST.DAT (the module number, then the game's own entry).  Then it
opens the message file, allocates the player records (sizeof(struct plyr) bytes per
channel) and two arrays of channel records (sizeof(struct chan) bytes per channel),
clears the list of players and loads PLAYER.DAT and LORDCFG.DAT.
*/
/* Module start-up, the one export of the DLL. */
void EXPORT init__rtslord2(void) {
#else
/*
Module start-up, the one export of the DLL.  It sets the version
words (1 and 26), seeds the random number generator and checks that the
saying file GOODSAY.DAT is installed (catastro if it is not).  It
registers the module with the BBS under the description from the MDF
file, tells the operator the game has started with one of five greetings
chosen at random, and lists the game in the add-on list file
IGMLIST.DAT (the module number, then the game's own entry).  Then it
opens the message file, allocates the player records (0x4B0 bytes per
channel) and two arrays of channel records (0xEC bytes per channel),
clears the list of players and loads PLAYER.DAT and LORDCFG.DAT.
*/
/* Initialize the game and register its callbacks with the BBS host. */
void EXPORT init__rtslord(void) {
#endif
  int pick; /* selected menu or table entry */
  long modl; /* host module descriptor */
  long now_t; /* current time for the operation */
  char buf[200];

  /* version 1.26, shown by the statistics screen */
  ver_major = 1;
  ver_minor = 26;
  /* seed the random number generator; the saying file must exist */
  srand((unsigned)time(&now_t));
#ifdef GCWINNT
  sprintf(buf, "RTSLORD%s\\GOODSAY.DAT", LORD_INSTANCE);
#else
  sprintf(buf, "RTSLORD%s\\GOODSAY.DAT", GAME_NO);
#endif
  if (!file_exists(buf)) {
#ifdef GCWINNT
    catastro("LORD Cannot find RTSLORD%s\\GOODSAY.DAT. Install again.", LORD_INSTANCE);
#else
    catastro("LORD Cannot find RTSLORD%s\\GOODSAY.DAT. Install again.", GAME_NO);
#endif
  }
  /* module name from the MDF file, then one of five start-up greetings */
#ifdef GCWINNT
  sprintf(buf, "RTSLORD%s.MDF", LORD_INSTANCE);
#else
  sprintf(buf, "RTSLORD%s.MDF", GAME_NO);
#endif
  stzcpy(lord_module.descrp, gmdnam(buf), 25);
  /* pick one of five start-up greetings (shown to the operator below) */
#ifdef GCWINNT
  pick = random(5) + 1;
#else
  pick = (int)(rand() * 5L / 32768L) + 1;
#endif
  if (pick == 1) {
#ifdef GCWINNT
    sprintf(buf, "T-LORD%s %d.%d is here.  Yeah!", LORD_INSTANCE, ver_major, ver_minor);
#else
    sprintf(buf, "T-LORD%s %d.%d is here.  Yeah!", GAME_NO, ver_major, ver_minor);
#endif
  }
  if (pick == 2) {
#ifdef GCWINNT
    sprintf(buf, "T-LORD%s %d.%d is here.  Rock!", LORD_INSTANCE, ver_major, ver_minor);
#else
    sprintf(buf, "T-LORD%s %d.%d is here.  Rock!", GAME_NO, ver_major, ver_minor);
#endif
  }
  if (pick == 3) {
#ifdef GCWINNT
    sprintf(buf, "T-LORD%s %d.%d is here.  Party!", LORD_INSTANCE, ver_major, ver_minor);
#else
    sprintf(buf, "T-LORD%s %d.%d is here.  Party!", GAME_NO, ver_major, ver_minor);
#endif
  }
  if (pick == 4) {
#ifdef GCWINNT
    sprintf(buf, "T-LORD%s %d.%d is here.  Hooray!", LORD_INSTANCE, ver_major, ver_minor);
#else
    sprintf(buf, "T-LORD%s %d.%d is here.  Hooray!", GAME_NO, ver_major, ver_minor);
#endif
  }
  if (pick == 5) {
#ifdef GCWINNT
    sprintf(buf, "T-LORD%s %d.%d has arrived.", LORD_INSTANCE, ver_major, ver_minor);
#else
    sprintf(buf, "T-LORD%s %d.%d has arrived.", GAME_NO, ver_major, ver_minor);
#endif
  }
  /* tell the operator, then register the module with the BBS */
  shocst(buf, "T-LORD Initialized Successfully");
  modnum = register_module(&lord_module);
#ifdef GCWINNT

#else
  register_in_mpsclunc(modnum, lord_module.descrp);
#endif
  /* add-on list file: game id line, module number line, main entry */
#ifdef GCWINNT
  sprintf(buf, "RTSLORD%s\n", LORD_INSTANCE);
#else
  sprintf(buf, "RTSLORD%s\n", GAME_NO);
#endif
  append_text_to_file(buf, "IGMLIST.DAT");
  modl = modnum;
  sprintf(buf, "%s\n", l2as(modl));
  append_text_to_file(buf, "IGMLIST.DAT");
  append_text_to_file("T-LORD Main\n", "IGMLIST.DAT");
#ifdef GCWINNT
  sprintf(buf, "rtslord%s.mcv", LORD_INSTANCE);
#else
  sprintf(buf, "rtslord%s.mcv", GAME_NO);
#endif
  /* message file, player records, channel record arrays, player list */
  msgfp = opnmsg(buf);
#ifdef GCWINNT
  plrblock = alcblok(nterms, sizeof(struct plyr));
  chan_base_a = (struct chan *)alczer(nterms * sizeof(struct chan));
  chan_base_b = (struct chan *)alczer(nterms * sizeof(struct chan));
  setmem(lordlist, sizeof(lordlist), 0);
#else
  plrblock = alcblok(nterms, 1200);
  chan_base_a = (struct chan*)alczer(nterms * 236);
  chan_base_b = (struct chan*)alczer(nterms * 236);
  setmem(lordlist, 29600, 0);
#endif
  /* read the saved players and the sysop configuration */
  last_acct = -1;
  load_player_file();
  load_config_file();
}

#ifdef GCWINNT
/*
Copies a text into a buffer and returns its length.  The channel-record
fields that hold a Pascal string are filled with it (the length goes
into the byte in front of the text).
*/
#else
/*
Copies a text into a buffer and returns its length.  The channel-record
fields that hold a Pascal string are filled with it (the length goes
into the byte in front of the text).
*/
#endif
/* Copy a string to the caller's buffer and return its length. */
int copy_text_return_len(           /* copy a text, return its length       */
#ifdef GCWINNT
                         char *dst, /*   buffer that receives the text      */
                         char *src) /*   text to copy                       */
#else
                         char* dst, /*   buffer that receives the text      */
                         char* src) /*   text to copy                       */
#endif
{
  strcpy(dst, src);
  return (strlen(src));
}

#ifdef GCWINNT
/*
User logon routine of the module.  It points chan_a, chan_b and curplr
at this channel's records, clears the player's account number and name,
and decides whether to show the title screen.  A player who is only
coming back from an add-on game (state 0x2D) is let straight in; so is
a sysop-key holder who is not a guest.  Otherwise the screen shows how
old the game is and how many players it has (or, in the case of a game
with a time limit, who is at the top of the list), then waits for ENTER
and leaves the user at the state that follows the title.  Returns 1 when
the module takes the user, 0 when it does not.
*/
#else
/*
User logon routine of the module.  It points chan_a, chan_b and curplr
at this channel's records, clears the player's account number and name,
and decides whether to show the title screen.  A player who is only
coming back from an add-on game (state 0x2D) is let straight in; so is
a sysop-key holder who is not a guest.  Otherwise the screen shows how
old the game is and how many players it has (or, in the case of a game
with a time limit, who is at the top of the list), then waits for ENTER
and leaves the user at the state that follows the title.  Returns 1 when
the module takes the user, 0 when it does not.
*/
#endif
/* Handle the host logon callback and initialize the player's game state. */
int game_logon_routine(void) /* logon routine (lonrou)               */
{
#ifdef GCWINNT
  register int cnt;
#else
  long cnt;
#endif
  char text[300]; /* formatted logon notice */
  char days[20]; /* number of days used in the logon notice */
  char plrs[20]; /* player record being inspected */
  char bar[200];

  /* this channel's records; no account is attached yet */
  chan_a = chan_base_a + usrnum;
  chan_b = chan_base_b + usrnum;
  curplr = ptrblok(plrblock, usrnum);
  curplr->acct = -1;
  strcpy(curplr->name, "");
  /* returning from an add-on game: let the user straight through */
  if (curplr->state == 45) {
    rstmbk();
    curplr->state = 0;
    return (0);
  }
  /* a user who holds the no-play key is turned away (sysops pass) */
  if (!sameas(lordcfg.banned_key, "NONE") && haskey(lordcfg.banned_key) &&
      !(usaptr->flags & 1)) {
    return (0);
  }
  /* title screen 1: how old the game is and how many players */
#ifdef GCWINNT
  if (lordcfg.ad_days > 0 && lordcfg.ad_days >= lordcfg.game_days) {
#else
  if (lordcfg.ad_days > 0 && lordcfg.ad_days >= (unsigned)lordcfg.game_days) {
#endif
    /* build the one-line status text, padded and translated */
    setmbk(msgfp);
#ifdef GCWINNT
    if (lordcfg.game_days < 2) {
#else
    if ((unsigned)lordcfg.game_days < 2) {
#endif
      sprintf(text, "`2The game was started`% TODAY`2.  Get in there!");
    } else {
#ifdef GCWINNT
      cnt = lordcfg.game_days;
      strcpy(days, format_with_commas(cnt));
#else
      cnt = (unsigned)lordcfg.game_days;
      strcpy(days, format_with_commas((unsigned)lordcfg.game_days));
#endif
      cnt = acct_cnt;
      strcpy(plrs, format_with_commas(cnt));
      sprintf(text, "`2Game is `0%s`2 days old with`0 %s `2players.", days,
              plrs);
    }
    strcpy(text, pad_colored_text(text, 49));
    strcpy(text, colour_to_ansi_buf1(text));
    /* show it, wait for ENTER and mark the user as in the title */
    prfmsg(LOGON, text);
    flush_output(usrnum);
    prf(colour_to_ansi_buf1("`2(`0Press `%ENTER`0 to continue`2)"));
    curplr->prompt_msg = 125;
    flush_output(usrnum);
    curplr->state = 45;
    return (1);
  }
  /* title screen 2: the top-player bar (the second time limit) */
#ifdef GCWINNT
  if (lordcfg.tourney_days > 0) {
    if (
        lordcfg.tourney_days < lordcfg.game_days) {
      /* same ending, with the top-player bar as the message */
      setmbk(msgfp);
      find_king_or_queen(bar);
      strcpy(bar, pad_colored_text(bar, 22));
      prfmsg(RTSTOR3, colour_to_ansi_buf2(bar),
             colour_to_ansi_buf1(lordcfg.tourney_prize));
      flush_output(usrnum);
      prf(colour_to_ansi_buf1("`2(`0Press `%ENTER`0 to continue`2)"));
      curplr->prompt_msg = 125;
      flush_output(usrnum);
      curplr->state = 45;
      return (1);
    }
#else
  if (lordcfg.tourney_days > 0 &&
      lordcfg.tourney_days < (unsigned)lordcfg.game_days) {
    /* same ending, with the top-player bar as the message */
    setmbk(msgfp);
    find_king_or_queen(bar);
    strcpy(bar, pad_colored_text(bar, 22));
    prfmsg(RTSTOR3, colour_to_ansi_buf2(bar),
           colour_to_ansi_buf1(lordcfg.tourney_prize));
    flush_output(usrnum);
    prf(colour_to_ansi_buf1("`2(`0Press `%ENTER`0 to continue`2)"));
    curplr->prompt_msg = 125;
    flush_output(usrnum);
    curplr->state = 45;
    return (1);
#endif
  }
  return (0);
}

#ifdef GCWINNT
/*
User logoff routine of the module: points chan_a, chan_b and curplr at
this channel's records again and clears the player's name and account
number.  Always returns 0.
*/
#else
/*
User logoff routine of the module: points chan_a, chan_b and curplr at
this channel's records again and clears the player's name and account
number.  Always returns 0.
*/
#endif
/* Handle the host logoff callback for the current caller. */
int game_logoff_routine(void) /* logoff routine (lofrou)              */
{
  chan_a = chan_base_a + usrnum;
  chan_b = chan_base_b + usrnum;
  curplr = ptrblok(plrblock, usrnum);
  strcpy(curplr->name, "");
  curplr->acct = -1;
  return (0);
}

#ifdef GCWINNT
/*
Sends a text to the current player's channel one character at a time
(chiout) until the terminating NUL.
*/
STATIC void send_string_to_channel(            /* output a string character by character*/
                                   char *text) /*   text to send */
#else
/*
Sends a text to the current player's channel one character at a time
(chiout) until the terminating NUL.
*/
STATIC void send_string_to_channel(/* output a string character by character*/
                                   char* text) /*   text to send */
#endif
{
  int i;

  for (i = 0; text[i] != '\0'; i++) {
    chiout(curplr->unum, text[i]);
  }
}

#ifdef GCWINNT
/*
Character filter that the game installs for a channel's keystrokes
(the routine rtkick/btuche hands each input character to).  The
character is cut to 7 bits; ESC, form feed and ^T become '*'.  What
happens next depends on the input mode word of the player's record
(+0x3BC): in modes 0 and 1 the character is saved in the record (+0x261)
and the caller sees a carriage return instead; in mode 3 only a
carriage return is saved.  Returns the (possibly replaced) character.
*/
#else
/*
Character filter that the game installs for a channel's keystrokes
(the routine rtkick/btuche hands each input character to).  The
character is cut to 7 bits; ESC, form feed and ^T become '*'.  What
happens next depends on the input mode word of the player's record
(+0x3BC): in modes 0 and 1 the character is saved in the record (+0x261)
and the caller sees a carriage return instead; in mode 3 only a
carriage return is saved.  Returns the (possibly replaced) character.
*/
#endif
/* Character filter that the game installs for a channel's keystrokes (the
 * routine rtkick/btuche hands each input character to). */
char filter_keystroke(          /* keystroke filter                     */
                      int chan, /*   channel number                     */
                      int c)    /*   character typed                    */
{
#ifdef GCWINNT
  struct plyr *p;
#else
  struct plyr* p;
#endif

  /* keep seven bits; escape, form feed and ^T become '*' */
  c = c & 0x7F;
  if (c == 27) {
    c = '*';
  }
  if (c == 12) {
    c = '*';
  }
  if (c == 20) {
    c = '*';
  }
  /* the input mode of this channel's player decides what is kept */
  p = ptrblok(plrblock, chan);
  switch (p->input_mode) {
    /* modes 0 and 1: remember the key, show a carriage return */
    case 0:
#ifdef GCWINNT
      p->last_key = c;
      c = 13;
      break;
#endif
    case 1:
      p->last_key = c;
      c = 13;
#ifdef GCWINNT
      break;
    case 2:
#endif
      break;
    /* mode 3: only a carriage return is remembered */
    case 3:
      if (c == 13) {
        p->last_key = 13;
#ifdef GCWINNT
        return c;
#endif
      }
      break;
  }
  return (c);
}

#ifdef GCWINNT
/*
Daily maintenance helper: gives a channel record the starting values of
a new player (twenty hit points, a stick, a coat, the gold from the
configuration, today's time of day as the time stamp and so on) and
clears every other figure.  The record is the sizeof(struct chan)-byte one of
PLAYER.DAT.
*/
/* Reset a player record to new-character defaults during maintenance. */
void set_new_player_defaults(                  /* set a record to new-player defaults  */
                             struct chan *rec) /*   record to fill */
#else
/*
Daily maintenance helper: gives a channel record the starting values of
a new player (twenty hit points, a stick, a coat, the gold from the
configuration, today's time of day as the time stamp and so on) and
clears every other figure.  The record is the 0xEC-byte one of
PLAYER.DAT.
*/
/* Reset a player record to new-character defaults during maintenance. */
void set_new_player_defaults(/* set a record to new-player defaults  */
                             struct chan* rec) /*   record to fill */
#endif
{
  int t;
#ifdef GCWINNT
  char *tp;
#else
  char* tp;
#endif
  char tbuf[10];

  /* hit points, level, starting figures */
  rec->hit_points = 20;
#ifdef GCWINNT
  rec->max_hit_points = rec->hit_points;
#else
  rec->max_hit_points = 20;
#endif
  rec->weapon_num = 1;
  rec->forest_fights = 15;
  rec->player_fights = 3;
  /* levels, counters and flags */
  rec->defense = 1;
  rec->strength = 10;
  rec->charm = 1;
  rec->level = 1;
  rec->armour_num = 1;
  rec->experience = 1;
  rec->on_now = 0;
  rec->spouse = -1;
  rec->sex = 0;
  rec->gems = 0;
  rec->bad = 0;
  rec->rate = 0;
  /* starting weapon and armour names (Pascal strings) */
  rec->weapon_len = copy_text_return_len(rec->weapon, "Stick");
  rec->armour_len = copy_text_return_len(rec->armour, "Coat");
  /* money and experience */
  rec->master_tired = 0;
  rec->gold = 500;
  rec->bank_gold = 0;
  rec->dragon_fought = 0;
  rec->flirted = 0;
  rec->last_day = 0;
  rec->dead = 0;
  rec->room_rented = 0;
  rec->song_asked = 0;
  /* the day the player was created */
  rec->day_stamp = lordcfg.game_days;
  rec->romance_count = 0;
  rec->why = 0;
  rec->on_now_day = 0;
  /* time stamp: "HH:MM" of the current time as a Pascal string */
  t = now();
  tp = nctime(t);
  tbuf[0] = tp[0];
  tbuf[1] = tp[1];
  tbuf[2] = tp[2];
  tbuf[3] = tp[3];
  tbuf[4] = tp[4];
  tbuf[5] = 0;
  tbuf[6] = 0;
  rec->time_len = copy_text_return_len(rec->time_text, tbuf);
  /* clear the remaining figures */
  rec->skill_class = 1;
  /* marriage, kills and other counters */
  rec->horse = 0;
  rec->love_len = 0;
  rec->love[0] = 0;
  rec->children = 0;
  rec->dragon_kills = 0;
  rec->dk_skill = 0;
  rec->mystic_skill = 0;
  rec->thief_skill = 0;
  rec->dk_uses = 0;
  rec->mystic_uses = 0;
  rec->thief_uses = 0;
  rec->fairy = 0;
  rec->married_to = 0;
  rec->transfers_today = 0;
  rec->player_kills = 0;
  rec->weird_event = 0;
  rec->tip_due = 0;
  rec->mail_sent = 0;
  rec->expert_mode = 0;
  rec->new_stat2 = 0;
  rec->new_stat3 = 0;
}

#ifdef GCWINNT
/*
Pads or cuts a text to a width.  The text is copied to a work buffer
(buf160d), cut off at width characters and, if it is shorter, filled up
with spaces on the right.  Returns the work buffer.
*/
/* Pads or cuts a text to a width. */
STATIC char *pad_text_to_width(            /* cut or pad a text to a width         */
                               char *text, /*   text */
#else
/*
Pads or cuts a text to a width.  The text is copied to a work buffer
(buf160d), cut off at width characters and, if it is shorter, filled up
with spaces on the right.  Returns the work buffer.
*/
/* Pads or cuts a text to a width. */
STATIC char* pad_text_to_width(/* cut or pad a text to a width         */
                               char* text, /*   text */
#endif
                               int width)  /*   characters wanted  */
{
  strcpy(buf160d, text);
  buf160d[width] = '\0';
#ifdef GCWINNT
  if (strlen(buf160d) >= width) {
    return buf160d;
  } else {
#else
  if (strlen(buf160d) < width) {
#endif
    do {
      append_character(buf160d, ' ');
    } while (strlen(buf160d) < width);
  }
  return (buf160d);
}

#ifdef GCWINNT
/*
Strips the colour codes from a text.  A back-quote and the character
after it are dropped (a back-quote followed by 'r' takes one more
character with it); every other character is appended to the work
buffer buf140f, which is returned.
*/
/* Strips the colour codes from a text. */
char *strip_color_codes(            /* text without colour codes            */
                        char *text) /*   text, may hold colour codes        */
#else
/*
Strips the colour codes from a text.  A back-quote and the character
after it are dropped (a back-quote followed by 'r' takes one more
character with it); every other character is appended to the work
buffer buf140f, which is returned.
*/
/* Strips the colour codes from a text. */
char* strip_color_codes(            /* text without colour codes            */
                        char* text) /*   text, may hold colour codes        */
#endif
{
  int i;

  buf140f[0] = '\0';
  for (i = 0; i < strlen(text); i++) {
    if (text[i] == '`') {
      i++;
      if (text[i] == 'r') {
        i++;
      }
    } else {
      append_character(buf140f, text[i]);
    }
  }
  return (buf140f);
}

#ifdef GCWINNT
/*
Shows a help or story text file to the current player a page at a time.
The file is opened for reading (a missing file gives a message, resets
the screen state and returns 2).  The lines already shown on earlier
visits (the count is kept in the player's record, +0x21F) are skipped,
then up to 21 lines are sent, each followed by a check for the marker
that suppresses the more-prompt; the file name is remembered in the
record and the player is left at the "more" state.  When the end of the
file is met the record's line count and file name are cleared and the
caller is told the file is finished (return 0); returns 1 when a page
has been shown and more follows.
*/
#else
/*
Shows a help or story text file to the current player a page at a time.
The file is opened for reading (a missing file gives a message, resets
the screen state and returns 2).  The lines already shown on earlier
visits (the count is kept in the player's record, +0x21F) are skipped,
then up to 21 lines are sent, each followed by a check for the marker
that suppresses the more-prompt; the file name is remembered in the
record and the player is left at the "more" state.  When the end of the
file is met the record's line count and file name are cleared and the
caller is told the file is finished (return 0); returns 1 when a page
has been shown and more follows.
*/
#endif
/* Show a help or story text file to the current player a page at a time. */
int show_text_file_page(             /* show a text file page by page        */
#ifdef GCWINNT
                        char *fname) /*   name of the file                   */
#else
                        char* fname) /*   name of the file                   */
#endif
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
  char ask; /* pagination prompt identifier */
#else
  FILE* fp; /* open stream for this operation */
  int ask; /* pagination prompt identifier */
#endif
  char line[500]; /* one line of text being read or formatted */

  /* reset the page state and open the file */
  file_line = 0;
  buf9c12[0] = '\0';
  curplr->last_key = 0xFF;
  ask = 1;
  fp = fopen(fname, "r");
  if (fp == NULL) {
    /* no such file: tell the player and clear the page state */
    prf("\n  Uh oh.. file %s is missing.  Oh well. \n\n", fname);
    flush_output(usrnum);
    curplr->page_lines = 0;
    strcpy(curplr->page_file, "");
    show_prompt_with_figures(usrnum);
    return (2);
  }
  /* a page was shown before: skip the lines already read, then show
     the next page */
  if (curplr->page_lines > 0) {
    prf(
        colour_to_ansi_buf1("\b\b\b\b\b\b\b\b\b\b\b\b\b"
                            "\b\b\b\b\b\b\b\b\b\b\b\b\b`2"));
    /* skip the lines of the pages shown before */
    for (file_line = 0; curplr->page_lines > file_line; file_line++) {
      if (fgets(line, 500, fp) == NULL) {
        curplr->page_lines = 0;
        strcpy(curplr->page_file, "");
        fclose(fp);
        return (0);
      }
    }
    /* (sic) the counter is assigned to itself, a leftover */
    file_line = file_line;
#ifdef GCWINNT
    for (; file_line < curplr->page_lines + 21; file_line++) {
#else
    for (; curplr->page_lines + 21 > file_line; file_line++) {
#endif
      if (fgets(line, 500, fp) == NULL) {
        curplr->page_lines = 0;
        strcpy(curplr->page_file, "");
        fclose(fp);
        set_menu_keys_for_state();
        flush_output(usrnum);
        return (0);
      }
      /* a ^S, then the line unless it is the no-prompt marker
         (which also turns the final prompt off) */
      prf("\023");
      if (samein("@NOPROMPT", line)) {
        ask = 0;
      }
      if (!samein("@NOPROMPT", line)) {
        prf(colour_to_ansi_buf1(line));
      }
    }
    /* remember the position and file, then ask for more */
    curplr->page_lines = file_line;
    strcpy(curplr->page_file, fname);
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    prfmsg(PAUSE1);
    curplr->prompt_msg = 47;
    flush_output(usrnum);
  }
  /* first page of the file: show up to 21 lines */
  if (curplr->page_lines == 0) {
    /* up to 21 lines, a pause prompt after the page */
    file_line = 0;
#ifdef GCWINNT
    while (file_line < 21) {
#else
    do {
#endif
      if (fgets(line, 500, fp) == NULL) {
        curplr->page_lines = 0;
        strcpy(curplr->page_file, "");
        fclose(fp);
        flush_output(usrnum);
        set_menu_keys_for_state();
        if (ask) {
          show_prompt_with_figures(usrnum);
        }
        flush_output(usrnum);
        return (0);
      }
      /* a ^S, then the line unless it is the no-prompt marker
         (which also turns the final prompt off) */
      prf("\023");
      if (samein("@NOPROMPT", line)) {
        ask = 0;
      }
      if (!samein("@NOPROMPT", line)) {
        prf(colour_to_ansi_buf1(line));
      }
      file_line++;
#ifdef GCWINNT
    }
#else
    } while (file_line < 21);
#endif
    /* remember the position and file, then ask for more */
    curplr->page_lines = file_line;
    strcpy(curplr->page_file, fname);
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    flush_output(usrnum);
    prfmsg(PAUSE1);
    flush_output(usrnum);
    flush_output(usrnum);
  }
  /* a page has been shown and the file stays open no longer */
  fclose(fp);
  return (1);
}

#ifdef GCWINNT
/*
Shows one page of a question file, the text files of the game that ask
the player something.  Like show_text_file_page it reads the file a page
of 21 lines at a time and keeps the number of lines already shown in the
player's record (+0x221), but a line that starts with '@' is a command
and is not shown: it is parsed like typed input and decides what happens
next.  "@REPLY n" stores n in the record (+0x281), stops collecting and
asks the player for Y or N; "@T", "@Y", "@U", "@I" and "@O" set the
record's state word (+0x27B) to 0x3E9 to 0x3ED, store the number that
follows, and hand over to the routine at 3:9415.  The text after a line
that begins with the message heading, up to the next command, is
appended to the temporary file Q<account>.TMP (the reply text).  A
missing file gives a message and the value 2; the end of the file removes
the question file and gives 0; a page that was shown and has more to come
gives 1 (the player is left at the "more" prompt).
*/
/* Show one page of a question file, the text files of the game that ask the
 * player something. */
STATIC int show_question_page(             /* show a page of a question file       */
                              char *fname) /*   name of the file */
#else
/*
Shows one page of a question file, the text files of the game that ask
the player something.  Like show_text_file_page it reads the file a page
of 21 lines at a time and keeps the number of lines already shown in the
player's record (+0x221), but a line that starts with '@' is a command
and is not shown: it is parsed like typed input and decides what happens
next.  "@REPLY n" stores n in the record (+0x281), stops collecting and
asks the player for Y or N; "@T", "@Y", "@U", "@I" and "@O" set the
record's state word (+0x27B) to 0x3E9 to 0x3ED, store the number that
follows, and hand over to the routine at 3:9415.  The text after a line
that begins with the message heading, up to the next command, is
appended to the temporary file Q<account>.TMP (the reply text).  A
missing file gives a message and the value 2; the end of the file removes
the question file and gives 0; a page that was shown and has more to come
gives 1 (the player is left at the "more" prompt).
*/
/* Show one page of a question file, the text files of the game that ask the
 * player something. */
STATIC int show_question_page(/* show a page of a question file       */
                              char* fname) /*   name of the file */
#endif
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  char line[500]; /* one line of text being read or formatted */
  char path[60]; /* pathname used for the file operation */

  /* reset the page state and open the file */
  file_line = 0;
  buf9c12[0] = '\0';
  curplr->last_key = 0xFF;
  /* the temporary reply file is named after the account */
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\Q%d.TMP", LORD_INSTANCE, curplr->acct);
#else
  sprintf(path, "RTSLORD%s\\Q%d.TMP", GAME_NO, curplr->acct);
#endif
  fp = fopen(fname, "r");
  if (fp == NULL) {
    /* no such file: tell the player and clear the page state */
    prf("\n  Uh oh.. file %s is missing.  Oh well. \n\n", fname);
    flush_output(usrnum);
    curplr->mail_paging = 0;
    curplr->mail_step = 0;
    strcpy(curplr->page_file, "");
    return (2);
  }
  /* a page was shown before: skip its lines, else start the reply
     file afresh */
  if (curplr->question_lines > 0) {
    for (file_line = 0; curplr->question_lines > file_line; file_line++) {
      /* the file ended before the lines already shown */
      if (fgets(line, 500, fp) == NULL) {
        curplr->question_lines = 0;
        fclose(fp);
        unlink(fname);
        curplr->mail_paging = 0;
        curplr->mail_step = 0;
        strcpy(curplr->page_file, "");
        return (0);
      }
    }
  } else {
    curplr->collecting_reply = 0;
    unlink(path);
  }
  /* (sic) the counter is assigned to itself, a leftover */
  file_line = file_line;
  /* the next page: up to 21 lines */
#ifdef GCWINNT
  for (; file_line < curplr->question_lines + 21; file_line++) {
#else
  for (; curplr->question_lines + 21 > file_line; file_line++) {
#endif
    if (fgets(line, 500, fp) == NULL) {
      /* end of the file: remove it and finish the scene */
      curplr->question_lines = 0;
      fclose(fp);
      unlink(fname);
      curplr->mail_paging = 0;
      curplr->mail_step = 0;
      strcpy(curplr->page_file, "");
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      flush_output(usrnum);
      return (0);
    }
    /* a ^S, then the line itself unless it is a command line */
    prf("\023");
    if (line[0] != '@') {
      prf(colour_to_ansi_buf1(line));
    }
    flush_output(usrnum);
    /* the text after the reply prompt goes to the reply file */
    if (curplr->collecting_reply != 0) {
      if (!sameto("`0> ", line) && !sameto("`0-=-=-", line) &&
          strlen(line) >= 1 && line[0] != '@') {
        append_text_to_file(line, path);
      }
    }
    /* the message heading starts the collecting of the reply */
    if (sameto("  `2Message", line)) {
      curplr->collecting_reply = 1;
    }
    if (line[0] == '@') {
      /* a command line: parse it as if the player typed it */
      strcpy(input, line);
      parsin();
      /* "@REPLY n": ask the player for Y or N */
      if (sameas("@REPLY", margv[0])) {
        curplr->mail_acct = (int)atol(margv[1]);
        curplr->collecting_reply = 0;
        curplr->question_lines = file_line;
        fclose(fp);
        curplr->prompt_msg = 114;
        strcpy(curplr->menu_keys, "YN");
        show_prompt_with_figures(usrnum);
        curplr->mail_step = 1;
        return (1);
      }
      /* "@T", "@Y", "@U", "@I", "@O": each sets its own state
         word, then all hand over the same way */
      else if (sameas("@T", margv[0])) {
        curplr->state = 1001;
      command_done:
        curplr->mail_acct = (int)atol(margv[1]);
        curplr->collecting_reply = 0;
        curplr->question_lines = file_line;
        fclose(fp);
        curplr->draw_screen = 1;
        return (answer_romantic_mail());
      } else if (sameas("@Y", margv[0])) {
        /* @Y, @U, @I and @O set their own state word and use the
           same hand-over */
        curplr->state = 1002;
#ifdef GCWINNT
        goto command_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (command_done). */
#else
        goto command_done;
#endif
      } else if (sameas("@U", margv[0])) {
        curplr->state = 1003;
#ifdef GCWINNT
        goto command_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (command_done). */
#else
        goto command_done;
#endif
      } else if (sameas("@I", margv[0])) {
        curplr->state = 1004;
#ifdef GCWINNT
        goto command_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (command_done). */
#else
        goto command_done;
#endif
      } else if (sameas("@O", margv[0])) {
        curplr->state = 1005;
#ifdef GCWINNT
        goto command_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (command_done). */
#else
        goto command_done;
#endif
      }
    }
  }
  /* the page is complete: remember where it ended and ask for more */
  curplr->question_lines = file_line;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "C ");
  flush_output(usrnum);
  prfmsg(PAUSE);
  flush_output(usrnum);
  fclose(fp);
  return (1);
}

#ifdef GCWINNT
/*
Writes the configuration record (lordcfg, sizeof(struct cfg) bytes) to LORDCFG.DAT,
replacing the file.  Called by the new-day routine, and from RTSLORD2.
*/
#else
/*
Writes the configuration record (lordcfg, 0x104B bytes) to LORDCFG.DAT,
replacing the file.  Called by the new-day routine, and from RTSLORD2.
*/
#endif
/* Write the configuration record (lordcfg, 0x104B bytes) to LORDCFG.DAT,
 * replacing the file. */
void save_config_file(void) /* write LORDCFG.DAT                    */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  char path[80]; /* pathname used for the file operation */

#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\LORDCFG.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\LORDCFG.DAT", GAME_NO);
#endif
  fp = fopen(path, "wb");
#ifdef GCWINNT
  fwrite(&lordcfg, sizeof(struct cfg), 1, fp);
#else
  fwrite(&lordcfg, 0x104B, 1, fp);
#endif
  fclose(fp);
}

#ifdef GCWINNT
/*
Appends one separator line (a row of coloured dashes) to the log file
LOGNOW.TXT.  Called by the new-day routine and from RTSLORD2 and
RTSLORD3.
*/
#else
/*
Appends one separator line (a row of coloured dashes) to the log file
LOGNOW.TXT.  Called by the new-day routine and from RTSLORD2 and
RTSLORD3.
*/
#endif
/* Append one separator line (a row of coloured dashes) to the log file
 * LOGNOW.TXT. */
void log_separator_line(void) /* add a separator to LOGNOW.TXT        */
{
  char path[80]; /* pathname used for the file operation */

#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
  append_text_to_file(
      "                                 `2-`0=`2-`0=`2-`0=`2-\n", path);
}

#ifdef GCWINNT
/*
Tells whether the flag word at +0x48 of a list entry (lordlist) is non-zero.
Called from RTSLORD2 and RTSLORD3.
*/
char list_flag_set(         /* test a list entry's flag word        */
                   int idx) /*   list index (account number)        */
#else
/*
Tells whether the flag word at +0x48 of a list entry (lordlist) is non-zero.
Called from RTSLORD2 and RTSLORD3.
*/
int list_flag_set(         /* test a list entry's flag word        */
                  int idx) /*   list index (account number)        */
#endif
{
#ifdef GCWINNT
  if (lordlist[idx].in_game != 0)
    return 1;
  return 0;
#else
  return (lordlist[idx].in_game != 0);
#endif
}

#ifdef GCWINNT
/*
Looks through all channels for a player record whose name (colour codes
removed) is longer than two characters and whose account number (+0x22D)
is the given one.  The record last examined stays in othplr and othusn.
Returns 1 when such a player is online, else 0.
*/
/* Find the online player with the requested game account number. */
char find_player_by_account(             /* is this account online?              */
                            int acct_no) /*   account number to look for */
#else
/*
Looks through all channels for a player record whose name (colour codes
removed) is longer than two characters and whose account number (+0x22D)
is the given one.  The record last examined stays in othplr and othusn.
Returns 1 when such a player is online, else 0.
*/
/* Find the online player with the requested game account number. */
int find_player_by_account(/* is this account online?              */
                           int acct_no) /*   account number to look for */
#endif
{
  for (othusn = 0; othusn < nterms; othusn++) {
#ifdef GCWINNT
    othplr = (struct plyr *)ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      if (
          othplr->acct == acct_no) {
        return (1);
      }
#else
    othplr = (struct plyr*)ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2 &&
        othplr->acct == acct_no) {
      return (1);
#endif
    }
  }
  return (0);
}

#ifdef GCWINNT
/*
The same search as find_player_by_account, but it compares the second
account number of the record (+0x277) and only looks at records whose flag
at +0x262 is set.  When no channel matches, the current user's record is
selected again (select_current_user) before 0 is returned.
*/
/* Find the live record for the current player's partner. */
char find_player_by_partner(             /* is the partner online?               */
                            int acct_no) /*   account number to look for */
#else
/*
The same search as find_player_by_account, but it compares the second
account number of the record (+0x277) and only looks at records whose flag
at +0x262 is set.  When no channel matches, the current user's record is
selected again (select_current_user) before 0 is returned.
*/
/* Find the live record for the current player's partner. */
int find_player_by_partner(/* is the partner online?               */
                           int acct_no) /*   account number to look for */
#endif
{
  for (othusn = 0; othusn < nterms; othusn++) {
#ifdef GCWINNT
    othplr = (struct plyr *)ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      if (othplr->in_fight != 0 &&
          othplr->acct_b == acct_no) {
        return (1);
      }
#else
    othplr = (struct plyr*)ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2 && othplr->in_fight != 0 &&
        othplr->acct_b == acct_no) {
      return (1);
#endif
    }
  }
  select_current_user();
  return (0);
}

#ifdef GCWINNT
/*
Daily maintenance of the game files.  Reads the configuration and returns
at once if the stored day (+6) is already today.  Otherwise it stores
today, counts one more game day, makes the old log LOGNOW.TXT the file
LOGOLD.TXT (the older LOGOLD.TXT is deleted), starts a new LOGNOW.TXT with
a heading and a ruled line, adds one of eleven news lines chosen at
random, appends the separator line and saves the configuration.  Then
PLAYER.DAT is copied record by record to PLAYER.BAK: a record whose level
is outside 1 to 12 ends the copy, and for the others the account number is
set in the current player's record, a player listed in lordlist who has
been absent for more than the configured number of days gets the one-
letter placeholder X for name and user-id (the player is
dropped), and a record whose day stamp (+0xA4) is more than a day old has
its flag byte (+0x9A) cleared and the stamp set to the game day.  At the
end the copy PLAYER.BAK is handed to the file-copy helper with PLAYER.DAT
as the target, the player file is reloaded and the daily news screen is
rebuilt.
*/
#else
/*
Daily maintenance of the game files.  Reads the configuration and returns
at once if the stored day (+6) is already today.  Otherwise it stores
today, counts one more game day, makes the old log LOGNOW.TXT the file
LOGOLD.TXT (the older LOGOLD.TXT is deleted), starts a new LOGNOW.TXT with
a heading and a ruled line, adds one of eleven news lines chosen at
random, appends the separator line and saves the configuration.  Then
PLAYER.DAT is copied record by record to PLAYER.BAK: a record whose level
is outside 1 to 12 ends the copy, and for the others the account number is
set in the current player's record, a player listed in lordlist who has
been absent for more than the configured number of days gets the one-
letter placeholder X for name and user-id (the player is
dropped), and a record whose day stamp (+0xA4) is more than a day old has
its flag byte (+0x9A) cleared and the stamp set to the game day.  At the
end the copy PLAYER.BAK is handed to the file-copy helper with PLAYER.DAT
as the target, the player file is reloaded and the daily news screen is
rebuilt.
*/
#endif
/* Rotate the daily logs and perform the scheduled player-file maintenance. */
STATIC void new_day_rotation(void) /* rotate the logs and the player file  */
{
  int i;
  int pick; /* selected menu or table entry */
#ifdef GCWINNT
  FILE *fin; /* input stream */
  FILE *fout; /* output stream */
#else
  FILE* fin; /* input stream */
  FILE* fout; /* output stream */
#endif
  long recsz; /* record size in bytes */
  char oldpath[80], newpath[80]; /* pathname of the source file */

  /* has the day changed since the configuration was last stored? */
  load_config_file();
  today_num = today();
  if (today_num == lordcfg.last_maint_day) {
    return;
  }
  /* a new day: count it and start the logs afresh */
  lordcfg.last_maint_day = today_num;
  lordcfg.game_days++;
#ifdef GCWINNT
  sprintf(oldpath, "RTSLORD%s\\LOGOLD.TXT", LORD_INSTANCE);
  sprintf(newpath, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
  sprintf(oldpath, "RTSLORD%s\\LOGOLD.TXT", GAME_NO);
  sprintf(newpath, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
  unlink(oldpath);
  if (file_exists(newpath)) {
    rename(newpath, oldpath);
  }
  /* the heading lines of the new log */
  append_text_to_file("`c  `2The Daily Happenings...\n", newpath);
  append_text_to_file(
      "`0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
      "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n",
      newpath);
  /* one of eleven news lines for the new log */
#ifdef GCWINNT
  pick = random(11) + 1;
#else
  pick = (int)(rand() * 11L / 32768L) + 1;
#endif
  if (pick == 1) {
    append_to_lognow_file("`4  Little Sarah is declared missing today.\n");
  }
  if (pick == 2) {
    append_to_lognow_file("`4  A small girl was missing today.\n");
  }
  if (pick == 3) {
    append_to_lognow_file(
        "`4  The town is in grief.  Several "
        "children didn't come home today.\n");
  }
  if (pick == 4) {
    append_to_lognow_file(
        "`4  Dragon sighting reported today "
        "by a drunken old man.\n");
  }
  if (pick == 5) {
    append_to_lognow_file(
        "`4  Despair covers the land - more bloody "
        "remains have been found today.\n");
  }
  if (pick == 6) {
    append_to_lognow_file(
        "`4  A group of children did not return "
        "from a nature walk today.\n");
  }
  /* news items 7 to 11 */
  if (pick == 7) {
    append_to_lognow_file(
        "`4  The land is in chaos today.  Will "
        "the abductions ever stop?\n");
  }
  if (pick == 8) {
    append_to_lognow_file(
        "`4  Dragon scales have been found in the "
        "forest today..Old or new?\n");
  }
  if (pick == 9) {
    append_to_lognow_file("`4  Several farmers report missing cattle today.\n");
  }
  if (pick == 10) {
    append_to_lognow_file(
        "`4  A Child was found today!  But "
        "scared deaf and dumb.\n");
  }
  if (pick == 11) {
    append_to_lognow_file(
        "`4  A forest fire rages unchecked - "
        "the cause is unknown.\n");
  }
  /* close the heading of the log and store the new day */
  log_separator_line();
  save_config_file();
  /* copy PLAYER.DAT to PLAYER.BAK record by record, ageing as we go */
#ifdef GCWINNT
  sprintf(oldpath, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
  sprintf(newpath, "RTSLORD%s\\PLAYER.BAK", LORD_INSTANCE);
#else
  sprintf(oldpath, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
  sprintf(newpath, "RTSLORD%s\\PLAYER.BAK", GAME_NO);
#endif
  if (!file_exists(oldpath)) {
    return;
  }
  fin = fopen(oldpath, "rb");
  fout = fopen(newpath, "wb");
#ifdef GCWINNT
  /* the records are sizeof(struct chan) bytes long */
  recsz = sizeof(struct chan);
#else
  /* the records are 0xEC bytes long */
  recsz = 236L;
#endif
  for (i = 0; fread(chan_b, recsz, 1, fin); i++) {
    if ((chan_b->level < 1) | (chan_b->level > 12)) {
      break;
    }
    /* remember which account is being copied */
    curplr->acct_b = i;
    if (strlen(lordlist[i].name) > 1) {
      /* absent for longer than the configured limit: the name
         and user-id are replaced by the placeholder */
#ifdef GCWINNT
      if (lordcfg.inactive_days > 0L) {
        if (
            lordcfg.game_days >
            (long)chan_b->last_day + lordcfg.inactive_days) {
          chan_b->name_len = copy_text_return_len(chan_b->name, "X");
          chan_b->userid_len = copy_text_return_len(chan_b->userid, "X");
        }
#else
      if (lordcfg.inactive_days > 0L &&
          (unsigned)lordcfg.game_days >
              (unsigned)chan_b->last_day + lordcfg.inactive_days) {
        chan_b->name_len = copy_text_return_len(chan_b->name, "X");
        chan_b->userid_len = copy_text_return_len(chan_b->userid, "X");
#endif
      }
      /* the day stamp is behind: clear the flag, set the stamp */
#ifdef GCWINNT
      if (lordcfg.game_days > chan_b->day_stamp + 1) {
#else
      if (chan_b->day_stamp + 1 < (unsigned)lordcfg.game_days) {
#endif
        chan_b->dead = 0;
        chan_b->day_stamp = lordcfg.game_days;
      }
    }
    fwrite(chan_b, recsz, 1, fout);
  }
  /* put the copy back over PLAYER.DAT and reload the game's lists */
  fclose(fin);
  fclose(fout);
#ifndef GCWINNT
  flush_output(usrnum);
#endif
  copy_file(newpath, oldpath);
  load_player_file();
  write_spouse_news();
}

#ifdef GCWINNT
/*
Sends the text collected for a channel and clears the output buffer, so
that the next prf() starts afresh (outprf, then clrprf).  Called 13 times
after a screen or a line of text.
*/
#else
/*
Sends the text collected for a channel and clears the output buffer, so
that the next prf() starts afresh (outprf, then clrprf).  Called 13 times
after a screen or a line of text.
*/
#endif
/* Send the queued text to the current channel and clear the print buffer. */
void flush_output(          /* send and clear the output buffer     */
                  int unum) /*   channel to send to                 */
{
  outprf(unum);
  clrprf();
}

#ifdef GCWINNT
/*
Handles a player's turn in a two-player scene (the partner is found by
the second account number of the record, +0x277).  The user's sub-state
is set to 0xE6 first.  When the partner is no longer online, a message
about the hang-up is shown, the status screens are drawn, the record's
state word (+0x27B) is set to 0xC5 and the player-record reader at 3:5D0C
is called.  Otherwise: with the record's flag (+0x3BA) at 1 the prompt is
redrawn and the flag cleared; with the pending key (buf9c12[0]) 'A' the
player is told that it is not their turn; 'Y' calls 2:7138, then 'S' or
'V' call 3:B1D6 and 'P' calls 4:0000 (each followed by a blank line and
the prompt, 2:D645).  Always returns 1.
*/
#else
/*
Handles a player's turn in a two-player scene (the partner is found by
the second account number of the record, +0x277).  The user's sub-state
is set to 0xE6 first.  When the partner is no longer online, a message
about the hang-up is shown, the status screens are drawn, the record's
state word (+0x27B) is set to 0xC5 and the player-record reader at 3:5D0C
is called.  Otherwise: with the record's flag (+0x3BA) at 1 the prompt is
redrawn and the flag cleared; with the pending key (buf9c12[0]) 'A' the
player is told that it is not their turn; 'Y' calls 2:7138, then 'S' or
'V' call 3:B1D6 and 'P' calls 4:0000 (each followed by a blank line and
the prompt, 2:D645).  Always returns 1.
*/
#endif
/* Handles a player's turn in a two-player scene (the partner is found by
 * the second account number of the record, +0x277). */
STATIC int turn_notice(void) /* handle the partner's turn            */
{
  /* sub-state of the scene, then look for the partner */
  usrptr->substt = 230;
  set_menu_keys_for_state();
  if (!find_player_by_account(curplr->acct_b)) {
    /* the partner has left: say so, show the status, go back */
    usrptr->substt = 238;
    set_menu_keys_for_state();
    prf(colour_to_ansi_buf1("\n\n  `2Damn!  `0%s `2has hung up.  "
                            "But why not kick his ass anyway?\n\n"),
        curplr->foe_name);
    show_own_fight_status();
    curplr->state = 197;
    read_player_record();
    return (1);
  } else if (curplr->draw_screen == 1) {
    /* a pending flag: redraw the prompt and clear it */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  } else if (buf9c12[0] == 'A') {
    /* pending key A: it is not the player's turn */
    prf(colour_to_ansi_buf1("\n\n  `bIt isn't your turn.`2\n\n"));
    show_prompt_with_figures(usrnum);
    return (1);
  } else {
    /* the other pending keys each open their own screen */
    if (buf9c12[0] == 'Y') {
      prompt_for_scream();
    }
    if ((buf9c12[0] == 'S') | (buf9c12[0] == 'V')) {
      show_status_with_skills();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    } else if (buf9c12[0] == 'P') {
      prf("\n");
      show_online_list();
      prf("\n");
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      return 1;
#endif
    }
  }
#ifdef GCWINNT
  return 1;
#else
  return (1);
#endif
}
#ifdef GCWINNT
/*
Status screens shown after a fight: the player's gold in hand (channel
record +0x48) and the second figure of the player record (+0x445) are
formatted with thousands separators, then the name line comes out with
those two figures.  If the record's field +0x279 is above -1 a second
message follows.  The uses left of the three special skills (channel
record +0xD9, +0xDA and +0xDB: death knight attack, mystical and thieving
skills) are listed when non-zero, and the prompt message ends the screen
with the player's list-entry name.
*/
#else
/*
Status screens shown after a fight: the player's gold in hand (channel
record +0x48) and the second figure of the player record (+0x445) are
formatted with thousands separators, then the name line comes out with
those two figures.  If the record's field +0x279 is above -1 a second
message follows.  The uses left of the three special skills (channel
record +0xD9, +0xDA and +0xDB: death knight attack, mystical and thieving
skills) are listed when non-zero, and the prompt message ends the screen
with the player's list-entry name.
*/
#endif
/* Show the current fighter's gold and remaining special skill uses. */
void show_own_fight_status(void) /* show gold and special skill uses     */
{
  long val;
  char gold[20], bank[20]; /* gold involved in the transaction or award */
  char line[200]; /* one line of text being read or formatted */

  /* the two figures with thousands separators */
  val = chan_a->hit_points;
  strcpy(gold, format_with_commas(val));
  val = curplr->foe_hp;
  strcpy(bank, format_with_commas(val));
  flush_output(usrnum);
  /* the name line, with a second message when the field is set */
  strcpy(line, curplr->foe_name);
  strcat(line, "`2");
  prfmsg(FIGHTNUM, gold, colour_to_ansi_buf1(line), bank);
  if (curplr->foe_chan > -1) {
    prfmsg(FIGHTYEL);
  }
  if ((chan_a->dk_uses > 0) | (chan_a->thief_uses > 0) |
      (chan_a->mystic_uses > 0)) {
    prf("\n");
  }
  /* the uses left of the three special skills, when there are any */
  strcpy(line, colour_to_ansi_buf1("`%"));
  if (chan_a->dk_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0D`2)eathknight Attack      "
                            "(%s%d`2)\n"),
        line, chan_a->dk_uses);
  }
  if (chan_a->mystic_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0M`2)ystical Skills         "
                            "(%s%d`2)\n"),
        line, chan_a->mystic_uses);
  }
  if (chan_a->thief_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0T`2)hieving Skills         "
                            "(%s%d`2)\n"),
        line, chan_a->thief_uses);
  }
  /* the prompt, with the player's name from the list */
  prfmsg(FIGHTPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
}

#ifdef GCWINNT
/*
Status screens shown after a fight, the twin of show_own_fight_status for
the other side of the fight: the figure in the second channel record
(+0x48) and the second figure of the other player's record (+0x445) are
formatted with thousands separators, the output is flushed for the
current player's channel (record field +0x279), and the name line comes
out with the current player's game name and those two figures.  If the
other player's field +0x279 is above -1 a second message follows.  The
uses left of the three special skills (second channel record +0xD9,
+0xDA and +0xDB: death knight attack, mystical and thieving skills) are
listed when non-zero, and the prompt message ends the screen with the
current player's text field (+0x3BE).
*/
#else
/*
Status screens shown after a fight, the twin of show_own_fight_status for
the other side of the fight: the figure in the second channel record
(+0x48) and the second figure of the other player's record (+0x445) are
formatted with thousands separators, the output is flushed for the
current player's channel (record field +0x279), and the name line comes
out with the current player's game name and those two figures.  If the
other player's field +0x279 is above -1 a second message follows.  The
uses left of the three special skills (second channel record +0xD9,
+0xDA and +0xDB: death knight attack, mystical and thieving skills) are
listed when non-zero, and the prompt message ends the screen with the
current player's text field (+0x3BE).
*/
#endif
/* Show the other fighter's status using the opponent's channel record. */
STATIC void show_opponent_fight_status(
    void) /* show gold and special skill uses     */
{
  long val;
  char gold[20], bank[20]; /* gold involved in the transaction or award */
  char line[200]; /* one line of text being read or formatted */

  /* the two figures with thousands separators */
  val = chan_b->hit_points;
  strcpy(gold, format_with_commas(val));
  val = othplr->foe_hp;
  strcpy(bank, format_with_commas(val));
  flush_output(curplr->foe_chan);
  /* the name line, with a second message when the field is set */
  prfmsg(FIGHTNUM, gold, colour_to_ansi_buf1(curplr->name), bank);
  if (othplr->foe_chan > -1) {
    prfmsg(FIGHTYEL);
  }
  if ((chan_b->dk_uses > 0) | (chan_b->thief_uses > 0) |
      (chan_b->mystic_uses > 0)) {
    prf("\n");
  }
  /* the uses left of the three special skills, when there are any */
  strcpy(line, colour_to_ansi_buf1("`%"));
  if (chan_b->dk_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0D`2)eathknight Attack      "
                            "(%s%d`2)\n"),
        line, chan_b->dk_uses);
  }
  if (chan_b->mystic_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0M`2)ystical Skills         "
                            "(%s%d`2)\n"),
        line, chan_b->mystic_uses);
  }
  if (chan_b->thief_uses > 0) {
    prf(colour_to_ansi_buf1("  `2(`0T`2)hieving Skills         "
                            "(%s%d`2)\n"),
        line, chan_b->thief_uses);
  }
  /* the prompt, with the player's text field */
  strcpy(line, curplr->foe_name);
  strcat(line, "`2");
  prfmsg(FIGHTPMT, colour_to_ansi_buf1(line));
}

#ifdef GCWINNT
/*
Translates the colour codes of the game's text into ANSI sequences and
returns the result, which is built in a 255-byte buffer shared by all
calls (27 callers).  A back-quote and one character select a colour,
"r" and a digit after the back-quote a background colour; any other
character is copied as it is.
*/
/* Translate inline colour codes to ANSI in the first shared output buffer. */
char *colour_to_ansi_buf1(            /* translate colour codes, buf 1   */
                          char *text) /*   text with colour codes             */
#else
/*
Translates the colour codes of the game's text into ANSI sequences and
returns the result, which is built in a 255-byte buffer shared by all
calls (27 callers).  A back-quote and one character select a colour,
"r" and a digit after the back-quote a background colour; any other
character is copied as it is.
*/
/* Translate inline colour codes to ANSI in the first shared output buffer. */
char* colour_to_ansi_buf1(            /* translate colour codes, buf 1   */
                          char* text) /*   text with colour codes             */
#endif
{
  int i;

  buf1310[0] = '\0';
  for (i = 0; text[i]; i++) {
    if (text[i] == '`') {
      /* a back-quote starts a colour code */
      i++;
      /* clear the screen */
      if (text[i] == 'c') {
        strncat(buf1310, "\x1b[2J\n\n", 20);
      }
      /* digits 1 to 7: the normal colours */
      if (text[i] == '1') {
        strncat(buf1310, "\x1b[0;34m", 20);
      }
      if (text[i] == '2') {
        strncat(buf1310, "\x1b[0;32m", 20);
      }
      if (text[i] == '3') {
        strncat(buf1310, "\x1b[0;36m", 20);
      }
      if (text[i] == '4') {
        strncat(buf1310, "\x1b[0;31m", 20);
      }
      if (text[i] == '5') {
        strncat(buf1310, "\x1b[0;35m", 20);
      }
      if (text[i] == '6') {
        strncat(buf1310, "\x1b[0;33m", 20);
      }
      if (text[i] == '7') {
        strncat(buf1310, "\x1b[0;37m", 20);
      }
      /* 8, 9 and 0: bright black, blue and green */
      if (text[i] == '8') {
        strncat(buf1310, "\x1b[1;30m", 20);
      }
      if (text[i] == '9') {
        strncat(buf1310, "\x1b[1;34m", 20);
      }
      if (text[i] == '0') {
        strncat(buf1310, "\x1b[1;32m", 20);
      }
      /* symbols: the other bright colours */
      if (text[i] == '!') {
        strncat(buf1310, "\x1b[1;36m", 20);
      }
      if (text[i] == '@') {
        strncat(buf1310, "\x1b[1;31m", 20);
      }
      if (text[i] == '#') {
        strncat(buf1310, "\x1b[1;35m", 20);
      }
      if (text[i] == '$') {
        strncat(buf1310, "\x1b[1;33m", 20);
      }
      if (text[i] == '%') {
        strncat(buf1310, "\x1b[1;37m", 20);
      }
      /* new line */
      if (text[i] == 'n') {
        strncat(buf1310, "\n", 20);
      }
      /* blinking red */
      if (text[i] == 'b') {
        strncat(buf1310, "\x1b[0;31;5m", 20);
      }
      /* "r" and a digit select a background colour */
      if (text[i] == 'r') {
        i++;
        if (text[i] == '0') {
          strncat(buf1310, "\x1b[40m", 20);
        }
        /* "r1": blue background */
        if (text[i] == '1') {
          strncat(buf1310, "\x1b[44m", 20);
        }
        if (text[i] == '2') {
          strncat(buf1310, "\x1b[42m", 20);
        }
        if (text[i] == '3') {
          strncat(buf1310, "\x1b[43m", 20);
        }
        if (text[i] == '4') {
          strncat(buf1310, "\x1b[41m", 20);
        }
        if (text[i] == '5') {
          strncat(buf1310, "\x1b[45m", 20);
        }
        if (text[i] == '6') {
          strncat(buf1310, "\x1b[47m", 20);
        }
        if (text[i] == '7') {
          strncat(buf1310, "\x1b[46m", 20);
        }
      }
    } else {
      /* any other character is copied as it is */
      append_character(buf1310, text[i]);
    }
  }
  return (buf1310);
}

#ifdef GCWINNT
/*
Same translation as the first colour-code translator (2:2F86), with the
same table of 26 codes, but built in a second 255-byte buffer of its
own and called from 8 places.
*/
/* Translate inline colour codes using the second shared buffer to preserve
 * the first. */
char *colour_to_ansi_buf2(            /* translate colour codes, buf 2   */
                          char *text) /*   text with colour codes             */
#else
/*
Same translation as the first colour-code translator (2:2F86), with the
same table of 26 codes, but built in a second 255-byte buffer of its
own and called from 8 places.
*/
/* Translate inline colour codes using the second shared buffer to preserve
 * the first. */
char* colour_to_ansi_buf2(            /* translate colour codes, buf 2   */
                          char* text) /*   text with colour codes             */
#endif
{
  int i;

  buf160d[0] = '\0';
  for (i = 0; text[i]; i++) {
    if (text[i] == '`') {
      /* a back-quote starts a colour code */
      i++;
      /* clear the screen */
      if (text[i] == 'c') {
        strncat(buf160d, "\x1b[2J\n\n", 20);
      }
      /* digits 1 to 7: the normal colours */
      if (text[i] == '1') {
        strncat(buf160d, "\x1b[0;34m", 20);
      }
      if (text[i] == '2') {
        strncat(buf160d, "\x1b[0;32m", 20);
      }
      if (text[i] == '3') {
        strncat(buf160d, "\x1b[0;36m", 20);
      }
      if (text[i] == '4') {
        strncat(buf160d, "\x1b[0;31m", 20);
      }
      if (text[i] == '5') {
        strncat(buf160d, "\x1b[0;35m", 20);
      }
      if (text[i] == '6') {
        strncat(buf160d, "\x1b[0;33m", 20);
      }
      if (text[i] == '7') {
        strncat(buf160d, "\x1b[0;37m", 20);
      }
      /* 8, 9 and 0: bright black, blue and green */
      if (text[i] == '8') {
        strncat(buf160d, "\x1b[1;30m", 20);
      }
      if (text[i] == '9') {
        strncat(buf160d, "\x1b[1;34m", 20);
      }
      if (text[i] == '0') {
        strncat(buf160d, "\x1b[1;32m", 20);
      }
      /* symbols: the other bright colours */
      if (text[i] == '!') {
        strncat(buf160d, "\x1b[1;36m", 20);
      }
      if (text[i] == '@') {
        strncat(buf160d, "\x1b[1;31m", 20);
      }
      if (text[i] == '#') {
        strncat(buf160d, "\x1b[1;35m", 20);
      }
      if (text[i] == '$') {
        strncat(buf160d, "\x1b[1;33m", 20);
      }
      if (text[i] == '%') {
        strncat(buf160d, "\x1b[1;37m", 20);
      }
      /* new line */
      if (text[i] == 'n') {
        strncat(buf160d, "\n", 20);
      }
      /* blinking red */
      if (text[i] == 'b') {
        strncat(buf160d, "\x1b[0;31;5m", 20);
      }
      /* "r" and a digit select a background colour */
      if (text[i] == 'r') {
        i++;
        if (text[i] == '0') {
          strncat(buf160d, "\x1b[40m", 20);
        }
        /* "r1": blue background */
        if (text[i] == '1') {
          strncat(buf160d, "\x1b[44m", 20);
        }
        if (text[i] == '2') {
          strncat(buf160d, "\x1b[42m", 20);
        }
        if (text[i] == '3') {
          strncat(buf160d, "\x1b[43m", 20);
        }
        if (text[i] == '4') {
          strncat(buf160d, "\x1b[41m", 20);
        }
        if (text[i] == '5') {
          strncat(buf160d, "\x1b[45m", 20);
        }
        if (text[i] == '6') {
          strncat(buf160d, "\x1b[47m", 20);
        }
        if (text[i] == '7') {
          strncat(buf160d, "\x1b[46m", 20);
        }
      }
    } else {
      /* any other character is copied as it is */
      append_character(buf160d, text[i]);
    }
  }
  return (buf160d);
}

#ifdef GCWINNT
/*
The end of a fight.  Called when one side of a fight has no hit points
left.  The function first shows the two figures that the end messages
use (the gold of the opponent and its experience, formatted with
commas) and, when the player fell and a fairy was trapped earlier,
revives the player.  It then tells the cases apart by the opponent
(account number in +0x277, hit points of the opponent in +0x445, the
opponent's strength in +0x251) and by the player's own hit points.
*/
#else
/*
The end of a fight.  Called when one side of a fight has no hit points
left.  The function first shows the two figures that the end messages
use (the gold of the opponent and its experience, formatted with
commas) and, when the player fell and a fairy was trapped earlier,
revives the player.  It then tells the cases apart by the opponent
(account number in +0x277, hit points of the opponent in +0x445, the
opponent's strength in +0x251) and by the player's own hit points.
*/
#endif
/* The end of a fight. */
int resolve_fight_outcome(void) {
  long bal;         /* long handed to format_with_commas    */
  int rc;           /* result of the press statement        */
  int which;        /* what the forest gives                */
  char comma_b[20]; /* the experience with commas           */
  char comma_a[20]; /* the gold with commas                 */
  char text[300];   /* text for the log and the mail        */
  char path[200];   /* mail file or random-line file name   */
  char tmp[300];    /* text with ANSI colours               */
  char xp[20];      /* experience with commas               */

  /* the two figures used by the end messages */
  bal = curplr->foe_gold;
  strcpy(comma_a, format_with_commas(bal));
  bal = curplr->foe_exp;
  strcpy(comma_b, format_with_commas(bal));
  flush_output(usrnum);

  /* the player fell but a fairy was trapped earlier */
  /* a player out of hit points with a fairy in hand is saved by the
     fairy */
  if (chan_a->hit_points < 1 && curplr->fairy != 0) {
    prf(colour_to_ansi_buf1(
        "  `2You fall hard.  You feel blood freely flowing from your "
        "huge\n"));
    prf(colour_to_ansi_buf1(
        "  `2headwound - I have failed, you whisper.  Softly.  With "
        "your last\n"));
    prf(colour_to_ansi_buf1(
        "  `2breath, you free the tiny creature you trapped "
        "earlier.\n"));
    prf(colour_to_ansi_buf1(
        "\n  `%A FAIRY SHOOTS OUT OF YOUR PANTS AND KISSES YOU IN "
        "GRATITUDE!\n"));
    prf(colour_to_ansi_buf1("\n  `2Your opponent gasps as you stand up.\n"));
    flush_output(usrnum);
    curplr->fairy = 0;
    chan_a->hit_points = chan_a->max_hit_points;
    show_prompt_with_figures(usrnum);
  }

  if (curplr->master_exp > 50L && curplr->foe_hp < 1L) {
    /* a strong monster is beaten: reward and level */
    /* the fight is over: no half damage any more */
    curplr->half_damage = 0;
    /* what the player gains from the fight */
    prf(colour_to_ansi_buf1("  `%You have bested %s!\n\n  `%%s\n\n"),
        curplr->foe_name, curplr->typed_text);
    prf(colour_to_ansi_buf1(
            "`2  You receive `0%s `2hitpoints, `0%s `2strength and `0%s "
            "`2defense points!\n\n"),
        l2as(curplr->master_hp_gain), l2as(curplr->master_str_gain),
        l2as(curplr->master_def_gain));
    /* add the gains to the character and go up a level */
    chan_a->strength += curplr->master_str_gain;
    chan_a->max_hit_points += curplr->master_hp_gain;
    chan_a->defense += curplr->master_def_gain;
    chan_a->level++;
    prf(colour_to_ansi_buf1("  `%YOU ARE NOW LEVEL %d.\n"), chan_a->level);
    /* ask for a key, then back to the menu */
    usrptr->substt = 168;
    curplr->draw_screen = 1;
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    curplr->prompt_msg = 46;
    chan_a->master_tired = 0;
    chan_a->hit_points = chan_a->max_hit_points;
    /* write the win to the log */
    sprintf(text, "  `0%s`2 has beaten `%%%s`2!\n", curplr->name,
            curplr->foe_name);
    append_to_lognow_file(text);
    log_separator_line();
    raise_class_skill();
    prfmsg(PAUSE);
    return (1);
  } else if (curplr->master_exp > 50L && chan_a->hit_points < 1) {
    /* a strong monster has beaten the player */
    /* the message depends on the level of the character */
    if (chan_a->level == 7) {
      prfmsg(TURGLOSF, curplr->foe_name, curplr->foe_attack);
    } else {
      prfmsg(TURGLOST, curplr->foe_name, curplr->foe_attack);
    }
    /* wait for a key, then the hit points are restored */
    usrptr->substt = 168;
    curplr->draw_screen = 1;
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    prfmsg(PAUSE);
    curplr->prompt_msg = 46;
    chan_a->master_tired = 5;
    chan_a->hit_points = chan_a->max_hit_points;
#ifdef GCWINNT
    return 1;
#endif
  } else if (curplr->acct_b < 0 && curplr->foe_hp < 1L) {
    /* a monster of the forest is beaten */
    curplr->half_damage = 0;
    /* a flag decides whether the forest gives extra */
    if (finish_shown != 0) {
      prf(colour_to_ansi_buf1("  `2"));
      prf(colour_to_ansi_buf1(curplr->foe_death_text));
      prf("\n\n");
      /* one chance in three each: gold or a gem */
#ifdef GCWINNT
      which = random(3) + 1;
#else
      which = (int)(rand() * 3L / 32768L) + 1;
#endif
      if (which == 1) {
        chan_a->gold += curplr->foe_gold;
        prf(colour_to_ansi_buf1("  `2You find more gold than expected!\n\n"));
        bal = curplr->foe_gold + curplr->foe_gold;
        strcpy(comma_a, format_with_commas(bal));
      }
      if (which == 2) {
        chan_a->gems++;
        prf(colour_to_ansi_buf1("  `2You find a `0Gem`2!\n\n"));
      }
    }
    /* experience and gold of the opponent go to the player,
       and neither may pass 2,000,000,000 */
    chan_a->experience = chan_a->experience + curplr->foe_exp;
    chan_a->gold = chan_a->gold + curplr->foe_gold;
    if (chan_a->experience > 2000000000L) {
      chan_a->experience = 2000000000L;
    }
    if (chan_a->experience < 0L) {
      chan_a->experience = 2000000000L;
    }
    if (chan_a->gold > 2000000000L) {
      chan_a->gold = 2000000000L;
    }
    if (chan_a->gold < 0L) {
      chan_a->gold = 2000000000L;
    }
    if (sameas(curplr->foe_name, "`4The Red Dragon`2")) {
      /* the Red Dragon is slain: the player is a hero and
         starts over */
      sprintf(text,
              "  `r4  `r0`0 %s `2has slain `4The Red Dragon`2 and "
              "become a hero! `r4  `r0\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
      prf(colour_to_ansi_buf1("  `%You have slain the evil one!\n"));
      chan_a->level = 1;
      chan_a->max_hit_points = 20;
#ifdef GCWINNT
      chan_a->hit_points = chan_a->max_hit_points;
#else
      chan_a->hit_points = 20;
#endif
      chan_a->weapon_num = 1;
      strcpy(chan_a->weapon, "Stick");
      /* back to the first level with the starting kit */
      chan_a->gold = 500L;
      chan_a->bank_gold = 0L;
      chan_a->defense = 1;
      chan_a->strength = 10;
      chan_a->gems = 10;
      strcpy(chan_a->armour, "Coat");
      chan_a->armour_num = 1;
      chan_a->dead = 0;
      chan_a->room_rented = 0;
      chan_a->experience = 10L;
      /* the day's forest and player fights, from the configuration */
      chan_a->forest_fights = chan_a->children + (int)lordcfg.forest_per_day;
      chan_a->player_fights = (int)lordcfg.player_per_day;
      chan_a->mail_sent = 0;
      chan_a->tip_due = 1;
      chan_a->dragon_kills = chan_a->dragon_kills + 1;
      usrptr->substt = 218;
      curplr->state = 0;
      curplr->draw_screen = 1;
      set_menu_keys_for_state();
      prfmsg(PAUSE);
      return (1);
    } else {
      /* end of fight message, then the town menu */
      prfmsg(ENDFIGHT, colour_to_ansi_buf1(curplr->foe_name), comma_a, comma_b);
      usrptr->substt = 210;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      curplr->pause_due = 1;
#ifdef GCWINNT
      return 1;
#endif
    }
  } else if (curplr->acct_b >= 0 && curplr->foe_hp < 1L) {
    /* another player is beaten */
    curplr->has_killed = 1;
    curplr->half_damage = 0;
    /* one more player killed */
    chan_a->player_kills++;
    chan_a->experience += curplr->foe_exp / 2L;
    chan_a->gold += curplr->foe_gold;
    if (chan_a->experience > 2000000000L) {
      chan_a->experience = 2000000000L;
    }
    if (chan_a->experience < 0L) {
      chan_a->experience = 2000000000L;
    }
    if (chan_a->gold > 2000000000L) {
      chan_a->gold = 2000000000L;
    }
    if (chan_a->gold < 0L) {
      chan_a->gold = 2000000000L;
    }
    /* the loser loses a tenth of the experience and all gold */
    strcpy(xp, format_with_commas(chan_b->experience / 10L));
    chan_b->experience -= chan_b->experience / 10L;
    chan_b->gold = 0L;
    chan_b->dead = 5;
    chan_b->hit_points = 0;
    chan_b->day_stamp = lordcfg.game_days;
    /* tell the winner and save the loser */
    strcpy(comma_b, format_with_commas(curplr->foe_exp / 2L));
    prfmsg(ENDFIGHT, colour_to_ansi_buf1(curplr->foe_name), comma_a, comma_b);
    flush_output(usrnum);
    if (curplr->state != 196) {
      save_player_from_chan_b();
    }
    curplr->in_fight = 0;
    curplr->draw_screen = 1;
    if (curplr->state != 196) {
      /* the other player is offline: leave a mail */
      sprintf(text, "  `0%s`2 has killed `5%s`2!\n", curplr->name,
              curplr->foe_name);
      append_to_lognow_file(text);
      /* the mail file of the loser */
#ifdef GCWINNT
      sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
      sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
      append_text_to_file("\n  `%YOU HAVE BEEN ATTACKED!\n", path);
      append_text_to_file(
          "  "
          "`0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
          "=-=-\n",
          path);
      if (lordlist[curplr->acct_b].room_rented == 5) {
        sprintf(text, "  `0%s `2has broken into your room at the Inn!\n",
                curplr->name);
      } else {
        sprintf(text, "  `0%s `2has attacked you!\n", curplr->name);
      }
      append_text_to_file(text, path);
      sprintf(text, "  `0%s `2has killed you!\n", curplr->name);
      append_text_to_file(text, path);
      sprintf(text, "  `2You lose `0%s `2experience!\n", xp);
      append_text_to_file(text, path);
    } else {
      /* an online duel: tell the other player and everybody */
      sprintf(text, "  `0%s`2 has killed `5%s`2 in an `%%online duel`2!\n",
              curplr->name, curplr->foe_name);
      append_to_lognow_file(text);
      log_separator_line();
      sprintf(text, "`0%s `4kills `0%s`2!", curplr->name, curplr->foe_name);
      send_action_to_others(text);
      /* the loser is told and sent to the town square */
      othplr = ptrblok(plrblock, curplr->foe_chan);
      chan_b = chan_base_a + curplr->foe_chan;
      prfmsg(JABKILL, curplr->name);
      othplr->prompt_msg = 125;
      outprf(curplr->foe_chan);
      clrprf();
      othplr->state = 198;
      othplr->foe_chan = -1;
      strcpy(othplr->menu_keys, " ");
      /* back to the winner and its channel */
      curplr = ptrblok(plrblock, usrnum);
      chan_a = chan_base_a + usrnum;
      curplr->draw_screen = 0;
      usrptr->substt = 117;
      set_menu_keys_for_state();
      curplr->input_mode = 2;
      pascal_to_c_string(text, chan_a->weapon_len, chan_a->weapon);
      prfmsg(JKILLER, text);
      show_jabber_room_members();
      curplr->foe_chan = -1;
      curplr->acct_b = -1;
      curplr->state = 195;
      return (1);
    }
    return (press_statement_entry());
  } else if (curplr->acct_b >= 0 && chan_a->hit_points < 1) {
    /* the player was killed by another player */
    curplr->half_damage = 0;
    /* the winner takes half of the experience */
    chan_b->experience += chan_a->experience / 2L;
    if (chan_b->experience > 2000000000L) {
      chan_b->experience = 2000000000L;
    }
    if (chan_b->experience < 0L) {
      chan_b->experience = 2000000000L;
    }
    strcpy(xp, format_with_commas(chan_a->experience / 2L));
    chan_a->experience -= chan_a->experience / 10L;
    chan_a->gold = 0L;
    chan_a->dead = 5;
    chan_a->hit_points = 0;
    save_player_from_chan_b();
    curplr->in_fight = 0;
    curplr->draw_screen = 1;
    /* tell the player and write the log and the mail */
    /* the winner is told, the log records it and the loser gets a
       mail */
    prfmsg(MKILLED, colour_to_ansi_buf1(curplr->foe_name));
    prf("\n");
    sprintf(text, "  `0%s`2 has killed `5%s`2 in self defense!\n",
            curplr->foe_name, curplr->name);
    append_to_lognow_file(text);
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
    append_text_to_file("\n  `%YOU HAVE BEEN ATTACKED!\n", path);
    append_text_to_file(
        "  "
        "`0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
        "\n",
        path);
    if (lordlist[curplr->acct_b].room_rented == 5) {
      sprintf(text, "  `0%s `2has broken into your room at the Inn!\n",
              curplr->name);
    } else {
      sprintf(text, "  `0%s `2has attacked you!\n", curplr->name);
    }
    sprintf(text, "  `2You have killed `0%s `2in self defense!\n",
            curplr->name);
    append_text_to_file(text, path);
    sprintf(text, "  `2You receive `0%s `2experience!\n", xp);
    append_text_to_file(text, path);
    rc = press_statement_entry();
    return (rc);
  } else if (curplr->acct_b < 0 && chan_a->hit_points < 1) {
    /* the player was killed by a monster of the forest */
    curplr->half_damage = 0;
    /* a tenth of the experience and all gold are lost */
    chan_a->experience = chan_a->experience - chan_a->experience / 10L;
    chan_a->gold = 0L;
    chan_a->dead = 5;
    if (sameas(curplr->foe_name, "`4The Red Dragon`2")) {
      prf(colour_to_ansi_buf1(
          "  `4The Dragon pauses to look at you, then snorts a "
          "Dragon laugh and\n"));
      prf(colour_to_ansi_buf1(
          "  delicately rips your head off with the finess only a "
          "Dragon well practiced\n"));
      prf(colour_to_ansi_buf1("  in the art could do.\n"));
      sprintf(text,
              "  `r4  `r0 `2The `4Red Dragon`2 has eaten`0 %s "
              "`r4  `r0\n",
              curplr->name);
    } else {
      /* any other monster: a saying names the player and the
         monster */
      prfmsg(MKILLED, colour_to_ansi_buf1(curplr->foe_name));
      sprintf(text, "  `5%s`2 has been killed by `0%s`2!\n", curplr->name,
              curplr->foe_name);
      append_to_lognow_file(text);
#ifdef GCWINNT
      sprintf(path, "RTSLORD%s\\NORMSAY.DAT", LORD_INSTANCE);
#else
      sprintf(path, "RTSLORD%s\\NORMSAY.DAT", GAME_NO);
#endif
      read_random_text_line(path, text);
      strcpy(tmp, "`5");
      strncat(tmp, curplr->name, 100);
      strncat(tmp, "`2", 10);
      replace_word_in_text("`g", tmp, text);
      strcpy(tmp, "`0");
      strncat(tmp, curplr->foe_name, 100);
      strncat(tmp, "`2", 20);
      replace_word_in_text("`e", tmp, text);
    }
    /* the log line ends the fight; 0 for a dead player */
    append_to_lognow_file(text);
    log_separator_line();
    return (0);
  }
  return (1);
}

#ifdef GCWINNT
/*
The opponent strikes back in a fight.  The opponent's name is kept in
the player record at +0x3BE and the name of its attack at +0x404.  The
strength of the blow starts as half of the long at +0x3FB plus a random
share of that half (rand() scaled by 0x8000).  When the opponent is
"`4The Red Dragon`2", one of four attacks is drawn by a second random
number: 1 "Huge Claw", 2 "Swishing Tail", 3 "`bFlaming Breath`2" and 4
"Stomping The Ground"; the flaming breath doubles the blow.  The
defence of the current channel (chan_a +0x75) is taken off the blow, and
the result is halved when the player record's flag at +0x233 is set.
A positive result is announced with message HITBACK (opponent, "its",
"his" or "her" by the account in +0x277, attack, amount with commas) and
taken off the hit points at chan_a +0x48; zero or less gives the miss
message MISSED.
*/
#else
/*
The opponent strikes back in a fight.  The opponent's name is kept in
the player record at +0x3BE and the name of its attack at +0x404.  The
strength of the blow starts as half of the long at +0x3FB plus a random
share of that half (rand() scaled by 0x8000).  When the opponent is
"`4The Red Dragon`2", one of four attacks is drawn by a second random
number: 1 "Huge Claw", 2 "Swishing Tail", 3 "`bFlaming Breath`2" and 4
"Stomping The Ground"; the flaming breath doubles the blow.  The
defence of the current channel (chan_a +0x75) is taken off the blow, and
the result is halved when the player record's flag at +0x233 is set.
A positive result is announced with message HITBACK (opponent, "its",
"his" or "her" by the account in +0x277, attack, amount with commas) and
taken off the hit points at chan_a +0x48; zero or less gives the miss
message MISSED.
*/
#endif
/* The opponent strikes back in a fight. */
void monster_hits_back(void) {
  char his[10];     /* "its", "his" or "her"                */
  long result;      /* damage after defence                 */
  long half;        /* half of the long at +0x3FB           */
  long gold;        /* strength of the blow                 */
  long which;       /* attack drawn for the Red Dragon      */
  char commas[20];  /* the damage with thousands commas     */
  char monster[80]; /* attack name with ANSI colours        */
  char dragon[80];  /* opponent name with ANSI colours      */

  /* the blow: half the base value plus a random share of it */
  half = curplr->foe_strength / 2L;
#ifdef GCWINNT
  gold = random(half);
#else
  gold = (int)((long)rand() * half / 32768L);
#endif
  gold += curplr->foe_strength / 2L;

  /* the Red Dragon draws one of four attacks */
  if (sameas(curplr->foe_name, "`4The Red Dragon`2")) {
#ifdef GCWINNT
    which = random(4) + 1;
#else
    which = (int)(rand() * 4L / 32768L) + 1;
#endif
    if (which == 1) {
      strcpy(curplr->foe_attack, "Huge Claw");
    }
    if (which == 2) {
      strcpy(curplr->foe_attack, "Swishing Tail");
    }
    if (which == 3) {
      strcpy(curplr->foe_attack, "`bFlaming Breath`2");
    }
    if (which == 4) {
      strcpy(curplr->foe_attack, "Stomping The Ground");
    }
    /* the flaming breath hits twice as hard */
    if (which == 3) {
      gold <<= 1;
    }
  }

  /* damage after the defence; the first store is kept as the
     original has it */
  result = gold;
  result = gold - chan_a->defense;
  if (curplr->half_damage) {
    result = result / 2L;
  }
  strcpy(commas, format_with_commas(result));
  flush_output(usrnum);
  strcpy(dragon, colour_to_ansi_buf1(curplr->foe_name));
  strcpy(monster, colour_to_ansi_buf1(curplr->foe_attack));

  /* a hit: announce it and take the hit points off */
  if (result > 0) {
    if (curplr->acct_b < 0) {
      strcpy(his, "its");
    }
    if (curplr->acct_b > -1) {
      if (lordlist[curplr->acct_b].sex == 0) {
        strcpy(his, "his");
      } else {
        strcpy(his, "her");
      }
    }
    prfmsg(HITBACK, dragon, his, monster, commas);
    if (result > 0) {
      chan_a->hit_points -= result;
    }
  }

  /* no damage: the blow missed */
  if (result < 1) {
    prfmsg(MISSED, dragon);
  }
}

#ifdef GCWINNT
/*
The key of a fighter during a fight (substate 0xEE; the Mystical Skills menu
hands it a digit, and several screens return into it).  The fight is against
a forest monster, a teacher, another player who is online (state 0xC4 in the
player record at +0x27B, the opponent being found through +0x277/+0x279) or
a player who has left the realm meanwhile (state 0xC5).  In the order it
works:
  * The first call after the fight screen was entered (+0x3BA = 1) only
    shows the status screens and sets up the keys.
  * Y asks what to yell.  R runs away: from an online duel that loses it
    (the opponent gets JABWIN, the runner JABLOSE and goes to the jabber
    room); from a monster one time in nine the monster strikes first; a
    teacher (strength above 50, +0x251) does not let anyone go; a runner who
    broke into a player's room at the inn (+0x262 = 1, list +0x3F = 5) or
    otherwise attacked a sleeping player leaves that player a mail
    (MAIL<account>.DAT); the Red Dragon cannot be outrun.
  * T, M and D use the skills of the thief, mystical and death knight
    classes.  They are refused against a teacher and against a stronger
    player.  T and D make a finishing move (the strike is three times the
    base), M opens the Mystical Skills menu.
  * The digits 1 to 6 are the mystical skills: 1 Pinch Real Hard, 2
    Disappear (runs away), 3 Heat Wave, 4 Light Shield, 5 Shatter and 6 Mind
    Heal, costing 1, 4, 8, 12, 16 and 20 points of mind power (+0xDA).  1,
    3 and 5 strike, 4 makes the opponent's blows half as hard, 6 restores
    the hit points.
  * P lists the people online, S and V show the status with the skills and
    A attacks (a one in ten chance of a power move triples the strike).
  * The strike: half the fighter's strength (+0x77) plus a random share of
    it, less the opponent's defence (+0x4AE), halved by a Light Shield, never
    below one point.  Against an online player it is taken off his or her hit
    points and both players are shown the result; otherwise it is taken off
    the monster (+0x445), a horse may stumble and a child may die in the fight,
    and the monster strikes back (monster_hits_back).
  * At the end the fight outcome is decided (resolve_fight_outcome), whose
    result is returned.  Every other path returns 1.
Several tails are written out once in every arm and joined by the compiler;
the jumps into the strike code (strike_lands, strike_done, monsters_turn,
escape) are real gotos of the original.
*/
#else
/*
The key of a fighter during a fight (substate 0xEE; the Mystical Skills menu
hands it a digit, and several screens return into it).  The fight is against
a forest monster, a teacher, another player who is online (state 0xC4 in the
player record at +0x27B, the opponent being found through +0x277/+0x279) or
a player who has left the realm meanwhile (state 0xC5).  In the order it
works:
  * The first call after the fight screen was entered (+0x3BA = 1) only
    shows the status screens and sets up the keys.
  * Y asks what to yell.  R runs away: from an online duel that loses it
    (the opponent gets JABWIN, the runner JABLOSE and goes to the jabber
    room); from a monster one time in nine the monster strikes first; a
    teacher (strength above 50, +0x251) does not let anyone go; a runner who
    broke into a player's room at the inn (+0x262 = 1, list +0x3F = 5) or
    otherwise attacked a sleeping player leaves that player a mail
    (MAIL<account>.DAT); the Red Dragon cannot be outrun.
  * T, M and D use the skills of the thief, mystical and death knight
    classes.  They are refused against a teacher and against a stronger
    player.  T and D make a finishing move (the strike is three times the
    base), M opens the Mystical Skills menu.
  * The digits 1 to 6 are the mystical skills: 1 Pinch Real Hard, 2
    Disappear (runs away), 3 Heat Wave, 4 Light Shield, 5 Shatter and 6 Mind
    Heal, costing 1, 4, 8, 12, 16 and 20 points of mind power (+0xDA).  1,
    3 and 5 strike, 4 makes the opponent's blows half as hard, 6 restores
    the hit points.
  * P lists the people online, S and V show the status with the skills and
    A attacks (a one in ten chance of a power move triples the strike).
  * The strike: half the fighter's strength (+0x77) plus a random share of
    it, less the opponent's defence (+0x4AE), halved by a Light Shield, never
    below one point.  Against an online player it is taken off his or her hit
    points and both players are shown the result; otherwise it is taken off
    the monster (+0x445), a horse may stumble and a child may die in the fight,
    and the monster strikes back (monster_hits_back).
  * At the end the fight outcome is decided (resolve_fight_outcome), whose
    result is returned.  Every other path returns 1.
Several tails are written out once in every arm and joined by the compiler;
the jumps into the strike code (strike_lands, strike_done, monsters_turn,
escape) are real gotos of the original.
*/
#endif
/* Dispatch a combat keystroke for the player whose turn it is. */
int fight_round_key_command(void) /* fight round: key of a fighter        */
{
  long strike;     /* strength of the strike           */
  long half;       /* half of the fighter's strength   */
  long damage;     /* strike as taken off hit points   */
  char pron[10];   /* "his", "her", "he" or "she"      */
  char kin[10];    /* "Father", "Mother", "son"...     */
  char commas[20]; /* the strike with thousands commas */
  char name[80];   /* the player's coloured name       */
  char text[200];  /* a line of text                   */
  char path[200];  /* a mail file name                 */

  /* push out whatever is still waiting to be shown to this player */
#ifdef GCWINNT
  /* Preserve Borland register weighting without evaluating locals. */
  if (0) {
    (void)strike;
    (void)strike;
  }

#endif
  flush_output(usrnum);
  /* in an online duel the opponent's player and channel records are
     found again (they may have changed hands since the last key) */
  if (curplr->state == 0xC4 && find_player_by_account(curplr->acct_b)) {
    othplr = ptrblok(plrblock, curplr->foe_chan);
    chan_b = chan_base_a + curplr->foe_chan;
  }
  /* the opponent left the realm meanwhile: the duel goes on against the
     saved record of the opponent (state 0xC5) */
  if (curplr->state == 0xC4 && !find_player_by_account(curplr->acct_b)) {
    curplr->state = 197;
    read_player_record();
  }
  /* no finishing move has been shown yet in this round */
  finish_shown = 0;
  /* first call after the fight screen was entered: show the status
     screens and set up the keys; nothing is done with the key yet */
  if (curplr->draw_screen == 1) {
    show_own_fight_status();
    curplr->draw_screen = 0;
    set_menu_keys_for_state();
    return (1);
  }
  /* D, T and M are the skills of the three classes: none of them may be
     used against a teacher or against a stronger player */
  if ((buf9c12[0] == 'D') | (buf9c12[0] == 'T') | (buf9c12[0] == 'M')) {
    /* a teacher has a strength above 50 (+0x251 of the record) */
    if (curplr->master_exp > 50L) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2Your honor stops you from using the more "
          "unorthodox methods of\n  battle against your "
          "teacher.\n\n"));
      show_own_fight_status();
      return (1);
    }
    /* fighting another player (states 0xC3 to 0xC5): a fighter of a
       higher level has to be fought honourably, so the class skills
       are refused */
    if (!((curplr->state == 0xC3) | (curplr->state == 0xC4) |
          (curplr->state == 0xC5)) ||
        chan_a->level > chan_b->level) {
      if (((curplr->state == 0xC3) | (curplr->state == 0xC4) |
           (curplr->state == 0xC5) | curplr->in_fight) &&
          chan_a->level >= chan_b->level) {
        prf(colour_to_ansi_buf1(
            "\n\n  `2Your honor stops you from using the more "
            "unorthodox methods of\n  battle.\n\n"));
        show_own_fight_status();
        return (1);
      }
    }
  }
  /* Y: yell (the prompt asks what to scream) */
  if (buf9c12[0] == 'Y') {
    prompt_for_scream();
    return (1);
  }
  /* R: run away from the fight */
  if (buf9c12[0] == 'R') {
    /* running from an online duel loses it: the room hears the plea,
       the opponent wins (JABWIN) and the runner is sent back to the
       jabber room (JABLOSE) */
    if (curplr->state == 196) {
      sprintf(text, "`0\"Spare me!\", %s `2screams in terror.", curplr->name,
              curplr->foe_name);
      send_action_to_others(text);
      sprintf(text, "`0%s `2spares the life of `0%s`2.  This time.",
              curplr->foe_name, curplr->name);
      send_action_to_others(text);
      sprintf(text, "  `0%s `2has forced `5%s `2into submission in a duel!\n",
              curplr->foe_name, curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
      /* tell the opponent that he or she won and send him or her
         back to the jabber room; the opponent's record and channel
         are now the winner's */
      othplr = ptrblok(plrblock, curplr->foe_chan);
      prfmsg(JABWIN, colour_to_ansi_buf1(curplr->name));
      outprf(curplr->foe_chan);
      clrprf();
      othplr->prompt_msg = 125;
      othplr->state = 211;
      othplr->foe_chan = -1;
      othplr->acct_b = -1;
      strcpy(othplr->menu_keys, " ");
      /* back to the runner's own records; the runner lands in the
         jabber room (state 0x75, then the jabber room members are
         listed) */
      curplr->draw_screen = 0;
      curplr = ptrblok(plrblock, usrnum);
      chan_a = chan_base_a + usrnum;
      usrptr->substt = 117;
      set_menu_keys_for_state();
      curplr->input_mode = 2;
      pascal_to_c_string(text, chan_a->weapon_len, chan_a->weapon);
      prfmsg(JABLOSE, text, colour_to_ansi_buf1(curplr->foe_name));
      show_jabber_room_members();
      curplr->foe_chan = -1;
      curplr->state = 195;
      curplr->acct_b = -1;
      return (1);
    }
    /* a fight against a monster, a teacher or a player who is not
       online */
    else {
      /* a teacher does not let anyone run away */
      if (curplr->master_exp > 50L) {
        prf(colour_to_ansi_buf1(
            "\n\n  `2You came here to prove yourself and by "
            "God, that is\n  exactly what you are going to "
            "do!\n\n"));
        show_own_fight_status();
        return (1);
      }
      /* one time in nine the monster notices the runner and
         strikes first; after that blow the fight outcome is
         decided at once */
#ifdef GCWINNT
      if (random(9) == 0) {
#else
      if ((int)(rand() * 9L / 32768L) == 0) {
#endif
        prf(colour_to_ansi_buf1("\n\n  `0%s `2sees you!\n\n"),
            colour_to_ansi_buf2(curplr->foe_name));
        monster_hits_back();
        if (chan_a->hit_points > 0) {
          show_own_fight_status();
#ifndef GCWINNT
        } else {
          return (resolve_fight_outcome());
#endif
        }
        return (resolve_fight_outcome());
      }
      /* the runner gets away (this point is also reached from the
         Disappear skill, key 2) */
    escape:
      /* the opponent is asleep in a room at the inn: the runner
         broke in and the opponent is told about it by mail (file
         MAIL<account>.DAT) */
      if ((curplr->in_fight == 1) &
          (lordlist[curplr->acct_b].room_rented == 5)) {
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        append_text_to_file("\n  `%YOU HAVE BEEN ATTACKED!\n", path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-\n",
            path);
        sprintf(text,
                "  `0%s `2breaks into your room and tries to do you "
                "in!\n",
                curplr->name);
        append_text_to_file(text, path);
        if (buf9c12[0] == '2') {
          sprintf(text, "  `2`0%s `2disappears in a flash of light!\n",
                  curplr->name);
        } else {
          sprintf(text,
                  "  `2`0%s `2gets frightened and jumps out a "
                  "window!\n",
                  curplr->name);
        }
        append_text_to_file(text, path);
        /* the player goes back to the menu state 0x11A */
        usrptr->substt = 282;
        set_menu_keys_for_state();
        if (buf9c12[0] != '2') {
          prf(
              colour_to_ansi_buf1("\n\n  `2You get scared and jump out a "
                                  "window!\n"));
        }
        show_prompt_with_figures(usrnum);
        curplr->in_fight = 0;
        curplr->acct_b = -1;
        return (1);
      }
      /* any other attack on a player who is not online: leave him
         or her a mail about it */
      else if (curplr->in_fight == 1) {
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        append_text_to_file("\n  `%YOU HAVE BEEN ATTACKED!\n", path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-\n",
            path);
        sprintf(text, "  `0%s `2has attacked you!\n", curplr->name);
        append_text_to_file(text, path);
        if (buf9c12[0] == '2') {
          sprintf(text, "  `2`0%s `2disappears in a flash of light!\n",
                  curplr->name);
        } else {
          sprintf(text, "  `2`0%s `2runs away like a scared rabbit.\n",
                  curplr->name);
        }
        append_text_to_file(text, path);
        /* the player goes to the screen of state 0x3B */
        usrptr->substt = 59;
        set_menu_keys_for_state();
        if (buf9c12[0] != '2') {
          prf(colour_to_ansi_buf1(
                  "\n\n  `2You barely manage to escape!  `0%s`2 "
                  "laughs as you\n  scurry away.\n"),
              colour_to_ansi_buf2(curplr->foe_name));
        }
        show_prompt_with_figures(usrnum);
        curplr->in_fight = 0;
        curplr->acct_b = -1;
        return (1);
      }
      /* Disappear against an ordinary fight: pause, then back to
         the menu */
      else if (buf9c12[0] == '2') {
        usrptr->substt = 210;
        curplr->draw_screen = 1;
        prfmsg(PAUSE);
        return (1);
      }
      /* the Red Dragon: the runner flees in terror */
      else if (sameas(curplr->foe_name, "`4The Red Dragon`2")) {
        prf(
            colour_to_ansi_buf1("\n\n  `2You barely flip out of the way as the "
                                "`4Dragon`2 breathes huge\n"));
        prf(colour_to_ansi_buf1(
            "  amounts of fire where you were a second ago!  "
            "You run towards\n"));
        prf(colour_to_ansi_buf1("  the forest, screaming all the way!\n"));
        curplr->pause_due = 1;
        usrptr->substt = 210;
        set_menu_keys_for_state();
        curplr->draw_screen = 0;
        return (1);
      }
      /* a plain escape from a monster */
      else {
        usrptr->substt = 210;
        curplr->draw_screen = 1;
        return (town_square_extra_commands());
      }
    }
  }
  /* T: thieving skills (a cunning finishing move) */
  else if (buf9c12[0] == 'T') {
    /* needs a skill level of at least 1 or the thief class (+0xB3 =
       3) */
    if ((chan_a->thief_skill < 1) & (chan_a->skill_class != 3)) {
      prf(
          colour_to_ansi_buf1("\n\n  `2You sort of don't have any `0Thieving "
                              "Skills`2.\n\n"));
      show_own_fight_status();
      return (1);
    }
    /* the thieving uses of the day are spent (+0xDB) */
    if (chan_a->thief_uses < 1) {
      prf(
          colour_to_ansi_buf1("\n\n  `2You've already used all your `0Thieving "
                              "Skills`2 today.\n\n"));
      show_own_fight_status();
      return (1);
    }
    /* the strike: half the fighter's strength (+0x77) plus a random
       share of it, and three times as much for this ultra sneaky move */
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    strike = strike * 3L;
    prf(colour_to_ansi_buf1("\n\n  `%**ULTRA SNEAKY MOVE**"));
    /* one use of the skill is spent, then the finishing move is shown */
    chan_a->thief_uses--;
    strcpy(text, colour_to_ansi_buf1(curplr->foe_name));
    pascal_to_c_string(path, chan_a->weapon_len, chan_a->weapon);
    show_cunning_finishing_move(text, path);
    /* a finishing move has been shown in this round */
    finish_shown = 1;
    /* an online opponent sees the move too; then the strike lands */
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
      goto strike_lands;
#endif
    }
    flush_output(usrnum);
    sprintf(text, "`0%s `2uses a `1Thieving Skill`2!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `2uses a `1Thieving Skill`2!", curplr->name);
    prf(colour_to_ansi_buf1(text));
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
    goto strike_lands;
#endif
  }
  /* M: mystical skills menu (needs the skill level or the class 2 and
     some mind power left, +0xDA) */
  else if (buf9c12[0] == 'M') {
    if ((chan_a->mystic_skill < 1) & (chan_a->skill_class != 2)) {
      prf(
          colour_to_ansi_buf1("\n\n  `2You sort of don't have any `5Mystical "
                              "Skills`2.\n\n"));
      show_own_fight_status();
      return (1);
    }
    if (chan_a->mystic_uses < 1) {
      prfmsg(TIRED);
      show_own_fight_status();
      return (1);
    }
    curplr->draw_screen = 1;
    return (mystical_skills_menu());
  }
  /* D: death knight skills (a gory finishing blow); needs the skill
     level or the class 1, and a use left today (+0xD9) */
  else if (buf9c12[0] == 'D') {
    if ((chan_a->dk_skill < 1) & (chan_a->skill_class != 1)) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2Only a `0Death Knight`2 can train you to do "
          "that.`2.\n\n"));
      show_own_fight_status();
      return (1);
    }
    if (chan_a->dk_uses < 1) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2You've already used all your `0Death Knight`2 "
          "skills today.\n\n"));
      show_own_fight_status();
      return (1);
    }
    /* the strike: half the strength figure plus a random part of it,
       times 3 */
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    strike = strike * 3L;
    prf(colour_to_ansi_buf1("\n\n  `%**ULTRA POWERFUL MOVE**"));
    chan_a->dk_uses--;
    strcpy(text, colour_to_ansi_buf1(curplr->foe_name));
    pascal_to_c_string(path, chan_a->weapon_len, chan_a->weapon);
    show_gory_finishing_blow(text, path);
    finish_shown = 1;
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
      goto strike_lands;
#endif
    }
    /* in an online duel the opponent is told about the move too */
    flush_output(usrnum);
    sprintf(text, "`0%s `2does a `0Death Knight`2 move!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `2does a `0Death Knight`2 move!", curplr->name);
    prf(colour_to_ansi_buf1(text));
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
    goto strike_lands;
#endif
  }
  /* 3: Heat Wave: a strike of twice the base plus a half of it, costs 8
     points of mind power */
  else if (buf9c12[0] == '3') {
    prf(colour_to_ansi_buf1(
            "\n\n  `0Your face contorts in anger.  How DARE`2 %s "
            "`0presume that IT"),
        colour_to_ansi_buf2(curplr->foe_name));
    prf(colour_to_ansi_buf1(
        "\n  `0can beat YOU?  The air in front of you begins to "
        "shimmer. A few seconds"));
    prf(colour_to_ansi_buf1("\n  `0later, the fiend is engulfed by flames."));
    /* the strike: half the strength figure plus a random part of it */
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    strike = strike * 2L + strike * 2L / 4L;
    chan_a->mystic_uses -= 8;
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
      goto strike_lands;
#endif
    }
    /* in an online duel the opponent sees the spell too */
    flush_output(usrnum);
    sprintf(text, "`0%s `4casts `#H`5eat Wave!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `4casts `#H`5eat Wave!", curplr->name);
    prf(colour_to_ansi_buf1(text));
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
    goto strike_lands;
#endif
  }
  /* 5: Shatter: a strike of four times the base plus a half of twice the
     base, costs 16 points of mind power */
  else if (buf9c12[0] == '5') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0You visualize the bones in your enemy, then "
        "imagine them imploding."));
    prf(colour_to_ansi_buf1(
            "\n  `2%s `0pierces the air with a scream of horror that "
            "makes your"),
        colour_to_ansi_buf2(curplr->foe_name));
    prf(colour_to_ansi_buf1(
        "\n  `0blood run cold.  Even so, you feel no remorse."));
    /* the strike: half the strength figure plus a random part of it */
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    strike = strike * 4L + strike * 2L / 4L;
    chan_a->mystic_uses -= 16;
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
      goto strike_lands;
#endif
    }
    /* in an online duel the opponent sees the spell too */
    flush_output(usrnum);
    sprintf(text, "`0%s `4casts `#S`5hatter!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `4casts `#S`5hatter!", curplr->name);
    prf(colour_to_ansi_buf1(text));
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
    goto strike_lands;
#endif
  }
  /* 4: Light Shield: halves the blows of the opponent, costs 12 points
     of mind power; no strike is made */
  else if (buf9c12[0] == '4') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0You look into the clouds.  A beam of light covers "
        "your face.  You hear"));
    prf(colour_to_ansi_buf1(
            "\n  `2%s `0scream as the light expands to cover your whole "
            "body."),
        colour_to_ansi_buf2(curplr->foe_name));
    prf(colour_to_ansi_buf1(
        "\n  `0The beam disappears, but you are still glowing.\n\n"));
    chan_a->mystic_uses -= 12;
    curplr->half_damage = 1;
    /* in an online duel the turn passes to the opponent */
    if (curplr->state == 0xC4 && curplr->challenger != 0) {
      curplr->challenger = 0;
      othplr->challenger = 1;
    }
    /* against a monster the monster strikes back at once */
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto monsters_turn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (monsters_turn). */
#else
      goto monsters_turn;
#endif
    }
    flush_output(usrnum);
    sprintf(text, "`0%s `4casts `#L`5ight Shield!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `4casts `#L`5ight Shield!\n\n", curplr->name);
    prf(colour_to_ansi_buf1(text));
    show_opponent_fight_status();
    strcpy(othplr->menu_keys, "ARTDKMSYP");
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_done). */
#else
    goto strike_done;
#endif
  }
  /* 6: Mind Heal: restores all hit points, costs 20 points of mind
     power; no strike is made */
  else if (buf9c12[0] == '6') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0You look down at your bloody body.  This will "
        "never do.  With an"));
    prf(colour_to_ansi_buf1(
            "\n  inhuman scream, you will yourself to be healed.  `2%s `0"),
        colour_to_ansi_buf2(curplr->foe_name));
    prf(colour_to_ansi_buf1(
        "\n  gasps as missing pieces of your flesh crawl back into "
        "place.\n\n"));
    chan_a->mystic_uses -= 20;
    chan_a->hit_points = chan_a->max_hit_points;
    /* in an online duel the turn passes to the opponent */
    if (curplr->state == 0xC4 && curplr->challenger != 0) {
      curplr->challenger = 0;
      othplr->challenger = 1;
    }
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto monsters_turn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (monsters_turn). */
#else
      goto monsters_turn;
#endif
    }
    /* the opponent's copy of this fighter's hit points is restored
       too */
    othplr->foe_hp = chan_a->max_hit_points;
    flush_output(usrnum);
    sprintf(text, "`0%s `4casts `#M`5ind Heal!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `4casts `#M`5ind Heal!\n\n", curplr->name);
    prf(colour_to_ansi_buf1(text));
    show_opponent_fight_status();
    strcpy(othplr->menu_keys, "ARTDKMSYP");
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_done). */
#else
    goto strike_done;
#endif
  }
  /* 1: Pinch Real Hard: a strike of twice the base minus a half of it,
     costs 1 point of mind power */
  else if (buf9c12[0] == '1') {
    prf(colour_to_ansi_buf1(
            "\n\n  `0You whisper the word.  You smile as`2 %s `0screams "
            "out in pain."),
        colour_to_ansi_buf2(curplr->foe_name));
    /* the strike: half the strength figure plus a random part of it */
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    strike = strike * 2L - strike * 2L / 4L;
    chan_a->mystic_uses -= 1;
    if (curplr->state != 196) {
#ifdef GCWINNT
      goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
      goto strike_lands;
#endif
    }
    /* in an online duel the opponent sees the spell too */
    flush_output(usrnum);
    sprintf(text, "`0%s `4casts `#P`5inch!", curplr->name);
    send_action_to_others(text);
    clrprf();
    sprintf(text, "\n\n  `0%s `4casts `#P`5inch!", curplr->name);
    prf(colour_to_ansi_buf1(text));
    outprf(curplr->foe_chan);
    clrprf();
#ifdef GCWINNT
    goto strike_lands; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (strike_lands). */
#else
    goto strike_lands;
#endif
  }
  /* 2: Disappear: the fighter slips away, costs 4 points of mind power */
  else if (buf9c12[0] == '2') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0You imagine yourself being in a different part of "
        "the forest, and begin\n"));
    prf(colour_to_ansi_buf1(
        "  `0to concentrate.  The next instant you are standing in "
        "a cool glade,\n"));
    prf(colour_to_ansi_buf1("  `0nowhere near your enemy.  You almost laugh "
                            "remembering`2 %s\n"),
        colour_to_ansi_buf2(curplr->foe_name));
    prf(colour_to_ansi_buf1("  `0befuddled face.\n"));
    chan_a->mystic_uses -= 4;
#ifdef GCWINNT
    goto escape; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (escape). */
#else
    goto escape;
#endif
  }
  /* P: list the people who are online */
  else if (buf9c12[0] == 'P') {
    prf("\n");
    show_online_list();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* S and V show the status screens with the skills */
  if ((buf9c12[0] == 'S') | (buf9c12[0] == 'V')) {
    show_status_with_skills();
    curplr->pause_due = 1;
  }
  /* A: attack (the keys S and V fall through to here and do nothing) */
  if (buf9c12[0] == 'A') {
    half = chan_a->strength / 2;
#ifdef GCWINNT
    strike = random(half);
#else
    strike = (int)((long)rand() * half / 32768L);
#endif
    strike = chan_a->strength / 2 + strike;
    /* a one in ten chance of a power move: the strike is tripled */
#ifdef GCWINNT
    if (buf9c12[0] == 'A' && random(10) == 1) {
#else
    if (buf9c12[0] == 'A' && (int)(rand() * 10L / 0x8000L) == 1) {
#endif
      prf(colour_to_ansi_buf1("\n\n  `%**POWER MOVE**"));
      flush_output(usrnum);
      /* in an online duel the opponent is told about the power
         move */
      if (curplr->state == 196) {
        sprintf(text, "`0%s `2gets a`% ** POWER MOVE **`2", curplr->name);
        send_action_to_others(text);
        clrprf();
        sprintf(text, "\n\n  `0%s `2gets a`% ** POWER MOVE **`2", curplr->name);
        prf(colour_to_ansi_buf1(text));
        outprf(curplr->foe_chan);
        clrprf();
      }
      strike = strike * 3L;
      finish_shown = 1;
    }
    /* the strike lands: every skill that hurts joins here */
  strike_lands:
    /* the blow lands */
    if (curplr->state == 0xC4 && curplr->challenger != 0) {
      curplr->challenger = 0;
      othplr->challenger = 1;
    }
    /* the opponent's defence (+0x4AE) is taken off, halved again when
       the opponent has a Light Shield up; never less than one point */
    strike -= curplr->foe_defense;
    if (othplr->half_damage) {
      strike = strike / 2L;
    }
    if (strike < 0L) {
      strike = 1L;
    }
    /* the fighter is told how hard the blow was */
    damage = strike;
#ifdef GCWINNT
    strcpy(commas, format_with_commas(damage));
#else
    strcpy(commas, format_with_commas(strike));
#endif
    if (strike > 0L) {
      prfmsg(HIT, colour_to_ansi_buf1(curplr->foe_name), commas);
    } else {
      prfmsg(MISS, colour_to_ansi_buf1(curplr->foe_name));
    }
    flush_output(usrnum);
    /* online duel: the opponent loses the hit points and is shown the
       fight */
    if (curplr->state == 196) {
      /* state 0xEE: the opponent's own fight screen */
      othplr->prompt_msg = 238;
      chan_b->hit_points = chan_b->hit_points - damage;
      curplr->foe_hp = curplr->foe_hp - strike;
      /* the attacker's name and attack text, his or her pronoun
         and the blow, as the opponent sees them */
      strcpy(name, colour_to_ansi_buf1(curplr->name));
      strcpy(text, othplr->foe_attack);
      if (lordlist[curplr->acct].sex == 0) {
        strcpy(pron, "his");
      } else {
        strcpy(pron, "her");
      }
      /* the opponent's screen: a hit or a miss */
      prf("\n\n");
      if (strike > 0L) {
        prfmsg(HITBACK, name, pron, text, commas);
      } else {
        prfmsg(MISSED, colour_to_ansi_buf1(curplr->name));
      }
      if (chan_b->hit_points > 0) {
        show_opponent_fight_status();
      }
      /* the opponent gets the fight keys and the screen is sent */
      strcpy(othplr->menu_keys, "ARTDKMSYP");
      outprf(curplr->foe_chan);
      clrprf();
      /* the other players on line hear how the blow went */
      /* the line for the other players: a miss, a hit or the killing
         blow */
      if (strike < 1L) {
        sprintf(text, "`0%s `2missed `0%s`2 completely!", curplr->name,
                curplr->foe_name);
      } else if (curplr->foe_hp > 0L) {
        sprintf(text, "`0%s `2biffs `0%s`2 for `4%s `2damage! (%s left)",
                curplr->name, curplr->foe_name, commas,
                format_with_commas(curplr->foe_hp));
      } else {
        sprintf(text, "`0%s `2sends `0%s's`2 head rolling across the room!",
                curplr->name, curplr->foe_name);
      }
      send_action_to_others(text);
      /* the skills that make no strike (Light Shield, Mind Heal)
         join here; (sic) they have cleared the print buffer once
         already */
    strike_done:
      clrprf();
      /* it is the opponent's turn now (state 0xE6 for this
         fighter) */
      usrptr->substt = 230;
      set_menu_keys_for_state();
      strcpy(othplr->menu_keys, "AMDTMSRYP");
      /* the opponent's screen is redrawn unless the fight is over */
      if (chan_b->hit_points > 0) {
        show_prompt_with_figures(usrnum);
      }
      return (resolve_fight_outcome());
    } else {
      /* no online opponent: take the blow off the monster */
      curplr->foe_hp = curplr->foe_hp - strike;
      /* a rider may be thrown when the horse stumbles (one in 25) */
      /* now and then the player's horse stumbles and dies (one chance
         in 25) */
      if (curplr->foe_hp > 0L && chan_a->horse != 0 &&
#ifdef GCWINNT
          random(25) + 1 == 1) {
#else
          (int)(rand() * 25L / 32768L) + 1 == 1) {
#endif
        prf(
            colour_to_ansi_buf1("  `2Pleased by your attack, you are surprised "
                                "when your horse stumbles...\n\n"));
        prf(
            colour_to_ansi_buf1("`c  Confused, you jump off and examine your "
                                "steed.\n\n"));
        prf(
            colour_to_ansi_buf1("  `bThe animal is bleeding profusely.`2  With "
                                "tears in your\n"));
        prf(colour_to_ansi_buf1("  eyes you watch your friend die.\n\n"));
        prf(colour_to_ansi_buf1("  `0%s `2is giggling at you.  `0\"Now you die "
                                "too!\"\n\n"),
            colour_to_ansi_buf2(curplr->foe_name));
        chan_a->horse = 0;
      }
      /* a child may rush to the rescue (the chance grows with the
         number of children, +0xD2, out of 200) and dies in the
         fight */
      if (curplr->foe_hp > 0L && chan_a->children > 0 &&
#ifdef GCWINNT
          random(200) + 1 <= chan_a->children) {
#else
          (int)(rand() * 200L / 32768L) + 1 <= chan_a->children) {
#endif
        if (chan_a->sex == 0) {
          strcpy(kin, "Father");
        } else {
          strcpy(kin, "Mother");
        }
        prf(colour_to_ansi_buf1("  `2You hear a shout from behind. `0 \"%s! I "
                                "shall save you!\"`2\n\n"),
            kin);
        /* the child is a son or a daughter, picked at random */
#ifdef GCWINNT
        if (random(2) + 1 == 1) {
#else
        if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
          strcpy(kin, "son");
          strcpy(pron, "he");
        } else {
          strcpy(kin, "daughter");
          strcpy(pron, "she");
        }
        prf(colour_to_ansi_buf1("`c  Before you can stop your %s, %s is struck "
                                "down.\n\n"),
            kin, pron);
        prf(colour_to_ansi_buf1(
            "  `2Your child dies in your arms.  Tears of rage "
            "blur your site.\n\n"));
        prf(colour_to_ansi_buf1("  `0%s `2leaps upon you!\n\n"),
            colour_to_ansi_buf2(curplr->foe_name));
        chan_a->children--;
      }
    }
    /* the monster's turn: it strikes back unless it is dead, then the
       status screens and the outcome of the round */
  monsters_turn:
    if (curplr->foe_hp > 0L) {
      monster_hits_back();
    }
    if (curplr->foe_hp > 0L && chan_a->hit_points > 0) {
      show_own_fight_status();
    }
    return (resolve_fight_outcome());
  }
  return (1);
}

#ifdef GCWINNT
/*
Asks for a player name (message 73, "full or partial name"): the prompt
is sent and the player record is set up to wait for the answer (state
word +0x235 = 73, +0x27F = 5, +0x3BC = 2), with the chosen account
(+0x277) and the pending mail number (+0x281) cleared to -1.
*/
#else
/*
Asks for a player name (message 73, "full or partial name"): the prompt
is sent and the player record is set up to wait for the answer (state
word +0x235 = 73, +0x27F = 5, +0x3BC = 2), with the chosen account
(+0x277) and the pending mail number (+0x281) cleared to -1.
*/
#endif
/* Prompt for a full or partial character name. */
void prompt_for_player_name(void) /* ask for a player name                */
{
  prfmsg(GNAME);
  curplr->prompt_msg = 73;
  curplr->name_search = 5;
  curplr->input_mode = 2;
  curplr->acct_b = -1;
  curplr->mail_acct = -1;
}

#ifdef GCWINNT
/*
The one-key command handler of the Town Square, the key being the first
character of the input buffer (buf9c12).  The player's pending flag
(+0x27B) is cleared first.  If the "second screen" flag (+0x3BA) is set
the state goes back to the forest state and the forest or the clear
screen message is shown.  Then the keys: Q or R (open a screen, refused
with a bare line feed while the channel's flag +0xE9 is set), H (state
0x3E), T (the shout; refused while the channel's word +0xB4 is zero), J
(a tip of the day, one of ten, once a day: byte +0xE7), V, S (the level
must be above 11, else the same call as H), _ (the sysop hand-off), B
(throw the gold pouch away: the long at +0x6D is added to the one at
+0x71 and cleared) and L (a one in seven chance of the hand-off, else
the call for the level).  Most arms hand control to the screen routine
that follows and return 1.
*/
#else
/*
The one-key command handler of the Town Square, the key being the first
character of the input buffer (buf9c12).  The player's pending flag
(+0x27B) is cleared first.  If the "second screen" flag (+0x3BA) is set
the state goes back to the forest state and the forest or the clear
screen message is shown.  Then the keys: Q or R (open a screen, refused
with a bare line feed while the channel's flag +0xE9 is set), H (state
0x3E), T (the shout; refused while the channel's word +0xB4 is zero), J
(a tip of the day, one of ten, once a day: byte +0xE7), V, S (the level
must be above 11, else the same call as H), _ (the sysop hand-off), B
(throw the gold pouch away: the long at +0x6D is added to the one at
+0x71 and cleared) and L (a one in seven chance of the hand-off, else
the call for the level).  Most arms hand control to the screen routine
that follows and return 1.
*/
#endif
/* The one-key command handler of the Town Square, the key being the first
 * character of the input buffer (buf9c12). */
STATIC int town_square_extra_commands(void) /* Town Square key commands */
{
  int pick; /* selected menu or table entry */
#ifdef GCWINNT
  char unused[8];
#endif

  /* no pending action */
  curplr->state = 0;
  /* back from a second screen: return to the forest state */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 210;
    if (curplr->skip_forest == 0) {
      prfmsg(FOREST);
    } else {
      prfmsg(CLEAR);
    }
    curplr->skip_forest = 0;
    curplr->draw_screen = 0;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* Q or R: open the screen unless the channel flag forbids it */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    usrptr->substt = 282;
    if (chan_a->expert_mode != 0) {
      prf("\n");
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      return (1);
    }
    curplr->draw_screen = 1;
    return (main_menu_command());
  }
  /* H: state 0x3E and the second screen */
  if (buf9c12[0] == 'H') {
    usrptr->substt = 62;
    curplr->state = 1;
    curplr->draw_screen = 1;
    return (healer_menu());
  }
  /* T: the shout, only when the channel allows it */
  if (buf9c12[0] == 'T') {
    if (chan_a->horse == 0) {
      prf(
          colour_to_ansi_buf1("\n\n  `2T for terrified?  You yell until "
                              "you're quite horse.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    usrptr->substt = 46;
    set_menu_keys_for_state();
    usrptr->substt = 267;
    prfmsg(EVE12);
    prfmsg(PAUSE);
    curplr->state = 0;
    curplr->draw_screen = 1;
    return (1);
  }
  /* J: one tip of the day, while the daily byte is set */
  if (buf9c12[0] == 'J') {
    if (chan_a->tip_due != 0) {
      prf(
          colour_to_ansi_buf1("\n\n  `2Jennie?  What?  Is that some special "
                              "trick or something?\n"));
      prf(colour_to_ansi_buf1("  `0MBBS/WG T-LORD `2is different.\n\n"));
      /* one of ten hints */
#ifdef GCWINNT
      pick = random(10) + 1;
#else
      pick = (int)(rand() * 10L / 32768L) + 1;
#endif
      /* hints 1 to 6: words to type in the jabber room */
      if (pick == 1) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0HORSE`2 in "
                                "the jabber room..."));
      }
      if (pick == 2) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0FAIRY`2 in "
                                "the jabber room..."));
      }
      if (pick == 3) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0GEM`2 in "
                                "the jabber room..."));
      }
      if (pick == 4) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0BLOODYEYE`2 "
                                "in the jabber room..."));
      }
      if (pick == 5) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0BLOODYARM`2 "
                                "in the jabber room..."));
      }
      if (pick == 6) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing `0PARTY`2 in "
                                "the jabber room..."));
      }
      /* hints 7 to 10: keys of the Intro and Town Square screens */
      if (pick == 7) {
        prf(
            colour_to_ansi_buf1("  `2But you might try typing (`0J`2) at "
                                "the Intro screen..."));
      }
      if (pick == 8) {
        prf(
            colour_to_ansi_buf1("  `2But did you know that (`0D`2) works "
                                "from the Intro screen?"));
      }
      if (pick == 9) {
        prf(
            colour_to_ansi_buf1("  `2But did you know that (`0P`2) works "
                                "from the Intro screen?"));
      }
      if (pick == 10) {
        prf(
            colour_to_ansi_buf1("  `2You might try hitting (`01`2) from "
                                "the Town Square menu..."));
      }
      /* end the hint with a line break */
      prf(colour_to_ansi_buf1("\n"));
      /* the tip has been given for today */
      chan_a->tip_due = 0;
      show_prompt_with_figures(usrnum);
      return (1);
    }
    prf(
        colour_to_ansi_buf1("\n\n  `4No more tips will be given out today, "
                            "child!`2\n"));
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* V */
  if (buf9c12[0] == 'V') {
    show_status_with_skills();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* S: above level 11 the other screen, else the H screen */
  if (buf9c12[0] == 'S') {
    if (chan_a->level > 11) {
      curplr->draw_screen = 1;
      return (red_dragon_lair_menu());
    }
    return (healer_menu());
  }
  /* the underscore key: the sysop hand-off */
  if (buf9c12[0] == '_') {
    random_forest_event();
    return (1);
  }
  /* B: throw the gold pouch away, a vulture takes it */
  if (buf9c12[0] == 'B') {
    if (chan_a->gold > 0) {
      prf(
          colour_to_ansi_buf1("\n\n  `%You throw your gold pouch up into the "
                              "air gleefully."));
      prf(
          colour_to_ansi_buf1("\n\n  `0AN UGLY VULTURE `bGRABS`0 IT IN MID "
                              "AIR!"));
      chan_a->bank_gold += chan_a->gold;
      chan_a->gold = 0L;
    }
    prf("\n");
    show_prompt_with_figures(usrnum);
  }
  /* L: a one in seven chance of the hand-off, else a level call */
  if (buf9c12[0] == 'L') {
    if (chan_a->forest_fights > 0) {
#ifdef GCWINNT
      if (random(7) == 1) {
#else
      if ((int)(rand() * 7L / 32768L) == 1) {
#endif
        random_forest_event();
        return (1);
      }
      return (start_forest_fight(chan_a->level));
    }
    prfmsg(FOROUT);
    show_prompt_with_figures(usrnum);
  }
  return (1);
}

#ifdef GCWINNT
/*
The answer to the question whether the player quits for the night to
the fields (message 140).  With N the answer text
"NY" is copied into the player's text field +0x192, the state is set to
0x11A and the message with number 44 is shown with the player's game
name.  With Y the message 140 is shown, two remarks follow when the
player's word +0x26C is set (a fairy sneaks away) and when the channel's
byte +0x9B is set (the innkeeper offers a free night), and 0 is
returned; any other key returns 1.
*/
#else
/*
The answer to the question whether the player quits for the night to
the fields (message 140).  With N the answer text
"NY" is copied into the player's text field +0x192, the state is set to
0x11A and the message with number 44 is shown with the player's game
name.  With Y the message 140 is shown, two remarks follow when the
player's word +0x26C is set (a fairy sneaks away) and when the channel's
byte +0x9B is set (the innkeeper offers a free night), and 0 is
returned; any other key returns 1.
*/
#endif
/* The answer to the question whether the player quits for the night to the
 * fields (message 140). */
STATIC int quit_to_fields_answer(void) /* answer to the quit-to-fields prompt */
{
  /* N */
  if (buf9c12[0] == 'N') {
    strcpy(curplr->menu_keys, "NY");
    usrptr->substt = 282;
    set_menu_keys_for_state();
    prf("\n");
    prfmsg(COMMAND, colour_to_ansi_buf1(curplr->name));
    return (1);
  }
  /* Y */
  if (buf9c12[0] == 'Y') {
    /* Y: the player quits for the night */
    prfmsg(QUITMAN);
    /* a fairy sneaks away */
    if (curplr->fairy != 0) {
      prf(
          colour_to_ansi_buf1("\n\n  `2While you are resting, a fairy crawls "
                              "out of your pocket and\n"));
      prf(colour_to_ansi_buf1("  `2sneaks away through the grass!"));
    }
    /* the innkeeper offers a free night */
    if (chan_a->room_rented != 0) {
      prf(
          colour_to_ansi_buf1("\n\n  `2Aragorn sees you resting, and invites "
                              "you to stay at the Inn\n"));
      prf(colour_to_ansi_buf1("  `2for free!  Yeeeah!"));
    }
    return (0);
  }
  return (1);
}

#ifdef GCWINNT
/*
The sysop player edit screen: the other channel's record (chan_b) and
the player whose account is in the current record (+0x277) are turned
into 28 short texts (figures with thousands separators, the two Pascal
strings, "Nobody", "Male" or "Female", "Yes!" or "No!", "Alive" or
"Dead"), and the screen message (number 259) is shown with all of them
in the order of its fields.
*/
#else
/*
The sysop player edit screen: the other channel's record (chan_b) and
the player whose account is in the current record (+0x277) are turned
into 28 short texts (figures with thousands separators, the two Pascal
strings, "Nobody", "Male" or "Female", "Yes!" or "No!", "Alive" or
"Dead"), and the screen message (number 259) is shown with all of them
in the order of its fields.
*/
#endif
/* Display the operator's editing screen for the selected player. */
void show_sysop_player_edit(void) /* show the sysop player edit screen    */
{
  long val;
  char married[10], fights[10], pfights[10], attack[10], defence[10]; /* whether the character has a spouse */
  char charm[10], gems[10], laid[10], lastday[10], today[10]; /* charm value shown to the operator */
  char heroic[10], horse[10], class[10], children[10]; /* heroic skill shown to the operator */
  char hp[20], hpmax[20], gold[20], bank[20], weapon[20], armour[20]; /* hit points used in the calculation */
  char acct[20], status[20], exper[20]; /* game account number being processed */
  char bbsname[80]; /* BBS login name on the player-edit screen */
  char gender[20]; /* gender text shown to the operator */
  char deathk[12], thief[12], mystic[12]; /* Death Knight skill shown to the operator */

  /* hit points and the figures that follow */
  val = chan_b->hit_points;
  strcpy(hp, format_with_commas(val));
  val = chan_b->max_hit_points;
  strcpy(hpmax, format_with_commas(val));
  val = chan_b->forest_fights;
  strcpy(fights, format_with_commas(val));
  val = chan_b->player_fights;
  strcpy(pfights, format_with_commas(val));
  strcpy(gold, format_with_commas(chan_b->gold));
  strcpy(bank, format_with_commas(chan_b->bank_gold));
  /* the weapon name, a Pascal string */
  pascal_to_c_string(weapon, chan_b->weapon_len, chan_b->weapon);
  val = chan_b->strength;
  strcpy(attack, format_with_commas(val));
  /* the armour name, a Pascal string */
  pascal_to_c_string(armour, chan_b->armour_len, chan_b->armour);
  val = chan_b->defense;
  strcpy(defence, format_with_commas(val));
  val = chan_b->charm;
  strcpy(charm, format_with_commas(val));
  val = chan_b->gems;
  strcpy(gems, format_with_commas(val));
  /* the BBS name and the account number */
  strcpy(bbsname, colour_to_ansi_buf1(lordlist[curplr->acct_b].userid));
  val = curplr->acct_b;
  strcpy(acct, format_with_commas(val));
  /* the day last played, as an unsigned figure */
  val = (unsigned)chan_b->last_day;
  strcpy(lastday, format_with_commas(val));
  val = chan_b->experience;
  strcpy(exper, format_with_commas(val));
  val = chan_b->skill_class;
  strcpy(class, format_with_commas(val));
  /* the three special skill counters */
  val = chan_b->dk_skill;
  strcpy(deathk, format_with_commas(val));
  val = chan_b->mystic_skill;
  strcpy(mystic, format_with_commas(val));
  val = chan_b->thief_skill;
  strcpy(thief, format_with_commas(val));
  val = chan_b->dragon_kills;
  strcpy(heroic, format_with_commas(val));
  val = chan_b->children;
  strcpy(children, format_with_commas(val));
  val = chan_b->romance_count;
  strcpy(laid, format_with_commas(val));
  /* the partner, or "Nobody" */
  if (chan_b->spouse == -1) {
    strcpy(married, "Nobody");
  } else {
    val = chan_b->spouse;
    strcpy(married, format_with_commas(val));
  }
  /* the words that stand for flags */
  if (chan_b->sex == 0) {
    strcpy(gender, colour_to_ansi_buf1("Male"));
  } else {
    strcpy(gender, colour_to_ansi_buf1("Female"));
  }
  if (chan_b->horse == 0) {
    strcpy(horse, colour_to_ansi_buf1("No!"));
  } else {
    strcpy(horse, colour_to_ansi_buf1("Yes!"));
  }
  if (chan_b->last_day == lordcfg.game_days) {
    strcpy(today, "Yes!");
  } else {
    strcpy(today, "No!");
  }
  if (chan_b->dead == 0) {
    strcpy(status, "Alive");
  } else {
    strcpy(status, "Dead");
  }
  /* show the sysop's edit screen with all the figures */
  prfmsg(SYSOPE, acct, colour_to_ansi_buf1(lordlist[curplr->acct_b].name),
         bbsname, exper, l2as(chan_b->level), hp, hpmax, fights, pfights, gold,
         bank, weapon, attack, armour, defence, charm, gems, lastday, status,
         today, class, gender, deathk, mystic, thief, heroic, horse, married,
         children, laid);
}

#ifdef GCWINNT
/*
Sends the prompt of message 50 (the player is asked what to scream to
everybody) and sets the player record to wait for it: +0x3BC = 2 and
+0x241 = 1.
*/
#else
/*
Sends the prompt of message 50 (the player is asked what to scream to
everybody) and sets the player record to wait for it: +0x3BC = 2 and
+0x241 = 1.
*/
#endif
/* Send the prompt of message 50 (the player is asked what to scream to
 * everybody) and sets the player record to wait for it. */
STATIC void prompt_for_scream(void) /* ask what to scream                   */
{
  prfmsg(LORDGLOB);
  curplr->input_mode = 2;
  curplr->bellow_pending = 1;
}

#ifdef GCWINNT
/*
Takes the text the player typed for an announcement, a dirt-file entry
or a mail message (the record's kind word +0x22B is 1, 3 or 2).  When
the kind is confirmed with an empty line the entry is stored: the
announcement goes to the day's log (LOGNOW.TXT) with a separator line,
the dirt entry replaces DIRT.TXT's contents, and mail is sent with a
reply line and the mail file of the addressee (+0x281).  Each case
copies the player's work file (+0x201) with the helper at 2:E101; then
the work file is removed, the state is restored from +0x229 and the
fields are cleared.  A non-empty line is added to the work file with a
colour code in front, `2 for announcements and mail and `% for the
dirt, and the message-writing prompt (113) shown again.  The first call
with the second-screen flag set (+0x3BA) ends the session with the input
mask (btumil) and the header message (116, "Enter message now").
*/
#else
/*
Takes the text the player typed for an announcement, a dirt-file entry
or a mail message (the record's kind word +0x22B is 1, 3 or 2).  When
the kind is confirmed with an empty line the entry is stored: the
announcement goes to the day's log (LOGNOW.TXT) with a separator line,
the dirt entry replaces DIRT.TXT's contents, and mail is sent with a
reply line and the mail file of the addressee (+0x281).  Each case
copies the player's work file (+0x201) with the helper at 2:E101; then
the work file is removed, the state is restored from +0x229 and the
fields are cleared.  A non-empty line is added to the work file with a
colour code in front, `2 for announcements and mail and `% for the
dirt, and the message-writing prompt (113) shown again.  The first call
with the second-screen flag set (+0x3BA) ends the session with the input
mask (btumil) and the header message (116, "Enter message now").
*/
#endif
/* Handle text entry for announcements and mail. */
int message_text_input(void) /* announcement and mail input          */
{
  char line[400]; /* one line of text being read or formatted */
  char path[80]; /* pathname used for the file operation */
  char text[400]; /* message text being assembled for delivery */
#ifdef GCWINNT
  do {
#endif

#ifdef GCWINNT
    usrptr->substt = 113;
    /* second screen: finish the input session */
    if (curplr->draw_screen == 1) {
      if (curplr->message_kind != 3) {
        prfmsg(MESSTART);
      }
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      btumil(usrnum, ROMPMT);
      break;
    }
    /* get the line the player typed */
    rstrin();
    /* an empty line ends the input and stores the entry */
    if (strlen(input) < 1) {
      btumil(usrnum, 0);
      /* announcement: log it */
      if (curplr->message_kind == 1) {
        prf(colour_to_ansi_buf1("\n  `2Announcement made.\n"));
        sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
        append_file(path, curplr->work_file);
        log_separator_line();
      }
      /* dirt: replace the dirt file */
      if (curplr->message_kind == 3) {
        sprintf(path, "RTSLORD%s\\DIRT.TXT", LORD_INSTANCE);
        unlink(path);
        append_file(path, curplr->work_file);
      }
      /* mail */
      if (curplr->message_kind == 2) {
        if (curplr->mail_started == 0) {
          strcpy(text, random_greeting());
          append_text_to_file(text, curplr->work_file);
        }
        prf(colour_to_ansi_buf1("\n  `%Mail sent!\n"));
        sprintf(text, "@REPLY %d\n", curplr->acct);
        append_text_to_file(text, curplr->work_file);
        sprintf(line, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->mail_acct);
        append_file(line, curplr->work_file);
        curplr->mail_acct = -1;
      }
      /* done with the work file: remove it and restore the state */
      unlink(curplr->work_file);
      strcpy(curplr->work_file, "");
      usrptr->substt = curplr->message_substt;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      curplr->message_kind = 0;
      curplr->unused_msg_flag = 0;
      return (1);
    }
    /* a text line: hand it to the editor routine and add it to the file */
    if (curplr->message_kind == 2) {
      if (lordcfg.swear_mail != 0) {
        filter_rude_words(input);
      } else {
        clean_player_text(input);
      }
    } else {
      if (lordcfg.swear_public != 0) {
        filter_rude_words(input);
      } else {
        clean_player_text(input);
      }
    }
    /* put the colour code in front of the line, append it to the file */
#else
  usrptr->substt = 113;
  /* second screen: finish the input session */
  if (curplr->draw_screen == 1) {
#endif
    if (curplr->message_kind != 3) {
#ifdef GCWINNT
      strcpy(line, "`2  ");
    } else {
      strcpy(line, "`%  ");
#else
      prfmsg(MESSTART);
#endif
    }
#ifdef GCWINNT
    strcat(line, input);
    strcat(line, "\n");
    append_text_to_file(line, curplr->work_file);
    curplr->mail_started = 1;
    prfmsg(MESINPUT);

  } while (0);

#else
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    btumil(usrnum, ROMPMT);
    return (1);
  }
  /* get the line the player typed */
  rstrin();
  /* an empty line ends the input and stores the entry */
  if (strlen(input) < 1) {
    btumil(usrnum, 0);
    /* announcement: log it */
    if (curplr->message_kind == 1) {
      prf(colour_to_ansi_buf1("\n  `2Announcement made.\n"));
      sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
      append_file(path, curplr->work_file);
      log_separator_line();
    }
    /* dirt: replace the dirt file */
    if (curplr->message_kind == 3) {
      sprintf(path, "RTSLORD%s\\DIRT.TXT", GAME_NO);
      unlink(path);
      append_file(path, curplr->work_file);
    }
    /* mail */
    if (curplr->message_kind == 2) {
      if (curplr->mail_started == 0) {
        strcpy(text, random_greeting());
        append_text_to_file(text, curplr->work_file);
      }
      prf(colour_to_ansi_buf1("\n  `%Mail sent!\n"));
      sprintf(text, "@REPLY %d\n", curplr->acct);
      append_text_to_file(text, curplr->work_file);
      sprintf(line, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->mail_acct);
      append_file(line, curplr->work_file);
      curplr->mail_acct = -1;
    }
    /* done with the work file: remove it and restore the state */
    unlink(curplr->work_file);
    strcpy(curplr->work_file, "");
    usrptr->substt = curplr->message_substt;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    curplr->message_kind = 0;
    curplr->unused_msg_flag = 0;
    return (1);
  }
  /* a text line: hand it to the editor routine and add it to the file */
  if (curplr->message_kind == 2) {
    if (lordcfg.swear_mail != 0) {
      filter_rude_words(input);
    } else {
      clean_player_text(input);
    }
  } else {
    if (lordcfg.swear_public != 0) {
      filter_rude_words(input);
    } else {
      clean_player_text(input);
    }
  }
  /* put the colour code in front of the line, append it to the file */
  if (curplr->message_kind != 3) {
    strcpy(line, "`2  ");
  } else {
    strcpy(line, "`%  ");
  }
  strcat(line, input);
  strcat(line, "\n");
  append_text_to_file(line, curplr->work_file);
  curplr->mail_started = 1;
  prfmsg(MESINPUT);
#endif
  return (1);
}

#ifdef GCWINNT
/*
IGM manager screen (message substate 0xFC): shows which add-on modules
(IGMs) are activated in this game and which .DLL files are available, and
lets the sysop activate one by typing its name.  The first thing done is
to set the substate and call the hot-key menu reader.  Then:
  * +0x3BA = 1 (or the key '?'): the screen is drawn.  The activated
    IGMs are read from RTSLORD<dir>\IGMLIST.TXT (two lines for each: the
    name of the .DLL and a comment; lines that start with a semicolon
    are skipped) and printed as a comma separated list, "None." if there
    is none.  Then the IGMs that are loaded are listed from IGMLIST.DAT
    (three lines for each: name, module number and one more; the game
    itself, a name starting with RTSLORD, is left out), or a note that no
    IGM is loaded.  The prompt is shown and +0x3BA is cleared.
  * Q or R (or an empty line): back to the main menu (sysop_editor_menu).
  * Anything else is the name of an IGM.  The temporary file TEMP.DAT is
    removed first.  If the name is on the activated list the IGM is
    taken off it: the list is copied without that entry to TEMP.DAT and
    the TEMP.DAT replaces the list (or the list is deleted when nothing
    is left).  Otherwise the name is looked for in IGMLIST.DAT; a loaded
    IGM is added to the activated list and announced with its comment,
    and a name that is not loaded is refused.
Returns 1, or what the main menu returns.
*/
#else
/*
IGM manager screen (message substate 0xFC): shows which add-on modules
(IGMs) are activated in this game and which .DLL files are available, and
lets the sysop activate one by typing its name.  The first thing done is
to set the substate and call the hot-key menu reader.  Then:
  * +0x3BA = 1 (or the key '?'): the screen is drawn.  The activated
    IGMs are read from RTSLORD<dir>\IGMLIST.TXT (two lines for each: the
    name of the .DLL and a comment; lines that start with a semicolon
    are skipped) and printed as a comma separated list, "None." if there
    is none.  Then the IGMs that are loaded are listed from IGMLIST.DAT
    (three lines for each: name, module number and one more; the game
    itself, a name starting with RTSLORD, is left out), or a note that no
    IGM is loaded.  The prompt is shown and +0x3BA is cleared.
  * Q or R (or an empty line): back to the main menu (sysop_editor_menu).
  * Anything else is the name of an IGM.  The temporary file TEMP.DAT is
    removed first.  If the name is on the activated list the IGM is
    taken off it: the list is copied without that entry to TEMP.DAT and
    the TEMP.DAT replaces the list (or the list is deleted when nothing
    is left).  Otherwise the name is looked for in IGMLIST.DAT; a loaded
    IGM is added to the activated list and announced with its comment,
    and a name that is not loaded is refused.
Returns 1, or what the main menu returns.
*/
#endif
/* IGM manager screen (message substate 0xFC). */
int igm_manager_command(void) {
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
  char path[100], line[520], name[20]; /* pathname used for the file operation */
#else
  FILE* fp; /* open stream for this operation */
  char path[100], line[500], name[20]; /* pathname used for the file operation */
#endif

  /* the IGM manager substate, then the hot-key menu reader */
  usrptr->substt = 252;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* the screen: heading, then the activated IGMs */
  screen:
    prf(colour_to_ansi_buf1("`c  `%IGM Manager\n"));
    prf(
        colour_to_ansi_buf1("`0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
                            "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n"));
    prf(colour_to_ansi_buf1("  `2IGM's activated in this game:\n"));
    curplr->igm_count = 0;
    /* the activated list: name line, then comment line */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
#endif
    fp = fopen(path, "r");
    if (fp == NULL) {
    } else {
      while (fgets(line, 500, fp)) {
        if (line[0] != ';') {
          /* keep the name without its line end */
          if (strlen(line) < 20) {
            strcpy(name, line);
            replace_word_in_text("\n", "", name);
          }
          fgets(line, 500, fp);
          if (line[0] != ';') {
            /* count it; commas between the names */
            curplr->igm_count++;
            if (curplr->igm_count < 2) {
              prf(colour_to_ansi_buf1("`%  "));
            }
            if (curplr->igm_count > 1) {
              prf(colour_to_ansi_buf1("`2,`% "));
            }
            prf(colour_to_ansi_buf1(name));
          }
        }
      }
    }
    fclose(fp);
    /* nothing on the list */
    if (curplr->igm_count == 0) {
      prf(colour_to_ansi_buf1("  `%None."));
    }
    prf("\n\n");
    /* the IGMs that are loaded: three lines for each */
    prf(colour_to_ansi_buf1("  `2IGM .DLL's currently available:\n"));
    curplr->igm_count = 0;
    sprintf(path, "IGMLIST.DAT");
    fp = fopen(path, "r");
    if (fp == NULL) {
    } else {
      while (fgets(line, 500, fp)) {
        if (line[0] != ';') {
          if (strlen(line) < 20) {
            strcpy(name, line);
            replace_word_in_text("\n", "", name);
          }
          fgets(line, 500, fp);
          fgets(line, 500, fp);
          /* the game itself is not listed */
          /* skip the game's own entry, list the others
             separated by commas */
          if (!sameto("RTSLORD", name)) {
            curplr->igm_count++;
            if (curplr->igm_count < 2) {
              prf(colour_to_ansi_buf1("`%  "));
            }
            if (curplr->igm_count > 1) {
              prf(colour_to_ansi_buf1("`2,`% "));
            }
            prf(colour_to_ansi_buf1(name));
          }
        }
      }
    }
    /* say so when no add-on game is loaded */
    fclose(fp);
    if (curplr->igm_count == 0) {
      prf(colour_to_ansi_buf1(
          "  There are no IGM .DLL's loaded at this time."));
    }
    prf("\n\n");
    /* the prompt, and the screen is finished */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    /* Q, R or an empty line: back to the main menu */
#ifdef GCWINNT
    if ((strlen(input) < 3) && ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R'))) {
      curplr->draw_screen = 1;
      return (sysop_editor_menu());
    }
    if (buf9c12[0] == 0) {
#else
    if (((strlen(input) < 3) && ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R'))) ||
        (buf9c12[0] == 0)) {
#endif
      curplr->draw_screen = 1;
      return (sysop_editor_menu());
    }
    /* ?: draw the screen again */
    if (buf9c12[0] == '?') {
#ifdef GCWINNT
      goto screen; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (screen). */
#else
      goto screen;
#endif
    }
    /* the name of an IGM: first see if it is on the activated list */
    rstrin();
    curplr->igm_count = 0;
    prf(colour_to_ansi_buf1("\n  `2"));
    /* start without an old work file */
    unlink("TEMP.DAT");
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
#endif
    fp = fopen(path, "r");
    if (fp == NULL) {
    } else {
      while (fgets(line, 500, fp)) {
        if (line[0] != ';') {
          if (strlen(line) < 20) {
            strcpy(name, line);
            replace_word_in_text("\n", "", name);
            if (sameas(name, input)) {
              /* found: copy the list without it */
              fclose(fp);
              prf(
                  colour_to_ansi_buf1("That IGM has been removed from "
                                      "this game!\n"));
#ifdef GCWINNT
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
#else
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
#endif
              fp = fopen(path, "r");
              if (fp == NULL) {
              } else {
                while (fgets(line, 500, fp)) {
                  if (line[0] != ';') {
#ifdef GCWINNT
                    do {
                      if (strlen(line) < 20) {
                        strcpy(name, line);
                        replace_word_in_text("\n", "", name);
                        /* the one to remove: skip it */
                        if (sameas(name, input)) {
                          fgets(line, 500, fp);
                          break;
                        }
#else
                    if (strlen(line) < 20) {
                      strcpy(name, line);
                      replace_word_in_text("\n", "", name);
                      /* the one to remove: skip it */
                      if (sameas(name, input)) {
                        fgets(line, 500, fp);
                        goto kept;
#endif
                      }
#ifdef GCWINNT
                      /* every other entry is copied */
                      append_text_to_file(line, "TEMP.DAT");
                      fgets(line, 500, fp);
                      append_text_to_file(line, "TEMP.DAT");

                    } while (0);

#else
                    }
                    /* every other entry is copied */
                    append_text_to_file(line, "TEMP.DAT");
                    fgets(line, 500, fp);
                    append_text_to_file(line, "TEMP.DAT");
                  kept:
#endif
                    /* (sic) the old listing code is
                       still here and prints only
                       for a comment line */
                    if (line[0] == ';') {
                      curplr->igm_count++;
                      if (curplr->igm_count < 2) {
                        prf(colour_to_ansi_buf1("`%  "));
                      }
                      if (curplr->igm_count > 1) {
                        prf(colour_to_ansi_buf1("`2,`% "));
                      }
                      prf(colour_to_ansi_buf1(name));
                    }
                  }
                }
              }
              /* the copy replaces the list, or the
                 list goes when nothing is left */
              fclose(fp);
#ifdef GCWINNT
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
#else
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
#endif
              if (!file_exists("TEMP.DAT")) {
                unlink(path);
              } else {
                copy_file("TEMP.DAT", path);
              }
#ifdef GCWINNT
              show_prompt_with_figures(usrnum);
              return 1;
#else
              goto prompt;
#endif
            }
          }
          /* (sic) the old listing code, as above */
          fgets(line, 500, fp);
          if (line[0] == ';') {
            curplr->igm_count++;
            if (curplr->igm_count < 2) {
              prf(colour_to_ansi_buf1("`%  "));
            }
            if (curplr->igm_count > 1) {
              prf(colour_to_ansi_buf1("`2,`% "));
            }
            prf(colour_to_ansi_buf1(name));
          }
        }
      }
    }
    fclose(fp);
    /* not on the activated list: is it a loaded IGM? */
    curplr->igm_count = 0;
    sprintf(path, "IGMLIST.DAT");
    fp = fopen(path, "r");
    if (fp == NULL) {
    } else {
      while (fgets(line, 500, fp)) {
        if (line[0] != ';') {
          if (strlen(line) < 20) {
            strcpy(name, line);
            replace_word_in_text("\n", "", name);
          }
          if (!sameto("RTSLORD", name)) {
            if (sameas(input, name)) {
              /* loaded: add its two lines to the
                 activated list and announce it */
#ifdef GCWINNT
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
#else
              sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
#endif
              append_text_to_file(line, path);
              fgets(line, 500, fp);
              fgets(line, 500, fp);
              append_text_to_file(line, path);
              fclose(fp);
              prf(colour_to_ansi_buf1("`2IGM `$\"%s\" `2installed! "
                                      "New Option: `0%s"),
                  name, colour_to_ansi_buf2(line));
#ifdef GCWINNT
              show_prompt_with_figures(usrnum);
              return 1;
#else
              goto prompt;
#endif
            }
          }
          /* not this one: skip its other two lines */
          fgets(line, 500, fp);
          fgets(line, 500, fp);
          if (!sameto("RTSLORD", name)) {
            curplr->igm_count++;
          }
        }
      }
    }
    fclose(fp);
    /* the end of the file and no such IGM */
    prf(colour_to_ansi_buf1(
        "No IGM by that name is currently loaded, install aborted.\n"));
#ifdef GCWINNT

#else
  prompt:
#endif
    /* the prompt for the next key */
    show_prompt_with_figures(usrnum);
  }
  return (1);
}

#ifdef GCWINNT
/*
Main menu of the game and its key commands, the key being the first
character of the input buffer (buf9c12).  The substate is set to the
Town Square message (0x11A).  State +0x27B = 0x65 handles the answer to
a yes/no question; state 0x14 with +0x27F = 5 waits for a message
recipient and moves on to state 0x68, which starts a message to another
player (a new temporary file, then message_text_input).  Otherwise, once
a sub-screen is finished (+0x3BA = 1) the menu message is shown again.
An unregistered game (check_activation_code) may not go past level 6:
the three PROBLEM lines are shown and 0 is returned.  The keys are Q or
X (quit), 1 (game statistics: version, days running, registration
status, players, bank transfers, kid mode, a remark about the player),
U, L, S, O, W, G, E (expert mode), C, M, D, V, A, K, F, H, T, Y, I, P
and the space bar; most keys hand control to the screen routine that
follows and return 1.
*/
#else
/*
Main menu of the game and its key commands, the key being the first
character of the input buffer (buf9c12).  The substate is set to the
Town Square message (0x11A).  State +0x27B = 0x65 handles the answer to
a yes/no question; state 0x14 with +0x27F = 5 waits for a message
recipient and moves on to state 0x68, which starts a message to another
player (a new temporary file, then message_text_input).  Otherwise, once
a sub-screen is finished (+0x3BA = 1) the menu message is shown again.
An unregistered game (check_activation_code) may not go past level 6:
the three PROBLEM lines are shown and 0 is returned.  The keys are Q or
X (quit), 1 (game statistics: version, days running, registration
status, players, bank transfers, kid mode, a remark about the player),
U, L, S, O, W, G, E (expert mode), C, M, D, V, A, K, F, H, T, Y, I, P
and the space bar; most keys hand control to the screen routine that
follows and return 1.
*/
#endif
/* Main menu of the game and its key commands, the key being the first
 * character of the input buffer (buf9c12). */
int main_menu_command(void) {
  char cfg_text[10]; /* configuration field as text */
  char tmp_path[200];
  char line_text[200]; /* assembled line for the main menu */
  char number_text[16]; /* numeric value formatted for display */
  char status_text[300]; /* formatted player status for the menu */
#ifdef GCWINNT

  (void)buf9c12;
#endif

  /* the player is on the main menu (Town Square message) */
  usrptr->substt = 282;
  /* state 0x65: answer to the pending yes/no question */
  if (curplr->state == 101) {
    if (curplr->draw_screen != 0) {
      curplr->prompt_msg = 75;
      strcpy(curplr->menu_keys, "NY");
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    }
    /* Y: hand over to the screen routine that follows (state 0x65) */
    if (buf9c12[0] == 'Y') {
      curplr->draw_screen = 1;
      curplr->state = 0;
      return (romance_action_menu());
    }
    /* any other key: flush the output and go on to the message state */
    flush_output(usrnum);
    curplr->state = 104;
  }
  /* waiting on a message to another player (state 0x14) */
  if ((curplr->name_search == 5) && (curplr->state == 0x14)) {
    if ((lordlist[curplr->acct_b].sex == chan_a->sex) |
        (chan_a->mail_sent == 5)) {
      curplr->state = 104;
      /* the message state follows at once */
#ifdef GCWINNT
      goto start_player_message; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (start_player_message). */
#else
      goto state68;
#endif
    }
    /* refused: back to state 0x65 with the "NY" answer set */
    else {
      curplr->name_search = 0;
      curplr->prompt_msg = 75;
      show_prompt_with_figures(usrnum);
      curplr->state = 101;
      strcpy(curplr->menu_keys, "NY");
      return (1);
    }
  }
  /* state 0x68, also reached from state 0x14: start a message */
  if (curplr->state == 104) {
#ifdef GCWINNT
  start_player_message:
#else
  state68:
#endif
    curplr->state = 0;
    curplr->message_substt = 282;
    curplr->name_search = 0;
    /* start a new temporary message file */
#ifdef GCWINNT
    sprintf(tmp_path, "RTSLORD%s\\TEMP%d.TMP", LORD_INSTANCE, curplr->acct);
#else
    sprintf(tmp_path, "RTSLORD%s\\TEMP%d.TMP", GAME_NO, curplr->acct);
#endif
    unlink(tmp_path);
    sprintf(line_text, "\n  `2Message from `0%s`2...\n", curplr->name);
    append_text_to_file(line_text, tmp_path);
    sprintf(line_text,
            "`0-=-=-=-=-=-=-=-=-=-=-=-=-="
            "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
    append_text_to_file(line_text, tmp_path);
    /* remember the file name */
    strcpy(curplr->work_file, tmp_path);
    curplr->message_kind = 2;
    curplr->draw_screen = 1;
    curplr->mail_started = 0;
    /* collect the message text */
    message_text_input();
    return (1);
  }
  /* returning from a screen: show the menu message again */
  if (curplr->draw_screen == 1) {
    set_menu_keys_for_state();
    prfmsg(TOWNSQ);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* demo limit: an unregistered game stops at level 6 */
  if (chan_a->level > 6) {
    if (check_activation_code(lordcfg.reg_code) == 0) {
      prf(colour_to_ansi_buf1(
          "\n\n  `4PROBLEM.\n\n  `2This is an unregistered game, pe"
          "ople are not allowed to\n"));
      prf(colour_to_ansi_buf1(
          "  advance past level 6.  (So how did you do it!??)  Anyw"
          "ay, this game must be\n"));
      prf(colour_to_ansi_buf1("  `0registered`2 for you to continue.  Sorry!"));
      return (0);
    }
  }
  /* Q or X: ask whether to quit */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    usrptr->substt = 49;
    prfmsg(QUIT);
    curplr->prompt_msg = 49;
    strcpy(curplr->menu_keys, "YN");
    return (1);
  }
  /* 1: game statistics screen (version, days, bank, kid mode) */
  if (buf9c12[0] == '1') {
    strcpy(cfg_text, l2as(lordcfg.inactive_days));
    prf(colour_to_ansi_buf1(
            "`c                `%** `0GAME STATS FOR TOURNAMENT LORD V%d.%"
            "d `%**\n\n"),
        ver_major, ver_minor);
    /* days the game has been running */
#ifdef GCWINNT
    strcpy(number_text, format_with_commas(lordcfg.game_days));
#else
    strcpy(number_text, format_with_commas((unsigned)lordcfg.game_days));
#endif
    prf(colour_to_ansi_buf1(
            "  `2This game has been running for `0%s`2 days.\n\n"),
        number_text);
    /* registration status text */
    if (check_activation_code(lordcfg.reg_code) == 1) {
      strcpy(status_text,
             colour_to_ansi_buf1("`0R`2E`0G`2I`0S`2T`0E`2R`0E`2D"));
    } else {
      strcpy(status_text, colour_to_ansi_buf1("`bUNREGISTERED`2"));
    }
    prf(colour_to_ansi_buf1("  `2You are playing a `0%s `2game.\n\n"),
        status_text);
    prf(colour_to_ansi_buf1(
            "  `2There are currently `0%d `2people playing.\n\n"),
        acct_cnt);
    /* bank transfers per day, if allowed */
    if (lordcfg.transfers_per_day > 0) {
      strcpy(number_text, format_with_commas(lordcfg.transfer_limit));
      prf(colour_to_ansi_buf1(
              "  `2You can transfer up to `0%s `2gold `0%d `2times a da"
              "y.\n\n"),
          number_text, lordcfg.transfers_per_day);
    } else {
      prf(colour_to_ansi_buf1("  `2Bank transfers disabled.\n\n"));
    }
    /* kid mode age limit, if switched on */
    if (lordcfg.kid_age < 1) {
      prf(colour_to_ansi_buf1("  `2Kid mode disabled.\n\n"));
    } else {
      prf(colour_to_ansi_buf1(
              "  `2Kid mode active for ages `0%s`2 and under.\n\n"),
          l2as((long)lordcfg.kid_age));
    }
    prf(colour_to_ansi_buf1(
        "  `2Need an ego boost?  This is what you overhear being said "
        "about yourself:\n"));
    /* a line said about the player; the sex byte picks He or She */
    describe_looks(chan_a->sex, chan_a->charm, line_text);
    if (chan_a->sex == 0) {
      prf(colour_to_ansi_buf1("  `0\"He %s\"\n"), line_text);
    } else {
      prf(colour_to_ansi_buf1("  `0\"She %s\"\n"), line_text);
    }
    prfmsg(COMMAND, colour_to_ansi_buf1(curplr->name));
    return (1);
  }
  /* U: needs the key held in lordcfg+0x22 */
  if (buf9c12[0] == 'U') {
    if (haskey(lordcfg.sysop_key)) {
      curplr->draw_screen = 1;
      return (sysop_editor_menu());
    }
    prf(colour_to_ansi_buf1(
        "\n\n                         `bYou don't have access to this "
        "option.`r0`0\n"));
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* L: copy the text field (+0x192 to +0x1B0) and hand over */
  if (buf9c12[0] == 'L') {
    usrptr->substt = 21;
    curplr->pause_substt = 282;
    strcpy(curplr->saved_keys, curplr->menu_keys);
    show_warrior_list();
    return (1);
  }
  /* S: hand over to the S screen routine */
  if (buf9c12[0] == 'S') {
    curplr->draw_screen = 1;
    return (slaughter_menu_command());
  }
  if (buf9c12[0] == 'O') {
    curplr->draw_screen = 1;
    return (other_places_command());
  }
  /* W: write a message to a player */
  if (buf9c12[0] == 'W') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0Who would you like to send a message to?\n"));
    prompt_for_player_name();
    return (1);
  }
  /* G: scream */
  if (buf9c12[0] == 'G') {
    prompt_for_scream();
    return (1);
  }
  /* E: toggle expert mode */
  if (buf9c12[0] == 'E') {
    if (chan_a->expert_mode != 0) {
      chan_a->expert_mode = 0;
    } else {
      chan_a->expert_mode = 1;
    }
    prf("\n\n");
    if (chan_a->expert_mode != 0) {
      prf(colour_to_ansi_buf1("`%  Expert mode is on.\n"));
    } else {
      prf(colour_to_ansi_buf1("`%  Expert mode is off.\n"));
    }
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* C: call the C screen routine and flush the menu */
  if (buf9c12[0] == 'C') {
    list_marriages();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* M: hand over to the M screen routine */
  if (buf9c12[0] == 'M') {
    curplr->message_substt = 282;
    curplr->draw_screen = 1;
    ask_make_announcement();
    return (1);
  }
  /* D: clear the screen ("`c") and hand over */
  if (buf9c12[0] == 'D') {
    curplr->draw_screen = 1;
    prf(colour_to_ansi_buf1("`c"));
    return (daily_log_screens());
  }
  /* V: call the V screen routine and set the flag at +0x239 */
  if (buf9c12[0] == 'V') {
    show_status_with_skills();
    curplr->pause_due = 1;
    return (1);
  }
  /* A: hand over to the A routine unless the flag at +0xE9 is set */
  if (buf9c12[0] == 'A') {
    curplr->draw_screen = 1;
    curplr->state = 0;
    if (chan_a->expert_mode != 0) {
      usrptr->substt = 98;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    }
    return (armour_shop());
  }
  /* K: weapon shop unless the flag at +0xE9 is set */
  if (buf9c12[0] == 'K') {
    if (chan_a->expert_mode != 0) {
      usrptr->substt = 105;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    }
    curplr->draw_screen = 1;
    curplr->state = 0;
    return (weapon_shop());
  }
  /* F: refused while expert mode is on, else the Town Square keys */
  if (buf9c12[0] == 'F') {
    if (chan_a->expert_mode != 0) {
      usrptr->substt = 210;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    }
    usrptr->substt = 210;
    curplr->draw_screen = 1;
    return (town_square_extra_commands());
  }
  /* H: hand over to the H screen routine (substt 0x3E) */
  if (buf9c12[0] == 'H') {
    usrptr->substt = 62;
    curplr->draw_screen = 1;
    return (healer_menu());
  }
  /* T: hand over to the T screen routine */
  if (buf9c12[0] == 'T') {
    curplr->draw_screen = 1;
    return (training_master_hall());
  }
  if (buf9c12[0] == 'Y') {
    curplr->draw_screen = 1;
    return (bank_menu());
  }
  /* I: hand over to the I routine unless the flag at +0xE9 is set */
  if (buf9c12[0] == 'I') {
    if (chan_a->expert_mode != 0) {
      usrptr->substt = 207;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    }
    curplr->draw_screen = 1;
    return (inn_menu());
  }
  /* P: list of players online */
  if (buf9c12[0] == 'P') {
    prf("\n");
    show_online_list();
    prfmsg(COMMAND, colour_to_ansi_buf1(curplr->name));
    return (1);
  }
  /* space: just show the menu again */
  if (buf9c12[0] == ' ') {
    prf("\n");
    prfmsg(COMMAND, colour_to_ansi_buf1(curplr->name));
#ifndef GCWINNT
    return (1);
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Clears the screen (message 13), calls the routine at 2:B1D6, sets the
flag at +0x239 and puts the player in state 4.
*/
#else
/*
Clears the screen (message 13), calls the routine at 2:B1D6, sets the
flag at +0x239 and puts the player in state 4.
*/
#endif
/* Clear the display and put the player into the main-menu state. */
STATIC int clear_and_show_menu(void) {
  prfmsg(CLEAR);
  show_status_with_skills();
  curplr->pause_due = 1;
  curplr->state = 4;
  return (1);
}

#ifdef GCWINNT
/*
Daily entry into the realm.  The hour of the day is turned into a
12-hour clock text ("H:MM") and stored in the player record (+0x26E),
the screen is cleared (message 13) and the online list is shown.  If
the character's day (+0x81) is not today (cfg word +0): a new day
starts.  The forest fights (+0x69) and the player fights (+0x6B) of the
day are reset to the figures the sysop configured (cfg longs +0x0A and
+0x0E) when the game is registered (check_activation_code on cfg long
+0x1E, called twice), and to fixed lower figures when it is not; the
day counters, the use points (+0xD9, +0xDA, +0xDB)
and the other per-day fields are reset, and the Death Knight, Mystical
Skills and Pilferer classes (+0xB3 = 1, 2, 3) get an extra use point.
Children (+0xD2) inspire extra hit points, a gold balance of more than
10 earns a tenth as interest (unless it would pass 999999999), a horse
(+0xB4) adds a quarter of the hit points, and a spouse who has left
(+0xD0) is reported.  A married woman (+0xA2 = 5) may give birth, which
is announced in the mail file of both partners.  A character who
already entered today (+0x81 equal to the day) is sent on to the next
screen at once.
*/
#else
/*
Daily entry into the realm.  The hour of the day is turned into a
12-hour clock text ("H:MM") and stored in the player record (+0x26E),
the screen is cleared (message 13) and the online list is shown.  If
the character's day (+0x81) is not today (cfg word +0): a new day
starts.  The forest fights (+0x69) and the player fights (+0x6B) of the
day are reset to the figures the sysop configured (cfg longs +0x0A and
+0x0E) when the game is registered (check_activation_code on cfg long
+0x1E, called twice), and to fixed lower figures when it is not; the
day counters, the use points (+0xD9, +0xDA, +0xDB)
and the other per-day fields are reset, and the Death Knight, Mystical
Skills and Pilferer classes (+0xB3 = 1, 2, 3) get an extra use point.
Children (+0xD2) inspire extra hit points, a gold balance of more than
10 earns a tenth as interest (unless it would pass 999999999), a horse
(+0xB4) adds a quarter of the hit points, and a spouse who has left
(+0xD0) is reported.  A married woman (+0xA2 = 5) may give birth, which
is announced in the mail file of both partners.  A character who
already entered today (+0x81 equal to the day) is sent on to the next
screen at once.
*/
#endif
/* Daily entry into the realm. */
STATIC int daily_entry_to_realm(void) {
  int now_t; /* current time for the operation */
#ifdef GCWINNT
  char *tm; /* formatted time of day returned by the host */
#else
  char* tm; /* formatted time of day returned by the host */
#endif
  char hhmm[10]; /* current time formatted for display */
  char baby[8]; /* child description for the birth announcement */
  char clock_text[10]; /* formatted clock value */
  long val;
  char spouse[50]; /* name of the player's spouse */
  char mail_path[70]; /* pathname of the recipient's mail file */
  char news[120]; /* text of the news entry */
  char amount[20]; /* amount entered or applied */

  /* build the clock text "H:MM" from the time of day */
  now_t = now();
  tm = nctime(now_t);
  hhmm[0] = tm[0];
  hhmm[1] = tm[1];
  hhmm[2] = 0;
  val = atol(hhmm);
  if (val > 12L) {
    val = val - 12L;
  }
  hhmm[0] = tm[3];
  hhmm[1] = tm[4];
  hhmm[2] = 0;
  sprintf(clock_text, "%s:%s", l2as(val), hhmm);
  strcpy(curplr->arrived_at, clock_text);
  prfmsg(CLEAR);
  show_online_list();
  /* a new day for this character? */
  if (chan_a->last_day != lordcfg.game_days) {
    /* the spouse's name (a Pascal text in the record) as a C string */
    pascal_to_c_string(spouse, chan_a->weapon_len, chan_a->weapon);
    /* registered games keep the configured starting figures */
    if (check_activation_code(lordcfg.reg_code)) {
      chan_a->forest_fights = (int)lordcfg.forest_per_day;
    } else {
      chan_a->forest_fights = 15;
    }
    if (check_activation_code(lordcfg.reg_code)) {
      chan_a->player_fights = (int)lordcfg.player_per_day;
    } else {
      chan_a->player_fights = 4;
    }
    /* today's date, and the per-day figures start over */
    chan_a->last_day = lordcfg.game_days;
    chan_a->day_stamp = lordcfg.game_days;
    chan_a->hit_points = chan_a->max_hit_points;
    chan_a->dead = 0;
    chan_a->dk_uses = chan_a->dk_skill / 4;
    chan_a->thief_uses = chan_a->thief_skill / 4;
    chan_a->mystic_uses = chan_a->mystic_skill;
    chan_a->master_tired = 0;
    chan_a->flirted = 0;
    chan_a->dragon_fought = 0;
    chan_a->song_asked = 0;
    chan_a->mail_sent = 0;
    chan_a->tip_due = 1;
    chan_a->transfers_today = 0L;
    /* a blank line before the class bonus texts */
    prf("\n");
    /* class bonuses: one extra use point a day */
    /* a new day gives one more use of the class skill (class 1, 2 or
       3) */
    if (chan_a->skill_class == 1) {
      chan_a->dk_uses++;
      prf(
          colour_to_ansi_buf1("`%                 (Remember, 4 Skill Points "
                              "= 1 Use Point)\n\n"));
      prf(
          colour_to_ansi_buf1("  `0For being a `%Death Knight`0, you get "
                              "an extra `%Death Knight`0 use point!\n"));
    }
    if (chan_a->skill_class == 2) {
      prf(
          colour_to_ansi_buf1("  `0For being a `5Mystical Skills`0, you get "
                              "an extra use point for today!\n"));
      chan_a->mystic_uses++;
    }
    /* class 3: one more thieving skill use */
    if (chan_a->skill_class == 3) {
      prf(
          colour_to_ansi_buf1("`%                 (Remember, 4 Skill Points "
                              "= 1 Use Point)\n\n"));
      prf(
          colour_to_ansi_buf1("  `0For being a Pilferer, you get an extra "
                              "`%Thieving Skills`0 use point!\n"));
      chan_a->thief_uses++;
    }
    /* children inspire extra hit points */
    if (chan_a->children > 0) {
      if (chan_a->children == 1) {
        prfmsg(INSPIRE, "child inspires", l2as(chan_a->children));
      } else {
        prfmsg(INSPIRE, "children inspire", l2as(chan_a->children));
      }
      chan_a->forest_fights += chan_a->children;
    }
    /* keep two long figures from going below their minimum */
    if (chan_a->experience < 1L) {
      chan_a->experience = 1L;
    }
    if (chan_a->bank_gold < 0L) {
      chan_a->bank_gold = 0L;
    }
    /* interest on the bank balance */
    if (chan_a->bank_gold > 10L) {
      if (chan_a->bank_gold > 999999999L) {
        prfmsg(BANKFULL);
      } else {
        val = chan_a->bank_gold / 10L;
        strcpy(amount, format_with_commas(val));
        prfmsg(BANKINT, amount);
        chan_a->bank_gold += val;
      }
    }
    /* a user who holds the key but is not an unrestricted user */
    if (!sameas(lordcfg.crippled_key, "NONE") && haskey(lordcfg.crippled_key) &&
        (usaptr->flags & 1) == 0) {
      prfmsg(CRIPPLE);
    }
    /* woke up early, or by the spouse's doing, and the horse */
    if (chan_a->room_rented == 5) {
      if (chan_a->spouse == -1) {
        prf(
            colour_to_ansi_buf1("\n`2  You wake up early, sheathe your "
                                "weapon and head down to the bar.\n"));
      }
      chan_a->room_rented = 0;
      if (chan_a->horse != 0) {
        chan_a->forest_fights += chan_a->forest_fights / 4;
        prf(
            colour_to_ansi_buf1("\n  `b**`% You have a horse in the Inn "
                                "stable `b**`2\n"));
      }
    } else {
      /* no spouse: the plain wake-up message with the name */
      if (chan_a->spouse == -1) {
        prfmsg(WAKEUP, colour_to_ansi_buf1(spouse));
      }
      if (chan_a->horse != 0) {
        chan_a->forest_fights += chan_a->forest_fights / 4;
        prf(colour_to_ansi_buf1("\n  `b**`% You ready your horse `b**`2\n"));
      }
    }
    /* the spouse (a list index) */
    if (chan_a->spouse > -1) {
      if ((strlen(lordlist[chan_a->spouse].name) < 3) |
          (lordlist[chan_a->spouse].spouse != curplr->acct)) {
        if (chan_a->sex == 0) {
          prf(
              colour_to_ansi_buf1("\n`2  `bYou wake up and your wife "
                                  "is gone!`2  The tramp!\n"));
        } else {
          prf(
              colour_to_ansi_buf1("\n`2  `bYou wake up and your husband "
                                  "is gone!`2  What a bum!\n"));
        }
        chan_a->spouse = -1;
      } else {
        /* the spouse is still there: announce the arrival */
        sprintf(mail_path, "`0%s`2 has entered the realm.\n", curplr->name);
        announce_to_other_players(mail_path);
        curplr->draw_screen = 1;
        /* a married woman may give birth */
        if (chan_a->sex == 5) {
#ifdef GCWINNT
          if (random(15) + 1 == 1 &&
#else
          if ((int)(rand() * 15L / 0x8000L) + 1 == 1 &&
#endif
              chan_a->children * 5 < chan_a->romance_count) {
            /* a boy or a girl, evens */
#ifdef GCWINNT
            if (random(2) + 1 == 1) {
#else
            if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
              strcpy(baby, "boy");
            } else {
              strcpy(baby, "girl");
            }
            prf(colour_to_ansi_buf1("\n`2  `2You give birth to a "
                                    "baby %s today! `0%s `2is very "
                                    "pleased!\n"),
                baby, colour_to_ansi_buf2(lordlist[chan_a->spouse].name));
            /* one more child, and the mail to the husband */
            chan_a->children++;
            curplr->acct_b = chan_a->spouse;
            read_player_record();
#ifdef GCWINNT
            sprintf(mail_path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, chan_a->spouse);
#else
            sprintf(mail_path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, chan_a->spouse);
#endif
            sprintf(news,
                    "  `r1  `r0  `#%s`2 and `0%s`2 "
                    "welcome a baby %s to their family! "
                    " `r1  `r0\n",
                    curplr->name, lordlist[chan_a->spouse].name, baby);
            /* news to the log and the mail file */
            append_to_lognow_file(news);
            log_separator_line();
            append_text_to_file(
                "\n  `0Latest news about your "
                "wife.\n",
                mail_path);
            /* the heading and the news go to the mail file
               as well */
            append_text_to_file(
                "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
                "=-=-=-=-=-=-=-=-=-=-=-\n",
                mail_path);
            sprintf(news,
                    "  `0%s`2 gives birth to a baby "
                    "%s!  You breath a sigh of relief,\n",
                    curplr->name, baby);
            append_text_to_file(news, mail_path);
            append_text_to_file(
                "  `2this explains that extra "
                "weight!\n",
                mail_path);
            /* the spouse's record has the child too */
            chan_b->children++;
            save_player_from_chan_b();
            curplr->acct_b = -1;
          }
        }
        return (marriage_bedroom_scene());
      }
    }
  } else {
    /* already in today: wake the character, or just report it */
    if (chan_a->dead == 5) {
      prfmsg(GETOUT);
      usrptr->substt = 5000;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* same restricted-user notice as on a new day */
    if (!sameas(lordcfg.crippled_key, "NONE") && haskey(lordcfg.crippled_key) &&
        (usaptr->flags & 1) == 0) {
      prfmsg(CRIPPLE);
    }
    if (chan_a->room_rented == 5) {
      prf(
          colour_to_ansi_buf1("\n`2  Unable to sleep, you grab your weapon "
                              "and head down to the bar.\n"));
    } else {
      prfmsg(BEENON);
    }
  }
  /* hand the player on to the next screen */
#ifdef GCWINNT
  sprintf(news, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct);
#else
  sprintf(news, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct);
#endif
  usrptr->substt = 5000;
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  sprintf(mail_path, "`0%s`2 has entered the realm.\n", curplr->name);
  announce_to_other_players(mail_path);
  return (1);
}

#ifdef GCWINNT
/*
Asks for the name of a new player, or checks the name that was typed.
The first call (flag +0x3BA = 1) shows the welcome and name prompt
messages, sets up the answer state and sends the "no lord" mask to the
terminal.  The answer is cleaned of colour codes and blanks; an empty
name is refused with a taunt (returns 0).  Names that are rejected by
the check at 2:23A0, longer than 19 characters, shorter than 3 or equal
to a name already in the list (after the colour codes are removed) get
the matching message and the question again.  A good name is copied to
the channel record (name, user-id) and the next screen is started.
*/
#else
/*
Asks for the name of a new player, or checks the name that was typed.
The first call (flag +0x3BA = 1) shows the welcome and name prompt
messages, sets up the answer state and sends the "no lord" mask to the
terminal.  The answer is cleaned of colour codes and blanks; an empty
name is refused with a taunt (returns 0).  Names that are rejected by
the check at 2:23A0, longer than 19 characters, shorter than 3 or equal
to a name already in the list (after the colour codes are removed) get
the matching message and the question again.  A good name is copied to
the channel record (name, user-id) and the next screen is started.
*/
#endif
/* Ask for the name of a new player, or checks the name that was typed. */
STATIC int new_player_name_entry(void) {
  int i;
  char clean_in[100]; /* copy of the input prepared for matching */
  char clean_old[100]; /* search text after applying the filter */
  char clean_new[100]; /* replacement text after applying the filter */

  /* first call: show the prompt and wait for the name */
  if (curplr->draw_screen == 1) {
    prfmsg(WELCOME);
    prfmsg(GETNAM);
    curplr->draw_screen = 0;
    echon();
    curplr->input_mode = 2;
    curplr->typed_text[0] = 0;
    curplr->menu_keys[0] = 0;
    curplr->prompt_msg = GETNAM;
    btumil(usrnum, NOLORD);
    return (1);
  } else {
    /* the name was typed: restore the input line and clean it */
    rstrin();
    if (lordcfg.swear_public != 0) {
      filter_rude_words(input);
    } else {
      clean_player_text(input);
    }
    depad(input);
    strcpy(clean_in, strip_color_codes(input));
    depad(clean_in);
    if (strlen(clean_in) < 1) {
      prf(
          colour_to_ansi_buf1("\n\n  `bYou're nothing but a "
                              "weenie!"));
      btumil(usrnum, EVE7A);
      return (0);
    }
    /* a name the check at 2:23A0 refuses */
    if (is_forbidden_game_name()) {
      prfmsg(GETNAM);
      return (1);
    }
    /* at most 19 characters, at least 3 without colour codes */
    if (strlen(input) > 19) {
      prfmsg(TOOLONG, input);
      prfmsg(GETNAM);
      return (1);
    }
    if (strlen(clean_in) < 3) {
      prfmsg(TOSHORT);
      prfmsg(GETNAM);
      return (1);
    }
    /* is the name taken? */
    for (i = 0; i <= last_acct; i++) {
      strcpy(clean_old, strip_color_codes(lordlist[i].name));
      strcpy(clean_new, strip_color_codes(input));
      if (sameas(clean_old, clean_new)) {
        prfmsg(ALREADY, colour_to_ansi_buf1(input));
        prfmsg(GETNAM);
        return (1);
      }
    }
    /* a good name: copy it to the player and channel records */
    strcpy(curplr->name, margv[0]);
    chan_a->name_len = copy_text_return_len(chan_a->name, curplr->name);
    pascal_to_c_string(clean_in, chan_a->name_len, chan_a->name);
    chan_a->userid_len = copy_text_return_len(chan_a->userid, usaptr->userid);
    /* go on to the next screen (state 0x27) */
    curplr->draw_screen = 1;
    usrptr->substt = 39;
    return (confirm_new_character());
  }
}

#ifdef GCWINNT
/*
Asks a new player whether to join the game.  The first call (flag
+0x3BA = 1) shows the "join the game" message and the Y/N/Q question
(message 31, the answer mask "YNQ" and state 0x1F).  Y: if the number
of players the configuration allows (cfg word +0xA6) has been reached
the "game full" message is sent with the pause message and the player
goes back to state 0x11B; otherwise the name prompt follows (state 0x24
and the routine at 2:90D5).  N or Q: the mask is cleared and the loser
message is shown (returns 0).
*/
#else
/*
Asks a new player whether to join the game.  The first call (flag
+0x3BA = 1) shows the "join the game" message and the Y/N/Q question
(message 31, the answer mask "YNQ" and state 0x1F).  Y: if the number
of players the configuration allows (cfg word +0xA6) has been reached
the "game full" message is sent with the pause message and the player
goes back to state 0x11B; otherwise the name prompt follows (state 0x24
and the routine at 2:90D5).  N or Q: the mask is cleared and the loser
message is shown (returns 0).
*/
#endif
/* Ask a new player whether to join the game. */
STATIC int join_game_question(void) {
  /* first call: ask the new player whether to join */
  if (curplr->draw_screen == 1) {
    prfmsg(JOINGAM);
    prfmsg(YNJOIN);
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "YNQ");
    curplr->prompt_msg = YNJOIN;
#ifdef GCWINNT
    return 1;
#endif
  }
  /* Y: join, if the game is not full */
  else if (buf9c12[0] == 'Y') {
    /* the configured number of players is reached */
#ifdef GCWINNT
    if (lordcfg.max_players <= acct_cnt) {
#else
    if (lordcfg.max_players <= last_acct) {
#endif
      btumil(usrnum, EVE7A);
      prfmsg(GAMEFULL);
      usrptr->substt = 283;
      prfmsg(PAUSE);
      curplr->draw_screen = 1;
#ifdef GCWINNT
      return 1;
#endif
    } else {
      /* room left: go on to the name prompt */
      buf9c12[0] = 0;
      curplr->draw_screen = 1;
      usrptr->substt = 36;
      return (new_player_name_entry());
    }
  }
  /* N or Q: the player declines and leaves */
  else if ((buf9c12[0] == 'N') | (buf9c12[0] == 'Q')) {
    buf9c12[0] = 0;
    btumil(usrnum, EVE7A);
    prfmsg(LOSER);
    return (0);
  }
  return (1);
}

#ifdef GCWINNT
/*
Returns to the state saved in the player record after a sub-screen:
the pending answer text (+0x1B0) is copied back to +0x192, the
backspaces that erase the prompt are sent, and the flag in +0x27B
(41 to 49 for a wife or a husband, 4, 1 on state 0xD2, 0xC8) chooses
the routine to continue with: 2:355F or 2:3E9D (by sex, +0xA2 = 0 or
5), 2:117D after the "second screen" message, the status screens (state
0xEE), the forest menu at 2:B2B0 (state 0x11B) or 2:ED58.
*/
#else
/*
Returns to the state saved in the player record after a sub-screen:
the pending answer text (+0x1B0) is copied back to +0x192, the
backspaces that erase the prompt are sent, and the flag in +0x27B
(41 to 49 for a wife or a husband, 4, 1 on state 0xD2, 0xC8) chooses
the routine to continue with: 2:355F or 2:3E9D (by sex, +0xA2 = 0 or
5), 2:117D after the "second screen" message, the status screens (state
0xEE), the forest menu at 2:B2B0 (state 0x11B) or 2:ED58.
*/
#endif
/* Return to the state saved in the player record after a sub-screen. */
STATIC int resume_saved_state(void) {
  /* back to the saved state, with the saved answer text */
  curplr->at_pause = 0;
  usrptr->substt = curplr->pause_substt;
  strcpy(curplr->menu_keys, curplr->saved_keys);
  prf("\b\b\b\b\b\b\b\b\b");
  /* flags 41 to 49: the wife's or the husband's screen */
  if ((curplr->state > 0x28) && (curplr->state < 0x32)) {
    if (chan_a->sex == 0) {
      return (violet_flirt_menu());
    }
    if (chan_a->sex == 5) {
      return (bard_flirt_menu());
    }
  }
  /* flag 4: the second screen message, then the screen at 2:117D */
  if (curplr->state == 4) {
    prf("\023");
    curplr->draw_screen = 1;
    curplr->state = 0;
    return (daily_log_screens());
  }
  /* state 0xD2 with flag 1: clear the screen, go on in state 0xD5 */
  if ((usrptr->substt == 0xD2) && (curplr->state == 1)) {
    set_menu_keys_for_state();
    prfmsg(CLEAR);
    curplr->prompt_msg = 213;
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    if (usrptr->substt == 210) {
      prfmsg(CLEAR);
    }
    /* state 0xEE shows the status screens */
    if (usrptr->substt == 238) {
      show_own_fight_status();
#ifdef GCWINNT
      return 1;
#endif
    } else if (curplr->state != 200) {
      show_prompt_with_figures(usrnum);
    }
    /* flag 0xC8: back to the menu (state 0x11B) or to 2:ED58 */
    else {
      curplr->state = 0;
      if (usrptr->substt == 283) {
        return (intro_menu_command());
      }
      return (dispatch_screen_by_state());
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
Looks for the player of the current BBS user-id in PLAYER.DAT.  The
file is read one sizeof(struct chan)-byte channel record at a time into chan_a; when
the user-id of a record equals the user's, the account number is set
(+0x22D = the record number), the game name is copied from the record
and the list entry is refreshed (returns 1).  Returns 0 when the file
is missing or the user has no record.
*/
#else
/*
Looks for the player of the current BBS user-id in PLAYER.DAT.  The
file is read one 0xEC-byte channel record at a time into chan_a; when
the user-id of a record equals the user's, the account number is set
(+0x22D = the record number), the game name is copied from the record
and the list entry is refreshed (returns 1).  Returns 0 when the file
is missing or the user has no record.
*/
#endif
/* Looks for the player of the current BBS user-id in PLAYER.DAT. */
STATIC char find_player_by_userid(void) {
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  int i;
#ifdef GCWINNT
  long size; /* byte length of the player data file */
#else
  int size; /* byte length of the player data file */
#endif
  char path[100]; /* pathname used for the file operation */
  char user_text[30]; /* text entered by the player */

  /* the player file of the game */
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
  fp = fopen(path, "rb");
#ifdef GCWINNT
  if (fp == NULL) {
    fclose(fp);
    return 0;
  } else {
#else
  if (fp != NULL) {
#endif
    /* read the records one by one, up to the last account */
#ifdef GCWINNT
    size = sizeof(struct chan);
#else
    size = 236;
#endif
    for (i = 0; i <= last_acct; i++) {
      fread(chan_a, size, 1, fp);
      pascal_to_c_string(path, chan_a->userid_len, chan_a->userid);
      /* this record belongs to the user on line */
      if (sameas(path, usaptr->userid) == 1) {
        fclose(fp);
        curplr->acct = i;
        pascal_to_c_string(user_text, chan_a->name_len, chan_a->name);
        strcpy(curplr->name, user_text);
        /* fill in the list entry of the player */
        refresh_list_from_chan_a();
        return (1);
      }
    }
  }
  /* no record found (or no file): the user is new */
  fclose(fp);
  return (0);
}

#ifdef GCWINNT
/*
Jabber room: one line of chat.  The speaker's game name (from the
current player record) and the text given as the first argument are
put into a message for every player whose name has more than two
letters and whose state (+0x27B) is 0xC3, the state of a player who
is listening in the jabber room.  The second argument is the list
index of the person spoken to: -1 means nobody in particular,
otherwise a note "to <name>" is added, or "to you" for the person
addressed.  Which of the three formats is used (JABDEAD, JABMES for a
male speaker, JABMESF for a female one) depends on two figures of the
speaker's channel record (+0x9A: dead, +0xA2: sex).  Each message is
sent at once with outprf, the current-player pointer is left on the
last listener while the loop runs, and select_current_user puts it
back at the end.
*/
/* Jabber room: one line of chat. */
void send_jabber_message(              /* one chat line to all listeners       */
                         char *text,   /*   the words spoken                   */
#else
/*
Jabber room: one line of chat.  The speaker's game name (from the
current player record) and the text given as the first argument are
put into a message for every player whose name has more than two
letters and whose state (+0x27B) is 0xC3, the state of a player who
is listening in the jabber room.  The second argument is the list
index of the person spoken to: -1 means nobody in particular,
otherwise a note "to <name>" is added, or "to you" for the person
addressed.  Which of the three formats is used (JABDEAD, JABMES for a
male speaker, JABMESF for a female one) depends on two figures of the
speaker's channel record (+0x9A: dead, +0xA2: sex).  Each message is
sent at once with outprf, the current-player pointer is left on the
last listener while the loop runs, and select_current_user puts it
back at the end.
*/
/* Jabber room: one line of chat. */
void send_jabber_message(            /* one chat line to all listeners       */
                         char* text, /*   the words spoken                   */
#endif
                         int to_index) /*   list index of who is spoken to, -1
                                        */
{
  char name_text[150]; /* character name for the current display */
  char to_text[100]; /* formatted chat line sent to the room */

  /* the speaker's name in ANSI colours */
  strcpy(name_text, colour_to_ansi_buf1(curplr->name));
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    /* a listener has a real name and is in the listening state */
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      if (othplr->state == 195) {
        /* who was spoken to */
        if (to_index == -1) {
          strcpy(to_text, "");
        } else {
          sprintf(to_text, colour_to_ansi_buf2(" `2(`0to %s`2)"),
                  colour_to_ansi_buf1(lordlist[to_index].name));
          /* the person addressed reads "to you" */
          if (othplr->acct == to_index) {
            strcpy(to_text, colour_to_ansi_buf1(" `2(`0to you`2)"));
          }
        }
        /* pick the message format of the speaker */
        if (chan_a->dead == 0) {
          if (chan_a->sex == 0) {
            prfmsg(JABMES, name_text, to_text, colour_to_ansi_buf1(text));
          } else {
            prfmsg(JABMESF, name_text, to_text, colour_to_ansi_buf1(text));
          }
        } else {
          prfmsg(JABDEAD, name_text, to_text, colour_to_ansi_buf1(text));
        }
        /* send it to the listener and clear the buffer */
        outprf(othusn);
        clrprf();
        curplr = ptrblok(plrblock, othusn);
      }
    }
  }
  select_current_user();
}

#ifdef GCWINNT
/*
Jabber room: an action line ("battle" message BATMES) for the other
players.  The text is translated in place first.  The kernel's
"other user" variables (othuap, othexp, othusp) are set for each
active user, and every player with a real name (more than two
letters) in state 0xC3 who is not the current player (compared by
account number, +0x22D) gets message BATMES with the text, sent at
once.  The current-player pointer is restored at the end.
*/
/* Jabber room: an action line ("battle" message BATMES) for the other
 * players. */
void send_action_to_others(            /* action line to the other listeners   */
                           char *text) /*   the words (translated in place) */
#else
/*
Jabber room: an action line ("battle" message BATMES) for the other
players.  The text is translated in place first.  The kernel's
"other user" variables (othuap, othexp, othusp) are set for each
active user, and every player with a real name (more than two
letters) in state 0xC3 who is not the current player (compared by
account number, +0x22D) gets message BATMES with the text, sent at
once.  The current-player pointer is restored at the end.
*/
/* Jabber room: an action line ("battle" message BATMES) for the other
 * players. */
void send_action_to_others(/* action line to the other listeners   */
                           char* text) /*   the words (translated in place) */
#endif
{
#ifdef GCWINNT
  struct plyr *p; /* live player record for a channel receiving the action */
#else
  struct plyr* p; /* live player record for a channel receiving the action */
  int i;
#endif

  /* translate the colour codes of the text in place */
  sprintf(text, colour_to_ansi_buf1(text));
#ifdef GCWINNT
  for (othusn = 0; othusn < nterms; othusn++) {
    if (usroff(othusn)->usrcls == ACTUSR) {
#else
  for (othusn = 0; (i = othusn) < nterms; othusn++) {
    if (user[i].class == ACTUSR) {
#endif
      /* point the kernel's "other user" variables at this user */
      othuap = uacoff(othusn);
#ifdef GCWINNT

      othusp = usroff(othusn);
#else
      othexp = extoff(othusn);
      othusp = user + othusn;
#endif
      /* the player record of that user */
      p = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(p->name)) > 2) {
        if (p->state == 195) {
          if (p->acct != curplr->acct) {
            prfmsg(BATMES, text);
            outprf(othusn);
            clrprf();
          }
        }
      }
    }
  }
  select_current_user();
}

#ifdef GCWINNT
/*
Jabber room: an action line for everybody, the speaker included.  The
text is translated in place, then for each active user (the kernel's
"other user" variables are set) a player with a real name in state
0xC3 gets message BATMES and a player in state 0xC4, a fighter, gets
BATMESF followed by a call to the kernel's injoth routine.  The
current-player pointer is restored at the end.
*/
/* Jabber room: an action line for everybody, the speaker included. */
void send_action_to_everyone(            /* action line to all in the room      */
                             char *text) /*   the words (translated in place) */
#else
/*
Jabber room: an action line for everybody, the speaker included.  The
text is translated in place, then for each active user (the kernel's
"other user" variables are set) a player with a real name in state
0xC3 gets message BATMES and a player in state 0xC4, a fighter, gets
BATMESF followed by a call to the kernel's injoth routine.  The
current-player pointer is restored at the end.
*/
/* Jabber room: an action line for everybody, the speaker included. */
void send_action_to_everyone(/* action line to all in the room      */
                             char* text) /*   the words (translated in place) */
#endif
{
#ifdef GCWINNT
  struct plyr *p; /* live player record for a channel receiving the action */
#else
  struct plyr* p; /* live player record for a channel receiving the action */
  int i;
#endif

  /* translate the colour codes of the text in place */
  sprintf(text, colour_to_ansi_buf1(text));
#ifdef GCWINNT
  for (othusn = 0; othusn < nterms; othusn++) {
    if (usroff(othusn)->usrcls == ACTUSR) {
#else
  for (othusn = 0; (i = othusn) < nterms; othusn++) {
    if (user[i].class == ACTUSR) {
#endif
      /* point the kernel's "other user" variables at this user */
      othuap = uacoff(othusn);
#ifdef GCWINNT

      othusp = usroff(othusn);
#else
      othexp = extoff(othusn);
      othusp = user + othusn;
#endif
      /* the player record of that user */
      p = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(p->name)) > 2) {
        if (p->state == 195) {
          prfmsg(BATMES, text);
          outprf(othusn);
          clrprf();
        }
      }
      /* a fighter gets the fighting format */
      if (p->state == 196) {
        prfmsg(BATMESF, text);
        outprf(othusn);
        injoth();
        clrprf();
      }
    }
  }
  select_current_user();
}

#ifdef GCWINNT
/*
Jabber room: show who else is here, as one running sentence.  First
the output of the current user is flushed.  A first pass over all
channels counts the other players who have a real name (more than two
letters), are in state 0xC3 or 0xC4 and are not the current player
(account number, +0x22D).  A second pass writes each of them: the game
name, with a note when the player is in a battle (state 0xC4) and with
a note when the player's list entry shows a non-zero flag (+0x40, the
"dead" note).  The first name stands alone, the last one is joined by
a closing phrase and the ones between are separated by commas.
Nobody else here, or just one, gets a sentence of its own, and the
jabber prompt (JABPRMT) follows.
*/
#else
/*
Jabber room: show who else is here, as one running sentence.  First
the output of the current user is flushed.  A first pass over all
channels counts the other players who have a real name (more than two
letters), are in state 0xC3 or 0xC4 and are not the current player
(account number, +0x22D).  A second pass writes each of them: the game
name, with a note when the player is in a battle (state 0xC4) and with
a note when the player's list entry shows a non-zero flag (+0x40, the
"dead" note).  The first name stands alone, the last one is joined by
a closing phrase and the ones between are separated by commas.
Nobody else here, or just one, gets a sentence of its own, and the
jabber prompt (JABPRMT) follows.
*/
#endif
/* Jabber room: show who else is here, as one running sentence. */
void show_jabber_room_members(void) {
  int total; /* number of other people counted in the room */
  int shown; /* number of names appended to the sentence */
  char names[150]; /* assembled list of other people in the room */

  total = 0;
  shown = 0;
  flush_output(usrnum);
  /* count the other players who are here */
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2 &&
        ((othplr->state == 0xC3) | (othplr->state == 0xC4)) &&
        othplr->acct != curplr->acct) {
      total++;
      curplr = ptrblok(plrblock, usrnum);
    }
  }
  /* write the names, one pass again over the same test */
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2 &&
        ((othplr->state == 0xC3) | (othplr->state == 0xC4)) &&
        othplr->acct != curplr->acct) {
      strcpy(names, colour_to_ansi_buf1(othplr->name));
      /* notes for a fighter and for a dead player */
      if (othplr->state == 196) {
        strcat(names, colour_to_ansi_buf1("`2 (`bin battle`2)"));
      }
      if ((unsigned char)lordlist[othplr->acct].dead > 0) {
        strcat(names, colour_to_ansi_buf1("`2 `8(`7dead`8)`2"));
      }
      /* first name alone, the last one with a closing phrase */
      shown++;
      if (shown == 1) {
        prf(colour_to_ansi_buf1("`0%s"), names);
      } else {
        if (shown == total) {
          prf(colour_to_ansi_buf1("`2 and `0%s `2are here."), names);
        } else {
          prf(colour_to_ansi_buf1("`2, `0%s`2"), names);
        }
        curplr = ptrblok(plrblock, usrnum);
      }
    }
  }
  /* a sentence of its own for one or for nobody */
  if (shown == 1) {
    prf(colour_to_ansi_buf1("`2 is here."));
  }
  if (shown == 0) {
    prf(colour_to_ansi_buf1(
        "`2(you are the only one here `8- `2hit `%?`2 for help)"));
  }
  prf("\n\n");
  prfmsg(JABPRMT);
  select_current_user();
}

#ifdef GCWINNT
/*
Jabber room: start a fight with another player.  The current player
(curplr) challenges the one whose channel number is in +0x279 (the
record othplr).  Both player records are filled with the figures of
the two channel records (names +0x3BE and +0x404 from the Pascal
texts, and the longs and ints at +0x3FB, +0x3FF, +0x441, +0x445 and
+0x4AE) and flagged as in a fight (+0x262 = 1).  The fight screen
(FIGHT) is shown to both, the challenger's substate is set to 0xEE
and the opponent's list level is compared with the challenger's level
(+0x7F): a higher level, or the same level and a random choice of 1 in
2, lets the opponent surprise the challenger and strike first (the
opponent's key reply is AMDTRYSP, and the function returns 1).
Otherwise the challenger strikes first, both players are told the hit
points (message NOTYET with the two figures and the name text) and the
fight loop 4B58 is entered; its result is returned.
*/
#else
/*
Jabber room: start a fight with another player.  The current player
(curplr) challenges the one whose channel number is in +0x279 (the
record othplr).  Both player records are filled with the figures of
the two channel records (names +0x3BE and +0x404 from the Pascal
texts, and the longs and ints at +0x3FB, +0x3FF, +0x441, +0x445 and
+0x4AE) and flagged as in a fight (+0x262 = 1).  The fight screen
(FIGHT) is shown to both, the challenger's substate is set to 0xEE
and the opponent's list level is compared with the challenger's level
(+0x7F): a higher level, or the same level and a random choice of 1 in
2, lets the opponent surprise the challenger and strike first (the
opponent's key reply is AMDTRYSP, and the function returns 1).
Otherwise the challenger strikes first, both players are told the hit
points (message NOTYET with the two figures and the name text) and the
fight loop 4B58 is entered; its result is returned.
*/
#endif
/* Jabber room: start a fight with another player. */
int start_jabber_challenge(void) {
  long val;
  char hp_a[20]; /* hit points of the current fighter */
  char hp_b[20]; /* hit points of the other fighter */
  char name_text[200]; /* character name for the current display */

  /* the opponent's record, and the challenger's record again */
  othplr = ptrblok(plrblock, curplr->foe_chan);
  read_player_record();
  curplr = ptrblok(plrblock, usrnum);
  chan_b = chan_base_a + curplr->foe_chan;
  /* copy the opponent's figures into the challenger's record */
  curplr->in_fight = 1;
  pascal_to_c_string(curplr->foe_name, chan_b->name_len, chan_b->name);
  pascal_to_c_string(curplr->foe_attack, chan_b->weapon_len, chan_b->weapon);
  curplr->foe_strength = chan_b->strength;
  curplr->foe_gold = chan_b->gold;
  curplr->foe_exp = chan_b->experience;
  curplr->foe_hp = chan_b->hit_points;
  curplr->foe_defense = chan_b->defense;
  /* and the challenger's figures into the opponent's record */
  othplr->in_fight = 1;
  pascal_to_c_string(othplr->foe_name, chan_a->name_len, chan_a->name);
  pascal_to_c_string(othplr->foe_attack, chan_a->weapon_len, chan_a->weapon);
  othplr->foe_strength = chan_a->strength;
  othplr->foe_gold = chan_a->gold;
  othplr->foe_exp = chan_a->experience;
  othplr->foe_hp = chan_a->hit_points;
  othplr->foe_defense = chan_a->defense;
  /* the fight screen for both players */
  prfmsg(FIGHT, colour_to_ansi_buf1(curplr->name));
  outprf(curplr->foe_chan);
  prfmsg(FIGHT, colour_to_ansi_buf1(curplr->foe_name));
  flush_output(usrnum);
  usrptr->substt = 238;
  set_menu_keys_for_state();
  curplr->draw_screen = 1;
  flush_output(usrnum);
  /* who strikes first: the higher level, or a coin toss at equal level */
#ifdef GCWINNT
  {
    do {
      if (!(lordlist[curplr->foe_chan].level > chan_a->level)) {
        if (!(
                lordlist[curplr->foe_chan].level >= chan_a->level &&
                random(2) == 1))
          break;
      }

      /* the opponent surprises the challenger */
      prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"),
          colour_to_ansi_buf2(curplr->foe_name));
      usrptr->substt = 230;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      outprf(usrnum);
      prf(colour_to_ansi_buf1(
          "  `2Your skill allows you to get the first strike.\r\r"));
      show_opponent_fight_status();
      outprf(curplr->foe_chan);
      clrprf();
      /* the opponent answers with the stored keys */
      strcpy(othplr->menu_keys, "AMDTRYSP");
      othplr->prompt_msg = 238;
      othplr->challenger = 1;
      curplr->challenger = 0;
      curplr->draw_screen = 0;
      curplr->prompt_msg = 230;
      return (1);

    } while (0);
    ;
#else
  if (lordlist[curplr->foe_chan].level > chan_a->level ||
      lordlist[curplr->foe_chan].level >= chan_a->level &&
          (int)(rand() * 2L / 32768L) == 1) {
    /* the opponent surprises the challenger */
    prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"),
        colour_to_ansi_buf2(curplr->foe_name));
    usrptr->substt = 230;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    outprf(usrnum);
    prf(colour_to_ansi_buf1(
        "  `2Your skill allows you to get the first strike.\r\r"));
    show_opponent_fight_status();
    outprf(curplr->foe_chan);
    clrprf();
    /* the opponent answers with the stored keys */
    strcpy(othplr->menu_keys, "AMDTRYSP");
    othplr->prompt_msg = 238;
    othplr->challenger = 1;
    curplr->challenger = 0;
    curplr->draw_screen = 0;
    curplr->prompt_msg = 230;
    return (1);
#endif
  }
  /* the challenger strikes first: the hit points go to the opponent */
  prf(colour_to_ansi_buf1(
      "  `2Your skill allows you to get the first strike.\r\r"));
  outprf(usrnum);
  prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"),
      colour_to_ansi_buf2(curplr->name));
  /* show the challenged player both hit-point figures and the challenger */
  val = chan_a->hit_points;
  strcpy(hp_b, format_with_commas(val));
  val = curplr->foe_hp;
  strcpy(hp_a, format_with_commas(val));
  strcpy(name_text, curplr->name);
  strcat(name_text, "`2");
  strcpy(name_text, colour_to_ansi_buf1(name_text));
  prfmsg(NOTYET, hp_a, name_text, hp_b);
  outprf(curplr->foe_chan);
  /* the challenged player's screen and keys are switched to the fight */
  othplr->prompt_msg = 230;
  clrprf();
  othplr->challenger = 0;
  strcpy(othplr->menu_keys, "AYPV");
  curplr->challenger = 1;
  return (fight_round_key_command());
}

#ifdef GCWINNT
/*
Jabber room: the answer to "attack this player?" (state 0xE5).  The
input screen is switched back (substate 0xE5).  If the fight is
already set up (+0x3BA = 1) the screen is redrawn and the flag is
cleared.  A Y answer first checks that the other player (+0x277) is
still there and not in a fight (messages about the target having left
or being in battle go back to the previous screen); then the figures
of the opponent's channel record are copied into the player record
(as in the challenge), the fight screen is shown, one turn is spent
(+0x6B counts down) and the levels are compared as in the challenge:
a higher level, or equal level and a coin toss, gives the surprise.
The fight loop 4B58 is entered, or, after the surprise and when the
hit points (+0x48) have run out, the defeat routine 3680.  An N answer
only tells the player that the attack was rethought.  Returns 1
unless a fight routine says otherwise.
*/
#else
/*
Jabber room: the answer to "attack this player?" (state 0xE5).  The
input screen is switched back (substate 0xE5).  If the fight is
already set up (+0x3BA = 1) the screen is redrawn and the flag is
cleared.  A Y answer first checks that the other player (+0x277) is
still there and not in a fight (messages about the target having left
or being in battle go back to the previous screen); then the figures
of the opponent's channel record are copied into the player record
(as in the challenge), the fight screen is shown, one turn is spent
(+0x6B counts down) and the levels are compared as in the challenge:
a higher level, or equal level and a coin toss, gives the surprise.
The fight loop 4B58 is entered, or, after the surprise and when the
hit points (+0x48) have run out, the defeat routine 3680.  An N answer
only tells the player that the attack was rethought.  Returns 1
unless a fight routine says otherwise.
*/
#endif
/* Jabber room: the answer to "attack this player?" (state 0xE5). */
STATIC int jabber_attack_answer(void) {
#ifdef GCWINNT
  char unused[12];
#endif
  /* back to the answer screen, then look at the key pressed */
  usrptr->substt = 229;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'Y') {
    /* the target left, or is fighting: say so and go back */
    if (find_player_by_account(curplr->acct_b)) {
      prf(colour_to_ansi_buf1("\n\n  `0%s`2 left while you were thinking about "
                              "attacking!\n"),
          colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
#ifdef GCWINNT
      goto answer_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (answer_done). */
#else
      goto answer_done;
#endif
    } else if (find_player_by_partner(curplr->acct_b)) {
      prf(colour_to_ansi_buf1("\n\n  `0%s`2 is currently in battle.  Try again "
                              "later!\n"),
          lordlist[curplr->acct_b].name);
#ifdef GCWINNT
      goto answer_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (answer_done). */
#else
      goto answer_done;
#endif
    } else {
      /* copy the opponent's figures into the player record */
      curplr->in_fight = 1;
      pascal_to_c_string(curplr->foe_name, chan_b->name_len, chan_b->name);
      pascal_to_c_string(curplr->foe_attack, chan_b->weapon_len,
                         chan_b->weapon);
      curplr->foe_strength = chan_b->strength;
      curplr->foe_gold = chan_b->gold;
      curplr->foe_exp = chan_b->experience;
      curplr->foe_hp = chan_b->max_hit_points;
      curplr->foe_defense = chan_b->defense;
      /* the fight screen, and one turn is spent */
      prfmsg(FIGHT, colour_to_ansi_buf1(curplr->foe_name));
      usrptr->substt = 238;
      curplr->draw_screen = 1;
      flush_output(usrnum);
      chan_a->player_fights--;
      /* higher level, or equal level and a coin toss: surprise */
      if (lordlist[curplr->acct_b].level >= chan_a->level &&
          (lordlist[curplr->acct_b].level > chan_a->level ||
#ifdef GCWINNT
           random(2) == 1)) {
#else
           (int)(rand() * 2L / 32768L) == 1)) {
#endif
        prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"),
            colour_to_ansi_buf2(curplr->foe_name));
        monster_hits_back();
        /* out of hit points: the defeat routine */
        if (chan_a->hit_points < 1) {
          return (resolve_fight_outcome());
        }
#ifndef GCWINNT
        return (fight_round_key_command());
#endif
      } else {
        prf(
            colour_to_ansi_buf1("  `2Your skill allows you to get the first "
                                "strike.\r\r"));
#ifndef GCWINNT
        return (fight_round_key_command());
#endif
      }
#ifdef GCWINNT
      return (fight_round_key_command());
#endif
    }
  } else if (buf9c12[0] == 'N') {
    prf(
        colour_to_ansi_buf1("\n\n  `2You rethink your attack, fearing bodily "
                            "harm.\n"));
    /* every way out of the question ends in the same three calls */
  answer_done:
    usrptr->substt = 59;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT
    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Slaughter Other Players menu: the key commands of the screen where the
player scans the war field for victims (message SLAUT, substate 0x3B).
The first thing done is to set the substate and call the hot-key menu
reader.  Then, in the order the tests are made:
  * +0x3BA = 1: a sub-screen has just finished, so the menu text is
    shown again, with the player's name, and +0x3BA is cleared.
  * state +0x27B = 0x14 with +0x27F = 5: the player has just typed the
    name of a warrior to slaughter (prompt_for_player_name).  The state
    words are cleared and the account number in +0x277 is checked: out
    of range, the player's own account (the inner turmoil text), a
    warrior who is online (told to catch him at the Inn), no turns left
    (+0x6B of the channel record), a warrior who sleeps at the Inn
    (+0x3F of the list entry is 5) or is dead (+0x40 is 5) all end with
    a text and the prompt.  Otherwise "him/her" and "he/she" are chosen
    from the sex byte (+0x15) of the list entry, the victim is found,
    the Pascal-string weapon name of the second channel record is turned
    into a C string, and the attack question jabber_attack_answer follows.
  * otherwise the first key of the input buffer (buf9c12) is the command:
    Q or R back to the main menu, L list the warriors in the field
    (show_field_people_list, with substate 0x16), V a screen routine,
    S ask whom to attack, E examine the dirt (message DIRTR names the most
    dangerous warrior, a price figure is formatted but the text has no
    place for it, then the file RTSLORD<dir>\DIRT.TXT is shown), W write
    in the dirt: refused by message DIRTT when +0x268 is 0 (nobody killed
    today), otherwise a temporary file is started, the text is collected
    with message_text_input and the file name is kept at +0x201.
Returns 1, or what the routine it hands over to returns.
*/
#else
/*
Slaughter Other Players menu: the key commands of the screen where the
player scans the war field for victims (message SLAUT, substate 0x3B).
The first thing done is to set the substate and call the hot-key menu
reader.  Then, in the order the tests are made:
  * +0x3BA = 1: a sub-screen has just finished, so the menu text is
    shown again, with the player's name, and +0x3BA is cleared.
  * state +0x27B = 0x14 with +0x27F = 5: the player has just typed the
    name of a warrior to slaughter (prompt_for_player_name).  The state
    words are cleared and the account number in +0x277 is checked: out
    of range, the player's own account (the inner turmoil text), a
    warrior who is online (told to catch him at the Inn), no turns left
    (+0x6B of the channel record), a warrior who sleeps at the Inn
    (+0x3F of the list entry is 5) or is dead (+0x40 is 5) all end with
    a text and the prompt.  Otherwise "him/her" and "he/she" are chosen
    from the sex byte (+0x15) of the list entry, the victim is found,
    the Pascal-string weapon name of the second channel record is turned
    into a C string, and the attack question jabber_attack_answer follows.
  * otherwise the first key of the input buffer (buf9c12) is the command:
    Q or R back to the main menu, L list the warriors in the field
    (show_field_people_list, with substate 0x16), V a screen routine,
    S ask whom to attack, E examine the dirt (message DIRTR names the most
    dangerous warrior, a price figure is formatted but the text has no
    place for it, then the file RTSLORD<dir>\DIRT.TXT is shown), W write
    in the dirt: refused by message DIRTT when +0x268 is 0 (nobody killed
    today), otherwise a temporary file is started, the text is collected
    with message_text_input and the file name is kept at +0x201.
Returns 1, or what the routine it hands over to returns.
*/
#endif
/* Handle commands on the menu for attacking other players. */
STATIC int slaughter_menu_command(void) /* slaughter menu key commands */
{
  char him[10], he[10]; /* record of the selected opposing player */
  int i;
#ifdef GCWINNT
  register int dirt_price;
#else
  long dirt_price; /* price charged for the information */
#endif
  char namebuf[100], tmppath[200], text[200], price[16]; /* character name buffer */
#ifdef GCWINNT

  /* Preserve Borland register weighting without evaluating locals. */
  if (0) {
    (void)dirt_price;
  }
#endif

  usrptr->substt = 59;
  set_menu_keys_for_state();
  /* a sub-screen has finished: show the menu again */
  if (curplr->draw_screen == 1) {
    prfmsg(SLAUT, colour_to_ansi_buf1(curplr->name));
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  }
  /* the name of the warrior to slaughter has been typed */
  else if (curplr->name_search == 5 && curplr->state == 0x14) {
    /* the question is answered: clear the waiting state */
    curplr->name_search = 0;
    curplr->state = 0;
    /* the account number must be one that exists */
    if ((curplr->acct_b < 0) | (curplr->acct_b > last_acct)) {
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      /* him or her, he or she, from the sex byte */
      if (lordlist[curplr->acct_b].sex == 0) {
        strcpy(him, "him");
      } else {
        strcpy(him, "her");
      }
      if (lordlist[curplr->acct_b].sex == 0) {
        strcpy(he, "he");
      } else {
        strcpy(he, "she");
      }
      /* the reasons why the attack cannot happen */
      if (curplr->acct_b == curplr->acct) {
        prf(colour_to_ansi_buf1(
            "\n\n  `2Perhaps your inner turmoil is getting a "
            "little out of hand...\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* refuse: the warrior is on line */
      else if (find_player_by_account(curplr->acct_b)) {
        prf(colour_to_ansi_buf1(
                "\n\n  `0%s`2 is out adventuring.  Maybe you can "
                "catch %s at the Inn.\n"),
            colour_to_ansi_buf2(lordlist[curplr->acct_b].name), him);
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* refuse: too tired to search for the warrior */
      else if (chan_a->player_fights < 1) {
        prf(
            colour_to_ansi_buf1("\n\n  `2You are too tired to look for that "
                                "warrior.  Maybe tomorrow.\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* the warrior is staying at the inn */
      else if (lordlist[curplr->acct_b].room_rented == 5) {
        prf(
            colour_to_ansi_buf1("\n\n  `2You search the fields but do not find "
                                "that warrior."));
        prf(colour_to_ansi_buf1(
                "\n  `2You conclude %s is staying at the Inn.\n"),
            he);
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* the warrior is dead */
      else if (lordlist[curplr->acct_b].dead == 5) {
        prf(colour_to_ansi_buf1(
                "\n\n  `2You look for that warrior and you find "
                "%s."),
            him);
        prf(colour_to_ansi_buf1(
            "\n  `2A `brotting corpse`2.  Looks like you were "
            "a little late.\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      } else {
        /* the victim is found and shown with his weapon */
        if (lordlist[curplr->acct_b].sex == 0) {
          strcpy(him, "HIM");
        } else {
          strcpy(him, "HER");
        }
        prf(colour_to_ansi_buf1("\n\n  `2You hunt around for `0%s`2...YOU FIND "
                                "%s!"),
            colour_to_ansi_buf2(lordlist[curplr->acct_b].name), him);
        if (lordlist[curplr->acct_b].sex == 0) {
          strcpy(he, "He");
        } else {
          strcpy(he, "She");
        }
        /* the weapon name is a Pascal string in the record */
        read_player_record();
        pascal_to_c_string(namebuf, chan_b->weapon_len, chan_b->weapon);
        prf(colour_to_ansi_buf1("\n  `2%s is brandishing a dangerous looking "
                                "%s."),
            he, namebuf);
        /* then ask whether to attack */
        curplr->draw_screen = 1;
        return (jabber_attack_answer());
      }
    }
  } else {
    /* Q or R: back to the main menu */
    if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
      curplr->draw_screen = 1;
      return (main_menu_command());
    }
    /* L: list the warriors in the field */
    if (buf9c12[0] == 'L') {
      usrptr->substt = 22;
      curplr->pause_substt = 59;
      strcpy(curplr->saved_keys, curplr->menu_keys);
      show_field_people_list();
      return (1);
    }
    /* V: another screen routine, then the prompt */
    else if (buf9c12[0] == 'V') {
      show_status_with_skills();
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* S: ask whom to slaughter */
    else if (buf9c12[0] == 'S') {
      prf(colour_to_ansi_buf1("\n\n`%  Who would you like to attack?\n"));
      curplr->state = 20;
      prompt_for_player_name();
      return (1);
    }
    /* E: examine the dirt (the most dangerous warrior) */
    else if (buf9c12[0] == 'E') {
      i = find_king_or_queen(namebuf);
      dirt_price = lordlist[top_acct].player_kills;
      strcpy(price, format_with_commas(dirt_price));
      prfmsg(DIRTR, colour_to_ansi_buf1(lordlist[i].name), price);
#ifdef GCWINNT
      sprintf(text, "RTSLORD%s\\DIRT.TXT", LORD_INSTANCE);
#else
      sprintf(text, "RTSLORD%s\\DIRT.TXT", GAME_NO);
#endif
      /* show the sysop's text file if there is one */
      if (file_exists(text)) {
        show_text_file_page(text);
        return (1);
      } else {
        prf(colour_to_ansi_buf1("  `2The dirt appears soft and malleable.\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
    /* W: write in the dirt, allowed after a kill today */
    else if (buf9c12[0] == 'W') {
      if (curplr->has_killed == 0) {
        i = find_king_or_queen(namebuf);
        prfmsg(DIRTT, colour_to_ansi_buf1(lordlist[i].name));
        show_prompt_with_figures(usrnum);
        return (1);
      } else {
        /* start a temporary file, collect the message */
#ifdef GCWINNT
        sprintf(tmppath, "RTSLORD%s\\TEMP%d.TMP", LORD_INSTANCE, curplr->acct);
#else
        sprintf(tmppath, "RTSLORD%s\\TEMP%d.TMP", GAME_NO, curplr->acct);
#endif
        unlink(tmppath);
        sprintf(text, " `0 %s `2scribed the following.\n\n", curplr->name);
        append_text_to_file(text, tmppath);
        strcpy(curplr->work_file, tmppath);
        curplr->message_substt = 59;
        curplr->message_kind = 3;
        curplr->draw_screen = 1;
        prfmsg(DIRTW);
        message_text_input();
        return (1);
      }
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
Other Places menu: the list of the installed IGMs (in-game modules) and
the launcher that hands the player over to the one chosen (message
IGMTOP, substate 0xFD).  The IGMs are listed in RTSLORD<dir>\IGMLIST.TXT,
two lines for each: the name of the .DLL and a comment; lines that start
with a semicolon are skipped.  IGMLIST.DAT holds three lines for each
IGM that is loaded: its name, its module number and one more.  The steps:
  * +0x3BA = 1: the screen is drawn.  The list is read and each entry is
    printed with a number (counted in igm_count), "currently undeveloped
    land" if there is none, and the menu reader and prompt follow.
  * Q or R: back to the main menu.  V: a screen routine.
  * A digit from 1 to 9: the IGM of that number is looked up in
    IGMLIST.TXT, its name is searched in IGMLIST.DAT and, when it is
    loaded, the player's record is saved and the user is moved to the
    IGM's module: usrptr->state (2:B07F) takes the module number, the
    substate is cleared, the input mode is reset (btupbc, btuche,
    btuchi, btuclc, btutru), and the file TEMP<usrnum>.TMP is written
    for the IGM with two lines: the module directory and the account
    number.  A btuinj and a flush hand the line over, and -1 is
    returned.  If the list is missing or the IGM is not loaded, the
    player is told.
Returns 1 on every other path.
*/
#else
/*
Other Places menu: the list of the installed IGMs (in-game modules) and
the launcher that hands the player over to the one chosen (message
IGMTOP, substate 0xFD).  The IGMs are listed in RTSLORD<dir>\IGMLIST.TXT,
two lines for each: the name of the .DLL and a comment; lines that start
with a semicolon are skipped.  IGMLIST.DAT holds three lines for each
IGM that is loaded: its name, its module number and one more.  The steps:
  * +0x3BA = 1: the screen is drawn.  The list is read and each entry is
    printed with a number (counted in igm_count), "currently undeveloped
    land" if there is none, and the menu reader and prompt follow.
  * Q or R: back to the main menu.  V: a screen routine.
  * A digit from 1 to 9: the IGM of that number is looked up in
    IGMLIST.TXT, its name is searched in IGMLIST.DAT and, when it is
    loaded, the player's record is saved and the user is moved to the
    IGM's module: usrptr->state (2:B07F) takes the module number, the
    substate is cleared, the input mode is reset (btupbc, btuche,
    btuchi, btuclc, btutru), and the file TEMP<usrnum>.TMP is written
    for the IGM with two lines: the module directory and the account
    number.  A btuinj and a flush hand the line over, and -1 is
    returned.  If the list is missing or the IGM is not loaded, the
    player is told.
Returns 1 on every other path.
*/
#endif
/* Handle the Other Places menu and launch the selected in-game module. */
STATIC int other_places_command(void) /* other places menu and IGM launcher   */
{
#ifdef GCWINNT
  do {
    FILE *fp;
    long num;
    long count, pick;
    char path[100], tmp[20], line[500], igm[20];
#else
  FILE* fp; /* open stream for this operation */
  long num; /* selected menu number */
  long count, pick; /* number of matching entries */
  char path[100], tmp[20], line[500], igm[20]; /* pathname used for the file operation */
#endif

#ifdef GCWINNT
    /* the menu is drawn: number and print every IGM in the list */
    if (curplr->draw_screen == 1) {
      curplr->igm_count = 0;
      usrptr->substt = 253;
      set_menu_keys_for_state();
      prfmsg(IGMTOP);
      sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
      fp = fopen(path, "r");
      if (fp == NULL) {
      } else {
        /* two lines per entry: name, then comment; ';' skips */
        while (fgets(line, 500, fp)) {
          if (line[0] != ';') {
            fgets(line, 500, fp);
            if (line[0] != ';') {
              curplr->igm_count++;
              num = curplr->igm_count;
              prf(colour_to_ansi_buf1("  `2(`0%s`2) "), l2as(num));
              prf(colour_to_ansi_buf1(line));
            }
          }
        }
      }
      /* (sic) closed even when the open failed */
      fclose(fp);
      /* nothing listed */
      if (curplr->igm_count == 0) {
        prf(colour_to_ansi_buf1("`2  (`0Currently undeveloped land`2)\n"));
      }
      /* the menu reader and the prompt, screen finished */
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return 1;
#else
  /* the menu is drawn: number and print every IGM in the list */
  if (curplr->draw_screen == 1) {
    curplr->igm_count = 0;
    usrptr->substt = 253;
    set_menu_keys_for_state();
    prfmsg(IGMTOP);
    sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
    fp = fopen(path, "r");
    if (fp == NULL) {
#endif
    } else {
#ifdef GCWINNT
      /* Q or R: back to the main menu */
      if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
        curplr->draw_screen = 1;
        return (main_menu_command());
      }
      /* V: another screen routine, then the prompt */
      if (buf9c12[0] == 'V') {
        show_status_with_skills();
        show_prompt_with_figures(usrnum);
        return 1;
      } else {
        /* a number from 1 to 9 picks an IGM of the list */
        pick = atol(buf9c12);
        if (pick > 0 && pick < 10) {
          count = 0;
          sprintf(path, "RTSLORD%s\\IGMLIST.TXT", LORD_INSTANCE);
          fp = fopen(path, "r");
          if (fp == NULL) {
            break;
          }
          /* count the entries up to the one picked */
          while (fgets(line, 500, fp)) {
            if (line[0] != ';' && line[0] != ';') {
              count++;
              if (count == pick) {
                /* keep its name, look it up in the
                 list of the loaded IGMs */
                fclose(fp);
                strcpy(igm, line);
                fp = fopen("IGMLIST.DAT", "r");
                count = 0;
                /* no list of loaded IGMs at all */
                if (fp == NULL) {
                  prf("\n  Error:  No IGM .DLL's "
                      "are currently loaded!\n\n");
                  return (1);
                }
                while (fgets(line, 500, fp)) {
                  if (sameas(line, igm)) {
                    /* loaded: its module number
                     is on the next line */
                    save_player_record();
                    fgets(line, 500, fp);
                    pick = atol(line);
                    /* move the user over to the
                     IGM's module (2:B07F) */
                    usrptr->substt = 0;
                    usrptr->state = (int)pick;
                    btupbc(usrnum, 20);
                    btuche(usrnum, 0);
                    btuchi(usrnum, 0L);
                    btuclc(usrnum);
                    btutru(usrnum, 15);
                    echon();
                    curplr->input_mode = 2;
                    /* leave the hand-over file
                     for the IGM */
                    num = usrnum;
                    sprintf(tmp, "TEMP%s.TMP", l2as(num));
                    unlink(tmp);
                    sprintf(line, "RTSLORD%s\n", LORD_INSTANCE);
                    append_text_to_file(line, tmp);
                    num = curplr->acct;
                    sprintf(line, "%s\n", l2as(num));
                    append_text_to_file(line, tmp);
                    btuinj(usrnum, 3);
                    flush_output(usrnum);
                    return (-1);
                  } else {
                    /* skip the rest of the
                     entry */
                    fgets(line, 500, fp);
                    fgets(line, 500, fp);
                    count++;
                  }
                }
                /* not in the loaded list */
                fclose(fp);
                replace_word_in_text("\n", "", igm);
                prf(colour_to_ansi_buf1("\n\n  `2Whups!  The IGM .DLL '`0%s"
                                        "`2' is NOT loaded right now!\n"),
                    igm);
                show_prompt_with_figures(usrnum);
                return (1);
              }
              fgets(line, 500, fp);
            }
#else
      /* two lines per entry: name, then comment; ';' skips */
      while (fgets(line, 500, fp)) {
        if (line[0] != ';') {
          fgets(line, 500, fp);
          if (line[0] != ';') {
            curplr->igm_count++;
            num = curplr->igm_count;
            prf(colour_to_ansi_buf1("  `2(`0%s`2) "), l2as(num));
            prf(colour_to_ansi_buf1(line));
#endif
          }
        }
      }
    }
#ifdef GCWINNT

  } while (0);

#else
    /* (sic) closed even when the open failed */
    fclose(fp);
    /* nothing listed */
    if (curplr->igm_count == 0) {
      prf(colour_to_ansi_buf1("`2  (`0Currently undeveloped land`2)\n"));
    }
    /* the menu reader and the prompt, screen finished */
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
  } else {
    /* Q or R: back to the main menu */
    if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
      curplr->draw_screen = 1;
      return (main_menu_command());
    }
    /* V: another screen routine, then the prompt */
    if (buf9c12[0] == 'V') {
      show_status_with_skills();
      show_prompt_with_figures(usrnum);
    } else {
      /* a number from 1 to 9 picks an IGM of the list */
      pick = atol(buf9c12);
      if (pick > 0 && pick < 10) {
        count = 0;
        sprintf(path, "RTSLORD%s\\IGMLIST.TXT", GAME_NO);
        fp = fopen(path, "r");
        if (fp == NULL) {
          return (1);
        }
        /* count the entries up to the one picked */
        while (fgets(line, 500, fp)) {
          if (line[0] != ';' && line[0] != ';') {
            count++;
            if (count == pick) {
              /* keep its name, look it up in the
                 list of the loaded IGMs */
              fclose(fp);
              strcpy(igm, line);
              fp = fopen("IGMLIST.DAT", "r");
              count = 0;
              /* no list of loaded IGMs at all */
              if (fp == NULL) {
                prf("\n  Error:  No IGM .DLL's "
                    "are currently loaded!\n\n");
                return (1);
              }
              while (fgets(line, 500, fp)) {
                if (sameas(line, igm)) {
                  /* loaded: its module number
                     is on the next line */
                  fgets(line, 500, fp);
                  pick = atol(line);
                  fclose(fp);
                  save_player_record();
                  /* move the user over to the
                     IGM's module (2:B07F) */
                  usrptr->substt = 0;
                  usrptr->state = (int)pick;
                  btupbc(usrnum, 20);
                  btuche(usrnum, 0);
                  btuchi(usrnum, 0L);
                  btuclc(usrnum);
                  btutru(usrnum, 15);
                  echon();
                  curplr->input_mode = 2;
                  /* leave the hand-over file
                     for the IGM */
                  num = usrnum;
                  sprintf(tmp, "TEMP%s.TMP", l2as(num));
                  unlink(tmp);
                  sprintf(line, "RTSLORD%s\n", GAME_NO);
                  append_text_to_file(line, tmp);
                  num = curplr->acct;
                  sprintf(line, "%s\n", l2as(num));
                  append_text_to_file(line, tmp);
                  btuinj(usrnum, 3);
                  flush_output(usrnum);
                  return (-1);
                } else {
                  /* skip the rest of the
                     entry */
                  fgets(line, 500, fp);
                  fgets(line, 500, fp);
                  count++;
                }
              }
              /* not in the loaded list */
              fclose(fp);
              replace_word_in_text("\n", "", igm);
              prf(colour_to_ansi_buf1("\n\n  `2Whups!  The IGM .DLL '`0%s"
                                      "`2' is NOT loaded right now!\n"),
                  igm);
              show_prompt_with_figures(usrnum);
              return (1);
            }
            fgets(line, 500, fp);
          }
        }
      }
    }
  }
#endif
  return (1);
}

#ifdef GCWINNT
/*
Import the NT text accounts into PLAYER.DAT, converting each record field.
Returns 0 after closing both files and removing CONVERT.TXT; updates file_line.
*/
STATIC int convert_player_records(void) {
  FILE *out; /* stream receiving the converted player records */
  FILE *fp; /* open stream for this operation */
  long recsz; /* record size in bytes */
  char line[500]; /* one line of text being read or formatted */
  char path[70]; /* pathname used for the file operation */
  char outpath[70]; /* pathname of the output file */
  struct chan rec; /* record buffer */

  file_line = 0;
  buf9c12[0] = 0;
  curplr->last_key = 0xFF;
  prf("  Finishing conversion...");
  sprintf(outpath, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
  out = fopen(outpath, "wb");
  recsz = sizeof(struct chan);
  sprintf(path, "RTSLORD%s\\CONVERT.TXT", LORD_INSTANCE);
  fp = fopen(path, "r");
  while (1) {
    if (fgets(line, 500, fp) == NULL) {
    finished:
      fclose(fp);
      fclose(out);
      prf("\n  Alldone.  Converted %d accounts!\n\n", file_line);
      sprintf(path, "RTSLORD%s\\CONVERT.TXT", LORD_INSTANCE);
      unlink(path);
      return 0;
    }
    replace_word_in_text("\n", "", line);
    rec.name_len = copy_text_return_len(rec.name, line);
    fgets(line, 500, fp);
    replace_word_in_text("\n", "", line);
    rec.userid_len = copy_text_return_len(rec.userid, line);
    fgets(line, 500, fp);
    rec.hit_points = atol(line);
    fgets(line, 500, fp);
    fgets(line, 500, fp);
    fgets(line, 500, fp);
    rec.max_hit_points = atol(line);
    fgets(line, 500, fp);
    rec.weapon_num = atol(line);
    fgets(line, 500, fp);
    replace_word_in_text("\n", "", line);
    rec.weapon_len = copy_text_return_len(rec.weapon, line);
    fgets(line, 500, fp);
    rec.master_tired = atol(line);
    fgets(line, 500, fp);
    rec.forest_fights = atol(line);
    fgets(line, 500, fp);
    rec.player_fights = atol(line);
    fgets(line, 500, fp);
    rec.gold = atol(line);
    fgets(line, 500, fp);
    rec.bank_gold = atol(line);
    fgets(line, 500, fp);
    rec.defense = atol(line);
    fgets(line, 500, fp);
    rec.strength = atol(line);
    fgets(line, 500, fp);
    rec.charm = atol(line);
    fgets(line, 500, fp);
    rec.dragon_fought = atol(line);
    fgets(line, 500, fp);
    rec.flirted = atol(line);
    fgets(line, 500, fp);
    rec.level = atol(line);
    fgets(line, 500, fp);
    rec.last_day = atol(line);
    fgets(line, 500, fp);
    replace_word_in_text("\n", "", line);
    rec.armour_len = copy_text_return_len(rec.armour, line);
    fgets(line, 500, fp);
    rec.armour_num = atol(line);
    fgets(line, 500, fp);
    rec.dead = atol(line);
    fgets(line, 500, fp);
    rec.room_rented = atol(line);
    fgets(line, 500, fp);
    rec.gems = atol(line);
    fgets(line, 500, fp);
    rec.experience = atol(line);
    fgets(line, 500, fp);
    rec.sex = atol(line);
    fgets(line, 500, fp);
    rec.song_asked = atol(line);
    fgets(line, 500, fp);
    rec.day_stamp = atol(line);
    fgets(line, 500, fp);
    rec.romance_count = atol(line);
    fgets(line, 500, fp);
    rec.why = atol(line);
    fgets(line, 500, fp);
    rec.on_now = atol(line);
    fgets(line, 500, fp);
    rec.on_now_day = atol(line);
    fgets(line, 500, fp);
    fgets(line, 500, fp);
    rec.skill_class = atol(line);
    fgets(line, 500, fp);
    rec.horse = atol(line);
    fgets(line, 500, fp);
    fgets(line, 500, fp);
    rec.spouse = atol(line);
    fgets(line, 500, fp);
    rec.children = atol(line);
    fgets(line, 500, fp);
    rec.dragon_kills = atol(line);
    fgets(line, 500, fp);
    rec.dk_skill = atol(line);
    fgets(line, 500, fp);
    rec.mystic_skill = atol(line);
    fgets(line, 500, fp);
    rec.thief_skill = atol(line);
    fgets(line, 500, fp);
    rec.dk_uses = atol(line);
    fgets(line, 500, fp);
    rec.mystic_uses = atol(line);
    fgets(line, 500, fp);
    rec.thief_uses = atol(line);
    fgets(line, 500, fp);
    rec.fairy = atol(line);
    fgets(line, 500, fp);
    rec.married_to = atol(line);
    fgets(line, 500, fp);
    rec.transfers_today = atol(line);
    fgets(line, 500, fp);
    rec.player_kills = atol(line);
    fgets(line, 500, fp);
    rec.weird_event = atol(line);
    fgets(line, 500, fp);
    rec.tip_due = atol(line);
    fgets(line, 500, fp);
    rec.mail_sent = atol(line);
    fgets(line, 500, fp);
    rec.expert_mode = atol(line);
    fgets(line, 500, fp);
    rec.new_stat2 = atol(line);
    fgets(line, 500, fp);
    rec.new_stat3 = atol(line);
    fwrite(&rec, (unsigned)recsz, 1, out);
    file_line++;
    if (file_line > 399)
      goto finished; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finished). */
  }
  return 0;
}

/*
Title screen of the game and its key commands (message RTSINTRO,
substate 0x11B): what the player sees before entering the realm.  In the
order the routine tests:
  * +0x3BA = 1: the screen has to be drawn.  The registration status text
    is made (the activation check on the registration code of the
    configuration record), RTSINTRO shows the build date, the version,
    that text, the days the game has run and a figure of the
    configuration record, and the sysop's game-length notice follows: the
    game is over (RTSTOR1), ends today (RTSTOR2) or has some days left
    (RTSTOR).  The menu reader and the prompt end it, and a message is
    added for a user who holds the sysop key.
  * Q or X: leave the game (returns 0).
  * J: go to the underworld screen.  Only a dead player may: a living
    one is refused, and a user with no record is told to be alive first.
  * E: enter the realm.  The sysop's end of game is checked, the closed
    game (a key is needed) is refused with NOLORD, the player is found
    in PLAYER.DAT, a second login is refused with BUSY, and the daily
    entry follows.  A player who is not in the file is asked whether to
    join.
  * I, D, S: show the player manual, the log of the day or the story.
  * U: the sysop options, for a user who holds the sysop key.
  * L: a list screen (show_warrior_list, substate 0x15) that comes back here
    when finished; P: the online list.
Returns 1, or what the routine it hands over to returns.
*/
#else
/*
Title screen of the game and its key commands (message RTSINTRO,
substate 0x11B): what the player sees before entering the realm.  In the
order the routine tests:
  * +0x3BA = 1: the screen has to be drawn.  The registration status text
    is made (the activation check on the registration code of the
    configuration record), RTSINTRO shows the build date, the version,
    that text, the days the game has run and a figure of the
    configuration record, and the sysop's game-length notice follows: the
    game is over (RTSTOR1), ends today (RTSTOR2) or has some days left
    (RTSTOR).  The menu reader and the prompt end it, and a message is
    added for a user who holds the sysop key.
  * Q or X: leave the game (returns 0).
  * J: go to the underworld screen.  Only a dead player may: a living
    one is refused, and a user with no record is told to be alive first.
  * E: enter the realm.  The sysop's end of game is checked, the closed
    game (a key is needed) is refused with NOLORD, the player is found
    in PLAYER.DAT, a second login is refused with BUSY, and the daily
    entry follows.  A player who is not in the file is asked whether to
    join.
  * I, D, S: show the player manual, the log of the day or the story.
  * U: the sysop options, for a user who holds the sysop key.
  * L: a list screen (show_warrior_list, substate 0x15) that comes back here
    when finished; P: the online list.
Returns 1, or what the routine it hands over to returns.
*/
#endif
/* Dispatch keystrokes at the title screen. */
int intro_menu_command(void) /* title screen key commands            */
{
#ifdef GCWINNT
  long license;
#endif
  char text[200]; /* text assembled for the title screen */

  /* the screen is drawn: registration status, then the title text */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 283;
#ifdef GCWINNT
    /* the second game does not show the 4-node license.  Compiler note:
       BCC32 -Od keeps the body and jumps over it, as the original does. */
    if (FOUR_NODE_LICENSE) {
      license = second_activation_generator(bturno);
      if (license == lordcfg.reg_code) {
        strcpy(text, colour_to_ansi_buf1("`%* `0REGISTERED `2(`04 NODE`2)`% *"));
      }
    }
#endif
    if (check_activation_code(lordcfg.reg_code) == 1) {
      strcpy(text, colour_to_ansi_buf1("`%* `0REGISTERED`% *"));
    } else {
      strcpy(text, colour_to_ansi_buf1("`bUNREGISTERED`2"));
    }
    outprf(usrnum);
    /* build date, version, status, days run, a configuration figure */
    prfmsg(RTSINTRO, lord_date, ver_major, ver_minor, text,
#ifdef GCWINNT
           l2as(lordcfg.game_days), l2as(lordcfg.inactive_days));
#else
           l2as((unsigned)lordcfg.game_days), l2as(lordcfg.inactive_days));
#endif
    /* the game has an end day: over, ends today or days left */
    if (lordcfg.tourney_days > 0) {
#ifdef GCWINNT
      if (lordcfg.game_days > lordcfg.tourney_days) {
#else
      if ((unsigned)lordcfg.game_days > lordcfg.tourney_days) {
#endif
        find_king_or_queen(text);
        prfmsg(RTSTOR1, colour_to_ansi_buf2(text),
               colour_to_ansi_buf1(lordcfg.tourney_prize));
#ifdef GCWINNT
      } else if (lordcfg.game_days == lordcfg.tourney_days) {
#else
      } else if ((unsigned)lordcfg.game_days == lordcfg.tourney_days) {
#endif
        prfmsg(RTSTOR2, colour_to_ansi_buf1(lordcfg.tourney_prize));
      } else {
#ifdef GCWINNT
        prfmsg(RTSTOR, l2as(lordcfg.tourney_days - lordcfg.game_days),
#else
        prfmsg(RTSTOR, l2as(lordcfg.tourney_days - (unsigned)lordcfg.game_days),
#endif
               colour_to_ansi_buf1(lordcfg.tourney_prize));
      }
    }
    /* menu reader, prompt, and the extra line for the sysop key */
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    if (haskey(lordcfg.sysop_key)) {
      prfmsg(SYSPRM);
    }
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* Q or X: leave the game */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    return (0);
  }
  /* J: underworld, for a dead player only */
  if (buf9c12[0] == 'J') {
    if (find_player_by_userid() == 1) {
      if (chan_a->dead == 0) {
        prf(colour_to_ansi_buf1(
            "\n\n  `7Only the `%dead `7can pass through this por"
            "tal.\n"));
        show_prompt_with_figures(usrnum);
        curplr->name[0] = 0;
        curplr->foe_name[0] = 0;
        curplr->acct = -1;
        return (1);
      } else {
        /* underworld screen: the place is "hell " */
        usrptr->substt = 117;
        set_menu_keys_for_state();
        curplr->draw_screen = 1;
        prfmsg(DEAD);
        strcpy(curplr->arrived_at, "hell ");
        lordlist[curplr->acct].in_game = 1;
        return (jabber_room_command());
      }
    } else {
      prf(colour_to_ansi_buf1(
          "\n\n  `7Don't you know you must be `%alive`7 before you "
          "can be dead?\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
  }
  /* E: enter the realm */
  if (buf9c12[0] == 'E') {
    /* the game has ended: the final screen, no entry */
    if (lordcfg.tourney_days > 0 &&
#ifdef GCWINNT
        lordcfg.game_days > lordcfg.tourney_days) {
#else
        (unsigned)lordcfg.game_days > lordcfg.tourney_days) {
#endif
      find_king_or_queen(text);
      strcpy(text, pad_colored_text(text, 22));
      prfmsg(RTSTOR3, colour_to_ansi_buf2(text),
             colour_to_ansi_buf1(lordcfg.tourney_prize));
      curplr->pause_due = 1;
      curplr->state = 0;
      return (1);
    }
    /* a user who holds the no-play key is turned away (sysops pass) */
    if (!sameas(lordcfg.banned_key, "NONE") && haskey(lordcfg.banned_key) &&
        !(usaptr->flags & 1)) {
      prfmsg(NOLORD);
      curplr->pause_due = 1;
      curplr->state = 0;
      return (1);
#ifdef GCWINNT
    }
    license = second_activation_generator(bturno);
    if (license == lordcfg.reg_code) {
      license = 0;
      for (othusn = 0; othusn < nterms; othusn++) {
        othuap = uacoff(othusn);
        othplr = ptrblok(plrblock, othusn);
        if (strlen(strip_color_codes(othplr->name)) > 2) {
          if (lordlist[othplr->acct].dead == 0)
            license++;
        }
      }
      if (license >= 4) {
        prf(colour_to_ansi_buf1("`c  `%OH NO!\n"));
        prf(colour_to_ansi_buf1("`0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n"));
        prf(colour_to_ansi_buf1("  `2This copy of `0T-LORD`2 will only allow 4 'living' people to play at once.\n"));
        prf(colour_to_ansi_buf1("\n  `2Please try again in a few minutes, or pester your Sysop into buying the\n"));
        prf(colour_to_ansi_buf1("  `2unlimited node license!\n"));
        curplr->pause_due = 1;
        curplr->state = 0;
        return 1;
      }
#endif
    }
    buf9c12[0] = 0;
    /* a known player: refused when already online, else enter */
    if (find_player_by_userid() == 1) {
      if (find_player_by_partner(curplr->acct)) {
        prfmsg(BUSY);
        flush_output(usrnum);
        show_prompt_with_figures(usrnum);
        return (1);
      }
      lordlist[curplr->acct].in_game = 1;
      daily_entry_to_realm();
      return (1);
    } else {
      /* a new player: ask whether to join */
      usrptr->substt = 31;
      curplr->draw_screen = 1;
      return (join_game_question());
    }
  }
  /* I, D, S: show the player manual, the log of the day, the story */
  if (buf9c12[0] == 'I') {
    buf9c12[0] = 0;
#ifdef GCWINNT
    sprintf(text, "RTSLORD%s\\PLAYER.DOC", LORD_INSTANCE);
#else
    sprintf(text, "RTSLORD%s\\PLAYER.DOC", GAME_NO);
#endif
    show_text_file_page(text);
    return (1);
  }
  /* D: the daily log */
  if (buf9c12[0] == 'D') {
    buf9c12[0] = 0;
#ifdef GCWINNT
    sprintf(text, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
    sprintf(text, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
    show_text_file_page(text);
    return (1);
  }
  /* S: the story */
  if (buf9c12[0] == 'S') {
    buf9c12[0] = 0;
    curplr->draw_screen = 0;
#ifdef GCWINNT
    sprintf(text, "RTSLORD%s\\STORY.TXT", LORD_INSTANCE);
#else
    sprintf(text, "RTSLORD%s\\STORY.TXT", GAME_NO);
#endif
    show_text_file_page(text);
    return (1);
  }
  /* U: the sysop options, for the holder of the sysop key */
  if (buf9c12[0] == 'U') {
    if (haskey(lordcfg.sysop_key)) {
      curplr->draw_screen = 1;
      return (sysop_editor_menu());
    } else {
      prf(colour_to_ansi_buf1(
          "\n\n                         `bYou don't have access to"
          " this option.`0\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
  }
  /* L: hand over to the list screen; it returns to this menu */
  if (buf9c12[0] == 'L') {
    buf9c12[0] = 0;
    usrptr->substt = 21;
    curplr->pause_substt = 283;
    strcpy(curplr->saved_keys, curplr->menu_keys);
    show_warrior_list();
  }
  /* P: list the players who are online */
  if (buf9c12[0] == 'P') {
    prf("\n");
    show_online_list();
    prf("\n");
    show_prompt_with_figures(usrnum);
    return (1);
  }
  return (1);
}

#ifdef GCWINNT
/*
Hang-up (lost carrier) routine of the module.  The kernel calls it when a
user's line drops while the game is running: it points the per-channel
records and the player record at the user, runs player_leaves_realm to
save the player and tell the others, flushes output, clears the channel
character mode (btuchi, btutru) and turns the echo back on.  Returns 0.
*/
#else
/*
Hang-up (lost carrier) routine of the module.  The kernel calls it when a
user's line drops while the game is running: it points the per-channel
records and the player record at the user, runs player_leaves_realm to
save the player and tell the others, flushes output, clears the channel
character mode (btuchi, btutru) and turns the echo back on.  Returns 0.
*/
#endif
/* Process a dropped connection and take the player out of the realm. */
int game_hangup_routine(void) /* line dropped: the player leaves      */
{
  /* point both channel records and the player record at this user */
  chan_a = chan_base_a + usrnum;
  curplr = ptrblok(plrblock, usrnum);
  chan_b = chan_base_b + usrnum;
  /* save the player and announce the departure */
  player_leaves_realm();
  outprf(usrnum);
  /* reset the channel's input mode */
  btuchi(usrnum, 0L);
  btutru(usrnum, 15);
  echon();
  return (0);
}

#ifdef GCWINNT
/*
Sends the line the player has just typed (the kernel's input buffer) to
every other online player as a shout: the sender sees LORDISEN or
LORDMSEN (by the player's state, 0xC3 is the Jabber Room), each of the
others gets LORDIMES (in the Jabber Room) or LORDGMES with the sender's
name.  Walks all users, skips those who are not logged on, those whose
player record has no name and the sender; select_current_user restores
the kernel's pointers afterwards.
*/
#else
/*
Sends the line the player has just typed (the kernel's input buffer) to
every other online player as a shout: the sender sees LORDISEN or
LORDMSEN (by the player's state, 0xC3 is the Jabber Room), each of the
others gets LORDIMES (in the Jabber Room) or LORDGMES with the sender's
name.  Walks all users, skips those who are not logged on, those whose
player record has no name and the sender; select_current_user restores
the kernel's pointers afterwards.
*/
#endif
/* Send the line the player has just typed (the kernel's input buffer) to
 * every other online player as a shout. */
void bellow_to_everyone(void) /* shout the typed line to everyone     */
{
  int acct; /* game account number being processed */
#ifndef GCWINNT
  int i;
#endif
  char text[200]; /* shout prepared for broadcast to the other players */

  /* the sender: own account and name (colour codes translated) */
  curplr->bellow_pending = 0;
  acct = curplr->acct;
  strcpy(text, colour_to_ansi_buf1(curplr->name));
  flush_output(usrnum);
  clrprf();
  /* the typed line is prepared by one of two routines, by +0x16C */
  if (lordcfg.swear_public != 0) {
    filter_rude_words(input);
  } else {
    clean_player_text(input);
  }
  /* tell the sender that the shout has gone out */
  if (curplr->state == 195) {
    prfmsg(LORDISEN);
  } else {
    prfmsg(LORDMSEN);
  }
  show_prompt_with_figures(usrnum);
  outprf(usrnum);
  clrprf();
  curplr->unused_bellow_flag = 0;
  /* every other logged-on player with a name gets the shout */
#ifdef GCWINNT
  for (othusn = 0; othusn < nterms; othusn++) {
    if (usroff(othusn)->usrcls == ACTUSR) {
#else
  for (othusn = 0; (i = othusn) < nterms; othusn++) {
    if (user[i].class == ACTUSR) {
#endif
      /* point the kernel's "other user" variables at this user */
      othuap = uacoff(othusn);
#ifdef GCWINNT

      othusp = usroff(othusn);
#else
      othexp = extoff(othusn);
      othusp = user + othusn;
#endif
      othplr = ptrblok(plrblock, othusn);
      /* tell every other player whose name is longer than two
         letters */
      if (strlen(strip_color_codes(othplr->name)) > 2 && othplr->acct != acct) {
        if (othplr->state == 195) {
          prfmsg(LORDIMES, text, colour_to_ansi_buf1(input));
        } else {
          prfmsg(LORDGMES, text, colour_to_ansi_buf1(input));
        }
        injoth();
        select_current_user();
        clrprf();
      }
    }
  }
}

#ifdef GCWINNT
/*
Sends one text to every other online player.  The sender's output is
flushed first; each other logged-on player whose record holds a name
gets the text (colour codes translated), after a blank line unless he
is in the Jabber Room (state 0xC3), and it is injected into his line
(injoth).  Used for the departure line of player_leaves_realm.
*/
/* Send one text to every other online player. */
STATIC void announce_to_other_players(            /* text to all the other players        */
                                      char *text) /*   the line to send */
#else
/*
Sends one text to every other online player.  The sender's output is
flushed first; each other logged-on player whose record holds a name
gets the text (colour codes translated), after a blank line unless he
is in the Jabber Room (state 0xC3), and it is injected into his line
(injoth).  Used for the departure line of player_leaves_realm.
*/
/* Send one text to every other online player. */
STATIC void announce_to_other_players(/* text to all the other players        */
                                      char* text) /*   the line to send */
#endif
{
#ifdef GCWINNT
  register struct plyr *p;
#else
  struct plyr* p; /* live player record for the receiving channel */
  int i;
#endif

  flush_output(usrnum);
#ifdef GCWINNT
  for (othusn = 0; othusn < nterms; othusn++) {
    if (usroff(othusn)->usrcls == ACTUSR) {
#else
  for (othusn = 0; (i = othusn) < nterms; othusn++) {
    if (user[i].class == ACTUSR) {
#endif
      /* point the kernel's "other user" variables at this user */
      othuap = uacoff(othusn);
#ifdef GCWINNT

      othusp = usroff(othusn);
#else
      othexp = extoff(othusn);
      othusp = user + othusn;
#endif
      /* the player record of that user */
      p = ptrblok(plrblock, othusn);
#ifdef GCWINNT
      if (strlen(strip_color_codes(p->name)) > 2) {
        if (p->acct != curplr->acct) {
          if (p->state != 195) {
            prf("\n\n  ");
          }
          prf(colour_to_ansi_buf1(text));
          injoth();
          select_current_user();
          clrprf();
#else
      if (strlen(strip_color_codes(p->name)) > 2 && p->acct != curplr->acct) {
        if (p->state != 195) {
          prf("\n\n  ");
#endif
        }
#ifndef GCWINNT
        prf(colour_to_ansi_buf1(text));
        injoth();
        select_current_user();
        clrprf();
#endif
      }
    }
  }
}

#ifdef GCWINNT
/*
Looks for the player the user named.  Starting at the account in +0x247
of the player record, the list entries are walked up to the last account;
the first whose name (colour codes removed) is longer than one character
and contains the typed text (kept in +0x2 of the player record, compared
with samein) is offered with GNAMMPRT ("You mean ..."): the account is
kept in +0x277 and the answer buffer is set to the Y or N choice.  When
the list is used up, a "not found" text is shown, the menu is redrawn,
and the search state is reset (+0x247, +0x277 and +0x281 to -1, state
+0x27B to 0x14).
*/
#else
/*
Looks for the player the user named.  Starting at the account in +0x247
of the player record, the list entries are walked up to the last account;
the first whose name (colour codes removed) is longer than one character
and contains the typed text (kept in +0x2 of the player record, compared
with samein) is offered with GNAMMPRT ("You mean ..."): the account is
kept in +0x277 and the answer buffer is set to the Y or N choice.  When
the list is used up, a "not found" text is shown, the menu is redrawn,
and the search state is reset (+0x247, +0x277 and +0x281 to -1, state
+0x27B to 0x14).
*/
#endif
/* Looks for the player the user named. */
STATIC void find_next_matching_name(
    void) /* next list name that matches the text */
{
#ifndef GCWINNT
  int i;
#endif
  char a[200], b[200];

  /* walk the list from where the last search stopped */
#ifdef GCWINNT
  for (; curplr->search_acct <= last_acct; curplr->search_acct++) {
    strcpy(a, strip_color_codes(lordlist[curplr->search_acct].name));
#else
  for (; (i = curplr->search_acct) <= last_acct; curplr->search_acct++) {
    strcpy(a, strip_color_codes(lordlist[i].name));
#endif
    strcpy(b, &curplr->typed_text[0]);
#ifdef GCWINNT
    if (strlen(a) > 1) {
      if (samein(b, a)) {
        /* a candidate: ask whether this is the one meant */
        prfmsg(GNAMMPRT, colour_to_ansi_buf1(lordlist[curplr->search_acct].name));
        flush_output(usrnum);
        curplr->acct_b = curplr->search_acct;
        strcpy(curplr->menu_keys, "YN");
        return;
      }
#else
    if (strlen(a) > 1 && samein(b, a)) {
      /* a candidate: ask whether this is the one meant */
      prfmsg(GNAMMPRT, colour_to_ansi_buf1(lordlist[curplr->search_acct].name));
      flush_output(usrnum);
      curplr->acct_b = curplr->search_acct;
      strcpy(curplr->menu_keys, "YN");
      return;
#endif
    }
  }
  /* no more names: say so, redraw the menu and reset the search */
  prf(colour_to_ansi_buf1("\n  `2Player not found.\n"));
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  flush_output(usrnum);
  curplr->name_search = 0;
  curplr->state = 20;
  curplr->search_acct = -1;
  curplr->acct_b = -1;
  curplr->mail_acct = -1;
}

#ifdef GCWINNT
/*
The player leaves the realm (called by the hang-up routine).  When the
record holds an account, the figures are copied into the list entry, the
record is saved, the temporary file RTSLORD<dir>\TEMP<account>.TMP is
deleted and the other players are told that he has left.  The list entry
is marked as not online and the player record is cleared (name, state
words, account numbers).  Finally, when the configuration record asks
for it (+0x180), a flag bit of the kernel's user structure is cleared.
*/
#else
/*
The player leaves the realm (called by the hang-up routine).  When the
record holds an account, the figures are copied into the list entry, the
record is saved, the temporary file RTSLORD<dir>\TEMP<account>.TMP is
deleted and the other players are told that he has left.  The list entry
is marked as not online and the player record is cleared (name, state
words, account numbers).  Finally, when the configuration record asks
for it (+0x180), a flag bit of the kernel's user structure is cleared.
*/
#endif
/* The player leaves the realm (called by the hang-up routine). */
void player_leaves_realm(void) /* save, tell the others, clear record  */
{
  char msg[300]; /* departure notice sent to the realm */
  char path[300]; /* pathname used for the file operation */

  if (curplr->acct > -1) {
    /* save the figures and remove the player's temporary file */
    refresh_list_from_chan_a();
    save_player_record();
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\TEMP%d.TMP", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path, "RTSLORD%s\\TEMP%d.TMP", GAME_NO, curplr->acct);
#endif
    unlink(path);
    /* tell everyone else */
    sprintf(msg, "`0%s`2 has left the realm.\n", curplr->name);
    announce_to_other_players(msg);
    /* mark the list entry offline and clear the player record */
    lordlist[curplr->acct].in_game = 0;
    curplr->name[0] = 0;
    curplr->foe_name[0] = 0;
    curplr->in_fight = 0;
    curplr->acct_b = -1;
    curplr->acct = -1;
    curplr->prompt_msg = 0;
    curplr->last_key = 0xFF;
    curplr->state = 0;
    curplr->page_lines = 0;
  }
  if (lordcfg.busy_out != 0) {
    usrptr->flags &= ~1;
  }
}

#ifdef GCWINNT
/*
Input routine of the module (struct module sttrou): the system calls it
every time the user, who is inside the game, has typed something.  It
handles the keys that belong to every screen and then hands over to the
screen of the user's substate.  In the order it works:
  * Substate 0, the user has just arrived: the player record is cleared,
    the keyboard is put in single-key mode, one of seven opening screens
    is shown at random, the player file and the daily rotation are
    brought up to date, and the user is left at the title screen (state
    0x11B) after a pause prompt.  Returns 1.
  * Mail being typed (+0x22F = 3): the typed line is added to the message
    file named in +0x201.  An empty line ends the message: the sender is
    thanked, an "@REPLY" line and the text are appended to the mail file
    of the recipient and the keyboard goes back to single keys.
  * Input mode 3 (+0x3BC = 3): only the prompt is shown again.
  * Single-key mode (+0x3BC = 1), the key is the typed character in upper
    case (ENTER means the first key of the menu list in +0x192):
      - a reply to a mail (+0x23B set): +0x22F = 1 asks whether to quote
        the old message, +0x22F = 2 takes the answer, copies the quoted
        text into the new message and starts the text entry;
      - '+' prints a debugging report on every other player on line (sic:
        a left-over of the beta test that every player can reach);
      - ':' redraws the menu and the prompt, '-' or '/' goes to the global
        chat line, '?' redraws the screen, and a key of the menu list is
        echoed;
      - while a text file is being paged (+0x21F > 0) the key pages it on
        or, for Q, stops it; a key the menu does not know is ignored.
  * Line mode (+0x3BC = 2): a pending bellow (+0x241 = 1) is sent to
    everyone, and the player search (+0x27F = 5) takes the answer Y or N
    (key mode) or the typed name (line mode).
  * Then, in turn: the next page of waiting mail (+0x23B), a player
    record that has to be read again (+0x264), and the screens 0xD3 and
    0xC4, before the screen of the user's substate runs
    (dispatch_screen_by_state, or answer_romantic_mail above 0x3E8).
  * When that screen asks to leave (0), the goodbye is shown, the player
    is saved, the keyboard is reset and 0 is returned.  Otherwise the
    keyboard mode is set again and, when mail is waiting for the player,
    the user is stopped with the news first (state 0x2E, any key).
Returns 1 to stay in the game, 0 to leave it, or the screen's result.
*/
#else
/*
Input routine of the module (struct module sttrou): the system calls it
every time the user, who is inside the game, has typed something.  It
handles the keys that belong to every screen and then hands over to the
screen of the user's substate.  In the order it works:
  * Substate 0, the user has just arrived: the player record is cleared,
    the keyboard is put in single-key mode, one of seven opening screens
    is shown at random, the player file and the daily rotation are
    brought up to date, and the user is left at the title screen (state
    0x11B) after a pause prompt.  Returns 1.
  * Mail being typed (+0x22F = 3): the typed line is added to the message
    file named in +0x201.  An empty line ends the message: the sender is
    thanked, an "@REPLY" line and the text are appended to the mail file
    of the recipient and the keyboard goes back to single keys.
  * Input mode 3 (+0x3BC = 3): only the prompt is shown again.
  * Single-key mode (+0x3BC = 1), the key is the typed character in upper
    case (ENTER means the first key of the menu list in +0x192):
      - a reply to a mail (+0x23B set): +0x22F = 1 asks whether to quote
        the old message, +0x22F = 2 takes the answer, copies the quoted
        text into the new message and starts the text entry;
      - '+' prints a debugging report on every other player on line (sic:
        a left-over of the beta test that every player can reach);
      - ':' redraws the menu and the prompt, '-' or '/' goes to the global
        chat line, '?' redraws the screen, and a key of the menu list is
        echoed;
      - while a text file is being paged (+0x21F > 0) the key pages it on
        or, for Q, stops it; a key the menu does not know is ignored.
  * Line mode (+0x3BC = 2): a pending bellow (+0x241 = 1) is sent to
    everyone, and the player search (+0x27F = 5) takes the answer Y or N
    (key mode) or the typed name (line mode).
  * Then, in turn: the next page of waiting mail (+0x23B), a player
    record that has to be read again (+0x264), and the screens 0xD3 and
    0xC4, before the screen of the user's substate runs
    (dispatch_screen_by_state, or answer_romantic_mail above 0x3E8).
  * When that screen asks to leave (0), the goodbye is shown, the player
    is saved, the keyboard is reset and 0 is returned.  Otherwise the
    keyboard mode is set again and, when mail is waiting for the player,
    the user is stopped with the news first (state 0x2E, any key).
Returns 1 to stay in the game, 0 to leave it, or the screen's result.
*/
#endif
/* Dispatch the host's input callback to the player's active menu or prompt. */
int game_input_routine(void) /* input routine (sttrou)               */
{
#ifdef GCWINNT
  char x = 0;
  FILE *fp; /* open stream for this operation */
#else
  int x = 0;
  FILE* fp; /* open stream for this operation */
#endif
  long num;
  int i;
  int n;
  int rc = 1; /* status returned by the active input handler */
  char name[70]; /* character name used in the input handling path */
  char text[150];
  char line[500]; /* one line of text being read or formatted */
  char path2[80]; /* second file's pathname */
  char path[80]; /* pathname used for the file operation */

  /* this user's records; the key that was typed starts empty */
  setmbk(msgfp);
  buf9c12[0] = '\0';
  trace = 0;
  curplr = ptrblok(plrblock, usrnum);
  chan_b = chan_base_b + usrnum;
  chan_a = chan_base_a + usrnum;
  /* substate 0: the user has just come in; start a new session */
  if (usrptr->substt == 0) {
    /* the keyboard is set to single keys with the key filter */
    curplr->unused_0x000 = 0;
    btuche(usrnum, 0);
    btuchi(usrnum, filter_keystroke);
    btucli(usrnum);
    btuclc(usrnum);
    btucls(usrnum);
#ifndef GCWINNT
    btutru(usrnum, 32);
#endif
    /* the title screen is the first prompt, nothing is pending */
    curplr->prompt_msg = 287;
    strcpy(curplr->typed_text, "");
    usrptr->substt = 283;
    curplr->last_key = 0xFF;
    curplr->input_mode = 1;
    curplr->draw_screen = 1;
    curplr->in_fight = 0;
    curplr->unused_0x3B3 = 0L;
    /* no account, no partner, no game state yet */
    curplr->unum = usrnum;
    curplr->acct_b = -1;
    curplr->mail_step = 0;
    curplr->fairy = 0;
    curplr->state = 0;
    curplr->name_search = 0;
    curplr->mail_acct = -1;
    curplr->has_killed = 0;
    curplr->search_acct = 0;
    curplr->mail_started = 0;
    curplr->collecting_reply = 0;
    /* the rest of the new record starts clear */
    curplr->half_damage = 0;
    curplr->list_pos = -1;
    curplr->acct = -1;
    curplr->foe_chan = -1;
    curplr->skip_forest = 0;
    curplr->editor_key = 0;
    curplr->reread_record = 0;
    curplr->master_exp = 0L;
    curplr->message_substt = 0;
    curplr->mail_paging = 0;
    curplr->unused_msg_flag = 0;
    /* credit rate from the configuration; a key holder pays none */
    usrptr->crdrat = lordcfg.credit_rate;
    if (haskey(lordcfg.free_key)) {
      usrptr->crdrat = 0;
    }
    /* more flags cleared, the paged text file name emptied */
    curplr->message_kind = 0;
    curplr->skip_next_key = 0;
    strcpy(curplr->page_file, "");
    curplr->page_lines = 0;
    curplr->bellow_pending = 0;
    if (lordcfg.busy_out) {
      usrptr->flags |= 1;
    }
    /* clear the screen, then one of the seven opening screens */
#ifdef GCWINNT
    n = random(7);
#else
    n = (int)(rand() * 7L / 32768L);
#endif
    prfmsg(RESET);
    prfmsg(CLEAR);
    switch (n) {
      case 0:
        prfmsg(INTRO0);
        break;
      case 1:
        prfmsg(INTRO1);
        break;
      case 2:
        prfmsg(INTRO2);
        break;
      case 3:
        prfmsg(INTRO3);
        break;
      case 4:
        prfmsg(INTRO4);
        break;
      case 5:
        prfmsg(INTRO5);
        break;
      case 6:
        prfmsg(INTRO6);
        break;
    }
#ifdef GCWINNT
    /* Import an NT text conversion before loading live accounts. */
    sprintf(line, "RTSLORD%s\\CONVERT.TXT", LORD_INSTANCE);
    if (file_exists(line)) {
      shocst("Finishing T-LORD conversion...", "Finishing T-LORD conversion...");
      convert_player_records();
    }
#else
    /* bring the files up to date and wait for a key at the title */
#endif
    load_player_file();
#ifdef GCWINNT
    flush_output(usrnum);
#endif
    new_day_rotation();
#ifndef GCWINNT
    flush_output(usrnum);
#endif
    prfmsg(PAUSE);
    flush_output(usrnum);
    usrptr->substt = 283;
    curplr->draw_screen = 1;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, " EQXJLISU");
    curplr->prompt_msg = 287;
    curplr->state = 200;
    curplr->pause_due = 0;
    curplr->at_pause = 0;
#ifdef GCWINNT
    flush_output(usrnum);
#endif
    return (1);
  }
  chan_a = chan_base_a + usrnum;
  curplr = ptrblok(plrblock, usrnum);
  chan_b = chan_base_b + usrnum;
  clrprf();
  /* +0x22F = 3: a mail message is being typed line by line */
  if (curplr->mail_step == 3) {
    rstrin();
    if (lordcfg.swear_mail) {
      filter_rude_words(input);
    } else {
      clean_player_text(input);
    }
    if (strlen(input) < 1) {
      /* an empty line ends the message: file it for the
         recipient (greeting line first when none was typed) */
      if (curplr->mail_started == 0) {
        append_text_to_file(random_greeting(), curplr->work_file);
      }
      prf(colour_to_ansi_buf1("\n  `%Mail sent!\n\n"));
      sprintf(text, "@REPLY %d\n", curplr->acct);
      append_text_to_file(text, curplr->work_file);
#ifdef GCWINNT
      sprintf(line, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->mail_acct);
#else
      sprintf(line, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->mail_acct);
#endif
      append_file(line, curplr->work_file);
      curplr->mail_step = 0;
      btuchi(usrnum, filter_keystroke);
      btuech(usrnum, 0);
      curplr->input_mode = 1;
    } else {
      /* a text line: add it to the message file */
      strcpy(line, "`2  ");
      strcat(line, input);
      strcat(line, "\n");
      append_text_to_file(line, curplr->work_file);
      curplr->mail_started = 1;
      prfmsg(MESINPUT);
      outprf(usrnum);
      return (1);
    }
  } else {
    /* input mode 3: nothing to read, show the prompt again */
    if (curplr->input_mode == 3) {
      curplr->input_mode = 1;
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      goto check_result; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (check_result). */
#else
      goto check_result;
#endif
    }
    buf9c12[0] = toupper(input[0]);
    /* single-key mode */
    if (curplr->input_mode == 1) {
#ifdef GCWINNT
      do {
        buf9c12[0] = toupper(curplr->last_key);
        if (curplr->skip_next_key == 1) {
          curplr->skip_next_key = 0;
#else
      buf9c12[0] = toupper(curplr->last_key);
      if (curplr->skip_next_key == 1) {
        curplr->skip_next_key = 0;
        return (1);
      }
      /* ENTER (or nothing) means the first key of the menu */
      if (buf9c12[0] == '\r') {
        buf9c12[0] = curplr->menu_keys[0];
        x = 1;
      }
      if (buf9c12[0] == '\0') {
        buf9c12[0] = curplr->menu_keys[0];
        x = 1;
      }
      /* reply pending, +0x22F = 1: should the old text be quoted */
      if (curplr->mail_paging != 0 && curplr->mail_step == 1) {
        /* does the key appear in the menu key list */
        for (i = 0; i < strlen(curplr->menu_keys); i++) {
          if (curplr->menu_keys[i] == buf9c12[0]) {
            x = 1;
          }
        }
        if (x == 0) {
#endif
          return (1);
        }
#ifdef GCWINNT
        /* ENTER (or nothing) means the first key of the menu */
        if (buf9c12[0] == '\r') {
          buf9c12[0] = curplr->menu_keys[0];
          x = 1;
        }
        if (buf9c12[0] == '\0') {
          buf9c12[0] = curplr->menu_keys[0];
          x = 1;
        }
        /* reply pending, +0x22F = 1: should the old text be quoted */
        if (curplr->mail_paging != 0 && curplr->mail_step == 1) {
          /* does the key appear in the menu key list */
          for (i = 0; i < strlen(curplr->menu_keys); i++) {
            if (curplr->menu_keys[i] == buf9c12[0]) {
              x = 1;
            }
          }
          if (x == 0) {
            return (1);
          }
          sprintf(path, "RTSLORD%s\\Q%d.TMP", LORD_INSTANCE, curplr->acct);
          if (buf9c12[0] == 'Y') {
            prf("%c\n", buf9c12[0]);
            flush_output(usrnum);
            curplr->prompt_msg = 115;
            show_prompt_with_figures(usrnum);
            curplr->mail_step = 2;
            return (1);
          }
          /* any other answer: the quoted text is dropped */
          unlink(path);
#else
        sprintf(path, "RTSLORD%s\\Q%d.TMP", GAME_NO, curplr->acct);
        if (buf9c12[0] == 'Y') {
          prf("%c\n", buf9c12[0]);
#endif
          flush_output(usrnum);
#ifdef GCWINNT
          curplr->mail_step = 0;
          break;
        }
        /* reply pending, +0x22F = 2: the answer to the question
         decides whether the quoted text is copied to the reply */
        if (curplr->mail_paging != 0 && curplr->mail_step == 2) {
          /* the same, and the key is echoed */
          for (i = 0; i < strlen(curplr->menu_keys); i++) {
            if (curplr->menu_keys[i] == buf9c12[0]) {
              x = 1;
              prf("%c", buf9c12[0]);
            }
          }
          if (x == 0) {
            return (1);
          }
          sprintf(path, "RTSLORD%s\\Q%d.TMP", LORD_INSTANCE, curplr->acct);
          if (buf9c12[0] != 'Y') {
            unlink(path);
          }
          /* the new message is written to TEMP<acct>.TMP */
          sprintf(name, "RTSLORD%s\\TEMP%d.TMP", LORD_INSTANCE, curplr->acct);
          unlink(name);
          sprintf(text, "  `2Message from `0%s`2...\n", curplr->name);
          append_text_to_file(text, name);
          sprintf(text,
                  "`0"
                  "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
                  "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
          append_text_to_file(text, name);
          strcpy(curplr->work_file, name);
          curplr->mail_started = 0;
          btucli(usrnum);
          btuclc(usrnum);
          btucls(usrnum);
          echon();
          curplr->mail_step = 3;
          /* the text entry starts: line mode, message prompts */
          prfmsg(MESSTART);
          btumil(usrnum, 75);
          /* copy the quoted message, each line marked with '>' */
          if (file_exists(path)) {
            fp = fopen(path, "r");
            if (fp != NULL) {
              while (fgets(line, 500, fp) != NULL) {
                if (strlen(line) > 3) {
                  line[0] = '`';
                  line[1] = '0';
                  line[2] = '>';
                  prf(colour_to_ansi_buf1(line));
                  append_text_to_file(line, name);
                }
              }
              /* end of the quoted text */
              fclose(fp);
              prf("\n");
              append_text_to_file("\n", name);
              unlink(path);
            }
          }
          /* line mode, with the text entry prompt */
          curplr->input_mode = 2;
          curplr->prompt_msg = 113;
#else
          curplr->prompt_msg = 115;
#endif
          show_prompt_with_figures(usrnum);
#ifndef GCWINNT
          curplr->mail_step = 2;
#endif
          return (1);
        }
#ifdef GCWINNT
        /* '+': debugging report on every other player on line
         (sic: a left-over of the beta test, open to everyone) */
        if (buf9c12[0] == '+') {
          prf("\n\n  BETA TEST INFO:\n");
          prf("  Total Accounts: %d\n", last_acct);
          for (othusn = 0; othusn < nterms; othusn++) {
            /* the other player's records */
            othplr = ptrblok(plrblock, othusn);
            if (strlen(othplr->name) > 2) {
              chan_b = chan_base_a + othusn;
              pascal_to_c_string(name, chan_b->name_len, chan_b->name);
              /* node, names, state and prompt */
              num = othplr->acct;
              prf("  On node %d..", othusn);
              prf("  w. name is %s, p->play is %s, "
                  "rname is %s.\n",
                  lordlist[othplr->acct].name, l2as(num), othplr->name);
              num = chan_b->room_rented;
              prf("  Pl->name is %s, inn is %s. Prompt "
                  "is %s p->special is %s\n",
                  name, l2as(num), l2as(othplr->prompt_msg),
                  l2as(othplr->at_pause));
              prf("  Key list is %s, Input Mode is %d. "
                  "P->pause is %d\n",
                  othplr->menu_keys, othplr->input_mode, othplr->pause_due);
              prf("  File?: %s  Cur line: %s, p->control "
                  "is %s\n\n",
                  othplr->work_file, l2as(curplr->page_lines),
                  l2as(othplr->state));
            }
          }
          show_prompt_with_figures(usrnum);
          return (1);
        }
        /* ':' redraws the menu and its prompt */
        if (buf9c12[0] == ':') {
          clrprf();
          set_menu_keys_for_state();
          show_prompt_with_figures(usrnum);
          outprf(usrnum);
          clrprf();
          x = 1;
        }
        /* '-' or '/': the global chat input, line mode */
        if (buf9c12[0] == '-' || buf9c12[0] == '/') {
          prfmsg(GLOBAL);
          outprf(usrnum);
          btucli(usrnum);
          btuclc(usrnum);
          btucls(usrnum);
          echon();
          /* line mode 3: the chat line follows */
          curplr->input_mode = 3;
          return (1);
        }
        /* '?': redraw the screen (a blank line first on the
         menus of states 0xEE and 0xE6) */
        if (buf9c12[0] == '?') {
          curplr->draw_screen = 1;
          if (curplr->state > 1000) {
            prf("\n");
          }
          if (curplr->prompt_msg == 238) {
            prf("\n\n");
          }
          if (curplr->prompt_msg == 230) {
            prf("\n\n");
          }
          x = 1;
        }
        /* a key of the menu list is echoed and accepted */
#else
        /* any other answer: the quoted text is dropped */
        unlink(path);
        flush_output(usrnum);
        curplr->mail_step = 0;
        goto echo_key;
      }
      /* reply pending, +0x22F = 2: the answer to the question
         decides whether the quoted text is copied to the reply */
      if (curplr->mail_paging != 0 && curplr->mail_step == 2) {
        /* the same, and the key is echoed */
#endif
        for (i = 0; i < strlen(curplr->menu_keys); i++) {
          if (curplr->menu_keys[i] == buf9c12[0]) {
            x = 1;
            prf("%c", buf9c12[0]);
          }
        }
#ifdef GCWINNT
        goto page_text; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (page_text). */

      } while (0);

#else
        if (x == 0) {
          return (1);
        }
        sprintf(path, "RTSLORD%s\\Q%d.TMP", GAME_NO, curplr->acct);
        if (buf9c12[0] != 'Y') {
          unlink(path);
        }
        /* the new message is written to TEMP<acct>.TMP */
        sprintf(name, "RTSLORD%s\\TEMP%d.TMP", GAME_NO, curplr->acct);
        unlink(name);
        sprintf(text, "  `2Message from `0%s`2...\n", curplr->name);
        append_text_to_file(text, name);
        sprintf(text,
                "`0"
                "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
                "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
        append_text_to_file(text, name);
        strcpy(curplr->work_file, name);
        curplr->mail_started = 0;
        btucli(usrnum);
        btuclc(usrnum);
        btucls(usrnum);
        echon();
        curplr->mail_step = 3;
        /* the text entry starts: line mode, message prompts */
        prfmsg(MESSTART);
        btumil(usrnum, 75);
        /* copy the quoted message, each line marked with '>' */
        if (file_exists(path)) {
          fp = fopen(path, "r");
          if (fp != NULL) {
            while (fgets(line, 500, fp) != NULL) {
              if (strlen(line) > 3) {
                line[0] = '`';
                line[1] = '0';
                line[2] = '>';
                prf(colour_to_ansi_buf1(line));
                append_text_to_file(line, name);
              }
            }
            /* end of the quoted text */
            fclose(fp);
            prf("\n");
            append_text_to_file("\n", name);
            unlink(path);
          }
        }
        /* line mode, with the text entry prompt */
        curplr->input_mode = 2;
        curplr->prompt_msg = 113;
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* '+': debugging report on every other player on line
         (sic: a left-over of the beta test, open to everyone) */
      if (buf9c12[0] == '+') {
        prf("\n\n  BETA TEST INFO:\n");
        prf("  Total Accounts: %d\n", last_acct);
        for (othusn = 0; othusn < nterms; othusn++) {
          /* the other player's records */
          othplr = ptrblok(plrblock, othusn);
          if (strlen(othplr->name) > 2) {
            chan_b = chan_base_a + othusn;
            pascal_to_c_string(name, chan_b->name_len, chan_b->name);
            /* node, names, state and prompt */
            num = othplr->acct;
            prf("  On node %d..", othusn);
            prf("  w. name is %s, p->play is %s, "
                "rname is %s.\n",
                lordlist[othplr->acct].name, l2as(num), othplr->name);
            num = chan_b->room_rented;
            prf("  Pl->name is %s, inn is %s. Prompt "
                "is %s p->special is %s\n",
                name, l2as(num), l2as(othplr->prompt_msg),
                l2as(othplr->at_pause));
            prf("  Key list is %s, Input Mode is %d. "
                "P->pause is %d\n",
                othplr->menu_keys, othplr->input_mode, othplr->pause_due);
            prf("  File?: %s  Cur line: %s, p->control "
                "is %s\n\n",
                othplr->work_file, l2as(curplr->page_lines),
                l2as(othplr->state));
          }
        }
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* ':' redraws the menu and its prompt */
      if (buf9c12[0] == ':') {
        clrprf();
        set_menu_keys_for_state();
        show_prompt_with_figures(usrnum);
        outprf(usrnum);
        clrprf();
        x = 1;
      }
      /* '-' or '/': the global chat input, line mode */
      if (buf9c12[0] == '-' || buf9c12[0] == '/') {
        prfmsg(GLOBAL);
        outprf(usrnum);
        btucli(usrnum);
        btuclc(usrnum);
        btucls(usrnum);
        echon();
        /* line mode 3: the chat line follows */
        curplr->input_mode = 3;
        return (1);
      }
      /* '?': redraw the screen (a blank line first on the
         menus of states 0xEE and 0xE6) */
      if (buf9c12[0] == '?') {
        curplr->draw_screen = 1;
        if (curplr->state > 1000) {
          prf("\n");
        }
        if (curplr->prompt_msg == 238) {
          prf("\n\n");
        }
        if (curplr->prompt_msg == 230) {
          prf("\n\n");
        }
        x = 1;
      }
      /* a key of the menu list is echoed and accepted */
      for (i = 0; i < strlen(curplr->menu_keys); i++) {
        if (curplr->menu_keys[i] == buf9c12[0]) {
          x = 1;
          prf("%c", buf9c12[0]);
        }
      }
      goto page_text;
    echo_key:
#endif
      prf("%c\n", buf9c12[0]);
    page_text:
      /* a text file is being paged: any key goes on, Q stops */
      if (curplr->page_lines > 0) {
        if (buf9c12[0] == 'Q') {
          curplr->page_lines = 0;
          prf(
              colour_to_ansi_buf1("\b\b\b\b\b\b\b\b\b\b\b\b\b"
                                  "\b\b\b\b\b\b\b\b\b\b\b\b\b`2"));
        } else {
          /* any other key shows the next page */
          show_text_file_page(curplr->page_file);
        }
        clrprf();
        /* the page is finished: back to the menu */
        if (curplr->page_lines == 0) {
          set_menu_keys_for_state();
          show_prompt_with_figures(usrnum);
        }
        outprf(usrnum);
        clrprf();
        return (1);
      }
      /* a key the menu does not know is ignored */
      if (x == 0) {
        return (1);
      }
    }
    /* line mode with a bellow pending: send the typed line */
    if (curplr->input_mode == 2 && curplr->bellow_pending == 1) {
      curplr->input_mode = 1;
      /* single keys again, echo off, the key filter back on */
      btuchi(usrnum, filter_keystroke);
      btuech(usrnum, 0);
      curplr->last_key = 42;
      flush_output(usrnum);
      /* read the typed line and clean it */
      rstrin();
      if (lordcfg.swear_mail) {
        filter_rude_words(input);
      } else {
        clean_player_text(input);
      }
      /* an empty line abandons the message */
      if (strlen(input) < 1) {
        prf(colour_to_ansi_buf1("\n  `2Message aborted.\n"));
        flush_output(usrnum);
        curplr->unused_msg_flag = 0;
        curplr->bellow_pending = 0;
        curplr->unused_bellow_flag = 0;
        show_prompt_with_figures(usrnum);
        outprf(usrnum);
        return (1);
      }
      /* the bellow: send the line to everyone */
      bellow_to_everyone();
      return (1);
    }
    /* player search, +0x27F = 5: Y accepts the name shown, N goes
       on to the next one that matches */
    if (curplr->input_mode == 1 && curplr->name_search == 5) {
      set_menu_keys_for_state();
      if (buf9c12[0] == 'Y') {
        /* Y: this is the player: remember the account */
        curplr->acct_b = curplr->search_acct;
        curplr->mail_acct = curplr->search_acct;
        curplr->state = 20;
      }
      if (buf9c12[0] == 'N') {
        /* N: look for the next name that matches */
        curplr->search_acct++;
        prf("\n");
        find_next_matching_name();
        if (curplr->search_acct > -1) {
#ifdef GCWINNT
          goto check_result; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (check_result). */
#else
          goto check_result;
#endif
        }
      }
    }
    /* player search, +0x27F = 5, line mode: the typed name */
    if (curplr->input_mode == 2 && curplr->name_search == 5) {
      curplr->input_mode = 1;
      flush_output(usrnum);
      rstrin();
      clean_player_text(input);
      /* the typed name is kept without colour codes */
      strcpy(curplr->typed_text, strip_color_codes(input));
      if (strlen(curplr->typed_text) < 1) {
        prf(colour_to_ansi_buf1("\n  `2Player not found.\n"));
        set_menu_keys_for_state();
        show_prompt_with_figures(usrnum);
        flush_output(usrnum);
        /* no name: the search is over */
        curplr->state = 0;
        curplr->name_search = 0;
        curplr->search_acct = -1;
        curplr->acct_b = -1;
        curplr->mail_acct = -1;
      } else {
        /* the first match, the search then goes on */
        curplr->search_acct = 0;
        find_next_matching_name();
#ifdef GCWINNT
        goto check_result; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (check_result). */
#else
        goto check_result;
#endif
      }
    }
  }
  /* mail waiting to be paged (+0x23B set): show the next page */
  if (curplr->state < 0x3E9 && curplr->mail_paging != 0) {
#ifdef GCWINNT
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct);
#endif
    curplr->question_lines++;
    show_question_page(path2);
    flush_output(usrnum);
    return (1);
  }
  /* +0x264: the player's record has to be read again */
  if (curplr->reread_record != 0) {
    /* the player record is read again; the menu comes back */
    read_player_record();
    usrptr->substt = 238;
    set_menu_keys_for_state();
    curplr->reread_record = 0;
  }
  /* +0x27B = 0xD3: go on at the screen 0xC3 */
  if (curplr->state == 211) {
    usrptr->substt = 117;
    set_menu_keys_for_state();
    curplr->state = 195;
    curplr->draw_screen = 1;
  }
  /* +0x27B = 0xC4: the status screen follows (once, then the menu) */
  if (curplr->state == 196) {
    if (curplr->at_pause != 0) {
      if (curplr->challenger == 0) {
        curplr->user_substt = 230;
      } else {
        usrptr->substt = 238;
      }
      set_menu_keys_for_state();
      curplr->pause_due = 0;
      curplr->at_pause = 0;
      prf("\b\b\b\b\b\b\b\b\b");
      show_own_fight_status();
      outprf(usrnum);
      return (1);
    }
    /* the fight screen: state 0xE6 for the challenged player, 0xEE for
       the challenger */
    if (curplr->challenger == 0) {
      usrptr->substt = 230;
    } else if (usrptr->substt != 212) {
      usrptr->substt = 238;
    }
    set_menu_keys_for_state();
  }
  /* run the screen of the user's substate (0xC6 leaves the game) */
  if (curplr->state == 198) {
    rc = 0;
  } else if (curplr->state > 1000) {
    rc = answer_romantic_mail();
  } else {
    rc = dispatch_screen_by_state();
  }
check_result:
  /* rc is -1 when the screen has done all the output itself */
  if (rc == -1) {
    return (1);
  }
  if (usrptr->substt == 0 && rc == 0) {
    return (1);
  }
  /* the screen asked to leave: say goodbye, save and hang up the
     game's hold on the keyboard */
  if (rc == 0) {
    prfmsg(GOODBYE);
    outprf(usrnum);
    clrprf();
    /* save the player and tell the others */
    player_leaves_realm();
    btupbc(usrnum, 20);
    btuche(usrnum, 0);
    btuchi(usrnum, 0);
    btuclc(usrnum);
    btutru(usrnum, 15);
    echon();
    return (0);
  }
  /* put the keyboard in the mode the screen left the user in */
  if (curplr->input_mode == 1) {
    /* single keys: no echo */
    btuech(usrnum, 0);
    curplr->last_key = 42;
  }
  if (curplr->input_mode == 2) {
    echon();
  }
  /* mail for this player: stop them with the news before the game */
  if (curplr->acct > -1 && curplr->input_mode == 1 &&
      curplr->mail_paging == 0) {
#ifdef GCWINNT
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct);
#endif
    if (file_exists(path2)) {
    show_news:
      prf(
          colour_to_ansi_buf1("\n\n  `%YOU ARE STOPPED BY A MESSENGER WITH THE "
                              "FOLLOWING NEWS:\n"));
      curplr->pause_due = 0;
      curplr->mail_paging = 1;
      show_question_page(path2);
      buf9c12[0] = 0;
    }
  }
  /* the news was shown: wait for a key (state 0x2E), keeping the
     player's menu keys, and page the rest of the mail first */
  if (curplr->pause_due != 0) {
#ifdef GCWINNT
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path2, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct);
#endif
    if (curplr->acct > -1 && curplr->question_lines == 0 &&
        file_exists(path2)) {
#ifdef GCWINNT
      goto show_news; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_news). */
#else
      goto show_news;
#endif
    }
    curplr->pause_substt = usrptr->substt;
    usrptr->substt = 46;
    strcpy(curplr->saved_keys, curplr->menu_keys);
    curplr->pause_due = 0;
    prf(colour_to_ansi_buf1("`0"));
    prfmsg(PAUSE);
    /* any letter will do for the key now */
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    outprf(usrnum);
    curplr->at_pause = 1;
    return (1);
  }
  /* ordinary end: refresh the other users' view and the list */
  /* the user is the current one for the list again */
  select_current_user();
  outprf(usrnum);
  clrprf();
  if (curplr->acct > -1) {
    refresh_list_from_chan_a();
  }
  return (rc);
}

#ifdef GCWINNT
/*
Finish-up routine of the module (struct module finrou, called when the
system shuts down): deletes the temporary list file IGMLIST.DAT and
closes the module's message file.
*/
#else
/*
Finish-up routine of the module (struct module finrou, called when the
system shuts down): deletes the temporary list file IGMLIST.DAT and
closes the module's message file.
*/
#endif
/* Run the module's finish-up callback when the host shuts down. */
void game_shutdown_routine(void) /* finish-up (system shutdown) routine  */
{
  unlink("IGMLIST.DAT");
  clsmsg(msgfp);
}

#ifdef GCWINNT
/*
Routine the system calls to inject text into another user (struct module
injrou): for the user whose number is othusn it makes that user's player
and channel records current, shows the user the prompt the game is at
(unless the player's +0x3BC is 3 or +0x27B is 0xC3), sends the output
buffer to that user and puts the current records back as they were.
Always returns 1.
*/
#else
/*
Routine the system calls to inject text into another user (struct module
injrou): for the user whose number is othusn it makes that user's player
and channel records current, shows the user the prompt the game is at
(unless the player's +0x3BC is 3 or +0x27B is 0xC3), sends the output
buffer to that user and puts the current records back as they were.
Always returns 1.
*/
#endif
/* Handle asynchronous output for a caller and restore the game prompt. */
int redisplay_prompt_for_user(void) /* inject output into another user      */
{
#ifdef GCWINNT
  struct chan *save_chan; /* active channel restored after printing to the target */
  struct plyr *save_plr; /* active player record restored after printing to the target */
#else
  struct chan* save_chan; /* active channel restored after printing to the target */
  struct plyr* save_plr; /* active player record restored after printing to the target */
#endif

  save_chan = chan_a;
  save_plr = curplr;
  curplr = ptrblok(plrblock, othusn);
  chan_a = chan_base_a + othusn;
  setmbk(msgfp);
  if (curplr->input_mode != 3 && curplr->state != 0xC3) {
    show_prompt_with_figures(othusn);
  }
  btuxmn(othusn, prfbuf);
  clrprf();
  rstmbk();
  chan_a = save_chan;
  curplr = save_plr;
  return (1);
}

#ifdef GCWINNT
/*
Reads one sizeof(struct chan)-byte record of a player file into a buffer: when the
file exists it is opened, the record is found by its number times the
record size, read, and the file closed.
*/
/* Read one sizeof(struct chan)-byte record of a player file into a buffer. */
STATIC void read_record_from_file(               /* read record number N of a file       */
                                  char *rec_buf, /*   buffer for the record */
                                  char *path,    /*   file name    */
#else
/*
Reads one 0xEC-byte record of a player file into a buffer: when the
file exists it is opened, the record is found by its number times the
record size, read, and the file closed.
*/
/* Read one 0xEC-byte record of a player file into a buffer. */
STATIC void read_record_from_file(/* read record number N of a file       */
                                  char* rec_buf, /*   buffer for the record */
                                  char* path,    /*   file name    */
#endif
                                  int recno)     /*   record number     */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  long recsz; /* record size in bytes */
  long pos; /* byte offset of the requested record */

  if (file_exists(path)) {
    fp = fopen(path, "rb");
#ifdef GCWINNT
    recsz = sizeof(struct chan);
    pos = recsz * (long)recno;
#else
    recsz = 236;
    pos = (long)recno * 236;
#endif
    fseek(fp, pos, 0);
    fread(rec_buf, (unsigned)recsz, 1, fp);
    fclose(fp);
  }
}

#ifdef GCWINNT
/*
Shows the user the prompt the game is at, with its figures filled in.
The prompt is the message number kept in the player record (+0x235).
For the prompts that carry figures (the forest and bank prompts, gems,
the sysop's configuration screens and a few more) the figures are made
into text first and passed to the message as its macros.  A player
at a pause (+0x249 is 1, or +0x21F is above 0 while +0x23B is 0) only
gets the pause message.  Any other prompt is shown as it is, with
the player's name.  Output is flushed before and after.
*/
/* Show the user the prompt the game is at, with its figures filled in. */
void show_prompt_with_figures(          /* show the current prompt, filled in   */
#else
/*
Shows the user the prompt the game is at, with its figures filled in.
The prompt is the message number kept in the player record (+0x235).
For the prompts that carry figures (the forest and bank prompts, gems,
the sysop's configuration screens and a few more) the figures are made
into text first and passed to the message as its macros.  A player
at a pause (+0x249 is 1, or +0x21F is above 0 while +0x23B is 0) only
gets the pause message.  Any other prompt is shown as it is, with
the player's name.  Output is flushed before and after.
*/
/* Show the user the prompt the game is at, with its figures filled in. */
void show_prompt_with_figures(/* show the current prompt, filled in   */
#endif
                              int unum) /*   user number */
{
  long figure;        /* a figure to turn into text           */
  char pronoun[6];    /* "him", "her", "he" or "she"          */
  char small_txt[10]; /* a configuration figure as text       */
  long product;       /* a figure worked out from the level   */
  char num_a[12];     /* figures as text, first set           */
  char num_b[12];
  char num_c[12];
  char num_d[12];
  char num_e[12];
  char txt_a[20]; /* texts for the message macros         */
  char txt_b[20];
  char txt_c[20];
  char txt_d[20];
  char txt_e[20];
  char txt_f[20];
  char txt_g[20];
  char txt_h[20];
  char line[200]; /* a longer line of text                */

  flush_output(unum);
  /* a pause is pending: only the pause message is shown */
  if (curplr->at_pause == 1) {
    flush_output(unum);
    prfmsg(PAUSE);
#ifdef GCWINNT
    flush_output(unum);
    return;
#endif
  } else if (curplr->page_lines > 0 && curplr->mail_paging == 0) {
    flush_output(unum);
    prfmsg(PAUSE1);
#ifdef GCWINNT
    flush_output(unum);
    return;
#endif
  } else {
    switch (curplr->prompt_msg) {
      case FORPRMT:
        /* forest prompt: a warning when the player has a horse,
           then hit points, strength and so on as text */
        if (chan_a->horse != 0) {
          prfmsg(FORHORSE);
        }
        /* the figures of the forest prompt, as text with commas */
        figure = chan_a->gems;
        strcpy(num_a, format_with_commas(figure));
        figure = chan_a->hit_points;
        strcpy(num_b, format_with_commas(figure));
        figure = chan_a->max_hit_points;
        strcpy(num_c, format_with_commas(figure));
        figure = chan_a->forest_fights;
        strcpy(num_d, format_with_commas(figure));
        figure = chan_a->player_fights;
        strcpy(num_e, format_with_commas(figure));
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        flush_output(unum);
        prfmsg(FORPRMT, num_b, num_c, num_d, txt_a, num_a,
               colour_to_ansi_buf1(lordlist[curplr->acct].name));
        break;
      case BANKPRMT:
        /* bank prompts: gold in hand, gold in the bank, name */
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        figure = chan_a->bank_gold;
        strcpy(txt_c, format_with_commas(figure));
        flush_output(unum);
        prfmsg(BANKPRMT, txt_a, txt_c, colour_to_ansi_buf1(curplr->name));
        break;
      case BANKTRAN:
        /* the same two figures for the transfer prompt */
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        figure = chan_a->bank_gold;
        strcpy(txt_c, format_with_commas(figure));
        flush_output(unum);
        prfmsg(BANKTRAN, txt_a, txt_c, colour_to_ansi_buf1(curplr->name));
        break;
      case GEMS:
        /* half the gems, as text */
        figure = chan_a->gems / 2;
        strcpy(txt_a, format_with_commas(figure));
        prfmsg(GEMS, txt_a);
        break;
      case BANKWITH:
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        figure = chan_a->bank_gold;
        strcpy(txt_c, format_with_commas(figure));
        flush_output(unum);
        prfmsg(BANKWITH, txt_a, txt_c, colour_to_ansi_buf1(curplr->name));
        break;
      case ANSWER:
        /* "him" or "her" for the player talked to */
        flush_output(unum);
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pronoun, "him");
        } else {
          strcpy(pronoun, "her");
        }
        prfmsg(ANSWER, pronoun);
        flush_output(unum);
        break;
      case QUOTE:
        /* "he" or "she" for the player talked to */
        flush_output(unum);
        /* he or she, for the quoted question */
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pronoun, "he");
        } else {
          strcpy(pronoun, "she");
        }
        prfmsg(QUOTE, pronoun);
        flush_output(unum);
        break;
      /* the gold in hand and in the bank */
      case BANKHOW:
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        figure = chan_a->bank_gold;
        strcpy(txt_c, format_with_commas(figure));
        flush_output(unum);
        prfmsg(BANKHOW, txt_a, txt_c, colour_to_ansi_buf1(curplr->name));
        break;
      case MYSPMT:
        /* a one-byte figure (unsigned) of the record */
        figure = (unsigned char)chan_a->mystic_uses;
        strcpy(txt_a, format_with_commas(figure));
        prfmsg(MYSPMT, txt_a);
        break;
      case SYSOPG:
        /* sysop's game figures screen: the long figures of the
           configuration record as text */
        /* the sysop settings, as text */
        strcpy(txt_h, l2as(lordcfg.last_maint_day));
        strcpy(small_txt, l2as(lordcfg.inactive_days));
        strcpy(txt_e, l2as((long)lordcfg.max_players));
        strcpy(txt_c, l2as((long)lordcfg.ad_days));
        strcpy(num_a, l2as(lordcfg.reg_code));
        strcpy(txt_g, l2as((long)lordcfg.credit_rate));
        strcpy(txt_d, l2as(lordcfg.tourney_days));
        strcpy(txt_a, l2as(lordcfg.transfer_limit));
        strcpy(txt_b, format_with_commas(lordcfg.transfers_per_day));
        /* a flag shown as TRUE or FALSE */
        if (lordcfg.busy_out) {
          strcpy(line, "TRUE");
        } else {
          strcpy(line, "FALSE");
        }
#ifdef GCWINNT
        prfmsg(SYSOPG, txt_h, l2as((long)lordcfg.game_days),
#else
        prfmsg(SYSOPG, txt_h, l2as((long)(unsigned)lordcfg.game_days),
#endif
               l2as(lordcfg.forest_per_day), l2as(lordcfg.player_per_day),
               small_txt, txt_e, txt_c, txt_d,
               colour_to_ansi_buf1(lordcfg.tourney_prize), txt_b, txt_a, line);
        break;
      case SYSOPK:
        /* sysop's key screen */
        strcpy(txt_g, l2as((long)lordcfg.credit_rate));
        prfmsg(SYSOPK, lordcfg.sysop_key, txt_g, lordcfg.free_key,
               lordcfg.banned_key, lordcfg.crippled_key,
               l2as((long)lordcfg.crippled_level), l2as((long)lordcfg.kid_age));
        break;
      case NOTYET:
        /* hit points, gold in the bank, then the player's text
           line closed with a colour reset and made ANSI */
        figure = chan_a->hit_points;
        strcpy(txt_f, format_with_commas(figure));
        figure = curplr->foe_hp;
        strcpy(txt_e, format_with_commas(figure));
        strcpy(line, curplr->foe_name);
        strcat(line, "`2");
        strcpy(line, colour_to_ansi_buf1(line));
        prfmsg(NOTYET, txt_f, line, txt_e);
        break;
      case ROMPMT:
        /* the other player's name with a colour reset */
        strcpy(line, lordlist[curplr->mail_acct].name);
        strcat(line, "`2");
        strcpy(line, colour_to_ansi_buf1(line));
        prfmsg(ROMPMT, line);
        break;
      case SYSOPMO:
        /* sysop's text options: each text, or NONE when empty,
           and two Yes/No switches */
        /* five texts, shown as NONE when empty */
        if (strlen(lordcfg.strip_word_1) < 1) {
          strcpy(txt_a, "NONE");
        } else {
          strcpy(txt_a, lordcfg.strip_word_1);
        }
        if (strlen(lordcfg.strip_word_2) < 1) {
          strcpy(txt_b, "NONE");
        } else {
          strcpy(txt_b, lordcfg.strip_word_2);
        }
        if (strlen(lordcfg.strip_word_3) < 1) {
          strcpy(txt_c, "NONE");
        } else {
          strcpy(txt_c, lordcfg.strip_word_3);
        }
        if (strlen(lordcfg.strip_word_4) < 1) {
          strcpy(txt_d, "NONE");
        } else {
          strcpy(txt_d, lordcfg.strip_word_4);
        }
        if (strlen(lordcfg.strip_word_5) < 1) {
          strcpy(txt_e, "NONE");
        } else {
          strcpy(txt_e, lordcfg.strip_word_5);
        }
        /* two flags, shown as Yes or No */
        if (lordcfg.swear_public) {
          strcpy(txt_f, "Yes");
        } else {
          strcpy(txt_f, "No");
        }
        if (lordcfg.swear_mail) {
          strcpy(txt_g, "Yes");
        } else {
          strcpy(txt_g, "No");
        }
        prfmsg(SYSOPMO, txt_a, txt_b, txt_c, txt_d, txt_e, txt_f, txt_g);
        break;
      case ATTACK:
        /* the name of the player being attacked */
        prfmsg(ATTACK, colour_to_ansi_buf1(lordlist[curplr->acct_b].name));
        break;
      case ATTACKI:
        prfmsg(ATTACKI, colour_to_ansi_buf1(lordlist[curplr->acct_b].name));
        break;
      case KABPMT:
        /* gold in hand, as text */
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        prfmsg(KABPMT, txt_a);
        break;
      case EVE8P2:
        /* a figure of the player record */
        figure = curplr->guess_count;
        strcpy(txt_a, format_with_commas(figure));
        prfmsg(EVE8P2, txt_a);
        break;
      case ABBPMT:
        figure = chan_a->gold;
        strcpy(txt_a, format_with_commas(figure));
        prfmsg(ABBPMT, txt_a);
        break;
      case TALKCONF:
        /* the text at the start of the player record */
        prfmsg(TALKCONF, colour_to_ansi_buf1(curplr->typed_text));
        break;
      case TALKB:
        /* a price from the level: level squared times 800 times
           half the level */
#ifdef GCWINNT
        {
          int amount;
          amount = chan_a->level * chan_a->level;
          amount = 800L * amount;
          amount = amount * (chan_a->level / 2);
          product = amount;
        }
#else
        product = chan_a->level * chan_a->level;
        product = product * 800L;
        product = product * (chan_a->level / 2);
#endif
        strcpy(txt_a, format_with_commas(product));
        prfmsg(TALKB, txt_a);
        break;
      case INTROPRM:
        prfmsg(INTROPRM);
        break;
      default:
        /* any other prompt: shown with the player's name */
        flush_output(unum);
        prfmsg(curplr->prompt_msg, colour_to_ansi_buf1(curplr->name));
        flush_output(unum);
    }
  }
  flush_output(unum);
}

#ifdef GCWINNT
/*
Hot-key menu reader of the game.  Every screen of the game is a substate
of the user (usrptr->substt); this routine is called when a screen is
entered (16 callers), and it makes the player record ready for it.  For
the user's current substate it
  * copies the list of keys the screen accepts into the player record
    (+0x192; letters and digits, "Q" and "X" to leave, "YN" or "NY" for
    a yes/no question), and
  * sets the number of the prompt message the screen shows (+0x235, read
    back by the text macro expander 2:D645, which re-shows the prompt),
    and for some screens
  * sets +0x3BC to 1 or 2 (the kind of input the screen takes),
    or calls btumil (screen ROMFIN, mask 0x3C).
A substate that is not listed leaves the record as it was.  Special cases:
  * state 0x16E takes prompt 0x171 when the player's account number
    (+0x22D) equals bard_mate, otherwise 0x170; EVE8 takes 0x133
    instead of 0x131 when +0x27B is 99.
  * FOREST gives a longer key list to a player above level 11.
  * OTHER lists the keys "1", "2", ... up to igm_count.
  * END and PAUSE (substates 0xDA and 0x2E) and the substates 2000, 5000
    and 7000 share one key list, a space and the letters (the original
    string ends "UVWXWZ", with a second W where Y would be).
  * BARPMT and BAR2PMT (0xA7, 0xA5) share one arm; GEMS (0x91) has no
    keys.
The shared arms are entered with goto, as the original's code is laid out.
*/
#else
/*
Hot-key menu reader of the game.  Every screen of the game is a substate
of the user (usrptr->substt); this routine is called when a screen is
entered (16 callers), and it makes the player record ready for it.  For
the user's current substate it
  * copies the list of keys the screen accepts into the player record
    (+0x192; letters and digits, "Q" and "X" to leave, "YN" or "NY" for
    a yes/no question), and
  * sets the number of the prompt message the screen shows (+0x235, read
    back by the text macro expander 2:D645, which re-shows the prompt),
    and for some screens
  * sets +0x3BC to 1 or 2 (the kind of input the screen takes),
    or calls btumil (screen ROMFIN, mask 0x3C).
A substate that is not listed leaves the record as it was.  Special cases:
  * state 0x16E takes prompt 0x171 when the player's account number
    (+0x22D) equals bard_mate, otherwise 0x170; EVE8 takes 0x133
    instead of 0x131 when +0x27B is 99.
  * FOREST gives a longer key list to a player above level 11.
  * OTHER lists the keys "1", "2", ... up to igm_count.
  * END and PAUSE (substates 0xDA and 0x2E) and the substates 2000, 5000
    and 7000 share one key list, a space and the letters (the original
    string ends "UVWXWZ", with a second W where Y would be).
  * BARPMT and BAR2PMT (0xA7, 0xA5) share one arm; GEMS (0x91) has no
    keys.
The shared arms are entered with goto, as the original's code is laid out.
*/
#endif
/* Hot-key menu reader of the game. */
void set_menu_keys_for_state(void) {
  char digits[100]; /* digits of the formatted number */
  int i;

  if (usrptr->substt == 283) {
    /* screen RTSINTRO: keys "EJQXLIDSUP"; prompt INTROPRM */
    strcpy(curplr->menu_keys, "EJQXLIDSUP");
    curplr->prompt_msg = 287;
  } else if (usrptr->substt == 238) {
    /* screen FIGHTPMT: keys "ARMDTSYVP"; prompt FIGHTPMT */
    strcpy(curplr->menu_keys, "ARMDTSYVP");
    curplr->prompt_msg = 238;
  } else if (usrptr->substt == 230) {
    /* screen NOTYET: keys "AYVP"; prompt NOTYET */
    strcpy(curplr->menu_keys, "AYVP");
    curplr->prompt_msg = 230;
  } else if (usrptr->substt == 210) {
    /* screen FOREST: keys "RSVLHQTBJ" or "RLVHQTBJ"; prompt FORPRMT */
    curplr->input_mode = 1;
    if (chan_a->level > 11) {
      strcpy(curplr->menu_keys, "RSVLHQTBJ");
    } else {
      strcpy(curplr->menu_keys, "RLVHQTBJ");
    }
    curplr->prompt_msg = 213;
  } else if (usrptr->substt == 62) {
    /* screen HEALPMT: keys "RCH3"; prompt HEALPMT */
    curplr->prompt_msg = 62;
    strcpy(curplr->menu_keys, "RCH3");
  } else if (usrptr->substt == 282) {
    /* screen TOWNSQ: keys " QHMWODXE1ACKGTLYVFPISU"; prompt COMMAND */
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, " QHMWODXE1ACKGTLYVFPISU");
    curplr->prompt_msg = 44;
  } else if (usrptr->substt == 207) {
    /* screen INNM: keys "QRJDGHVFPTC"; prompt INNPRMT */
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "QRJDGHVFPTC");
    curplr->prompt_msg = 209;
  } else if (usrptr->substt == 59) {
    /* screen SLAUT: keys "RQSLWEV"; prompt SLAUTP */
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "RQSLWEV");
    curplr->prompt_msg = 60;
  } else if (usrptr->substt == 154) {
    /* screen INNFIGHT: keys "LRQS"; prompt INNFPMT */
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "LRQS");
    curplr->prompt_msg = 155;
  } else if (usrptr->substt == 20) {
    /* screen LOGPRMT: keys "CQTY"; prompt LOGPRMT */
    strcpy(curplr->menu_keys, "CQTY");
    curplr->prompt_msg = 20;
  } else if (usrptr->substt == 117) {
    /* screen JABBER: keys "QJHWEP1LVFP"; prompt JABPRMT */
    curplr->input_mode = 2;
    strcpy(curplr->menu_keys, "QJHWEP1LVFP");
    curplr->prompt_msg = 118;
  } else if (usrptr->substt == 68) {
    /* screen BANK: keys "RQTDW"; prompt BANKPRMT */
    strcpy(curplr->menu_keys, "RQTDW");
    curplr->prompt_msg = 71;
  } else if (usrptr->substt == 143) {
    /* screen TALK: keys "RQVGBCSD"; prompt TALKPMT */
    strcpy(curplr->menu_keys, "RQVGBCSD");
    curplr->prompt_msg = 144;
  } else if (usrptr->substt == 232) {
    /* screen PRESSF: keys "YN"; prompt PRESSF */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 232;
  } else if (usrptr->substt == 112) {
    /* screen MAKEANN: keys "YN"; prompt MAKEANN */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 112;
  } else if (usrptr->substt == 229) {
    /* screen ATTACK: keys "YN"; prompt ATTACK */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 229;
  } else if (usrptr->substt == 156) {
    /* screen ATTACKI: keys "YN"; prompt ATTACKI */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 156;
  } else if (usrptr->substt == 114) {
    /* screen ANSWER: keys "YN"; prompt ANSWER */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 114;
  } else if (usrptr->substt == 231) {
    /* screen PRESS: keys "NY"; prompt PRESS */
    strcpy(curplr->menu_keys, "NY");
    curplr->prompt_msg = 231;
  } else if (usrptr->substt == 98) {
    /* state 0x62: keys "RQBSYV"; prompt message 0x63 */
    strcpy(curplr->menu_keys, "RQBSYV");
    curplr->prompt_msg = 99;
  } else if (usrptr->substt == 105) {
    /* state 0x69: keys "RQBSYV"; prompt message 0x6A */
    strcpy(curplr->menu_keys, "RQBSYV");
    curplr->prompt_msg = 106;
  } else if (usrptr->substt == 258) {
    /* screen SYSOPU: keys "QTX12"; prompt SYSOPU */
    strcpy(curplr->menu_keys, "QTX12");
    curplr->prompt_msg = 258;
  } else if (usrptr->substt == 136) {
    /* screen ROOM: keys "YN"; prompt ROOMPMT */
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 137;
  } else if (usrptr->substt == 233) {
    /* screen PRESSE: keys "HSMCE"; prompt PRESPRMT */
    strcpy(curplr->menu_keys, "HSMCE");
    curplr->prompt_msg = 235;
  } else if (usrptr->substt == 168) {
    /* state 0xA8: keys "RQAV"; prompt message 0xA9 */
    strcpy(curplr->menu_keys, "RQAV");
    curplr->prompt_msg = 169;
  } else if (usrptr->substt == 150) {
    /* screen NAME: keys "NY"; prompt NAME */
    strcpy(curplr->menu_keys, "NY");
    curplr->prompt_msg = 150;
  } else if (usrptr->substt == 152) {
    /* screen TALKNAME: prompt GETNAM */
    curplr->input_mode = 2;
    curplr->prompt_msg = 36;
  } else if (usrptr->substt == 250) {
    /* screen DRAGON: keys "RA"; prompt DRAGPMT */
    strcpy(curplr->menu_keys, "RA");
    curplr->prompt_msg = 251;
  } else if (usrptr->substt == 151) {
    /* screen TALKCONF: keys "YN"; prompt CONFNAM */
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 39;
  } else if (usrptr->substt == 153) {
    /* screen TALKB: keys "NY"; prompt TALKB */
    curplr->prompt_msg = 153;
    strcpy(curplr->menu_keys, "NY");
  } else if (usrptr->substt == 113) {
    /* screen MESINPUT: prompt MESINPUT */
    curplr->input_mode = 2;
    curplr->prompt_msg = 113;
  } else if (usrptr->substt == 0xFF) {
    /* screen SYSOPG: keys "QXABCDEGHILMNOR12S"; prompt SYSOPG */
    curplr->prompt_msg = 0xFF;
    strcpy(curplr->menu_keys, "QXABCDEGHILMNOR12S");
  } else if (usrptr->substt == 256) {
    /* screen SYSOPMO: keys "QX12345AB"; prompt SYSOPMO */
    curplr->prompt_msg = 256;
    strcpy(curplr->menu_keys, "QX12345AB");
  } else if (usrptr->substt == 257) {
    /* screen SYSOPK: keys "QXABCDEFG"; prompt SYSOPK */
    curplr->prompt_msg = 257;
    strcpy(curplr->menu_keys, "QXABCDEFG");
  } else if (usrptr->substt == 212) {
    /* screen MYSPMT: keys "QPDHLSM"; prompt MYSPMT */
    curplr->prompt_msg = 212;
    strcpy(curplr->menu_keys, "QPDHLSM");
  } else if (usrptr->substt == 82) {
    /* screen ROMFIN: prompt ROMFIN */
    curplr->prompt_msg = 82;
    curplr->input_mode = 2;
    btumil(usrnum, 60);
  } else if (usrptr->substt == 315) {
    /* state 0x13B: keys "NWKPSGCM"; prompt message 0x13C */
    curplr->prompt_msg = 316;
    strcpy(curplr->menu_keys, "NWKPSGCM");
  } else if (usrptr->substt == 366) {
    /* state 0x16E: keys "RQAF"; prompt message 0x170 or 0x171 */
    if (curplr->acct == bard_mate) {
      curplr->prompt_msg = 369;
    } else {
      curplr->prompt_msg = 368;
    }
    strcpy(curplr->menu_keys, "RQAF");
  } else if (usrptr->substt == 341) {
    /* the bard's flirt menu message: keys "NWFDAKCM"; own prompt */
    curplr->prompt_msg = 342;
    strcpy(curplr->menu_keys, "NWFDAKCM");
  } else if (usrptr->substt == 269) {
    /* screen CHANCE: keys "RQCTLP"; prompt CHANPMT */
    curplr->prompt_msg = 273;
    strcpy(curplr->menu_keys, "RQCTLP");
  } else if (usrptr->substt == 293) {
    /* screen EVE5: keys "YN"; prompt EVE5P */
    curplr->prompt_msg = 294;
    strcpy(curplr->menu_keys, "YN");
  } else if (usrptr->substt == 295) {
    /* screen EVE6: keys "AT"; prompt EVE6P */
    curplr->prompt_msg = 296;
    strcpy(curplr->menu_keys, "AT");
  } else if (usrptr->substt == 298) {
    /* screen EVE7: keys "12"; prompt EVE7P */
    curplr->prompt_msg = 299;
    strcpy(curplr->menu_keys, "12");
  } else if (usrptr->substt == 304) {
    /* screen EVE8: keys "KBL"; prompt EVE8P2 */
    curplr->prompt_msg = 305;
    if (curplr->state == 99) {
      curplr->prompt_msg = 307;
    }
    strcpy(curplr->menu_keys, "KBL");
  } else if (usrptr->substt == 308) {
    /* screen EVE9: keys "GSM"; prompt EVE9P */
    curplr->prompt_msg = 309;
    strcpy(curplr->menu_keys, "GSM");
  } else if (usrptr->substt == 218) {
    /* screen END: a space and A to Z */
    curplr->prompt_msg = 46;
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXWZ");
  } else if (usrptr->substt == 46) {
    /* screen PAUSE: a space and A to Z */
    curplr->prompt_msg = 46;
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXWZ");
  } else if (usrptr->substt == 146) {
    /* screen WISH: keys "HSV"; prompt WISH */
    curplr->prompt_msg = 146;
    strcpy(curplr->menu_keys, "HSV");
  } else if (usrptr->substt == 83) {
    /* screen MROM: keys "QHSV"; prompt MROM */
    curplr->prompt_msg = 83;
    strcpy(curplr->menu_keys, "QHSV");
  } else if (usrptr->substt == 253) {
    /* screen OTHER: keys "QRV"; prompt OTHER */
    curplr->prompt_msg = 253;
    strcpy(curplr->menu_keys, "QRV");
    /* add the keys "1", "2", ... one for each entry of the list */
    for (i = 1; curplr->igm_count >= i; i++) {
      append_character(curplr->menu_keys, *itoa(i, digits, 10));
    }
  } else if (usrptr->substt == 267) {
    /* screen CLOAK: keys "RQCTEVG"; prompt CLOAKPMT */
    curplr->prompt_msg = 268;
    strcpy(curplr->menu_keys, "RQCTEVG");
  } else if (usrptr->substt == 76) {
    /* screen ROMANCE: keys "NFABIP"; prompt ROMANCE */
    curplr->prompt_msg = 76;
    strcpy(curplr->menu_keys, "NFABIP");
  } else if (usrptr->substt == 92) {
    /* screen MARW: keys "AB"; prompt MARWPMT */
    curplr->prompt_msg = 96;
    strcpy(curplr->menu_keys, "AB");
  } else if (usrptr->substt == 263) {
    /* screen GAMBLE: keys "AB"; prompt GAMPMT */
    curplr->prompt_msg = 264;
    strcpy(curplr->menu_keys, "AB");
  } else if (usrptr->substt == 145) {
    /* screen GEMS: no keys, no prompt change */
  } else if ((usrptr->substt == 5000) | (usrptr->substt == 7000) |
             (usrptr->substt == 2000)) {
    /* screens 5000, 7000 and 2000: a space and A to Z; the END and
       PAUSE arms above hold the same pair and BC merges the copies */
    curplr->prompt_msg = 46;
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXWZ");
  } else if (usrptr->substt == 167) {
    /* screen BARPMT: the same keys and prompt as BAR2PMT below */
    curplr->prompt_msg = 167;
    strcpy(curplr->menu_keys, "CA");
  } else if (usrptr->substt == 252) {
    /* screen IMAN: keys "Q"; prompt IMAN */
    curplr->prompt_msg = 252;
    curplr->input_mode = 2;
    strcpy(curplr->menu_keys, "Q");
  } else if (usrptr->substt == 272) {
    /* screen GETINT2: keys "KDL"; prompt CONFINT */
    curplr->prompt_msg = 42;
    strcpy(curplr->menu_keys, "KDL");
  } else if (usrptr->substt == 165) {
    /* screen BAR2PMT: keys "CA"; prompt BARPMT (0xA7) */
    curplr->prompt_msg = 167;
    strcpy(curplr->menu_keys, "CA");
  }
}

#ifdef GCWINNT
/*
Screen dispatcher of the game, the last function of the main object.  Every
screen of the game is a substate of the user (usrptr->substt); this routine
runs the input handler that belongs to the user's current substate.  The
substates are tested one after another in the order below, and the
handler that matches is called once.  For the handlers that return a
value (most of them) the result is kept and returned at the end; the
handlers of the substates 0x15, 0x16, 0x17, 0x18, 0x1A, 0x4C, 0x52, 0x53,
0x5C, 0xA5, 0x107, 0x10B, 0x125, 0x127, 0x12A, 0x130 and 0x134 are
called without keeping a result.  The substate 0x18 is tested twice
(the first test jumps into the second one's body, as the original's
code is laid out).  The result is not set when no substate matches.

Substate 0x7D00 is not a screen: it resets the user to the Other Places
menu.  It sets the substate to 0xFD, resets the input mode (btuche, btuchi
with the keystroke filter filter_keystroke, btucli, btuclc, btucls and
btutru with the value 0x20), sets the two flags +0x3BA and +0x3BC of the
player record to 1, reads the player's record from
RTSLORD\PLAYER.DAT into the current channel, makes the hot-key list for
the new substate (set_menu_keys_for_state) and shows the Other Places
menu.  This test runs after the dispatch, so a handler can set the
substate to 0x7D00 and have it take effect at once.
*/
#else
/*
Screen dispatcher of the game, the last function of the main object.  Every
screen of the game is a substate of the user (usrptr->substt); this routine
runs the input handler that belongs to the user's current substate.  The
substates are tested one after another in the order below, and the
handler that matches is called once.  For the handlers that return a
value (most of them) the result is kept and returned at the end; the
handlers of the substates 0x15, 0x16, 0x17, 0x18, 0x1A, 0x4C, 0x52, 0x53,
0x5C, 0xA5, 0x107, 0x10B, 0x125, 0x127, 0x12A, 0x130 and 0x134 are
called without keeping a result.  The substate 0x18 is tested twice
(the first test jumps into the second one's body, as the original's
code is laid out).  The result is not set when no substate matches.

Substate 0x7D00 is not a screen: it resets the user to the Other Places
menu.  It sets the substate to 0xFD, resets the input mode (btuche, btuchi
with the keystroke filter filter_keystroke, btucli, btuclc, btucls and
btutru with the value 0x20), sets the two flags +0x3BA and +0x3BC of the
player record to 1, reads the player's record from
RTSLORD\PLAYER.DAT into the current channel, makes the hot-key list for
the new substate (set_menu_keys_for_state) and shows the Other Places
menu.  This test runs after the dispatch, so a handler can set the
substate to 0x7D00 and have it take effect at once.
*/
#endif
/* Screen dispatcher of the game, the last function of the main object. */
STATIC int dispatch_screen_by_state(void) {
  int ret; /* status returned by the selected screen handler */
  char path[80]; /* pathname used for the file operation */

  /* the screens, in the order of the original's tests */
  if (usrptr->substt == 283) {
    ret = intro_menu_command();
  } else if (usrptr->substt == 36) {
    ret = new_player_name_entry();
  } else if (usrptr->substt == 282) {
    ret = main_menu_command();
  }
  /* substate 0x1F: join_game_question */
  else if (usrptr->substt == 31) {
    ret = join_game_question();
  } else if (usrptr->substt == 39) {
    ret = confirm_new_character();
  } else if (usrptr->substt == 40) {
    ret = ask_player_sex();
  }
  /* substate 0x29: choose_childhood_class */
  else if (usrptr->substt == 41) {
    ret = choose_childhood_class();
  } else if (usrptr->substt == 272) {
    ret = chance_pick_career();
  } else if (usrptr->substt == 46) {
    ret = resume_saved_state();
  }
  /* substate 0xD2: town_square_extra_commands */
  else if (usrptr->substt == 210) {
    ret = town_square_extra_commands();
  } else if (usrptr->substt == 21) {
    show_warrior_list();
  } else if (usrptr->substt == 49) {
    ret = quit_to_fields_answer();
  }
  /* substate 0xF9: sysop_editor_menu */
  else if (usrptr->substt == 249) {
    ret = sysop_editor_menu();
  } else if (usrptr->substt == 259) {
    ret = sysop_player_editor();
  } else if (usrptr->substt == 238) {
    ret = fight_round_key_command();
  }
  /* substate 0x3E: healer_menu */
  else if (usrptr->substt == 62) {
    ret = healer_menu();
  } else if (usrptr->substt == 0xFF) {
    ret = sysop_config_editor();
  } else if (usrptr->substt == 207) {
    ret = inn_menu();
  }
  /* substate 0x75: jabber_room_command */
  else if (usrptr->substt == 117) {
    ret = jabber_room_command();
  } else if (usrptr->substt == 20) {
    ret = daily_log_screens();
  } else if (usrptr->substt == 68) {
    ret = bank_menu();
  }
  /* substate 0x70: ask_make_announcement */
  else if (usrptr->substt == 112) {
    ret = ask_make_announcement();
  } else if (usrptr->substt == 113) {
    ret = message_text_input();
  } else if (usrptr->substt == 59) {
    ret = slaughter_menu_command();
  }
  /* substate 0xE5: jabber_attack_answer */
  else if (usrptr->substt == 229) {
    ret = jabber_attack_answer();
  } else if (usrptr->substt == 231) {
    ret = press_statement_entry();
  } else if (usrptr->substt == 233) {
    ret = build_press_statement();
  }
  /* substate 0xE8: confirm_press_statement */
  else if (usrptr->substt == 232) {
    ret = confirm_press_statement();
  } else if (usrptr->substt == 230) {
    ret = turn_notice();
  } else if (usrptr->substt == 167) {
    ret = bar_wisdom_wall();
  }
  /* substate 0xA8: training_master_hall */
  else if (usrptr->substt == 168) {
    ret = training_master_hall();
  } else if (usrptr->substt == 98) {
    ret = armour_shop();
  } else if (usrptr->substt == 105) {
    ret = weapon_shop();
  }
  /* substate 0x102: sysop_cleanup_menu */
  else if (usrptr->substt == 258) {
    ret = sysop_cleanup_menu();
  } else if (usrptr->substt == 136) {
    ret = rent_room_at_inn();
  } else if (usrptr->substt == 143) {
    ret = tavern_talk_menu();
  }
  /* substate 0x96: pay_for_name_change */
  else if (usrptr->substt == 150) {
    ret = pay_for_name_change();
  } else if (usrptr->substt == 152) {
    ret = ask_new_game_name();
  } else if (usrptr->substt == 151) {
    ret = confirm_name_change();
  }
  /* substate 0x99: inn_creep_upstairs_offer */
  else if (usrptr->substt == 153) {
    ret = inn_creep_upstairs_offer();
  } else if (usrptr->substt == 154) {
    ret = inn_look_for_warrior();
  } else if (usrptr->substt == 156) {
    ret = confirm_inn_attack();
  }
  /* substate 0xFA: red_dragon_lair_menu */
  else if (usrptr->substt == 250) {
    ret = red_dragon_lair_menu();
  } else if (usrptr->substt == 212) {
    ret = mystical_skills_menu();
  } else if (usrptr->substt == 315) {
    ret = violet_flirt_menu();
  }
  /* substate 0x16E: bard_menu */
  else if (usrptr->substt == 366) {
    ret = bard_menu();
  } else if (usrptr->substt == 341) {
    ret = bard_flirt_menu();
  } else if (usrptr->substt == 256) {
    ret = sysop_swear_editor();
  }
  /* substate 0xFC: igm_manager_command */
  else if (usrptr->substt == 252) {
    ret = igm_manager_command();
  } else if (usrptr->substt == 257) {
    ret = sysop_keys_editor();
  } else if (usrptr->substt == 269) {
    ret = talk_with_chance();
  }
  /* substate 0xDA: ending_story_pages */
  else if (usrptr->substt == 218) {
    ret = ending_story_pages();
  } else if (usrptr->substt == 145) {
    ret = ask_gems_for_brew();
  } else if (usrptr->substt == 146) {
    ret = brew_menu();
  }
  /* substate 0x18: jump to the 0x18 handler */
  else if (usrptr->substt == 24) {
#ifdef GCWINNT
    show_heroes_list();
#else
    goto state_18;
#endif
  } else if (usrptr->substt == 293) {
    old_man_inn_event();
  } else if (usrptr->substt == 295) {
    fairy_glade_blessing();
  }
  /* substate 0x12A: death_knight_court_event */
  else if (usrptr->substt == 298) {
    death_knight_court_event();
  } else if (usrptr->substt == 304) {
    old_man_number_test();
  } else if (usrptr->substt == 308) {
    thieves_guild_entrance();
  }
  /* substate 0x4C: romance_action_menu */
  else if (usrptr->substt == 76) {
    romance_action_menu();
  } else if (usrptr->substt == 165) {
    bar_conversation();
  } else if (usrptr->substt == 82) {
    send_romantic_mail();
  }
  /* substate 0x53: answer_romantic_mail */
  else if (usrptr->substt == 83) {
    answer_romantic_mail();
  } else if (usrptr->substt == 267) {
    darkcloak_tavern();
  } else if (usrptr->substt == 263) {
    gamble_with_old_man();
  }
  /* substate 0x5C: marriage_bedroom_scene */
  else if (usrptr->substt == 92) {
    marriage_bedroom_scene();
  } else if (usrptr->substt == 22) {
    show_field_people_list();
  } else if (usrptr->substt == 24) {
#ifdef GCWINNT

#else
  state_18:
#endif
    show_heroes_list();
  }
  /* substate 0x17: show_inn_people_list */
  else if (usrptr->substt == 23) {
    show_inn_people_list();
  } else if (usrptr->substt == 26) {
    show_old_mans_rankings();
  } else if (usrptr->substt == 253) {
    ret = other_places_command();
  }
  /* substate 0x1388: clear_and_show_menu */
  else if (usrptr->substt == 5000) {
    ret = clear_and_show_menu();
  } else if (usrptr->substt == 7000) {
    ret = start_jabber_challenge();
  } else if (usrptr->substt == 2000) {
    ret = daily_entry_to_realm();
  }

  /* substate 0x7D00: back to the Other Places menu (see above) */
  if (usrptr->substt == 32000) {
    usrptr->substt = 253;
    btuche(usrnum, 0);
    btuchi(usrnum, filter_keystroke);
    btucli(usrnum);
    btuclc(usrnum);
    btucls(usrnum);
#ifndef GCWINNT
    btutru(usrnum, 32);
#endif
    curplr->draw_screen = 1;
    curplr->input_mode = 1;
#ifdef GCWINNT
    /* the file name is "RTSLORD" plus an empty string */
    sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
    read_record_from_file((char *)chan_a, path, curplr->acct);
#else
    /* the file name is "RTSLORD" plus the game number */
    sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
    read_record_from_file((char*)chan_a, path, curplr->acct);
#endif
    set_menu_keys_for_state();
    other_places_command();
  }
  return (ret);
}
