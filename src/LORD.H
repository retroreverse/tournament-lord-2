#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   LORD.H                                                                *
 *                                                                         *
 *   Shared declarations of the three objects of RTSLORD2.DLL (T-LORD 2    *
 *   for Worldgroup NT): the record layouts, the variables that            *
 *   RTSLORD2.C and RTSLORD3.C share with RTSLORD.C, and the prototypes    *
 *   of every function that is called from another file.                   *
 *                                                                         *
 *   The field names come from the way each field is used, and for the     *
 *   fields of struct chan that no code reads from the author's own        *
 *   PLAYER.DAT layout (RTSGEM.C).  A field called unused_ is never read;  *
 *   its comment says what is known.  The prototypes give the argument     *
 *   counts and types the calls need.                                      *
 *                                                                         *
 *   Include order: "gcomm.h", "majorbbs.h", "LORD.H", "RTSLORD.H".        *
 *                                                                         *
 **************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   LORD.H                                                                *
 *                                                                         *
 *   Shared declarations of the three objects of RTSLORD2.DLL, the door    *
 *   game for The Major BBS: the record layouts, the variables that        *
 *   RTSLORD2.C and RTSLORD3.C share with RTSLORD.C, and the prototypes    *
 *   of every function that is called from another file.                   *
 *                                                                         *
 *   The field names come from the way each field is used, and for the     *
 *   fields of struct chan that no code reads from the author's own        *
 *   PLAYER.DAT layout (RTSGEM.C).  A field called unused_ is never read;  *
 *   its comment says what is known.  The prototypes give the argument     *
 *   counts and types the calls need.                                      *
 *                                                                         *
 *   Include order: "gcomm.h", "majorbbs.h", "lord.h", "rtslord.h".        *
 *                                                                         *
 **************************************************************************/
#endif

#ifdef GCWINNT
#ifndef LORD_H
#define LORD_H

/* GCOMM.H defines END as a key code; RTSLORD.H uses END as a message number */
#undef END

/* NT +offset comments below are BCC32 -a4 offsets. DOS offsets and sizes
   in inherited prose describe the original packed records, not this ABI. */

/*--- which game this is ----------------------------------------------------*/

/* The second game on the same system: this suffix goes into the "%s" of
   every "RTSLORD%s" path and greeting, so the game keeps its files in the
   directory RTSLORD2 and reads RTSLORD2.MDF and rtslord2.mcv.  The first
   game (RTSLORD.DLL) has "" here. */
#define LORD_INSTANCE "2"

/* The first game also accepts the 4-node license; the second one does not. */
#define FOUR_NODE_LICENSE 0

/*--- records --------------------------------------------------------------*/

/*
One 3-byte entry of the four tables of 400 entries at ds5:0050, 0500,
09B0 and 0E60: a word (0xFFFF when free) and a flag byte.
*/
struct slot3 {    /* NT size 4; DOS size 3 */
  short list_idx; /* NT +0x000; DOS +0x000  list index ranked here, -1 free */
  char used;      /* NT +0x002; DOS +0x002  1 once the entry was picked */
};

/*
The record of one player (0x4B0 bytes); ptrblok(plrblock,n) hands out
one per channel, and curplr and othplr point at the current one and
another.  The fields are named from the way the code uses them; the gaps
and the fields nothing reads are called unused_.  Three words are reused
by unrelated screens and have an alias for each use after the record.
*/
struct plyr {               /* NT size 1208; DOS size 1200 */
  short unused_0x000;       /* NT +0x000; DOS +0x000  cleared at logon, never read */
  char typed_text[400];     /* NT +0x002; DOS +0x002  last line typed, no colours */
  char menu_keys[30];       /* NT +0x192; DOS +0x192  letters the menu accepts  */
  char saved_keys[30];      /* NT +0x1B0; DOS +0x1B0  menu_keys saved over a pause */
  char name[21];            /* NT +0x1CE; DOS +0x1CE  game name, C string       */
  char page_file[30];       /* NT +0x1E3; DOS +0x1E3  text file being paged     */
  char work_file[30];       /* NT +0x201; DOS +0x201  file name of the typed message */
  short page_lines;         /* NT +0x220; DOS +0x21F  lines of page_file already shown */
  short question_lines;     /* NT +0x222; DOS +0x221  lines of a question file shown */
  long transfer_gold;       /* NT +0x224; DOS +0x223  gold of a bank transfer    */
  char unused_0x227[2];     /* NT +0x228; DOS +0x227  filler, never touched */
  short message_substt;     /* NT +0x22A; DOS +0x229  sub-state saved by message input */
  short message_kind;       /* NT +0x22C; DOS +0x22B  1 announcement, 2 mail, 3 dirt */
  short acct;               /* NT +0x22E; DOS +0x22D  account number (PLAYER.DAT)*/
  short mail_step;          /* NT +0x230; DOS +0x22F  1 quote?, 2 answer, 3 typing */
  char skip_next_key;       /* NT +0x232; DOS +0x231  1: ignore next key; never set to 1 */
  char half_damage;         /* NT +0x233; DOS +0x233  1: the blow is halved     */
  short prompt_msg;         /* NT +0x234; DOS +0x235  message number of the prompt */
  char unused_msg_flag;     /* NT +0x236; DOS +0x237  cleared after a message, never read */
  char pause_due;           /* NT +0x237; DOS +0x239  1: a pause follows the screen */
  char mail_paging;         /* NT +0x238; DOS +0x23B  1: mail pages are being shown */
  char collecting_reply;    /* NT +0x239; DOS +0x23D  1: reply text is collected */
  char mail_started;        /* NT +0x23A; DOS +0x23F  1 after the first mail line */
  char bellow_pending;      /* NT +0x23B; DOS +0x241  1: a shout is being typed */
  short user_substt;        /* NT +0x23C; DOS +0x243  copy of usrptr->substt    */
  int pause_substt;         /* NT +0x240; DOS +0x245  sub-state saved over a pause */
  int search_acct;          /* NT +0x244; DOS +0x247  next account in a name search */
  int at_pause;             /* NT +0x248; DOS +0x249  1: waiting at a pause     */
  int master_str_gain;      /* NT +0x24C; DOS +0x24B  strength the master gives; see aliases */
  int master_def_gain;      /* NT +0x250; DOS +0x24D  defense the master gives; see aliases */
  int master_hp_gain;       /* NT +0x254; DOS +0x24F  hp the master gives; see aliases */
  long master_exp;          /* NT +0x258; DOS +0x251  experience the master needs */
  long item_price;          /* NT +0x25C; DOS +0x255  price of the weapon or armour */
  int item_power;           /* NT +0x260; DOS +0x259  strength or defense of the item */
  long item_num;            /* NT +0x264; DOS +0x25D  weapon or armour number    */
  char last_key;            /* NT +0x268; DOS +0x261  last key typed            */
  char in_fight;            /* NT +0x269; DOS +0x262  1: in a player fight      */
  char reread_record;       /* NT +0x26A; DOS +0x264  1: read the record again  */
  char challenger;          /* NT +0x26B; DOS +0x266  1: started the fight      */
  char has_killed;          /* NT +0x26C; DOS +0x268  1: killed a player        */
  char skip_forest;         /* NT +0x26D; DOS +0x26A  1: show CLEAR, not FOREST */
  char fairy;               /* NT +0x26E; DOS +0x26C  1: the player holds a fairy */
  char arrived_at[6];       /* NT +0x26F; DOS +0x26E  arrival time text, or "hell " */
  short list_pos;           /* NT +0x276; DOS +0x274  position in a long list, -1 start */
  char unused_0x276;        /* NT +0x278; DOS +0x276  filler, never touched */
  short acct_b;             /* NT +0x27A; DOS +0x277  account number of chan_b  */
  short foe_chan;           /* NT +0x27C; DOS +0x279  channel number of the opponent */
  short state;              /* NT +0x27E; DOS +0x27B  game state number of the player */
  short unused_bellow_flag; /* NT +0x280; DOS +0x27D  cleared when a shout ends, never read */
  short name_search;        /* NT +0x282; DOS +0x27F  5 while a player is searched for */
  short mail_acct;          /* NT +0x284; DOS +0x281  account of the mail addressee */
  char unused_0x283[2];     /* NT +0x286; DOS +0x283  filler, never touched */
  short unum;               /* NT +0x288; DOS +0x285  user number of the player */
  char unused_0x287[300];   /* NT +0x28A; DOS +0x287  filler, never touched */
  long unused_0x3B3;        /* NT +0x3B8; DOS +0x3B3  cleared at logon, never read */
  char unused_0x3B7[2];     /* NT +0x3BC; DOS +0x3B7  filler, never touched */
  char editor_key;          /* NT +0x3BE; DOS +0x3B9  sysop editor option letter */
  char draw_screen;         /* NT +0x3BF; DOS +0x3BA  1: draw the screen next   */
  short input_mode;         /* NT +0x3C0; DOS +0x3BC  0, 1 key, 2 line, 3 prompt */
  char foe_name[61];        /* NT +0x3C2; DOS +0x3BE  name of the opponent      */
  long foe_strength;        /* NT +0x400; DOS +0x3FB  strength of the opponent   */
  long foe_gold;            /* NT +0x404; DOS +0x3FF  gold the winner takes      */
  char unused_0x403;        /* NT +0x408; DOS +0x403  filler, never touched */
  char foe_attack[61];      /* NT +0x409; DOS +0x404  name of the opponent's attack */
  long foe_exp;             /* NT +0x448; DOS +0x441  experience the winner gets */
  long foe_hp;              /* NT +0x44C; DOS +0x445  hit points of the opponent */
  char foe_death_text[101]; /* NT +0x450; DOS +0x449  text shown when the foe dies */
  short foe_defense;        /* NT +0x4B6; DOS +0x4AE  defense of the opponent   */
};

/* what the three reused words of struct plyr hold on other screens */
#define brew_amount master_str_gain   /* points a brew adds, 2 gems each */
#define whisper_acct master_str_gain  /* account last whispered to, -1 none */
#define riddle_number master_def_gain /* the old man's secret number */
#define guess_count master_hp_gain    /* guesses made at that number */
#define gamble_game master_hp_gain    /* 1 hide and seek, 2 the brew bet */
#define igm_count master_hp_gain      /* add-on games (IGMs) listed so far */

