/***************************************************************************
 *                                                                         *
 *   RTSLORD3.C                                                            *
 *                                                                         *
 *   The third object of the door game: the lists of players, the inn      *
 *   and its chat room (the jabber room), the daily news about the         *
 *   married characters, the bank, the healer, the sysop menus and the     *
 *   descriptions of a character's looks.  It has no variables of its      *
 *   own; the shared ones come from lord.h, and its data segment holds     *
 *   only the literals of its code.                                        *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#ifdef GCWINNT
#include "LORD.H"
#include "RTSLORD.H"
#else
#include "lord.h"
#include "rtslord.h"
#endif

#ifdef GCWINNT
/*
The online list: shows every player who is in the game right now.  The
first message of the list is shown, then every user line is looked at in
turn (othusp and othusn walk the line table).  A player whose game name,
with the colour codes taken out, is longer than two characters gets one
line: the name is padded to a fixed width, a marker character is chosen
from the list entry (a blank, or an F when the entry's flag is set) and
the place where the player is now is worked out from the player's state
words (+0x27B for the inn chat room, otherwise the sub-state +0x243), the
default being the adventuring text; a player who is inside another
module is shown as in an IGM.  The line gives the marker, the padded
name, the time field (+0x26E), the level and the place.
*/
#else
/*
The online list: shows every player who is in the game right now.  The
first message of the list is shown, then every user line is looked at in
turn (othusp and othusn walk the line table).  A player whose game name,
with the colour codes taken out, is longer than two characters gets one
line: the name is padded to a fixed width, a marker character is chosen
from the list entry (a blank, or an F when the entry's flag is set) and
the place where the player is now is worked out from the player's state
words (+0x27B for the inn chat room, otherwise the sub-state +0x243), the
default being the adventuring text; a player who is inside another
module is shown as in an IGM.  The line gives the marker, the padded
name, the time field (+0x26E), the level and the place.
*/
#endif
/* List online players with their level and current activity. */
void show_online_list(void) /* show the online list                 */
{
#ifdef GCWINNT
  volatile int unused1, unused2, unused3;
#endif
  char marker; /* roster marker printed before the character name */
  char name_ansi[150]; /* display name with ANSI colour sequences */
  char name_pad[150]; /* name padded to the display width */
  char where[150]; /* formatted description of the player's location */

  /* the heading, then every user line in turn */
#ifndef GCWINNT
  othusp = user;
#endif
  prfmsg(WHOSON);
  for (othusn = 0; othusn < nterms; othusn++) {
    othuap = uacoff(othusn);
#ifdef GCWINNT

#else
    othexp = extoff(othusn);
#endif
    othplr = ptrblok(plrblock, othusn);
    /* skip players whose name is two characters or less */
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      strcpy(name_pad, pad_colored_text(othplr->name, 26));
      strcpy(name_ansi, colour_to_ansi_buf1(name_pad));
      /* marker: blank, or F when the list entry's flag is set */
      if (lordlist[othplr->acct].sex == 0) {
        marker = ' ';
      } else {
        marker = 'F';
      }
      /* where the player is, from the state words */
      strcpy(where, colour_to_ansi_buf1("`2(`0Adventuring`2)"));
      /* the inn chat room is told by the state word at +0x27B */
      if (othplr->state == 195) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Jabbering in Inn`2)"));
      }
      if (othplr->state == 196) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Dueling in Inn!`2)"));
      }
      /* then the sub-state (+0x243) names the place: town and inn */
      if (othplr->user_substt == 68) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Banking`2)"));
      }
      if (othplr->user_substt == 61) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Healers`2)"));
      }
      /* more places, by the screen the player is in */
      if (othplr->user_substt == 282) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Town Square`2)"));
      }
      if (othplr->user_substt == 20) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Reading Newspaper`2)"));
      }
      if (othplr->user_substt == 207) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Inn`2)"));
      }
      /* tested again with other colours (sic): the later text wins */
      if (othplr->user_substt == 68) {
        strcpy(where, colour_to_ansi_buf1("`2(`$Banking`2)"));
      }
      if (othplr->user_substt == 61) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Healers`2)"));
      }
      /* the flirting states */
      if (othplr->user_substt == 83) {
        strcpy(where, colour_to_ansi_buf1("`2(`#Flirting`2)"));
      }
      if (othplr->user_substt == 82) {
        strcpy(where, colour_to_ansi_buf1("`2(`#Flirting`2)"));
      }
      /* waking up and the two shops */
      if (othplr->user_substt == 92) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Waking Up`2)"));
      }
      if (othplr->user_substt == 98) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Looking At Armour`2)"));
      }
      if (othplr->user_substt == 105) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Looking At Weapons`2)"));
      }
      /* what the player is doing at the inn */
      if (othplr->user_substt == 113) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Writing Something`2)"));
      }
      if (othplr->user_substt == 167) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Eating At Inn`2)"));
      }
      if (othplr->user_substt == 154) {
        strcpy(where, colour_to_ansi_buf1("`2(`1Sneaking At Inn`2)"));
      }
      if (othplr->user_substt == 168) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Training`2)"));
      }
      /* name change, the cave and magic */
      if (othplr->user_substt == 150) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Changing Name`2)"));
      }
      if (othplr->user_substt == 250) {
        strcpy(where, colour_to_ansi_buf1("`2(`0At Hidden Cave`2)"));
      }
      if (othplr->user_substt == 212) {
        strcpy(where, colour_to_ansi_buf1("`2(`5Using Magic`2)"));
      }
      /* the bard and the Violet scenes */
      if (othplr->user_substt == 366) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Listening To Bard`2)"));
      }
      if (othplr->user_substt == 341) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Flirting With Bard`2)"));
      }
      if (othplr->user_substt == 315) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Talking To Violet`2)"));
      }
      /* the Darkcloak and the hall of honor */
      if (othplr->user_substt == 269) {
        strcpy(where, colour_to_ansi_buf1("`2(`0At Darkcloak`2)"));
      }
      if (othplr->user_substt == 24) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Hall Of Honor`2)"));
      }
      /* the forest states share one text */
      if (othplr->user_substt == 293) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Forest`2)"));
      }
      /* more places, by the screen the player is in */
      if (othplr->user_substt == 295) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Forest`2)"));
      }
      if (othplr->user_substt == 298) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Forest`2)"));
      }
      if (othplr->user_substt == 304) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Forest`2)"));
      }
      if (othplr->user_substt == 308) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Forest`2)"));
      }
      /* fighting and the fields */
      if (othplr->user_substt == 229) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Fighting`2)"));
      }
      if (othplr->user_substt == 59) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In Fields`2)"));
      }
      /* two more Darkcloak states */
      if (othplr->user_substt == 26) {
        strcpy(where, colour_to_ansi_buf1("`2(`0At Darkcloak`2)"));
      }
      if (othplr->user_substt == 267) {
        strcpy(where, colour_to_ansi_buf1("`2(`0At Darkcloak`2)"));
      }
      /* last, the inn again and the standings */
      if (othplr->user_substt == 23) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Sneaking At Inn`2)"));
      }
      if (othplr->user_substt == 21) {
        strcpy(where, colour_to_ansi_buf1("`2(`0Studying Standings`2)"));
      }
#ifndef GCWINNT
      if (othusp->state != modnum) {
        strcpy(where, colour_to_ansi_buf1("`2(`0In an IGM`2)"));
      }
#endif
      /* the list line itself */
      prf(colour_to_ansi_buf1(
              "`#%c `0%s`2arrived at     `0%s`2    L`% %-2d  %s\n"),
          marker, name_pad, othplr->arrived_at, lordlist[othplr->acct].level,
          where);
    }
    /* next user line */
    othusp++;
  }
}

#ifdef GCWINNT
/*
The list "People in the field", 18 or 20 names to a page (prompt
0x2F).  It is the twin of the list of heroes (3:C7E7) and of the inn
list that follows (4:10BB).  The first time (+0x274 of the player
record is -1) it shows the heading (LISTSLAU, with the game version),
clears the 401 entries of the table at ds5:0500 and ranks the players:
for each rank it picks the list entry that is not yet used, is not
hidden (a player who is in the fields, sub-state 0x3B, does not see
entries whose +0x40 is 5, or whose +0x3F is 5 and which are not on line),
has a name of three letters or more and has the highest figure at
+0x34, and writes its index into the table.  Then a page is shown,
starting at the position kept in +0x274: for each player a line WHOBDY
with the marker, the class letter, the name, the figure, the level, the
alive or dead state, the classes in which the player reached the top
levels and a mark for the players who are on line now.  Q, or the end
of the list, leaves: +0x274 is set back to -1, the sub-state saved at
+0x245 returns and the menu keys are restored.  A long list asks for a
key to go on (PAUSE1).
(sic) BCC32 note: the page size and a constant zero are the two
elements of one local array, as in 3:C7E7, and the tests that skip an
entry form one condition: separate "continue" statements made the
compiler keep the entry's address in a register (4:10BB).
*/
#else
/*
The list "People in the field", 18 or 20 names to a page (prompt
0x2F).  It is the twin of the list of heroes (3:C7E7) and of the inn
list that follows (4:10BB).  The first time (+0x274 of the player
record is -1) it shows the heading (LISTSLAU, with the game version),
clears the 401 entries of the table at ds5:0500 and ranks the players:
for each rank it picks the list entry that is not yet used, is not
hidden (a player who is in the fields, sub-state 0x3B, does not see
entries whose +0x40 is 5, or whose +0x3F is 5 and which are not on line),
has a name of three letters or more and has the highest figure at
+0x34, and writes its index into the table.  Then a page is shown,
starting at the position kept in +0x274: for each player a line WHOBDY
with the marker, the class letter, the name, the figure, the level, the
alive or dead state, the classes in which the player reached the top
levels and a mark for the players who are on line now.  Q, or the end
of the list, leaves: +0x274 is set back to -1, the sub-state saved at
+0x245 returns and the menu keys are restored.  A long list asks for a
key to go on (PAUSE1).
Compiler note: the page size and a constant zero are the two
elements of one local array, as in 3:C7E7, and the tests that skip an
entry form one condition: separate "continue" statements made the
compiler keep the entry's address in a register (4:10BB).
*/
#endif
/* Page through players staying in the fields. */
void show_field_people_list(void) /* list: people in the field            */
{
#ifdef GCWINNT
  do {
    register int i;
    int j, best;             /* rank, scan index, best entry  */
    char kind[10], mark[10]; /* class colour and letter, flag */
    long bestval;            /* best figure so far            */
    int zero, page;          /* [0] a zero, [1] names a page  */
    char tint[20], online[20], score_txt[20];
    char name_txt[150], rank_txt[100], state_txt[20];
#else
  int i, j, best;          /* rank, scan index, best entry  */
  char kind[10], mark[10]; /* class colour and letter, flag */
  long bestval;            /* best figure so far            */
  int page[2];             /* [0] a zero, [1] names a page  */
  char tint[20], online[20], score_txt[20]; /* colour prefix used in the output */
  char name_txt[150], rank_txt[100], state_txt[20]; /* character name as display text */
#endif

#ifdef GCWINNT
    /* twenty names to a page, the keys M and Q, prompt 0x2F */
    page = 20;
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    curplr->prompt_msg = 47;
    curplr->last_key = 0xFF;
    if (curplr->list_pos == -1) {
      /* first page: clear the table and rank the players */
      prfmsg(LISTSLAU, ver_major, ver_minor);
      for (i = 0; i <= 400; i++) {
        field_ranks[i].list_idx = -1;
        field_ranks[i].used = 0;
      }
      if (last_acct == 0) {
        i = 0;
        goto show_entry; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_entry). */
      }
      /* rank: for each place pick the best unused entry */
      for (i = 0; i <= acct_cnt - 1; i++) {
        bestval = 0L;
        best = -1;
        /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
        for (j = 0; j <= last_acct; j++) {
          if (field_ranks[j].used != 1 &&
              (curplr->pause_substt != 0x3B || lordlist[j].dead != 5) &&
              (curplr->pause_substt != 0x3B || lordlist[j].room_rented != 5 ||
               list_flag_set(j) != 0) &&
              strlen(lordlist[j].name) >= 3 && lordlist[j].experience > bestval) {
            bestval = lordlist[j].experience;
            best = j;
          }
        }
        /* rank i is that entry */
        field_ranks[i].list_idx = best;
        field_ranks[best].used = 1;
        curplr->list_pos = 0;
        page = 18;
      }
    } else {
      prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
#else
  /* twenty names to a page, the keys M and Q, prompt 0x2F */
  page[1] = 20;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "MQ");
  curplr->prompt_msg = 47;
  curplr->last_key = 0xFF;
  if (curplr->list_pos == -1) {
    /* first page: clear the table and rank the players */
    prfmsg(LISTSLAU, ver_major, ver_minor);
    for (i = 0; i <= 400; i++) {
      field_ranks[i].list_idx = -1;
      field_ranks[i].used = 0;
#endif
    }
#ifdef GCWINNT
    /* work out how many names this page shows */
    zero = 0;
    if (acct_cnt - 1 - zero - curplr->list_pos <= page) {
      page = acct_cnt - 1 - zero - curplr->list_pos;
#else
    if (last_acct == 0) {
      i = 0;
      goto show_entry;
#endif
    }
#ifdef GCWINNT
    if (buf9c12[0] == 'Q' || curplr->list_pos >= acct_cnt - 1 - zero) {
      /* done: forget the position and return to the saved sub-state */
      curplr->list_pos = -1;
      usrptr->substt = curplr->pause_substt;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      strcpy(curplr->menu_keys, curplr->saved_keys);
      return;
    } else {
      for (j = curplr->list_pos; curplr->list_pos + page >= j; j++) {
        i = field_ranks[j].list_idx;
      show_entry:
        /* the colour and the letter of the class */
        strcpy(tint, colour_to_ansi_buf1("`2"));
        if (lordlist[i].skill_class == 1) {
          strcpy(kind, colour_to_ansi_buf1("`0D"));
#else
    /* rank: for each place pick the best unused entry */
    for (i = 0; i <= acct_cnt - 1; i++) {
      bestval = 0L;
      best = -1;
      /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
      for (j = 0; j <= last_acct; j++) {
        if (field_ranks[j].used != 1 &&
            (curplr->pause_substt != 0x3B || lordlist[j].dead != 5) &&
            (curplr->pause_substt != 0x3B || lordlist[j].room_rented != 5 ||
             list_flag_set(j) != 0) &&
            strlen(lordlist[j].name) >= 3 && lordlist[j].experience > bestval) {
          bestval = lordlist[j].experience;
          best = j;
#endif
        }
#ifdef GCWINNT
        if (lordlist[i].skill_class == 2) {
          strcpy(kind, colour_to_ansi_buf1("`5M"));
        }
        if (lordlist[i].skill_class == 3) {
          strcpy(kind, colour_to_ansi_buf1("`1T"));
        }
        if (lordlist[i].sex == 5) {
          strcpy(mark, "F");
        }
        if (lordlist[i].sex == 0) {
          strcpy(mark, " ");
        }
        /* the figure, the name and the state as text */
        strcpy(score_txt, format_with_commas(lordlist[i].experience));
        strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
        strcpy(name_txt, colour_to_ansi_buf1(name_txt));
        /* alive or dead, padded to 6 */
        strcpy(state_txt, "Sick");
        if (lordlist[i].dead == 0) {
          strcpy(state_txt, "`%Alive");
        } else {
          strcpy(state_txt, "`4Dead");
        }
        strcpy(state_txt, pad_colored_text(state_txt, 6));
        strcpy(state_txt, colour_to_ansi_buf1(state_txt));
        /* the levels reached in each class, padded to 7 */
        strcpy(rank_txt, "");
        /* a mark for each skill: bright from 40, normal from 20, blank
         below */
        if ((unsigned char)lordlist[i].dk_skill > 39) {
          strcat(rank_txt, "`%D ");
        }
        if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
            (unsigned char)lordlist[i].dk_skill < 40) {
          strcat(rank_txt, "`0D ");
        }
        if ((unsigned char)lordlist[i].dk_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 39) {
          strcat(rank_txt, "`%M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
            (unsigned char)lordlist[i].mystic_skill < 40) {
          strcat(rank_txt, "`5M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 39) {
          strcat(rank_txt, "`%T ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
            (unsigned char)lordlist[i].thief_skill < 40) {
          strcat(rank_txt, "`1T ");
        }
        if ((unsigned char)lordlist[i].thief_skill < 20) {
          strcat(rank_txt, "  ");
        }
        strcpy(rank_txt, pad_colored_text(rank_txt, 7));
        /* mark the players who are on line, then print the line */
        strcpy(online, "");
        if (list_flag_set(i)) {
          strcpy(online, colour_to_ansi_buf1("`bOn"));
        }
        if (i <= -1) {
          goto leave; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (leave). */
        }
        prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
               l2as((long)lordlist[i].level), rank_txt, state_txt, online);
#endif
      }
#ifdef GCWINNT
      /* step to the next page */
      curplr->list_pos = curplr->list_pos + page;
      curplr->list_pos++;
      if (acct_cnt >= 18) {
        break;
      }
#else
      /* rank i is that entry */
      field_ranks[i].list_idx = best;
      field_ranks[best].used = 1;
      curplr->list_pos = 0;
      page[1] = 18;
#endif
    }
#ifdef GCWINNT
  leave:
    /* done: forget the position and return to the saved sub-state */
    curplr->list_pos = -1;
    usrptr->substt = curplr->pause_substt;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    strcpy(curplr->menu_keys, curplr->saved_keys);
    return;

  } while (0);

#else
  } else {
    prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
  }
  /* work out how many names this page shows */
  page[0] = 0;
  if (acct_cnt - 1 - curplr->list_pos <= page[1]) {
    page[1] = acct_cnt - 1 - curplr->list_pos;
  }
  if (buf9c12[0] != 'Q' && curplr->list_pos < acct_cnt - 1 - page[0]) {
    for (j = curplr->list_pos; curplr->list_pos + page[1] >= j; j++) {
      i = field_ranks[j].list_idx;
    show_entry:
      /* the colour and the letter of the class */
      strcpy(tint, colour_to_ansi_buf1("`2"));
      if (lordlist[i].skill_class == 1) {
        strcpy(kind, colour_to_ansi_buf1("`0D"));
      }
      if (lordlist[i].skill_class == 2) {
        strcpy(kind, colour_to_ansi_buf1("`5M"));
      }
      if (lordlist[i].skill_class == 3) {
        strcpy(kind, colour_to_ansi_buf1("`1T"));
      }
      if (lordlist[i].sex == 5) {
        strcpy(mark, "F");
      }
      if (lordlist[i].sex == 0) {
        strcpy(mark, " ");
      }
      /* the figure, the name and the state as text */
      strcpy(score_txt, format_with_commas(lordlist[i].experience));
      strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
      strcpy(name_txt, colour_to_ansi_buf1(name_txt));
      /* alive or dead, padded to 6 */
      strcpy(state_txt, "Sick");
      if (lordlist[i].dead == 0) {
        strcpy(state_txt, "`%Alive");
      } else {
        strcpy(state_txt, "`4Dead");
      }
      strcpy(state_txt, pad_colored_text(state_txt, 6));
      strcpy(state_txt, colour_to_ansi_buf1(state_txt));
      /* the levels reached in each class, padded to 7 */
      strcpy(rank_txt, "");
      /* a mark for each skill: bright from 40, normal from 20, blank
         below */
      if ((unsigned char)lordlist[i].dk_skill > 39) {
        strcat(rank_txt, "`%D ");
      }
      if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
          (unsigned char)lordlist[i].dk_skill < 40) {
        strcat(rank_txt, "`0D ");
      }
      if ((unsigned char)lordlist[i].dk_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 39) {
        strcat(rank_txt, "`%M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
          (unsigned char)lordlist[i].mystic_skill < 40) {
        strcat(rank_txt, "`5M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 39) {
        strcat(rank_txt, "`%T ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
          (unsigned char)lordlist[i].thief_skill < 40) {
        strcat(rank_txt, "`1T ");
      }
      if ((unsigned char)lordlist[i].thief_skill < 20) {
        strcat(rank_txt, "  ");
      }
      strcpy(rank_txt, pad_colored_text(rank_txt, 7));
      /* mark the players who are on line, then print the line */
      strcpy(online, "");
      if (list_flag_set(i)) {
        strcpy(online, colour_to_ansi_buf1("`bOn"));
      }
      if (i <= -1) {
        goto leave;
      }
      prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
             l2as((long)lordlist[i].level), rank_txt, state_txt, online);
    }
    /* step to the next page */
    curplr->list_pos = curplr->list_pos + page[1];
    curplr->list_pos++;
    if (acct_cnt >= 18) {
      goto more;
    }
  }
leave:
  /* done: forget the position and return to the saved sub-state */
  curplr->list_pos = -1;
  usrptr->substt = curplr->pause_substt;
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  strcpy(curplr->menu_keys, curplr->saved_keys);
  return;
more:
#endif
  /* more to see: send the page and wait for a key */
  flush_output(usrnum);
  prfmsg(PAUSE1);
}

#ifdef GCWINNT
/*
The list "People in the Inn": the twin of the function above with the
heading LISTINN, the table at ds5:09B0 and other rules for skipping an
entry: a list entry is left out when its +0x40 is 5, when its +0x3F is 0,
or when its +0x3F is 5 and the player is on line.  The other steps are
the same: rank by the figure at +0x34, show a page of WHOBDY lines, step
on with PAUSE1, and put back the sub-state saved at +0x245 at the end.
*/
#else
/*
The list "People in the Inn": the twin of the function above with the
heading LISTINN, the table at ds5:09B0 and other rules for skipping an
entry: a list entry is left out when its +0x40 is 5, when its +0x3F is 0,
or when its +0x3F is 5 and the player is on line.  The other steps are
the same: rank by the figure at +0x34, show a page of WHOBDY lines, step
on with PAUSE1, and put back the sub-state saved at +0x245 at the end.
*/
#endif
/* Page through players staying at the inn. */
void show_inn_people_list(void) /* list: people in the inn              */
{
#ifdef GCWINNT
  do {
    register int i;
    int j, best;             /* rank, scan index, best entry  */
    char kind[10], mark[10]; /* class colour and letter, flag */
    long bestval;            /* best figure so far            */
    int zero, page;          /* [0] a zero, [1] names a page  */
    char tint[20], online[20], score_txt[20];
    char name_txt[150], rank_txt[100], state_txt[20];
#else
  int i, j, best;          /* rank, scan index, best entry  */
  char kind[10], mark[10]; /* class colour and letter, flag */
  long bestval;            /* best figure so far            */
  int page[2];             /* [0] a zero, [1] names a page  */
  char tint[20], online[20], score_txt[20]; /* colour prefix used in the output */
  char name_txt[150], rank_txt[100], state_txt[20]; /* character name as display text */
#endif

#ifdef GCWINNT
    /* twenty names to a page, the keys M and Q, prompt 0x2F */
    page = 20;
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    curplr->prompt_msg = 47;
    curplr->last_key = 0xFF;
    if (curplr->list_pos == -1) {
      /* first page: clear the table and rank the players */
      prfmsg(LISTINN, ver_major, ver_minor);
      for (i = 0; i <= 400; i++) {
        inn_ranks[i].list_idx = -1;
        inn_ranks[i].used = 0;
      }
      if (last_acct == 0) {
        i = 0;
        goto show_entry; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_entry). */
      }
      /* rank: for each place pick the best unused entry */
      for (i = 0; i <= acct_cnt - 1; i++) {
        bestval = 0L;
        best = -1;
        /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
        for (j = 0; j <= last_acct; j++) {
          if (inn_ranks[j].used != 1 && lordlist[j].dead != 5 &&
              lordlist[j].room_rented != 0 &&
              (lordlist[j].room_rented != 5 || list_flag_set(j) == 0) &&
              strlen(lordlist[j].name) >= 3 && lordlist[j].experience > bestval) {
            bestval = lordlist[j].experience;
            best = j;
          }
        }
        /* rank i is that entry */
        inn_ranks[i].list_idx = best;
        inn_ranks[best].used = 1;
        curplr->list_pos = 0;
        page = 18;
      }
    } else {
      prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
#else
  /* twenty names to a page, the keys M and Q, prompt 0x2F */
  page[1] = 20;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "MQ");
  curplr->prompt_msg = 47;
  curplr->last_key = 0xFF;
  if (curplr->list_pos == -1) {
    /* first page: clear the table and rank the players */
    prfmsg(LISTINN, ver_major, ver_minor);
    for (i = 0; i <= 400; i++) {
      inn_ranks[i].list_idx = -1;
      inn_ranks[i].used = 0;
#endif
    }
#ifdef GCWINNT
    /* work out how many names this page shows */
    zero = 0;
    if (acct_cnt - 1 - zero - curplr->list_pos <= page) {
      page = acct_cnt - 1 - zero - curplr->list_pos;
#else
    if (last_acct == 0) {
      i = 0;
      goto show_entry;
#endif
    }
#ifdef GCWINNT
    if (buf9c12[0] == 'Q' || curplr->list_pos >= acct_cnt - 1 - zero) {
      /* done: forget the position and return to the saved sub-state */
      curplr->list_pos = -1;
      usrptr->substt = curplr->pause_substt;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      strcpy(curplr->menu_keys, curplr->saved_keys);
      return;
    } else {
      for (j = curplr->list_pos; curplr->list_pos + page >= j; j++) {
        i = inn_ranks[j].list_idx;
      show_entry:
        /* the colour and the letter of the class */
        strcpy(tint, colour_to_ansi_buf1("`2"));
        if (lordlist[i].skill_class == 1) {
          strcpy(kind, colour_to_ansi_buf1("`0D"));
#else
    /* rank: for each place pick the best unused entry */
    for (i = 0; i <= acct_cnt - 1; i++) {
      bestval = 0L;
      best = -1;
      /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
      for (j = 0; j <= last_acct; j++) {
        if (inn_ranks[j].used != 1 && lordlist[j].dead != 5 &&
            lordlist[j].room_rented != 0 &&
            (lordlist[j].room_rented != 5 || list_flag_set(j) == 0) &&
            strlen(lordlist[j].name) >= 3 && lordlist[j].experience > bestval) {
          bestval = lordlist[j].experience;
          best = j;
#endif
        }
#ifdef GCWINNT
        if (lordlist[i].skill_class == 2) {
          strcpy(kind, colour_to_ansi_buf1("`5M"));
        }
        if (lordlist[i].skill_class == 3) {
          strcpy(kind, colour_to_ansi_buf1("`1T"));
        }
        if (lordlist[i].sex == 5) {
          strcpy(mark, "F");
        }
        if (lordlist[i].sex == 0) {
          strcpy(mark, " ");
        }
        /* the figure, the name and the state as text */
        strcpy(score_txt, format_with_commas(lordlist[i].experience));
        strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
        strcpy(name_txt, colour_to_ansi_buf1(name_txt));
        /* alive or dead, padded to 6 */
        strcpy(state_txt, "Sick");
        if (lordlist[i].dead == 0) {
          strcpy(state_txt, "`%Alive");
        } else {
          strcpy(state_txt, "`4Dead");
        }
        strcpy(state_txt, pad_colored_text(state_txt, 6));
        strcpy(state_txt, colour_to_ansi_buf1(state_txt));
        /* the levels reached in each class, padded to 7 */
        strcpy(rank_txt, "");
        /* a mark for each skill: bright from 40, normal from 20, blank
         below */
        if ((unsigned char)lordlist[i].dk_skill > 39) {
          strcat(rank_txt, "`%D ");
        }
        if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
            (unsigned char)lordlist[i].dk_skill < 40) {
          strcat(rank_txt, "`0D ");
        }
        if ((unsigned char)lordlist[i].dk_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 39) {
          strcat(rank_txt, "`%M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
            (unsigned char)lordlist[i].mystic_skill < 40) {
          strcat(rank_txt, "`5M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 39) {
          strcat(rank_txt, "`%T ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
            (unsigned char)lordlist[i].thief_skill < 40) {
          strcat(rank_txt, "`1T ");
        }
        if ((unsigned char)lordlist[i].thief_skill < 20) {
          strcat(rank_txt, "  ");
        }
        strcpy(rank_txt, pad_colored_text(rank_txt, 7));
        /* mark the players who are on line, then print the line */
        strcpy(online, "");
        if (list_flag_set(i)) {
          strcpy(online, colour_to_ansi_buf1("`bOn"));
        }
        if (i <= -1) {
          goto leave; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (leave). */
        }
        prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
               l2as((long)lordlist[i].level), rank_txt, state_txt, online);
#endif
      }
#ifdef GCWINNT
      /* step to the next page */
      curplr->list_pos = curplr->list_pos + page;
      curplr->list_pos++;
      if (acct_cnt >= 18) {
        break;
      }
#else
      /* rank i is that entry */
      inn_ranks[i].list_idx = best;
      inn_ranks[best].used = 1;
      curplr->list_pos = 0;
      page[1] = 18;
#endif
    }
#ifdef GCWINNT
  leave:
    /* done: forget the position and return to the saved sub-state */
    curplr->list_pos = -1;
    usrptr->substt = curplr->pause_substt;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    strcpy(curplr->menu_keys, curplr->saved_keys);
    return;

  } while (0);

#else
  } else {
    prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
  }
  /* work out how many names this page shows */
  page[0] = 0;
  if (acct_cnt - 1 - curplr->list_pos <= page[1]) {
    page[1] = acct_cnt - 1 - curplr->list_pos;
  }
  if (buf9c12[0] != 'Q' && curplr->list_pos < acct_cnt - 1 - page[0]) {
    for (j = curplr->list_pos; curplr->list_pos + page[1] >= j; j++) {
      i = inn_ranks[j].list_idx;
    show_entry:
      /* the colour and the letter of the class */
      strcpy(tint, colour_to_ansi_buf1("`2"));
      if (lordlist[i].skill_class == 1) {
        strcpy(kind, colour_to_ansi_buf1("`0D"));
      }
      if (lordlist[i].skill_class == 2) {
        strcpy(kind, colour_to_ansi_buf1("`5M"));
      }
      if (lordlist[i].skill_class == 3) {
        strcpy(kind, colour_to_ansi_buf1("`1T"));
      }
      if (lordlist[i].sex == 5) {
        strcpy(mark, "F");
      }
      if (lordlist[i].sex == 0) {
        strcpy(mark, " ");
      }
      /* the figure, the name and the state as text */
      strcpy(score_txt, format_with_commas(lordlist[i].experience));
      strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
      strcpy(name_txt, colour_to_ansi_buf1(name_txt));
      /* alive or dead, padded to 6 */
      strcpy(state_txt, "Sick");
      if (lordlist[i].dead == 0) {
        strcpy(state_txt, "`%Alive");
      } else {
        strcpy(state_txt, "`4Dead");
      }
      strcpy(state_txt, pad_colored_text(state_txt, 6));
      strcpy(state_txt, colour_to_ansi_buf1(state_txt));
      /* the levels reached in each class, padded to 7 */
      strcpy(rank_txt, "");
      /* a mark for each skill: bright from 40, normal from 20, blank
         below */
      if ((unsigned char)lordlist[i].dk_skill > 39) {
        strcat(rank_txt, "`%D ");
      }
      if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
          (unsigned char)lordlist[i].dk_skill < 40) {
        strcat(rank_txt, "`0D ");
      }
      if ((unsigned char)lordlist[i].dk_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 39) {
        strcat(rank_txt, "`%M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
          (unsigned char)lordlist[i].mystic_skill < 40) {
        strcat(rank_txt, "`5M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 39) {
        strcat(rank_txt, "`%T ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
          (unsigned char)lordlist[i].thief_skill < 40) {
        strcat(rank_txt, "`1T ");
      }
      if ((unsigned char)lordlist[i].thief_skill < 20) {
        strcat(rank_txt, "  ");
      }
      strcpy(rank_txt, pad_colored_text(rank_txt, 7));
      /* mark the players who are on line, then print the line */
      strcpy(online, "");
      if (list_flag_set(i)) {
        strcpy(online, colour_to_ansi_buf1("`bOn"));
      }
      if (i <= -1) {
        goto leave;
      }
      prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
             l2as((long)lordlist[i].level), rank_txt, state_txt, online);
    }
    /* step to the next page */
    curplr->list_pos = curplr->list_pos + page[1];
    curplr->list_pos++;
    if (acct_cnt >= 18) {
      goto more;
    }
  }
leave:
  /* done: forget the position and return to the saved sub-state */
  curplr->list_pos = -1;
  usrptr->substt = curplr->pause_substt;
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  strcpy(curplr->menu_keys, curplr->saved_keys);
  return;
more:
#endif
  /* more to see: send the page and wait for a key */
  flush_output(usrnum);
  prfmsg(PAUSE1);
}

#ifdef GCWINNT
/*
The daily news about the two married characters of the game: the
barmaid (the wife) and the bard (the husband).  The game calls it once
the player file has been reloaded.  Each of two words of the data
segment holds the list index of the player who is married to one of
them (-1 when nobody is).  For each such player with a name of three
letters or more, the player's record is read into the second channel
record and a news file for that player (MAIL plus the list index) is
started with a heading.  Then a roll of 10 decides: 1 or 2 gives a
divorce or a departure (the player's charm drops to 50, one field is
set to -1 and the marriage is cleared), and anything else gives one of
four happy events (a quarrel made up, a boy, a girl or a night
together) that pays experience from the player's level and may raise a
counter.  Each event is written twice: as a line of the shared news
log, told about the player, and as lines of the player's own news file,
told to the player.  The record is then saved.
(sic) BCC32 note: the first roll sits in a local that is declared
after the buffers and never read again; the compiler keeps it in a
register (mov dx,ax before the compare), which a bare comparison of the
expression does not give.
*/
#else
/*
The daily news about the two married characters of the game: the
barmaid (the wife) and the bard (the husband).  The game calls it once
the player file has been reloaded.  Each of two words of the data
segment holds the list index of the player who is married to one of
them (-1 when nobody is).  For each such player with a name of three
letters or more, the player's record is read into the second channel
record and a news file for that player (MAIL plus the list index) is
started with a heading.  Then a roll of 10 decides: 1 or 2 gives a
divorce or a departure (the player's charm drops to 50, one field is
set to -1 and the marriage is cleared), and anything else gives one of
four happy events (a quarrel made up, a boy, a girl or a night
together) that pays experience from the player's level and may raise a
counter.  Each event is written twice: as a line of the shared news
log, told about the player, and as lines of the player's own news file,
told to the player.  The record is then saved.
Compiler note: the first roll sits in a local that is declared
after the buffers and never read again; the compiler keeps it in a
register (mov dx,ax before the compare), which a bare comparison of the
expression does not give.
*/
#endif
/* The daily news about the two married characters of the game: the barmaid
 * (the wife) and the bard (the husband). */
void write_spouse_news(void) /* daily news about the spouses         */
{
  int roll;       /* which event happened          */
  long exp;       /* experience paid for it        */
  char path[50];  /* the player's news file        */
  char text[120]; /* one line being built          */
#ifdef GCWINNT
  int pick; /* the roll of 10 (only tested) */
  do {
    do { /* the roll of 10 (only tested)  */
#else
  int pick;       /* the roll of 10 (only tested)  */
#endif

#ifdef GCWINNT
      if (barmaid_mate > -1 && strlen(lordlist[barmaid_mate].name) > 2) {
        curplr->acct_b = barmaid_mate;
        read_player_record();
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, barmaid_mate);
        /* the heading of the news in the player's mail file */
        append_text_to_file("\n  `0Latest news about `#Violet`0, your wife.\n",
                            path);
#else
  if (barmaid_mate > -1 && strlen(lordlist[barmaid_mate].name) > 2) {
    curplr->acct_b = barmaid_mate;
    read_player_record();
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, barmaid_mate);
    /* the heading of the news in the player's mail file */
    append_text_to_file("\n  `0Latest news about `#Violet`0, your wife.\n",
                        path);
    append_text_to_file(
        "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
        "-=-\n",
        path);
    /* a 2 in 10 chance of a divorce or a departure */
    pick = (int)(rand() * 10L / 32768L) + 1;
    if (pick < 3) {
      if ((int)(rand() * 2L / 32768L) + 1 == 1) {
        /* the first divorce story: the spouse is unfaithful */
        sprintf(text,
                "  `r4  `r0  `#Violet`2 divorces `0%s`2 for"
                " sleeping with `4Grizelda`2!  `r4  `r0\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `#Violet`2 got her old barmaid job back!\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
#endif
        append_text_to_file(
#ifdef GCWINNT
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
            "-=-\n",
#else
            "  `2Violet has divorced you because Grizelda said"
            " you did her!  You\n",
#endif
            path);
#ifdef GCWINNT
        /* a 2 in 10 chance of a divorce or a departure */
        pick = random(10) + 1;
        if (pick < 3) {
          if (random(2) + 1 == 1) {
            /* the first divorce story: the spouse is unfaithful */
            sprintf(text,
                    "  `r4  `r0  `#Violet`2 divorces `0%s`2 for"
                    " sleeping with `4Grizelda`2!  `r4  `r0\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            sprintf(text, "  `#Violet`2 got her old barmaid job back!\n");
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2Violet has divorced you because Grizelda said"
                " you did her!  You\n",
                path);
            append_text_to_file("  `2curse Grizelda!  What will people think?\n",
                                path);
            append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
            chan_b->charm = 50;
            chan_b->spouse = -1;
            barmaid_mate = -1;
            save_player_from_chan_b();
            break;
          } else {
            /* the second story: the spouse leaves */
            sprintf(text,
                    "  `r4  `r0  `#Violet`2 has `4LEFT `0%s`2!  `r4"
                    "  `r0\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            sprintf(text,
                    "  `#Violet`2 did it so she could get her old job"
                    " back at the Inn!\n");
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2You hunt around the house for Violet, and all"
                " you find is a note!\n",
                path);
            append_text_to_file(
                "  `2She left you!  She could not resist the"
                " temptation of working at\n",
                path);
            append_text_to_file(
                "  `2the Inn once again.  You try to control your"
                " convulsive sobs.\n",
                path);
            /* the charm falls to 50 and the marriage ends */
            append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
            chan_b->charm = 50;
            chan_b->spouse = -1;
            barmaid_mate = -1;
            save_player_from_chan_b();
            break;
          }
        } else {
          /* one of four happy events, worth experience */
          roll = random(4) + 1;
          exp = chan_b->level * 100;
          if (roll == 1) {
            /* a quarrel is made up: experience for level x 100 */
            sprintf(text,
                    "  `#Violet`2 has `4PMS`2! `0%s`2 is understanding"
                    " and peace\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            sprintf(text, "  `2is restored.  For now.\n");
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2Violet gets angry over little things!  You"
                " realize she has PMS this\n",
                path);
            append_text_to_file(
                "  `2morning.  You treat her gently and calamity is"
                " avoided.\n",
                path);
            sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
          }
          if (roll == 2) {
            /* a boy is born: experience for level x 150 */
            sprintf(text, "  `#Violet`2 bears `0%s`2 a male child.\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2Violet bears you a male child.  You have never"
                " loved her more.\n",
                path);
            exp = chan_b->level * 150;
            sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
            chan_b->children++;
          }
          if (roll == 3) {
            /* a girl is born: experience for level x 50 */
            sprintf(text, "  `#Violet`2 bears `0%s`2 a female child.\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2Violet bears you a female child.  You are a"
                " little disappointed.\n",
                path);
            append_text_to_file(
                "  `2However, you are very pleased she retained her"
                " voluptuous figure.\n",
                path);
            exp = chan_b->level * 50;
            sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
            chan_b->children++;
          }
          if (roll == 4) {
            /* a night together: a counter goes up by 5 */
            sprintf(text,
                    "  `#Violet`2 and `0%s`2 didn't appear to get much"
                    " sleep\n",
                    lordlist[barmaid_mate].name);
            append_to_lognow_file(text);
            sprintf(text, "  `2last night.  The town is mystified.\n");
            append_to_lognow_file(text);
            /* close this entry of the public log */
            log_separator_line();
            append_text_to_file(
                "  `2Violet pleases you in ways you had only"
                " dreamed about. Nothing\n",
                path);
            append_text_to_file(
                "  `2has ever felt so good as your wife giving"
                " herself freely to you.\n",
                path);
            /* the news line shows the experience gained */
            sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
            chan_b->romance_count += 5;
          }
          append_text_to_file(text, path);
          chan_b->experience += exp;
        }
        save_player_from_chan_b();
      }

    } while (0);

    if (bard_mate > -1 && strlen(lordlist[bard_mate].name) > 2) {
      curplr->acct_b = bard_mate;
      read_player_record();
      sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, bard_mate);
      /* the heading of the news in the player's mail file */
      append_text_to_file(
          "\n  `2Latest news about `0Seth Able`2, your husband.\n", path);
      append_text_to_file(
          "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
          "-=-\n",
          path);
      /* a 2 in 10 chance of a divorce or a departure */
      pick = random(10) + 1;
      if (pick < 3) {
        if (random(2) + 1 == 1) {
          /* the first divorce story: the spouse is unfaithful */
          sprintf(text,
                  "  `r4  `r0  `0Seth Able`2 divorces `0%s`2 for"
                  " cheating on him with Barak!`2!  `r4  `r0\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          sprintf(text, "  `0Seth Able`2 now sings a song of woe.\n");
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2Seth Able has divorced you because Barak said"
              " you kissed him!\n",
              path);
          append_text_to_file("  `2You curse Barak!  What will people think?\n",
                              path);
          /* the charm falls to 50 and the marriage ends */
          append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
          chan_b->charm = 50;
          chan_b->spouse = -1;
          bard_mate = -1;
          save_player_from_chan_b();
          break;
        } else {
          /* the second story: the spouse leaves */
          sprintf(text,
                  "  `r4  `r0  `0Seth Able`2 has been`4 BOOTED `2by"
                  " `0%s`2!  `r4  `r0\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          sprintf(text, "  `2Artistic differences are to be blamed.\n");
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2You are getting tired of seeing Seth hang"
              " around the house in his\n",
              path);
          append_text_to_file(
              "  `2underwear 'composing' music.  You tell him to"
              " get a real job.\n",
              path);
          append_text_to_file(
              "  `2There is a fight - and you end up booting this"
              " 'artist'.\n",
              path);
          /* the charm falls to 50 and the marriage ends */
          append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
          chan_b->charm = 50;
          chan_b->spouse = -1;
          bard_mate = -1;
          save_player_from_chan_b();
          break;
        }

#else
        append_text_to_file("  `2curse Grizelda!  What will people think?\n",
                            path);
        append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
        chan_b->charm = 50;
        chan_b->spouse = -1;
        barmaid_mate = -1;
#endif
      } else {
#ifdef GCWINNT
        /* one of four happy events, worth experience */
        roll = random(4) + 1;
        exp = chan_b->level * 100;
        if (roll == 1) {
          /* a quarrel is made up: experience for level x 100 */
          sprintf(text,
                  "  `0%s`2 screams at `0Seth Able`2 for leaving the"
                  " lid up!\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          sprintf(text,
                  "  `0Seth `2is able to calm her down - peace is"
                  " restored.\n");
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2You wake up to find the toilet seat up -"
              " AGAIN!  You scream your\n",
              path);
          append_text_to_file(
              "  `2objections at your man - he promised to be"
              " more carefull in the future.\n",
              path);
          sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        }
        if (roll == 2) {
          /* a boy is born: experience for level x 150 */
          sprintf(text,
                  "  `0%s`2 bears a male child.  `0Seth Able`2 is"
                  " proud.\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2You bear a male child!  Seth Able is extremely"
              " pleased with you.\n",
              path);
          exp = chan_b->level * 150;
          sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
          chan_b->children++;
        }
        if (roll == 3) {
          /* a girl is born: experience for level x 50 */
          sprintf(text,
                  "  `0%s`2 bears a female child.  `0Seth Able`2"
                  " approves.\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2You bear a female child!  You are puzzled why"
              " Seth is no as happy\n",
              path);
          append_text_to_file("  `2as you.  He refuses to speak about it.\n",
                              path);
          exp = chan_b->level * 50;
          sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
          chan_b->children++;
        }
        if (roll == 4) {
          /* a night together, experience for level x 100 */
          sprintf(text,
                  "  `0Seth Able`2 and `0%s`2 didn't appear to get"
                  " much sleep\n",
                  lordlist[bard_mate].name);
          append_to_lognow_file(text);
          sprintf(text, "  `2last night.  The town is mystified.\n");
          append_to_lognow_file(text);
          /* close this entry of the public log */
          log_separator_line();
          append_text_to_file(
              "  `2Seth Able pleases you in ways you had only"
              " dreamed about. Nothing\n",
              path);
          append_text_to_file(
              "  `2has ever felt so good as your husband doing"
              " the chores around the house.\n",
              path);
          /* the news line shows the experience gained */
          sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        }
        append_text_to_file(text, path);
        chan_b->experience += exp;
#else
        /* the second story: the spouse leaves */
        sprintf(text,
                "  `r4  `r0  `#Violet`2 has `4LEFT `0%s`2!  `r4"
                "  `r0\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        sprintf(text,
                "  `#Violet`2 did it so she could get her old job"
                " back at the Inn!\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2You hunt around the house for Violet, and all"
            " you find is a note!\n",
            path);
        append_text_to_file(
            "  `2She left you!  She could not resist the"
            " temptation of working at\n",
            path);
        append_text_to_file(
            "  `2the Inn once again.  You try to control your"
            " convulsive sobs.\n",
            path);
        /* the charm falls to 50 and the marriage ends */
        append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
        chan_b->charm = 50;
        chan_b->spouse = -1;
        barmaid_mate = -1;
#endif
      }
#ifdef GCWINNT
      save_player_from_chan_b();
#else
    } else {
      /* one of four happy events, worth experience */
      roll = (int)(rand() * 4L / 32768L) + 1;
      exp = chan_b->level * 100;
      if (roll == 1) {
        /* a quarrel is made up: experience for level x 100 */
        sprintf(text,
                "  `#Violet`2 has `4PMS`2! `0%s`2 is understanding"
                " and peace\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `2is restored.  For now.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Violet gets angry over little things!  You"
            " realize she has PMS this\n",
            path);
        append_text_to_file(
            "  `2morning.  You treat her gently and calamity is"
            " avoided.\n",
            path);
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
      }
      if (roll == 2) {
        /* a boy is born: experience for level x 150 */
        sprintf(text, "  `#Violet`2 bears `0%s`2 a male child.\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Violet bears you a male child.  You have never"
            " loved her more.\n",
            path);
        exp = chan_b->level * 150;
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        chan_b->children++;
      }
      if (roll == 3) {
        /* a girl is born: experience for level x 50 */
        sprintf(text, "  `#Violet`2 bears `0%s`2 a female child.\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Violet bears you a female child.  You are a"
            " little disappointed.\n",
            path);
        append_text_to_file(
            "  `2However, you are very pleased she retained her"
            " voluptuous figure.\n",
            path);
        exp = chan_b->level * 50;
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        chan_b->children++;
      }
      if (roll == 4) {
        /* a night together: a counter goes up by 5 */
        sprintf(text,
                "  `#Violet`2 and `0%s`2 didn't appear to get much"
                " sleep\n",
                lordlist[barmaid_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `2last night.  The town is mystified.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Violet pleases you in ways you had only"
            " dreamed about. Nothing\n",
            path);
        append_text_to_file(
            "  `2has ever felt so good as your wife giving"
            " herself freely to you.\n",
            path);
        /* the news line shows the experience gained */
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        chan_b->romance_count += 5;
      }
      append_text_to_file(text, path);
      chan_b->experience += exp;
#endif
    }
#ifndef GCWINNT
    save_player_from_chan_b();
  }
#endif

#ifdef GCWINNT
  } while (0);

  ;
#else
  if (bard_mate > -1 && strlen(lordlist[bard_mate].name) > 2) {
    curplr->acct_b = bard_mate;
    read_player_record();
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, bard_mate);
    /* the heading of the news in the player's mail file */
    append_text_to_file(
        "\n  `2Latest news about `0Seth Able`2, your husband.\n", path);
    append_text_to_file(
        "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
        "-=-\n",
        path);
    /* a 2 in 10 chance of a divorce or a departure */
    pick = (int)(rand() * 10L / 32768L) + 1;
    if (pick < 3) {
      if ((int)(rand() * 2L / 32768L) + 1 == 1) {
        /* the first divorce story: the spouse is unfaithful */
        sprintf(text,
                "  `r4  `r0  `0Seth Able`2 divorces `0%s`2 for"
                " cheating on him with Barak!`2!  `r4  `r0\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `0Seth Able`2 now sings a song of woe.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Seth Able has divorced you because Barak said"
            " you kissed him!\n",
            path);
        append_text_to_file("  `2You curse Barak!  What will people think?\n",
                            path);
      } else {
        /* the second story: the spouse leaves */
        sprintf(text,
                "  `r4  `r0  `0Seth Able`2 has been`4 BOOTED `2by"
                " `0%s`2!  `r4  `r0\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `2Artistic differences are to be blamed.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2You are getting tired of seeing Seth hang"
            " around the house in his\n",
            path);
        append_text_to_file(
            "  `2underwear 'composing' music.  You tell him to"
            " get a real job.\n",
            path);
        append_text_to_file(
            "  `2There is a fight - and you end up booting this"
            " 'artist'.\n",
            path);
      }
      /* the charm falls to 50 and the marriage ends */
      append_text_to_file("\n  `4CHARM DROPS TO 50.\n", path);
      chan_b->charm = 50;
      chan_b->spouse = -1;
      bard_mate = -1;
    } else {
      /* one of four happy events, worth experience */
      roll = (int)(rand() * 4L / 32768L) + 1;
      exp = chan_b->level * 100;
      if (roll == 1) {
        /* a quarrel is made up: experience for level x 100 */
        sprintf(text,
                "  `0%s`2 screams at `0Seth Able`2 for leaving the"
                " lid up!\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        sprintf(text,
                "  `0Seth `2is able to calm her down - peace is"
                " restored.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2You wake up to find the toilet seat up -"
            " AGAIN!  You scream your\n",
            path);
        append_text_to_file(
            "  `2objections at your man - he promised to be"
            " more carefull in the future.\n",
            path);
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
      }
      if (roll == 2) {
        /* a boy is born: experience for level x 150 */
        sprintf(text,
                "  `0%s`2 bears a male child.  `0Seth Able`2 is"
                " proud.\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2You bear a male child!  Seth Able is extremely"
            " pleased with you.\n",
            path);
        exp = chan_b->level * 150;
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        chan_b->children++;
      }
      if (roll == 3) {
        /* a girl is born: experience for level x 50 */
        sprintf(text,
                "  `0%s`2 bears a female child.  `0Seth Able`2"
                " approves.\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2You bear a female child!  You are puzzled why"
            " Seth is no as happy\n",
            path);
        append_text_to_file("  `2as you.  He refuses to speak about it.\n",
                            path);
        exp = chan_b->level * 50;
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
        chan_b->children++;
      }
      if (roll == 4) {
        /* a night together, experience for level x 100 */
        sprintf(text,
                "  `0Seth Able`2 and `0%s`2 didn't appear to get"
                " much sleep\n",
                lordlist[bard_mate].name);
        append_to_lognow_file(text);
        sprintf(text, "  `2last night.  The town is mystified.\n");
        append_to_lognow_file(text);
        /* close this entry of the public log */
        log_separator_line();
        append_text_to_file(
            "  `2Seth Able pleases you in ways you had only"
            " dreamed about. Nothing\n",
            path);
        append_text_to_file(
            "  `2has ever felt so good as your husband doing"
            " the chores around the house.\n",
            path);
        /* the news line shows the experience gained */
        sprintf(text, "\n  `0YOU RECEIVE %s EXPERIENCE!\n", l2as(exp));
      }
      append_text_to_file(text, path);
      chan_b->experience += exp;
    }
    save_player_from_chan_b();
  }
#endif
}

#ifdef GCWINNT
/*
The scene of state 0x5C, the bedroom of a married player (prompt
MARW: the player finds the partner asleep in the bed).  On the first
call (+0x3BA of the player record is 1) two rolls of 10 pick a word
for how the partner feels (Happy ... Lighthearted) and a word for how
the player feels (Horrified ... Cheated On); the message MARW shows
them with the partner's name, then the prompt is shown.  Later calls
take a key: A makes the player smile ("Life is good") and goes on to
the shared ending; B is the quarrel (messages MAROVER, MARWM and
MARWF): the partner is thrown out, the partner's record loses half of
its charm and its link to the player, the player's own charm is cut in
half, and the news of the divorce is written to the partner's mail
file (MAIL plus the list index) and to the shared log.  The ending
shows JABP2, sets the state 5000 and restores the menu keys.  Any
other key is ignored.
(sic) BCC32 note: the B arm jumps into the A arm's ending (goto),
as the original does; the ending is not written a second time.
*/
#else
/*
The scene of state 0x5C, the bedroom of a married player (prompt
MARW: the player finds the partner asleep in the bed).  On the first
call (+0x3BA of the player record is 1) two rolls of 10 pick a word
for how the partner feels (Happy ... Lighthearted) and a word for how
the player feels (Horrified ... Cheated On); the message MARW shows
them with the partner's name, then the prompt is shown.  Later calls
take a key: A makes the player smile ("Life is good") and goes on to
the shared ending; B is the quarrel (messages MAROVER, MARWM and
MARWF): the partner is thrown out, the partner's record loses half of
its charm and its link to the player, the player's own charm is cut in
half, and the news of the divorce is written to the partner's mail
file (MAIL plus the list index) and to the shared log.  The ending
shows JABP2, sets the state 5000 and restores the menu keys.  Any
other key is ignored.
Compiler note: the B arm jumps into the A arm's ending (goto),
as the original does; the ending is not written a second time.
*/
#endif
/* The scene of state 0x5C, the bedroom of a married player (prompt MARW:
 * the player finds the partner asleep in the bed). */
int marriage_bedroom_scene(void) /* the bedroom scene of a marriage      */
{
  int roll1, roll2; /* the two rolls of 10           */
  char happy[200];  /* word: the partner's mood      */
  char upset[50];   /* word: the player's mood       */
  char path[50];    /* the partner's news file       */

  /* on entry from the state itself, a blank line first */
  if (curplr->draw_screen == 1 && usrptr->substt == 0x5C) {
    prf("\n");
  }
  usrptr->substt = 92;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first call: roll the two moods */
#ifdef GCWINNT
    roll1 = random(10) + 1;
    roll2 = random(10) + 1;
#else
    roll1 = (int)(rand() * 10L / 32768L) + 1;
    roll2 = (int)(rand() * 10L / 32768L) + 1;
#endif
    /* the word for how the partner feels (ten of them) */
    if (roll1 == 1) {
      strcpy(happy, "Happy");
    }
    if (roll1 == 2) {
      strcpy(happy, "Wonderful");
    }
    if (roll1 == 3) {
      strcpy(happy, "Joyous");
    }
    if (roll1 == 4) {
      strcpy(happy, "Excited");
    }
    if (roll1 == 5) {
      strcpy(happy, "Loving");
    }
    /* luck and joy, the middle of the list */
    if (roll1 == 6) {
      strcpy(happy, "Lucky");
    }
    if (roll1 == 7) {
      strcpy(happy, "Providential");
    }
    if (roll1 == 8) {
      strcpy(happy, "Felicitous");
    }
    if (roll1 == 9) {
      strcpy(happy, "Glad");
    }
    if (roll1 == 10) {
      strcpy(happy, "Lighthearted");
    }
    /* the word for how the player feels (ten of them) */
    if (roll2 == 1) {
      strcpy(upset, "Horrified");
    }
    if (roll2 == 2) {
      strcpy(upset, "Angry");
    }
    if (roll2 == 3) {
      strcpy(upset, "Resentful");
    }
    if (roll2 == 4) {
      strcpy(upset, "Disgusted");
    }
    if (roll2 == 5) {
      strcpy(upset, "Revolted");
    }
    /* disgust and shame, the second half */
    if (roll2 == 6) {
      strcpy(upset, "Repulsed");
    }
    if (roll2 == 7) {
      strcpy(upset, "Sickened");
    }
    if (roll2 == 8) {
      strcpy(upset, "Nauseated");
    }
    if (roll2 == 9) {
      strcpy(upset, "Let Down");
    }
    if (roll2 == 10) {
      strcpy(upset, "Cheated On");
    }
    /* show the scene with the two moods */
    prfmsg(MARW, colour_to_ansi_buf1(lordlist[chan_a->spouse].name), happy,
           upset);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    if (buf9c12[0] == 'A') {
      /* A: the player smiles at the partner */
      prf(colour_to_ansi_buf1("\n\n  `2You smile at `0%s`2.  Life is good.\n"),
          colour_to_ansi_buf2(lordlist[chan_a->spouse].name));
    again:
      prfmsg(JABP2);
      usrptr->substt = 5000;
      set_menu_keys_for_state();
#ifdef GCWINNT
      return 1;
    } else if (buf9c12[0] == 'B') {
#else
    } else {
      if (buf9c12[0] != 'B') {
        return (1);
      }
#endif
      /* B: the quarrel; the partner is thrown out */
      prfmsg(MAROVER, colour_to_ansi_buf2(lordlist[chan_a->spouse].name));
      if (chan_a->sex == 0) {
        prfmsg(MARWM);
      } else {
        prfmsg(MARWF);
      }
      /* the partner's record loses half its charm and the link */
      curplr->acct_b = chan_a->spouse;
      read_player_record();
      chan_b->spouse = -1;
      chan_b->charm = chan_b->charm / 2;
      save_player_from_chan_b();
      /* both list entries lose the marriage */
      lordlist[chan_a->spouse].spouse = -1;
      chan_a->spouse = -1;
      lordlist[curplr->acct].spouse = -1;
      /* the partner's news file tells what happened */
#ifdef GCWINNT
      sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
      sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
      sprintf(happy, "\n  `5** `4TROUBLE IN PARADISE `5**\n");
      append_text_to_file(happy, path);
      append_text_to_file(
          "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
          "-=-=-=-=-=-=-=-=-=-=-=-\n",
          path);
      sprintf(happy, "  `0%s `bkicks you `2out!  The honeymoon is\n",
              curplr->name);
      append_text_to_file(happy, path);
      sprintf(happy, "  over it would appear.  \n\n");
      append_text_to_file(happy, path);
      sprintf(happy, "  `4YOU ARE SO HEARTBROKEN YOU LOSE HALF YOUR CHARM.\n");
      append_text_to_file(happy, path);
      /* the shared log, then the player loses half the charm too */
      sprintf(happy, "  `r4  `r0  `0%s`2 divorces `0%s`2!  `r4  `r0\n",
              curplr->name, lordlist[curplr->acct_b].name);
      append_to_lognow_file(happy);
      log_separator_line();
      curplr->acct_b = -1;
      chan_a->charm = chan_a->charm / 2;
      refresh_list_from_chan_a();
#ifdef GCWINNT
      goto again; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (again). */
#else
      goto again;
#endif
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The list of marriages, the Conjugality list (heading MARHEAD).  For
every player with a name of three letters or more who is married, one
line says how: "<name> is hitched with <partner>." and the like, nine
wordings used in turn.  Only the first of each pair is shown (the
partner's link points at a higher index).  A link of -2 prints that the
player is the property of the bard, a link of -3 that the player
belongs to the barmaid.  Nobody married gives one line of its own.
*/
#else
/*
The list of marriages, the Conjugality list (heading MARHEAD).  For
every player with a name of three letters or more who is married, one
line says how: "<name> is hitched with <partner>." and the like, nine
wordings used in turn.  Only the first of each pair is shown (the
partner's link points at a higher index).  A link of -2 prints that the
player is the property of the bard, a link of -3 that the player
belongs to the barmaid.  Nobody married gives one line of its own.
*/
#endif
/* The list of marriages, the Conjugality list (heading MARHEAD). */
void list_marriages(void) /* list: who is married to whom         */
{
#ifdef GCWINNT
  register int i, k;
  register char flag; /* player, wording, any found    */
  char name[100];     /* the partner's name            */
  char verb[50];      /* how they are married          */
#else
  int i, k, flag; /* player, wording, any found    */
  char name[100]; /* the partner's name            */
  char verb[50];  /* how they are married          */
#endif

  flag = 0;
  prfmsg(MARHEAD);
  k = 1;
  for (i = 0; i <= last_acct; i++) {
    /* a player of a real name and a marriage link */
#ifdef GCWINNT
    if (lordlist[i].spouse != -1) {
      if (strlen(lordlist[i].name) > 2) {
        flag = 1;
        if (lordlist[i].spouse > i) {
          /* the wording of the marriage (nine of them) */
          if (k == 1) {
            strcpy(verb, "hitched with");
          }
          if (k == 2) {
            strcpy(verb, "attached to");
          }
          if (k == 3) {
            strcpy(verb, "in love with");
          }
          if (k == 4) {
            strcpy(verb, "a love slave to");
          }
          if (k == 5) {
            strcpy(verb, "smitten with love for");
          }
          /* a longer set of wordings */
          if (k == 6) {
            strcpy(verb, "in matromony with");
          }
          if (k == 7) {
            strcpy(verb, "in martital bliss with");
          }
          if (k == 8) {
            strcpy(verb, "wedded to");
          }
          if (k == 9) {
            strcpy(verb, "head over heals for");
          }
          /* the next verb, starting again after the ninth */
          k++;
          if (k > 9) {
            k = 1;
          }
          /* one line: the player, a verb and the partner */
          strcpy(name, colour_to_ansi_buf1(lordlist[lordlist[i].spouse].name));
          prf(colour_to_ansi_buf1("  `0%s`2 is %s `0%s`2.\n"),
              colour_to_ansi_buf2(lordlist[i].name), verb, name);
#else
    if (lordlist[i].spouse != -1 && strlen(lordlist[i].name) > 2) {
      flag = 1;
      if (lordlist[i].spouse > i) {
        /* the wording of the marriage (nine of them) */
        if (k == 1) {
          strcpy(verb, "hitched with");
#endif
        }
#ifdef GCWINNT
        /* the two non-player partners */
        if (lordlist[i].spouse == -2) {
          prf(colour_to_ansi_buf1("  `0%s`2 is the property of `%Seth Able`2.\n"),
              colour_to_ansi_buf2(lordlist[i].name));
#else
        if (k == 2) {
          strcpy(verb, "attached to");
#endif
        }
#ifdef GCWINNT
        if (lordlist[i].spouse == -3) {
          prf(colour_to_ansi_buf1("  `0%s`2 belongs to `#Violet.\n"),
              colour_to_ansi_buf2(lordlist[i].name));
#else
        if (k == 3) {
          strcpy(verb, "in love with");
#endif
        }
#ifndef GCWINNT
        if (k == 4) {
          strcpy(verb, "a love slave to");
        }
        if (k == 5) {
          strcpy(verb, "smitten with love for");
        }
        /* a longer set of wordings */
        if (k == 6) {
          strcpy(verb, "in matromony with");
        }
        if (k == 7) {
          strcpy(verb, "in martital bliss with");
        }
        if (k == 8) {
          strcpy(verb, "wedded to");
        }
        if (k == 9) {
          strcpy(verb, "head over heals for");
        }
        /* the next verb, starting again after the ninth */
        k++;
        if (k > 9) {
          k = 1;
        }
        /* one line: the player, a verb and the partner */
        strcpy(name, colour_to_ansi_buf1(lordlist[lordlist[i].spouse].name));
        prf(colour_to_ansi_buf1("  `0%s`2 is %s `0%s`2.\n"),
            colour_to_ansi_buf2(lordlist[i].name), verb, name);
      }
      /* the two non-player partners */
      if (lordlist[i].spouse == -2) {
        prf(colour_to_ansi_buf1("  `0%s`2 is the property of `%Seth Able`2.\n"),
            colour_to_ansi_buf2(lordlist[i].name));
      }
      if (lordlist[i].spouse == -3) {
        prf(colour_to_ansi_buf1("  `0%s`2 belongs to `#Violet.\n"),
            colour_to_ansi_buf2(lordlist[i].name));
#endif
      }
    }
  }
  if (flag == 0) {
    prf(colour_to_ansi_buf1("  `2Nobody is married yet.\n"));
  }
}

#ifdef GCWINNT
/*
State 0xA5, the conversation at the bar of the Darkcloak Tavern
(prompt BAR2PMT).  Players leave lines of wisdom in the file CLOAK.TXT.
On the first call (+0x3BA is 1) the prompt is shown.  With +0x3BC at 2
the player has just typed a line: it is cleaned (the rude-word filter
when the configuration asks for it), a line shorter than three letters
is refused ("Shyeah.  Now say something important."), any other is
appended to CLOAK.TXT under the player's name ("Wisdom injected.") and
the file is trimmed to its last 18 lines.  Both go back to the tavern
(the key C does so too).  The key A starts a new line: +0x3BC is set to
2 and the prompt BARSAY asks for it.
*/
#else
/*
State 0xA5, the conversation at the bar of the Darkcloak Tavern
(prompt BAR2PMT).  Players leave lines of wisdom in the file CLOAK.TXT.
On the first call (+0x3BA is 1) the prompt is shown.  With +0x3BC at 2
the player has just typed a line: it is cleaned (the rude-word filter
when the configuration asks for it), a line shorter than three letters
is refused ("Shyeah.  Now say something important."), any other is
appended to CLOAK.TXT under the player's name ("Wisdom injected.") and
the file is trimmed to its last 18 lines.  Both go back to the tavern
(the key C does so too).  The key A starts a new line: +0x3BC is set to
2 and the prompt BARSAY asks for it.
*/
#endif
/* State 0xA5, the conversation at the bar of the Darkcloak Tavern (prompt
 * BAR2PMT). */
int bar_conversation(void) /* the conversation at the bar          */
{
  char text[300]; /* one line for the file         */
  char path[100]; /* the wisdom file               */

  usrptr->substt = 165;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->input_mode == 2) {
    /* the line just typed: clean it, then keep it or scold */
    rstrin();
    if (lordcfg.swear_public != 0) {
      filter_rude_words(margv[0]);
    } else {
      clean_player_text(margv[0]);
    }
    if (strlen(margv[0]) < 3) {
      prf(colour_to_ansi_buf1("\n  `2Shyeah.  Now say something important."),
          margv[0]);
      btumil(usrnum, 0);
#ifdef GCWINNT
      goto tavern; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (tavern). */
#else
      goto tavern;
#endif
    }
    /* the player's name, then the line, into CLOAK.TXT */
    sprintf(text, "  `%%%s:\n", curplr->name);
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\CLOAK.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\CLOAK.TXT", GAME_NO);
#endif
    append_text_to_file(text, path);
    sprintf(text, "  `2%s\n", margv[0]);
    append_text_to_file(text, path);
    prf(colour_to_ansi_buf1("\n  `%Wisdom injected."), margv[0]);
    btumil(usrnum, 0);
    trim_file_to_last_lines(path, 18);
#ifdef GCWINNT
    goto tavern; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (tavern). */
#else
    goto tavern;
#endif
  } else if (buf9c12[0] == 'C') {
    /* C: back to the tavern */
  tavern:
    btumil(usrnum, 300);
    prf("\n");
    usrptr->substt = 267;
    set_menu_keys_for_state();
    curplr->input_mode = 1;
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'A') {
    /* A: add a line to the conversation */
    curplr->input_mode = 2;
    btumil(usrnum, ROMPMT);
    prfmsg(BARSAY);
    curplr->prompt_msg = BARSAY;
#ifdef GCWINNT

    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
State 0x10B, the Darkcloak Tavern (screen CLOAK).  On the first call
(+0x3BA is 1) the screen is shown with its prompt.  The keys: C reads
the conversation (CLOAK.TXT, made from the default text DARKDEF when it
is missing; state 0xA5, and the function above runs at once); V shows
the status with the skills; G gambles (a roll of 2 picks the old man
or Chance as the opponent, +0x3BC becomes 2 and the gamble prompt is
shown); T talks to Chance, the bartender (state 0x10D, function 4:3A58);
E is the entry of the next screen (state 0x1A, keys saved, function
4:3C7D); R or Q leaves for the armour shop (state 0xD2).
*/
#else
/*
State 0x10B, the Darkcloak Tavern (screen CLOAK).  On the first call
(+0x3BA is 1) the screen is shown with its prompt.  The keys: C reads
the conversation (CLOAK.TXT, made from the default text DARKDEF when it
is missing; state 0xA5, and the function above runs at once); V shows
the status with the skills; G gambles (a roll of 2 picks the old man
or Chance as the opponent, +0x3BC becomes 2 and the gamble prompt is
shown); T talks to Chance, the bartender (state 0x10D, function 4:3A58);
E is the entry of the next screen (state 0x1A, keys saved, function
4:3C7D); R or Q leaves for the armour shop (state 0xD2).
*/
#endif
/* State 0x10B, the Darkcloak Tavern (screen CLOAK). */
int darkcloak_tavern(void) /* the Darkcloak Tavern                 */
{
  char path[80]; /* the conversation file         */

  usrptr->substt = 267;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    prfmsg(CLOAK);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  } else if (buf9c12[0] == 'C') {
    /* C: read the conversation, made on first use */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\CLOAK.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\CLOAK.TXT", GAME_NO);
#endif
    if (!file_exists(path)) {
      prfmsg(DARKDEF);
      save_print_buffer_to_file(prfbuf, path);
    }
    usrptr->substt = 165;
    set_menu_keys_for_state();
    prfmsg(BARCLR);
    show_text_file_page(path);
    return (bar_conversation());
  } else if (buf9c12[0] == 'V') {
    /* V: the status and the skills */
    show_status_with_skills();
    show_prompt_with_figures(usrnum);
    return (1);
  } else if (buf9c12[0] == 'G') {
    /* G: gamble; a roll of 2 picks the opponent */
    prf(colour_to_ansi_buf1("`c`%  ** GAMBLE TIME! **"));
    prf(colour_to_ansi_buf1(
        "\n\n `2 You saunter over to the bar and demand that someone "
        "gamble with you.\n"));
#ifdef GCWINNT
    curplr->gamble_game = random(2) + 1;
#else
    curplr->gamble_game = (int)(rand() * 2L / 32768L) + 1;
#endif
    if (curplr->gamble_game == 1) {
      /* the old man */
      prf(colour_to_ansi_buf1(
          "\n  `2The old man stops etching on his table and "
          "jumps up.\n"));
      prf(colour_to_ansi_buf1(
          "\n  `0\"I'll gamble with ya kid!  It's a complicated "
          "game, but I'll teach you!\"\n\n"));
    }
    if (curplr->gamble_game == 2) {
      /* Chance */
      prf(colour_to_ansi_buf1(
          "\n  `2Chance quickly looks up with a sparkle in his "
          "eye.\n"));
      prf(
          colour_to_ansi_buf1("\n  `0\"Ahh, a challenge.  Cunning wit is my "
                              "speciality, I'm in.\"\n\n"));
    }
    curplr->input_mode = 2;
    usrptr->substt = GAMBLE;
    curplr->prompt_msg = GAMBLE;
    prfmsg(GAMBLE);
    return (1);
  } else if (buf9c12[0] == 'T') {
    /* T: talk to the bartender */
    usrptr->substt = CHANCE;
    curplr->draw_screen = 1;
    return (talk_with_chance());
  } else if (buf9c12[0] == 'E') {
    /* E: the entry; keep the hot keys for the way back */
    usrptr->substt = 26;
    curplr->pause_substt = CLOAK;
    strcpy(curplr->saved_keys, curplr->menu_keys);
    show_old_mans_rankings();
    return (1);
  } else if ((buf9c12[0] == 'R') | (buf9c12[0] == 'Q')) {
    /* R or Q: leave the tavern */
    prf(colour_to_ansi_buf1("\n\n  `2You bid the happy patrons fairwell.\n"));
    usrptr->substt = 210;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
#ifndef GCWINNT
    return (1);
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The gambling scene with the old man of the inn (state 0x10A; messages
GAM1 and GAM2).  Chance, the bartender, offers two games: game 1 is
"hide and seek" with the old man, game 2 a brew that the old man must
drink (gamble_game holds the game).  The bet is a long
in +0x251 of the player record.  On entry (+0x3BA is 1) the right game
message is shown.  With +0x3BC at 2 the player has typed the bet: it is
refused when it is more than the player's gold, zero ("not ready") or
negative, otherwise it is kept and the game begins.  Later calls take a
key: in game 1 A or B tells the old man to come out and a coin flip
decides who pays; in game 2 A or B builds a brew from a rolled
ingredient (B may add a tampon, but not for a child or a channel with
+0xA2 set) and the old man drinks it or not; R or Q leaves.  A win adds
the bet to the player's gold (not above 999999999), a loss takes it away
(only when the player has that much).  Every outcome but a refused bet
goes back to the inn menu (state 0x10B).  Always returns 1.
(sic) BCC32 note: the outcomes of the games end at the label leave,
inside the leaving arm, as in the original (a goto from each of them);
the label again shares the start-of-game lines between the first call
and the accepted bet.  The gold updates are written out in each arm and
the compiler merges them.
*/
#else
/*
The gambling scene with the old man of the inn (state 0x10A; messages
GAM1 and GAM2).  Chance, the bartender, offers two games: game 1 is
"hide and seek" with the old man, game 2 a brew that the old man must
drink (gamble_game holds the game).  The bet is a long
in +0x251 of the player record.  On entry (+0x3BA is 1) the right game
message is shown.  With +0x3BC at 2 the player has typed the bet: it is
refused when it is more than the player's gold, zero ("not ready") or
negative, otherwise it is kept and the game begins.  Later calls take a
key: in game 1 A or B tells the old man to come out and a coin flip
decides who pays; in game 2 A or B builds a brew from a rolled
ingredient (B may add a tampon, but not for a child or a channel with
+0xA2 set) and the old man drinks it or not; R or Q leaves.  A win adds
the bet to the player's gold (not above 999999999), a loss takes it away
(only when the player has that much).  Every outcome but a refused bet
goes back to the inn menu (state 0x10B).  Always returns 1.
Compiler note: the outcomes of the games end at the label leave,
inside the leaving arm, as in the original (a goto from each of them);
the label again shares the start-of-game lines between the first call
and the accepted bet.  The gold updates are written out in each arm and
the compiler merges them.
*/
#endif
/* The gambling scene with the old man of the inn (state 0x10A; messages
 * GAM1 and GAM2). */
int gamble_with_old_man(void) /* gambling with the old man            */
{
  long amt;        /* the bet typed, then a roll   */
  char amtstr[20]; /* the bet with commas          */
  char thing[50];  /* the ingredient of the brew   */

  /* on entry (the state was just set), show the game's heading */
  if (curplr->draw_screen == 1) {
    prf("\n");
  again:
    set_menu_keys_for_state();
    if (curplr->gamble_game == 1) {
      prfmsg(GAM1);
    } else {
      prfmsg(GAM2);
    }
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else if (curplr->input_mode == 2) {
    /* the player has typed the bet */
    amt = atol(margv[0]);
    if (chan_a->gold < amt) {
      /* more than the player has: ask again */
      prf(colour_to_ansi_buf1(
          "\n  `2Probably not the best idea to bet gold you don't"
          " have.\n\n"));
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      return 1;
#endif
    } else if (amt == 0) {
      /* nothing: the player backs out */
      prf(colour_to_ansi_buf1(
          "\n  `2You decide you're not ready to gamble with the"
          " big boys yet!\n"));
#ifdef GCWINNT
      goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
      goto leave;
#endif
    } else if (amt < 0) {
      /* a negative bet: ask again */
      prf(colour_to_ansi_buf1(
          "\n  `2Even the Old Man would see through that little"
          " plot!\n\n"));
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      return 1;
#endif
    } else {
      /* a good bet: keep it and begin the game */
      curplr->input_mode = 1;
      curplr->master_exp = amt;
#ifdef GCWINNT
      goto again; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (again). */
#else
      goto again;
#endif
    }
  } else {
    /* the bet with commas, for the messages */
    strcpy(amtstr, format_with_commas(curplr->master_exp));
    if (curplr->gamble_game == 1) {
      /* game 1: hide and seek with the old man */
      if (buf9c12[0] == 'A') {
        prf(colour_to_ansi_buf1(
            "\n\n  `0\"Look!  I know you're back behind that"
            " bar old man!  Come out!\" `2You yell.\n"));
      } else if (buf9c12[0] == 'B') {
        prf(colour_to_ansi_buf1(
            "\n\n  `0\"Old man!  I can hear you hobbling around"
            " in that back room!\" `2you shout.\n"));
      }
#ifdef GCWINNT
      if (random(2) == 0) {
#else
      if ((int)(rand() * 2L / 32768L) == 0) {
#endif
        /* the old man gives up and pays the bet */
        prf(colour_to_ansi_buf1("\n  `%THE OLD MAN SULKILY CRAWLS OUT!"));
        prf(colour_to_ansi_buf1(
                "\n\n  `2He sourly hands you `$%s`2 gold pieces!\n"),
            amtstr);
        if (chan_a->gold < 1000000000L) {
          chan_a->gold += curplr->master_exp;
        }
#ifdef GCWINNT
        goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
        goto leave;
#endif
      } else {
        /* the old man wins and takes the bet */
        prf(colour_to_ansi_buf1(
            "\n  `4YOU HEAR A SCREECHING NOISE FROM ABOVE!??!"));
        prf(colour_to_ansi_buf1(
            "\n\n  `2The old man falls on the ground in front"
            " of you in a fit of giggles!"));
        prf(colour_to_ansi_buf1("\n\n  `2You sadly hand over the `$%s`2 gold."
                                "  Maybe next time!\n"),
            amtstr);
        if (chan_a->gold >= curplr->master_exp) {
          chan_a->gold -= curplr->master_exp;
        }
#ifdef GCWINNT
        goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
        goto leave;
#endif
      }
    } else if (curplr->gamble_game == 2) {
      /* game 2: a brew for the old man */
      if (buf9c12[0] == 'A') {
        /* A: a brew of one rolled ingredient */
        prf(colour_to_ansi_buf1(
            "\n\n  `0\"That old man can will eat anything.  Do"
            " your worst!\" `2You laugh.\n"));
#ifdef GCWINNT
        amt = random(6) + 1;
#else
        amt = (int)(rand() * 6L / 32768L) + 1;
#endif
        if (amt == 1) {
          strcpy(thing, "cat urine");
        }
        if (amt == 2) {
          strcpy(thing, "ogre vomit");
        }
        if (amt == 3) {
          strcpy(thing, "Barak's underwear");
        }
        if (amt == 4) {
          strcpy(thing, "a dead carp");
        }
        if (amt == 5) {
          strcpy(thing, "raw sewage");
        }
        if (amt == 6) {
          strcpy(thing, "a bunch of maggots");
        }
        prf(colour_to_ansi_buf1(
                "\n  `2Chance wastes no time.  You gasp as he adds"
                " `b%s`2!  Ew!\n"),
            thing);
        prf(colour_to_ansi_buf1(
            "\n  `0\"Hey, gramps!  Drinks on the house, want"
            " one?  Here!\" `2Chance lures.\n"));
        prf(colour_to_ansi_buf1(
            "\n  `2The old man suspiciously sniffs at it.\n"));
        /* a coin toss decides the outcome */
#ifdef GCWINNT
        if (random(2) == 0) {
#else
        if ((int)(rand() * 2L / 32768L) == 0) {
#endif
          /* the old man throws it away: the player pays */
          prf(
              colour_to_ansi_buf1("\n  `bThe old man, horrified, throws the mug"
                                  " across the room!\n"));
          prf(colour_to_ansi_buf1("\n  `2You curse as you pay out the `$%s`2"
                                  " gold pieces.  Damn!\n"),
              amtstr);
          if (chan_a->gold >= curplr->master_exp) {
            chan_a->gold -= curplr->master_exp;
          }
#ifdef GCWINNT
          goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
          goto leave;
#endif
        } else {
          /* he drinks it: the player wins the bet */
          prf(
              colour_to_ansi_buf1("\n  `%THE OLD MAN QUICKLY DOWNS THE VESSEL"
                                  " AND BELCHES!\n"));
          prf(colour_to_ansi_buf1("\n  `2Chance gapes in disbelief as he hands"
                                  " you `$%s`2 gold pieces.\n"),
              amtstr);
          if (chan_a->gold < 1000000000L) {
            chan_a->gold += curplr->master_exp;
          }
#ifdef GCWINNT
          goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
          goto leave;
#endif
        }
      } else if (buf9c12[0] == 'B') {
        /* B: the player makes the brew worse */
        prf(
            colour_to_ansi_buf1("\n\n  `0\"I'll make something not even he can"
                                " stomach!\" `2You prat.\n"));
#ifdef GCWINNT
        amt = random(6) + 1;
#else
        amt = (int)(rand() * 6L / 32768L) + 1;
#endif
        if (amt == 1) {
          strcpy(thing, "cherry coke");
        }
        if (amt == 2) {
          strcpy(thing, "a loogie");
        }
        if (amt == 3) {
          strcpy(thing, "a pint of blood");
        }
        /* an adult in a channel without +0xA2 may get a tampon */
        if (user_is_kid() == 0 && chan_a->sex == 0 && amt == 3) {
          strcpy(thing, "a used tampon");
        }
        if (amt == 4) {
          strcpy(thing, "a live rat");
        }
        if (amt == 5) {
          strcpy(thing, "4 slugs");
        }
        if (amt == 6) {
          strcpy(thing, "pure sweat");
        }
        prf(colour_to_ansi_buf1(
                "\n  `2You construct your brew! Chance gasps as you"
                " add `b%s`2!\n"),
            thing);
        prf(
            colour_to_ansi_buf1("\n  `0\"Hey!  Oldy!  I dare you to drink this,"
                                " Haw!\" `2you coax.\n"));
        prf(colour_to_ansi_buf1(
            "\n  `2The old man suspiciously sniffs at it.\n"));
        /* a coin toss decides the outcome */
#ifdef GCWINNT
        if (random(2) == 0) {
#else
        if ((int)(rand() * 2L / 32768L) == 0) {
#endif
          /* one sniff and he faints: the player wins */
          prf(colour_to_ansi_buf1(
              "\n  `%AFTER ONE SNIFF THE OLD MAN FAINTS!\n"));
          prf(colour_to_ansi_buf1("\n  `2Chance gapes in disbelief as he hands"
                                  " you `$%s`2 gold pieces.\n"),
              amtstr);
          if (chan_a->gold < 1000000000L) {
            chan_a->gold += curplr->master_exp;
          }
#ifdef GCWINNT
          goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
          goto leave;
#endif
        } else {
          prf(colour_to_ansi_buf1(
              "\n  `bThe old man slowly slurps it down!\n"));
#ifdef GCWINNT
          if (random(2) == 0) {
#else
          if ((int)(rand() * 2L / 32768L) == 0) {
#endif
            /* he likes it, but Chance wins the bet */
            prf(
                colour_to_ansi_buf1("\n  `2He proclaims it to be the nector"
                                    " of the Gods!\n"));
            prf(colour_to_ansi_buf1("\n  `2Chance explodes into laugher."
                                    "  `2You grudgingly hand over the"
                                    " `$%s`2.\n"),
                amtstr);
            if (chan_a->gold >= curplr->master_exp) {
              chan_a->gold -= curplr->master_exp;
            }
#ifdef GCWINNT
            goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
            goto leave;
#endif
          } else {
            /* he hurls: the player pays all the same */
            prf(
                colour_to_ansi_buf1("\n  `2His face turns purple right before"
                                    " he hurls!\n"));
            prf(colour_to_ansi_buf1("\n  `2You pay the `$%s`2, admitting it"
                                    " was worth it!\n"),
                amtstr);
            if (chan_a->gold >= curplr->master_exp) {
              chan_a->gold -= curplr->master_exp;
            }
#ifdef GCWINNT
            goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
            goto leave;
#endif
          }
        }
      }
    }
    if ((buf9c12[0] == 'R') | (buf9c12[0] == 'Q')) {
      /* R or Q: leave the game */
      prf(colour_to_ansi_buf1("\n\n  `0\"See you around, friend.\"\n"));
    leave:
      /* back to the inn menu: no bet, no game, prompt */
      curplr->input_mode = 1;
      usrptr->substt = 267;
      set_menu_keys_for_state();
      curplr->gamble_game = 0;
      curplr->master_exp = 0;
      show_prompt_with_figures(usrnum);
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The menu of the inn's talk with Chance, state 0x110 (message GETINT2,
"tired of what you do?").  Sets the state and shows the message on the
first call (+0x3BA of the player record is 1).  Later calls take a key:
K, D or L stores 1, 2 or 3 in +0xB3 of the channel record and shows the
message DEATHKN, DABBLE or THIEF; then the state becomes 0x10D (the talk
with Chance).  Always returns 1.
(sic) BCC32 note: D and L jump back into the K arm's ending (goto),
as the original does.
*/
#else
/*
The menu of the inn's talk with Chance, state 0x110 (message GETINT2,
"tired of what you do?").  Sets the state and shows the message on the
first call (+0x3BA of the player record is 1).  Later calls take a key:
K, D or L stores 1, 2 or 3 in +0xB3 of the channel record and shows the
message DEATHKN, DABBLE or THIEF; then the state becomes 0x10D (the talk
with Chance).  Always returns 1.
Compiler note: D and L jump back into the K arm's ending (goto),
as the original does.
*/
#endif
/* The menu of the inn's talk with Chance, state 0x110 (message GETINT2,
 * "tired of what you do?"). */
int chance_pick_career(void) /* a question put by Chance             */
{
  usrptr->substt = 272;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    prfmsg(GETINT2);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'K') {
    /* K: class 1 */
    chan_a->skill_class = 1;
    prfmsg(DEATHKN);
  again:
    usrptr->substt = 269;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'D') {
    /* D: class 2 */
    chan_a->skill_class = 2;
    prfmsg(DABBLE);
#ifdef GCWINNT
    goto again; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (again). */
#else
    goto again;
#endif
  } else if (buf9c12[0] == 'L') {
    /* L: class 3 */
    chan_a->skill_class = 3;
    prfmsg(THIEF);
#ifdef GCWINNT
    goto again; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (again). */
    /* The NT compiler also emits this unreachable return assignment. */
    return 1;
#else
    goto again;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The talk with Chance, the bartender (state 0x10D, message CHANCE).
When +0x3BC of the player record is 2 the player has typed a line of
colour codes: it is cleaned (or filtered for rude words when the
configuration asks for it) and shown back as it will look, and the menu
returns.  Otherwise: on the first call the menu message is shown; C
asks the question of chance_pick_career and returns its result; T shows the
colour-code help (COLORS); P asks for a test line (state 0x10F, +0x3BC
set to 2); R or Q leaves with a farewell that uses the player's name and
goes back to the inn menu (state 0x10B).  Returns 1.
(sic) BCC32 note: the first call and T end with their own return(1),
which keeps the compiler from merging their prompt with the one of R or
Q; the typed line and R or Q share the menu lines through the label again.
*/
#else
/*
The talk with Chance, the bartender (state 0x10D, message CHANCE).
When +0x3BC of the player record is 2 the player has typed a line of
colour codes: it is cleaned (or filtered for rude words when the
configuration asks for it) and shown back as it will look, and the menu
returns.  Otherwise: on the first call the menu message is shown; C
asks the question of chance_pick_career and returns its result; T shows the
colour-code help (COLORS); P asks for a test line (state 0x10F, +0x3BC
set to 2); R or Q leaves with a farewell that uses the player's name and
goes back to the inn menu (state 0x10B).  Returns 1.
Compiler note: the first call and T end with their own return(1),
which keeps the compiler from merging their prompt with the one of R or
Q; the typed line and R or Q share the menu lines through the label again.
*/
#endif
/* The talk with Chance, the bartender (state 0x10D, message CHANCE). */
int talk_with_chance(void) /* the talk with Chance                 */
{
  usrptr->substt = 269;
  if (curplr->input_mode == 2) {
    /* the typed test line */
    rstrin();
    if (lordcfg.swear_public != 0) {
      filter_rude_words(margv[0]);
    } else {
      clean_player_text(margv[0]);
    }
    prf(colour_to_ansi_buf1(
            "\n  `0\"Ok, that would look like this...\"\n  `2\"`0%s`2\"\n"),
        colour_to_ansi_buf2(margv[0]));
    curplr->input_mode = 1;
#ifdef GCWINNT
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return 1;
#else
    goto again;
#endif
  } else {
    set_menu_keys_for_state();
    if (curplr->draw_screen == 1) {
      /* first call: the menu */
      prfmsg(CHANCE);
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else if (buf9c12[0] == 'C') {
      /* C: the question about what the player does */
      curplr->draw_screen = 1;
      return (chance_pick_career());
    } else if (buf9c12[0] == 'T') {
      /* T: how colours are typed */
      prfmsg(COLORS);
      show_prompt_with_figures(usrnum);
      return (1);
    } else if (buf9c12[0] == 'P') {
      /* P: ask for a test line */
      prf(
          colour_to_ansi_buf1("\n\n  `0\"Ok friend, type in a test line using"
                              " colors.\""));
      curplr->prompt_msg = 271;
      show_prompt_with_figures(usrnum);
      curplr->input_mode = 2;
#ifdef GCWINNT
      return 1;
#endif
    } else if ((buf9c12[0] == 'R') | (buf9c12[0] == 'Q')) {
      /* R or Q: say goodbye and return to the inn menu */
      prf(colour_to_ansi_buf1(
              "\n\n  `0\"I'm here anytime you need me, %s`0.\"\n"),
          colour_to_ansi_buf2(curplr->name));
      usrptr->substt = 267;
#ifdef GCWINNT

#else
    again:
#endif
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The ranking list of the inn's old man ("The Old Man's Rankings"), shown
in sub-state 0x1A, 18 or 20 names to a page (prompt 0x2F, keys M and Q).
It is a relative of the list of heroes (3:C7E7) and of the two lists of
4:08DF and 4:10BB, but it ranks by the count at +0x38 of the list entry
(the heading of a child, LISTKID, calls it evil deeds) and keeps its own
table at ds5:0E60.  The first time (+0x274 of the player record is -1)
it shows the heading (LISTKID for a child, LISTLAY otherwise), clears
the 401 entries of the table and ranks the players: for each rank it
picks the list entry that is not yet used, has a name of three letters
or more and the highest count at +0x38.  If nobody was found it says so
and leaves.  Then a page is shown, starting at the position kept in
+0x274: for each player a line RANKLAY with the marker, the class
letter, the name, the count, the figure at +0x3C padded to twelve, the
level, the alive or dead state and a mark for the players who are on
line now.  The text for the levels reached in each class is built but
never shown.  Q, or the end of the list, leaves: +0x274 is set back to
-1, the sub-state saved at +0x245 returns and the menu keys are
restored.  A long list asks for a key to go on (PAUSE1).
(sic) BCC32 note: the page size and a constant zero are the two
elements of one local array, as in 4:08DF, and the tests that skip an
entry form one condition.
*/
#else
/*
The ranking list of the inn's old man ("The Old Man's Rankings"), shown
in sub-state 0x1A, 18 or 20 names to a page (prompt 0x2F, keys M and Q).
It is a relative of the list of heroes (3:C7E7) and of the two lists of
4:08DF and 4:10BB, but it ranks by the count at +0x38 of the list entry
(the heading of a child, LISTKID, calls it evil deeds) and keeps its own
table at ds5:0E60.  The first time (+0x274 of the player record is -1)
it shows the heading (LISTKID for a child, LISTLAY otherwise), clears
the 401 entries of the table and ranks the players: for each rank it
picks the list entry that is not yet used, has a name of three letters
or more and the highest count at +0x38.  If nobody was found it says so
and leaves.  Then a page is shown, starting at the position kept in
+0x274: for each player a line RANKLAY with the marker, the class
letter, the name, the count, the figure at +0x3C padded to twelve, the
level, the alive or dead state and a mark for the players who are on
line now.  The text for the levels reached in each class is built but
never shown.  Q, or the end of the list, leaves: +0x274 is set back to
-1, the sub-state saved at +0x245 returns and the menu keys are
restored.  A long list asks for a key to go on (PAUSE1).
Compiler note: the page size and a constant zero are the two
elements of one local array, as in 4:08DF, and the tests that skip an
entry form one condition.
*/
#endif
/* Show the rankings available through the old man's inn encounter. */
void show_old_mans_rankings(void) {
#ifdef GCWINNT
  do {
    register int i;
    int j, best;             /* rank, scan index, best entry  */
    char kind[10], mark[10]; /* class colour and letter, flag */
    long bestval;            /* best figure so far            */
    long extra;              /* the figure at +0x3C           */
    int zero, page;          /* [0] a zero, [1] names a page  */
    char tint[20], online[20], score_txt[20], extra_txt[20];
    char name_txt[150], rank_txt[100], state_txt[20];
#else
  int i, j, best;          /* rank, scan index, best entry  */
  char kind[10], mark[10]; /* class colour and letter, flag */
  long bestval;            /* best figure so far            */
  long extra;              /* the figure at +0x3C           */
  int page[2];             /* [0] a zero, [1] names a page  */
  char tint[20], online[20], score_txt[20], extra_txt[20]; /* colour prefix used in the output */
  char name_txt[150], rank_txt[100], state_txt[20]; /* character name as display text */
#endif

#ifdef GCWINNT
    /* twenty names to a page, the keys M and Q, prompt 0x2F */
    page = 20;
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    curplr->prompt_msg = 47;
    curplr->last_key = 0xFF;
    if (curplr->list_pos == -1) {
      /* first page: show the heading, clear the table, rank */
      if (user_is_kid()) {
        prfmsg(LISTKID);
      } else {
        prfmsg(LISTLAY);
      }
      for (i = 0; i <= 400; i++) {
        hero_ranks[i].list_idx = -1;
        hero_ranks[i].used = 0;
      }
      if (last_acct == 0) {
        i = 0;
        goto show_entry; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_entry). */
      }
      /* rank: for each place pick the best unused entry */
      for (i = 0; i <= last_acct; i++) {
        bestval = 0L;
        best = -1;
        for (j = 0; j <= last_acct; j++) {
          if (strlen(lordlist[j].name) >= 3 &&
              lordlist[j].romance_count > bestval && hero_ranks[j].used == 0) {
            bestval = lordlist[j].romance_count;
            best = j;
          }
        }
        hero_ranks[i].list_idx = best;
        hero_ranks[best].used = 1;
        curplr->list_pos = 0;
        page = 18;
      }
      if (hero_ranks[0].list_idx == -1) {
        /* nobody measures up */
        prf(colour_to_ansi_buf1(
            "             `2Apparently the old man can find no one "
            "who measures up.\n"));
        goto finish_page; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finish_page). */
      }
#else
  /* twenty names to a page, the keys M and Q, prompt 0x2F */
  page[1] = 20;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "MQ");
  curplr->prompt_msg = 47;
  curplr->last_key = 0xFF;
  if (curplr->list_pos == -1) {
    /* first page: show the heading, clear the table, rank */
    if (user_is_kid()) {
      prfmsg(LISTKID);
#endif
    } else {
#ifdef GCWINNT
      prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
#else
      prfmsg(LISTLAY);
#endif
    }
#ifdef GCWINNT
    /* work out how many names this page shows */
    zero = 0;
    if (acct_cnt - zero - curplr->list_pos <= page) {
      page = acct_cnt - zero - curplr->list_pos;
#else
    for (i = 0; i <= 400; i++) {
      hero_ranks[i].list_idx = -1;
      hero_ranks[i].used = 0;
#endif
    }
#ifdef GCWINNT
    if (buf9c12[0] == 'Q' || curplr->list_pos >= acct_cnt - zero) {
    finish_page:
      /* done: forget the position and return to the saved sub-state */
      curplr->list_pos = -1;
      usrptr->substt = curplr->pause_substt;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      strcpy(curplr->menu_keys, curplr->saved_keys);
      return;
    } else {
      for (j = curplr->list_pos; curplr->list_pos + page >= j; j++) {
        i = hero_ranks[j].list_idx;
      show_entry:
        /* the colour and the letter of the class */
        strcpy(tint, colour_to_ansi_buf1("`2"));
        if (lordlist[i].skill_class == 1) {
          strcpy(kind, colour_to_ansi_buf1("`0D"));
        }
        if (lordlist[i].skill_class == 2) {
          strcpy(kind, colour_to_ansi_buf1("`5M"));
        }
        if (lordlist[i].skill_class == 3) {
          strcpy(kind, colour_to_ansi_buf1("`1T"));
        }
        if (lordlist[i].sex == 5) {
          strcpy(mark, "F");
        }
        if (lordlist[i].sex == 0) {
          strcpy(mark, " ");
        }
        /* the figures, the name and the state as text */
        strcpy(score_txt, format_with_commas(lordlist[i].romance_count));
        extra = lordlist[i].player_kills;
        strcpy(extra_txt, format_with_commas(extra));
        strcpy(extra_txt, pad_colored_text(extra_txt, 12));
        strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
        strcpy(name_txt, colour_to_ansi_buf1(name_txt));
        /* alive or dead, padded to 6 */
        strcpy(state_txt, "Sick");
        if (lordlist[i].dead == 0) {
          strcpy(state_txt, "`%Alive");
        } else {
          strcpy(state_txt, "`4Dead");
        }
        strcpy(state_txt, pad_colored_text(state_txt, 6));
        strcpy(state_txt, colour_to_ansi_buf1(state_txt));
        /* the levels reached in each class, padded to 7 (the
         text is built but not shown, as in the original) */
        strcpy(rank_txt, "");
        /* a mark for each skill: bright from 40, normal from 20 */
        if ((unsigned char)lordlist[i].dk_skill > 39) {
          strcat(rank_txt, "`%D");
        }
        if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
            (unsigned char)lordlist[i].dk_skill < 40) {
          strcat(rank_txt, "`0D");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 39) {
          strcat(rank_txt, "`%M");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
            (unsigned char)lordlist[i].mystic_skill < 40) {
          strcat(rank_txt, "`5M");
        }
        if ((unsigned char)lordlist[i].thief_skill > 39) {
          strcat(rank_txt, "`%T");
        }
        if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
            (unsigned char)lordlist[i].thief_skill < 40) {
          strcat(rank_txt, "`1T");
        }
        strcpy(rank_txt, pad_colored_text(rank_txt, 7));
        /* mark the players who are on line, then print the line */
        strcpy(online, "");
        for (othusn = 0; othusn < nterms; othusn++) {
          othplr = ptrblok(plrblock, othusn);
          if (strlen(strip_color_codes(othplr->name)) > 2 && othplr->acct == i) {
            strcpy(online, colour_to_ansi_buf1("`bOn"));
          }
        }
        select_current_user();
        if (strlen(lordlist[i].name) <= 1) {
          goto leave; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (leave). */
        }
        prfmsg(RANKLAY, mark, kind, name_txt, tint, score_txt,
               l2as((long)lordlist[i].level), extra_txt, state_txt, online);
      }
      /* step to the next page */
      curplr->list_pos = curplr->list_pos + page;
      curplr->list_pos++;
      if (acct_cnt >= 18) {
        break;
      }
#else
    if (last_acct == 0) {
      i = 0;
      goto show_entry;
#endif
    }
#ifdef GCWINNT
  leave:
    /* done: forget the position and return to the saved sub-state */
    curplr->list_pos = -1;
    usrptr->substt = curplr->pause_substt;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    strcpy(curplr->menu_keys, curplr->saved_keys);
    return;

  } while (0);

#else
    /* rank: for each place pick the best unused entry */
    for (i = 0; i <= last_acct; i++) {
      bestval = 0L;
      best = -1;
      for (j = 0; j <= last_acct; j++) {
        if (strlen(lordlist[j].name) >= 3 &&
            lordlist[j].romance_count > bestval && hero_ranks[j].used == 0) {
          bestval = lordlist[j].romance_count;
          best = j;
        }
      }
      hero_ranks[i].list_idx = best;
      hero_ranks[best].used = 1;
      curplr->list_pos = 0;
      page[1] = 18;
    }
    if (hero_ranks[0].list_idx == -1) {
      /* nobody measures up */
      prf(colour_to_ansi_buf1(
          "             `2Apparently the old man can find no one "
          "who measures up.\n"));
      goto leave;
    }
  } else {
    prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
  }
  /* work out how many names this page shows */
  page[0] = 0;
  if (acct_cnt - curplr->list_pos <= page[1]) {
    page[1] = acct_cnt - curplr->list_pos;
  }
  if (buf9c12[0] != 'Q' && curplr->list_pos < acct_cnt - page[0]) {
    for (j = curplr->list_pos; curplr->list_pos + page[1] >= j; j++) {
      i = hero_ranks[j].list_idx;
    show_entry:
      /* the colour and the letter of the class */
      strcpy(tint, colour_to_ansi_buf1("`2"));
      if (lordlist[i].skill_class == 1) {
        strcpy(kind, colour_to_ansi_buf1("`0D"));
      }
      if (lordlist[i].skill_class == 2) {
        strcpy(kind, colour_to_ansi_buf1("`5M"));
      }
      if (lordlist[i].skill_class == 3) {
        strcpy(kind, colour_to_ansi_buf1("`1T"));
      }
      if (lordlist[i].sex == 5) {
        strcpy(mark, "F");
      }
      if (lordlist[i].sex == 0) {
        strcpy(mark, " ");
      }
      /* the figures, the name and the state as text */
      strcpy(score_txt, format_with_commas(lordlist[i].romance_count));
      extra = lordlist[i].player_kills;
      strcpy(extra_txt, format_with_commas(extra));
      strcpy(extra_txt, pad_colored_text(extra_txt, 12));
      strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
      strcpy(name_txt, colour_to_ansi_buf1(name_txt));
      /* alive or dead, padded to 6 */
      strcpy(state_txt, "Sick");
      if (lordlist[i].dead == 0) {
        strcpy(state_txt, "`%Alive");
      } else {
        strcpy(state_txt, "`4Dead");
      }
      strcpy(state_txt, pad_colored_text(state_txt, 6));
      strcpy(state_txt, colour_to_ansi_buf1(state_txt));
      /* the levels reached in each class, padded to 7 (the
         text is built but not shown, as in the original) */
      strcpy(rank_txt, "");
      /* a mark for each skill: bright from 40, normal from 20 */
      if ((unsigned char)lordlist[i].dk_skill > 39) {
        strcat(rank_txt, "`%D");
      }
      if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
          (unsigned char)lordlist[i].dk_skill < 40) {
        strcat(rank_txt, "`0D");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 39) {
        strcat(rank_txt, "`%M");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
          (unsigned char)lordlist[i].mystic_skill < 40) {
        strcat(rank_txt, "`5M");
      }
      if ((unsigned char)lordlist[i].thief_skill > 39) {
        strcat(rank_txt, "`%T");
      }
      if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
          (unsigned char)lordlist[i].thief_skill < 40) {
        strcat(rank_txt, "`1T");
      }
      strcpy(rank_txt, pad_colored_text(rank_txt, 7));
      /* mark the players who are on line, then print the line */
      strcpy(online, "");
      for (othusn = 0; othusn < nterms; othusn++) {
        othplr = ptrblok(plrblock, othusn);
        if (strlen(strip_color_codes(othplr->name)) > 2 && othplr->acct == i) {
          strcpy(online, colour_to_ansi_buf1("`bOn"));
        }
      }
      select_current_user();
      if (strlen(lordlist[i].name) <= 1) {
        goto leave;
      }
      prfmsg(RANKLAY, mark, kind, name_txt, tint, score_txt,
             l2as((long)lordlist[i].level), extra_txt, state_txt, online);
    }
    /* step to the next page */
    curplr->list_pos = curplr->list_pos + page[1];
    curplr->list_pos++;
    if (acct_cnt >= 18) {
      goto more;
    }
  }
leave:
  /* done: forget the position and return to the saved sub-state */
  curplr->list_pos = -1;
  usrptr->substt = curplr->pause_substt;
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  strcpy(curplr->menu_keys, curplr->saved_keys);
  return;
more:
#endif
  /* more to see: send the page and wait for a key */
  flush_output(usrnum);
  prfmsg(PAUSE1);
}

#ifdef GCWINNT
/*
The table of the armour shop: armour number 1 to 15 gives the name
(copied to NAME), the price (a long) and the defence value.  An unknown
number changes nothing.
*/
#else
/*
The table of the armour shop: armour number 1 to 15 gives the name
(copied to NAME), the price (a long) and the defence value.  An unknown
number changes nothing.
*/
#endif
/* Return the selected armour's name, price, and defence through output
 * arguments. */
void armour_table(              /* armour number to its data            */
                  int armour,   /*   armour number, 1 to 15             */
#ifdef GCWINNT
                  char *name,   /*   receives the name                  */
                  long *price,  /*   receives the price                 */
                  int *defence) /*   receives the defence value         */
#else
                  char* name,   /*   receives the name                  */
                  long* price,  /*   receives the price                 */
                  int* defence) /*   receives the defence value         */
#endif
{
  /* armour 1 */
  if (armour == 1) {
    strcpy(name, "Coat");
    *price = 200L;
    *defence = 1;
  }
  /* armour 2 */
  if (armour == 2) {
    strcpy(name, "Heavy Coat");
    *price = 1000L;
    *defence = 3;
  }
  /* armour 3 */
  if (armour == 3) {
    strcpy(name, "Leather Vest");
    *price = 3000L;
    *defence = 10;
  }
  /* armour 4 */
  if (armour == 4) {
    strcpy(name, "Bronze Armour");
    *price = 10000L;
    *defence = 15;
  }
  /* armour 5 */
  if (armour == 5) {
    strcpy(name, "Iron Armour");
    *price = 30000L;
    *defence = 25;
  }
  /* armour 6 */
  if (armour == 6) {
    strcpy(name, "Graphite Armour");
    *price = 100000L;
    *defence = 35;
  }
  /* armour 7 */
  if (armour == 7) {
    strcpy(name, "Erdricks Armour");
    *price = 150000L;
    *defence = 50;
  }
  /* armour 8 */
  if (armour == 8) {
    strcpy(name, "Armour Of Death");
    *price = 200000L;
    *defence = 75;
  }
  /* armour 9 */
  if (armour == 9) {
    strcpy(name, "Able's Armour");
    *price = 400000L;
    *defence = 100;
  }
  /* armour 10 */
  if (armour == 10) {
    strcpy(name, "Full Body Armour");
    *price = 1000000L;
    *defence = 150;
  }
  /* armour 11 */
  if (armour == 11) {
    strcpy(name, "Blood Armour");
    *price = 4000000L;
    *defence = 225;
  }
  /* armour 12 */
  if (armour == 12) {
    strcpy(name, "Magic Protection");
    *price = 10000000L;
    *defence = 300;
  }
  /* armour 13 */
  if (armour == 13) {
    strcpy(name, "Belar's Mail");
    *price = 40000000L;
    *defence = 400;
  }
  /* armour 14 */
  if (armour == 14) {
    strcpy(name, "Golden Armour");
    *price = 100000000L;
    *defence = 600;
  }
  /* armour 15 */
  if (armour == 15) {
    strcpy(name, "Armour Of Lore");
    *price = 400000000L;
    *defence = 1000;
  }
}

#ifdef GCWINNT
/*
The table of the weapon shop, twin of the armour table: weapon number 1
to 15 gives the name (copied to NAME), the price (a long) and the
attack value.  An unknown number changes nothing.
*/
#else
/*
The table of the weapon shop, twin of the armour table: weapon number 1
to 15 gives the name (copied to NAME), the price (a long) and the
attack value.  An unknown number changes nothing.
*/
#endif
/* Return the selected weapon's name, price, and attack power through output
 * arguments. */
void weapon_table(             /* weapon number to its data            */
                  int weapon,  /*   weapon number, 1 to 15             */
#ifdef GCWINNT
                  char *name,  /*   receives the name                  */
                  long *price, /*   receives the price                 */
                  int *power)  /*   receives the attack value          */
#else
                  char* name,  /*   receives the name                  */
                  long* price, /*   receives the price                 */
                  int* power)  /*   receives the attack value          */
#endif
{
  /* weapon 1 */
  if (weapon == 1) {
    strcpy(name, "Stick");
    *price = 200L;
    *power = 5;
  }
  /* weapon 2 */
  if (weapon == 2) {
    strcpy(name, "Dagger");
    *price = 1000L;
    *power = 10;
  }
  /* weapon 3 */
  if (weapon == 3) {
#ifdef GCWINNT
    strcpy(name, "Short Sword");
#else
    strcpy(name, "Short Sword");
#endif
    *price = 3000L;
    *power = 20;
  }
  /* weapon 4 */
  if (weapon == 4) {
#ifdef GCWINNT
    strcpy(name, "Long Sword");
#else
    strcpy(name, "Long Sword");
#endif
    *price = 10000L;
    *power = 30;
  }
  /* weapon 5 */
  if (weapon == 5) {
    strcpy(name, "Huge Axe");
    *price = 30000L;
    *power = 40;
  }
  /* weapon 6 */
  if (weapon == 6) {
    strcpy(name, "Bone Cruncher");
    *price = 100000L;
    *power = 60;
  }
  /* weapon 7 */
  if (weapon == 7) {
    strcpy(name, "Twin Swords");
    *price = 150000L;
    *power = 80;
  }
  /* weapon 8 */
  if (weapon == 8) {
    strcpy(name, "Power Axe");
    *price = 200000L;
    *power = 120;
  }
  /* weapon 9 */
  if (weapon == 9) {
    strcpy(name, "Able's Sword");
    *price = 400000L;
    *power = 180;
  }
  /* weapon 10 */
  if (weapon == 10) {
    strcpy(name, "Wan's Weapon");
    *price = 1000000L;
    *power = 250;
  }
  /* weapon 11 */
  if (weapon == 11) {
    strcpy(name, "Spear Of Gold");
    *price = 4000000L;
    *power = 350;
  }
  /* weapon 12 */
  if (weapon == 12) {
    strcpy(name, "Crystal Shard");
    *price = 10000000L;
    *power = 500;
  }
  /* weapon 13 */
  if (weapon == 13) {
    strcpy(name, "Nira's Teeth");
    *price = 40000000L;
    *power = 800;
  }
  /* weapon 14 */
  if (weapon == 14) {
    strcpy(name, "Blood Sword");
    *price = 100000000L;
    *power = 1200;
  }
  /* weapon 15 */
  if (weapon == 15) {
    strcpy(name, "Death Sword");
    *price = 400000000L;
    *power = 1800;
  }
}

#ifdef GCWINNT
/*
The bank of the realm (state 0x44).  The player has the gold in hand
(+0x6D of the channel record) and the gold in the bank (+0x71).  On the
first call (+0x3BA is 1) the bank's greeting is shown.  The keys are D
(deposit), W (withdraw), T (transfer to another player) and Q or R
(back to the town square).  D, W and T each ask for an amount; the
amount typed arrives when +0x3BC is 2, and the sub-state in +0x27B
(5 deposit, 0xA withdraw, 0xF transfer) says which of the three it is
for.  An amount of 1 means "all of it".  A deposit or withdrawal is
refused when the player does not have that much or the amount is
negative.  A transfer is also refused when it is more than the courier
will carry (the sysop's limit in the configuration record), and when
the player has already sent as many transfers as the sysop allows today
the T key is refused at once.  A good transfer asks for the name of the
receiver (state 0x14); once the name is known the gold is taken from
the sender's bank, added to the receiver's bank, and the receiver finds
a bank note in the mail file.  Always returns 1 (or what the town square
returns for Q and R).
(sic) BCC32 note: the original has no else between the first-call
arm and the amount arms; each arm that finishes the call says
return(1) and the compiler merges the shared ending.
*/
#else
/*
The bank of the realm (state 0x44).  The player has the gold in hand
(+0x6D of the channel record) and the gold in the bank (+0x71).  On the
first call (+0x3BA is 1) the bank's greeting is shown.  The keys are D
(deposit), W (withdraw), T (transfer to another player) and Q or R
(back to the town square).  D, W and T each ask for an amount; the
amount typed arrives when +0x3BC is 2, and the sub-state in +0x27B
(5 deposit, 0xA withdraw, 0xF transfer) says which of the three it is
for.  An amount of 1 means "all of it".  A deposit or withdrawal is
refused when the player does not have that much or the amount is
negative.  A transfer is also refused when it is more than the courier
will carry (the sysop's limit in the configuration record), and when
the player has already sent as many transfers as the sysop allows today
the T key is refused at once.  A good transfer asks for the name of the
receiver (state 0x14); once the name is known the gold is taken from
the sender's bank, added to the receiver's bank, and the receiver finds
a bank note in the mail file.  Always returns 1 (or what the town square
returns for Q and R).
Compiler note: the original has no else between the first-call
arm and the amount arms; each arm that finishes the call says
return(1) and the compiler merges the shared ending.
*/
#endif
/* The bank of the realm (state 0x44). */
int bank_menu(void) /* the bank                             */
{
  char sirma[8];      /* "sir" or "ma'am" for the text */
  long amt;           /* the amount typed             */
  long bal;           /* gold to show with commas     */
  char bank_txt[20];  /* gold in the bank, commas     */
  char gold_txt[20];  /* gold in hand, commas         */
  char limit_txt[20]; /* the courier's limit, commas  */
  char path[100];     /* the receiver's mail file     */
  char note[200];     /* the text of the bank note    */

  usrptr->substt = 68;
  /* the gold in hand and in the bank, with commas, for the prompts */
  bal = chan_a->gold;
  strcpy(gold_txt, format_with_commas(bal));
  bal = chan_a->bank_gold;
  strcpy(bank_txt, format_with_commas(bal));
  /* first call: show the bank's greeting */
  if (curplr->draw_screen == 1) {
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    prfmsg(BANK);
    show_prompt_with_figures(usrnum);
    buf9c12[0] = 0;
    return (1);
  }
  /* an amount has been typed */
  if (curplr->input_mode == 2) {
    set_menu_keys_for_state();
    curplr->input_mode = 1;
    amt = atol(margv[0]);
    /* deposit (sub-state 5) */
    if (curplr->state == 5) {
      /* an amount of 1 means all the gold in hand */
      if (amt == 1) {
        amt = chan_a->gold;
      }
      /* not enough gold in hand */
      if (chan_a->gold < amt) {
        prf(
            colour_to_ansi_buf1("\n  `0\"I'm afraid you don't have that much on"
                                " you sir.\"\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      if (amt < 0) {
        prf(
            colour_to_ansi_buf1("\n  `0\"That is called WITHDRAWING my"
                                " friend.\"\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* move the gold into the bank */
      chan_a->bank_gold += amt;
      chan_a->gold -= amt;
      show_prompt_with_figures(usrnum);
    }
    /* withdraw (sub-state 0xA) */
    if (curplr->state == 10) {
      /* an amount of 1 means all the gold in the bank */
      if (amt == 1) {
        amt = chan_a->bank_gold;
      }
      /* not enough gold in the bank */
      if (chan_a->bank_gold < amt) {
        if (chan_a->sex == 0) {
          strcpy(sirma, "sir");
        } else {
          strcpy(sirma, "ma'am");
        }
        prf(colour_to_ansi_buf1("\n  `0\"I'm afraid you don't have that much in"
                                " your account %s.\"\n"),
            sirma);
        show_prompt_with_figures(usrnum);
        return (1);
      }
      if (amt < 0) {
        prf(
            colour_to_ansi_buf1("\n  `0\"So - you want to withdraw by GIVING us"
                                " money?\"\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* move the gold out of the bank */
      chan_a->bank_gold -= amt;
      chan_a->gold += amt;
      show_prompt_with_figures(usrnum);
    }
    /* transfer (sub-state 0xF): the amount to send */
    if (curplr->state == 15) {
      /* an amount of 1 means all the gold in the bank */
      if (amt == 1) {
        amt = chan_a->bank_gold;
      }
      /* nothing in the bank to send */
      if (amt == 0) {
        prf(
            colour_to_ansi_buf1("\n  `2You decide to keep your money around a"
                                " little longer.\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* not enough gold in the bank */
      if (chan_a->bank_gold < amt) {
        prf(
            colour_to_ansi_buf1("\n  `0\"You don't have that much in your"
                                " account!\"\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      if (amt < 0) {
        prf(colour_to_ansi_buf1("\n  `0\"Why are you being so negetive?\"\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* more than the courier can carry (the sysop's limit) */
      if (lordcfg.transfer_limit < amt) {
        strcpy(limit_txt, format_with_commas(lordcfg.transfer_limit));
        prf(colour_to_ansi_buf1("\n  `0\"Our courier can only carry `$%s`0 gold"
                                " at once!\"\n"),
            limit_txt);
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* a good amount: ask who is to receive it */
      prf(
          colour_to_ansi_buf1("\n  `0\"And who would you like to send this"
                              " to?\"\n"));
      curplr->state = 20;
      curplr->transfer_gold = amt;
      prompt_for_player_name();
      return (1);
    }
  }
  /* the receiver's name has been chosen: carry out the transfer */
  if (curplr->name_search == 5 && curplr->state == 0x14) {
    curplr->name_search = 0;
    curplr->state = 0;
    /* one more transfer sent today */
    chan_a->transfers_today++;
    prf(colour_to_ansi_buf1("\n\n  `%Gold sent!\n"));
    /* take it from the sender's bank, add it to the receiver's */
    chan_a->bank_gold -= curplr->transfer_gold;
    read_player_record();
    chan_b->bank_gold += curplr->transfer_gold;
    save_player_from_chan_b();
    /* leave a bank note in the receiver's mail file */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
    append_text_to_file("\n  `%BANK NOTE:\n", path);
    append_text_to_file(
        "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
        "-=-\n",
        path);
    sprintf(note,
            "  `0%s `2has transferred`0 %s `2gold\n  `2to your"
            " account.\n",
            curplr->name, format_with_commas(curplr->transfer_gold));
    append_text_to_file(note, path);
    curplr->acct_b = -1;
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* a key at the bank's menu */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    /* back to the town square */
    curplr->state = 0;
    usrptr->substt = 282;
    curplr->draw_screen = 1;
    return (main_menu_command());
  }
  if (buf9c12[0] == 'D') {
    /* deposit: ask how much */
    prfmsg(BANKHOW, gold_txt, bank_txt);
    curplr->input_mode = 2;
    curplr->prompt_msg = BANKHOW;
    curplr->state = 5;
    return (1);
  }
  if (buf9c12[0] == 'W') {
    /* withdraw: ask how much */
    prfmsg(BANKWITH, gold_txt, bank_txt);
    curplr->input_mode = 2;
    curplr->prompt_msg = BANKWITH;
    curplr->state = 10;
    return (1);
  }
  if (buf9c12[0] == 'T') {
    /* transfer: refused when today's transfers are used up */
    if (chan_a->transfers_today >= lordcfg.transfers_per_day) {
      prf(
          colour_to_ansi_buf1("\n\n  `0\"Sorry, all riders are currently on"
                              " errands.  Maybe tomorrow.\"\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    prfmsg(BANKTRAN, gold_txt, bank_txt);
    curplr->prompt_msg = BANKTRAN;
    curplr->input_mode = 2;
    curplr->state = 15;
#ifdef GCWINNT

    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Starts a fight with a random enemy of the area.  The argument is the
area (1 for the first, 11 enemies in each): a record number from
(area - 1) * 11 + 1 to (area - 1) * 11 + 10 is picked and read from
LENEMY.DAT, whose records hold the enemy's name, its two attack
texts and four numbers.  The roll is repeated until the name has at
least 3 characters (an empty record is skipped).  The enemy is copied
into the player record, the player loses one forest fight, and the
fight starts (state 0xEE).  One time in ten the enemy surprises the
player and hits first, which may kill the player; otherwise the player
has the first strike.  Returns 0 when LENEMY.DAT cannot be opened, else
what the fight routine returns.
*/
#else
/*
Starts a fight with a random enemy of the area.  The argument is the
area (1 for the first, 11 enemies in each): a record number from
(area - 1) * 11 + 1 to (area - 1) * 11 + 10 is picked and read from
LENEMY.DAT, whose records hold the enemy's name, its two attack
texts and four numbers.  The roll is repeated until the name has at
least 3 characters (an empty record is skipped).  The enemy is copied
into the player record, the player loses one forest fight, and the
fight starts (state 0xEE).  One time in ten the enemy surprises the
player and hits first, which may kill the player; otherwise the player
has the first strike.  Returns 0 when LENEMY.DAT cannot be opened, else
what the fight routine returns.
*/
#endif
/* Start a fight with a random enemy of the area. */
int start_forest_fight(          /* start a fight with an enemy          */
                       int area) /*   area number, 1 to 12               */
{
  int n;         /* the record number            */
  long reclen;   /* size of a record             */
#ifdef GCWINNT
  FILE *fp;      /* LENEMY.DAT                   */
#else
  FILE* fp;      /* LENEMY.DAT                   */
#endif
  char path[80]; /* path of LENEMY.DAT           */

  do {
    /* pick one of the area's enemies */
#ifdef GCWINNT
    n = random(10) + 1;
    n = n + area * 11 - 11;
    sprintf(path, "RTSLORD%s\\LENEMY.DAT", LORD_INSTANCE);
#else
    n = (int)(rand() * 10L / 32768L) + 1;
    n = (area - 1) * 11 + n;
    sprintf(path, "RTSLORD%s\\LENEMY.DAT", GAME_NO);
#endif
    fp = fopen(path, "rb");
    if (fp == NULL) {
      prf("Error, can't open %s!", path);
      return (0);
    }
#ifdef GCWINNT
    reclen = sizeof(struct enemy);
#else
    reclen = 239L;
#endif
    /* read the record and copy its three texts into the player */
#ifdef GCWINNT
    fseek(fp, (long)n * reclen, 0);
#else
    fseek(fp, (long)n * 239L, 0);
#endif
    fread(&enemyrec, (int)reclen, 1, fp);
    fclose(fp);
    pascal_to_c_string(curplr->foe_name, enemyrec.name_len, enemyrec.name_text);
    pascal_to_c_string(curplr->foe_attack, enemyrec.attack_len,
                       enemyrec.attack);
    pascal_to_c_string(curplr->foe_death_text, enemyrec.death_len,
                       enemyrec.death_text);
  } while (strlen(curplr->foe_name) < 3);
  /* one forest fight used up */
  chan_a->forest_fights--;
  /* the enemy's four numbers */
  curplr->foe_strength = enemyrec.strength;
  curplr->foe_gold = enemyrec.gold;
  curplr->foe_exp = enemyrec.experience;
  curplr->foe_hp = enemyrec.hit_points;
  curplr->foe_defense = 0;
  curplr->acct_b = -1;
  /* show the enemy and start the fight */
  prfmsg(FIGHT, curplr->foe_name);
  usrptr->substt = 238;
  curplr->draw_screen = 1;
  flush_output(usrnum);
  /* one in ten: the enemy surprises the player */
#ifdef GCWINNT
  if (random(10) == 1) {
#else
  if ((int)(rand() * 10L / 32768L) == 1) {
#endif
    prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"), curplr->foe_name);
    monster_hits_back();
    if (chan_a->hit_points < 1) {
      /* the surprise attack killed the player */
      return (resolve_fight_outcome());
    }
  } else {
    prf(colour_to_ansi_buf1(
        "  `2Your skill allows you to get the first strike.\r\r"));
  }
  return (fight_round_key_command());
}

#ifdef GCWINNT
/*
Tells what the character looks like.  The first argument is the flag
in the channel record at +0xA2 (zero for a man, anything else for a
woman) and the second is the looks score at +0x79, 1 to 99; below 1
and above 99 have a text of their own.  The matching description is
copied to the buffer in the third argument, to be written after the
player's name ("... is the ugliest person in the realm. Easily.").
There are two complete tables, one for each sex, of 101 texts each.
(sic) BCC32 note: the first table is the then-part and the second
the else-part of one if; no arm returns early.
*/
#else
/*
Tells what the character looks like.  The first argument is the flag
in the channel record at +0xA2 (zero for a man, anything else for a
woman) and the second is the looks score at +0x79, 1 to 99; below 1
and above 99 have a text of their own.  The matching description is
copied to the buffer in the third argument, to be written after the
player's name ("... is the ugliest person in the realm. Easily.").
There are two complete tables, one for each sex, of 101 texts each.
Compiler note: the first table is the then-part and the second
the else-part of one if; no arm returns early.
*/
#endif
/* Write the character's appearance description into the caller's buffer. */
void describe_looks(int sex,    /* 0 for a man                  */
                    int charm,  /* looks score, 1 to 99         */
#ifdef GCWINNT
                    char *text) /* receives the description     */
#else
                    char* text) /* receives the description     */
#endif
{
  if (sex == 0) {
    /* a score below 1 */
    if (charm < 1) {
      strcpy(text, "is the ugliest person in the realm. Easily.");
    }
    /* scores 1 to 3 */
    if (charm == 1) {
      strcpy(text, "looks like a fresh piece of troll dung.");
    }
    if (charm == 2) {
      strcpy(text, "needs a wizard to fix that ugly mug!");
    }
    if (charm == 3) {
      strcpy(text, "is so ugly he makes Barak look good!");
    }
    /* scores 4 to 6 */
    if (charm == 4) {
      strcpy(text, "has arms that are made of noodles.");
    }
    if (charm == 5) {
      strcpy(text, "is so dumb, he doesn't know how dumb he is.");
    }
    if (charm == 6) {
      strcpy(text, "isn't what you would call good, or even ok looking.");
    }
    /* scores 7 to 9 */
    if (charm == 7) {
      strcpy(text, "reminds me of a cabbage.");
    }
    if (charm == 8) {
      strcpy(text, "gives new meaning to the word 'dingleberry'.");
    }
    if (charm == 9) {
      strcpy(text, "needs to learn the meaning of 'showering'.");
    }
    /* scores 10 to 12 */
    if (charm == 10) {
      strcpy(text, "scares small children with his face!");
    }
    if (charm == 11) {
      strcpy(text, "isn't the ugliest mother, but he looks like a woman.");
    }
    if (charm == 12) {
      strcpy(text, "doesn't have very proud parents.");
    }
    /* scores 13 to 15 */
    if (charm == 13) {
      strcpy(text, "makes women give up on the male race.");
    }
    if (charm == 14) {
      strcpy(text, "isn't what you would call 'handsome'...");
    }
    if (charm == 15) {
      strcpy(text, "isn't troll dung, but he ain't that great either.");
    }
    /* scores 16 to 18 */
    if (charm == 16) {
      strcpy(text,
             "is better then other fellows out there.  A few"
             " anyway.");
    }
    if (charm == 17) {
      strcpy(text, "should be the birthcontrol spokesperson.");
    }
    if (charm == 18) {
      strcpy(text, "is ok..If you don't care about outward appearances.");
    }
    /* scores 19 to 21 */
    if (charm == 19) {
      strcpy(text,
             "is ok, except his left eye is always looking at his"
             " right.");
    }
    if (charm == 20) {
      strcpy(text, "is alright looking...After 10 mugs of ale.");
    }
    if (charm == 21) {
      strcpy(text, "makes halder seem ultra cool.");
    }
    /* scores 22 to 24 */
    if (charm == 22) {
      strcpy(text, "has a nice face - but his body is of an Old Woman!");
    }
    if (charm == 23) {
      strcpy(text, "is a nice boy.  But only a boy");
    }
    if (charm == 24) {
      strcpy(text,
             "wouldn't be so bad if his breasts didn't sag like an"
             " Old Womans!");
    }
    /* scores 25 to 27 */
    if (charm == 25) {
      strcpy(text, "must be a level one boy, he's so weak.");
    }
    if (charm == 26) {
      strcpy(text,
#ifdef GCWINNT
             "is only one step away from good looking..But a long"
#else
             "is only one step away from good looking..But a long"
#endif
             " one.");
    }
    if (charm == 27) {
      strcpy(text, "screams like a woman when he is scared!");
    }
    /* scores 28 to 30 */
    if (charm == 28) {
      strcpy(text, "drinks milk at the Inn!");
    }
    if (charm == 29) {
      strcpy(text, "always smells like Violet's perfume!");
    }
    if (charm == 30) {
      strcpy(text, "is very average looking.  Not bad at all.");
    }
    /* scores 31 to 33 */
    if (charm == 31) {
      strcpy(text, "is fine except for that huge nose!");
    }
    if (charm == 32) {
      strcpy(text, "is a pretty boy, but with no heart.");
    }
    if (charm == 33) {
      strcpy(text, "is fine, but he wears lipstick.");
    }
    /* scores 34 to 36 */
    if (charm == 34) {
#ifdef GCWINNT
      strcpy(text, "is fairly strapping, but his hair is SOOO long!");
#else
      strcpy(text, "is fairly strapping, but his hair is SOOO long!");
#endif
    }
    if (charm == 35) {
      strcpy(text, "is definatly above average - but only just.");
    }
    if (charm == 36) {
      strcpy(text, "has an honest face.  But does that mean he's honest?");
    }
    /* scores 37 to 39 */
    if (charm == 37) {
      strcpy(text, "is a lady killer.  Literally.");
    }
    if (charm == 38) {
      strcpy(text, "face doesn't hurt the eyes, but he is no Seth Able!");
    }
    if (charm == 39) {
      strcpy(text, "has a great body, but a bad complexion.");
    }
    /* scores 40 to 42 */
    if (charm == 40) {
      strcpy(text, "looks good - but seems a little superficial.");
    }
    if (charm == 41) {
      strcpy(text, "is rather attractive.. Not at all ugly.");
    }
    if (charm == 42) {
      strcpy(text, "is a very suitable suitor..");
    }
    /* scores 43 to 45 */
    if (charm == 43) {
      strcpy(text, "seems to use deodorant, a definate plus.");
    }
    if (charm == 44) {
      strcpy(text, "is very sweet.  In his own way.");
    }
    if (charm == 45) {
      strcpy(text, "is definitely a good catch.");
    }
    /* scores 46 to 48 */
    if (charm == 46) {
      strcpy(text, "is nice in body and spirit.");
    }
    if (charm == 47) {
      strcpy(text, "would make a good father.");
    }
    if (charm == 48) {
      strcpy(text, "seems to have a lot going for him.");
    }
    /* scores 49 to 51 */
    if (charm == 49) {
      strcpy(text, "likes to help the elderly, very decent of him.");
    }
    if (charm == 50) {
      strcpy(text, "is a very good man - been through a lot.");
    }
    if (charm == 51) {
      strcpy(text, "is very secure and sure of himself.");
    }
    /* scores 52 to 54 */
    if (charm == 52) {
      strcpy(text, "has an irresistable lopsided grin.");
    }
    if (charm == 53) {
      strcpy(text, "has a beautiful body.");
    }
    if (charm == 54) {
      strcpy(text, "is a wonderful warrior.");
    }
    /* scores 55 to 57 */
    if (charm == 55) {
      strcpy(text, "is a hero, a very good man to have around.");
    }
    if (charm == 56) {
      strcpy(text, "has mighty pecs!");
    }
    if (charm == 57) {
      strcpy(text, "has a huge amount of honor.");
    }
    /* scores 58 to 60 */
    if (charm == 58) {
      strcpy(text, "has many virtues, including putting the lid down.");
    }
    if (charm == 59) {
      strcpy(text, "is smart enough to run if he has to.");
    }
    if (charm == 60) {
      strcpy(text, "can quaff more liquor in an hour then anyone!");
    }
    /* scores 61 to 63 */
    if (charm == 61) {
      strcpy(text, "is a real man.  A knocka knocka knockout!");
    }
    if (charm == 62) {
      strcpy(text, "is quite a nice chuck of meat.");
    }
    if (charm == 63) {
      strcpy(text, "has features chiseled in stone.");
    }
    /* scores 64 to 66 */
    if (charm == 64) {
      strcpy(text, "has muscles hard as rock - yet a sensitive side.");
    }
    if (charm == 65) {
      strcpy(text, "rocks the world with every blow.");
    }
    if (charm == 66) {
      strcpy(text, "is a noble individual.");
    }
    /* scores 67 to 69 */
    if (charm == 67) {
      strcpy(text, "can drink a river and not burst.  Yes it's true.");
    }
    if (charm == 68) {
      strcpy(text, "would give his life for his love.");
    }
    if (charm == 69) {
      strcpy(text, "can supposedly please a woman all night.");
    }
    /* scores 70 to 72 */
    if (charm == 70) {
      strcpy(text, "makes the Baldwin brothers look like schoolboys.");
    }
    if (charm == 71) {
      strcpy(text, "makes Stallone look like he needs to workout.");
    }
    if (charm == 72) {
      strcpy(text, "is like a medieval Fabio!");
    }
    /* scores 73 to 75 */
    if (charm == 73) {
      strcpy(text, "has lots of women chasing him.");
    }
    if (charm == 74) {
      strcpy(text, "is grade A male - With a nice T-Bone!");
    }
    if (charm == 75) {
      strcpy(text, "is too sexy for his hat.  What do you think of that?");
    }
    /* scores 76 to 78 */
    if (charm == 76) {
      strcpy(text, "is not a fake, he is for real.");
    }
    if (charm == 77) {
      strcpy(text,
             "is so muscular, his breast are larger then most"
             " womens!");
    }
    if (charm == 78) {
      strcpy(text, "makes women quiver at the slightest touch.");
    }
    /* scores 79 to 81 */
    if (charm == 79) {
      strcpy(text, "dances better then anyone in the village!");
    }
    if (charm == 80) {
      strcpy(text, "has a sexier accent then By\242rk almost!");
    }
    if (charm == 81) {
      strcpy(text, "makes Jason Priestly look homely!");
    }
    /* scores 82 to 84 */
    if (charm == 82) {
      strcpy(text, "sings nearly as good as Seth Able.");
    }
    if (charm == 83) {
      strcpy(text, "has a better sense of humor than Tim Allen.");
    }
    if (charm == 84) {
      strcpy(text, "does NOT shop at the goodwill..A very good syne.");
    }
    /* scores 85 to 87 */
    if (charm == 85) {
      strcpy(text, "would look handsome no matter what clothes he wore.");
    }
    if (charm == 86) {
      strcpy(text, "is very nearly the perfect looking man.");
    }
    if (charm == 87) {
      strcpy(text, "is an absolute dream!");
    }
    /* scores 88 to 90 */
    if (charm == 88) {
      strcpy(text, "looks a bit like Elvis - (When he looked good)");
    }
    if (charm == 89) {
      strcpy(text, "could lift a house if he had to!");
    }
    if (charm == 90) {
      strcpy(text, "has a better top ten list then David Letterman!");
    }
    /* scores 91 to 93 */
    if (charm == 91) {
      strcpy(text, "has a smile like butter!");
    }
    if (charm == 92) {
      strcpy(text, "is so good looking he makes people varclempht!");
    }
    if (charm == 93) {
      strcpy(text, "must have been modeled after Hercules!");
    }
    /* scores 94 to 96 */
    if (charm == 94) {
      strcpy(text, "makes women go insane!  So hot!");
    }
    if (charm == 95) {
      strcpy(text, "is truly a work of art.");
    }
    if (charm == 96) {
      strcpy(text, "is as good looking as Seth Able!");
    }
    /* scores 97 to 99 */
    if (charm == 97) {
      strcpy(text, "makes womens chemicals boil!");
    }
    if (charm == 98) {
      strcpy(text, "will hold a woman afterwords!");
    }
    if (charm == 99) {
      strcpy(text, "is IT.  There is no one better looking.");
    }
    /* a score above 99 */
    if (charm > 99) {
      strcpy(text, "has a God Like body, and soul to match.");
    }
  } else {
    /* a score below 1 */
    if (charm < 1) {
      strcpy(text, "is the ugliest person in the realm. Easily.");
    }
    /* scores 1 to 3 */
    if (charm == 1) {
      strcpy(text, "is a cow - Not even a good looking one.");
    }
    if (charm == 2) {
      strcpy(text, "needs a wizard to fix that ugly mug!");
    }
    if (charm == 3) {
      strcpy(text, "is so ugly she makes The Old Woman look good!");
    }
    /* scores 4 to 6 */
    if (charm == 4) {
      strcpy(text, "has breasts that sag hugely.");
    }
    if (charm == 5) {
      strcpy(text, "is so dumb, she doesn't know how dumb she is.");
    }
    if (charm == 6) {
      strcpy(text, "isn't what you would call good, or even ok looking.");
    }
    /* scores 7 to 9 */
    if (charm == 7) {
      strcpy(text, "reminds me of a cabbage.");
    }
    if (charm == 8) {
      strcpy(text, "gives new meaning to the word 'dingleberry'.");
    }
    if (charm == 9) {
      strcpy(text, "needs to learn the meaning of 'showering'.");
    }
    /* scores 10 to 12 */
    if (charm == 10) {
      strcpy(text, "scares small children with her face!");
    }
    if (charm == 11) {
      strcpy(text, "doesn't make it easy to tell her gender.");
    }
    if (charm == 12) {
      strcpy(text, "doesn't have very proud parents.");
    }
    /* scores 13 to 15 */
    if (charm == 13) {
      strcpy(text, "is a little on the hefty side. (Moo)");
    }
    if (charm == 14) {
      strcpy(text, "isn't what you would call 'pretty'...");
    }
    if (charm == 15) {
      strcpy(text, "isn't a cow, but she ain't that great either.");
    }
    /* scores 16 to 18 */
    if (charm == 16) {
      strcpy(text, "is better then other women out there.  A few anyway.");
    }
    if (charm == 17) {
      strcpy(text, "should be the birthcontrol spokesperson.");
    }
    if (charm == 18) {
      strcpy(text, "is ok..If you don't care about outward appearances.");
    }
    /* scores 19 to 21 */
    if (charm == 19) {
      strcpy(text,
             "is ok, except her left eye is always looking at her"
             " right.");
    }
    if (charm == 20) {
      strcpy(text, "is alright looking...After 10 mugs of ale.");
    }
    if (charm == 21) {
      strcpy(text, "makes Roseanne seem thin.");
    }
    /* scores 22 to 24 */
    if (charm == 22) {
      strcpy(text, "has a nice face - but her body is of 10 year old boy!");
    }
    if (charm == 23) {
      strcpy(text, "is a nice girl.  But only girl");
    }
    if (charm == 24) {
      strcpy(text, "doesn't seem to possess a thing called breasts.");
    }
    /* scores 25 to 27 */
    if (charm == 25) {
      strcpy(text, "doesn't seem to like to comb her hair.");
    }
    if (charm == 26) {
      strcpy(text,
#ifdef GCWINNT
             "is only one step away from good looking..But a long"
#else
             "is only one step away from good looking..But a long"
#endif
             " one.");
    }
    if (charm == 27) {
      strcpy(text, "seems to ALWAYS smell funky.");
    }
    /* scores 28 to 30 */
    if (charm == 28) {
      strcpy(text, "wouldn't look that bad, if she washed.");
    }
    if (charm == 29) {
      strcpy(text, "always smells like Seths cologne!");
    }
    if (charm == 30) {
      strcpy(text, "is very average looking.  Not bad at all.");
    }
    /* scores 31 to 33 */
    if (charm == 31) {
      strcpy(text, "is fine except for that huge nose!");
    }
    if (charm == 32) {
      strcpy(text, "is a pretty girl, but with no heart.");
    }
    if (charm == 33) {
      strcpy(text, "is fine, but she wears a jockstrap.");
    }
    /* scores 34 to 36 */
    if (charm == 34) {
#ifdef GCWINNT
      strcpy(text, "is fairly cute, but her hair is too short.");
#else
      strcpy(text, "is fairly cute, but her hair is too short.");
#endif
    }
    if (charm == 35) {
      strcpy(text, "is definatly above average - but only just.");
    }
    if (charm == 36) {
      strcpy(text, "has an honest face.  But does that mean she's honest?");
    }
    /* scores 37 to 39 */
    if (charm == 37) {
      strcpy(text, "is a man killer.  Literally.");
    }
    if (charm == 38) {
      strcpy(text, "face doesn't hurt the eyes, but she is no Violet!");
    }
    if (charm == 39) {
      strcpy(text, "has a great body, but a bad complexion.");
    }
    /* scores 40 to 42 */
    if (charm == 40) {
      strcpy(text, "looks good - but seems a little superficial.");
    }
    if (charm == 41) {
      strcpy(text, "is rather attractive.. Not at all ugly.");
    }
    if (charm == 42) {
      strcpy(text, "is a very suitable woman..");
    }
    /* scores 43 to 45 */
    if (charm == 43) {
      strcpy(text, "seems to use deodorant, a definite plus.");
    }
    if (charm == 44) {
      strcpy(text, "is very sweet.  In her own way.");
    }
    if (charm == 45) {
      strcpy(text, "is definitley a good catch.");
    }
    /* scores 46 to 48 */
    if (charm == 46) {
      strcpy(text, "is nice in body and spirit.");
    }
    if (charm == 47) {
      strcpy(text, "would make a good mother.");
    }
    if (charm == 48) {
      strcpy(text, "seems to have a lot going for her.");
    }
    /* scores 49 to 51 */
    if (charm == 49) {
      strcpy(text, "likes to help the elderly, very decent of her.");
    }
    if (charm == 50) {
      strcpy(text, "is a very good woman - been through a lot.");
    }
    if (charm == 51) {
      strcpy(text, "is very secure and sure of herself.");
    }
    /* scores 52 to 54 */
    if (charm == 52) {
      strcpy(text, "has an irresistable lopsided grin.");
    }
    if (charm == 53) {
      strcpy(text, "has more curves then a circle!");
    }
    if (charm == 54) {
      strcpy(text, "looks like Shannen Doherty!");
    }
    /* scores 55 to 57 */
    if (charm == 55) {
      strcpy(text, "has very large er, tracts of land.");
    }
    if (charm == 56) {
      strcpy(text, "has a voice like a trickling stream.");
    }
    if (charm == 57) {
      strcpy(text, "has a huge amount of honor.");
    }
    /* scores 58 to 60 */
    if (charm == 58) {
      strcpy(text, "has many virtues, including not nagging!");
    }
    if (charm == 59) {
      strcpy(text, "is smart enough to watch 90210!");
    }
    if (charm == 60) {
      strcpy(text, "always seems to smell like a rose.");
    }
    /* scores 61 to 63 */
    if (charm == 61) {
      strcpy(text, "is a real woman!  A knocka knocka knockout!");
    }
    if (charm == 62) {
      strcpy(text, "looks like a blond, yet is smart.");
    }
    if (charm == 63) {
      strcpy(text, "looks so good, she should be in a rag mag!");
    }
    /* scores 64 to 66 */
    if (charm == 64) {
      strcpy(text, "could make a eunuch grow a tree!");
    }
    if (charm == 65) {
      strcpy(text, "rocks the world with every blow.");
    }
    if (charm == 66) {
      strcpy(text, "is sweet package of trusting beauty.");
    }
    /* scores 67 to 69 */
    if (charm == 67) {
      strcpy(text, "is a blue jean baby queen.");
    }
    if (charm == 68) {
      strcpy(text, "would give her life for her love.");
    }
    if (charm == 69) {
      strcpy(text, "can supposedly please a man all night.");
    }
    /* scores 70 to 72 */
    if (charm == 70) {
      strcpy(text, "makes the Olson Twins look like schoolgirls!");
    }
    if (charm == 71) {
      strcpy(text, "makes Kim Basinger look plain!");
    }
    if (charm == 72) {
      strcpy(text, "is like a medieval Cindy Crawford!");
    }
    /* scores 73 to 75 */
    if (charm == 73) {
      strcpy(text, "has lots of men chasing her.");
    }
    if (charm == 74) {
      strcpy(text, "is grade A female - With nice mellons!");
    }
    if (charm == 75) {
      strcpy(text, "is too sexy for her hat.  What do you think of that?");
    }
    /* scores 76 to 78 */
    if (charm == 76) {
      strcpy(text, "is note a fake, she is for real.");
    }
    if (charm == 77) {
      strcpy(text, "is so pretty, she would make a tree hard.");
    }
    if (charm == 78) {
      strcpy(text, "makes men quiver at the slightest touch.");
    }
    /* scores 79 to 81 */
    if (charm == 79) {
      strcpy(text, "dances better then anyone in the village!");
    }
    if (charm == 80) {
      strcpy(text, "has a sexier accent then By\242rk almost!");
    }
    if (charm == 81) {
      strcpy(text, "makes Jennie Garth look homely!");
    }
    /* scores 82 to 84 */
    if (charm == 82) {
      strcpy(text, "commands love by just walking by.");
    }
    if (charm == 83) {
      strcpy(text, "has a better sense of humor than Tim Allen.");
    }
    if (charm == 84) {
      strcpy(text, "does NOT shop at the goodwill..A very good syne.");
    }
    /* scores 85 to 87 */
    if (charm == 85) {
      strcpy(text, "would look wonderful no matter what clothes she wore.");
    }
    if (charm == 86) {
      strcpy(text, "is very nearly the perfect looking woman.");
    }
    if (charm == 87) {
      strcpy(text, "is an absolute dream!");
    }
    /* scores 88 to 90 */
    if (charm == 88) {
      strcpy(text,
             "looks a bit like Shirley Temple - (When she looked"
             " good)");
    }
    if (charm == 89) {
      strcpy(text, "makes men tingle like when they climbed the rope in..");
    }
    if (charm == 90) {
      strcpy(text, "has a better top ten list then David Letterman!");
    }
    /* scores 91 to 93 */
    if (charm == 91) {
      strcpy(text, "has a smile more beautiful then the sunrise.");
    }
    if (charm == 92) {
      strcpy(text, "is so good looking she makes people varclempht!");
    }
    if (charm == 93) {
      strcpy(text, "must have been modeled after a model.");
    }
    /* scores 94 to 96 */
    if (charm == 94) {
      strcpy(text, "makes men go insane!  So hot!");
    }
    if (charm == 95) {
      strcpy(text, "is truly a work of art.");
    }
    if (charm == 96) {
      strcpy(text, "is as good looking as Brenda Strong!");
    }
    /* scores 97 to 99 */
    if (charm == 97) {
      strcpy(text, "makes mens chemicals boil!");
    }
    if (charm == 98) {
      strcpy(text, "will still be there in the morning!");
    }
    if (charm == 99) {
      strcpy(text, "is IT.  There is no one better looking.");
    }
    /* a score above 99 */
    if (charm > 99) {
      strcpy(text, "has a fantastic body, and soul to match.");
    }
  }
}

#ifdef GCWINNT
/*
The healer (state 0x11A, or 0xD2 when the player came from the armour
shop).  The channel record holds the hit points (+0x48), their maximum
(+0x4E), the gold in hand (+0x6D) and the level (+0x7F); one hit point
costs five gold for each level.  On the first call (+0x3BA is 1) the
player who is already whole is told so (HEALFINE) and sent back, and
anybody else is shown the healer's screen (HEALERS) with the hit
points, the maximum, the gold and the price.  A typed amount
(+0x3BC is 2) is refused when it is below zero (HEALLESS), more than
the hit points that are missing (HEALMUCH) or more than the player can
pay for (HEALPOOR); a good amount is paid for and added to the hit
points (HEALALL).  The keys: Q or R leave (back to the town square, or
to the armour shop), C asks how many points to heal (HEALHOW) and H
heals as many as the player can pay for, up to the maximum.
*/
#else
/*
The healer (state 0x11A, or 0xD2 when the player came from the armour
shop).  The channel record holds the hit points (+0x48), their maximum
(+0x4E), the gold in hand (+0x6D) and the level (+0x7F); one hit point
costs five gold for each level.  On the first call (+0x3BA is 1) the
player who is already whole is told so (HEALFINE) and sent back, and
anybody else is shown the healer's screen (HEALERS) with the hit
points, the maximum, the gold and the price.  A typed amount
(+0x3BC is 2) is refused when it is below zero (HEALLESS), more than
the hit points that are missing (HEALMUCH) or more than the player can
pay for (HEALPOOR); a good amount is paid for and added to the hit
points (HEALALL).  The keys: Q or R leave (back to the town square, or
to the armour shop), C asks how many points to heal (HEALHOW) and H
heals as many as the player can pay for, up to the maximum.
*/
#endif
/* The healer (state 0x11A, or 0xD2 when the player came from the armour
 * shop). */
int healer_menu(void) /* the healer                           */
{
  long amt;          /* the amount typed             */
  long bal;          /* number to show with commas   */
  long need;         /* points to heal, then price   */
  char hp_txt[20];   /* hit points, with commas      */
  char max_txt[20];  /* maximum hit points           */
  char cost_txt[20]; /* price of one point           */
  char gold_txt[20]; /* gold in hand                 */

  /* the figures for the screen: gold, hit points, maximum, price */
  bal = chan_a->gold;
  strcpy(gold_txt, format_with_commas(bal));
  bal = chan_a->hit_points;
  strcpy(hp_txt, format_with_commas(bal));
  bal = chan_a->max_hit_points;
  strcpy(max_txt, format_with_commas(bal));
  bal = chan_a->level * 5;
  strcpy(cost_txt, format_with_commas(bal));
  if (curplr->draw_screen == 1) {
    /* first call: nothing to heal, or the screen */
    if (chan_a->hit_points == chan_a->max_hit_points) {
      prfmsg(HEALFINE);
      usrptr->substt = 282;
      curplr->pause_due = 1;
      set_menu_keys_for_state();
      curplr->draw_screen = 0;
      if (curplr->state == 1) {
        usrptr->substt = 210;
        curplr->pause_due = 1;
        set_menu_keys_for_state();
        curplr->draw_screen = 0;
        buf9c12[0] = 0;
      }
      return (1);
    }
    /* the healer's offer: the points that can be healed and their
       price */
    set_menu_keys_for_state();
    prfmsg(HEALERS, hp_txt, max_txt, gold_txt, cost_txt);
    curplr->draw_screen = 0;
    show_prompt_with_figures(usrnum);
    buf9c12[0] = 0;
    return (1);
  }
  if (curplr->input_mode == 2) {
    /* an amount has been typed */
    curplr->input_mode = 1;
    amt = atol(margv[0]);
    /* a negative number is refused */
    if (amt < 0) {
      prfmsg(HEALLESS);
      prfmsg(HEALPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
      return (1);
    }
    /* more than the missing hit points is refused */
    if (chan_a->max_hit_points - chan_a->hit_points < amt) {
      prfmsg(HEALMUCH);
      prfmsg(HEALPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
      return (1);
    }
    /* not enough gold for the healing */
    if (amt * (chan_a->level * 5) > chan_a->gold) {
      prfmsg(HEALPOOR, colour_to_ansi_buf1(curplr->name));
      prfmsg(HEALPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
      return (1);
    }
    /* pay and heal */
    chan_a->gold = chan_a->gold - amt * (chan_a->level * 5);
    chan_a->hit_points += amt;
    bal = amt;
    strcpy(hp_txt, format_with_commas(bal));
    prfmsg(HEALALL, hp_txt);
    prfmsg(HEALPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
  }
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    /* Q or R: leave */
    usrptr->substt = 282;
    curplr->draw_screen = 1;
    if (curplr->state == 1) {
      prfmsg(CLEAR);
      usrptr->substt = 210;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      buf9c12[0] = 0;
      return (1);
    }
    return (main_menu_command());
  } else if (buf9c12[0] == 'C') {
    /* C: ask for the amount */
    prfmsg(HEALHOW);
    curplr->input_mode = 2;
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'H') {
    /* H: heal as many points as the gold buys, up to the maximum */
    need = chan_a->gold / (chan_a->level * 5);
    if (chan_a->max_hit_points - chan_a->hit_points < need) {
      need = chan_a->max_hit_points - chan_a->hit_points;
    }
    bal = need;
    strcpy(hp_txt, format_with_commas(bal));
    bal = need * (chan_a->level * 5);
    strcpy(gold_txt, format_with_commas(bal));
    chan_a->hit_points += need;
    chan_a->gold = chan_a->gold - bal;
    prfmsg(HEALALL, hp_txt);
    if (chan_a->hit_points == chan_a->max_hit_points) {
      /* whole again: back to the town square or the shop */
      curplr->draw_screen = 1;
      usrptr->substt = 282;
      if (curplr->state == 1) {
        usrptr->substt = 210;
      }
      curplr->pause_due = 1;
#ifdef GCWINNT

      return 1;
#endif
    } else {
      prfmsg(HEALPMT, colour_to_ansi_buf1(lordlist[curplr->acct].name));
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The menu of the sysop's editors (state 0xF9, keys QXPGSKIU).  On the
first call (+0x3BA is 1) the prompt is shown and the hot keys are set.
Later calls take a key: Q or X leave (to the town square for a player
with an account, to the intro menu otherwise); G edits the
configuration, S the weapon names, K the
armour, U runs the editor at 4:838B, I the list of in-game modules, and
P edits a player: when PLAYER.DAT exists the record is read (+0x277 is
cleared first) and the editor of 2:653E starts, otherwise "No
PLAYER.DAT found" is shown.
*/
#else
/*
The menu of the sysop's editors (state 0xF9, keys QXPGSKIU).  On the
first call (+0x3BA is 1) the prompt is shown and the hot keys are set.
Later calls take a key: Q or X leave (to the town square for a player
with an account, to the intro menu otherwise); G edits the
configuration, S the weapon names, K the
armour, U runs the editor at 4:838B, I the list of in-game modules, and
P edits a player: when PLAYER.DAT exists the record is read (+0x277 is
cleared first) and the editor of 2:653E starts, otherwise "No
PLAYER.DAT found" is shown.
*/
#endif
/* The menu of the sysop's editors (state 0xF9, keys QXPGSKIU). */
int sysop_editor_menu(void) /* the sysop's editor menu              */
{
  char path[80]; /* the player file              */
#ifdef GCWINNT

  (void)curplr;
#endif

  if (curplr->draw_screen == 1) {
    /* first call: prompt and hot keys */
    curplr->prompt_msg = 249;
    show_prompt_with_figures(usrnum);
    usrptr->substt = 249;
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "QXPGSKIU");
#ifdef GCWINNT
    return 1;
#endif
  } else {
    if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
      /* Q or X: leave */
      curplr->draw_screen = 1;
      if (curplr->acct > -1) {
        return (main_menu_command());
      }
      return (intro_menu_command());
    }
    /* G: the configuration */
    if (buf9c12[0] == 'G') {
      curplr->draw_screen = 1;
      return (sysop_config_editor());
    }
    /* S: the weapon names */
    if (buf9c12[0] == 'S') {
      curplr->draw_screen = 1;
      return (sysop_swear_editor());
    }
    /* K: the armour */
    if (buf9c12[0] == 'K') {
      curplr->draw_screen = 1;
      return (sysop_keys_editor());
    }
    if (buf9c12[0] == 'U') {
      curplr->draw_screen = 1;
      return (sysop_cleanup_menu());
    }
    /* I: the in-game modules */
    if (buf9c12[0] == 'I') {
      curplr->draw_screen = 1;
      return (igm_manager_command());
    }
    /* P: edit a player */
    if (buf9c12[0] == 'P') {
#ifdef GCWINNT
      sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
      sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
      if (file_exists(path)) {
        curplr->acct_b = 0;
        read_player_record();
        curplr->draw_screen = 1;
        return (sysop_player_editor());
      }
      prf(
          colour_to_ansi_buf1("\n\n  `2No `0PLAYER.DAT `2found. (get someone to"
                              " play first)\n"));
      curplr->pause_due = 1;
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
State 0xA7, the wall of wisdom at the bar (prompt BAR2PMT's twin).
Players leave lines of wisdom in the file BAR.TXT.  On the first call
(+0x3BA is 1) the prompt is shown.  With +0x3BC at 2 the player has
just typed a line: it is cleaned (the rude-word filter when the
configuration asks for it), a line shorter than three letters is
refused ("Sorry, that just isn't interesting enough.") and any other
is appended to BAR.TXT under the player's name ("Wisdom injected.")
after which the file is trimmed to its last 18 lines.  Both go back to
the bar screen (state 0xCF; the key C does so too).  The key A starts a
new line: +0x3BC is set to 2 and the prompt BARSAY asks for it.
*/
#else
/*
State 0xA7, the wall of wisdom at the bar (prompt BAR2PMT's twin).
Players leave lines of wisdom in the file BAR.TXT.  On the first call
(+0x3BA is 1) the prompt is shown.  With +0x3BC at 2 the player has
just typed a line: it is cleaned (the rude-word filter when the
configuration asks for it), a line shorter than three letters is
refused ("Sorry, that just isn't interesting enough.") and any other
is appended to BAR.TXT under the player's name ("Wisdom injected.")
after which the file is trimmed to its last 18 lines.  Both go back to
the bar screen (state 0xCF; the key C does so too).  The key A starts a
new line: +0x3BC is set to 2 and the prompt BARSAY asks for it.
*/
#endif
/* State 0xA7, the wall of wisdom at the bar (prompt BAR2PMT's twin). */
int bar_wisdom_wall(void) /* the wall of wisdom at the bar        */
{
  char path[80];  /* the wisdom file               */
  char text[300]; /* one line for the file         */

  usrptr->substt = 167;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->input_mode == 2) {
    /* the line just typed: clean it, then keep it or scold */
    rstrin();
    if (lordcfg.swear_public != 0) {
      filter_rude_words(margv[0]);
    } else {
      clean_player_text(margv[0]);
    }
    if (strlen(margv[0]) < 3) {
      prf(colour_to_ansi_buf1(
              "\n  `2Sorry, that just isn't interesting enough."),
          margv[0]);
      btumil(usrnum, 0);
#ifdef GCWINNT
      goto bar; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (bar). */
#else
      goto bar;
#endif
    }
    /* the player's name, then the line, into BAR.TXT */
    sprintf(text, "  `%%%s:\n", curplr->name);
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
    append_text_to_file(text, path);
    sprintf(text, "  `2%s\n", margv[0]);
    append_text_to_file(text, path);
    prf(colour_to_ansi_buf1("\n  `%Wisdom injected."), margv[0]);
    btumil(usrnum, 0);
    trim_file_to_last_lines(path, 18);
#ifdef GCWINNT
    goto bar; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (bar). */
#else
    goto bar;
#endif
  } else if (buf9c12[0] == 'C') {
    /* C: back to the bar screen */
  bar:
    prf("\n");
    usrptr->substt = 207;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'A') {
    /* A: add a line to the wall */
    curplr->input_mode = 2;
    btumil(usrnum, ROMPMT);
    prfmsg(BARSAY);
    curplr->prompt_msg = BARSAY;
#ifdef GCWINNT

    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The inn screen (state 0xCF).  On the first call (+0x3BA is 1) the
player is shown the inn (INNM for a man, INNF for a woman, by the byte
at +0xA2 of the channel record), with the player's name.  The keys: Q
or R leave (to the town square, or back to the healer, state 0x11A,
when +0xE9 is set), J goes to the next screen, V shows the status, P
the people on line, H talks to the Bard, F flirts (Violet, when nobody
is in the way and the player has not flirted too recently, else a
refusal), G rents a room, T talks to the bartender (a first level
player is turned away), C reads the wall of wisdom (BAR.TXT is
created from one of five starting lines when it is missing) and D
shows the daily log.
*/
#else
/*
The inn screen (state 0xCF).  On the first call (+0x3BA is 1) the
player is shown the inn (INNM for a man, INNF for a woman, by the byte
at +0xA2 of the channel record), with the player's name.  The keys: Q
or R leave (to the town square, or back to the healer, state 0x11A,
when +0xE9 is set), J goes to the next screen, V shows the status, P
the people on line, H talks to the Bard, F flirts (Violet, when nobody
is in the way and the player has not flirted too recently, else a
refusal), G rents a room, T talks to the bartender (a first level
player is turned away), C reads the wall of wisdom (BAR.TXT is
created from one of five starting lines when it is missing) and D
shows the daily log.
*/
#endif
/* The inn screen (state 0xCF). */
int inn_menu(void) /* the inn: keys of the inn screen      */
{
  char path[80]; /* BAR.TXT, the wall of wisdom   */

  usrptr->substt = 207;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first call: the inn screen for a man or a woman */
    if (chan_a->sex == 0) {
      prfmsg(INNM, colour_to_ansi_buf1(curplr->name));
    } else {
      prfmsg(INNF, colour_to_ansi_buf1(curplr->name));
    }
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    /* Q or R: leave */
    if (chan_a->expert_mode != 0) {
      usrptr->substt = 282;
      curplr->draw_screen = 0;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      curplr->draw_screen = 1;
      return (main_menu_command());
    }
  } else if (buf9c12[0] == 'J') {
    /* J: the next screen */
    curplr->draw_screen = 1;
    return (jabber_room_command());
  } else if (buf9c12[0] == 'V') {
    /* V: the status */
    show_status_with_skills();
    show_prompt_with_figures(usrnum);
    return (1);
  } else if (buf9c12[0] == 'P') {
    /* P: the people on line */
    prf("\n");
    show_online_list();
    show_prompt_with_figures(usrnum);
    return (1);
  } else if (buf9c12[0] == 'H') {
    /* H: talk to the Bard */
    curplr->draw_screen = 1;
    return (bard_menu());
  } else if (buf9c12[0] == 'F') {
    /* F: flirt */
    if (chan_a->sex == 5) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2You would rather flirt with the Bard...\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      /* Violet's list entry: it must still be a real player */
      if (barmaid_mate > last_acct) {
        barmaid_mate = -1;
      }
#ifdef GCWINNT
      if (barmaid_mate > -1) {
        if (strlen(lordlist[barmaid_mate].name) < 3) {
          barmaid_mate = -1;
        }
#else
      if (barmaid_mate > -1 && strlen(lordlist[barmaid_mate].name) < 3) {
        barmaid_mate = -1;
#endif
      }
      if (barmaid_mate > -1 && lordlist[barmaid_mate].spouse != -3) {
        barmaid_mate = -1;
      }
      if (chan_a->flirted == 5) {
        /* flirted too recently */
        if (barmaid_mate == -1) {
          prf(
              colour_to_ansi_buf1("\n\n  `2You better not go too fast - "
                                  "maybe tomorrow...\n"));
        } else {
          prf(colour_to_ansi_buf1(
              "\n\n  `2You are still shaking from your last "
              "encounter with `4Grizelda`2!\n"));
        }
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* the barmaid is married: her husband is named */
      else if (barmaid_mate > -1) {
        prfmsg(GRIZ);
        if (curplr->acct == barmaid_mate) {
          prfmsg(GRIZG);
        } else {
          prfmsg(GRIZB, colour_to_ansi_buf1(lordlist[barmaid_mate].name),
                 colour_to_ansi_buf2(lordlist[barmaid_mate].name));
        }
        chan_a->flirted = 5;
        show_prompt_with_figures(usrnum);
        return (1);
      } else {
        curplr->draw_screen = 1;
        return (violet_flirt_menu());
      }
    }
  } else if (buf9c12[0] == 'G') {
    /* G: rent a room */
    curplr->draw_screen = 1;
    return (rent_room_at_inn());
  } else if (buf9c12[0] == 'T') {
    /* T: talk to the bartender */
    if (chan_a->level == 1) {
      prfmsg(TALKST);
      prfmsg(TALKBAD, colour_to_ansi_buf1(curplr->name));
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      prf(colour_to_ansi_buf1(
          "\n\n  `2The bartender signals you to follow him."));
      usrptr->substt = 143;
      set_menu_keys_for_state();
      curplr->draw_screen = 1;
      return (tavern_talk_menu());
    }
  } else if (buf9c12[0] == 'C') {
    /* C: the wall of wisdom; BAR.TXT is made when it is missing */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
    if (!file_exists(path)) {
#ifdef GCWINNT
      prfmsg(BAR1 + random(5));
#else
      prfmsg(BAR1 + (int)(rand() * 5L / 32768L));
#endif
      save_print_buffer_to_file(prfbuf, path);
    }
    usrptr->substt = 167;
    set_menu_keys_for_state();
    prfmsg(BARCLR);
    show_text_file_page(path);
    return (bar_wisdom_wall());
  } else if (buf9c12[0] == 'D') {
    /* D: the daily log */
    curplr->state = 41;
    curplr->draw_screen = 1;
    return (daily_log_screens());
  }
  return (1);
}

#ifdef GCWINNT
/*
Finds the ruler of the realm and writes "King <name>" or "Queen <name>"
into the caller's text.  The ruler is the list entry (lordlist) with
a name of three letters or more that has the highest figure at +0x44;
a tie goes to the higher level (+0x3A), and a tie of those to the
larger long at +0x34.  The entry's sex byte (+0x15) picks the title
(0 is a King).  Returns the index of the entry, or 0 with "Nobody!"
when the path of BAR.TXT, which is built first and never used, is null.
*/
/* Find the ruler of the realm and writes "King <name>" or "Queen <name>"
 * into the caller's text. */
int find_king_or_queen(char *out) /* find the ruler, King or Queen        */
#else
/*
Finds the ruler of the realm and writes "King <name>" or "Queen <name>"
into the caller's text.  The ruler is the list entry (lordlist) with
a name of three letters or more that has the highest figure at +0x44;
a tie goes to the higher level (+0x3A), and a tie of those to the
larger long at +0x34.  The entry's sex byte (+0x15) picks the title
(0 is a King).  Returns the index of the entry, or 0 with "Nobody!"
when the path of BAR.TXT, which is built first and never used, is null.
*/
/* Find the ruler of the realm and writes "King <name>" or "Queen <name>"
 * into the caller's text. */
int find_king_or_queen(char* out) /* find the ruler, King or Queen        */
#endif
{
  int i;          /* loop over the list entries    */
  int best;       /* the highest figure so far     */
  int ruler;      /* index of the ruler            */
  char path[80];  /* BAR.TXT, never used           */
  char title[20]; /* King or Queen                 */

  best = -1;
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
  if (!path) {
    strcpy(out, "Nobody!");
    return (0);
  }
  /* first pass: the highest figure at +0x44 */
  for (i = 0; i <= last_acct; i++) {
#ifdef GCWINNT
    if (strlen(lordlist[i].name) > 2) {
      if (lordlist[i].dragon_kills > best) {
        ruler = i;
        best = lordlist[i].dragon_kills;
      }
#else
    if (strlen(lordlist[i].name) > 2 && lordlist[i].dragon_kills > best) {
      ruler = i;
      best = lordlist[i].dragon_kills;
#endif
    }
  }
  /* second pass: among equals the higher level */
  for (i = 0; i <= last_acct; i++) {
#ifdef GCWINNT
    if (strlen(lordlist[i].name) > 2) {
      if (
          lordlist[i].dragon_kills == lordlist[ruler].dragon_kills) {
        if (
            lordlist[i].level > lordlist[ruler].level) {
          ruler = i;
        }
      }
#else
    if (strlen(lordlist[i].name) > 2 &&
        lordlist[i].dragon_kills == lordlist[ruler].dragon_kills &&
        lordlist[i].level > lordlist[ruler].level) {
      ruler = i;
#endif
    }
  }
  /* third pass: among those the larger long at +0x34 */
  for (i = 0; i <= last_acct; i++) {
#ifdef GCWINNT
    if (strlen(lordlist[i].name) > 2) {
      if (
          lordlist[i].dragon_kills == lordlist[ruler].dragon_kills) {
        if (
            lordlist[i].level == lordlist[ruler].level) {
          if (
              lordlist[i].experience > lordlist[ruler].experience) {
            ruler = i;
          }
        }
      }
#else
    if (strlen(lordlist[i].name) > 2 &&
        lordlist[i].dragon_kills == lordlist[ruler].dragon_kills &&
        lordlist[i].level == lordlist[ruler].level &&
        lordlist[i].experience > lordlist[ruler].experience) {
      ruler = i;
#endif
    }
  }
  if (lordlist[ruler].sex == 0) {
    strcpy(title, "King");
  } else {
    strcpy(title, "Queen");
  }
  sprintf(out, "%s %s", title, lordlist[ruler].name);
  return (ruler);
}

#ifdef GCWINNT
/*
The list of the warriors (heading LISTWAR), the third twin of the lists
at 4:08DF and 4:10BB.  With nobody on the list (last_acct is -1) it
shows the heading and "No one has been brave enough to play as of yet."
Otherwise it works like the others: the first time (+0x274 of the player
record is -1) it clears the 401 entries of the table at ds5:0050 and
ranks the players, here with no entry skipped but those whose name is
shorter than three letters; then a page of WHOBDY lines is shown, 18 or
20 names, with PAUSE1 to go on.  The mark for a player who is on line
comes from find_player_by_account (the others call list_flag_set).  Q
or the end of the list restores the saved sub-state.
*/
#else
/*
The list of the warriors (heading LISTWAR), the third twin of the lists
at 4:08DF and 4:10BB.  With nobody on the list (last_acct is -1) it
shows the heading and "No one has been brave enough to play as of yet."
Otherwise it works like the others: the first time (+0x274 of the player
record is -1) it clears the 401 entries of the table at ds5:0050 and
ranks the players, here with no entry skipped but those whose name is
shorter than three letters; then a page of WHOBDY lines is shown, 18 or
20 names, with PAUSE1 to go on.  The mark for a player who is on line
comes from find_player_by_account (the others call list_flag_set).  Q
or the end of the list restores the saved sub-state.
*/
#endif
/* Display the paged warrior roster. */
void show_warrior_list(void) /* list of the warriors                 */
{
#ifdef GCWINNT
  do {
    register int i;
    int j, best;             /* rank, scan index, best entry  */
    char kind[10], mark[10]; /* class colour and letter, flag */
    long bestval;            /* best figure so far            */
    int zero, page;          /* [0] a zero, [1] names a page  */
    char tint[20], online[20], score_txt[20];
    char name_txt[150], rank_txt[100], state_txt[20];
#else
  int i, j, best;          /* rank, scan index, best entry  */
  char kind[10], mark[10]; /* class colour and letter, flag */
  long bestval;            /* best figure so far            */
  int page[2];             /* [0] a zero, [1] names a page  */
  char tint[20], online[20], score_txt[20]; /* colour prefix used in the output */
  char name_txt[150], rank_txt[100], state_txt[20]; /* character name as display text */
#endif

#ifdef GCWINNT
    /* twenty names to a page, the keys M and Q, prompt 0x2F */
    page = 20;
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    curplr->prompt_msg = 47;
    curplr->last_key = 0xFF;
    if (last_acct == -1) {
      prfmsg(LISTWAR, ver_major, ver_minor);
      prf(
          colour_to_ansi_buf1("            `2No one has been brave enough to "
                              "play as of yet.\n"));
      goto finish_page; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finish_page). */
#else
  /* twenty names to a page, the keys M and Q, prompt 0x2F */
  page[1] = 20;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "MQ");
  curplr->prompt_msg = 47;
  curplr->last_key = 0xFF;
  if (last_acct == -1) {
    prfmsg(LISTWAR, ver_major, ver_minor);
    prf(
        colour_to_ansi_buf1("            `2No one has been brave enough to "
                            "play as of yet.\n"));
    goto leave;
  }
  if (curplr->list_pos == -1) {
    /* first page: clear the table and rank the players */
    prfmsg(LISTWAR, ver_major, ver_minor);
    for (i = 0; i <= 400; i++) {
      warrior_ranks[i].list_idx = -1;
      warrior_ranks[i].used = 0;
#endif
    }
#ifdef GCWINNT
    if (curplr->list_pos == -1) {
      /* first page: clear the table and rank the players */
      prfmsg(LISTWAR, ver_major, ver_minor);
      for (i = 0; i <= 400; i++) {
        warrior_ranks[i].list_idx = -1;
        warrior_ranks[i].used = 0;
      }
      if (last_acct == 0) {
        i = 0;
        goto show_entry; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_entry). */
      }
      /* rank: for each place pick the best unused entry */
      for (i = 0; i <= acct_cnt - 1; i++) {
        bestval = 0L;
        best = -1;
        /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
        for (j = 0; j <= last_acct; j++) {
          if (warrior_ranks[j].used != 1 && strlen(lordlist[j].name) >= 3 &&
              lordlist[j].experience > bestval) {
            bestval = lordlist[j].experience;
            best = j;
          }
        }
        /* rank i is that entry */
        warrior_ranks[i].list_idx = best;
        warrior_ranks[best].used = 1;
        curplr->list_pos = 0;
        page = 18;
      }
    } else {
      prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
#else
    if (last_acct == 0) {
      i = 0;
      goto show_entry;
#endif
    }
#ifdef GCWINNT
    /* work out how many names this page shows */
    zero = 0;
    if (acct_cnt - 1 - zero - curplr->list_pos <= page) {
      page = acct_cnt - 1 - zero - curplr->list_pos;
    }
    if (buf9c12[0] == 'Q' || curplr->list_pos >= acct_cnt - 1 - zero) {
    finish_page:
      /* done: forget the position and return to the saved sub-state */
      curplr->list_pos = -1;
      usrptr->substt = curplr->pause_substt;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      strcpy(curplr->menu_keys, curplr->saved_keys);
      return;
    } else {
      for (j = curplr->list_pos; curplr->list_pos + page >= j; j++) {
        i = warrior_ranks[j].list_idx;
      show_entry:
        /* the colour and the letter of the class */
        strcpy(tint, colour_to_ansi_buf1("`2"));
        if (lordlist[i].skill_class == 1) {
          strcpy(kind, colour_to_ansi_buf1("`0D"));
#else
    /* rank: for each place pick the best unused entry */
    for (i = 0; i <= acct_cnt - 1; i++) {
      bestval = 0L;
      best = -1;
      /* find the best entry that is not ranked yet (highest figure at
         +0x34) */
      for (j = 0; j <= last_acct; j++) {
        if (warrior_ranks[j].used != 1 && strlen(lordlist[j].name) >= 3 &&
            lordlist[j].experience > bestval) {
          bestval = lordlist[j].experience;
          best = j;
#endif
        }
#ifdef GCWINNT
        if (lordlist[i].skill_class == 2) {
          strcpy(kind, colour_to_ansi_buf1("`5M"));
        }
        if (lordlist[i].skill_class == 3) {
          strcpy(kind, colour_to_ansi_buf1("`1T"));
        }
        if (lordlist[i].sex == 5) {
          strcpy(mark, "F");
        }
        if (lordlist[i].sex == 0) {
          strcpy(mark, " ");
        }
        /* the figure, the name and the state as text */
        strcpy(score_txt, format_with_commas(lordlist[i].experience));
        strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
        strcpy(name_txt, colour_to_ansi_buf1(name_txt));
        /* alive or dead, padded to 6 */
        strcpy(state_txt, "Sick");
        if (lordlist[i].dead == 0) {
          strcpy(state_txt, "`%Alive");
        } else {
          strcpy(state_txt, "`4Dead");
        }
        strcpy(state_txt, pad_colored_text(state_txt, 6));
        strcpy(state_txt, colour_to_ansi_buf1(state_txt));
        /* the levels reached in each class, padded to 7 */
        strcpy(rank_txt, "");
        /* a mark for each skill: bright from 40, normal from 20, blank
         below */
        if ((unsigned char)lordlist[i].dk_skill > 39) {
          strcat(rank_txt, "`%D ");
        }
        if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
            (unsigned char)lordlist[i].dk_skill < 40) {
          strcat(rank_txt, "`0D ");
        }
        if ((unsigned char)lordlist[i].dk_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 39) {
          strcat(rank_txt, "`%M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
            (unsigned char)lordlist[i].mystic_skill < 40) {
          strcat(rank_txt, "`5M ");
        }
        if ((unsigned char)lordlist[i].mystic_skill < 20) {
          strcat(rank_txt, "  ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 39) {
          strcat(rank_txt, "`%T ");
        }
        if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
            (unsigned char)lordlist[i].thief_skill < 40) {
          strcat(rank_txt, "`1T ");
        }
        if ((unsigned char)lordlist[i].thief_skill < 20) {
          strcat(rank_txt, "  ");
        }
        strcpy(rank_txt, pad_colored_text(rank_txt, 7));
        /* mark the players who are on line, then print the line */
        strcpy(online, "");
        if (find_player_by_account(i)) {
          strcpy(online, colour_to_ansi_buf1("`bOn"));
        }
        if (i <= -1) {
          goto leave; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (leave). */
        }
        prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
               l2as((long)lordlist[i].level), rank_txt, state_txt, online);
#endif
      }
#ifdef GCWINNT
      /* step to the next page */
      curplr->list_pos = curplr->list_pos + page;
      curplr->list_pos++;
      if (acct_cnt >= 18) {
        break;
      }
#else
      /* rank i is that entry */
      warrior_ranks[i].list_idx = best;
      warrior_ranks[best].used = 1;
      curplr->list_pos = 0;
      page[1] = 18;
#endif
    }
#ifdef GCWINNT
  leave:
    /* done: forget the position and return to the saved sub-state */
    curplr->list_pos = -1;
    usrptr->substt = curplr->pause_substt;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    strcpy(curplr->menu_keys, curplr->saved_keys);
    return;

  } while (0);

#else
  } else {
    prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
  }
  /* work out how many names this page shows */
  page[0] = 0;
  if (acct_cnt - 1 - curplr->list_pos <= page[1]) {
    page[1] = acct_cnt - 1 - curplr->list_pos;
  }
  if (buf9c12[0] != 'Q' && curplr->list_pos < acct_cnt - 1 - page[0]) {
    for (j = curplr->list_pos; curplr->list_pos + page[1] >= j; j++) {
      i = warrior_ranks[j].list_idx;
    show_entry:
      /* the colour and the letter of the class */
      strcpy(tint, colour_to_ansi_buf1("`2"));
      if (lordlist[i].skill_class == 1) {
        strcpy(kind, colour_to_ansi_buf1("`0D"));
      }
      if (lordlist[i].skill_class == 2) {
        strcpy(kind, colour_to_ansi_buf1("`5M"));
      }
      if (lordlist[i].skill_class == 3) {
        strcpy(kind, colour_to_ansi_buf1("`1T"));
      }
      if (lordlist[i].sex == 5) {
        strcpy(mark, "F");
      }
      if (lordlist[i].sex == 0) {
        strcpy(mark, " ");
      }
      /* the figure, the name and the state as text */
      strcpy(score_txt, format_with_commas(lordlist[i].experience));
      strcpy(name_txt, pad_colored_text(lordlist[i].name, 20));
      strcpy(name_txt, colour_to_ansi_buf1(name_txt));
      /* alive or dead, padded to 6 */
      strcpy(state_txt, "Sick");
      if (lordlist[i].dead == 0) {
        strcpy(state_txt, "`%Alive");
      } else {
        strcpy(state_txt, "`4Dead");
      }
      strcpy(state_txt, pad_colored_text(state_txt, 6));
      strcpy(state_txt, colour_to_ansi_buf1(state_txt));
      /* the levels reached in each class, padded to 7 */
      strcpy(rank_txt, "");
      /* a mark for each skill: bright from 40, normal from 20, blank
         below */
      if ((unsigned char)lordlist[i].dk_skill > 39) {
        strcat(rank_txt, "`%D ");
      }
      if ((unsigned char)lordlist[i].dk_skill > 0x13 &&
          (unsigned char)lordlist[i].dk_skill < 40) {
        strcat(rank_txt, "`0D ");
      }
      if ((unsigned char)lordlist[i].dk_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 39) {
        strcat(rank_txt, "`%M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill > 0x13 &&
          (unsigned char)lordlist[i].mystic_skill < 40) {
        strcat(rank_txt, "`5M ");
      }
      if ((unsigned char)lordlist[i].mystic_skill < 20) {
        strcat(rank_txt, "  ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 39) {
        strcat(rank_txt, "`%T ");
      }
      if ((unsigned char)lordlist[i].thief_skill > 0x13 &&
          (unsigned char)lordlist[i].thief_skill < 40) {
        strcat(rank_txt, "`1T ");
      }
      if ((unsigned char)lordlist[i].thief_skill < 20) {
        strcat(rank_txt, "  ");
      }
      strcpy(rank_txt, pad_colored_text(rank_txt, 7));
      /* mark the players who are on line, then print the line */
      strcpy(online, "");
      if (find_player_by_account(i)) {
        strcpy(online, colour_to_ansi_buf1("`bOn"));
      }
      if (i <= -1) {
        goto leave;
      }
      prfmsg(WHOBDY, mark, kind, name_txt, tint, score_txt,
             l2as((long)lordlist[i].level), rank_txt, state_txt, online);
    }
    /* step to the next page */
    curplr->list_pos = curplr->list_pos + page[1];
    curplr->list_pos++;
    if (acct_cnt >= 18) {
      goto more;
    }
  }
leave:
  /* done: forget the position and return to the saved sub-state */
  curplr->list_pos = -1;
  usrptr->substt = curplr->pause_substt;
  set_menu_keys_for_state();
  show_prompt_with_figures(usrnum);
  strcpy(curplr->menu_keys, curplr->saved_keys);
  return;
more:
#endif
  /* more to see: send the page and wait for a key */
  flush_output(usrnum);
  prfmsg(PAUSE1);
}

#ifdef GCWINNT
/*
The sysop's clean-up menu (state 0x102, from the key U of the sysop
editor menu).  On the first call (+0x3BA is 1) the prompt is shown.
The keys: Q or X go back to the sysop editor menu; T goes through every
account, reads the player record into the second channel, makes the
BBS user-id a C string, cuts two characters off it when it ends in a
full stop and stores it back, saving each record ("..ALL DONE!" at the
end; the player file is loaded again); 1 deletes BAR.TXT (the tavern
chatwall) and 2 does the same for the Darkcloak Tavern's wall.  Each
action ends by showing the menu screen (message 46).
*/
#else
/*
The sysop's clean-up menu (state 0x102, from the key U of the sysop
editor menu).  On the first call (+0x3BA is 1) the prompt is shown.
The keys: Q or X go back to the sysop editor menu; T goes through every
account, reads the player record into the second channel, makes the
BBS user-id a C string, cuts two characters off it when it ends in a
full stop and stores it back, saving each record ("..ALL DONE!" at the
end; the player file is loaded again); 1 deletes BAR.TXT (the tavern
chatwall) and 2 does the same for the Darkcloak Tavern's wall.  Each
action ends by showing the menu screen (message 46).
*/
#endif
/* The sysop's clean-up menu (state 0x102, from the key U of the sysop
 * editor menu). */
int sysop_cleanup_menu(void) /* sysop clean-up menu                  */
{
  int i;          /* account being cleaned         */
  char text[200]; /* the user-id as a C string     */
  char path[80];  /* the file to delete            */

  if (curplr->draw_screen == 1) {
    /* first call: show the prompt */
    usrptr->substt = 258;
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT

    return 1;
#endif
  } else if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    /* Q or X: back to the sysop editor menu */
    curplr->draw_screen = 1;
    return (sysop_editor_menu());
  } else if (buf9c12[0] == 'T') {
    /* T: tidy the user-id of every account */
    prf(colour_to_ansi_buf1("\n\n  `0Working`2..."));
    /* go through every account */
    for (i = 0; i <= last_acct; i++) {
      curplr->acct_b = i;
      read_player_record();
      pascal_to_c_string(text, chan_b->userid_len, chan_b->userid);
      /* cut two characters off a user-id that ends in a full stop */
      if (text[strlen(text) - 1] == '.') {
        text[strlen(text) - 2] = 0;
      }
      chan_b->userid_len = copy_text_return_len(chan_b->userid, text);
      save_player_from_chan_b();
    }
    prf("..ALL DONE!\n");
    load_player_file();
    prfmsg(PAUSE);
    curplr->draw_screen = 1;
    return (1);
  } else if (buf9c12[0] == '1') {
    /* 1: reset the tavern chatwall */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
    delete_file_if_present(path);
    prf(colour_to_ansi_buf1("\n\n  `0Tavern chatwall reset.\n"));
    prfmsg(PAUSE);
    curplr->draw_screen = 1;
    return (1);
  } else if (buf9c12[0] == '2') {
    /* 2: reset the Darkcloak Tavern chatwall */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
    delete_file_if_present(path);
    prf(colour_to_ansi_buf1("\n\n  `0Darkcloak Tavern chatwall reset.\n"));
    prfmsg(PAUSE);
    curplr->draw_screen = 1;
    return (1);
  }
  return (1);
}

#ifdef GCWINNT
/*
The chat room of the inn, the "jabber room" (state 0x75).  On the first call
(+0x3BA is 1) the player is greeted, the members of the room are listed and
the others are told of the arrival (a line picked at random, by the class and
by the ghost state).  Afterwards every line the player types is read as a
command word (margv[0]) with its words after it: GA acts out the words, G
bellows them to everyone, F duels a player (a second F withdraws, a challenge
from that player is accepted), GEM hands a gem over, HORSE gives the horse
away, FAIRY heals the room, a one-word action word acts for the room, >name
speaks to one player and /name whispers (/ and // whisper to the last target).
If no command word matches, the line is itself the input: ? is the help, V the
status, P the people on line, Q and X leave the room (a ghost leaves the whole
realm), an empty line lists the members, and anything else is said aloud.
Every scan of the players in the room remembers the channel number in slot
first; only the duel needs it.
*/
#else
/*
The chat room of the inn, the "jabber room" (state 0x75).  On the first call
(+0x3BA is 1) the player is greeted, the members of the room are listed and
the others are told of the arrival (a line picked at random, by the class and
by the ghost state).  Afterwards every line the player types is read as a
command word (margv[0]) with its words after it: GA acts out the words, G
bellows them to everyone, F duels a player (a second F withdraws, a challenge
from that player is accepted), GEM hands a gem over, HORSE gives the horse
away, FAIRY heals the room, a one-word action word acts for the room, >name
speaks to one player and /name whispers (/ and // whisper to the last target).
If no command word matches, the line is itself the input: ? is the help, V the
status, P the people on line, Q and X leave the room (a ghost leaves the whole
realm), an empty line lists the members, and anything else is said aloud.
Every scan of the players in the room remembers the channel number in slot
first; only the duel needs it.
*/
#endif
/* The chat room of the inn, the "jabber room" (state 0x75). */
int jabber_room_command(void) /* chat room of the inn: commands       */
{
#ifdef GCWINNT
  int pick;          /* random pick of a message         */
  int fairy_slot;    /* channel of an opponent in a duel */
  int i;             /* word being joined                */
  char pron[10];     /* "his", "her", "he" or "she"      */
  int slot;          /* channel of the player found      */
  char whisper_last; /* 1: whisper to the last target    */
  char text[400];    /* line of text to send             */
  char name[100];    /* name of a player in the room     */
#else
  int pick;         /* random pick of a message         */
  int fairy_slot;   /* channel of an opponent in a duel */
  int i;            /* word being joined                */
  char pron[10];    /* "his", "her", "he" or "she"      */
  int slot;         /* channel of the player found      */
  int whisper_last; /* 1: whisper to the last target    */
  char text[400];   /* line of text to send             */
  char name[100];   /* name of a player in the room     */
#endif

  /* the chat room of the inn is state 0x75; show its menu keys and let
     the player type lines of up to 300 characters */
  usrptr->substt = 117;
  set_menu_keys_for_state();
  btumil(usrnum, 300);
  /* point the current player and channel pointers at this caller again */
  select_current_user();
  /* first call after the player came in: greet the player, list who is
     in the room and tell the others that someone has arrived */
  if (curplr->draw_screen == 1) {
    prfmsg(JABBER, colour_to_ansi_buf1(curplr->name));
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    show_jabber_room_members();
    flush_output(usrnum);
    /* a player who was not in the room yet is marked as in it (state
       0xC3), with nobody challenged and nobody whispered to */
    if (curplr->state != 195) {
      curplr->state = 195;
      curplr->acct_b = -1;
      curplr->whisper_acct = -1;
      /* one of three arrival lines is picked at random */
#ifdef GCWINNT
      pick = random(3);
#else
      pick = (int)(rand() * 3L / 32768L);
#endif
      /* a player without a body (a ghost, +0x9A set) arrives in
         his own way */
      if (chan_a->dead == 5) {
        if (pick == 0) {
          announce_jabber_arrival("`7seats %s transparent form on a stool");
        }
        if (pick == 1) {
          announce_jabber_arrival(
              "`7drifts in - accompanied by a putrid stench");
        }
        if (pick == 2) {
          announce_jabber_arrival(
              "`7silently scans the bar with a ghastly grin");
        }
        /* show the arrival line and finish the call */
        flush_output(usrnum);
        buf9c12[0] = 0;
        return (1);
      }
      /* the other arrival lines also depend on the class (+0xB3: 1
         death knight, 2 mystical, 3 thief) */
      switch (pick) {
        case 0:
          if (chan_a->skill_class == 1) {
            announce_jabber_arrival("stomps in");
          }
          if (chan_a->skill_class == 2) {
            announce_jabber_arrival("quietly takes a seat");
          }
          if (chan_a->skill_class == 3) {
            announce_jabber_arrival("saunters into the inn - smiling coyly");
          }
          break;
        /* the second wording of the arrival */
        case 1:
          if (chan_a->skill_class == 1) {
            announce_jabber_arrival("walks %s looming body to a chair");
          }
          if (chan_a->skill_class == 2) {
            announce_jabber_arrival("materializes from thin air!");
          }
          if (chan_a->skill_class == 3) {
            announce_jabber_arrival("emerges from the shadows");
          }
          break;
        /* the third wording of the arrival */
        case 2:
          if (chan_a->skill_class == 1) {
            announce_jabber_arrival("sits at the bar with a thud");
          }
          if (chan_a->skill_class == 2) {
            announce_jabber_arrival("arrives - with a bird on %s shoulder");
          }
          if (chan_a->skill_class == 3) {
            announce_jabber_arrival("sits down and begins cleaning a dagger");
          }
          break;
      }
      /* show the arrival line */
      flush_output(usrnum);
    }
    /* no command has been typed on this first call */
    buf9c12[0] = 0;
    return (1);
  }
  /* GA <words>: the player acts out the words for the whole room; alone
     it only draws attention to the player */
  if (stricmp(margv[0], "GA") == 0) {
    if (margc == 1) {
      /* no words: the player only calls for more drink */
      outprf(usrnum);
      clrprf();
      announce_jabber_arrival("is demanding more liquor");
      return (1);
    }
    /* join the words after the command into one line */
    strcpy(text, "");
    for (i = 1; i < margc; i++) {
      if (i > 1) {
        strcat(text, " ");
      }
      strcat(text, margv[i]);
    }
    /* the line is filtered for rude words when the sysop setting at
       +0x16C of the configuration record is set, else it is only
       cleaned */
    flush_output(usrnum);
    if (lordcfg.swear_public) {
      filter_rude_words(text);
    } else {
      clean_player_text(text);
    }
    announce_jabber_arrival(text);
    return (1);
  }
  /* G <words>: bellow the words to every player in the game; the line
     goes into the input buffer for the bellow routine */
  if (stricmp(margv[0], "G") == 0) {
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(
          colour_to_ansi_buf1("`2Try \"`0G `2<`0message`2>\" to send it to all "
                              "`4LORD `2players.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* join the words after the command into one text */
    strcpy(text, "");
    for (i = 1; i < margc; i++) {
      if (i > 1) {
        strcat(text, " ");
      }
      strcat(text, margv[i]);
    }
    flush_output(usrnum);
    /* clean the text, or filter the rude words */
    if (lordcfg.swear_public) {
      filter_rude_words(text);
    } else {
      clean_player_text(text);
    }
    strcpy(input, text);
    bellow_to_everyone();
    return (1);
  }
  /* F <name>: duel another player in the room; the second F with the
     same name withdraws a challenge, and a challenge from that player is
     accepted */
  if (stricmp(margv[0], "F") == 0) {
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(colour_to_ansi_buf1(
          "`2Try \"`0F `2<`0full name`2>\" to settle an argument "
          "with someone.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* a ghost has no body to fight with */
    if (chan_a->dead > 0) {
      prf(colour_to_ansi_buf1(
          "`7Revenge will be yours - in time.  Perhaps when you "
          "possess a body.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* look for the named player among the players in the room: state
       0xC3 or 0xC4 and a real name; every scan below starts like
       this, and only this one needs the channel number kept in slot */
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2 &&
          ((othplr->state == 0xC3) | (othplr->state == 0xC4))) {
        /* the typed name is compared with the player's name
           without colour codes (a leading part is enough) */
        strcpy(name, othplr->name);
        clean_player_text(name);
        strcpy(name, strip_color_codes(name));
        if (sameto(margv[1], name)) {
          /* the current player's records are selected again */
          select_current_user();
          /* the player had challenged this one already: the
             challenge is withdrawn */
          if (othplr->acct == curplr->acct_b) {
            /* tell the player and the room that the
               challenge is withdrawn */
            prf(colour_to_ansi_buf1("`2You withdraw your challenge from "
                                    "`0%s`2.\n"),
                colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
            flush_output(usrnum);
            sprintf(text,
                    "`0%s `2withdraws his challenge from "
                    "`0%s`2.",
                    curplr->name, lordlist[curplr->acct_b].name);
            send_action_to_others(text);
            curplr->acct_b = -1;
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* no duel with oneself */
          if (curplr->acct == othplr->acct) {
            /* tell the player and the room about the slap */
            prf(colour_to_ansi_buf1("`2You slap yourself sharply.\n"));
            curplr->acct_b = -1;
            flush_output(usrnum);
            sprintf(text,
                    "`0%s `2slaps himself sharply.  What an "
                    "idiot.",
                    curplr->name);
            send_action_to_others(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* the player named is a ghost (+0x40 of the list
             entry): a fist goes right through */
          if (lordlist[othplr->acct].dead > 0) {
            /* the fist goes through the ghost; the room
               is told */
            prf(colour_to_ansi_buf1("`2Your fist slides right through "
                                    "`7%s`2.  Strange!\n"),
                colour_to_ansi_buf2(othplr->name));
            curplr->acct_b = -1;
            flush_output(usrnum);
            sprintf(text,
                    "`0%s `2walks directly through `7%s`2.  "
                    "Strange!",
                    curplr->name, othplr->name);
            send_action_to_others(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* the other player becomes the challenged one */
          curplr->acct_b = othplr->acct;
          /* the other player is busy with a challenge of his
             own */
          if (othplr->acct_b > -1 && othplr->acct_b != curplr->acct) {
            /* tell the player that the other one is busy;
               the target is forgotten */
            prf(colour_to_ansi_buf1("`0%s`2 is busy enough right now.\n"),
                colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
            show_prompt_with_figures(usrnum);
            curplr->acct_b = -1;
            return (1);
          }
          /* the other player had challenged this one: the
             challenge is accepted and the duel starts (state
             0xC4 for both, the opponent's channel is slot) */
          if (othplr->acct_b == curplr->acct) {
            /* the player and the room hear that the
               challenge is accepted */
            prf(colour_to_ansi_buf1("`2You accept `0%s`2's challenge!\n"),
                colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
            prfmsg(ACCEPT);
            flush_output(usrnum);
            clrprf();
            sprintf(text, "`0%s `2accepts `0%s's `2challenge!", curplr->name,
                    lordlist[curplr->acct_b].name);
            send_action_to_others(text);
            flush_output(usrnum);
            /* single-key mode is set and the opponent's
               channel record becomes the current one */
            curplr->input_mode = 1;
            oth_chan = chan_base_a + slot;
            othplr = ptrblok(plrblock, slot);
            /* both players are in the duel state 0xC4
               now, each pointing at the other's channel */
            othplr->state = 196;
            curplr->state = 196;
            othplr->input_mode = 1;
            othplr->foe_chan = usrnum;
            curplr->foe_chan = slot;
            othplr->reread_record = 1;
            /* the opponent's echo is turned off */
            btuech(slot, 0);
            othplr->last_key = 42;
            /* the opponent is shown the accept screen,
               then the duel begins */
            prfmsg(ACCEPT);
            outprf(curplr->foe_chan);
            clrprf();
            return (start_jabber_challenge());
          }
          /* otherwise a new challenge is issued and the room
             is told */
          prf(colour_to_ansi_buf1("`2You issue a challenge to `0%s`2!\n"),
              colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
          flush_output(usrnum);
          sprintf(text, "`0%s `2has challenged `0%s`2 to a duel!", curplr->name,
                  lordlist[curplr->acct_b].name);
          send_action_to_others(text);
          show_prompt_with_figures(usrnum);
          return (1);
        }
      }
    }
    /* nobody of that name is in the room */
    announce_jabber_arrival("looks around the Inn disappointedly.");
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* GEM <name>: give one of the gems the player carries (+0x9C of the
     channel record) to another player in the room */
  if (stricmp(margv[0], "GEM") == 0) {
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(colour_to_ansi_buf1(
          "`2Try \"`0GEM `2<`0name`2>\" to reward someone.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* find the listener whose name starts with the typed word */
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2 &&
          ((othplr->state == 0xC3) | (othplr->state == 0xC4))) {
        strcpy(name, othplr->name);
        clean_player_text(name);
        strcpy(name, strip_color_codes(name));
        if (sameto(margv[1], name)) {
          /* no gem left to give */
          if (chan_a->gems < 1) {
            sprintf(text,
                    "`0%s `2searches his pockets but finds "
                    "nothing.",
                    curplr->name);
            send_action_to_everyone(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* a gem handed to oneself */
          if (curplr->acct == othplr->acct) {
            sprintf(text,
                    "`0%s `2absentmindedly plays with a gem "
                    "in one hand.",
                    curplr->name);
            send_action_to_everyone(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* the other player's saved record is read, gets
             the gem and is written back; this player loses
             it */
          curplr->acct_b = othplr->acct;
          read_player_record();
          chan_b->gems++;
          chan_a->gems--;
          save_player_from_chan_b();
          curplr->acct_b = -1;
          sprintf(text, "`0%s `2tosses a gem to `7%s`2!", curplr->name,
                  othplr->name);
          send_action_to_everyone(text);
          show_prompt_with_figures(usrnum);
          return (1);
        }
      }
    }
    sprintf(text, "`0%s `2looks around the room, puzzled.", curplr->name);
    /* nobody of that name is in the room */
    send_action_to_everyone(text);
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* a command of one word may be an action word of the room: first the
     pronoun of the player (+0xA2 of the channel record is 0 for male) */
  if (margc == 1) {
    strcpy(text, "");
    if (chan_a->sex == 0) {
      strcpy(pron, "his");
      /* the action words with a fixed line: each prints the line with
         the player's name */
    } else {
      strcpy(pron, "her");
    }
    /* each of these words makes a fixed line about the speaker */
    if (sameas(margv[0], "FORMAT")) {
      sprintf(text, "`0%s `2gets zapped!", curplr->name);
#ifdef GCWINNT
      chan_a->hit_points = 1;
#endif
    }
    if (sameas(margv[0], "cry")) {
      sprintf(text, "A single tear falls from `0%s's`2 cheek.", curplr->name);
    }
    if (sameas(margv[0], "rafter")) {
      sprintf(text,
              "`0%s `2climbs up to the rafters for a better vantage "
              "point.",
              curplr->name);
    }
    if (sameas(margv[0], "scream")) {
      sprintf(text, "`0%s `2fills the air with a bloodcurdling scream!",
              curplr->name);
    }
    if (sameas(margv[0], "laugh")) {
      sprintf(text, "`0%s `2just has to laugh at this!", curplr->name);
    }
    if (sameas(margv[0], "pout")) {
      sprintf(text, "`0%s `2sulkily walks over to a corner to pout.",
              curplr->name);
    }
    if (sameas(margv[0], "jump")) {
      sprintf(text, "`0%s `2jumps for joy!", curplr->name);
    }
    if (sameas(margv[0], "dance")) {
      sprintf(text, "`0%s `2crazily dances around the room!", curplr->name);
    }
    if (sameas(margv[0], "listen")) {
      sprintf(text, "`0%s `2motions to all to listen up.", curplr->name);
    }
    /* more words with fixed lines */
    if (sameas(margv[0], "hell")) {
      sprintf(text, "`0%s `2damns everyone in the room to hell.", curplr->name);
    }
    if (sameas(margv[0], "window")) {
      sprintf(text, "`0%s `2wistfully looks out a window.", curplr->name);
    }
    if (sameas(margv[0], "door")) {
      sprintf(text, "`0%s `2carefully watches the door.", curplr->name);
      /* from here on the line also holds the pronoun of the player */
    }
    /* more words with fixed lines */
    if (sameas(margv[0], "funny")) {
      sprintf(text, "`0%s `2thinks something very funny just happened!",
              curplr->name);
    }
    if (sameas(margv[0], "clean")) {
      sprintf(text, "`0%s `2carefully wipes the blood off %s weapon.",
              curplr->name, pron);
    }
    if (sameas(margv[0], "think")) {
      sprintf(text, "`0%s `2rubs %s chin in reflection.", curplr->name, pron);
    }
    if (sameas(margv[0], "party")) {
      sprintf(text, "`0%s `2downs some liquor and starts to party!",
              curplr->name, pron);
      /* the words about a wounded part of the body */
    }
    /* more words with fixed lines */
    if (sameas(margv[0], "damn")) {
      sprintf(text, "`0%s `2curses bitterly.", curplr->name, pron);
    }
    if (sameas(margv[0], "bloodyhead")) {
      sprintf(text, "`0%s `2wipes the blood off %s head.", curplr->name, pron);
    }
    if (sameas(margv[0], "bloodyarm")) {
      sprintf(text, "`0%s `2wipes the blood off %s arm.", curplr->name, pron);
    }
    if (sameas(margv[0], "bloodygroin")) {
      sprintf(text, "`0%s `2grabs %s crotch in pain!", curplr->name, pron);
    }
    if (sameas(margv[0], "bloodyleg")) {
      sprintf(text, "`0%s `2wipes the blood off %s leg.", curplr->name, pron);
    }
    if (sameas(margv[0], "bloodyfoot")) {
      sprintf(text, "`0%s `2is carefully bandaging %s foot.", curplr->name,
              pron);
    }
    if (sameas(margv[0], "bloodyhand")) {
      sprintf(text, "`0%s `2cleans the wound on %s hand carefully.",
              curplr->name, pron);
    }
    if (sameas(margv[0], "bloodyheart")) {
      sprintf(text, "`0%s `2clutches %s heart as if it were broken!",
              curplr->name, pron);
      /* greetings, farewells and a few jokes between the players */
    }
    /* more words with fixed lines */
    if (sameas(margv[0], "bloodyeye")) {
      sprintf(text, "`0%s `2screams and covers %s eyes in horror!",
              curplr->name, pron);
    }
#ifdef GCWINNT

#else
    if (sameas(margv[0], "lord2")) {
      sprintf(text, "`0%s `2gets all hyped up!", curplr->name, pron);
    }
#endif
    if (sameas(margv[0], "bye")) {
      sprintf(text, "`0%s `2waves goodbye to everyone", curplr->name, pron);
    }
    if (sameas(margv[0], "rehi")) {
      sprintf(text, "`0%s `2greets everyone yet again.", curplr->name, pron);
    }
    if (sameas(margv[0], "marys")) {
      sprintf(text, "`0%s `2kicks everyones ass!", curplr->name, pron);
    }
#ifdef GCWINNT

#else
    if (sameas(margv[0], "lord2")) {
      sprintf(text, "`0%s `2casts %s eyes down in respect.", curplr->name,
              pron);
      /* the last of the action words */
    }
    if (sameas(margv[0], "bjork")) {
      sprintf(text, "`0%s `2gets a dreamy look on %s face.", curplr->name,
              pron);
    }
    if (sameas(margv[0], "dink")) {
      sprintf(text, "`0%s `2whips out his control pad in anticipation.",
              curplr->name, pron);
    }
#endif
    /* when one of the action words matched, the action is told to the
       room, else the line goes on to the other commands */
    if (sameas(text, "") == 0) {
      send_action_to_everyone(text);
      show_prompt_with_figures(usrnum);
      return (1);
    }
  }
  /* HORSE <name>: give the player's horse (+0xB4 of the channel record)
     to another player in the room */
  if (stricmp(margv[0], "HORSE") == 0) {
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(colour_to_ansi_buf1(
          "`2Try \"`0HORSE `2<`0name`2>\" to give your horse "
          "away.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* find the person addressed by the first letters of the name */
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2 &&
          ((othplr->state == 0xC3) | (othplr->state == 0xC4))) {
        strcpy(name, othplr->name);
        clean_player_text(name);
        strcpy(name, strip_color_codes(name));
        if (sameto(margv[1], name)) {
          /* no horse to give */
          if (chan_a->horse == 0) {
            /* the pronoun of the player for the line told
               to the room */
            if (chan_a->sex == 0) {
              strcpy(pron, "he");
            } else {
              strcpy(pron, "she");
            }
            sprintf(text, "`0%s `2wishes %s had a horse.", curplr->name, pron);
            send_action_to_everyone(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* the horse given to oneself */
          if (curplr->acct == othplr->acct) {
            if (chan_a->sex == 0) {
              strcpy(pron, "his");
            } else {
              strcpy(pron, "her");
            }
            sprintf(text,
                    "`0%s `2waves to %s horse through a "
                    "window.",
                    curplr->name, pron);
            send_action_to_everyone(text);
            show_prompt_with_figures(usrnum);
            return (1);
          }
          /* read the target's record */
          curplr->acct_b = othplr->acct;
          read_player_record();
          /* the receiver has a horse already */
          if (chan_b->horse == 1) {
            prf(colour_to_ansi_buf1("`2That person already has a horse!\n"));
            show_prompt_with_figures(usrnum);
            curplr->acct_b = -1;
            return (1);
          }
          /* the horse changes hands: the receiver's saved
             record gets it, this player's record loses it */
          chan_b->horse = 1;
          chan_a->horse = 0;
          save_player_from_chan_b();
          curplr->acct_b = -1;
          /* the pronoun of the giver for the line told to
             the room */
          /* tell everybody what the player does to the
             target */
          if (chan_a->sex == 0) {
            strcpy(pron, "his");
          } else {
            strcpy(pron, "her");
          }
          sprintf(text, "`0%s `2gives %s horse to `0%s`2!", curplr->name, pron,
                  othplr->name);
          send_action_to_everyone(text);
          show_prompt_with_figures(usrnum);
          return (1);
        }
      }
    }
    /* nobody found: the player looks around, puzzled */
    sprintf(text, "`0%s `2looks around the room, puzzled.", curplr->name);
    send_action_to_everyone(text);
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* FAIRY: release the fairy of the player (+0x26C) to heal everyone in
     the room */
  if (stricmp(margv[0], "FAIRY") == 0) {
    outprf(usrnum);
    clrprf();
    /* the player has no fairy */
    if (curplr->fairy == 0) {
      prf(colour_to_ansi_buf1("`2You don't have a fairy.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* everyone in the room gets all hit points back (the maximum,
       +0x4E, goes into +0x48) and loses the ghost state; the
       opponent's copy of the hit points of a player in an online duel
       is restored too */
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2) {
        if ((othplr->state == 0xC3) | (othplr->state == 0xC4)) {
          /* the saved record of the player is read, healed
             and written back */
          curplr->acct_b = othplr->acct;
          read_player_record();
          chan_b->hit_points = chan_b->max_hit_points;
          chan_b->dead = 0;
          save_player_from_chan_b();
          /* an opponent in an online duel gets the hit
             points back in his copy of the record too */
          if (othplr->state == 0xC4 && othplr->foe_chan > -1) {
            fairy_slot = othplr->foe_chan;
            othplr = ptrblok(plrblock, fairy_slot);
            othplr->foe_hp = chan_b->max_hit_points;
          }
          curplr->acct_b = -1;
        }
      }
    }
    /* the fairy is used up and the room is told */
    sprintf(text, "`0%s `2releases a fairy.  EVERYONE IN THE ROOM IS HEALED!",
            curplr->name, othplr->name);
    curplr->fairy = 0;
    send_action_to_everyone(text);
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* >name <words>: say the words to one player only */
  if (*margv[0] == '>') {
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(
          colour_to_ansi_buf1("`2Try \"`0>name How are you?\"`2 to direct your "
                              "text.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2 &&
          ((othplr->state == 0xC3) | (othplr->state == 0xC4))) {
        /* the typed first word is '>' and the player's name */
        strcpy(name, othplr->name);
        clean_player_text(name);
        strcpy(name, strip_color_codes(name));
        sprintf(text, ">%s", name);
        if (sameto(margv[0], text)) {
          /* the words after the name are joined into the
             line */
          strcpy(text, "");
          for (i = 1; i < margc; i++) {
            if (i > 1) {
              strcat(text, " ");
            }
            strcat(text, margv[i]);
          }
          flush_output(usrnum);
          if (lordcfg.swear_public) {
            filter_rude_words(text);
          } else {
            clean_player_text(text);
          }
          /* the line goes to that one player */
          send_jabber_message(text, othplr->acct);
          show_prompt_with_figures(usrnum);
          return (1);
        }
      }
    }
    sprintf(text, "`0%s `2looks around the room, puzzled.", curplr->name);
    send_action_to_everyone(text);
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* /name <words>: whisper to one player; '/' or '//' alone whispers to
     the last player whispered to (whisper_acct) */
  if (*margv[0] == '/') {
    /* 1 when the whisper goes to the last target */
    whisper_last = 0;
    /* no words: show how the command is typed */
    if (margc == 1) {
      outprf(usrnum);
      clrprf();
      prf(colour_to_ansi_buf1(
          "`2Try \"`0/name I secretly love you!\"`2 to whisper "
          "to someone.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* / and // repeat the last whisper target */
    if (sameas(margv[0], "/") | sameas(margv[0], "//")) {
      whisper_last = 1;
      if (curplr->whisper_acct == -1) {
        outprf(usrnum);
        clrprf();
        prf(
            colour_to_ansi_buf1("`2Whisper to last failed - first whisper to "
                                "someone normally!\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
    /* find the player to whisper to */
    for (othusn = 0; othusn < nterms; othusn++) {
      slot = othusn;
      othplr = ptrblok(plrblock, othusn);
      if (strlen(strip_color_codes(othplr->name)) > 2 &&
          ((othplr->state == 0xC3) | (othplr->state == 0xC4))) {
        /* to the last target: only the player of that account
           counts */
        if (whisper_last) {
          if (othplr->acct == curplr->whisper_acct) {
          } else {
            continue;
          }
        }
        /* else the typed first word is '/' and the player's
           name */
        else {
          strcpy(name, othplr->name);
          clean_player_text(name);
          strcpy(name, strip_color_codes(name));
          sprintf(text, "/%s", name);
          if (sameto(margv[0], text) == 0) {
            continue;
          }
        }
        /* the target is remembered; the words are sent as a
           whisper (WHISPER to the target, JABWHIS to the
           sender) */
        curplr->whisper_acct = othplr->acct;
        /* the words after the name are joined into the line */
        strcpy(text, "");
        for (i = 1; i < margc; i++) {
          if (i > 1) {
            strcat(text, " ");
          }
          strcat(text, margv[i]);
        }
        flush_output(usrnum);
        if (lordcfg.swear_public) {
          filter_rude_words(text);
        } else {
          clean_player_text(text);
        }
        flush_output(usrnum);
        /* the target hears the whisper */
        prfmsg(WHISPER, colour_to_ansi_buf1(curplr->name), text);
        flush_output(othusn);
        clrprf();
        /* the sender is shown that it was sent */
        prfmsg(JABWHIS, colour_to_ansi_buf1(lordlist[othplr->acct].name));
        flush_output(usrnum);
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
    /* the last whisper target has left the room */
    if (whisper_last) {
      outprf(usrnum);
      clrprf();
      prf(
          colour_to_ansi_buf1("`2Whisper to last failed - person isn't here "
                              "anymore.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    sprintf(text, "`0%s `2looks around the room, puzzled.", curplr->name);
    send_action_to_everyone(text);
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* no command word matched: the typed line is the input, with the words
     put back together */
  rstrin();
  if (lordcfg.swear_public) {
    filter_rude_words(input);
  } else {
    clean_player_text(input);
  }
  /* ?: help for the room and the list of its members */
  if (stricmp(input, "?") == 0) {
    prfmsg(JABHELP);
    show_jabber_room_members();
    return (1);
  }
  /* V: the status of the player */
  if (stricmp(input, "V") == 0) {
    show_status_with_skills();
    prf("\n");
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* P: the people on line */
  if (stricmp(input, "P") == 0) {
    show_online_list();
    prf("\n");
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* Q or X: leave the room */
  if ((stricmp(input, "Q") == 0) || (stricmp(input, "X") == 0)) {
#ifdef GCWINNT
    pick = random(2);
#else
    pick = (int)(rand() * 2L / 32768L);
#endif
    /* a ghost leaves the whole realm (the routine returns 0) */
    if (chan_a->dead > 0) {
      if (pick == 0) {
        announce_jabber_arrival("`7quietly disappears");
      }
      if (pick == 1) {
        announce_jabber_arrival(
            "`7leaves - thankfully the rancid odor follows");
      }
      curplr->state = 0;
      curplr->acct_b = -1;
      player_leaves_realm();
      prf(colour_to_ansi_buf1(
          "\n`7Your soulless body welcomes you back - time for a "
          "nappy."));
      return (0);
    }
    /* a living player tells the room how he leaves, then goes back to
       the inn (state 0xCF) */
    switch (pick) {
      case 0:
        if (chan_a->skill_class == 1) {
          announce_jabber_arrival("moves %s hulking body outside");
        }
        if (chan_a->skill_class == 2) {
          announce_jabber_arrival("stretches %s legs and retires");
        }
        if (chan_a->skill_class == 3) {
          announce_jabber_arrival("decides the party is over and exits");
        }
        break;
      /* the second wording of the leaving */
      case 1:
        if (chan_a->skill_class == 1) {
          announce_jabber_arrival("picks up %s sword and shoves off");
        }
        if (chan_a->skill_class == 2) {
          announce_jabber_arrival("carefully makes %s way to the door");
        }
        if (chan_a->skill_class == 3) {
          announce_jabber_arrival("melts into the shadows");
        }
        break;
    }
    /* back to the inn screen */
    usrptr->substt = 207;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    flush_output(usrnum);
    curplr->state = 0;
    curplr->acct_b = -1;
    curplr->skip_next_key = 0;
    curplr->last_key = 0xFF;
    return (1);
  }
  /* an empty line only lists the members of the room */
  if (stricmp(input, "") == 0) {
    show_jabber_room_members();
    flush_output(usrnum);
    return (1);
  }
  /* anything else is said aloud to the room */
  send_jabber_message(input, -1);
  show_prompt_with_figures(usrnum);
  return (1);
}