/*
The 0xEC-byte record the module keeps per channel (alczer(nterms*0xEC)
at start-up); chan_a and chan_b point at the one of the current
channel.
*/
struct chan {              /* NT size 248; DOS size 236 */
  char name_len;           /* NT +0x000; DOS +0x000  game name: length byte    */
  char name[20];           /* NT +0x001; DOS +0x001  game name text (Pascal)   */
  char userid_len;         /* NT +0x015; DOS +0x015  BBS user-id: length byte  */
  char userid[50];         /* NT +0x016; DOS +0x016  BBS user-id text (Pascal) */
  short hit_points;        /* NT +0x048; DOS +0x048  current hit points        */
  short bad;               /* NT +0x04A; DOS +0x04A  author: not used */
  short rate;              /* NT +0x04C; DOS +0x04C  author: not used */
  short max_hit_points;    /* NT +0x04E; DOS +0x04E  maximum hit points        */
  short weapon_num;        /* NT +0x050; DOS +0x050  weapon number, 0 fists    */
  char weapon_len;         /* NT +0x052; DOS +0x052  weapon name: length byte  */
  char weapon[20];         /* NT +0x053; DOS +0x053  weapon name text (Pascal) */
  short master_tired;      /* NT +0x068; DOS +0x067  5 after losing to the master */
  short forest_fights;     /* NT +0x06A; DOS +0x069  forest fights left today  */
  short player_fights;     /* NT +0x06C; DOS +0x06B  player fights left today  */
  long gold;               /* NT +0x070; DOS +0x06D  gold in hand              */
  long bank_gold;          /* NT +0x074; DOS +0x071  gold in the bank          */
  short defense;           /* NT +0x078; DOS +0x075  defense figure            */
  short strength;          /* NT +0x07A; DOS +0x077  attack strength           */
  short charm;             /* NT +0x07C; DOS +0x079  charm rating              */
  short dragon_fought;     /* NT +0x07E; DOS +0x07B  1: dragon attacked today  */
  short flirted;           /* NT +0x080; DOS +0x07D  5 after flirting today    */
  short level;             /* NT +0x082; DOS +0x07F  level, 1 to 12 */
  unsigned short last_day; /* NT +0x084; DOS +0x081  day last played           */
  char armour_len;         /* NT +0x086; DOS +0x083  armour name: length byte  */
  char armour[20];         /* NT +0x087; DOS +0x084  armour name text (Pascal) */
  short armour_num;        /* NT +0x09C; DOS +0x098  armour number, 0 none     */
  char dead;               /* NT +0x09E; DOS +0x09A  5 dead, 0 alive           */
  char room_rented;        /* NT +0x09F; DOS +0x09B  5 when a room is rented   */
  short gems;              /* NT +0x0A0; DOS +0x09C  gems carried              */
  long experience;         /* NT +0x0A4; DOS +0x09E  experience points         */
  char sex;                /* NT +0x0A8; DOS +0x0A2  0 male, 5 female          */
  char song_asked;         /* NT +0x0A9; DOS +0x0A3  5 after asking for a song today */
  short day_stamp;         /* NT +0x0AA; DOS +0x0A4  day of the last dead check */
  short romance_count;     /* NT +0x0AC; DOS +0x0A6  romantic acts             */
  short why;               /* NT +0x0AE; DOS +0x0A8  author: not used yet */
  char on_now;             /* NT +0x0B0; DOS +0x0AA  author: is player on?  never read here */
  short on_now_day;        /* NT +0x0B2; DOS +0x0AB  author (m_time): day on_now last used */
  char time_len;           /* NT +0x0B4; DOS +0x0AD  time stamp: length byte   */
  char time_text[5];       /* NT +0x0B5; DOS +0x0AE  time of creation HH:MM (Pascal) */
  char skill_class;        /* NT +0x0BA; DOS +0x0B3  class 1, 2 or 3           */
  short horse;             /* NT +0x0BC; DOS +0x0B4  1 when the player owns a horse */
  char love_len;           /* NT +0x0BE; DOS +0x0B6  love text: length byte, never read */
  char love[25];           /* NT +0x0BF; DOS +0x0B7  love text (Pascal); author: not used */
  short spouse;            /* NT +0x0D8; DOS +0x0D0  list index of the spouse, -1 none */
  short children;          /* NT +0x0DA; DOS +0x0D2  number of children        */
  short dragon_kills;      /* NT +0x0DC; DOS +0x0D4  times the Red Dragon was slain */
  char dk_skill;           /* NT +0x0DE; DOS +0x0D6  death knight skill points */
  char mystic_skill;       /* NT +0x0DF; DOS +0x0D7  mystic skill points       */
  char thief_skill;        /* NT +0x0E0; DOS +0x0D8  thieving skill points     */
  char dk_uses;            /* NT +0x0E1; DOS +0x0D9  death knight uses left today */
  char mystic_uses;        /* NT +0x0E2; DOS +0x0DA  mind power left today     */
  char thief_uses;         /* NT +0x0E3; DOS +0x0DB  thieving uses left today  */
  char fairy;              /* NT +0x0E4; DOS +0x0DC  author: not used yet; see plyr.fairy */
  short married_to;        /* NT +0x0E6; DOS +0x0DD  author: same as married?  see spouse */
  long transfers_today;    /* NT +0x0E8; DOS +0x0DF  bank transfers sent today */
  short player_kills;      /* NT +0x0EC; DOS +0x0E3  players killed            */
  short weird_event;       /* NT +0x0EE; DOS +0x0E5  author (v3): 5 forces a forest event */
  char tip_due;            /* NT +0x0F0; DOS +0x0E7  1 when the tip of the day is due */
  char mail_sent;          /* NT +0x0F1; DOS +0x0E8  5: romantic mail sent today */
  char expert_mode;        /* NT +0x0F2; DOS +0x0E9  1 in expert mode          */
  char new_stat2;          /* NT +0x0F3; DOS +0x0EA  author: spare, never read */
  char new_stat3;          /* NT +0x0F4; DOS +0x0EB  author: spare, never read */
};

/*
One of the 400 entries of the list lordlist (ds5:2872), indexed by
imul with 0x4A.
*/
struct lent {          /* NT size 76; DOS size 74 */
  char name[21];       /* NT +0x000; DOS +0x000  game name, C string       */
  char sex;            /* NT +0x015; DOS +0x015  copy of the sex byte      */
  char userid[30];     /* NT +0x016; DOS +0x016  BBS user-id, C string     */
  long experience;     /* NT +0x034; DOS +0x034  copy of experience        */
  short romance_count; /* NT +0x038; DOS +0x038  copy of romance_count     */
  short level;         /* NT +0x03A; DOS +0x03A  level, from record +0x7F  */
  short player_kills;  /* NT +0x03C; DOS +0x03C  copy of player_kills      */
  char skill_class;    /* NT +0x03E; DOS +0x03E  copy of skill_class       */
  char room_rented;    /* NT +0x03F; DOS +0x03F  copy of room_rented       */
  char dead;           /* NT +0x040; DOS +0x040  copy of dead              */
  char dk_skill;       /* NT +0x041; DOS +0x041  copy of dk_skill          */
  char mystic_skill;   /* NT +0x042; DOS +0x042  copy of mystic_skill      */
  char thief_skill;    /* NT +0x043; DOS +0x043  copy of thief_skill       */
  short dragon_kills;  /* NT +0x044; DOS +0x044  copy of dragon_kills      */
  short spouse;        /* NT +0x046; DOS +0x046  copy of spouse            */
  char in_game;        /* NT +0x048; DOS +0x048  1 while the player is in the game */
};

/*
The record of LORDCFG.DAT (0x104B bytes): the sysop settings, among them
the registration data.  Read and written whole by 2:0D75.
*/
struct cfg {                   /* NT size 4168; DOS size 4171 */
  short game_days;             /* NT +0x000; DOS +0x000  days since the game started */
  char unused_0x002[4];        /* NT +0x002; DOS +0x002  filler, never touched */
  long last_maint_day;         /* NT +0x008; DOS +0x006  day of the last maintenance */
  long forest_per_day;         /* NT +0x00C; DOS +0x00A  forest fights a day       */
  long player_per_day;         /* NT +0x010; DOS +0x00E  player fights a day       */
  long transfers_per_day;      /* NT +0x014; DOS +0x012  bank transfers a day      */
  long transfer_limit;         /* NT +0x018; DOS +0x016  most gold in one transfer */
  long inactive_days;          /* NT +0x01C; DOS +0x01A  days until idle players go */
  long reg_code;               /* NT +0x020; DOS +0x01E  registration code entered */
  char sysop_key[12];          /* NT +0x024; DOS +0x022  key for the sysop menu     */
  char free_key[12];           /* NT +0x030; DOS +0x02E  key to play for free      */
  char unused_key[12];         /* NT +0x03C; DOS +0x03A  third key name, set to SYSOP, never read */
  char crippled_key[12];       /* NT +0x048; DOS +0x046  key that limits the level */
  char unused_text[80];        /* NT +0x054; DOS +0x052  text, set empty, never read */
  char unused_0x0A2;           /* NT +0x0A4; DOS +0x0A2  set to 0, never read */
  char unused_0x0A4;           /* NT +0x0A5; DOS +0x0A4  set to 1, never read */
  short max_players;           /* NT +0x0A6; DOS +0x0A6  most players, 400         */
  short ad_days;               /* NT +0x0A8; DOS +0x0A8  days the logon ads run    */
  short credit_rate;           /* NT +0x0AA; DOS +0x0AA  credits a minute          */
  long tourney_days;           /* NT +0x0AC; DOS +0x0AC  days the tournament lasts */
  char tourney_prize[80];      /* NT +0x0B0; DOS +0x0B0  tournament prize text     */
  char unused_0x100;           /* NT +0x100; DOS +0x100  set to 0, never read */
  char unused_0x102;           /* NT +0x101; DOS +0x102  set to 0, never read */
  short unused_0x104;          /* NT +0x102; DOS +0x104  set to -1, never read */
  short unused_0x106;          /* NT +0x104; DOS +0x106  set to -1, never read */
  char strip_word_1[20];       /* NT +0x106; DOS +0x108  word to strip from input  */
  char strip_word_2[20];       /* NT +0x11A; DOS +0x11C  word to strip from input  */
  char strip_word_3[20];       /* NT +0x12E; DOS +0x130  word to strip from input  */
  char strip_word_4[20];       /* NT +0x142; DOS +0x144  word to strip from input  */
  char strip_word_5[20];       /* NT +0x156; DOS +0x158  word to strip from input  */
  char swear_public;           /* NT +0x16A; DOS +0x16C  1: swear patrol on public input */
  char swear_mail;             /* NT +0x16B; DOS +0x16E  1: swear patrol on mail   */
  short kid_age;               /* NT +0x16C; DOS +0x170  kid mode age, 0 off       */
  char banned_key[12];         /* NT +0x16E; DOS +0x172  key that bars play        */
  short crippled_level;        /* NT +0x17A; DOS +0x17E  level cap for the key     */
  char busy_out;               /* NT +0x17C; DOS +0x180  1: busy out while playing */
  char unused_long_text[3785]; /* NT +0x17D; DOS +0x182  text, set empty, never read */
};

/*
The record of LENEMY.DAT (0xEF bytes) that 4:5242 reads into ds5:9D1E:
three 0x45-byte lines of text.
*/
struct enemy {          /* NT size 248; DOS size 239 */
  char name_len;        /* NT +0x000; DOS +0x000  name: length byte         */
  char name_text[60];   /* NT +0x001; DOS +0x001  name text (Pascal)        */
  long strength;        /* NT +0x040; DOS +0x03D  strength of the blow      */
  long gold;            /* NT +0x044; DOS +0x041  gold carried              */
  char attack_len;      /* NT +0x048; DOS +0x045  attack text: length byte  */
  char attack[60];      /* NT +0x049; DOS +0x046  attack text (Pascal)      */
  long experience;      /* NT +0x088; DOS +0x082  experience given          */
  long hit_points;      /* NT +0x08C; DOS +0x086  hit points                */
  char death_len;       /* NT +0x090; DOS +0x08A  death text: length byte   */
  char death_text[100]; /* NT +0x091; DOS +0x08B  death text (Pascal)       */
};

/*--- variables the objects share ------------------------------------------*/

/* defined in RTSLORD.C (data segment 5) */
#ifndef RTSLORD_OWNER /* RTSLORD.C defines them */

extern short ver_major;                 /* version, major part: init        */
                                        /*   stores 1 (2:1043), printed as  */
                                        /*   V%d.%d                         */
extern short ver_minor;                 /* version, minor part: init        */
                                        /*   stores 26 (2:1049)             */
extern short barmaid_mate;              /* a word set to -1 at 2:00B5 and   */
                                        /*   list index of the player       */
                                        /*   married to the barmaid (4:1897)*/
extern short bard_mate;                 /* a word set to 0 at 2:00BB,       */
                                        /*   list index of the bard's mate  */
                                        /*   (4:1DBB, 3:32BD)               */
extern struct slot3 warrior_ranks[400]; /* table of 400 entries of 3 bytes  */
                                        /*   (word, byte) used by 4:7BCC    */
extern struct slot3 field_ranks[400];   /* table of 400 entries of 3 bytes  */
                                        /*   used by 4:08DF                 */
extern struct slot3 inn_ranks[400];     /* table of 400 entries of 3 bytes  */
                                        /*   used by 4:10BB                 */
extern struct slot3 hero_ranks[400];    /* table of 400 entries of 3 bytes  */
                                        /*   used by 3:C7E7                 */
extern struct chan *chan_base_a;        /* alczer(nterms*0xEC), one         */
                                        /*   channel record per channel     */
                                        /*   (2:12A1)                       */
extern struct chan *chan_base_b;        /* a second alczer(nterms*0xEC)     */
                                        /*   array (2:12BC)                 */
extern struct chan *chan_a;             /* pointer to the current channel   */
                                        /*   record (les in 301 places of   */
                                        /*   seg2)                          */
extern struct chan *chan_b;             /* pointer to a second channel      */
                                        /*   record (les in 96 places of    */
                                        /*   seg2)                          */
extern struct chan *oth_chan;           /* chan_base_a+othusn, stored at    */
                                        /*   2:0222; copied into a local at */
                                        /*   2:0268                         */
extern struct cfg lordcfg;              /* configuration record of          */
                                        /*   LORDCFG.DAT (fread/fwrite      */
                                        /*   0x104B at 2:0F61)              */
extern struct lent lordlist[400];       /* list of 400 entries of 0x4A      */
                                        /*   bytes (imul 0x4A in 2:0376 and */
                                        /*   others)                        */
extern char buf9c12[256];               /* text buffer of 256 bytes (first  */
                                        /*   byte tested in 109 places)     */
extern char *plrblock;                  /* alcblok(nterms,0x4B0): the       */
                                        /*   player records,                */
                                        /*   ptrblok(plrblock,n) (2:1284,   */
extern struct plyr *curplr;             /* pointer to the current player    */
                                        /*   record (les in 722 places of   */
                                        /*   seg2)                          */
extern struct plyr *othplr;             /* pointer to another player        */
                                        /*   record (les in 48 places of    */
                                        /*   seg2)                          */
extern struct enemy enemyrec;           /* record of LENEMY.DAT (fread      */
                                        /*   0xEF at 4:5308)                */
extern short modnum;                    /* register_module result           */
                                        /*   (2:11C4), the module number of */
                                        /*   the game                       */
extern short last_acct;                 /* number of the last account:      */
                                        /*   PLAYER.DAT holds this plus one */
                                        /*   records; -1 when there is none */
                                        /*   (set at 2:00F7, 2:12DA)        */
extern short acct_cnt;                  /* accounts that hold a name; -1    */
                                        /*   when there is no PLAYER.DAT    */
                                        /*   (set at 2:00AF, 2:00FD)        */

#endif

/*--- RTSLORD.C (start-up, files, helpers, menus) --------------------------*/

char *pascal_to_c_string(char *dst, unsigned char len, char *src);
char *pad_colored_text(char *text, int width);
void load_player_file(void);
char file_exists(char *path);
void refresh_list_from_chan_a(void);
char *format_with_commas(long num);
void refresh_list_from_chan_b(void);
void select_current_user(void);
void add_player_account(void);
void EXPORT init__rtslord2(void);
int copy_text_return_len(char *dst, char *src);
int game_logon_routine(void);
int game_logoff_routine(void);
char filter_keystroke(int chan, int c);
void set_new_player_defaults(struct chan *rec);
char *strip_color_codes(char *text);
int show_text_file_page(char *fname);
void save_config_file(void);
void log_separator_line(void);
#ifdef RTSLORD_OWNER
char list_flag_set(int idx);
#else
int list_flag_set(int idx);
#endif
char find_player_by_account(int acct_no);
char find_player_by_partner(int acct_no);
void flush_output(int unum);
void show_own_fight_status(void);
char *colour_to_ansi_buf1(char *text);
char *colour_to_ansi_buf2(char *text);
int resolve_fight_outcome(void);
void monster_hits_back(void);
int fight_round_key_command(void);
void prompt_for_player_name(void);
void show_sysop_player_edit(void);
int message_text_input(void);
int igm_manager_command(void);
int main_menu_command(void);
void send_jabber_message(char *text, int to_index);
void send_action_to_others(char *text);
void send_action_to_everyone(char *text);
void show_jabber_room_members(void);
int start_jabber_challenge(void);
int intro_menu_command(void);
int game_hangup_routine(void);
void bellow_to_everyone(void);
void player_leaves_realm(void);
int game_input_routine(void);
void game_shutdown_routine(void);
int redisplay_prompt_for_user(void);
void show_prompt_with_figures(int unum);
void set_menu_keys_for_state(void);

/*--- RTSLORD2.C (places, shops, registration) -----------------------------*/

void append_character(char *text, char c);
int weapon_shop(void);
char *reverse_text(char *text);
int confirm_press_statement(void);
int build_press_statement(void);
int press_statement_entry(void);
int daily_log_screens(void);
int training_master_hall(void);
int mystical_skills_menu(void);
int rent_room_at_inn(void);
char is_forbidden_game_name(void);
int confirm_name_change(void);
void save_player_from_chan_b(void);
int bard_menu(void);
int violet_flirt_menu(void);
int bard_flirt_menu(void);
int ask_new_game_name(void);
int pay_for_name_change(void);
void announce_jabber_arrival(char *fmt);
int ask_player_sex(void);
int confirm_inn_attack(void);
void delete_file_if_present(char *path);
int sysop_config_editor(void);
void read_player_record(void);
int sysop_swear_editor(void);
int sysop_keys_editor(void);
int sysop_player_editor(void);
int inn_look_for_warrior(void);
int confirm_new_character(void);
int inn_creep_upstairs_offer(void);
int old_man_inn_event(void);
int death_knight_court_event(void);
int old_man_number_test(void);
int thieves_guild_entrance(void);
int choose_childhood_class(void);
int armour_shop(void);
#ifdef RTSLORD2_OWNER
char user_is_kid(void);
#else
int user_is_kid(void);
#endif
int answer_romantic_mail(void);
int send_romantic_mail(void);
int romance_action_menu(void);
void show_status_with_skills(void);
int fairy_glade_blessing(void);
int brew_menu(void);
int ask_gems_for_brew(void);
int red_dragon_lair_menu(void);
int ask_make_announcement(void);
int ending_story_pages(void);
void show_heroes_list(void);
int tavern_talk_menu(void);
char *random_greeting(void);
void append_text_to_file(char *txt, char *path);
void append_to_lognow_file(char *txt);
void read_random_text_line(char *path, char *line_buf);
void raise_class_skill(void);
void copy_file(char *src_path, char *dst_path);
void append_file(char *dst_path, char *src_path);
void random_forest_event(void);
char check_activation_code(long code);
unsigned long second_activation_generator(char *serial);
int trim_file_to_last_lines(char *path, int keep);
void save_print_buffer_to_file(char *pbuf, char *path);
void show_gory_finishing_blow(char *foe_name, char *weapon);
void show_cunning_finishing_move(char *foe_name, char *weapon);
void clean_player_text(char *txt);
void replace_word_in_text(char *find_str, char *repl, char *txt);
void filter_rude_words(char *txt);

/*--- RTSLORD3.C (online list, the inn and its chat room) ------------------*/

void show_online_list(void);
void show_field_people_list(void);
void show_inn_people_list(void);
void write_spouse_news(void);
int marriage_bedroom_scene(void);
void list_marriages(void);
int bar_conversation(void);
int darkcloak_tavern(void);
int gamble_with_old_man(void);
int chance_pick_career(void);
int talk_with_chance(void);
void show_old_mans_rankings(void);
void armour_table(int armour, char *name, long *price, int *defence);
void weapon_table(int weapon, char *name, long *price, int *power);
int bank_menu(void);
int start_forest_fight(int area);
void describe_looks(int sex, int charm, char *text);
int healer_menu(void);
int sysop_editor_menu(void);
int bar_wisdom_wall(void);
int inn_menu(void);
int find_king_or_queen(char *out);
void show_warrior_list(void);
int sysop_cleanup_menu(void);
int jabber_room_command(void);

#endif

#ifdef GCWINNT
#include <stddef.h>
typedef char nt_offset_slot3_list_idx[(offsetof(struct slot3, list_idx) == 0x000) ? 1 : -1];
typedef char nt_size_slot3_list_idx[(sizeof(((struct slot3 *)0)->list_idx) == 2) ? 1 : -1];
typedef char nt_offset_slot3_used[(offsetof(struct slot3, used) == 0x002) ? 1 : -1];
typedef char nt_size_slot3_used[(sizeof(((struct slot3 *)0)->used) == 1) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x000[(offsetof(struct plyr, unused_0x000) == 0x000) ? 1 : -1];
typedef char nt_size_plyr_unused_0x000[(sizeof(((struct plyr *)0)->unused_0x000) == 2) ? 1 : -1];
typedef char nt_offset_plyr_typed_text[(offsetof(struct plyr, typed_text) == 0x002) ? 1 : -1];
typedef char nt_size_plyr_typed_text[(sizeof(((struct plyr *)0)->typed_text) == 400) ? 1 : -1];
typedef char nt_offset_plyr_menu_keys[(offsetof(struct plyr, menu_keys) == 0x192) ? 1 : -1];
typedef char nt_size_plyr_menu_keys[(sizeof(((struct plyr *)0)->menu_keys) == 30) ? 1 : -1];
typedef char nt_offset_plyr_saved_keys[(offsetof(struct plyr, saved_keys) == 0x1B0) ? 1 : -1];
typedef char nt_size_plyr_saved_keys[(sizeof(((struct plyr *)0)->saved_keys) == 30) ? 1 : -1];
typedef char nt_offset_plyr_name[(offsetof(struct plyr, name) == 0x1CE) ? 1 : -1];
typedef char nt_size_plyr_name[(sizeof(((struct plyr *)0)->name) == 21) ? 1 : -1];
typedef char nt_offset_plyr_page_file[(offsetof(struct plyr, page_file) == 0x1E3) ? 1 : -1];
typedef char nt_size_plyr_page_file[(sizeof(((struct plyr *)0)->page_file) == 30) ? 1 : -1];
typedef char nt_offset_plyr_work_file[(offsetof(struct plyr, work_file) == 0x201) ? 1 : -1];
typedef char nt_size_plyr_work_file[(sizeof(((struct plyr *)0)->work_file) == 30) ? 1 : -1];
typedef char nt_offset_plyr_page_lines[(offsetof(struct plyr, page_lines) == 0x220) ? 1 : -1];
typedef char nt_size_plyr_page_lines[(sizeof(((struct plyr *)0)->page_lines) == 2) ? 1 : -1];
typedef char nt_offset_plyr_question_lines[(offsetof(struct plyr, question_lines) == 0x222) ? 1 : -1];
typedef char nt_size_plyr_question_lines[(sizeof(((struct plyr *)0)->question_lines) == 2) ? 1 : -1];
typedef char nt_offset_plyr_transfer_gold[(offsetof(struct plyr, transfer_gold) == 0x224) ? 1 : -1];
typedef char nt_size_plyr_transfer_gold[(sizeof(((struct plyr *)0)->transfer_gold) == 4) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x227[(offsetof(struct plyr, unused_0x227) == 0x228) ? 1 : -1];
typedef char nt_size_plyr_unused_0x227[(sizeof(((struct plyr *)0)->unused_0x227) == 2) ? 1 : -1];
typedef char nt_offset_plyr_message_substt[(offsetof(struct plyr, message_substt) == 0x22A) ? 1 : -1];
typedef char nt_size_plyr_message_substt[(sizeof(((struct plyr *)0)->message_substt) == 2) ? 1 : -1];
typedef char nt_offset_plyr_message_kind[(offsetof(struct plyr, message_kind) == 0x22C) ? 1 : -1];
typedef char nt_size_plyr_message_kind[(sizeof(((struct plyr *)0)->message_kind) == 2) ? 1 : -1];
typedef char nt_offset_plyr_acct[(offsetof(struct plyr, acct) == 0x22E) ? 1 : -1];
typedef char nt_size_plyr_acct[(sizeof(((struct plyr *)0)->acct) == 2) ? 1 : -1];
typedef char nt_offset_plyr_mail_step[(offsetof(struct plyr, mail_step) == 0x230) ? 1 : -1];
typedef char nt_size_plyr_mail_step[(sizeof(((struct plyr *)0)->mail_step) == 2) ? 1 : -1];
typedef char nt_offset_plyr_skip_next_key[(offsetof(struct plyr, skip_next_key) == 0x232) ? 1 : -1];
typedef char nt_size_plyr_skip_next_key[(sizeof(((struct plyr *)0)->skip_next_key) == 1) ? 1 : -1];
typedef char nt_offset_plyr_half_damage[(offsetof(struct plyr, half_damage) == 0x233) ? 1 : -1];
typedef char nt_size_plyr_half_damage[(sizeof(((struct plyr *)0)->half_damage) == 1) ? 1 : -1];
typedef char nt_offset_plyr_prompt_msg[(offsetof(struct plyr, prompt_msg) == 0x234) ? 1 : -1];
typedef char nt_size_plyr_prompt_msg[(sizeof(((struct plyr *)0)->prompt_msg) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unused_msg_flag[(offsetof(struct plyr, unused_msg_flag) == 0x236) ? 1 : -1];
typedef char nt_size_plyr_unused_msg_flag[(sizeof(((struct plyr *)0)->unused_msg_flag) == 1) ? 1 : -1];
typedef char nt_offset_plyr_pause_due[(offsetof(struct plyr, pause_due) == 0x237) ? 1 : -1];
typedef char nt_size_plyr_pause_due[(sizeof(((struct plyr *)0)->pause_due) == 1) ? 1 : -1];
typedef char nt_offset_plyr_mail_paging[(offsetof(struct plyr, mail_paging) == 0x238) ? 1 : -1];
typedef char nt_size_plyr_mail_paging[(sizeof(((struct plyr *)0)->mail_paging) == 1) ? 1 : -1];
typedef char nt_offset_plyr_collecting_reply[(offsetof(struct plyr, collecting_reply) == 0x239) ? 1 : -1];
typedef char nt_size_plyr_collecting_reply[(sizeof(((struct plyr *)0)->collecting_reply) == 1) ? 1 : -1];
typedef char nt_offset_plyr_mail_started[(offsetof(struct plyr, mail_started) == 0x23A) ? 1 : -1];
typedef char nt_size_plyr_mail_started[(sizeof(((struct plyr *)0)->mail_started) == 1) ? 1 : -1];
typedef char nt_offset_plyr_bellow_pending[(offsetof(struct plyr, bellow_pending) == 0x23B) ? 1 : -1];
typedef char nt_size_plyr_bellow_pending[(sizeof(((struct plyr *)0)->bellow_pending) == 1) ? 1 : -1];
typedef char nt_offset_plyr_user_substt[(offsetof(struct plyr, user_substt) == 0x23C) ? 1 : -1];
typedef char nt_size_plyr_user_substt[(sizeof(((struct plyr *)0)->user_substt) == 2) ? 1 : -1];
typedef char nt_offset_plyr_pause_substt[(offsetof(struct plyr, pause_substt) == 0x240) ? 1 : -1];
typedef char nt_size_plyr_pause_substt[(sizeof(((struct plyr *)0)->pause_substt) == 4) ? 1 : -1];
typedef char nt_offset_plyr_search_acct[(offsetof(struct plyr, search_acct) == 0x244) ? 1 : -1];
typedef char nt_size_plyr_search_acct[(sizeof(((struct plyr *)0)->search_acct) == 4) ? 1 : -1];
typedef char nt_offset_plyr_at_pause[(offsetof(struct plyr, at_pause) == 0x248) ? 1 : -1];
typedef char nt_size_plyr_at_pause[(sizeof(((struct plyr *)0)->at_pause) == 4) ? 1 : -1];
typedef char nt_offset_plyr_master_str_gain[(offsetof(struct plyr, master_str_gain) == 0x24C) ? 1 : -1];
typedef char nt_size_plyr_master_str_gain[(sizeof(((struct plyr *)0)->master_str_gain) == 4) ? 1 : -1];
typedef char nt_offset_plyr_master_def_gain[(offsetof(struct plyr, master_def_gain) == 0x250) ? 1 : -1];
typedef char nt_size_plyr_master_def_gain[(sizeof(((struct plyr *)0)->master_def_gain) == 4) ? 1 : -1];
typedef char nt_offset_plyr_master_hp_gain[(offsetof(struct plyr, master_hp_gain) == 0x254) ? 1 : -1];
typedef char nt_size_plyr_master_hp_gain[(sizeof(((struct plyr *)0)->master_hp_gain) == 4) ? 1 : -1];
typedef char nt_offset_plyr_master_exp[(offsetof(struct plyr, master_exp) == 0x258) ? 1 : -1];
typedef char nt_size_plyr_master_exp[(sizeof(((struct plyr *)0)->master_exp) == 4) ? 1 : -1];
typedef char nt_offset_plyr_item_price[(offsetof(struct plyr, item_price) == 0x25C) ? 1 : -1];
typedef char nt_size_plyr_item_price[(sizeof(((struct plyr *)0)->item_price) == 4) ? 1 : -1];
typedef char nt_offset_plyr_item_power[(offsetof(struct plyr, item_power) == 0x260) ? 1 : -1];
typedef char nt_size_plyr_item_power[(sizeof(((struct plyr *)0)->item_power) == 4) ? 1 : -1];
typedef char nt_offset_plyr_item_num[(offsetof(struct plyr, item_num) == 0x264) ? 1 : -1];
typedef char nt_size_plyr_item_num[(sizeof(((struct plyr *)0)->item_num) == 4) ? 1 : -1];
typedef char nt_offset_plyr_last_key[(offsetof(struct plyr, last_key) == 0x268) ? 1 : -1];
typedef char nt_size_plyr_last_key[(sizeof(((struct plyr *)0)->last_key) == 1) ? 1 : -1];
typedef char nt_offset_plyr_in_fight[(offsetof(struct plyr, in_fight) == 0x269) ? 1 : -1];
typedef char nt_size_plyr_in_fight[(sizeof(((struct plyr *)0)->in_fight) == 1) ? 1 : -1];
typedef char nt_offset_plyr_reread_record[(offsetof(struct plyr, reread_record) == 0x26A) ? 1 : -1];
typedef char nt_size_plyr_reread_record[(sizeof(((struct plyr *)0)->reread_record) == 1) ? 1 : -1];
typedef char nt_offset_plyr_challenger[(offsetof(struct plyr, challenger) == 0x26B) ? 1 : -1];
typedef char nt_size_plyr_challenger[(sizeof(((struct plyr *)0)->challenger) == 1) ? 1 : -1];
typedef char nt_offset_plyr_has_killed[(offsetof(struct plyr, has_killed) == 0x26C) ? 1 : -1];
typedef char nt_size_plyr_has_killed[(sizeof(((struct plyr *)0)->has_killed) == 1) ? 1 : -1];
typedef char nt_offset_plyr_skip_forest[(offsetof(struct plyr, skip_forest) == 0x26D) ? 1 : -1];
typedef char nt_size_plyr_skip_forest[(sizeof(((struct plyr *)0)->skip_forest) == 1) ? 1 : -1];
typedef char nt_offset_plyr_fairy[(offsetof(struct plyr, fairy) == 0x26E) ? 1 : -1];
typedef char nt_size_plyr_fairy[(sizeof(((struct plyr *)0)->fairy) == 1) ? 1 : -1];
typedef char nt_offset_plyr_arrived_at[(offsetof(struct plyr, arrived_at) == 0x26F) ? 1 : -1];
typedef char nt_size_plyr_arrived_at[(sizeof(((struct plyr *)0)->arrived_at) == 6) ? 1 : -1];
typedef char nt_offset_plyr_list_pos[(offsetof(struct plyr, list_pos) == 0x276) ? 1 : -1];
typedef char nt_size_plyr_list_pos[(sizeof(((struct plyr *)0)->list_pos) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x276[(offsetof(struct plyr, unused_0x276) == 0x278) ? 1 : -1];
typedef char nt_size_plyr_unused_0x276[(sizeof(((struct plyr *)0)->unused_0x276) == 1) ? 1 : -1];
typedef char nt_offset_plyr_acct_b[(offsetof(struct plyr, acct_b) == 0x27A) ? 1 : -1];
typedef char nt_size_plyr_acct_b[(sizeof(((struct plyr *)0)->acct_b) == 2) ? 1 : -1];
typedef char nt_offset_plyr_foe_chan[(offsetof(struct plyr, foe_chan) == 0x27C) ? 1 : -1];
typedef char nt_size_plyr_foe_chan[(sizeof(((struct plyr *)0)->foe_chan) == 2) ? 1 : -1];
typedef char nt_offset_plyr_state[(offsetof(struct plyr, state) == 0x27E) ? 1 : -1];
typedef char nt_size_plyr_state[(sizeof(((struct plyr *)0)->state) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unused_bellow_flag[(offsetof(struct plyr, unused_bellow_flag) == 0x280) ? 1 : -1];
typedef char nt_size_plyr_unused_bellow_flag[(sizeof(((struct plyr *)0)->unused_bellow_flag) == 2) ? 1 : -1];
typedef char nt_offset_plyr_name_search[(offsetof(struct plyr, name_search) == 0x282) ? 1 : -1];
typedef char nt_size_plyr_name_search[(sizeof(((struct plyr *)0)->name_search) == 2) ? 1 : -1];
typedef char nt_offset_plyr_mail_acct[(offsetof(struct plyr, mail_acct) == 0x284) ? 1 : -1];
typedef char nt_size_plyr_mail_acct[(sizeof(((struct plyr *)0)->mail_acct) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x283[(offsetof(struct plyr, unused_0x283) == 0x286) ? 1 : -1];
typedef char nt_size_plyr_unused_0x283[(sizeof(((struct plyr *)0)->unused_0x283) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unum[(offsetof(struct plyr, unum) == 0x288) ? 1 : -1];
typedef char nt_size_plyr_unum[(sizeof(((struct plyr *)0)->unum) == 2) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x287[(offsetof(struct plyr, unused_0x287) == 0x28A) ? 1 : -1];
typedef char nt_size_plyr_unused_0x287[(sizeof(((struct plyr *)0)->unused_0x287) == 300) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x3B3[(offsetof(struct plyr, unused_0x3B3) == 0x3B8) ? 1 : -1];
typedef char nt_size_plyr_unused_0x3B3[(sizeof(((struct plyr *)0)->unused_0x3B3) == 4) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x3B7[(offsetof(struct plyr, unused_0x3B7) == 0x3BC) ? 1 : -1];
typedef char nt_size_plyr_unused_0x3B7[(sizeof(((struct plyr *)0)->unused_0x3B7) == 2) ? 1 : -1];
typedef char nt_offset_plyr_editor_key[(offsetof(struct plyr, editor_key) == 0x3BE) ? 1 : -1];
typedef char nt_size_plyr_editor_key[(sizeof(((struct plyr *)0)->editor_key) == 1) ? 1 : -1];
typedef char nt_offset_plyr_draw_screen[(offsetof(struct plyr, draw_screen) == 0x3BF) ? 1 : -1];
typedef char nt_size_plyr_draw_screen[(sizeof(((struct plyr *)0)->draw_screen) == 1) ? 1 : -1];
typedef char nt_offset_plyr_input_mode[(offsetof(struct plyr, input_mode) == 0x3C0) ? 1 : -1];
typedef char nt_size_plyr_input_mode[(sizeof(((struct plyr *)0)->input_mode) == 2) ? 1 : -1];
typedef char nt_offset_plyr_foe_name[(offsetof(struct plyr, foe_name) == 0x3C2) ? 1 : -1];
typedef char nt_size_plyr_foe_name[(sizeof(((struct plyr *)0)->foe_name) == 61) ? 1 : -1];
typedef char nt_offset_plyr_foe_strength[(offsetof(struct plyr, foe_strength) == 0x400) ? 1 : -1];
typedef char nt_size_plyr_foe_strength[(sizeof(((struct plyr *)0)->foe_strength) == 4) ? 1 : -1];
typedef char nt_offset_plyr_foe_gold[(offsetof(struct plyr, foe_gold) == 0x404) ? 1 : -1];
typedef char nt_size_plyr_foe_gold[(sizeof(((struct plyr *)0)->foe_gold) == 4) ? 1 : -1];
typedef char nt_offset_plyr_unused_0x403[(offsetof(struct plyr, unused_0x403) == 0x408) ? 1 : -1];
typedef char nt_size_plyr_unused_0x403[(sizeof(((struct plyr *)0)->unused_0x403) == 1) ? 1 : -1];
typedef char nt_offset_plyr_foe_attack[(offsetof(struct plyr, foe_attack) == 0x409) ? 1 : -1];
typedef char nt_size_plyr_foe_attack[(sizeof(((struct plyr *)0)->foe_attack) == 61) ? 1 : -1];
typedef char nt_offset_plyr_foe_exp[(offsetof(struct plyr, foe_exp) == 0x448) ? 1 : -1];
typedef char nt_size_plyr_foe_exp[(sizeof(((struct plyr *)0)->foe_exp) == 4) ? 1 : -1];
typedef char nt_offset_plyr_foe_hp[(offsetof(struct plyr, foe_hp) == 0x44C) ? 1 : -1];
typedef char nt_size_plyr_foe_hp[(sizeof(((struct plyr *)0)->foe_hp) == 4) ? 1 : -1];
typedef char nt_offset_plyr_foe_death_text[(offsetof(struct plyr, foe_death_text) == 0x450) ? 1 : -1];
typedef char nt_size_plyr_foe_death_text[(sizeof(((struct plyr *)0)->foe_death_text) == 101) ? 1 : -1];
typedef char nt_offset_plyr_foe_defense[(offsetof(struct plyr, foe_defense) == 0x4B6) ? 1 : -1];
typedef char nt_size_plyr_foe_defense[(sizeof(((struct plyr *)0)->foe_defense) == 2) ? 1 : -1];
typedef char nt_offset_chan_name_len[(offsetof(struct chan, name_len) == 0x000) ? 1 : -1];
typedef char nt_size_chan_name_len[(sizeof(((struct chan *)0)->name_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_name[(offsetof(struct chan, name) == 0x001) ? 1 : -1];
typedef char nt_size_chan_name[(sizeof(((struct chan *)0)->name) == 20) ? 1 : -1];
typedef char nt_offset_chan_userid_len[(offsetof(struct chan, userid_len) == 0x015) ? 1 : -1];
typedef char nt_size_chan_userid_len[(sizeof(((struct chan *)0)->userid_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_userid[(offsetof(struct chan, userid) == 0x016) ? 1 : -1];
typedef char nt_size_chan_userid[(sizeof(((struct chan *)0)->userid) == 50) ? 1 : -1];
typedef char nt_offset_chan_hit_points[(offsetof(struct chan, hit_points) == 0x048) ? 1 : -1];
typedef char nt_size_chan_hit_points[(sizeof(((struct chan *)0)->hit_points) == 2) ? 1 : -1];
typedef char nt_offset_chan_bad[(offsetof(struct chan, bad) == 0x04A) ? 1 : -1];
typedef char nt_size_chan_bad[(sizeof(((struct chan *)0)->bad) == 2) ? 1 : -1];
typedef char nt_offset_chan_rate[(offsetof(struct chan, rate) == 0x04C) ? 1 : -1];
typedef char nt_size_chan_rate[(sizeof(((struct chan *)0)->rate) == 2) ? 1 : -1];
typedef char nt_offset_chan_max_hit_points[(offsetof(struct chan, max_hit_points) == 0x04E) ? 1 : -1];
typedef char nt_size_chan_max_hit_points[(sizeof(((struct chan *)0)->max_hit_points) == 2) ? 1 : -1];
typedef char nt_offset_chan_weapon_num[(offsetof(struct chan, weapon_num) == 0x050) ? 1 : -1];
typedef char nt_size_chan_weapon_num[(sizeof(((struct chan *)0)->weapon_num) == 2) ? 1 : -1];
typedef char nt_offset_chan_weapon_len[(offsetof(struct chan, weapon_len) == 0x052) ? 1 : -1];
typedef char nt_size_chan_weapon_len[(sizeof(((struct chan *)0)->weapon_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_weapon[(offsetof(struct chan, weapon) == 0x053) ? 1 : -1];
typedef char nt_size_chan_weapon[(sizeof(((struct chan *)0)->weapon) == 20) ? 1 : -1];
typedef char nt_offset_chan_master_tired[(offsetof(struct chan, master_tired) == 0x068) ? 1 : -1];
typedef char nt_size_chan_master_tired[(sizeof(((struct chan *)0)->master_tired) == 2) ? 1 : -1];
typedef char nt_offset_chan_forest_fights[(offsetof(struct chan, forest_fights) == 0x06A) ? 1 : -1];
typedef char nt_size_chan_forest_fights[(sizeof(((struct chan *)0)->forest_fights) == 2) ? 1 : -1];
typedef char nt_offset_chan_player_fights[(offsetof(struct chan, player_fights) == 0x06C) ? 1 : -1];
typedef char nt_size_chan_player_fights[(sizeof(((struct chan *)0)->player_fights) == 2) ? 1 : -1];
typedef char nt_offset_chan_gold[(offsetof(struct chan, gold) == 0x070) ? 1 : -1];
typedef char nt_size_chan_gold[(sizeof(((struct chan *)0)->gold) == 4) ? 1 : -1];
typedef char nt_offset_chan_bank_gold[(offsetof(struct chan, bank_gold) == 0x074) ? 1 : -1];
typedef char nt_size_chan_bank_gold[(sizeof(((struct chan *)0)->bank_gold) == 4) ? 1 : -1];
typedef char nt_offset_chan_defense[(offsetof(struct chan, defense) == 0x078) ? 1 : -1];
typedef char nt_size_chan_defense[(sizeof(((struct chan *)0)->defense) == 2) ? 1 : -1];
typedef char nt_offset_chan_strength[(offsetof(struct chan, strength) == 0x07A) ? 1 : -1];
typedef char nt_size_chan_strength[(sizeof(((struct chan *)0)->strength) == 2) ? 1 : -1];
typedef char nt_offset_chan_charm[(offsetof(struct chan, charm) == 0x07C) ? 1 : -1];
typedef char nt_size_chan_charm[(sizeof(((struct chan *)0)->charm) == 2) ? 1 : -1];
typedef char nt_offset_chan_dragon_fought[(offsetof(struct chan, dragon_fought) == 0x07E) ? 1 : -1];
typedef char nt_size_chan_dragon_fought[(sizeof(((struct chan *)0)->dragon_fought) == 2) ? 1 : -1];
typedef char nt_offset_chan_flirted[(offsetof(struct chan, flirted) == 0x080) ? 1 : -1];
typedef char nt_size_chan_flirted[(sizeof(((struct chan *)0)->flirted) == 2) ? 1 : -1];
typedef char nt_offset_chan_level[(offsetof(struct chan, level) == 0x082) ? 1 : -1];
typedef char nt_size_chan_level[(sizeof(((struct chan *)0)->level) == 2) ? 1 : -1];
typedef char nt_offset_chan_last_day[(offsetof(struct chan, last_day) == 0x084) ? 1 : -1];
typedef char nt_size_chan_last_day[(sizeof(((struct chan *)0)->last_day) == 2) ? 1 : -1];
typedef char nt_offset_chan_armour_len[(offsetof(struct chan, armour_len) == 0x086) ? 1 : -1];
typedef char nt_size_chan_armour_len[(sizeof(((struct chan *)0)->armour_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_armour[(offsetof(struct chan, armour) == 0x087) ? 1 : -1];
typedef char nt_size_chan_armour[(sizeof(((struct chan *)0)->armour) == 20) ? 1 : -1];
typedef char nt_offset_chan_armour_num[(offsetof(struct chan, armour_num) == 0x09C) ? 1 : -1];
typedef char nt_size_chan_armour_num[(sizeof(((struct chan *)0)->armour_num) == 2) ? 1 : -1];
typedef char nt_offset_chan_dead[(offsetof(struct chan, dead) == 0x09E) ? 1 : -1];
typedef char nt_size_chan_dead[(sizeof(((struct chan *)0)->dead) == 1) ? 1 : -1];
typedef char nt_offset_chan_room_rented[(offsetof(struct chan, room_rented) == 0x09F) ? 1 : -1];
typedef char nt_size_chan_room_rented[(sizeof(((struct chan *)0)->room_rented) == 1) ? 1 : -1];
typedef char nt_offset_chan_gems[(offsetof(struct chan, gems) == 0x0A0) ? 1 : -1];
typedef char nt_size_chan_gems[(sizeof(((struct chan *)0)->gems) == 2) ? 1 : -1];
typedef char nt_offset_chan_experience[(offsetof(struct chan, experience) == 0x0A4) ? 1 : -1];
typedef char nt_size_chan_experience[(sizeof(((struct chan *)0)->experience) == 4) ? 1 : -1];
typedef char nt_offset_chan_sex[(offsetof(struct chan, sex) == 0x0A8) ? 1 : -1];
typedef char nt_size_chan_sex[(sizeof(((struct chan *)0)->sex) == 1) ? 1 : -1];
typedef char nt_offset_chan_song_asked[(offsetof(struct chan, song_asked) == 0x0A9) ? 1 : -1];
typedef char nt_size_chan_song_asked[(sizeof(((struct chan *)0)->song_asked) == 1) ? 1 : -1];
typedef char nt_offset_chan_day_stamp[(offsetof(struct chan, day_stamp) == 0x0AA) ? 1 : -1];
typedef char nt_size_chan_day_stamp[(sizeof(((struct chan *)0)->day_stamp) == 2) ? 1 : -1];
typedef char nt_offset_chan_romance_count[(offsetof(struct chan, romance_count) == 0x0AC) ? 1 : -1];
typedef char nt_size_chan_romance_count[(sizeof(((struct chan *)0)->romance_count) == 2) ? 1 : -1];
typedef char nt_offset_chan_why[(offsetof(struct chan, why) == 0x0AE) ? 1 : -1];
typedef char nt_size_chan_why[(sizeof(((struct chan *)0)->why) == 2) ? 1 : -1];
typedef char nt_offset_chan_on_now[(offsetof(struct chan, on_now) == 0x0B0) ? 1 : -1];
typedef char nt_size_chan_on_now[(sizeof(((struct chan *)0)->on_now) == 1) ? 1 : -1];
typedef char nt_offset_chan_on_now_day[(offsetof(struct chan, on_now_day) == 0x0B2) ? 1 : -1];
typedef char nt_size_chan_on_now_day[(sizeof(((struct chan *)0)->on_now_day) == 2) ? 1 : -1];
typedef char nt_offset_chan_time_len[(offsetof(struct chan, time_len) == 0x0B4) ? 1 : -1];
typedef char nt_size_chan_time_len[(sizeof(((struct chan *)0)->time_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_time_text[(offsetof(struct chan, time_text) == 0x0B5) ? 1 : -1];
typedef char nt_size_chan_time_text[(sizeof(((struct chan *)0)->time_text) == 5) ? 1 : -1];
typedef char nt_offset_chan_skill_class[(offsetof(struct chan, skill_class) == 0x0BA) ? 1 : -1];
typedef char nt_size_chan_skill_class[(sizeof(((struct chan *)0)->skill_class) == 1) ? 1 : -1];
typedef char nt_offset_chan_horse[(offsetof(struct chan, horse) == 0x0BC) ? 1 : -1];
typedef char nt_size_chan_horse[(sizeof(((struct chan *)0)->horse) == 2) ? 1 : -1];
typedef char nt_offset_chan_love_len[(offsetof(struct chan, love_len) == 0x0BE) ? 1 : -1];
typedef char nt_size_chan_love_len[(sizeof(((struct chan *)0)->love_len) == 1) ? 1 : -1];
typedef char nt_offset_chan_love[(offsetof(struct chan, love) == 0x0BF) ? 1 : -1];
typedef char nt_size_chan_love[(sizeof(((struct chan *)0)->love) == 25) ? 1 : -1];
typedef char nt_offset_chan_spouse[(offsetof(struct chan, spouse) == 0x0D8) ? 1 : -1];
typedef char nt_size_chan_spouse[(sizeof(((struct chan *)0)->spouse) == 2) ? 1 : -1];
typedef char nt_offset_chan_children[(offsetof(struct chan, children) == 0x0DA) ? 1 : -1];
typedef char nt_size_chan_children[(sizeof(((struct chan *)0)->children) == 2) ? 1 : -1];
typedef char nt_offset_chan_dragon_kills[(offsetof(struct chan, dragon_kills) == 0x0DC) ? 1 : -1];
typedef char nt_size_chan_dragon_kills[(sizeof(((struct chan *)0)->dragon_kills) == 2) ? 1 : -1];
typedef char nt_offset_chan_dk_skill[(offsetof(struct chan, dk_skill) == 0x0DE) ? 1 : -1];
typedef char nt_size_chan_dk_skill[(sizeof(((struct chan *)0)->dk_skill) == 1) ? 1 : -1];
typedef char nt_offset_chan_mystic_skill[(offsetof(struct chan, mystic_skill) == 0x0DF) ? 1 : -1];
typedef char nt_size_chan_mystic_skill[(sizeof(((struct chan *)0)->mystic_skill) == 1) ? 1 : -1];
typedef char nt_offset_chan_thief_skill[(offsetof(struct chan, thief_skill) == 0x0E0) ? 1 : -1];
typedef char nt_size_chan_thief_skill[(sizeof(((struct chan *)0)->thief_skill) == 1) ? 1 : -1];
typedef char nt_offset_chan_dk_uses[(offsetof(struct chan, dk_uses) == 0x0E1) ? 1 : -1];
typedef char nt_size_chan_dk_uses[(sizeof(((struct chan *)0)->dk_uses) == 1) ? 1 : -1];
typedef char nt_offset_chan_mystic_uses[(offsetof(struct chan, mystic_uses) == 0x0E2) ? 1 : -1];
typedef char nt_size_chan_mystic_uses[(sizeof(((struct chan *)0)->mystic_uses) == 1) ? 1 : -1];
typedef char nt_offset_chan_thief_uses[(offsetof(struct chan, thief_uses) == 0x0E3) ? 1 : -1];
typedef char nt_size_chan_thief_uses[(sizeof(((struct chan *)0)->thief_uses) == 1) ? 1 : -1];
typedef char nt_offset_chan_fairy[(offsetof(struct chan, fairy) == 0x0E4) ? 1 : -1];
typedef char nt_size_chan_fairy[(sizeof(((struct chan *)0)->fairy) == 1) ? 1 : -1];
typedef char nt_offset_chan_married_to[(offsetof(struct chan, married_to) == 0x0E6) ? 1 : -1];
typedef char nt_size_chan_married_to[(sizeof(((struct chan *)0)->married_to) == 2) ? 1 : -1];
typedef char nt_offset_chan_transfers_today[(offsetof(struct chan, transfers_today) == 0x0E8) ? 1 : -1];
typedef char nt_size_chan_transfers_today[(sizeof(((struct chan *)0)->transfers_today) == 4) ? 1 : -1];
typedef char nt_offset_chan_player_kills[(offsetof(struct chan, player_kills) == 0x0EC) ? 1 : -1];
typedef char nt_size_chan_player_kills[(sizeof(((struct chan *)0)->player_kills) == 2) ? 1 : -1];
typedef char nt_offset_chan_weird_event[(offsetof(struct chan, weird_event) == 0x0EE) ? 1 : -1];
typedef char nt_size_chan_weird_event[(sizeof(((struct chan *)0)->weird_event) == 2) ? 1 : -1];
typedef char nt_offset_chan_tip_due[(offsetof(struct chan, tip_due) == 0x0F0) ? 1 : -1];
typedef char nt_size_chan_tip_due[(sizeof(((struct chan *)0)->tip_due) == 1) ? 1 : -1];
typedef char nt_offset_chan_mail_sent[(offsetof(struct chan, mail_sent) == 0x0F1) ? 1 : -1];
typedef char nt_size_chan_mail_sent[(sizeof(((struct chan *)0)->mail_sent) == 1) ? 1 : -1];
typedef char nt_offset_chan_expert_mode[(offsetof(struct chan, expert_mode) == 0x0F2) ? 1 : -1];
typedef char nt_size_chan_expert_mode[(sizeof(((struct chan *)0)->expert_mode) == 1) ? 1 : -1];
typedef char nt_offset_chan_new_stat2[(offsetof(struct chan, new_stat2) == 0x0F3) ? 1 : -1];
typedef char nt_size_chan_new_stat2[(sizeof(((struct chan *)0)->new_stat2) == 1) ? 1 : -1];
typedef char nt_offset_chan_new_stat3[(offsetof(struct chan, new_stat3) == 0x0F4) ? 1 : -1];
typedef char nt_size_chan_new_stat3[(sizeof(((struct chan *)0)->new_stat3) == 1) ? 1 : -1];
typedef char nt_offset_lent_name[(offsetof(struct lent, name) == 0x000) ? 1 : -1];
typedef char nt_size_lent_name[(sizeof(((struct lent *)0)->name) == 21) ? 1 : -1];
typedef char nt_offset_lent_sex[(offsetof(struct lent, sex) == 0x015) ? 1 : -1];
typedef char nt_size_lent_sex[(sizeof(((struct lent *)0)->sex) == 1) ? 1 : -1];
typedef char nt_offset_lent_userid[(offsetof(struct lent, userid) == 0x016) ? 1 : -1];
typedef char nt_size_lent_userid[(sizeof(((struct lent *)0)->userid) == 30) ? 1 : -1];
typedef char nt_offset_lent_experience[(offsetof(struct lent, experience) == 0x034) ? 1 : -1];
typedef char nt_size_lent_experience[(sizeof(((struct lent *)0)->experience) == 4) ? 1 : -1];
typedef char nt_offset_lent_romance_count[(offsetof(struct lent, romance_count) == 0x038) ? 1 : -1];
typedef char nt_size_lent_romance_count[(sizeof(((struct lent *)0)->romance_count) == 2) ? 1 : -1];
typedef char nt_offset_lent_level[(offsetof(struct lent, level) == 0x03A) ? 1 : -1];
typedef char nt_size_lent_level[(sizeof(((struct lent *)0)->level) == 2) ? 1 : -1];
typedef char nt_offset_lent_player_kills[(offsetof(struct lent, player_kills) == 0x03C) ? 1 : -1];
typedef char nt_size_lent_player_kills[(sizeof(((struct lent *)0)->player_kills) == 2) ? 1 : -1];
typedef char nt_offset_lent_skill_class[(offsetof(struct lent, skill_class) == 0x03E) ? 1 : -1];
typedef char nt_size_lent_skill_class[(sizeof(((struct lent *)0)->skill_class) == 1) ? 1 : -1];
typedef char nt_offset_lent_room_rented[(offsetof(struct lent, room_rented) == 0x03F) ? 1 : -1];
typedef char nt_size_lent_room_rented[(sizeof(((struct lent *)0)->room_rented) == 1) ? 1 : -1];
typedef char nt_offset_lent_dead[(offsetof(struct lent, dead) == 0x040) ? 1 : -1];
typedef char nt_size_lent_dead[(sizeof(((struct lent *)0)->dead) == 1) ? 1 : -1];
typedef char nt_offset_lent_dk_skill[(offsetof(struct lent, dk_skill) == 0x041) ? 1 : -1];
typedef char nt_size_lent_dk_skill[(sizeof(((struct lent *)0)->dk_skill) == 1) ? 1 : -1];
typedef char nt_offset_lent_mystic_skill[(offsetof(struct lent, mystic_skill) == 0x042) ? 1 : -1];
typedef char nt_size_lent_mystic_skill[(sizeof(((struct lent *)0)->mystic_skill) == 1) ? 1 : -1];
typedef char nt_offset_lent_thief_skill[(offsetof(struct lent, thief_skill) == 0x043) ? 1 : -1];
typedef char nt_size_lent_thief_skill[(sizeof(((struct lent *)0)->thief_skill) == 1) ? 1 : -1];
typedef char nt_offset_lent_dragon_kills[(offsetof(struct lent, dragon_kills) == 0x044) ? 1 : -1];
typedef char nt_size_lent_dragon_kills[(sizeof(((struct lent *)0)->dragon_kills) == 2) ? 1 : -1];
typedef char nt_offset_lent_spouse[(offsetof(struct lent, spouse) == 0x046) ? 1 : -1];
typedef char nt_size_lent_spouse[(sizeof(((struct lent *)0)->spouse) == 2) ? 1 : -1];
typedef char nt_offset_lent_in_game[(offsetof(struct lent, in_game) == 0x048) ? 1 : -1];
typedef char nt_size_lent_in_game[(sizeof(((struct lent *)0)->in_game) == 1) ? 1 : -1];
typedef char nt_offset_cfg_game_days[(offsetof(struct cfg, game_days) == 0x000) ? 1 : -1];
typedef char nt_size_cfg_game_days[(sizeof(((struct cfg *)0)->game_days) == 2) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x002[(offsetof(struct cfg, unused_0x002) == 0x002) ? 1 : -1];
typedef char nt_size_cfg_unused_0x002[(sizeof(((struct cfg *)0)->unused_0x002) == 4) ? 1 : -1];
typedef char nt_offset_cfg_last_maint_day[(offsetof(struct cfg, last_maint_day) == 0x008) ? 1 : -1];
typedef char nt_size_cfg_last_maint_day[(sizeof(((struct cfg *)0)->last_maint_day) == 4) ? 1 : -1];
typedef char nt_offset_cfg_forest_per_day[(offsetof(struct cfg, forest_per_day) == 0x00C) ? 1 : -1];
typedef char nt_size_cfg_forest_per_day[(sizeof(((struct cfg *)0)->forest_per_day) == 4) ? 1 : -1];
typedef char nt_offset_cfg_player_per_day[(offsetof(struct cfg, player_per_day) == 0x010) ? 1 : -1];
typedef char nt_size_cfg_player_per_day[(sizeof(((struct cfg *)0)->player_per_day) == 4) ? 1 : -1];
typedef char nt_offset_cfg_transfers_per_day[(offsetof(struct cfg, transfers_per_day) == 0x014) ? 1 : -1];
typedef char nt_size_cfg_transfers_per_day[(sizeof(((struct cfg *)0)->transfers_per_day) == 4) ? 1 : -1];
typedef char nt_offset_cfg_transfer_limit[(offsetof(struct cfg, transfer_limit) == 0x018) ? 1 : -1];
typedef char nt_size_cfg_transfer_limit[(sizeof(((struct cfg *)0)->transfer_limit) == 4) ? 1 : -1];
typedef char nt_offset_cfg_inactive_days[(offsetof(struct cfg, inactive_days) == 0x01C) ? 1 : -1];
typedef char nt_size_cfg_inactive_days[(sizeof(((struct cfg *)0)->inactive_days) == 4) ? 1 : -1];
typedef char nt_offset_cfg_reg_code[(offsetof(struct cfg, reg_code) == 0x020) ? 1 : -1];
typedef char nt_size_cfg_reg_code[(sizeof(((struct cfg *)0)->reg_code) == 4) ? 1 : -1];
typedef char nt_offset_cfg_sysop_key[(offsetof(struct cfg, sysop_key) == 0x024) ? 1 : -1];
typedef char nt_size_cfg_sysop_key[(sizeof(((struct cfg *)0)->sysop_key) == 12) ? 1 : -1];
typedef char nt_offset_cfg_free_key[(offsetof(struct cfg, free_key) == 0x030) ? 1 : -1];
typedef char nt_size_cfg_free_key[(sizeof(((struct cfg *)0)->free_key) == 12) ? 1 : -1];
typedef char nt_offset_cfg_unused_key[(offsetof(struct cfg, unused_key) == 0x03C) ? 1 : -1];
typedef char nt_size_cfg_unused_key[(sizeof(((struct cfg *)0)->unused_key) == 12) ? 1 : -1];
typedef char nt_offset_cfg_crippled_key[(offsetof(struct cfg, crippled_key) == 0x048) ? 1 : -1];
typedef char nt_size_cfg_crippled_key[(sizeof(((struct cfg *)0)->crippled_key) == 12) ? 1 : -1];
typedef char nt_offset_cfg_unused_text[(offsetof(struct cfg, unused_text) == 0x054) ? 1 : -1];
typedef char nt_size_cfg_unused_text[(sizeof(((struct cfg *)0)->unused_text) == 80) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x0A2[(offsetof(struct cfg, unused_0x0A2) == 0x0A4) ? 1 : -1];
typedef char nt_size_cfg_unused_0x0A2[(sizeof(((struct cfg *)0)->unused_0x0A2) == 1) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x0A4[(offsetof(struct cfg, unused_0x0A4) == 0x0A5) ? 1 : -1];
typedef char nt_size_cfg_unused_0x0A4[(sizeof(((struct cfg *)0)->unused_0x0A4) == 1) ? 1 : -1];
typedef char nt_offset_cfg_max_players[(offsetof(struct cfg, max_players) == 0x0A6) ? 1 : -1];
typedef char nt_size_cfg_max_players[(sizeof(((struct cfg *)0)->max_players) == 2) ? 1 : -1];
typedef char nt_offset_cfg_ad_days[(offsetof(struct cfg, ad_days) == 0x0A8) ? 1 : -1];
typedef char nt_size_cfg_ad_days[(sizeof(((struct cfg *)0)->ad_days) == 2) ? 1 : -1];
typedef char nt_offset_cfg_credit_rate[(offsetof(struct cfg, credit_rate) == 0x0AA) ? 1 : -1];
typedef char nt_size_cfg_credit_rate[(sizeof(((struct cfg *)0)->credit_rate) == 2) ? 1 : -1];
typedef char nt_offset_cfg_tourney_days[(offsetof(struct cfg, tourney_days) == 0x0AC) ? 1 : -1];
typedef char nt_size_cfg_tourney_days[(sizeof(((struct cfg *)0)->tourney_days) == 4) ? 1 : -1];
typedef char nt_offset_cfg_tourney_prize[(offsetof(struct cfg, tourney_prize) == 0x0B0) ? 1 : -1];
typedef char nt_size_cfg_tourney_prize[(sizeof(((struct cfg *)0)->tourney_prize) == 80) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x100[(offsetof(struct cfg, unused_0x100) == 0x100) ? 1 : -1];
typedef char nt_size_cfg_unused_0x100[(sizeof(((struct cfg *)0)->unused_0x100) == 1) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x102[(offsetof(struct cfg, unused_0x102) == 0x101) ? 1 : -1];
typedef char nt_size_cfg_unused_0x102[(sizeof(((struct cfg *)0)->unused_0x102) == 1) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x104[(offsetof(struct cfg, unused_0x104) == 0x102) ? 1 : -1];
typedef char nt_size_cfg_unused_0x104[(sizeof(((struct cfg *)0)->unused_0x104) == 2) ? 1 : -1];
typedef char nt_offset_cfg_unused_0x106[(offsetof(struct cfg, unused_0x106) == 0x104) ? 1 : -1];
typedef char nt_size_cfg_unused_0x106[(sizeof(((struct cfg *)0)->unused_0x106) == 2) ? 1 : -1];
typedef char nt_offset_cfg_strip_word_1[(offsetof(struct cfg, strip_word_1) == 0x106) ? 1 : -1];
typedef char nt_size_cfg_strip_word_1[(sizeof(((struct cfg *)0)->strip_word_1) == 20) ? 1 : -1];
typedef char nt_offset_cfg_strip_word_2[(offsetof(struct cfg, strip_word_2) == 0x11A) ? 1 : -1];
typedef char nt_size_cfg_strip_word_2[(sizeof(((struct cfg *)0)->strip_word_2) == 20) ? 1 : -1];
typedef char nt_offset_cfg_strip_word_3[(offsetof(struct cfg, strip_word_3) == 0x12E) ? 1 : -1];
typedef char nt_size_cfg_strip_word_3[(sizeof(((struct cfg *)0)->strip_word_3) == 20) ? 1 : -1];
typedef char nt_offset_cfg_strip_word_4[(offsetof(struct cfg, strip_word_4) == 0x142) ? 1 : -1];
typedef char nt_size_cfg_strip_word_4[(sizeof(((struct cfg *)0)->strip_word_4) == 20) ? 1 : -1];
typedef char nt_offset_cfg_strip_word_5[(offsetof(struct cfg, strip_word_5) == 0x156) ? 1 : -1];
typedef char nt_size_cfg_strip_word_5[(sizeof(((struct cfg *)0)->strip_word_5) == 20) ? 1 : -1];
typedef char nt_offset_cfg_swear_public[(offsetof(struct cfg, swear_public) == 0x16A) ? 1 : -1];
typedef char nt_size_cfg_swear_public[(sizeof(((struct cfg *)0)->swear_public) == 1) ? 1 : -1];
typedef char nt_offset_cfg_swear_mail[(offsetof(struct cfg, swear_mail) == 0x16B) ? 1 : -1];
typedef char nt_size_cfg_swear_mail[(sizeof(((struct cfg *)0)->swear_mail) == 1) ? 1 : -1];
typedef char nt_offset_cfg_kid_age[(offsetof(struct cfg, kid_age) == 0x16C) ? 1 : -1];
typedef char nt_size_cfg_kid_age[(sizeof(((struct cfg *)0)->kid_age) == 2) ? 1 : -1];
typedef char nt_offset_cfg_banned_key[(offsetof(struct cfg, banned_key) == 0x16E) ? 1 : -1];
typedef char nt_size_cfg_banned_key[(sizeof(((struct cfg *)0)->banned_key) == 12) ? 1 : -1];
typedef char nt_offset_cfg_crippled_level[(offsetof(struct cfg, crippled_level) == 0x17A) ? 1 : -1];
typedef char nt_size_cfg_crippled_level[(sizeof(((struct cfg *)0)->crippled_level) == 2) ? 1 : -1];
typedef char nt_offset_cfg_busy_out[(offsetof(struct cfg, busy_out) == 0x17C) ? 1 : -1];
typedef char nt_size_cfg_busy_out[(sizeof(((struct cfg *)0)->busy_out) == 1) ? 1 : -1];
typedef char nt_offset_cfg_unused_long_text[(offsetof(struct cfg, unused_long_text) == 0x17D) ? 1 : -1];
typedef char nt_size_cfg_unused_long_text[(sizeof(((struct cfg *)0)->unused_long_text) == 3785) ? 1 : -1];
typedef char nt_offset_enemy_name_len[(offsetof(struct enemy, name_len) == 0x000) ? 1 : -1];
typedef char nt_size_enemy_name_len[(sizeof(((struct enemy *)0)->name_len) == 1) ? 1 : -1];
typedef char nt_offset_enemy_name_text[(offsetof(struct enemy, name_text) == 0x001) ? 1 : -1];
typedef char nt_size_enemy_name_text[(sizeof(((struct enemy *)0)->name_text) == 60) ? 1 : -1];
typedef char nt_offset_enemy_strength[(offsetof(struct enemy, strength) == 0x040) ? 1 : -1];
typedef char nt_size_enemy_strength[(sizeof(((struct enemy *)0)->strength) == 4) ? 1 : -1];
typedef char nt_offset_enemy_gold[(offsetof(struct enemy, gold) == 0x044) ? 1 : -1];
typedef char nt_size_enemy_gold[(sizeof(((struct enemy *)0)->gold) == 4) ? 1 : -1];
typedef char nt_offset_enemy_attack_len[(offsetof(struct enemy, attack_len) == 0x048) ? 1 : -1];
typedef char nt_size_enemy_attack_len[(sizeof(((struct enemy *)0)->attack_len) == 1) ? 1 : -1];
typedef char nt_offset_enemy_attack[(offsetof(struct enemy, attack) == 0x049) ? 1 : -1];
typedef char nt_size_enemy_attack[(sizeof(((struct enemy *)0)->attack) == 60) ? 1 : -1];
typedef char nt_offset_enemy_experience[(offsetof(struct enemy, experience) == 0x088) ? 1 : -1];
typedef char nt_size_enemy_experience[(sizeof(((struct enemy *)0)->experience) == 4) ? 1 : -1];
typedef char nt_offset_enemy_hit_points[(offsetof(struct enemy, hit_points) == 0x08C) ? 1 : -1];
typedef char nt_size_enemy_hit_points[(sizeof(((struct enemy *)0)->hit_points) == 4) ? 1 : -1];
typedef char nt_offset_enemy_death_len[(offsetof(struct enemy, death_len) == 0x090) ? 1 : -1];
typedef char nt_size_enemy_death_len[(sizeof(((struct enemy *)0)->death_len) == 1) ? 1 : -1];
typedef char nt_offset_enemy_death_text[(offsetof(struct enemy, death_text) == 0x091) ? 1 : -1];
typedef char nt_size_enemy_death_text[(sizeof(((struct enemy *)0)->death_text) == 100) ? 1 : -1];
#endif
#else
#ifndef LORD_H
#define LORD_H

/* GCOMM.H defines END as a key code; RTSLORD.H uses END as a message number */
#undef END

/*
The number of this game, as a string.  It is put after the name in every
file name and greeting ("RTSLORD%s\\PLAYER.DAT", "T-LORD%s ..."), so that
game 2 keeps its files in RTSLORD2 beside the first game's RTSLORD.  The
first game, RTSLORD.DLL, has "" here; nothing else in the two sources
differs.
*/
#define GAME_NO "2"

/*--- records --------------------------------------------------------------*/

/*
One 3-byte entry of the four tables of 400 entries at ds5:0050, 0500,
09B0 and 0E60: a word (0xFFFF when free) and a flag byte.
*/
struct slot3 {  /* table entry, 3                    */
  int list_idx; /* +0x000  list index ranked here, -1 free */
  char used;    /* +0x002  1 once the entry was picked */
};

/*
The record of one player (0x4B0 bytes); ptrblok(plrblock,n) hands out
one per channel, and curplr and othplr point at the current one and
another.  The fields are named from the way the code uses them; the gaps
and the fields nothing reads are called unused_.  Three words are reused
by unrelated screens and have an alias for each use after the record.
*/
struct plyr {               /* player record, 1200               */
  int unused_0x000;         /* +0x000  cleared at logon, never read */
  char typed_text[400];     /* +0x002  last line typed, no colours */
  char menu_keys[30];       /* +0x192  letters the menu accepts  */
  char saved_keys[30];      /* +0x1B0  menu_keys saved over a pause */
  char name[21];            /* +0x1CE  game name, C string       */
  char page_file[30];       /* +0x1E3  text file being paged     */
  char work_file[30];       /* +0x201  file name of the typed message */
  int page_lines;           /* +0x21F  lines of page_file already shown */
  int question_lines;       /* +0x221  lines of a question file shown */
  long transfer_gold;       /* +0x223  gold of a bank transfer    */
  char unused_0x227[2];     /* +0x227  filler, never touched */
  int message_substt;       /* +0x229  sub-state saved by message input */
  int message_kind;         /* +0x22B  1 announcement, 2 mail, 3 dirt */
  int acct;                 /* +0x22D  account number (PLAYER.DAT)*/
  int mail_step;            /* +0x22F  1 quote?, 2 answer, 3 typing */
  int skip_next_key;        /* +0x231  1: ignore next key; never set to 1 */
  int half_damage;          /* +0x233  1: the blow is halved     */
  int prompt_msg;           /* +0x235  message number of the prompt */
  int unused_msg_flag;      /* +0x237  cleared after a message, never read */
  int pause_due;            /* +0x239  1: a pause follows the screen */
  int mail_paging;          /* +0x23B  1: mail pages are being shown */
  int collecting_reply;     /* +0x23D  1: reply text is collected */
  int mail_started;         /* +0x23F  1 after the first mail line */
  int bellow_pending;       /* +0x241  1: a shout is being typed */
  int user_substt;          /* +0x243  copy of usrptr->substt    */
  int pause_substt;         /* +0x245  sub-state saved over a pause */
  int search_acct;          /* +0x247  next account in a name search */
  int at_pause;             /* +0x249  1: waiting at a pause     */
  int master_str_gain;      /* +0x24B  strength the master gives; see aliases */
  int master_def_gain;      /* +0x24D  defense the master gives; see aliases */
  int master_hp_gain;       /* +0x24F  hp the master gives; see aliases */
  long master_exp;          /* +0x251  experience the master needs */
  long item_price;          /* +0x255  price of the weapon or armour */
  int item_power;           /* +0x259  strength or defense of the item */
  char unused_0x25B[2];     /* +0x25B  filler, never touched */
  long item_num;            /* +0x25D  weapon or armour number    */
  char last_key;            /* +0x261  last key typed            */
  int in_fight;             /* +0x262  1: in a player fight      */
  int reread_record;        /* +0x264  1: read the record again  */
  int challenger;           /* +0x266  1: started the fight      */
  int has_killed;           /* +0x268  1: killed a player        */
  int skip_forest;          /* +0x26A  1: show CLEAR, not FOREST */
  int fairy;                /* +0x26C  1: the player holds a fairy */
  char arrived_at[6];       /* +0x26E  arrival time text, or "hell " */
  int list_pos;             /* +0x274  position in a long list, -1 start */
  char unused_0x276;        /* +0x276  filler, never touched */
  int acct_b;               /* +0x277  account number of chan_b  */
  int foe_chan;             /* +0x279  channel number of the opponent */
  int state;                /* +0x27B  game state number of the player */
  int unused_bellow_flag;   /* +0x27D  cleared when a shout ends, never read */
  int name_search;          /* +0x27F  5 while a player is searched for */
  int mail_acct;            /* +0x281  account of the mail addressee */
  char unused_0x283[2];     /* +0x283  filler, never touched */
  int unum;                 /* +0x285  user number of the player */
  char unused_0x287[300];   /* +0x287  filler, never touched */
  long unused_0x3B3;        /* +0x3B3  cleared at logon, never read */
  char unused_0x3B7[2];     /* +0x3B7  filler, never touched */
  char editor_key;          /* +0x3B9  sysop editor option letter */
  int draw_screen;          /* +0x3BA  1: draw the screen next   */
  int input_mode;           /* +0x3BC  0, 1 key, 2 line, 3 prompt */
  char foe_name[61];        /* +0x3BE  name of the opponent      */
  long foe_strength;        /* +0x3FB  strength of the opponent   */
  long foe_gold;            /* +0x3FF  gold the winner takes      */
  char unused_0x403;        /* +0x403  filler, never touched */
  char foe_attack[61];      /* +0x404  name of the opponent's attack */
  long foe_exp;             /* +0x441  experience the winner gets */
  long foe_hp;              /* +0x445  hit points of the opponent */
  char foe_death_text[101]; /* +0x449  text shown when the foe dies */
  int foe_defense;          /* +0x4AE  defense of the opponent   */
};

/* what the three reused words of struct plyr hold on other screens */
#define brew_amount   master_str_gain /* points a brew adds, 2 gems each */
#define whisper_acct  master_str_gain /* account last whispered to, -1 none */
#define riddle_number master_def_gain /* the old man's secret number */
#define guess_count   master_hp_gain  /* guesses made at that number */
#define gamble_game   master_hp_gain  /* 1 hide and seek, 2 the brew bet */
#define igm_count     master_hp_gain  /* add-on games (IGMs) listed so far */

/*
The 0xEC-byte record the module keeps per channel (alczer(nterms*0xEC)
at start-up); chan_a and chan_b point at the one of the current
channel.
*/
struct chan {           /* channel record, 236               */
  char name_len;        /* +0x000  game name: length byte    */
  char name[20];        /* +0x001  game name text (Pascal)   */
  char userid_len;      /* +0x015  BBS user-id: length byte  */
  char userid[50];      /* +0x016  BBS user-id text (Pascal) */
  int hit_points;       /* +0x048  current hit points        */
  int bad;              /* +0x04A  author: not used */
  int rate;             /* +0x04C  author: not used */
  int max_hit_points;   /* +0x04E  maximum hit points        */
  int weapon_num;       /* +0x050  weapon number, 0 fists    */
  char weapon_len;      /* +0x052  weapon name: length byte  */
  char weapon[20];      /* +0x053  weapon name text (Pascal) */
  int master_tired;     /* +0x067  5 after losing to the master */
  int forest_fights;    /* +0x069  forest fights left today  */
  int player_fights;    /* +0x06B  player fights left today  */
  long gold;            /* +0x06D  gold in hand              */
  long bank_gold;       /* +0x071  gold in the bank          */
  int defense;          /* +0x075  defense figure            */
  int strength;         /* +0x077  attack strength           */
  int charm;            /* +0x079  charm rating              */
  int dragon_fought;    /* +0x07B  1: dragon attacked today  */
  int flirted;          /* +0x07D  5 after flirting today    */
  int level;            /* +0x07F  level, 1 to 12 */
  int last_day;         /* +0x081  day last played           */
  char armour_len;      /* +0x083  armour name: length byte  */
  char armour[20];      /* +0x084  armour name text (Pascal) */
  int armour_num;       /* +0x098  armour number, 0 none     */
  char dead;            /* +0x09A  5 dead, 0 alive           */
  char room_rented;     /* +0x09B  5 when a room is rented   */
  int gems;             /* +0x09C  gems carried              */
  long experience;      /* +0x09E  experience points         */
  char sex;             /* +0x0A2  0 male, 5 female          */
  char song_asked;      /* +0x0A3  5 after asking for a song today */
  int day_stamp;        /* +0x0A4  day of the last dead check */
  int romance_count;    /* +0x0A6  romantic acts             */
  int why;              /* +0x0A8  author: not used yet */
  char on_now;          /* +0x0AA  author: is player on?  never read here */
  int on_now_day;       /* +0x0AB  author (m_time): day on_now last used */
  char time_len;        /* +0x0AD  time stamp: length byte   */
  char time_text[5];    /* +0x0AE  time of creation HH:MM (Pascal) */
  char skill_class;     /* +0x0B3  class 1, 2 or 3           */
  int horse;            /* +0x0B4  1 when the player owns a horse */
  char love_len;        /* +0x0B6  love text: length byte, never read */
  char love[25];        /* +0x0B7  love text (Pascal); author: not used */
  int spouse;           /* +0x0D0  list index of the spouse, -1 none */
  int children;         /* +0x0D2  number of children        */
  int dragon_kills;     /* +0x0D4  times the Red Dragon was slain */
  char dk_skill;        /* +0x0D6  death knight skill points */
  char mystic_skill;    /* +0x0D7  mystic skill points       */
  char thief_skill;     /* +0x0D8  thieving skill points     */
  char dk_uses;         /* +0x0D9  death knight uses left today */
  char mystic_uses;     /* +0x0DA  mind power left today     */
  char thief_uses;      /* +0x0DB  thieving uses left today  */
  char fairy;           /* +0x0DC  author: not used yet; see plyr.fairy */
  int married_to;       /* +0x0DD  author: same as married?  see spouse */
  long transfers_today; /* +0x0DF  bank transfers sent today */
  int player_kills;     /* +0x0E3  players killed            */
  int weird_event;      /* +0x0E5  author (v3): 5 forces a forest event */
  char tip_due;         /* +0x0E7  1 when the tip of the day is due */
  char mail_sent;       /* +0x0E8  5: romantic mail sent today */
  char expert_mode;     /* +0x0E9  1 in expert mode          */
  char new_stat2;       /* +0x0EA  author: spare, never read */
  char new_stat3;       /* +0x0EB  author: spare, never read */
};

/*
One of the 400 entries of the list lordlist (ds5:2872), indexed by
imul with 0x4A.
*/
struct lent {        /* list entry, 74                    */
  char name[21];     /* +0x000  game name, C string       */
  char sex;          /* +0x015  copy of the sex byte      */
  char userid[30];   /* +0x016  BBS user-id, C string     */
  long experience;   /* +0x034  copy of experience        */
  int romance_count; /* +0x038  copy of romance_count     */
  int level;         /* +0x03A  level, from record +0x7F  */
  int player_kills;  /* +0x03C  copy of player_kills      */
  char skill_class;  /* +0x03E  copy of skill_class       */
  char room_rented;  /* +0x03F  copy of room_rented       */
  char dead;         /* +0x040  copy of dead              */
  char dk_skill;     /* +0x041  copy of dk_skill          */
  char mystic_skill; /* +0x042  copy of mystic_skill      */
  char thief_skill;  /* +0x043  copy of thief_skill       */
  int dragon_kills;  /* +0x044  copy of dragon_kills      */
  int spouse;        /* +0x046  copy of spouse            */
  int in_game;       /* +0x048  1 while the player is in the game */
};

/*
The record of LORDCFG.DAT (0x104B bytes): the sysop settings, among them
the registration data.  Read and written whole by 2:0D75.
*/
struct cfg {              /* configuration record, 4171        */
  int game_days;          /* +0x000  days since the game started */
  char unused_0x002[4];   /* +0x002  filler, never touched */
  long last_maint_day;    /* +0x006  day of the last maintenance */
  long forest_per_day;    /* +0x00A  forest fights a day       */
  long player_per_day;    /* +0x00E  player fights a day       */
  long transfers_per_day; /* +0x012  bank transfers a day      */
  long transfer_limit;    /* +0x016  most gold in one transfer */
  long inactive_days;     /* +0x01A  days until idle players go */
  long reg_code;          /* +0x01E  registration code entered */
  char sysop_key[12];     /* +0x022  key for the sysop menu     */
  char free_key[12];      /* +0x02E  key to play for free      */
  char unused_key[12];    /* +0x03A  third key name, set to SYSOP, never read */
  char crippled_key[12];  /* +0x046  key that limits the level */
  char unused_text[80];   /* +0x052  text, set empty, never read */
  int unused_0x0A2;       /* +0x0A2  set to 0, never read */
  int unused_0x0A4;       /* +0x0A4  set to 1, never read */
  int max_players;        /* +0x0A6  most players, 400         */
  int ad_days;            /* +0x0A8  days the logon ads run    */
  int credit_rate;        /* +0x0AA  credits a minute          */
  long tourney_days;      /* +0x0AC  days the tournament lasts */
  char tourney_prize[80]; /* +0x0B0  tournament prize text     */
  int unused_0x100;       /* +0x100  set to 0, never read */
  int unused_0x102;       /* +0x102  set to 0, never read */
  int unused_0x104;       /* +0x104  set to -1, never read */
  int unused_0x106;       /* +0x106  set to -1, never read */
  char strip_word_1[20];  /* +0x108  word to strip from input  */
  char strip_word_2[20];  /* +0x11C  word to strip from input  */
  char strip_word_3[20];  /* +0x130  word to strip from input  */
  char strip_word_4[20];  /* +0x144  word to strip from input  */
  char strip_word_5[20];  /* +0x158  word to strip from input  */
  int swear_public;       /* +0x16C  1: swear patrol on public input */
  int swear_mail;         /* +0x16E  1: swear patrol on mail   */
  int kid_age;            /* +0x170  kid mode age, 0 off       */
  char banned_key[12];    /* +0x172  key that bars play        */
  int crippled_level;     /* +0x17E  level cap for the key     */
  int busy_out;           /* +0x180  1: busy out while playing */
  char unused_long_text[3785]; /* +0x182  text, set empty, never read */
};

/*
The record of LENEMY.DAT (0xEF bytes) that 4:5242 reads into ds5:9D1E:
three 0x45-byte lines of text.
*/
struct enemy {          /* enemy record, 239                 */
  char name_len;        /* +0x000  name: length byte         */
  char name_text[60];   /* +0x001  name text (Pascal)        */
  long strength;        /* +0x03D  strength of the blow      */
  long gold;            /* +0x041  gold carried              */
  char attack_len;      /* +0x045  attack text: length byte  */
  char attack[60];      /* +0x046  attack text (Pascal)      */
  long experience;      /* +0x082  experience given          */
  long hit_points;      /* +0x086  hit points                */
  char death_len;       /* +0x08A  death text: length byte   */
  char death_text[100]; /* +0x08B  death text (Pascal)       */
};

/*--- variables the objects share ------------------------------------------*/

/* defined in RTSLORD.C (data segment 5) */
#ifndef RTSLORD_OWNER /* RTSLORD.C defines them */

extern int ver_major;                   /* version, major part: init        */
                                        /*   stores 1 (2:1043), printed as  */
                                        /*   V%d.%d                         */
extern int ver_minor;                   /* version, minor part: init        */
                                        /*   stores 26 (2:1049)             */
extern int barmaid_mate;                /* a word set to -1 at 2:00B5 and   */
                                        /*   list index of the player       */
                                        /*   married to the barmaid (4:1897)*/
extern int bard_mate;                   /* a word set to 0 at 2:00BB,       */
                                        /*   list index of the bard's mate  */
                                        /*   (4:1DBB, 3:32BD)               */
extern struct slot3 warrior_ranks[400]; /* table of 400 entries of 3 bytes  */
                                        /*   (word, byte) used by 4:7BCC    */
extern struct slot3 field_ranks[400];   /* table of 400 entries of 3 bytes  */
                                        /*   used by 4:08DF                 */
extern struct slot3 inn_ranks[400];     /* table of 400 entries of 3 bytes  */
                                        /*   used by 4:10BB                 */
extern struct slot3 hero_ranks[400];    /* table of 400 entries of 3 bytes  */
                                        /*   used by 3:C7E7                 */
extern struct chan* chan_base_a;        /* alczer(nterms*0xEC), one         */
                                        /*   channel record per channel     */
                                        /*   (2:12A1)                       */
extern struct chan* chan_base_b;        /* a second alczer(nterms*0xEC)     */
                                        /*   array (2:12BC)                 */
extern struct chan* chan_a;             /* pointer to the current channel   */
                                        /*   record (les in 301 places of   */
                                        /*   seg2)                          */
extern struct chan* chan_b;             /* pointer to a second channel      */
                                        /*   record (les in 96 places of    */
                                        /*   seg2)                          */
extern struct chan* oth_chan;           /* chan_base_a+othusn, stored at    */
                                        /*   2:0222; copied into a local at */
                                        /*   2:0268                         */
extern struct cfg lordcfg;              /* configuration record of          */
                                        /*   LORDCFG.DAT (fread/fwrite      */
                                        /*   0x104B at 2:0F61)              */
extern struct lent lordlist[400];       /* list of 400 entries of 0x4A      */
                                        /*   bytes (imul 0x4A in 2:0376 and */
                                        /*   others)                        */
extern char buf9c12[256];               /* text buffer of 256 bytes (first  */
                                        /*   byte tested in 109 places)     */
extern char* plrblock;                  /* alcblok(nterms,0x4B0): the       */
                                        /*   player records,                */
                                        /*   ptrblok(plrblock,n) (2:1284,   */
extern struct plyr* curplr;             /* pointer to the current player    */
                                        /*   record (les in 722 places of   */
                                        /*   seg2)                          */
extern struct plyr* othplr;             /* pointer to another player        */
                                        /*   record (les in 48 places of    */
                                        /*   seg2)                          */
extern struct enemy enemyrec;           /* record of LENEMY.DAT (fread      */
                                        /*   0xEF at 4:5308)                */
extern int modnum;                      /* register_module result           */
                                        /*   (2:11C4), the module number of */
                                        /*   the game                       */
extern int last_acct;                   /* number of the last account:      */
                                        /*   PLAYER.DAT holds this plus one */
                                        /*   records; -1 when there is none */
                                        /*   (set at 2:00F7, 2:12DA)        */
extern int acct_cnt;                    /* accounts that hold a name; -1    */
                                        /*   when there is no PLAYER.DAT    */
                                        /*   (set at 2:00AF, 2:00FD)        */

#endif

/*--- RTSLORD.C (start-up, files, helpers, menus) --------------------------*/

char* pascal_to_c_string(char* dst, unsigned char len, char* src);
char* pad_colored_text(char* text, int width);
void load_player_file(void);
char file_exists(char* path);
void refresh_list_from_chan_a(void);
char* format_with_commas(long num);
void refresh_list_from_chan_b(void);
void select_current_user(void);
void add_player_account(void);
void EXPORT init__rtslord(void);
int copy_text_return_len(char* dst, char* src);
int game_logon_routine(void);
int game_logoff_routine(void);
char filter_keystroke(int chan, int c);
void set_new_player_defaults(struct chan* rec);
char* strip_color_codes(char* text);
int show_text_file_page(char* fname);
void save_config_file(void);
void log_separator_line(void);
int list_flag_set(int idx);
int find_player_by_account(int acct_no);
int find_player_by_partner(int acct_no);
void flush_output(int unum);
void show_own_fight_status(void);
char* colour_to_ansi_buf1(char* text);
char* colour_to_ansi_buf2(char* text);
int resolve_fight_outcome(void);
void monster_hits_back(void);
int fight_round_key_command(void);
void prompt_for_player_name(void);
void show_sysop_player_edit(void);
int message_text_input(void);
int igm_manager_command(void);
int main_menu_command(void);
void send_jabber_message(char* text, int to_index);
void send_action_to_others(char* text);
void send_action_to_everyone(char* text);
void show_jabber_room_members(void);
int start_jabber_challenge(void);
int intro_menu_command(void);
int game_hangup_routine(void);
void bellow_to_everyone(void);
void player_leaves_realm(void);
int game_input_routine(void);
void game_shutdown_routine(void);
int redisplay_prompt_for_user(void);
void show_prompt_with_figures(int unum);
void set_menu_keys_for_state(void);

/*--- RTSLORD2.C (places, shops, registration) -----------------------------*/

void append_character(char* text, char c);
int weapon_shop(void);
char* reverse_text(char* text);
int confirm_press_statement(void);
int build_press_statement(void);
int press_statement_entry(void);
int daily_log_screens(void);
int training_master_hall(void);
int mystical_skills_menu(void);
int rent_room_at_inn(void);
int is_forbidden_game_name(void);
int confirm_name_change(void);
void save_player_from_chan_b(void);
int bard_menu(void);
int violet_flirt_menu(void);
int bard_flirt_menu(void);
int ask_new_game_name(void);
int pay_for_name_change(void);
void announce_jabber_arrival(char* fmt);
int ask_player_sex(void);
int confirm_inn_attack(void);
void delete_file_if_present(char* path);
int sysop_config_editor(void);
void read_player_record(void);
int sysop_swear_editor(void);
int sysop_keys_editor(void);
int sysop_player_editor(void);
int inn_look_for_warrior(void);
int confirm_new_character(void);
int inn_creep_upstairs_offer(void);
int old_man_inn_event(void);
int death_knight_court_event(void);
int old_man_number_test(void);
int thieves_guild_entrance(void);
int choose_childhood_class(void);
int armour_shop(void);
int user_is_kid(void);
int answer_romantic_mail(void);
int send_romantic_mail(void);
int romance_action_menu(void);
void show_status_with_skills(void);
int fairy_glade_blessing(void);
int brew_menu(void);
int ask_gems_for_brew(void);
int red_dragon_lair_menu(void);
int ask_make_announcement(void);
int ending_story_pages(void);
void show_heroes_list(void);
int tavern_talk_menu(void);
char* random_greeting(void);
void append_text_to_file(char* txt, char* path);
void append_to_lognow_file(char* txt);
void read_random_text_line(char* path, char* line_buf);
void raise_class_skill(void);
void copy_file(char* src_path, char* dst_path);
void append_file(char* dst_path, char* src_path);
void random_forest_event(void);
int check_activation_code(long code);
int trim_file_to_last_lines(char* path, int keep);
void save_print_buffer_to_file(char* pbuf, char* path);
void show_gory_finishing_blow(char* foe_name, char* weapon);
void show_cunning_finishing_move(char* foe_name, char* weapon);
void clean_player_text(char* txt);
void replace_word_in_text(char* find_str, char* repl, char* txt);
void filter_rude_words(char* txt);

/*--- RTSLORD3.C (online list, the inn and its chat room) ------------------*/

void show_online_list(void);
void show_field_people_list(void);
void show_inn_people_list(void);
void write_spouse_news(void);
int marriage_bedroom_scene(void);
void list_marriages(void);
int bar_conversation(void);
int darkcloak_tavern(void);
int gamble_with_old_man(void);
int chance_pick_career(void);
int talk_with_chance(void);
void show_old_mans_rankings(void);
void armour_table(int armour, char* name, long* price, int* defence);
void weapon_table(int weapon, char* name, long* price, int* power);
int bank_menu(void);
int start_forest_fight(int area);
void describe_looks(int sex, int charm, char* text);
int healer_menu(void);
int sysop_editor_menu(void);
int bar_wisdom_wall(void);
int inn_menu(void);
int find_king_or_queen(char* out);
void show_warrior_list(void);
int sysop_cleanup_menu(void);
int jabber_room_command(void);

#endif
#endif
