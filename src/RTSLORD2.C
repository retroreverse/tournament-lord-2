#ifdef GCWINNT
#define RTSLORD2_OWNER
#endif
/***************************************************************************
 *                                                                         *
 *   RTSLORD2.C                                                            *
 *                                                                         *
 *   The second object of the door game: the shops, the bar and the        *
 *   bard, flirting and marriage, the Red Dragon's lair, the sysop         *
 *   editors, file utilities and the registration and activation check.    *
 *   It has no variables of its own; the shared ones come from lord.h,     *
 *   and its data segment holds only the literals of its code.             *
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

/*--- prototypes of the file's own (STATIC) functions, in code order --------*/

STATIC void log_player_saying(void);
STATIC void award_experience(long exp);
STATIC void lose_hit_points(long hp);
STATIC int bard_sings_song(void);
STATIC int bard_sings_unisex_song(void);
STATIC void bard_sings_female_song(void);
STATIC void log_bad_saying(void);
#ifdef GCWINNT
STATIC unsigned long first_activation_generator(char *serial);
STATIC unsigned long second_activation_generator(char *serial);
#else
STATIC unsigned long first_activation_generator(char* serial);
STATIC unsigned long second_activation_generator(char* serial);
#endif
STATIC void show_game_registered(void);
#ifdef GCWINNT
STATIC void get_master_details(int master_num, char *master_name,
                               char *weapon_name, long *strength,
                               long *hit_points, char *beaten_text,
                               int *hp_gain, int *str_gain, int *def_gain,
                               long *exp_needed);
#else
STATIC void get_master_details(int master_num, char* master_name,
                               char* weapon_name, long* strength,
                               long* hit_points, char* beaten_text,
                               int* hp_gain, int* str_gain, int* def_gain,
                               long* exp_needed);
#endif

#ifdef GCWINNT
/*
Appends one character to the end of a text: the character is stored at
the old terminating zero and a new zero follows it.  The text must have
room for one more character.
*/
#else
/*
Appends one character to the end of a text: the character is stored at
the old terminating zero and a new zero follows it.  The text must have
room for one more character.
*/
#endif
/* Append one character and restore the string's terminating NUL. */
void append_character(            /* append a character to a text         */
#ifdef GCWINNT
                      char *text, /*   text to extend                     */
#else
                      char* text, /*   text to extend                     */
#endif
                      char c)     /*   character to add                   */
{
  int len; /* length before appending the character */

  len = strlen(text);
  text[len] = c;
  text[len + 1] = 0;
}

#ifdef GCWINNT
/*
The weapon shop, driven by the player's state word (+0x27B).  In state
0x32 the player has been offered half the price of his weapon: on "Y"
the weapon is taken, the money (half of the price, +0x255) is added to
the gold in the channel record (+0x6D), the weapon name is set to
"Fists!" and the weapon number (+0x50) to zero; on "N" the shopkeeper
sulks.  In state 0x46 the player has chosen a weapon to buy: on "Y" the
purchase is made unless he already has a weapon (+0x50) or lacks the
gold, in which case a scolding is shown; on "N" the shopkeeper lets him
go.  In sub-state 2 (+0x3BC) the line the player typed is the number of
the weapon he wants (1 to 15, "?" shows the list); the weapon's price
is shown and the shop waits for "Y" or "N".  Otherwise this is the shop
menu: "Q" or "R" leaves (through the main menu when the player has used
up the day's weapon turns), "S" offers to sell the weapon he carries,
"B" asks which weapon to buy and "Y" or "V" shows the weapon list.
Always returns 1.
*/
#else
/*
The weapon shop, driven by the player's state word (+0x27B).  In state
0x32 the player has been offered half the price of his weapon: on "Y"
the weapon is taken, the money (half of the price, +0x255) is added to
the gold in the channel record (+0x6D), the weapon name is set to
"Fists!" and the weapon number (+0x50) to zero; on "N" the shopkeeper
sulks.  In state 0x46 the player has chosen a weapon to buy: on "Y" the
purchase is made unless he already has a weapon (+0x50) or lacks the
gold, in which case a scolding is shown; on "N" the shopkeeper lets him
go.  In sub-state 2 (+0x3BC) the line the player typed is the number of
the weapon he wants (1 to 15, "?" shows the list); the weapon's price
is shown and the shop waits for "Y" or "N".  Otherwise this is the shop
menu: "Q" or "R" leaves (through the main menu when the player has used
up the day's weapon turns), "S" offers to sell the weapon he carries,
"B" asks which weapon to buy and "Y" or "V" shows the weapon list.
Always returns 1.
*/
#endif
/* The weapon shop, driven by the player's state word (+0x27B). */
int weapon_shop(void) /* weapon shop                          */
{
  int n;
  char name[30]; /* display name of the weapon on offer */
  char gold[16]; /* gold involved in the transaction or award */

  if (curplr->state == 50) {
    /* selling: waiting for the answer to the shopkeeper's offer */
    if (curplr->draw_screen == 1) {
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* the answer is in: leave the state and redraw the screen */
      curplr->state = 0;
      set_menu_keys_for_state();
      /* "Y": the shop buys the weapon for half its price */
      if (buf9c12[0] == 'Y') {
        weapon_table(chan_a->weapon_num, name, &curplr->item_price,
                     &curplr->item_power);
        prf(colour_to_ansi_buf1(
            "\n\n  `9\"Great!\"`1 The fat man takes your weapon,"
            " and gives you the\n"));
        prf(colour_to_ansi_buf1("  the money.\n"));
        /* pay the player and leave him with "Fists!" */
        chan_a->gold += curplr->item_price / 2L;
        chan_a->weapon_len = copy_text_return_len(chan_a->weapon, "Fists!");
        chan_a->strength = chan_a->strength - curplr->item_power;
        chan_a->weapon_num = 0;
      }
      /* "N": the shopkeeper is offended */
      if (buf9c12[0] == 'N') {
        prf(colour_to_ansi_buf1(
            "\n\n `9\"You don't want to sell?! Fine!  I don't"
            " want your stinken weapon!\"\n"));
      }
      show_prompt_with_figures(usrnum);
      return (1);
    }
  } else if (curplr->state == 70) {
    /* buying: waiting for the answer to the shopkeeper's price */
    if (curplr->draw_screen == 1) {
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* the answer is in: leave the state and redraw the screen */
      curplr->state = 0;
      set_menu_keys_for_state();
      if (buf9c12[0] == 'Y') {
        /* he cannot carry two weapons */
        if (chan_a->weapon_num != 0) {
          prf(
              colour_to_ansi_buf1("\n\n  `9\"You fool!  You already have a"
                                  " weapon, and you can't carry\n  two!\" `1You"
                                  " realize he is right.\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        }
        /* he cannot pay for it */
        else if (chan_a->gold < curplr->item_price) {
          prf(
              colour_to_ansi_buf1("\n\n  `9\"You stupid idiot!  You don't have"
                                  " that much gold!\n"));
          prf(
              colour_to_ansi_buf1("  I knew you were up to no good the moment I"
                                  " saw you!\"\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        } else {
          /* he can: take the money and hand over the weapon */
          n = curplr->item_num;
          weapon_table(n, name, &curplr->item_price, &curplr->item_power);
          prf(
              colour_to_ansi_buf1("\n\n  `9\"Great!\"`1 The fat man takes your"
                                  " money and gives you\n"));
          prf(colour_to_ansi_buf1("  the weapon.\n"));
          /* pay, and take the weapon and its strength */
          chan_a->gold -= curplr->item_price;
          chan_a->weapon_len = copy_text_return_len(chan_a->weapon, name);
          chan_a->strength = chan_a->strength + curplr->item_power;
          chan_a->weapon_num = curplr->item_num;
          usrptr->substt = 282;
          set_menu_keys_for_state();
          show_prompt_with_figures(usrnum);
          return (1);
        }
      } else {
        /* "N": the shopkeeper lets him go */
        if (buf9c12[0] == 'N') {
          prf(
              colour_to_ansi_buf1("\n\n  `9\"Fine... You will come back.\"`1"
                                  " the man grunts.\n"));
        }
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
  } else if (curplr->input_mode == 2) {
    /* the weapon number has been typed */
    if (margv[0][0] == '?') {
      prfmsg(KABUY);
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      /* the weapon number that was typed */
      n = (int)atol(margv[0]);
      /* not a weapon: back to the menu */
      if ((n < 1) | (n > 15)) {
        set_menu_keys_for_state();
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 1;
        return (1);
      } else {
        weapon_table(n, name, &curplr->item_price, &curplr->item_power);
        /* remember the choice and quote its price */
        curplr->item_num = n;
        prfmsg(KAHEAD);
        strcpy(gold, format_with_commas(curplr->item_price));
        prf(colour_to_ansi_buf1(
                "  `9\"Hmmm...I will sell you my FAVORITE`% %s`9"
                " for %s!\"\n"),
            name, gold);
        curplr->state = 70;
        curplr->prompt_msg = 110;
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 1;
        strcpy(curplr->menu_keys, "NY");
        return (1);
      }
    }
  } else {
    /* the shop menu */
    /* the menu: show it, then act on the letter typed */
    usrptr->substt = 105;
    set_menu_keys_for_state();
    if (curplr->draw_screen == 1) {
      prfmsg(KINGA, colour_to_ansi_buf1(curplr->name));
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* "Q" or "R": leave the shop */
      if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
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
      }
      /* "S": offer to sell the weapon he carries */
      else if (buf9c12[0] == 'S') {
        if (chan_a->weapon_num == 0) {
          prfmsg(KAHEAD);
          prf(
              colour_to_ansi_buf1("  `9\"What the...?!!\" `1the stout man"
                                  " shouts. `9\"You don't have\n"));
          prf(colour_to_ansi_buf1("  a weapon to sell!\"\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        } else {
          weapon_table(chan_a->weapon_num, name, &curplr->item_price,
                       &curplr->item_power);
          prfmsg(KAHEAD);
          /* the offer is half the price */
          strcpy(gold, format_with_commas(curplr->item_price / 2L));
          prf(colour_to_ansi_buf1("  `9\"Hmm...I will buy that`% %s`9 for %s."
                                  "  Agreed?\"\n"),
              name, gold);
          curplr->state = 50;
          curplr->prompt_msg = 111;
          show_prompt_with_figures(usrnum);
          strcpy(curplr->menu_keys, "NY");
          return (1);
        }
      }
      /* "B": ask which weapon he wants to buy */
      else if (buf9c12[0] == 'B') {
        prfmsg(KABUY);
        curplr->prompt_msg = 108;
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 2;
        return (1);
      }
      /* "Y" or "V": show the weapon list */
      else if ((buf9c12[0] == 'Y') | (buf9c12[0] == 'V')) {
        show_status_with_skills();
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
Reverses a text.  The characters of the text, from the terminating zero
back to the first one, are appended one by one to a 256-byte work
buffer that is local to the function, and the address of that buffer
is returned (the buffer does not outlive the call).
*/
/* Reverses a text. */
char *reverse_text(            /* reverse a text                       */
                   char *text) /*   text to reverse                    */
#else
/*
Reverses a text.  The characters of the text, from the terminating zero
back to the first one, are appended one by one to a 256-byte work
buffer that is local to the function, and the address of that buffer
is returned (the buffer does not outlive the call).
*/
/* Reverses a text. */
char* reverse_text(            /* reverse a text                       */
                   char* text) /*   text to reverse                    */
#endif
{
  int i, len;
  char buf[256]; /* space for the reversed characters */

  buf[0] = 0;
  len = strlen(text);
  i = len;
  while (i > -1) {
    append_character(buf, text[i]);
    i--;
  }
  return (buf);
}

#ifdef GCWINNT
/*
Confirmation step of the player's statement to the press at the inn
(message PRESSF, "Does that look ok?").  With the answer "Y" the
statement just built in the text buffer at the start of the player
record is acknowledged, passed to the writer at 3:D394 and the game
screen is redrawn; with "N" the player is taken back to the entry
prompt.  If the channel record's field +0x48 is not positive the
function returns 0.  In state 0xC5 the game name stored in the channel
record is shown through the "killer" message and the player-record
reader at 2:9C59 is called; otherwise the screen is redrawn.  Returns 1
except in the case above.
*/
#else
/*
Confirmation step of the player's statement to the press at the inn
(message PRESSF, "Does that look ok?").  With the answer "Y" the
statement just built in the text buffer at the start of the player
record is acknowledged, passed to the writer at 3:D394 and the game
screen is redrawn; with "N" the player is taken back to the entry
prompt.  If the channel record's field +0x48 is not positive the
function returns 0.  In state 0xC5 the game name stored in the channel
record is shown through the "killer" message and the player-record
reader at 2:9C59 is called; otherwise the screen is redrawn.  Returns 1
except in the case above.
*/
#endif
/* Confirmation step of the player's statement to the press at the inn
 * (message PRESSF, "Does that look ok?"). */
int confirm_press_statement(void) /* confirm the press statement          */
{
  char name[100]; /* name printed with the statement */

  /* confirmation prompt of the press statement */
  usrptr->substt = 232;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    /* "Y": the statement is accepted, store it and log it */
    if (buf9c12[0] == 'Y') {
      prf(colour_to_ansi_buf1("\n\n  `%Your comment has been noted.\n"),
          curplr->typed_text);
      append_to_lognow_file(curplr->typed_text);
      log_separator_line();
    }
    /* "N": ask again */
    if (buf9c12[0] == 'N') {
      usrptr->substt = 231;
      set_menu_keys_for_state();
      curplr->prompt_msg = 234;
      show_prompt_with_figures(usrnum);
      curplr->input_mode = 2;
#ifdef GCWINNT
      return 1;
#endif
    } else {
      /* nothing to show: report failure */
      if (chan_a->hit_points < 1) {
        return (0);
      }
      usrptr->substt = 59;
      /* state 0xC5: announce the player by name */
      if (curplr->state == 197) {
        curplr->draw_screen = 0;
        usrptr->substt = 117;
        set_menu_keys_for_state();
        curplr->input_mode = 2;
        pascal_to_c_string(name, chan_a->weapon_len, chan_a->weapon);
        prfmsg(JKILLER, name);
        /* show who is in the jabber room */
        show_jabber_room_members();
        curplr->foe_chan = -1;
        curplr->state = 195;
#ifdef GCWINNT
        return 1;
#endif
      } else {
        if (curplr->state == 75) {
          usrptr->substt = 143;
        }
        set_menu_keys_for_state();
        show_prompt_with_figures(usrnum);
      }
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
Builds the player's statement to the press at the inn.  The text the
player typed (the buffer at the start of the player record) is copied
into a 300-byte work area and run through one of two text filters
depending on the configuration word at lordcfg+0x16C.  The mood the
player picked (message PRESSE) chooses the verb: "H" laughs, "S"
declares sadly, "M" moans, "C" curses and "E" screams in anger; the
line is built back into the player's buffer with the filtered text and
the player's game name.  A blank line and the line are shown, the
player's flag (+0x3BA) is set, and the confirmation step takes over.
With the flag already set the mood menu message is shown and the
function returns 1.
*/
#else
/*
Builds the player's statement to the press at the inn.  The text the
player typed (the buffer at the start of the player record) is copied
into a 300-byte work area and run through one of two text filters
depending on the configuration word at lordcfg+0x16C.  The mood the
player picked (message PRESSE) chooses the verb: "H" laughs, "S"
declares sadly, "M" moans, "C" curses and "E" screams in anger; the
line is built back into the player's buffer with the filtered text and
the player's game name.  A blank line and the line are shown, the
player's flag (+0x3BA) is set, and the confirmation step takes over.
With the flag already set the mood menu message is shown and the
function returns 1.
*/
#endif
/* Build the player's statement to the press at the inn. */
int build_press_statement(void) /* build the press statement            */
{
  char said[300]; /* text entered for the press statement */

  /* the mood menu of the press statement */
  usrptr->substt = 233;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    prfmsg(PRESSE);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* copy what was typed and run it through the text filter */
  strcpy(said, curplr->typed_text);
  /* the configuration word picks the filter */
  if (lordcfg.swear_public != 0) {
    filter_rude_words(said);
  } else {
    clean_player_text(said);
  }
  /* build the line for the letter typed */
  if (buf9c12[0] == 'H') {
    sprintf(curplr->typed_text, "`0  \"%s`0\"`2 laughs `0%s`2.\n", said,
            curplr->name);
  }
  if (buf9c12[0] == 'S') {
    sprintf(curplr->typed_text, "`0  \"%s`0\"`2 declares `0%s`2 sadly.\n", said,
            curplr->name);
  }
  /* the other keys build their statements the same way */
  if (buf9c12[0] == 'M') {
    sprintf(curplr->typed_text, "`0  \"%s`0\"`2 moans `0%s`2.\n", said,
            curplr->name);
  }
  if (buf9c12[0] == 'C') {
    sprintf(curplr->typed_text, "`0  \"%s`0\"`2 curses `0%s`2.\n", said,
            curplr->name);
  }
  if (buf9c12[0] == 'E') {
    sprintf(curplr->typed_text, "`0  \"%s`0\"`2 screams `0%s`2 in anger.\n",
            said, curplr->name);
  }
  /* show the line and go on to the confirmation step */
  prf(colour_to_ansi_buf1("\n\n"));
  prf(colour_to_ansi_buf1(curplr->typed_text));
  curplr->draw_screen = 1;
  return (confirm_press_statement());
}

#ifdef GCWINNT
/*
The statement to the press at the inn, first step (state 0xE7).  The
function is entered in three situations.  When the player's flag (+0x3BA)
is 1 the prompt is simply shown again and the flag cleared.  When the
sub-state (+0x3BC) is 2 the player has just typed his statement: texts
shorter than 3 or longer than 55 characters are turned away ("not
interesting enough", "the press gets bored and leaves"), anything else is
copied to the start of the player record, the flag is set and the
statement is built by build_press_statement.  Otherwise the answer to the
question is a letter: "Y" asks for the text (prompt PRESSW, sub-state 2)
and "N" leaves.  Leaving (and a turned-away text) ends in the common
tail: with no hit points left the player is thrown out of the inn (and,
in state 0x4B, told so) and 0 is returned; otherwise the day's line is
written to the log by log_player_saying and the player goes on to the inn
menu (state 0x3B), or, in state 0xC5, to the jabber room.  Returns 1,
except as noted.
*/
#else
/*
The statement to the press at the inn, first step (state 0xE7).  The
function is entered in three situations.  When the player's flag (+0x3BA)
is 1 the prompt is simply shown again and the flag cleared.  When the
sub-state (+0x3BC) is 2 the player has just typed his statement: texts
shorter than 3 or longer than 55 characters are turned away ("not
interesting enough", "the press gets bored and leaves"), anything else is
copied to the start of the player record, the flag is set and the
statement is built by build_press_statement.  Otherwise the answer to the
question is a letter: "Y" asks for the text (prompt PRESSW, sub-state 2)
and "N" leaves.  Leaving (and a turned-away text) ends in the common
tail: with no hit points left the player is thrown out of the inn (and,
in state 0x4B, told so) and 0 is returned; otherwise the day's line is
written to the log by log_player_saying and the player goes on to the inn
menu (state 0x3B), or, in state 0xC5, to the jabber room.  Returns 1,
except as noted.
*/
#endif
/* The statement to the press at the inn, first step (state 0xE7). */
int press_statement_entry(void) /* press statement, first step          */
{
  char name[100]; /* character name shown on the press prompt */

  usrptr->substt = 231;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* the prompt is shown again */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->input_mode == 2) {
    /* the text of the statement has been typed */
    curplr->input_mode = 1;
    rstrin();
    /* the typed statement must be 3 to 55 characters long */
    if (strlen(input) < 3) {
      prf(colour_to_ansi_buf1(
          "\n  `2That just isn't interesting enough, sorry man.\n"));
#ifdef GCWINNT
      goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
      goto leave;
#endif
    } else if (strlen(input) > 55) {
      prf(
#ifdef GCWINNT
          colour_to_ansi_buf1("\n  `2You talk so long the press gets bored and"
#else
          colour_to_ansi_buf1("\n  `2You talk so long the press gets bored and"
#endif
                              " leaves.\n"));
#ifdef GCWINNT
      goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
      goto leave;
#endif
    } else {
      strcpy(curplr->typed_text, input);
      curplr->draw_screen = 1;
      return (build_press_statement());
    }
  } else if (buf9c12[0] == 'N') {
    /* "N": no statement after all */
    prf("\n");
  leave:
    if (chan_a->hit_points < 1) {
      /* dead: thrown out of the inn */
      log_bad_saying();
      if (curplr->state == 75) {
        prf(colour_to_ansi_buf1(
            "\n  `2Your body is thrown out an Inn window!"));
      }
      return (0);
    }
    log_player_saying();
    usrptr->substt = 59;
    set_menu_keys_for_state();
    if (curplr->state == 197) {
      /* back to the jabber room */
      curplr->draw_screen = 0;
      usrptr->substt = 117;
      set_menu_keys_for_state();
      curplr->input_mode = 2;
      pascal_to_c_string(name, chan_a->weapon_len, chan_a->weapon);
      prfmsg(JKILLER, name);
      /* show who is in the jabber room */
      show_jabber_room_members();
      curplr->foe_chan = -1;
      curplr->state = 195;
#ifdef GCWINNT

      return 1;
#endif
    } else {
      if (curplr->state == 75) {
        usrptr->substt = 143;
      }
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT

      return 1;
#endif
    }
  } else if (buf9c12[0] == 'Y') {
    /* "Y": ask for the text of the statement */
    curplr->prompt_msg = PRESSW;
    show_prompt_with_figures(usrnum);
    curplr->input_mode = 2;
#ifdef GCWINNT

    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Writes the player's name and the day's line to the log.  The saying
file GOODSAY.DAT is read through read_random_text_line into a 300-byte text;
two lines are built, each from a colour code, the player's game name
(or the text at +0x3BE), a second colour code and a trailing
tag, and run through replace_word_in_text with the colour codes "`g" and "`e";
the result is written to the log through append_to_lognow_file and a separator
line follows.
*/
#else
/*
Writes the player's name and the day's line to the log.  The saying
file GOODSAY.DAT is read through read_random_text_line into a 300-byte text;
two lines are built, each from a colour code, the player's game name
(or the text at +0x3BE), a second colour code and a trailing
tag, and run through replace_word_in_text with the colour codes "`g" and "`e";
the result is written to the log through append_to_lognow_file and a separator
line follows.
*/
#endif
/* Write the player's name and the day's line to the log. */
STATIC void log_player_saying(void) /* log the player's saying              */
{
  char saying[300]; /* selected saying for output */
  char line[300]; /* one line of text being read or formatted */
  char path[80]; /* pathname used for the file operation */

#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\GOODSAY.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\GOODSAY.DAT", GAME_NO);
#endif
  read_random_text_line(path, saying);
  strcpy(line, "`5");
  strncat(line, curplr->name, 100);
  strncat(line, "`2", 10);
  replace_word_in_text("`g", line, saying);
  strcpy(line, "`0");
  strncat(line, curplr->foe_name, 100);
  strncat(line, "`2", 20);
  replace_word_in_text("`e", line, saying);
  append_to_lognow_file(saying);
  log_separator_line();
}

#ifdef GCWINNT
/*
The daily log screens (state 0x14).  With the flag at +0x3BA set the
output is flushed and today's log, LOGNOW.TXT, is shown and the flag
cleared.  The answer "T" shows today's log again and "Y" shows
yesterday's, LOGOLD.TXT, or says that nothing of importance happened
when there is none.  "C" or "Q" leaves: a fighter whose channel record
has +0x9A equal to 5 gets 0 back at once; a player in state 0x29, or
with +0x9B equal to 5, returns to menu state 0xCF with the state word
cleared, anybody else to menu state 0x11A.  Returns 1 except as noted.
*/
#pragma option -r-
#else
/*
The daily log screens (state 0x14).  With the flag at +0x3BA set the
output is flushed and today's log, LOGNOW.TXT, is shown and the flag
cleared.  The answer "T" shows today's log again and "Y" shows
yesterday's, LOGOLD.TXT, or says that nothing of importance happened
when there is none.  "C" or "Q" leaves: a fighter whose channel record
has +0x9A equal to 5 gets 0 back at once; a player in state 0x29, or
with +0x9B equal to 5, returns to menu state 0xCF with the state word
cleared, anybody else to menu state 0x11A.  Returns 1 except as noted.
*/
#endif
/* The daily log screens (state 0x14). */
int daily_log_screens(void) /* daily log screens                    */
{
  char path[80]; /* pathname used for the file operation */

  /* state 0x14: the daily log */
  usrptr->substt = 20;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first time here: today's log */
    flush_output(usrnum);
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
    show_text_file_page(path);
    curplr->draw_screen = 0;
    return (1);
  } else if (buf9c12[0] == 'T') {
    /* "T": today's log */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
    show_text_file_page(path);
    return (1);
  } else if (buf9c12[0] == 'Y') {
    /* "Y": yesterday's log, if there is one */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\LOGOLD.TXT", LORD_INSTANCE);
#else
    sprintf(path, "RTSLORD%s\\LOGOLD.TXT", GAME_NO);
#endif
    if (file_exists(path)) {
      show_text_file_page(path);
    } else {
      prf(colour_to_ansi_buf1(
          "\n\n  `2Nothing of importance happened yesterday.\n"));
      flush_output(usrnum);
      show_prompt_with_figures(usrnum);
    }
    return (1);
  } else if (buf9c12[0] == 'C' || buf9c12[0] == 'Q') {
    /* "C" or "Q": leave */
    if (chan_a->dead == 5) {
      /* a fighter is not let out this way */
      return (0);
    }
    /* the places that led here return to their own menu state */
    if ((curplr->state == 0x29) | (chan_a->room_rented == 5)) {
      usrptr->substt = 207;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      curplr->state = 0;
      return (1);
    } else {
      /* everybody else goes back to the main menu */
      usrptr->substt = 282;
      set_menu_keys_for_state();
      prf("\n");
      show_prompt_with_figures(usrnum);
      return (1);
    }
  }
  return (1);
}
#ifdef GCWINNT
#pragma option -r
#endif

#ifdef GCWINNT
/*
The training master's hall (state 0xA8, the master's greeting, his
question messages and the fight message).  The experience the master
needs (+0x251) is cleared and worked out again by get_master_details
from the player's level.  The state word (+0x27B) then drives the short
story of a player who fights his master too soon: in state 0x32 the
player raises his weapon and the room grins at him (state 0x33), in
state 0x33 the weapon is gone (state 0x34), and in state 0x34 the
humiliation message is shown.  In any other
state the state word is cleared and the answer decides.  With the flag
at +0x3BA set the master's greeting is shown; a player above level 11
is sent off to find the Red Dragon (menu state 0x11A).  "R" leaves.
"A" asks to fight the master: a player without the key, an
unregistered game at level 6 or a master who is tired (+0x67 equal to 5)
are turned away; a player who has less experience (+0x9E of the channel
record) than the master needs is sent to the arena and humiliated;
otherwise the fight begins and the master or the player strikes first
(one chance in ten for the master).  "V" goes to the room visited from
here.  "Q" shows how much more experience is needed and the master's
advice for the player's level.  Returns 1, or the result of the fight
routine started.
*/
#else
/*
The training master's hall (state 0xA8, the master's greeting, his
question messages and the fight message).  The experience the master
needs (+0x251) is cleared and worked out again by get_master_details
from the player's level.  The state word (+0x27B) then drives the short
story of a player who fights his master too soon: in state 0x32 the
player raises his weapon and the room grins at him (state 0x33), in
state 0x33 the weapon is gone (state 0x34), and in state 0x34 the
humiliation message is shown.  In any other
state the state word is cleared and the answer decides.  With the flag
at +0x3BA set the master's greeting is shown; a player above level 11
is sent off to find the Red Dragon (menu state 0x11A).  "R" leaves.
"A" asks to fight the master: a player without the key, an
unregistered game at level 6 or a master who is tired (+0x67 equal to 5)
are turned away; a player who has less experience (+0x9E of the channel
record) than the master needs is sent to the arena and humiliated;
otherwise the fight begins and the master or the player strikes first
(one chance in ten for the master).  "V" goes to the room visited from
here.  "Q" shows how much more experience is needed and the master's
advice for the player's level.  Returns 1, or the result of the fight
routine started.
*/
#endif
/* The training master's hall (state 0xA8, the master's greeting, his
 * question messages and the fight message). */
int training_master_hall(void) /* training master                      */
{
  char name[100]; /* name of the training master */
  char amount[200]; /* amount entered or applied */
  char text[200]; /* message text for the training encounter */

  /* state 0xA8: the training master's hall */
  usrptr->substt = 168;
  set_menu_keys_for_state();
  /* clear the master's experience and work it out for this level */
  curplr->master_exp = 0;
  get_master_details(chan_a->level, curplr->foe_name, curplr->foe_attack,
#ifdef GCWINNT
                     (char *)&curplr->foe_strength, (char *)&curplr->foe_hp,
                     curplr->typed_text, (char *)&curplr->master_hp_gain,
                     (char *)&curplr->master_str_gain,
                     (char *)&curplr->master_def_gain,
                     (char *)&curplr->master_exp);
#else
                     (char*)&curplr->foe_strength, (char*)&curplr->foe_hp,
                     curplr->typed_text, (char*)&curplr->master_hp_gain,
                     (char*)&curplr->master_str_gain,
                     (char*)&curplr->master_def_gain,
                     (char*)&curplr->master_exp);
#endif
  /* the player's game name as a C string */
  pascal_to_c_string(name, chan_a->weapon_len, chan_a->weapon);
  if (curplr->state == 50) {
    /* the player raises his weapon to strike */
    prf("\b\b\b\b\b\b\b\b\b");
    prf(colour_to_ansi_buf1(
            "`2  You raise your `0%s `2to strike!  You wonder why"
            " everyone\n"),
        name);
    prf(colour_to_ansi_buf1(
        "  is looking at you with grins on their faces...\n"));
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    prfmsg(PAUSE);
    curplr->prompt_msg = PAUSE;
    curplr->state = 51;
#ifdef GCWINNT
    return 1;
#endif
  } else if (curplr->state == 51) {
    /* the weapon is gone */
    prf("\b\b\b\b\b\b\b\b\b");
    prf(colour_to_ansi_buf1(
        "`2  Your weapon is gone!  You are holding air!\n"));
    prfmsg(PAUSE);
    strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    curplr->prompt_msg = PAUSE;
    curplr->state = 52;
#ifdef GCWINNT
    return 1;
#endif
  } else if (curplr->state == 52) {
    /* the humiliation is over */
    prf("\b\b\b\b\b\b\b\b\b");
    prfmsg(THUMIL);
    set_menu_keys_for_state();
    curplr->pause_due = 1;
    curplr->state = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    /* none of the story states: clear the state word, then the answer decides
     */
    curplr->state = 0;
    if (curplr->draw_screen == 1) {
      /* the master's greeting */
      prfmsg(TURGON, colour_to_ansi_buf1(curplr->foe_name));
      /* players above level 11 only pay their respects */
      if (chan_a->level > 11) {
        prf(colour_to_ansi_buf1(
            "\n`2  You pay your respects to Turgon and stroll"
            " around the grounds.  Lesser\n"));
        prf(
            colour_to_ansi_buf1("  warriors bow low as you pass.  Turgon's last"
                                " words advise you to find and\n"));
        prf(colour_to_ansi_buf1("  kill the `4Red Dragon`2.\n"));
        prfmsg(PAUSE);
        usrptr->substt = 282;
        set_menu_keys_for_state();
#ifdef GCWINNT
        return 1;
#endif
      } else {
        show_prompt_with_figures(usrnum);
        curplr->draw_screen = 0;
#ifdef GCWINNT
        return 1;
#endif
      }
    } else if (buf9c12[0] == 'R') {
      /* "R": back to the main menu */
      curplr->master_exp = 0;
      prf("\n");
      usrptr->substt = 282;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      return 1;
#endif
    } else if (buf9c12[0] == 'A') {
      /* "A": ask for a fight with the master */
      prfmsg(TURGFITE);
      /* turned away: no key, game not registered (level 6), master tired */
      if (!sameas(lordcfg.crippled_key, "NONE") &&
          haskey(lordcfg.crippled_key) && !(usaptr->flags & 1) &&
          chan_a->level >= lordcfg.crippled_level) {
        prfmsg(CRIPPLE1);
#ifdef GCWINNT
        goto finish; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finish). */
      } else if ((!(int)check_activation_code(lordcfg.reg_code)) &
#else
        goto finish;
      } else if ((!check_activation_code(lordcfg.reg_code)) &
#endif
                 (chan_a->level == 6)) {
        prfmsg(TUNREG2);
#ifdef GCWINNT
        goto finish; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finish). */
#else
        goto finish;
#endif
      }
      /* the master is tired from an earlier fight */
      else if (chan_a->master_tired == 5) {
        prfmsg(TURGTIRE, curplr->foe_name);
      finish:
        prfmsg(PAUSE);
        strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        curplr->prompt_msg = PAUSE;
        curplr->draw_screen = 1;
        return (1);
      } else if (chan_a->experience < curplr->master_exp) {
        /* too little experience: to the arena, and the story of states
         * 0x32-0x34 */
        prf(
            colour_to_ansi_buf1("`2  You are escorted down the hallway into the"
                                " battle arena.\n\n"));
        prf(colour_to_ansi_buf1("`0  THE BATTLE BEGINS!\n"));
        chan_a->master_tired = 5;
        prfmsg(PAUSE);
        strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        curplr->prompt_msg = PAUSE;
        curplr->state = 50;
#ifdef GCWINNT
        return 1;
#endif
      } else {
        /* experience enough: the fight with the master begins */
        prfmsg(TFIGHT, name, colour_to_ansi_buf1(curplr->foe_name));
        usrptr->substt = 238;
        curplr->draw_screen = 1;
        curplr->acct_b = -1;
        flush_output(usrnum);
        chan_a->master_tired = 5;
        /* one chance in ten that the master strikes first */
#ifdef GCWINNT
        if (random(10) == 1) {
#else
        if ((int)(rand() * 10L / 32768L) == 1) {
#endif
          prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"),
              colour_to_ansi_buf2(curplr->foe_name));
          monster_hits_back();
          if (chan_a->hit_points < 1) {
            return (resolve_fight_outcome());
          }
        } else {
          prf(
              colour_to_ansi_buf1("  `2Your skill allows you to get the first"
                                  " strike.\r\r"));
        }
        return (fight_round_key_command());
      }
    } else if (buf9c12[0] == 'V') {
      /* "V": visit the room entered from here */
      usrptr->substt = 24;
      curplr->pause_substt = 168;
      strcpy(curplr->saved_keys, curplr->menu_keys);
      show_heroes_list();
#ifdef GCWINNT
      return 1;
#endif
    } else if (buf9c12[0] == 'Q') {
      /* "Q": question the master */
      strcpy(amount,
             format_with_commas(curplr->master_exp - chan_a->experience));
      prfmsg(TQESTHDR);
      /* at level 3 the advice is a remark about the master (by +0xA2) */
      if (chan_a->level == 3) {
        if (chan_a->sex == 0) {
          strcpy(amount, "`#Violet`0.. Ye Gods she's hot!!!");
        } else {
          strcpy(amount,
                 "`%The Bard`0.. I think he likes ya,"
                 " honey!!!");
        }
      }
#ifdef GCWINNT
      if ((!(int)check_activation_code(lordcfg.reg_code)) & (chan_a->level == 6)) {
#else
      if ((!check_activation_code(lordcfg.reg_code)) & (chan_a->level == 6)) {
#endif
        prfmsg(TUNREG);
      } else {
        prfmsg(TQEST + chan_a->level, colour_to_ansi_buf1(amount));
      }
      /* how much experience is still needed */
      strcpy(amount,
             format_with_commas(curplr->master_exp - chan_a->experience));
      if (curplr->master_exp > chan_a->experience) {
        prfmsg(TQESTNED, curplr->foe_name, amount);
      } else {
        prf("\n");
#ifdef GCWINNT
        if ((!(int)check_activation_code(lordcfg.reg_code)) & (chan_a->level == 6)) {
#else
        if ((!check_activation_code(lordcfg.reg_code)) & (chan_a->level == 6)) {
#endif
          prfmsg(TUNREG1);
        } else {
          pascal_to_c_string(text, chan_a->weapon_len, chan_a->weapon);
          prfmsg(TQESTR + chan_a->level, text);
        }
      }
      /* wait for a key, then show the greeting again */
      curplr->prompt_msg = PAUSE;
      prfmsg(PAUSE);
      strcpy(curplr->menu_keys, " ABCDEFGHIJKLMNOPQRSTUVWXYZ");
      curplr->draw_screen = 1;
      return (1);
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The mystical skills menu of the training master (state 0xD4).  When the
player's flag (+0x3BA) is 1 the menu is drawn: one of seven flavour lines
is picked at random and shown after the heading, then the skills the
player may choose from.  Pinch Real Hard is always offered; Disappear,
Heat Wave, Light Shield, Shatter and Mind Heal are offered once both
skill figures of the player (+0xDA and +0xD7) are above 3, 7, 11, 15 and
19.  Otherwise the answer is a letter: "Q" leaves for the status
screens (state 0xEE), a skill the player has too little mind power for
(H below 8, L below 12, S below 16, M below 20, D below 4) is turned
away, and Disappear is refused while the player is too drunk (state
0xC4).  Any other letter is turned into the digit of its skill (P 1,
D 2, H 3, L 4, S 5, M 6) and handed to fight_round_key_command, which casts it.
Returns 1, except for the result of fight_round_key_command.
*/
#else
/*
The mystical skills menu of the training master (state 0xD4).  When the
player's flag (+0x3BA) is 1 the menu is drawn: one of seven flavour lines
is picked at random and shown after the heading, then the skills the
player may choose from.  Pinch Real Hard is always offered; Disappear,
Heat Wave, Light Shield, Shatter and Mind Heal are offered once both
skill figures of the player (+0xDA and +0xD7) are above 3, 7, 11, 15 and
19.  Otherwise the answer is a letter: "Q" leaves for the status
screens (state 0xEE), a skill the player has too little mind power for
(H below 8, L below 12, S below 16, M below 20, D below 4) is turned
away, and Disappear is refused while the player is too drunk (state
0xC4).  Any other letter is turned into the digit of its skill (P 1,
D 2, H 3, L 4, S 5, M 6) and handed to fight_round_key_command, which casts it.
Returns 1, except for the result of fight_round_key_command.
*/
#endif
/* The mystical skills menu of the training master (state 0xD4). */
int mystical_skills_menu(void) /* mystical skills menu                 */
{
  int pick; /* selected menu or table entry */

  usrptr->substt = 212;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* the menu is drawn */
    prf(colour_to_ansi_buf1("\n\n  `%** MYSTICAL SKILLS **\n\n"));
    /* pick the opening line, 1 to 7 */
#ifdef GCWINNT
    pick = random(7) + 1;
#else
    pick = (int)(rand() * 7L / 32768L) + 1;
#endif
    prf(colour_to_ansi_buf1("`5  "));
    /* one of seven lines to open the menu */
    if (pick == 1) {
      prf(colour_to_ansi_buf1(
          "You quickly decide which mystical skill to use."));
    }
    if (pick == 2) {
      prf(colour_to_ansi_buf1(
          "Your enemy gives you a chance to contemplate your"
          " next action."));
    }
    if (pick == 3) {
      prf(colour_to_ansi_buf1(
          "You decide a little magic might change the outcome"
          " of this battle."));
    }
    if (pick == 4) {
      prf(colour_to_ansi_buf1(
          "You struggle to keep your anger under control."));
    }
    /* opening lines 5 to 7 */
    if (pick == 5) {
      prf(
          colour_to_ansi_buf1("Your mind carefully goes over what you have"
                              " learned."));
    }
    if (pick == 6) {
      prf(
          colour_to_ansi_buf1("You feel power dancing in your mind - maybe it's"
                              " time to use it."));
    }
    if (pick == 7) {
      prf(colour_to_ansi_buf1(
          "You decide a little magic might change the outcome"
          " of this battle."));
    }
    /* the skills on offer */
    prf(colour_to_ansi_buf1(
        "\n\n  `5(`#P`5)inch Real Hard             `5(`%1`5)\n"));
    /* Disappear (digit 4): both figures above 3 */
#ifdef GCWINNT
    if (((unsigned char)chan_a->mystic_uses > 3)) {
      if (
          ((unsigned char)chan_a->mystic_skill > 3)) {
        prf(colour_to_ansi_buf1(
            "  `5(`#D`5)isappear                   `5(`%4`5)\n"));
      }
#else
    if (((unsigned char)chan_a->mystic_uses > 3) &&
        ((unsigned char)chan_a->mystic_skill > 3)) {
      prf(colour_to_ansi_buf1(
          "  `5(`#D`5)isappear                   `5(`%4`5)\n"));
#endif
    }
    /* Heat Wave (digit 8): both figures above 7 */
    if (((unsigned char)chan_a->mystic_uses > 7) &&
        ((unsigned char)chan_a->mystic_skill > 7)) {
      prf(colour_to_ansi_buf1(
          "  `5(`#H`5)eat Wave                   `5(`%8`5)\n"));
    }
    /* Light Shield (digit 12): both figures above 11 */
    if (((unsigned char)chan_a->mystic_uses > 11) &&
        ((unsigned char)chan_a->mystic_skill > 11)) {
      prf(colour_to_ansi_buf1(
          "  `5(`#L`5)ight Shield                `5(`%12`5)\n"));
    }
    /* Shatter (digit 16): both figures above 15 */
    if (((unsigned char)chan_a->mystic_uses > 15) &&
        ((unsigned char)chan_a->mystic_skill > 15)) {
      prf(colour_to_ansi_buf1(
          "  `5(`#S`5)hatter                     `5(`%16`5)\n"));
    }
    /* Mind Heal (digit 20): both figures above 19 */
    if (((unsigned char)chan_a->mystic_uses > 19) &&
        ((unsigned char)chan_a->mystic_skill > 19)) {
      prf(colour_to_ansi_buf1(
          "  `5(`#M`5)ind Heal                   `5(`%20`5)\n"));
    }
    /* show the prompt and clear the flag */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  } else if (buf9c12[0] == 'Q') {
    /* "Q": back to the status screens */
    prf("\n\n");
    usrptr->substt = 238;
    set_menu_keys_for_state();
    show_own_fight_status();
    return (1);
  } else if (((buf9c12[0] == 'H') &&
              ((unsigned char)chan_a->mystic_uses < 8)) ||
             ((buf9c12[0] == 'L') &&
              ((unsigned char)chan_a->mystic_uses < 12)) ||
             ((buf9c12[0] == 'S') &&
              ((unsigned char)chan_a->mystic_uses < 16)) ||
             ((buf9c12[0] == 'M') &&
              ((unsigned char)chan_a->mystic_uses < 20)) ||
             ((buf9c12[0] == 'D') &&
              ((unsigned char)chan_a->mystic_uses < 4))) {
    /* not enough mind power for that skill */
    prf(colour_to_ansi_buf1(
        "\n\n  `5That little concoction takes a bit more mind"
        " power than you have.\n"));
    show_prompt_with_figures(usrnum);
    return (1);
  } else if ((buf9c12[0] == 'D') && (curplr->state == 0xC4)) {
    /* Disappear is no use when too drunk */
    prf(
        colour_to_ansi_buf1("\n\n  You are too drunk to concentrate on another"
                            " place!\n"));
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* turn the letter into the digit of the skill and cast it */
  if (buf9c12[0] == 'P') {
    buf9c12[0] = '1';
  }
  if (buf9c12[0] == 'D') {
    buf9c12[0] = '2';
  }
  if (buf9c12[0] == 'H') {
    buf9c12[0] = '3';
  }
  if (buf9c12[0] == 'L') {
    buf9c12[0] = '4';
  }
  if (buf9c12[0] == 'S') {
    buf9c12[0] = '5';
  }
  if (buf9c12[0] == 'M') {
    buf9c12[0] = '6';
  }
  /* go to the fight screen with the chosen skill */
  usrptr->substt = 238;
  set_menu_keys_for_state();
  return (fight_round_key_command());
}

#ifdef GCWINNT
/*
Renting a room from the bartender (state 0x88).  The room costs 400 gold
times the player's level.  When the player's flag (+0x3BA) is 1 the price
is shown, or, when the player has already paid (the figure at +0x9B is 5),
the "sleepytime" text, and a fairy that is still in his pocket buzzes off
while he sleeps.  The answer is a letter: "Y" pays and sleeps (refused
when the gold at +0x6D falls short), "N" sends the player back to the bar
(state 0xCF).  Returns 1, or 0 after a night's sleep.
*/
#else
/*
Renting a room from the bartender (state 0x88).  The room costs 400 gold
times the player's level.  When the player's flag (+0x3BA) is 1 the price
is shown, or, when the player has already paid (the figure at +0x9B is 5),
the "sleepytime" text, and a fairy that is still in his pocket buzzes off
while he sleeps.  The answer is a letter: "Y" pays and sleeps (refused
when the gold at +0x6D falls short), "N" sends the player back to the bar
(state 0xCF).  Returns 1, or 0 after a night's sleep.
*/
#endif
/* Renting a room from the bartender (state 0x88). */
int rent_room_at_inn(void) /* rent a room at the inn               */
{
  long cost; /* purchase or service cost */

  usrptr->substt = 136;
  set_menu_keys_for_state();
  /* the price of a room: 400 gold per level */
  cost = chan_a->level * 400;
  if (curplr->draw_screen == 1) {
    /* the price, or "you already have a room" */
    if (chan_a->room_rented == 5) {
      prfmsg(ROOMOLD);
      if (curplr->fairy != 0) {
        prf(colour_to_ansi_buf1(
            "\n\n  `2While you are sleeping a fairy crawls out"
            " of your pocket and\n"));
        prf(colour_to_ansi_buf1("  `2buzzes out the window!"));
      }
      return (0);
    }
    /* show the price and ask */
    prfmsg(ROOM, l2as(cost));
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'Y') {
    /* "Y": pay for the room */
    /* not enough gold: back to the bar */
    if (chan_a->gold < cost) {
      prf(colour_to_ansi_buf1(
          "\n\n  `4\"Hey!  You stupid fool!  You don't have that"
          " much gold!\n"));
#ifdef GCWINNT
      goto back_to_bar; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_bar). */
#else
      usrptr->substt = 207;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      return (1);
#endif
    }
    /* take the gold; the player now has a room (figure 5) */
    chan_a->room_rented = 5;
    chan_a->gold = chan_a->gold - cost;
    /* the night passes; a fairy in his pocket leaves */
    prfmsg(SLEEP);
    if (curplr->fairy != 0) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2While you are sleeping a fairy crawls out"
          " of your pocket and\n"));
      prf(colour_to_ansi_buf1("  `2buzzes out the window!"));
    }
    return (0);
  } else if (buf9c12[0] == 'N') {
    /* "N": back to the bar */
    prf(
        colour_to_ansi_buf1("\n\n  `%The Bartender grunts, then walks away"
                            " uninterested.\n"));
#ifdef GCWINNT
  back_to_bar:
#endif
    usrptr->substt = 207;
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
Checks the name a player types for his game name (state of the name
prompt) against a list of names that may not be used: the module
developer's characters, the sysop (unless the caller is one), famous
people and the bar's own folk.  Each one is answered with a short
sarcastic line.  Returns 1 when the name was refused (the line has been
shown), 0 when it is free to use.
*/
/* Check the name a player types for his game name (state of the name
 * prompt) against a list of names that may not be used. */
char is_forbidden_game_name(void) /* is the typed name forbidden?         */
#else
/*
Checks the name a player types for his game name (state of the name
prompt) against a list of names that may not be used: the module
developer's characters, the sysop (unless the caller is one), famous
people and the bar's own folk.  Each one is answered with a short
sarcastic line.  Returns 1 when the name was refused (the line has been
shown), 0 when it is free to use.
*/
/* Check the name a player types for his game name (state of the name
 * prompt) against a list of names that may not be used. */
int is_forbidden_game_name(void) /* is the typed name forbidden?         */
#endif
{
  /* a character of the game */
  if (sameas(input, "barak")) {
    prf(colour_to_ansi_buf1(
        "\n`2  Naw, the real Barak would decapitate you if he found"
        " out.\n"));
    return (1);
  }
  /* the sysop (a real sysop passes) */
  if (!(usaptr->flags & 1) && sameas(input, "SYSOP")) {
    prf(colour_to_ansi_buf1(
        "\n`2  If that is true, why don't you have the Master Key?"
        " Eh?\n"));
    return (1);
  }
  /* the sysop, written with "The" */
  if (!(usaptr->flags & 1) && sameas(input, "The SYSOP")) {
    prf(colour_to_ansi_buf1(
        "\n`2  If that is true, why don't you have the Master Key?"
        " Eh?\n"));
    return (1);
  }
  /* the module developer */
  if (sameas(input, "seth")) {
    prf(colour_to_ansi_buf1(
        "\n`2  You are not Seth Able!  Don't take his name in vain!\n"));
    return (1);
  }
  /* the module developer, full name */
  if (sameas(input, "seth able")) {
    prf(colour_to_ansi_buf1("\n`2  You are not God, God damn it!\n"));
    return (1);
  }
  /* a character of the game */
  if (sameas(input, "turgon")) {
    prf(colour_to_ansi_buf1("\n`2  Haw.  Hardly - Turgon has muscles.\n"));
    return (1);
  }
  /* a character of the game */
  if (sameas(input, "violet")) {
    prf(colour_to_ansi_buf1("\n`2  Haw.  Hardly - Violet has breasts.\n"));
    return (1);
  }
  /* the game's final enemy */
  if (sameas(input, "red dragon")) {
    prf(colour_to_ansi_buf1("\n`2  Oh Go plague some other land!\n"));
    return (1);
  }
  /* the final enemy, as the game writes it */
  if (sameas(input, "`4The Red Dragon`2")) {
    prf(colour_to_ansi_buf1("\n`2  Oh Go plague some other land!\n"));
    return (1);
  }
  /* a film star */
  if (sameas(input, "dragon")) {
    prf(colour_to_ansi_buf1("\n`2  You ain't Bruce Lee, so get out!\n"));
    return (1);
  }
  /* an actress */
  if (sameas(input, "Jennie Garth")) {
    prf(colour_to_ansi_buf1(
        "\n`2  You are not a goddess, don't use her name!\n"));
    return (1);
  }
  /* an actress */
  if (sameas(input, "KIRSTEN DUNST")) {
    prf(colour_to_ansi_buf1(
        "\n`2  Hardly!  You only wish you were in a movie with"
        " Wynona!\n"));
    return (1);
  }
  /* a politician */
  if (sameas(input, "CLINTON")) {
    prf(colour_to_ansi_buf1("\n`2  Lower my taxes, butthead!\n"));
    return (1);
  }
  /* a politician */
  if (sameas(input, "BOB DOLE")) {
    prf(colour_to_ansi_buf1("\n`2  How cold was the ice age, pal?  Haw!\n"));
    return (1);
  }
  /* a well-known person */
  if (sameas(input, "david folley")) {
    prf(colour_to_ansi_buf1(
        "\n`2  You rule dude - but use a handle or you will get"
        " mobbed!\n"));
    return (1);
  }
  /* a golfer */
  if (sameas(input, "ARNOLD PALMER")) {
    prf(colour_to_ansi_buf1(
        "\n`2  Ha!  You're too old to be playing games.\n"));
    return (1);
  }
  /* the bar's own bartender */
  if (sameas(input, "bartender")) {
    prf(colour_to_ansi_buf1("\n`2  Nah, the bartender is smarter than you.\n"));
    return (1);
  }
  /* a word from the bar */
  if (sameas(input, "chance")) {
    prf(colour_to_ansi_buf1(
        "\n`2  Why not go take a chance with a rattlesnake?\n"));
    return (1);
  }
  return (0);
}

#ifdef GCWINNT
/*
The change of game name (state 0x97).  When the player's flag (+0x3BA) is
1 the name just typed is shown for confirmation, and the answer is limited
to "Y" and "N".  "N" asks for the name again (message GETNAM, state 0x98).
"Y" stores the name in the list entry of the account, in the player record
and (as a length byte and text) in the channel record, and confirms.
Returns 1.
*/
#else
/*
The change of game name (state 0x97).  When the player's flag (+0x3BA) is
1 the name just typed is shown for confirmation, and the answer is limited
to "Y" and "N".  "N" asks for the name again (message GETNAM, state 0x98).
"Y" stores the name in the list entry of the account, in the player record
and (as a length byte and text) in the channel record, and confirms.
Returns 1.
*/
#endif
/* The change of game name (state 0x97). */
int confirm_name_change(void) /* confirm a change of game name        */
{
#ifdef GCWINNT
  char name[176]; /* proposed character name */
#else
  char name[100]; /* proposed character name */
#endif

  usrptr->substt = 151;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* show the name for confirmation */
    prfmsg(TALKCONF, colour_to_ansi_buf1(curplr->typed_text));
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 39;
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'N') {
    /* "N": ask for the name again */
    prf("\n");
    prfmsg(GETNAM);
    echon();
    curplr->input_mode = 2;
    usrptr->substt = 152;
#ifdef GCWINNT
    return 1;
#endif
  } else if (buf9c12[0] == 'Y') {
    /* "Y": the new name is stored everywhere it is kept */
    strcpy(lordlist[curplr->acct].name, curplr->typed_text);
    strcpy(curplr->name, curplr->typed_text);
    chan_a->name_len = copy_text_return_len(chan_a->name, curplr->name);
    pascal_to_c_string(name, chan_a->name_len, chan_a->name);
    usrptr->substt = 143;
    set_menu_keys_for_state();
    curplr->input_mode = 1;
    prf(colour_to_ansi_buf1("\n\n  `%NAME CHANGED.\n"));
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT
    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Gives the player experience: the amount is added to the long at +0x9E of
the channel record and "You receive N experience!" is shown, with the
figure written with commas.
*/
/* Give the player experience. */
STATIC void award_experience(          /* award experience points              */
#else
/*
Gives the player experience: the amount is added to the long at +0x9E of
the channel record and "You receive N experience!" is shown, with the
figure written with commas.
*/
/* Give the player experience. */
STATIC void award_experience(/* award experience points              */
#endif
                             long exp) /*   experience to add */
{
  char text[14]; /* formatted experience award */

  chan_a->experience = chan_a->experience + exp;
  strcpy(text, format_with_commas(exp));
  prf(colour_to_ansi_buf1("\n  `0You receive`% %s `0experience!\n"), text);
}

#ifdef GCWINNT
/*
Takes hit points off the player: the amount is subtracted from the hit
points at +0x48 of the channel record, which never fall below 1, and
"YOU LOSE N HIT POINTS!" is shown, with the figure written with commas.
*/
#else
/*
Takes hit points off the player: the amount is subtracted from the hit
points at +0x48 of the channel record, which never fall below 1, and
"YOU LOSE N HIT POINTS!" is shown, with the figure written with commas.
*/
#endif
/* Takes hit points off the player. */
STATIC void lose_hit_points(         /* take hit points off the player       */
                            long hp) /*   hit points lost                    */
{
  char text[14]; /* formatted hit-point loss */

  chan_a->hit_points = chan_a->hit_points - (int)hp;
  if (chan_a->hit_points < 1) {
    chan_a->hit_points = 1;
  }
  strcpy(text, format_with_commas(hp));
  prf(colour_to_ansi_buf1("\n  `4YOU LOSE %s HIT POINTS!\n"), text);
}

#ifdef GCWINNT
/*
The bard sings to a male player: one of four songs is picked with rand
(messages SONGM1 to SONGM4, each with the player's game name worked into
the verse).  Song 1 sets the hit points at +0x48 of the channel record
to the figure at +0x4E (presumably the maximum); songs 2 and 3 add 3 and
song 4 adds 2 to the figure at +0x69.  Returns 1.
*/
#else
/*
The bard sings to a male player: one of four songs is picked with rand
(messages SONGM1 to SONGM4, each with the player's game name worked into
the verse).  Song 1 sets the hit points at +0x48 of the channel record
to the figure at +0x4E (presumably the maximum); songs 2 and 3 add 3 and
song 4 adds 2 to the figure at +0x69.  Returns 1.
*/
#endif
/* The bard sings to a male player. */
STATIC int bard_sings_song(void) /* the bard sings a song                */
{
  int pick; /* selected menu or table entry */

#ifdef GCWINNT
  pick = random(4) + 1;
#else
  pick = (int)(rand() * 4L / 32768L) + 1;
#endif
  if (pick == 1) {
    prfmsg(SONGM1, colour_to_ansi_buf1(curplr->name));
    chan_a->hit_points = chan_a->max_hit_points;
  }
  if (pick == 2) {
    prfmsg(SONGM2, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 3;
  }
  /* songs 3 and 4 add to the figure at +0x69 */
  if (pick == 3) {
    prfmsg(SONGM3, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 3;
  }
  if (pick == 4) {
    prfmsg(SONGM4, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 2;
  }
  return (1);
}

#ifdef GCWINNT
/*
The bard sings one of the songs meant for either sex: one of five
verses is picked with rand (messages SONGU1 to SONGU5, each with the
player's game name worked into the verse).  Verse 1 adds 1 to the
figure at +0x6B of the channel record, verse 2 doubles the long figure
at +0x71 while it is below 1,000,000,000, verse 3 adds 2 to the figure
at +0x69, verse 4 adds 1 to it and verse 5 adds 1 to the figure at
+0x4E.  Returns 1.
*/
#else
/*
The bard sings one of the songs meant for either sex: one of five
verses is picked with rand (messages SONGU1 to SONGU5, each with the
player's game name worked into the verse).  Verse 1 adds 1 to the
figure at +0x6B of the channel record, verse 2 doubles the long figure
at +0x71 while it is below 1,000,000,000, verse 3 adds 2 to the figure
at +0x69, verse 4 adds 1 to it and verse 5 adds 1 to the figure at
+0x4E.  Returns 1.
*/
#endif
/* The bard sings one of the songs meant for either sex. */
STATIC int bard_sings_unisex_song(void) /* the bard sings a song (SONGU) */
{
  int pick; /* selected menu or table entry */

  /* pick one of the five verses at random */
#ifdef GCWINNT
  pick = random(5) + 1;
#else
  pick = (int)(rand() * 5L / 32768L) + 1;
#endif
  if (pick == 1) {
    prfmsg(SONGU1, colour_to_ansi_buf1(curplr->name));
    chan_a->player_fights = chan_a->player_fights + 1;
  }
  /* verse 2: the gold in the bank doubles, up to a limit */
  if (pick == 2) {
    prfmsg(SONGU2, colour_to_ansi_buf1(curplr->name));
    if (chan_a->bank_gold < 1000000000L) {
      chan_a->bank_gold = chan_a->bank_gold + chan_a->bank_gold;
    }
  }
  if (pick == 3) {
    prfmsg(SONGU3, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 2;
  }
  /* verse 4 adds to the figure at +0x69, verse 5 to the one at +0x4E */
  if (pick == 4) {
    prfmsg(SONGU4, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 1;
  }
  if (pick == 5) {
    prfmsg(SONGU5, colour_to_ansi_buf1(curplr->name));
    chan_a->max_hit_points = chan_a->max_hit_points + 1;
  }
  return (1);
}

#ifdef GCWINNT
/*
The bard sings to a female player: one of three songs is picked with
rand (messages SONGF1 to SONGF3, each with the player's game name
worked into the verse).  Song 1 adds 1 to the figure at +0x79 of the
channel record, song 2 adds 3 to the figure at +0x69 and song 3 adds 1
to it.
*/
#else
/*
The bard sings to a female player: one of three songs is picked with
rand (messages SONGF1 to SONGF3, each with the player's game name
worked into the verse).  Song 1 adds 1 to the figure at +0x79 of the
channel record, song 2 adds 3 to the figure at +0x69 and song 3 adds 1
to it.
*/
#endif
/* The bard sings to a female player. */
STATIC void bard_sings_female_song(void) /* the bard sings to a female player */
{
  int pick; /* selected menu or table entry */

#ifdef GCWINNT
  pick = random(3) + 1;
#else
  pick = (int)(rand() * 3L / 32768L) + 1;
#endif
  if (pick == 1) {
    prfmsg(SONGF1, colour_to_ansi_buf1(curplr->name));
    chan_a->charm = chan_a->charm + 1;
  }
  if (pick == 2) {
    prfmsg(SONGF2, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 3;
  }
  if (pick == 3) {
    prfmsg(SONGF3, colour_to_ansi_buf1(curplr->name));
    chan_a->forest_fights = chan_a->forest_fights + 1;
  }
}

#ifdef GCWINNT
/*
Writes the current player's second channel record (chan_b) back, to
the copy kept for the same player on another channel or else to
PLAYER.DAT.  The channel pointers for the current user are set first.
Every other user whose game name is longer than two letters and whose
account number (+0x22D) equals the second account number of the
current player (+0x277) is the same player on another channel: the
current-user pointers are put back, the second channel record is
copied over that user's channel record and the list entry is
refreshed, and nothing more is done. When no such user is found the
record is written into the file at the position of that account (sizeof(struct chan)
bytes per record), if the file exists, and then the list entry is
refreshed. The pointers to the current user are put back before
returning.
*/
#else
/*
Writes the current player's second channel record (chan_b) back, to
the copy kept for the same player on another channel or else to
PLAYER.DAT.  The channel pointers for the current user are set first.
Every other user whose game name is longer than two letters and whose
account number (+0x22D) equals the second account number of the
current player (+0x277) is the same player on another channel: the
current-user pointers are put back, the second channel record is
copied over that user's channel record and the list entry is
refreshed, and nothing more is done. When no such user is found the
record is written into the file at the position of that account (0xEC
bytes per record), if the file exists, and then the list entry is
refreshed. The pointers to the current user are put back before
returning.
*/
#endif
/* Write the secondary channel's player record back to disk. */
void save_player_from_chan_b(void) /* write the player record back         */
{
  char path[80]; /* pathname used for the file operation */
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  long recsz; /* record size in bytes */
  long pos; /* byte offset of the secondary player's record */

  /* point at the current user's records */
  chan_a = chan_base_a + usrnum;
  curplr = ptrblok(plrblock, usrnum);
  chan_b = chan_base_b + usrnum;
  /* look for the same player on another channel */
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    oth_chan = chan_base_a + othusn;
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      if (othplr->acct == curplr->acct_b) {
        /* the same player: copy the record over it */
        select_current_user();
        chan_b = chan_base_b + usrnum;
#ifdef GCWINNT
        memcpy(oth_chan, chan_b, sizeof(struct chan));
#else
        memcpy(oth_chan, chan_b, 236);
#endif
        refresh_list_from_chan_b();
        return;
      }
    }
  }
  /* not on another channel: write the record into PLAYER.DAT */
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
  if (file_exists(path)) {
#ifdef GCWINNT
    /* the record of the account is sizeof(struct chan) bytes long */
#else
    /* the record of the account is 0xEC bytes long */
#endif
    fp = fopen(path, "r+b");
#ifdef GCWINNT
    recsz = sizeof(struct chan);
    pos = (long)curplr->acct_b * recsz;
#else
    recsz = 236;
    pos = (long)curplr->acct_b * 236;
#endif
    fseek(fp, pos, 0);
    fwrite(chan_b, (unsigned)recsz, 1, fp);
    fclose(fp);
  }
  refresh_list_from_chan_b();
  select_current_user();
}

#ifdef GCWINNT
/*
The bard's bar (state 0x16E).  When the player's flag (+0x3BA) is 1
the bard's greeting is shown (the male form when the figure at +0xA2 of
the channel record is 0, which is the male player in the song routines,
the female form otherwise) with the prompt, and the flag is cleared.
Otherwise the key typed (buf9c12) is a letter.  A asks for a song:
refused with a remark when the figure at +0xA3 is 5, else a line of
introduction is shown and one song is sung (the general one in one case
out of two, otherwise the male or the female songs by the figure at
+0xA2), and the figure at +0xA3 is set to 5.  F is flirting: refused for
a male player.  The account number in bard_mate is first made valid (it
must be at most last_acct, name longer than two letters and the list
entry figure at +0x46 equal to -2).  When it is the player's own account
one of eight remarks is shown, refused while the figure at +0x7D is 5,
and that figure is set to 5 afterwards; for any other player a refusal is
shown while the figure is 5, else the flag at +0x3BA is set to 1 and
bard_flirt_menu is called.  R and Q (state 0xCF) leave for the next
screen.  Returns 1 in all but the F case without a remark and the other
keys, where it returns whatever is left in the result register (the
result of bard_flirt_menu in the first case).
*/
#else
/*
The bard's bar (state 0x16E).  When the player's flag (+0x3BA) is 1
the bard's greeting is shown (the male form when the figure at +0xA2 of
the channel record is 0, which is the male player in the song routines,
the female form otherwise) with the prompt, and the flag is cleared.
Otherwise the key typed (buf9c12) is a letter.  A asks for a song:
refused with a remark when the figure at +0xA3 is 5, else a line of
introduction is shown and one song is sung (the general one in one case
out of two, otherwise the male or the female songs by the figure at
+0xA2), and the figure at +0xA3 is set to 5.  F is flirting: refused for
a male player.  The account number in bard_mate is first made valid (it
must be at most last_acct, name longer than two letters and the list
entry figure at +0x46 equal to -2).  When it is the player's own account
one of eight remarks is shown, refused while the figure at +0x7D is 5,
and that figure is set to 5 afterwards; for any other player a refusal is
shown while the figure is 5, else the flag at +0x3BA is set to 1 and
bard_flirt_menu is called.  R and Q (state 0xCF) leave for the next
screen.  Returns 1 in all but the F case without a remark and the other
keys, where it returns whatever is left in the result register (the
result of bard_flirt_menu in the first case).
*/
#endif
/* The bard's bar (state 0x16E). */
int bard_menu(void) /* the bard's bar menu (state 0x16E)    */
{
  int pick; /* selected menu or table entry */

  /* the state of the bard's bar */
  usrptr->substt = 366;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* the greeting depends on the sex figure */
    if (chan_a->sex == 0) {
      prfmsg(BARD);
    } else {
      prfmsg(BARDF);
    }
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* the keys of the bar */
  if (buf9c12[0] == 'A') {
    /* the bard has sung to this player today */
    if (chan_a->song_asked == 5) {
      prf(
          colour_to_ansi_buf1("\n\n `% \"I'm sorry - but my throat is too dry.."
                              " Perhaps tomorrow.\"\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the bard introduces the song */
    prf(colour_to_ansi_buf1("\n\n  `%Seth Able clears his throat...\n\n"));
    /* one song in two is the general one */
#ifdef GCWINNT
    if (random(2) + 1 == 1) {
#else
    if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
      bard_sings_unisex_song();
    } else if (chan_a->sex == 0) {
      bard_sings_song();
    } else {
      bard_sings_female_song();
    }
    /* show the prompt and note the song */
    show_prompt_with_figures(usrnum);
    chan_a->song_asked = 5;
    return (1);
  }
  if (buf9c12[0] == 'F') {
    /* flirting is for female players */
    if (chan_a->sex == 0) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2You would rather flirt with `#Violet`2...\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* make the account number of the barmaid valid */
    if (bard_mate > last_acct) {
      bard_mate = -1;
    }
    if (bard_mate > -1) {
      if (strlen(lordlist[bard_mate].name) < 3) {
        bard_mate = -1;
      }
    }
    if (bard_mate > -1) {
      if (lordlist[bard_mate].spouse != -2) {
        bard_mate = -1;
      }
    }
    /* the player's own account: the remarks follow */
    if (curplr->acct == bard_mate) {
      if (chan_a->flirted == 5) {
        prf(colour_to_ansi_buf1(
            "\n\n  `2You don't wish to interrupt his song.\n"));
        show_prompt_with_figures(usrnum);
        return (1);
      }
      /* one of eight remarks */
#ifdef GCWINNT
      pick = random(8) + 1;
#else
      pick = (int)(rand() * 8L / 32768L) + 1;
#endif
      if (pick == 1) {
        prf(colour_to_ansi_buf1("\n\n  `0\"I love you too, honey!\"\n"));
      }
      if (pick == 2) {
        prf(
            colour_to_ansi_buf1("\n\n  `2Seth gives you a quick peck on the"
                                " cheek.\n"));
      }
      if (pick == 3) {
        prf(
            colour_to_ansi_buf1("\n\n  `0\"I'd love to sweetie, but duty"
                                " calls.\"\n"));
      }
      if (pick == 4) {
        prf(
            colour_to_ansi_buf1("\n\n  `0\"We'll have plenty of time for that"
                                " tonight!\"\n"));
      }
      /* remarks 5 to 8 */
      if (pick == 5) {
        prf(
            colour_to_ansi_buf1("\n\n  `2In the roar of the crowd, he doesn't"
                                " hear.\n"));
      }
      if (pick == 6) {
        prf(
            colour_to_ansi_buf1("\n\n  `2You don't wish to bother your busy"
                                " husband.\n"));
      }
      if (pick == 7) {
        prf(
            colour_to_ansi_buf1("\n\n  `0\"After work, you're mine!\"`2 he"
                                " laughs.\n"));
      }
      if (pick == 8) {
        prf(
            colour_to_ansi_buf1("\n\n  `0\"Later, honey!\"`2 Seth winks hugely"
                                " at you.\n"));
      }
      /* show the prompt and note the remark */
      show_prompt_with_figures(usrnum);
      chan_a->flirted = 5;
      return (1);
    }
    if (chan_a->flirted == 5) {
      prf(
          colour_to_ansi_buf1("\n\n  `2You better not go too fast - maybe"
                              " tomorrow...\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* flag the next screen and go on to it */
    curplr->draw_screen = 1;
    bard_flirt_menu();
  }
  /* R and Q leave the bar */
  else if ((buf9c12[0] == 'R') | (buf9c12[0] == 'Q')) {
    prf(colour_to_ansi_buf1(
        "\n\n  `2You decide to cruise the bar for a while.\n"));
    usrptr->substt = 207;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return (1);
  }
}

#ifdef GCWINNT
/*
The barmaid Violet's flirt menu, shown while the player stands at the
bar (substate 0x13B). The first call of a flirt shows the menu
screen; the keys are W (wink), K (kiss her hand), P (peck her on the
lips), S (sit her in your lap), G (grab her backside, refused in kid
mode), C (carry her upstairs), M (marry her) and N (never mind). A key
shows its text (VIO1 to VIO7), flags the next screen and stores 0x29
to 0x2F in the player record at +0x27B; the next call of the function
then answers that flirt. W, K, P, S and G compare the figure at +0x79
of the channel record with 0, 1, 3, 7 and 15: above it she is pleased
and the player gets the level times 5, 10, 20, 30 or 40 as experience;
below it she is not, and K, P, S and G cost hit points (the level
times 1, 3, 5 or 10) while W costs nothing. The figure at +0x7D is
then set to 5. C needs a figure above 31 and then picks one of three
outcomes with rand: two refusals, or experience (the level times 50),
one more at +0xA6 and a line in the log; below that she kicks him
(+0x48 is set to 1). M refuses a player who is already married (+0xD0
above -1), else the answer depends on the figure: below 100 one of six
refusals (logged), otherwise she accepts: the player's account number
is kept in barmaid_mate, the gold (long at +0x9E, while it is below
2,000,000,000) grows by the level times 1000, +0xD0 becomes -3 and the
wedding is logged. Every answer ends back at the bar menu (substate
0xCF) with the state at +0x27B cleared. Returns 1.
*/
#else
/*
The barmaid Violet's flirt menu, shown while the player stands at the
bar (substate 0x13B). The first call of a flirt shows the menu
screen; the keys are W (wink), K (kiss her hand), P (peck her on the
lips), S (sit her in your lap), G (grab her backside, refused in kid
mode), C (carry her upstairs), M (marry her) and N (never mind). A key
shows its text (VIO1 to VIO7), flags the next screen and stores 0x29
to 0x2F in the player record at +0x27B; the next call of the function
then answers that flirt. W, K, P, S and G compare the figure at +0x79
of the channel record with 0, 1, 3, 7 and 15: above it she is pleased
and the player gets the level times 5, 10, 20, 30 or 40 as experience;
below it she is not, and K, P, S and G cost hit points (the level
times 1, 3, 5 or 10) while W costs nothing. The figure at +0x7D is
then set to 5. C needs a figure above 31 and then picks one of three
outcomes with rand: two refusals, or experience (the level times 50),
one more at +0xA6 and a line in the log; below that she kicks him
(+0x48 is set to 1). M refuses a player who is already married (+0xD0
above -1), else the answer depends on the figure: below 100 one of six
refusals (logged), otherwise she accepts: the player's account number
is kept in barmaid_mate, the gold (long at +0x9E, while it is below
2,000,000,000) grows by the level times 1000, +0xD0 becomes -3 and the
wedding is logged. Every answer ends back at the bar menu (substate
0xCF) with the state at +0x27B cleared. Returns 1.
*/
#endif
/* The barmaid Violet's flirt menu, shown while the player stands at the bar
 * (substate 0x13B). */
int violet_flirt_menu(void) /* Violet's flirt menu (state 0x13B)    */
{
  int pick;       /* which of three outcomes       */
  char text[200]; /* log line, message argument    */

  /* the state of the flirt menu */
  usrptr->substt = 315;
  set_menu_keys_for_state();
  /* a flirt is under way: go to the answer for it */
  if (curplr->state == 41) {
#ifdef GCWINNT
    goto wink_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (wink_result). */
#else
    goto wink_result;
#endif
  }
  if (curplr->state == 42) {
#ifdef GCWINNT
    goto kiss_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (kiss_result). */
#else
    goto kiss_result;
#endif
  }
  /* the state number says which flirt is being answered */
  if (curplr->state == 43) {
#ifdef GCWINNT
    goto peck_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (peck_result). */
#else
    goto peck_result;
#endif
  }
  if (curplr->state == 44) {
#ifdef GCWINNT
    goto lap_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (lap_result). */
#else
    goto lap_result;
#endif
  }
  if (curplr->state == 45) {
#ifdef GCWINNT
    goto grab_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (grab_result). */
#else
    goto grab_result;
#endif
  }
  if (curplr->state == 46) {
#ifdef GCWINNT
    goto upstairs_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (upstairs_result). */
#else
    goto upstairs_result;
#endif
  }
  if (curplr->state == 47) {
#ifdef GCWINNT
    goto proposal_answer; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (proposal_answer). */
#else
    goto proposal_answer;
#endif
  }
  /* the menu is shown once, when it has been flagged */
  if (curplr->draw_screen == 1) {
    prfmsg(VIOLET);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

#else
  clear_state:
#endif
    curplr->state = 0;
    return (1);
  }
  /* W: wink at her */
  else if (buf9c12[0] == 'W') {
#ifdef GCWINNT
    do {
      prf("\n");
      /* the wink itself; the answer comes next */
      prfmsg(VIO1);
      curplr->pause_due = 1;
      curplr->state = 41;
      return (1);
    wink_result:
      /* the answer to the wink: good news needs a figure above 0 */
      if (chan_a->charm <= 0) {
        break;
      }
      prfmsg(VIO1G);
      award_experience(chan_a->level * 5);
    result_done:
      /* flirted today, back to the bar */
      chan_a->flirted = 5;
    back_to_bar:
      usrptr->substt = 207;
      set_menu_keys_for_state();
      curplr->pause_due = 1;
      /* the state is cleared where the menu was shown */
      curplr->state = 0;
      return 1;
      /* the wink fails: a message, no loss */

    } while (0);

#else
    prf("\n");
    /* the wink itself; the answer comes next */
    prfmsg(VIO1);
    curplr->pause_due = 1;
    curplr->state = 41;
    return (1);
  wink_result:
    /* the answer to the wink: good news needs a figure above 0 */
    if (chan_a->charm <= 0) {
      goto wink_failed;
    }
    prfmsg(VIO1G);
    award_experience(chan_a->level * 5);
  result_done:
    /* flirted today, back to the bar */
    chan_a->flirted = 5;
  back_to_bar:
    usrptr->substt = 207;
    set_menu_keys_for_state();
    curplr->pause_due = 1;
    /* the state is cleared where the menu was shown */
    goto clear_state;
  /* the wink fails: a message, no loss */
  wink_failed:
#endif
    prfmsg(VIO1B);
#ifdef GCWINNT
    goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
    goto result_done;
#endif
  }
  /* K: kiss her hand */
  else if (buf9c12[0] == 'K') {
    prf("\n");
    prfmsg(VIO2);
    curplr->pause_due = 1;
    curplr->state = 42;
    return (1);
  kiss_result:
    /* the answer to the kiss: the figure decides */
    if (chan_a->charm > 1) {
      prfmsg(VIO2G);
      award_experience(chan_a->level * 10);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(VIO2B);
      lose_hit_points(chan_a->level);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* P: peck her on the lips */
  else if (buf9c12[0] == 'P') {
    prf("\n");
    prfmsg(VIO3);
    curplr->pause_due = 1;
    curplr->state = 43;
    return (1);
  peck_result:
    /* the answer to the peck: the figure decides */
    if (chan_a->charm > 3) {
      prfmsg(VIO3G);
      award_experience(chan_a->level * 20);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(VIO3B);
      lose_hit_points(chan_a->level * 3);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* S: sit her in your lap */
  else if (buf9c12[0] == 'S') {
    prf("\n");
    prfmsg(VIO4);
    curplr->pause_due = 1;
    curplr->state = 44;
    return (1);
  lap_result:
    /* the answer to the sitting in the lap: the figure decides */
    if (chan_a->charm > 7) {
      prfmsg(VIO4G);
      award_experience(chan_a->level * 30);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(VIO4B);
      lose_hit_points(chan_a->level * 5);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* G: grab her backside (not in kid mode) */
  else if (buf9c12[0] == 'G') {
    if (user_is_kid()) {
      prf(colour_to_ansi_buf1(
          "\n\n  `4Kidmode Alert: `0Your momma wouldn't approve of"
          " that option!\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    prf("\n");
    prfmsg(VIO5);
    curplr->pause_due = 1;
    curplr->state = 45;
    return (1);
  grab_result:
    /* the answer to the grab: the figure decides */
    if (chan_a->charm > 15) {
      prfmsg(VIO5G);
      award_experience(chan_a->level * 40);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(VIO5B);
      lose_hit_points(chan_a->level * 10);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* C: carry her upstairs */
  else if (buf9c12[0] == 'C') {
    prf("\n");
    prfmsg(VIO6);
    curplr->pause_due = 1;
    curplr->state = 46;
    return (1);
  upstairs_result:
    if (chan_a->charm > 31) {
      /* one of three outcomes */
#ifdef GCWINNT
      pick = random(3) + 1;
#else
      pick = (int)(rand() * 3L / 32768L) + 1;
#endif
      if (pick == 1) {
#ifdef GCWINNT
        if (random(2) + 1 == 1) {
#else
        if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
          prf(colour_to_ansi_buf1("  `2She tells you she has a headache!\n"));
          prf(
              colour_to_ansi_buf1("\n  `2You saunter down to the bar"
                                  " disappointed.\n"));
        } else {
          prf(colour_to_ansi_buf1(
              "  `2She tells you she has to wash her hair!\n"));
          prf(
              colour_to_ansi_buf1("\n  `2You saunter down to the bar"
                                  " disappointed.\n"));
        }
      }
      /* the second outcome: again a toss between two texts */
      if (pick == 2) {
#ifdef GCWINNT
        if (random(2) + 1 == 1) {
#else
        if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
          prf(colour_to_ansi_buf1("  `2She tells you she is just too busy!\n"));
          prf(
              colour_to_ansi_buf1("\n  `2You saunter down to the bar"
                                  " disappointed.\n"));
        } else {
          prf(
              colour_to_ansi_buf1("  `2She tells you she just doesn't have the"
                                  " urge today!\n"));
          prf(colour_to_ansi_buf1(
              "\n  `2You saunter down to the bar - wondering"
              " if she's been faithful!?\n"));
        }
      }
      /* she says yes: experience, one more night, a log line */
      if (pick == 3) {
        prfmsg(VIO6G);
        award_experience(chan_a->level * 50);
        chan_a->romance_count = chan_a->romance_count + 1;
        sprintf(text,
                "`5  %s %sgot laid by"
                " `#Violet`%!\n",
                curplr->name, "`%");
        append_to_lognow_file(text);
        log_separator_line();
      }
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      /* too little charm: she kicks him, and it is logged */
      prfmsg(VIO6B);
      chan_a->hit_points = 1;
      sprintf(text, "  `5%s `2got kicked in the groin by `#Violet`2!\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* M: marry her */
  else if (buf9c12[0] == 'M') {
    prf("\n");
    prfmsg(VIO7);
    /* already married: she laughs and it is logged */
    if (chan_a->spouse > -1) {
      prf(colour_to_ansi_buf1(
          "  `#\"You are already married, you rascal!\" `2 She"
          " laughs.\n"));
      sprintf(text,
              "  `0%s `2tried to marry `#Violet`2 but was already"
              " married!\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
    curplr->pause_due = 1;
    curplr->state = 47;
    return (1);
  proposal_answer:
    /* the refusal depends on the figure */
    if (chan_a->charm < 100) {
      if (chan_a->charm < 3) {
        prf(colour_to_ansi_buf1(
            "  `#\"Marry you?!\" `2 She laughs as if she just"
            " heard the funniest joke on\n  earth.\n"));
      } else if (chan_a->charm < 6) {
        prf(colour_to_ansi_buf1(
            "  `#\"Is this a joke?\" `2she asks seriously.\"\n"));
      } else if (chan_a->charm < 10) {
        prf(colour_to_ansi_buf1(
            "  `#\"You're sweet, but I just don't like you in"
            " that way.\" `2she tells you\n  seriously.\n"));
      }
      /* the higher the looks score, the kinder the refusal */
      else if (chan_a->charm < 50) {
        prf(colour_to_ansi_buf1(
            "  `#\"I like you, I really do!  I just don't feel"
            " ready for that kind of\n"));
        prf(colour_to_ansi_buf1(
            "  commitment right now!\" `2she explains sadly.\n"));
      } else if (chan_a->charm < 80) {
        prf(colour_to_ansi_buf1(
            "  `#\"I think I'm in love with you!  But I can't"
            " marry you.  My last\n"));
        prf(
            colour_to_ansi_buf1("  marriage was a complete disaster.\" `2she"
                                " explains sadly.\n"));
      } else if (chan_a->charm < 100) {
        prf(
            colour_to_ansi_buf1("  \"I...I can't say yes.  Ask me another time,"
                                " please.\" `2she begs.\n"));
      }
      /* the last refusal, then the log entry and back to the bar */
      prfmsg(VIO7B);
      sprintf(text,
              "  `r4  `r0  `#Violet `2has `4REFUSED`2 to marry `5%s`2!"
              "  `r4  `r0\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
    /* she accepts: gold for the player, the wedding is logged */
    barmaid_mate = curplr->acct;
    prf(colour_to_ansi_buf1(
        "  `#\"Yes!  Yes I WILL marry you!\" `2she laughs!\n\n"));
    /* a reward of 1000 experience for each level, up to the limit */
    if (chan_a->experience < 2000000000L) {
      chan_a->experience += chan_a->level * 1000;
    }
    strcpy(text, format_with_commas(chan_a->level * 1000));
    prfmsg(VIO7G, text);
    /* mark the player as married (spouse field -3) */
    chan_a->spouse = -3;
    sprintf(text,
            "  `r4  `r0  `#Violet `2has `0MARRIED `0%s`2!!!!!!!  `r4"
            "  `r0\n",
            curplr->name);
    append_to_lognow_file(text);
    sprintf(text,
            "  `2She `4QUITS `2her job at the bar to the towns dismay!\n");
    append_to_lognow_file(text);
    log_separator_line();
#ifdef GCWINNT
    goto back_to_bar; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_bar). */
#else
    goto back_to_bar;
#endif
  }
  /* N: never mind, back to the bar */
  else if (buf9c12[0] == 'N') {
    prf(colour_to_ansi_buf1(
        "\n\n  `2You decide to try later - she looks pretty busy.\n"));
    usrptr->substt = 207;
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
The bard's flirt menu, shown while the player stands at the bar
(substate 0x155); it is the male twin of the barmaid's menu at 3:355F.
The first call of a flirt shows the menu (the bard's flirt menu message);
the keys are W (wink), F (flutter the eyelashes), D (drop a hanky),
A (ask him for a drink), K (kiss him), C (seduce him upstairs), M (marry
him) and N (never mind). A key shows its text (the flirt text messages),
flags the next screen and
stores 0x29 to 0x2F in the player record at +0x27B; the next call of
the function then answers that flirt. W, F, D, A and K compare the
figure at +0x79 of the channel record with 0, 1, 3, 7 and 15: above it
he is pleased and the player gets the level times 5, 10, 20, 30 or 40
as experience; below it he is not, and F, D, A and K cost hit points
(the level times 1, 3, 5 or 10) while W costs nothing. The figure at
+0x7D is then set to 5. C is refused in kid mode and while he is
married (bard_mate holds the account of the other party, -1 for
none). It needs a figure above 31 and then picks one of three outcomes
with rand: two refusals, or experience (the level times 50), one more
at +0xA6 and a line in the log; below that he is rude to her and a
line is logged (+0x48 is set to 1). M is refused for a player who is
already married (+0xD0 above -1) or when he is, else the answer depends
on the figure: below 100 one of six refusals (logged), otherwise he
accepts: the player's account number is kept in bard_mate, the gold
(long at +0x9E, while it is below 2,000,000,000) grows by the level
times 1000, +0xD0 becomes -2 and the wedding is logged. Every answer
ends back at the bar menu (substate 0x16E) with the state at +0x27B
cleared. The men's lines are written for a female player: the texts
about the other party speak of him. Returns 1.
*/
#else
/*
The bard's flirt menu, shown while the player stands at the bar
(substate 0x155); it is the male twin of the barmaid's menu at 3:355F.
The first call of a flirt shows the menu (the bard's flirt menu message);
the keys are W (wink), F (flutter the eyelashes), D (drop a hanky),
A (ask him for a drink), K (kiss him), C (seduce him upstairs), M (marry
him) and N (never mind). A key shows its text (the flirt text messages),
flags the next screen and
stores 0x29 to 0x2F in the player record at +0x27B; the next call of
the function then answers that flirt. W, F, D, A and K compare the
figure at +0x79 of the channel record with 0, 1, 3, 7 and 15: above it
he is pleased and the player gets the level times 5, 10, 20, 30 or 40
as experience; below it he is not, and F, D, A and K cost hit points
(the level times 1, 3, 5 or 10) while W costs nothing. The figure at
+0x7D is then set to 5. C is refused in kid mode and while he is
married (bard_mate holds the account of the other party, -1 for
none). It needs a figure above 31 and then picks one of three outcomes
with rand: two refusals, or experience (the level times 50), one more
at +0xA6 and a line in the log; below that he is rude to her and a
line is logged (+0x48 is set to 1). M is refused for a player who is
already married (+0xD0 above -1) or when he is, else the answer depends
on the figure: below 100 one of six refusals (logged), otherwise he
accepts: the player's account number is kept in bard_mate, the gold
(long at +0x9E, while it is below 2,000,000,000) grows by the level
times 1000, +0xD0 becomes -2 and the wedding is logged. Every answer
ends back at the bar menu (substate 0x16E) with the state at +0x27B
cleared. The men's lines are written for a female player: the texts
about the other party speak of him. Returns 1.
*/
#endif
/* The bard's flirt menu, shown while the player stands at the bar (substate
 * 0x155). */
int bard_flirt_menu(void) /* bard's flirt menu (state 0x155)      */
{
  int pick;       /* which of three outcomes       */
  char text[200]; /* log line, message argument    */

  /* the state of the flirt menu */
  usrptr->substt = 341;
  set_menu_keys_for_state();
  /* a flirt is under way: go to the answer for it */
  if (curplr->state == 41) {
#ifdef GCWINNT
    goto wink_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (wink_result). */
#else
    goto wink_result;
#endif
  }
  if (curplr->state == 42) {
#ifdef GCWINNT
    goto flutter_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (flutter_result). */
#else
    goto flutter_result;
#endif
  }
  if (curplr->state == 43) {
#ifdef GCWINNT
    goto hanky_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (hanky_result). */
#else
    goto hanky_result;
#endif
  }
  /* the state number says which flirt is being answered */
  if (curplr->state == 44) {
#ifdef GCWINNT
    goto drink_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (drink_result). */
#else
    goto drink_result;
#endif
  }
  if (curplr->state == 45) {
#ifdef GCWINNT
    goto kiss_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (kiss_result). */
#else
    goto kiss_result;
#endif
  }
  if (curplr->state == 46) {
#ifdef GCWINNT
    goto upstairs_result; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (upstairs_result). */
#else
    goto upstairs_result;
#endif
  }
  if (curplr->state == 47) {
#ifdef GCWINNT
    goto proposal_answer; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (proposal_answer). */
#else
    goto proposal_answer;
#endif
  }
  /* the menu is shown once, when it has been flagged */
  if (curplr->draw_screen == 1) {
    prfmsg(SETH);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

#else
  clear_state:
#endif
    curplr->state = 0;
    return (1);
  }
  /* W: wink at him */
  else if (buf9c12[0] == 'W') {
#ifdef GCWINNT
    do {
      prf("\n");
      /* the wink itself; the answer comes next */
      prfmsg(SETH1);
      curplr->pause_due = 1;
      curplr->state = 41;
      return (1);
    wink_result:
      /* the answer to the wink: good news needs a figure above 0 */
      if (chan_a->charm <= 0) {
        break;
      }
      prfmsg(SETH1G);
      award_experience(chan_a->level * 5);
    result_done:
      /* flirted today, back to the bar */
      chan_a->flirted = 5;
    back_to_bar:
      usrptr->substt = 366;
      set_menu_keys_for_state();
      curplr->pause_due = 1;
      /* the state is cleared where the menu was shown */
      curplr->state = 0;
      return 1;
      /* the wink fails: a message, no loss */

    } while (0);

#else
    prf("\n");
    /* the wink itself; the answer comes next */
    prfmsg(SETH1);
    curplr->pause_due = 1;
    curplr->state = 41;
    return (1);
  wink_result:
    /* the answer to the wink: good news needs a figure above 0 */
    if (chan_a->charm <= 0) {
      goto wink_failed;
    }
    prfmsg(SETH1G);
    award_experience(chan_a->level * 5);
  result_done:
    /* flirted today, back to the bar */
    chan_a->flirted = 5;
  back_to_bar:
    usrptr->substt = 366;
    set_menu_keys_for_state();
    curplr->pause_due = 1;
    /* the state is cleared where the menu was shown */
    goto clear_state;
  /* the wink fails: a message, no loss */
  wink_failed:
#endif
    prfmsg(SETH1B);
#ifdef GCWINNT
    goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
    goto result_done;
#endif
  }
  /* F: flutter the eyelashes */
  else if (buf9c12[0] == 'F') {
    prf("\n");
    prfmsg(SETH2);
    curplr->pause_due = 1;
    curplr->state = 42;
    return (1);
  flutter_result:
    /* the answer to the eyelashes: the figure decides */
    if (chan_a->charm > 1) {
      prfmsg(SETH2G);
      award_experience(chan_a->level * 10);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(SETH2B);
      lose_hit_points(chan_a->level);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* D: drop a hanky */
  else if (buf9c12[0] == 'D') {
    prf("\n");
    prfmsg(SETH3);
    curplr->pause_due = 1;
    curplr->state = 43;
    return (1);
  hanky_result:
    /* the answer to the hanky: the figure decides */
    if (chan_a->charm > 3) {
      prfmsg(SETH3G);
      award_experience(chan_a->level * 20);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(SETH3B);
      lose_hit_points(chan_a->level * 3);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* A: ask him for a drink */
  else if (buf9c12[0] == 'A') {
    prf("\n");
    prfmsg(SETH4);
    curplr->pause_due = 1;
    curplr->state = 44;
    return (1);
  drink_result:
    /* the answer to the drink: the figure decides */
    if (chan_a->charm > 7) {
      prfmsg(SETH4G);
      award_experience(chan_a->level * 30);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(SETH4B);
      lose_hit_points(chan_a->level * 5);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* K: kiss him */
  else if (buf9c12[0] == 'K') {
    prf("\n");
    prfmsg(SETH5);
    curplr->pause_due = 1;
    curplr->state = 45;
    return (1);
  kiss_result:
    /* the answer to the kiss: the figure decides */
    if (chan_a->charm > 15) {
      prfmsg(SETH5G);
      award_experience(chan_a->level * 40);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      prfmsg(SETH5B);
      lose_hit_points(chan_a->level * 10);
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* C: seduce him (not in kid mode) */
  else if (buf9c12[0] == 'C') {
    if (user_is_kid()) {
      prf(colour_to_ansi_buf1(
          "\n\n  `4Kidmode Alert: `0Your momma wouldn't approve of"
          " that option!\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* he is married: she is told so and the menu comes back */
    if (bard_mate > -1) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2What?!?!  Seth is married!  You would sooner die"
          " than\n"));
      prf(colour_to_ansi_buf1("  become the 'other woman'!\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    prf("\n");
    prfmsg(SETH6);
    curplr->pause_due = 1;
    curplr->state = 46;
    return (1);
  upstairs_result:
    if (chan_a->charm > 31) {
      /* one of three outcomes */
#ifdef GCWINNT
      pick = random(3) + 1;
#else
      pick = (int)(rand() * 3L / 32768L) + 1;
#endif
      if (pick == 1) {
#ifdef GCWINNT
        if (random(2) + 1 == 1) {
#else
        if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
          prf(colour_to_ansi_buf1("  `2He tells you he has a headache!\n"));
          prf(colour_to_ansi_buf1("\n  `2You are very disappointed.\n"));
        } else {
          prf(
              colour_to_ansi_buf1("  `2He tells you he is just not in the"
                                  " mood!\n"));
          prf(colour_to_ansi_buf1("\n  `2You storm away in a huff!\n"));
        }
      }
      /* the second outcome: again a toss between two texts */
      if (pick == 2) {
#ifdef GCWINNT
        if (random(2) + 1 == 1) {
#else
        if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
          prf(
              colour_to_ansi_buf1("  `2He tells you he is just too exhausted"
                                  " from last night!\n"));
          prf(
              colour_to_ansi_buf1("\n  `2You saunter around the bar"
                                  " disappointed.\n"));
        } else {
          prf(
              colour_to_ansi_buf1("  `2He tells you his hands are too sore -"
                                  " from strummin'!\n"));
          prf(
              colour_to_ansi_buf1("\n  `2You saunter around to the bar -"
                                  " wondering if he's been faithful!?\n"));
        }
      }
      /* he says yes: experience, one more night, a log line (the log
         format has a stray %S before the name: sic) */
      if (pick == 3) {
        prfmsg(SETH6G);
        award_experience(chan_a->level * 50);
        chan_a->romance_count = chan_a->romance_count + 1;
        sprintf(text, "`0  %s `2got laid by `%Seth Able`2!\n", curplr->name);
        append_to_lognow_file(text);
        log_separator_line();
      }
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    } else {
      /* too little charm: he is rude, and it is logged */
      prfmsg(SETH6B);
      chan_a->hit_points = 1;
      sprintf(text, "  `5%s `2was called a whore by `%Seth Able`2!\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
  }
  /* M: marry him */
  else if (buf9c12[0] == 'M') {
    /* she is already married */
    if (chan_a->spouse > -1) {
      prfmsg(SETHMAD);
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* he is married */
    if (bard_mate > -1) {
      prfmsg(SETHMAR);
      show_prompt_with_figures(usrnum);
      return (1);
    }
    prf("\n");
    prfmsg(SETH7);
    curplr->pause_due = 1;
    curplr->state = 47;
    return (1);
  proposal_answer:
    /* the refusal depends on the figure */
    if (chan_a->charm < 100) {
      if (chan_a->charm < 5) {
        prf(colour_to_ansi_buf1("  `0\"%s`0!  I will not consider it!\"\n"),
            colour_to_ansi_buf2(curplr->name));
      }
      /* the higher the looks score, the kinder the refusal */
      else if (chan_a->charm < 20) {
        prf(colour_to_ansi_buf1("  `0\"%s`0... We are just not right for"
                                " eachother.  We are\n"),
            colour_to_ansi_buf2(curplr->name));
        prf(
            colour_to_ansi_buf1("  So different - and in this case, opposites"
                                " DON'T attract.\"\n"));
      } else if (chan_a->charm < 50) {
        prf(colour_to_ansi_buf1("  `0\"%s`0... I cannot say yes.  I do find you"
                                " attractive,\n"),
            colour_to_ansi_buf2(curplr->name));
        prf(
            colour_to_ansi_buf1("  but my life is here, serving the people."
                                "  Please don't.\"\n"));
      } else if (chan_a->charm < 80) {
        /* (sic) the %s of the next two refusals gets no name */
        prf(
            colour_to_ansi_buf1("  `0\"%s`0, I do love you - you are one of the"
                                " most\n"));
        prf(colour_to_ansi_buf1(
            "  wonderful women in the realm!  I still cannot"
            " say yes.\"\n"));
      } else if (chan_a->charm < 90) {
        prf(
            colour_to_ansi_buf1("  `0\"%s`0, you are truly a thing of beauty."
                                "  Please have\n"));
        prf(colour_to_ansi_buf1(
            "  mercy on me and do not hate me when I tell you"
            " I cannot.\"\n"));
      } else if (chan_a->charm < 100) {
        prf(
            colour_to_ansi_buf1("  \"I...I can't say yes.  Ask me another time,"
                                " please.\" `2he begs.\n"));
      }
      /* the last refusal, then the log entry */
      prfmsg(SETH7B);
      sprintf(text,
              "  `r4  `r0  `0Seth Able `2has `4REFUSED`2 to marry"
              " `5%s`2!  `r4  `r0\n",
              curplr->name);
      append_to_lognow_file(text);
      log_separator_line();
#ifdef GCWINNT
      goto result_done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (result_done). */
#else
      goto result_done;
#endif
    }
    /* he accepts: gold for the player, the wedding is logged */
    bard_mate = curplr->acct;
    prf(colour_to_ansi_buf1(
        "  `%\"Yes!  Yes I WILL marry you!\" `2he laughs!\n\n"));
    if (chan_a->experience < 2000000000L) {
      chan_a->experience += chan_a->level * 1000;
    }
    strcpy(text, format_with_commas(chan_a->level * 1000));
    prfmsg(SETH7G, text);
    /* (sic) the account is stored a second time */
    bard_mate = curplr->acct;
    chan_a->spouse = -2;
    sprintf(text,
            "  `r4  `r0  `0Seth Able `2has `0MARRIED `0%s`2!!!!!!!"
            "  `r4  `r0\n",
            curplr->name);
    append_to_lognow_file(text);
    log_separator_line();
#ifdef GCWINNT
    goto back_to_bar; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_bar). */
#else
    goto back_to_bar;
#endif
  }
  /* N: never mind, back to the bar */
  else if (buf9c12[0] == 'N') {
    prf(colour_to_ansi_buf1(
        "\n\n  `2He looks tired.  So tired.  Maybe you'll come back"
        " later.\n"));
    usrptr->substt = 366;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  return (1);
}

#ifdef GCWINNT
/*
Asks for a new game name (substate 0x98). The first call (the flag at
+0x3BA is set) shows the prompt for the name, clears the flag, turns
the echo back on, empties the name buffers and the hot keys of the
player record and arranges the next screen. The next call reads the
typed line: it is run through the text filter picked by the
configuration word at +0x16C, stripped of colour codes and trimmed. An
empty line cancels the change (the player keeps the old name and
returns to the talk state 0x8F). A name that is forbidden, longer than
19 characters or, once stripped, shorter than 3 characters is
answered with the matching message. A name that equals the stripped
name of any account of the list is answered as taken. Otherwise the
name is copied into the player record, the flag is set again and the
confirmation question follows. Returns 1, or the result of that
question.
*/
#else
/*
Asks for a new game name (substate 0x98). The first call (the flag at
+0x3BA is set) shows the prompt for the name, clears the flag, turns
the echo back on, empties the name buffers and the hot keys of the
player record and arranges the next screen. The next call reads the
typed line: it is run through the text filter picked by the
configuration word at +0x16C, stripped of colour codes and trimmed. An
empty line cancels the change (the player keeps the old name and
returns to the talk state 0x8F). A name that is forbidden, longer than
19 characters or, once stripped, shorter than 3 characters is
answered with the matching message. A name that equals the stripped
name of any account of the list is answered as taken. Otherwise the
name is copied into the player record, the flag is set again and the
confirmation question follows. Returns 1, or the result of that
question.
*/
#endif
/* Ask for a new game name (substate 0x98). */
int ask_new_game_name(void) /* ask for a new game name (state 0x98) */
{
  int i;           /* account being compared        */
  char name[100];  /* the typed name, stripped      */
  char entry[100]; /* an account's name, stripped   */
  char typed[100]; /* the typed name again          */

  usrptr->substt = 152;
  set_menu_keys_for_state();
  /* first call: the question for the name */
  if (curplr->draw_screen == 1) {
    prfmsg(TALKNAME);
    prfmsg(GETNAM);
    curplr->draw_screen = 0;
    echon();
    curplr->input_mode = 2;
    curplr->typed_text[0] = 0;
    curplr->menu_keys[0] = 0;
    curplr->prompt_msg = GETNAM;
    btumil(usrnum, 19);
    return (1);
  } else {
    /* read the typed line and filter it */
    rstrin();
    if (lordcfg.swear_public != 0) {
      filter_rude_words(input);
    } else {
      clean_player_text(input);
    }
    depad(input);
    strcpy(name, strip_color_codes(input));
    depad(name);
    /* nothing typed: the name stays */
    if (strlen(name) < 1) {
      prf(colour_to_ansi_buf1(
          "\n\n  `5\"Fine!  Keep your silly little name!\"\n"));
      btumil(usrnum, 300);
      usrptr->substt = 143;
      set_menu_keys_for_state();
      curplr->input_mode = 1;
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* a name that is refused, too long (over 19) or too short */
    if (is_forbidden_game_name()) {
      prfmsg(GETNAM);
      return (1);
    }
    if (strlen(input) > 19) {
      prfmsg(TOOLONG, input);
      prfmsg(GETNAM);
      return (1);
    }
    if (strlen(strip_color_codes(input)) < 3) {
      prfmsg(TOSHORT);
      prfmsg(GETNAM);
      return (1);
    }
    /* is the name taken by another account? */
    for (i = 0; i <= last_acct; i++) {
      strcpy(entry, strip_color_codes(lordlist[i].name));
      strcpy(typed, strip_color_codes(input));
      if (sameas(entry, typed)) {
        prfmsg(ALREADY, colour_to_ansi_buf1(input));
        prfmsg(GETNAM);
        return (1);
      }
    }
    /* a good name: keep it and ask for confirmation */
    strcpy(curplr->typed_text, input);
    curplr->draw_screen = 1;
    return (confirm_name_change());
  }
}

#ifdef GCWINNT
/*
Pays for the new game name (substate 0x96). The first call (the flag
at +0x3BA is set) shows what the change costs: the level times 500
gold, with the player's current name, and asks for confirmation. Y
takes the gold from the purse (long at +0x6D) when it is enough and
goes on to ask for the new name, otherwise a message tells the player
he is too poor; N keeps the name. Both of those go back to the talk
state 0x8F. Any other key is ignored. Returns 1, or the result of the
name question.
*/
#else
/*
Pays for the new game name (substate 0x96). The first call (the flag
at +0x3BA is set) shows what the change costs: the level times 500
gold, with the player's current name, and asks for confirmation. Y
takes the gold from the purse (long at +0x6D) when it is enough and
goes on to ask for the new name, otherwise a message tells the player
he is too poor; N keeps the name. Both of those go back to the talk
state 0x8F. Any other key is ignored. Returns 1, or the result of the
name question.
*/
#endif
/* Pays for the new game name (substate 0x96). */
int pay_for_name_change(void) /* pay for a new game name (state 0x96) */
{
  char text[200]; /* the current name             */
  char cost[20];  /* the price with commas        */

  usrptr->substt = 150;
  set_menu_keys_for_state();
  /* first call: the price and the question */
  if (curplr->draw_screen == 1) {
    strcpy(text, colour_to_ansi_buf1(curplr->name));
    prf(colour_to_ansi_buf1(
            "\n\n  `5\"Ya wanna change your name, eh?  Yeah - %s`5 does "),
        text);
    strcpy(cost, format_with_commas(chan_a->level * 500));
    prf(colour_to_ansi_buf1(
            "\n  sound kinda stupid.. It'll cost `#%s`5.  Deal?`5\"\n"),
        cost);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    if (buf9c12[0] == 'Y') {
      /* too poor: a sneer */
#ifdef GCWINNT
      if (chan_a->gold < (long)(chan_a->level * 500)) {
#else
      if ((long)(chan_a->level * 500) > chan_a->gold) {
#endif
        prf(colour_to_ansi_buf1(
            "\n\n  `5\"Why not change your name to 'i'm a broke"
            " freak', moron!\"\n"));
#ifdef GCWINNT
        goto done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (done). */
#endif
      } else {
        /* pay and ask for the new name */
        chan_a->gold = chan_a->gold - chan_a->level * 500;
        curplr->draw_screen = 1;
        return (ask_new_game_name());
      }
#ifdef GCWINNT
    } else if (buf9c12[0] == 'N') {
      /* N keeps the existing name. */
#else
    } else {
      /* only N is accepted here, any other key is ignored */
      if (buf9c12[0] != 'N') {
        return (1);
      }
#endif
      prf(colour_to_ansi_buf1(
          "\n\n  `5\"Fine!  Keep your silly little name!\"\n"));
      btumil(usrnum, 300);
#ifdef GCWINNT
    done:
      usrptr->substt = 143;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      return 1;
#endif
    }
#ifndef GCWINNT
    usrptr->substt = 143;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
Announces an action of the current player to everybody in the jabber room
(state 0xC3). The text is a format with one %s that receives "his" when
the sex byte at +0xA2 of the channel record is 0 (male) and "her" when it
is 5 (female); any other value leaves the pronoun unset. The line is put
in front of the player's colour-coded name, wrapped in colour 7 when the
byte at +0x9A is 5 and in colour 0 otherwise (the callers' texts for 5
speak of a transparent form), and
sent to every player in state 0xC3 (the jabber room) who has a real name
(more than two characters without colour codes). The message is JABACTD
when the byte at +0x9A is 5, JABACT when the sex byte is 0 and JABACTF
otherwise. The kernel's current-user variables are restored at the end.
Called by the code that puts a player into the room, with the arrival
line.
*/
/* Announces an action of the current player to everybody in the jabber room
 * (state 0xC3). */
void announce_jabber_arrival(           /* action line for the jabber room      */
                             char *fmt) /*   the words, with one %s */
#else
/*
Announces an action of the current player to everybody in the jabber room
(state 0xC3). The text is a format with one %s that receives "his" when
the sex byte at +0xA2 of the channel record is 0 (male) and "her" when it
is 5 (female); any other value leaves the pronoun unset. The line is put
in front of the player's colour-coded name, wrapped in colour 7 when the
byte at +0x9A is 5 and in colour 0 otherwise (the callers' texts for 5
speak of a transparent form), and
sent to every player in state 0xC3 (the jabber room) who has a real name
(more than two characters without colour codes). The message is JABACTD
when the byte at +0x9A is 5, JABACT when the sex byte is 0 and JABACTF
otherwise. The kernel's current-user variables are restored at the end.
Called by the code that puts a player into the room, with the arrival
line.
*/
/* Announces an action of the current player to everybody in the jabber room
 * (state 0xC3). */
void announce_jabber_arrival(/* action line for the jabber room      */
                             char* fmt) /*   the words, with one %s */
#endif
{
  char pron[6];   /* "his" or "her"                */
  char name[100]; /* colour-coded name of the player */
  char line[400]; /* the action line               */
  char full[400]; /* the line with its colour      */

  /* the pronoun for the player's sex */
  if (chan_a->sex == 0) {
    strcpy(pron, "his");
  }
  if (chan_a->sex == 5) {
    strcpy(pron, "her");
  }
  /* build the line, in the colour that goes with the sex */
  sprintf(line, colour_to_ansi_buf1(fmt), pron);
  if (chan_a->dead == 5) {
    sprintf(full, colour_to_ansi_buf1("`7%s"), line);
  } else {
    sprintf(full, colour_to_ansi_buf1("`0%s"), line);
  }
  strcpy(line, full);
  strcpy(name, colour_to_ansi_buf1(curplr->name));
  /* tell every player who is listening in the town square */
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    if (strlen(strip_color_codes(othplr->name)) > 2 && othplr->state == 0xC3) {
      /* the message depends on the form and the sex of the arriving
         player */
      if (chan_a->dead == 5) {
        prfmsg(JABACTD, name, line);
      } else if (chan_a->sex == 0) {
        prfmsg(JABACT, name, line);
      } else {
        prfmsg(JABACTF, name, line);
      }
      outprf(othusn);
      clrprf();
    }
  }
  select_current_user();
}

#ifdef GCWINNT
/*
Asks a new player whether he or she is male or female (message GETSEX,
state 0x28) and answers the choice. The first call (the flag at +0x3BA is
1) shows the question, clears the flag, sets the flag at +0x3BC, makes M
and F the hot keys, and returns 1. The next call gets the key in the
input buffer: M stores 0 and F stores 5 as the sex at +0xA2 of the
channel record, moves on to state 0x29 and shows one of five random
remarks (a different set for a man and for a woman). Any other key
returns 1 at once. After M or F the function at 3:8965 runs and its
result is the return value.
*/
#else
/*
Asks a new player whether he or she is male or female (message GETSEX,
state 0x28) and answers the choice. The first call (the flag at +0x3BA is
1) shows the question, clears the flag, sets the flag at +0x3BC, makes M
and F the hot keys, and returns 1. The next call gets the key in the
input buffer: M stores 0 and F stores 5 as the sex at +0xA2 of the
channel record, moves on to state 0x29 and shows one of five random
remarks (a different set for a man and for a woman). Any other key
returns 1 at once. After M or F the function at 3:8965 runs and its
result is the return value.
*/
#endif
/* Ask a new player whether he or she is male or female (message GETSEX,
 * state 0x28) and answers the choice. */
int ask_player_sex(void) /* sex question for a new player        */
{
  int pick;       /* which of five remarks         */
  char name[200]; /* the player's name with colour */

  /* the first call: put the question and offer M and F */
  if (curplr->draw_screen == 1) {
    prfmsg(GETSEX);
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "MF");
    curplr->prompt_msg = 40;
    return (1);
  }
  /* the answer: M for a man (the sex byte at +0xA2 is 0) */
  if (buf9c12[0] == 'M') {
    chan_a->sex = 0;
    curplr->draw_screen = 1;
    usrptr->substt = 41;
    /* a random remark, one to five */
#ifdef GCWINNT
    pick = random(5) + 1;
#else
    pick = (int)(rand() * 5L / 32768L) + 1;
#endif
    prf(colour_to_ansi_buf1("\n\n`0  "));
    strcpy(name, colour_to_ansi_buf1(curplr->name));
    if (pick == 1) {
      prf(colour_to_ansi_buf1("With a name like`% %s`0, no one is"
                              " going to believe it."),
          name);
    }
    if (pick == 2) {
      prf(
          colour_to_ansi_buf1("ALL RIGHT!!  A member of the more"
                              " ADVANCED sex.  You had better win."));
    }
    if (pick == 3) {
      prf(
          colour_to_ansi_buf1("Good.  Men rule this earth.  We own"
                              " and run EVERYTHING."));
    }
    /* remarks 4 and 5 */
    if (pick == 4) {
      prf(
          colour_to_ansi_buf1("Then don't be wearing any dresses,"
                              " eh."));
    }
    if (pick == 5) {
      prf(
          colour_to_ansi_buf1("Very good.  If a woman ever beats"
                              " you in battle, go into exile."));
    }
    return (choose_childhood_class());
  }
  /* F for a woman (the sex byte at +0xA2 is 5) */
  if (buf9c12[0] == 'F') {
    chan_a->sex = 5;
    curplr->draw_screen = 1;
    usrptr->substt = 41;
    /* a random remark, one to five */
#ifdef GCWINNT
    pick = random(5) + 1;
#else
    pick = (int)(rand() * 5L / 32768L) + 1;
#endif
    prf(colour_to_ansi_buf1("\n\n`0  "));
    if (pick == 1) {
      prf(
          colour_to_ansi_buf1("Good.  Teach those men they do NOT"
                              " rule the world."));
    }
    if (pick == 2) {
      prf(
          colour_to_ansi_buf1("ALL RIGHT!!  A member of the more"
                              " ADVANCED sex.  You had better win."));
    }
    if (pick == 3) {
      prf(
          colour_to_ansi_buf1("Excellent.  Taunt the men, tease"
                              " them, and break their hearts!"));
    }
    if (pick == 4) {
      prf(
          colour_to_ansi_buf1("Be warned, you are going to have to"
                              " fight, kill and maim here."));
    }
    if (pick == 5) {
      prf(
          colour_to_ansi_buf1("Good.  There are way too many men is"
                              " this land.."));
    }
    return (choose_childhood_class());
  }
  return (1);
}

#ifdef GCWINNT
/*
The inn: the player has picked a sleeping warrior to attack (state 0x9C)
and is asked to confirm. The first call (the flag at +0x3BA is 1) shows
the prompt. Y checks that the target is neither a player nor the partner
of a player who is online (then the target "went downstairs" and the
player is sent back to the inn's menu, state 0x9A); otherwise the
target's name, fighting figures and weapon are copied into the player
record (+0x3BE to +0x4AE, state +0x27B becomes 0x4B), the fight is
announced (FIGHT), the player moves on to state 0xEE and uses up one of
the day's player fights (+0x6B). The target is awake and hits first when
his level is above the attacker's, or equal and a coin comes up 1; the
attacker's skill lets him creep in otherwise. N backs out to the inn
menu. Returns 1, or the result of the fight routines.
*/
#else
/*
The inn: the player has picked a sleeping warrior to attack (state 0x9C)
and is asked to confirm. The first call (the flag at +0x3BA is 1) shows
the prompt. Y checks that the target is neither a player nor the partner
of a player who is online (then the target "went downstairs" and the
player is sent back to the inn's menu, state 0x9A); otherwise the
target's name, fighting figures and weapon are copied into the player
record (+0x3BE to +0x4AE, state +0x27B becomes 0x4B), the fight is
announced (FIGHT), the player moves on to state 0xEE and uses up one of
the day's player fights (+0x6B). The target is awake and hits first when
his level is above the attacker's, or equal and a coin comes up 1; the
attacker's skill lets him creep in otherwise. N backs out to the inn
menu. Returns 1, or the result of the fight routines.
*/
#endif
/* The inn: the player has picked a sleeping warrior to attack (state 0x9C)
 * and is asked to confirm. */
int confirm_inn_attack(void) /* confirm an attack at the inn         */
{
  char pron[10]; /* "he" or "she", never used     */

  /* the state of the confirmation */
  usrptr->substt = 156;
  set_menu_keys_for_state();
  /* the first call: put the prompt */
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* Y: go through with the attack */
  if (buf9c12[0] == 'Y') {
    /* the target is up and about: he went downstairs */
#ifdef GCWINNT
    if (find_player_by_account(curplr->acct_b)) {
#else
    if (find_player_by_account(curplr->acct_b) ||
        find_player_by_partner(curplr->acct_b)) {
#endif
      prf(colour_to_ansi_buf1(
              "\n\n  `0%s`2 went downstairs while you were thinking"
              " about attacking!\n"),
          colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
#ifdef GCWINNT
      goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
    } else if (find_player_by_partner(curplr->acct_b)) {
      prf(colour_to_ansi_buf1(
              "\n\n  `0%s`2 went downstairs while you were thinking"
              " about attacking!\n"),
          colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
      goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
#else
      goto back_to_inn;
#endif
    }
    /* take the target's name, figures and weapon for the fight */
    curplr->in_fight = 1;
    pascal_to_c_string(curplr->foe_name, chan_b->name_len, chan_b->name);
    pascal_to_c_string(curplr->foe_attack, chan_b->weapon_len, chan_b->weapon);
    curplr->foe_strength = chan_b->strength;
    curplr->foe_gold = chan_b->gold;
    curplr->foe_exp = chan_b->experience;
    curplr->foe_hp = chan_b->max_hit_points;
    curplr->foe_defense = chan_b->defense;
    curplr->state = 75;
    prfmsg(FIGHT, colour_to_ansi_buf1(curplr->foe_name));
    usrptr->substt = 238;
    curplr->draw_screen = 1;
    flush_output(usrnum);
    /* one player fight used up */
    chan_a->player_fights--;
    if (chan_b->sex == 0) {
      strcpy(pron, "he");
    } else {
      strcpy(pron, "she");
    }
    /* is he awake?  higher level always, equal level on a coin */
    if (chan_b->level > chan_a->level ||
#ifdef GCWINNT
        (chan_b->level >= chan_a->level && random(2) == 1)) {
#else
        (chan_b->level >= chan_a->level && (int)(rand() * 2L / 0x8000L) == 1)) {
#endif
      prf(colour_to_ansi_buf1("  `0%s `2was only pretending to"
                              " sleep!\r\r"),
          colour_to_ansi_buf2(curplr->foe_name));
      monster_hits_back();
      if (chan_a->hit_points < 1) {
        return (resolve_fight_outcome());
      }
    } else {
      prf(
          colour_to_ansi_buf1("  `2Your skill allows you to creep"
                              " in quietly...\r\r"));
    }
    return (fight_round_key_command());
  }
  /* N: sneak out again */
  if (buf9c12[0] == 'N') {
    prf(colour_to_ansi_buf1("\n\n  `2You sneak out of the room, shivering.\n"));
  back_to_inn:
    usrptr->substt = 154;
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
Deletes a file if it exists. The path is a far string.
*/
void delete_file_if_present(            /* delete a file if it is there         */
                            char *path) /*   the file name */
#else
/*
Deletes a file if it exists. The path is a far string.
*/
void delete_file_if_present(/* delete a file if it is there         */
                            char* path) /*   the file name */
#endif
{
  if (file_exists(path)) {
    unlink(path);
  }
}

#ifdef GCWINNT
/*
The sysop configuration editor (state 0xFF). The editor keeps its step in
the flag at +0x3BC of the player record and the option the sysop picked
in the byte at +0x3B9. Step 1 is the menu: Q or X leaves the editor (to
the function at 4:6F74), R asks whether to reset the game, S toggles the
flag at +0x180 of the configuration record, and anything else is an
option letter that is kept at +0x3B9 while the editor asks (NUMINPUT) for
its value. Step 2 takes that value (an empty answer keeps the old one).
Options B, A, C, D, E, N, O and L store a number into the configuration
record (the days played, limits and so on), G a number held to 400 at
most, H another number, M a text, and I the registration code: the number
typed is stored in the record at +0x1E and passed to
check_activation_code, the screen for a registered game follows when it
is right, and "That registration code is invalid" when it is not (the
number is kept either way, and the configuration is saved at once). The
reset question (state 0x1C2) wants the word RESET and then deletes
PLAYER.DAT, BAR.TXT, LOGNOW.TXT, LOGOLD.TXT and CLOAK.TXT, writes the
first lines of a new daily log, sets the days played to 1, saves the
configuration and reloads the player file; anything else prints "Option
aborted". Returns 1, or what the editor's nested calls return.
*/
#else
/*
The sysop configuration editor (state 0xFF). The editor keeps its step in
the flag at +0x3BC of the player record and the option the sysop picked
in the byte at +0x3B9. Step 1 is the menu: Q or X leaves the editor (to
the function at 4:6F74), R asks whether to reset the game, S toggles the
flag at +0x180 of the configuration record, and anything else is an
option letter that is kept at +0x3B9 while the editor asks (NUMINPUT) for
its value. Step 2 takes that value (an empty answer keeps the old one).
Options B, A, C, D, E, N, O and L store a number into the configuration
record (the days played, limits and so on), G a number held to 400 at
most, H another number, M a text, and I the registration code: the number
typed is stored in the record at +0x1E and passed to
check_activation_code, the screen for a registered game follows when it
is right, and "That registration code is invalid" when it is not (the
number is kept either way, and the configuration is saved at once). The
reset question (state 0x1C2) wants the word RESET and then deletes
PLAYER.DAT, BAR.TXT, LOGNOW.TXT, LOGOLD.TXT and CLOAK.TXT, writes the
first lines of a new daily log, sets the days played to 1, saves the
configuration and reloads the player file; anything else prints "Option
aborted". Returns 1, or what the editor's nested calls return.
*/
#endif
/* The sysop configuration editor (state 0xFF). */
int sysop_config_editor(void) /* sysop configuration editor           */
{
  long val;      /* the number the sysop typed    */
  char path[80]; /* a file to delete              */

  /* the first call: show the editor's menu */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 0xFF;
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    show_prompt_with_figures(usrnum);
    curplr->state = 0;
    return (1);
  }
  /* step 2: the sysop has typed a value */
  if (curplr->input_mode == 2) {
    /* the answer to "reset the game?" */
    if (curplr->state == 450) {
      if (sameas(margv[0], "RESET")) {
        prf(colour_to_ansi_buf1("\n  GAME RESET!\n"));
        /* delete the player file and the daily screens */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
        sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
        delete_file_if_present(path);
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\BAR.TXT", LORD_INSTANCE);
#else
        sprintf(path, "RTSLORD%s\\BAR.TXT", GAME_NO);
#endif
        delete_file_if_present(path);
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
        sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
        delete_file_if_present(path);
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\LOGOLD.TXT", LORD_INSTANCE);
#else
        sprintf(path, "RTSLORD%s\\LOGOLD.TXT", GAME_NO);
#endif
        delete_file_if_present(path);
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\CLOAK.TXT", LORD_INSTANCE);
#else
        sprintf(path, "RTSLORD%s\\CLOAK.TXT", GAME_NO);
#endif
        delete_file_if_present(path);
        /* start a new daily log */
        append_text_to_file("`c  `2The Daily Happenings...\n",
                            "RTSLORD\\LOGNOW.TXT");
        append_text_to_file(
            "`0-=-=-=-=-=-=-=-=-=-=-=-=-=-="
            "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
            "-=-=-=-=-=-=-\n",
            "RTSLORD\\LOGNOW.TXT");
        append_to_lognow_file(
            "`4  New warriors begin drifting into"
            " town...\n");
        /* restart the game at day 1: save the settings and reload
           the players */
        lordcfg.game_days = 1;
        save_config_file();
        load_player_file();
      } else {
        prf(colour_to_ansi_buf1("\n  Option aborted.\n"));
      }
      prfmsg(PAUSE);
      curplr->draw_screen = 1;
      curplr->input_mode = 1;
      return (1);
    }
    /* a value was typed for the chosen option */
    if (strlen(margv[0]) >= 1) {
      if (curplr->editor_key == 'B') {
        val = atol(margv[0]);
        lordcfg.game_days = (int)val;
      }
      /* each key stores the typed number in its own setting */
      if (curplr->editor_key == 'A') {
        val = atol(margv[0]);
        lordcfg.last_maint_day = val;
      }
      if (curplr->editor_key == 'C') {
        val = atol(margv[0]);
        lordcfg.forest_per_day = val;
      }
      if (curplr->editor_key == 'D') {
        val = atol(margv[0]);
        lordcfg.player_per_day = val;
      }
      if (curplr->editor_key == 'E') {
        val = atol(margv[0]);
        lordcfg.inactive_days = val;
      }
      /* G: a number that may not go above 400 */
      if (curplr->editor_key == 'G') {
        val = atol(margv[0]);
        lordcfg.max_players = (int)val;
#ifdef GCWINNT
        if (lordcfg.max_players > 400) {
#else
        if ((int)val > 400) {
#endif
          lordcfg.max_players = 400;
        }
      }
      if (curplr->editor_key == 'H') {
        val = atol(margv[0]);
        lordcfg.ad_days = (int)val;
      }
      if (curplr->editor_key == 'L') {
        val = atol(margv[0]);
        lordcfg.tourney_days = val;
      }
      /* M: a line of text */
      if (curplr->editor_key == 'M') {
        rstrin();
        strcpy(lordcfg.tourney_prize, input);
      }
      if (curplr->editor_key == 'N') {
        val = atol(margv[0]);
        lordcfg.transfers_per_day = val;
      }
      if (curplr->editor_key == 'O') {
        val = atol(margv[0]);
        lordcfg.transfer_limit = val;
      }
      /* I: the registration code */
      if (curplr->editor_key == 'I') {
        val = atol(margv[0]);
        lordcfg.reg_code = val;
        if (check_activation_code(lordcfg.reg_code)) {
          show_game_registered();
        } else {
          prf(
              colour_to_ansi_buf1("\n  `4ERROR:`%  That"
                                  " registration code is invalid.\n"));
        }
        prfmsg(PAUSE);
        curplr->input_mode = 1;
        curplr->draw_screen = 1;
        save_config_file();
        return (1);
      }
    }
    /* an empty answer or a plain option: save and show the menu */
    curplr->input_mode = 1;
    curplr->draw_screen = 1;
    save_config_file();
    return (sysop_config_editor());
  }
  /* step 1: a menu key */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    curplr->draw_screen = 1;
    return (sysop_editor_menu());
  }
  if (buf9c12[0] == 'R') {
    /* ask for the word RESET */
    prf(colour_to_ansi_buf1(
        "\n\n  `2Completely reset the game?  This will delete"
        " EVERYONE and"));
    prf(colour_to_ansi_buf1(
        "\n  start a new game.  Type `0RESET`2 to do it. : `%"));
    curplr->state = 450;
    curplr->input_mode = 2;
    curplr->editor_key = buf9c12[0];
    return (1);
  } else if (buf9c12[0] == 'S') {
    /* S: switch the flag in the record on or off */
    if (lordcfg.busy_out != 0) {
      lordcfg.busy_out = 0;
    } else {
      lordcfg.busy_out = 1;
    }
    show_prompt_with_figures(usrnum);
    return (1);
  } else {
    /* an option letter: ask for its value */
    prfmsg(NUMINPUT);
    curplr->input_mode = 2;
    curplr->editor_key = buf9c12[0];
  }
  return (1);
}

#ifdef GCWINNT
/*
Reads the record of the current player from another channel or from the
file.  The players online are searched (a name of more than two letters
without colour codes and the same account number as the current player's
at +0x277).  If the same player is already on another channel, that
channel's sizeof(struct chan) byte record is copied over this channel's second record
and the player block of that channel is made current.  Otherwise the
record is read from the account's place in PLAYER.DAT (sizeof(struct chan) bytes per
account); a missing file ends the game with a message.  The kernel's
current-user variables are restored before returning.
*/
#else
/*
Reads the record of the current player from another channel or from the
file.  The players online are searched (a name of more than two letters
without colour codes and the same account number as the current player's
at +0x277).  If the same player is already on another channel, that
channel's 0xEC byte record is copied over this channel's second record
and the player block of that channel is made current.  Otherwise the
record is read from the account's place in PLAYER.DAT (0xEC bytes per
account); a missing file ends the game with a message.  The kernel's
current-user variables are restored before returning.
*/
#endif
/* Read the record of the current player from another channel or from the
 * file. */
void read_player_record(void) /* read the player record               */
{
  char path[80]; /* path of PLAYER.DAT            */
#ifdef GCWINNT
  FILE *fp;      /* the player file               */
#else
  FILE* fp;      /* the player file               */
#endif
  long pos;      /* place of the record           */
  long recsz;    /* size of one record            */

  /* point at the current user's records */
  select_current_user();
  /* look for the same player on another channel */
  for (othusn = 0; othusn < nterms; othusn++) {
    othplr = ptrblok(plrblock, othusn);
    oth_chan = chan_base_a + othusn;
    if (strlen(strip_color_codes(othplr->name)) > 2) {
      if (othplr->acct == curplr->acct_b) {
        /* the same player: copy that record to this one */
        chan_b = chan_base_b + usrnum;
        select_current_user();
        oth_chan = chan_base_a + othusn;
#ifdef GCWINNT
        memcpy(chan_b, oth_chan, sizeof(struct chan));
#else
        memcpy(chan_b, oth_chan, 236);
#endif
        select_current_user();
        othplr = ptrblok(plrblock, othusn);
        return;
      }
    }
  }
  /* not online: read the record from PLAYER.DAT */
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\PLAYER.DAT", GAME_NO);
#endif
  if (file_exists(path)) {
    fp = fopen(path, "rb");
#ifdef GCWINNT
    recsz = sizeof(struct chan);
    pos = (long)curplr->acct_b * recsz;
#else
    recsz = 236;
    pos = (long)curplr->acct_b * 236;
#endif
    fseek(fp, pos, 0);
    chan_b = chan_base_b + usrnum;
    fread(chan_b, (unsigned)recsz, 1, fp);
    fclose(fp);
  } else {
    catastro("T-LORD: COULDN'T ACCESS RTSLORD\\PLAYER.DAT FILE.");
  }
  select_current_user();
}

#ifdef GCWINNT
/*
The swear-patrol and word-stripping options of the sysop menu (state
0x100; the SYSOPMO screen).  The editor keeps its step in the flag at
+0x3BC of the player record.  The first call (flag at +0x3BA is 1) shows
the menu.  Step 1 is the menu key: Q or X leaves
(to the function at 4:6F74), A and B switch a flag of the configuration
record (+0x16C, +0x16E) on or off, and any other key is an option
number that is kept at +0x3B9 while the editor asks (NUMINPUT) for a
text.  Step 2 takes that text (an empty answer keeps the old one): the
options 1 to 5 store it, in capitals, as the name in the configuration
record (+0x108, +0x11C, +0x130, +0x144, +0x158), and the menu is shown
again.
*/
#else
/*
The swear-patrol and word-stripping options of the sysop menu (state
0x100; the SYSOPMO screen).  The editor keeps its step in the flag at
+0x3BC of the player record.  The first call (flag at +0x3BA is 1) shows
the menu.  Step 1 is the menu key: Q or X leaves
(to the function at 4:6F74), A and B switch a flag of the configuration
record (+0x16C, +0x16E) on or off, and any other key is an option
number that is kept at +0x3B9 while the editor asks (NUMINPUT) for a
text.  Step 2 takes that text (an empty answer keeps the old one): the
options 1 to 5 store it, in capitals, as the name in the configuration
record (+0x108, +0x11C, +0x130, +0x144, +0x158), and the menu is shown
again.
*/
#endif
/* The swear-patrol and word-stripping options of the sysop menu (state
 * 0x100; the SYSOPMO screen). */
int sysop_swear_editor(void) /* sysop swear options                   */
{
  /* the first call: show the editor's menu */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 256;
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* step 2: the sysop has typed a text */
  if (curplr->input_mode == 2) {
    if (strlen(margv[0]) >= 1) {
      /* option 1: the first name, in capitals */
      if (curplr->editor_key == '1') {
        rstrin();
        strupr(input);
        strcpy(lordcfg.strip_word_1, input);
      }
      /* option 2: the second name, in capitals */
      if (curplr->editor_key == '2') {
        rstrin();
        strupr(input);
        strcpy(lordcfg.strip_word_2, input);
      }
      /* option 3: the third name, in capitals */
      if (curplr->editor_key == '3') {
        rstrin();
        strupr(input);
        strcpy(lordcfg.strip_word_3, input);
      }
      /* option 4: the fourth name, in capitals */
      if (curplr->editor_key == '4') {
        rstrin();
        strupr(input);
        strcpy(lordcfg.strip_word_4, input);
      }
      /* option 5: the fifth name, in capitals */
      if (curplr->editor_key == '5') {
        rstrin();
        strupr(input);
        strcpy(lordcfg.strip_word_5, input);
      }
    }
    /* save and show the menu */
    curplr->input_mode = 1;
    save_config_file();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* step 1: a menu key */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    curplr->draw_screen = 1;
    save_config_file();
    return (sysop_editor_menu());
  }
  /* A: switch an option on or off */
  if (buf9c12[0] == 'A') {
    if (lordcfg.swear_public != 0) {
      lordcfg.swear_public = 0;
    } else {
      lordcfg.swear_public = 1;
    }
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* B: switch the rude-word filter on or off */
  else if (buf9c12[0] == 'B') {
    if (lordcfg.swear_mail != 0) {
      lordcfg.swear_mail = 0;
    } else {
      lordcfg.swear_mail = 1;
    }
    show_prompt_with_figures(usrnum);
    return (1);
  } else {
    /* an option number: ask for its value */
    prfmsg(NUMINPUT);
    curplr->input_mode = 2;
    curplr->editor_key = buf9c12[0];
  }
  return (1);
}

#ifdef GCWINNT
/*
The key options of the sysop menu (state 0x101; the SYSOPK screen), built
like the swear options editor.  Step 2 stores the text or number typed for
the option letter kept at +0x3B9 in the configuration record: A, C, E
and D store a text (sysop_key, free_key, crippled_key, banned_key), B, F
and G a number (credit_rate, crippled_level, kid_age).  The menu keys Q
and X leave (to the function at 4:6F74), any other key is an option
letter that asks (NUMINPUT) for its value.
*/
#else
/*
The key options of the sysop menu (state 0x101; the SYSOPK screen), built
like the swear options editor.  Step 2 stores the text or number typed for
the option letter kept at +0x3B9 in the configuration record: A, C, E
and D store a text (sysop_key, free_key, crippled_key, banned_key), B, F
and G a number (credit_rate, crippled_level, kid_age).  The menu keys Q
and X leave (to the function at 4:6F74), any other key is an option
letter that asks (NUMINPUT) for its value.
*/
#endif
/* The key options of the sysop menu (state 0x101; the SYSOPK screen), built
 * like the swear options editor. */
int sysop_keys_editor(void) /* sysop key options                     */
{
  long val; /* the number the sysop typed    */

  /* the first call: show the editor's menu */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 257;
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* step 2: the sysop has typed a value */
  if (curplr->input_mode == 2) {
    rstrin();
    if (strlen(margv[0]) >= 1) {
      if (curplr->editor_key == 'A') {
        strcpy(lordcfg.sysop_key, margv[0]);
      }
      if (curplr->editor_key == 'B') {
        val = atol(margv[0]);
        lordcfg.credit_rate = (int)val;
      }
      /* each key stores the typed value in its own setting */
      if (curplr->editor_key == 'C') {
        strcpy(lordcfg.free_key, margv[0]);
      }
      if (curplr->editor_key == 'D') {
        strcpy(lordcfg.banned_key, margv[0]);
      }
      if (curplr->editor_key == 'E') {
        strcpy(lordcfg.crippled_key, margv[0]);
      }
      if (curplr->editor_key == 'F') {
        val = atol(margv[0]);
        lordcfg.crippled_level = (int)val;
      }
      if (curplr->editor_key == 'G') {
        val = atol(margv[0]);
        lordcfg.kid_age = (int)val;
      }
    }
    /* save and show the menu */
    curplr->input_mode = 1;
    save_config_file();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* step 1: a menu key */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    curplr->draw_screen = 1;
    save_config_file();
    return (sysop_editor_menu());
  }
  /* an option letter: ask for its value */
  prfmsg(NUMINPUT);
  curplr->input_mode = 2;
  curplr->editor_key = buf9c12[0];
  return (1);
}

#ifdef GCWINNT
/*
The sysop's player editor (state 0x103), the screen of message 259 that
shows the record of one player (the other channel's record, chan_b, read
from the player file or from the channel where the player is online).
The editor keeps its step in the flag at +0x3BC of the player record.
The first call (flag at +0x3BA is 1) shows the screen and the menu keys.
Step 1 is the menu key: Q or X leaves to the sysop editor menu, ] and [
step to the next and the previous account, and R, #, !, T and Y change
the record at once and show it again.  Every other key is kept at +0x3B9
while NUMINPUT asks for a value.  Step 2 takes the typed value: most
options store a number (or, for G, A, B and H, the typed text) in the
record; U and V search the account list for a name or BBS user-id.  At
the end of step 2 the editor is entered again to show the new record.
Each option letter matches a field of the screen of message 259.
*/
#else
/*
The sysop's player editor (state 0x103), the screen of message 259 that
shows the record of one player (the other channel's record, chan_b, read
from the player file or from the channel where the player is online).
The editor keeps its step in the flag at +0x3BC of the player record.
The first call (flag at +0x3BA is 1) shows the screen and the menu keys.
Step 1 is the menu key: Q or X leaves to the sysop editor menu, ] and [
step to the next and the previous account, and R, #, !, T and Y change
the record at once and show it again.  Every other key is kept at +0x3B9
while NUMINPUT asks for a value.  Step 2 takes the typed value: most
options store a number (or, for G, A, B and H, the typed text) in the
record; U and V search the account list for a name or BBS user-id.  At
the end of step 2 the editor is entered again to show the new record.
Each option letter matches a field of the screen of message 259.
*/
#endif
/* Handle operator commands that edit the selected player's record. */
int sysop_player_editor(void) /* sysop player editor                  */
{
#ifdef GCWINNT
  char work[40]; /* field text being entered or displayed in the editor */
#endif
  long val; /* the number typed                  */
  int i;    /* account being looked at           */

#ifdef GCWINNT
  /* Preserve the input-buffer cache selected by the NT compiler. */
  (void)buf9c12;
  (void)buf9c12;
  (void)buf9c12;
  (void)buf9c12;
  (void)buf9c12;
#endif
  select_current_user();
  read_player_record();
  /* the first call: show the player editor */
  if (curplr->draw_screen == 1) {
    curplr->editor_key = 0;
    curplr->prompt_msg = 260;
    show_sysop_player_edit();
    curplr->draw_screen = 0;
    usrptr->substt = 259;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "QXABCDEFGHIJKL#MNOPRSTUVWYZ![]12345");
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* step 2: the typed value of the option chosen */
  if (curplr->input_mode == 2) {
    read_player_record();
    if (strlen(margv[0]) >= 1) {
      /* option E: fights left today */
      if (curplr->editor_key == 'E') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->forest_fights = (int)val;
      }
      /* option C: experience points */
      if (curplr->editor_key == 'C') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->experience = val;
      }
      /* option D: level */
      if (curplr->editor_key == 'D') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->level = (int)val;
      }
      /* option W: heroic deeds */
      if (curplr->editor_key == 'W') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->dragon_kills = (int)val;
      }
      /* option F: gold in hand */
      if (curplr->editor_key == 'F') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->gold = val;
      }
      /* option G: the weapon name (Pascal string) */
      if (curplr->editor_key == 'G') {
        curplr->input_mode = 1;
        rstrin();
        chan_b->weapon_len = copy_text_return_len(chan_b->weapon, input);
      }
      /* option A: the player name (list and online record too) */
      if (curplr->editor_key == 'A') {
        curplr->input_mode = 1;
        rstrin();
        chan_b->name_len = copy_text_return_len(chan_b->name, input);
        strcpy(lordlist[curplr->acct_b].name, input);
        if (find_player_by_account(curplr->acct_b)) {
          strcpy(othplr->name, input);
        }
      }
      /* option B: the BBS user-id (list too) */
      if (curplr->editor_key == 'B') {
        curplr->input_mode = 1;
        rstrin();
        chan_b->userid_len = copy_text_return_len(chan_b->userid, input);
        strcpy(lordlist[curplr->acct_b].userid, input);
      }
      /* option H: the armour name (Pascal string) */
      if (curplr->editor_key == 'H') {
        curplr->input_mode = 1;
        rstrin();
        chan_b->armour_len = copy_text_return_len(chan_b->armour, input);
      }
      /* option N: attack strength */
      if (curplr->editor_key == 'N') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->strength = (int)val;
      }
      /* option O: defence strength */
      if (curplr->editor_key == 'O') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->defense = (int)val;
      }
      /* option J: the day last played */
      if (curplr->editor_key == 'J') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->last_day = (int)val;
      }
      /* option K: maximum hit points */
      if (curplr->editor_key == 'K') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->max_hit_points = (int)val;
      }
      /* option L: player fights left */
      if (curplr->editor_key == 'L') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->player_fights = (int)val;
      }
      /* option M: gold in the bank */
      if (curplr->editor_key == 'M') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->bank_gold = val;
      }
      /* option N: attack strength (tested again) */
      if (curplr->editor_key == 'N') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->strength = (int)val;
      }
      /* option O: defence strength (tested again) */
      if (curplr->editor_key == 'O') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->defense = (int)val;
      }
      /* option P: gems */
      if (curplr->editor_key == 'P') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->gems = (int)val;
      }
      /* option I: charm */
      if (curplr->editor_key == 'I') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->charm = (int)val;
      }
      /* option S: class */
      if (curplr->editor_key == 'S') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->skill_class = (char)val;
      }
      /* option 1: death knight skill */
      if (curplr->editor_key == '1') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->dk_skill = (char)val;
      }
      /* option 2: mystic skill */
      if (curplr->editor_key == '2') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->mystic_skill = (char)val;
      }
      /* option Z: the partner (account) */
      if (curplr->editor_key == 'Z') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->spouse = (int)val;
      }
      /* option 3: thief skill */
      if (curplr->editor_key == '3') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->thief_skill = (char)val;
      }
      /* option 4: children */
      if (curplr->editor_key == '4') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->children = (int)val;
      }
      /* option 5: times laid */
      if (curplr->editor_key == '5') {
        curplr->input_mode = 1;
        val = atol(margv[0]);
        chan_b->romance_count = (int)val;
      }
      /* option U: search the names, then from the top */
      if (curplr->editor_key == 'U') {
        curplr->input_mode = 1;
        for (i = curplr->acct_b + 1; last_acct >= i; i++) {
          rstrin();
          if (samein(input, strip_color_codes(lordlist[i].name))) {
            curplr->acct_b = i;
            read_player_record();
            curplr->draw_screen = 1;
            return (sysop_player_editor());
          }
        }
        /* nothing found after the current account: search again
           from the first */
        curplr->input_mode = 1;
        for (i = 0; last_acct >= i; i++) {
          rstrin();
          if (samein(input, strip_color_codes(lordlist[i].name))) {
            curplr->acct_b = i;
            read_player_record();
            curplr->draw_screen = 1;
            return (sysop_player_editor());
          }
        }
#ifdef GCWINNT
        curplr->draw_screen = 1;
        return sysop_player_editor();
#endif
      }
      /* option V: search the BBS ids, then from the top */
      else if (curplr->editor_key == 'V') {
        curplr->input_mode = 1;
        for (i = curplr->acct_b + 1; last_acct >= i; i++) {
          rstrin();
          if (samein(input, strip_color_codes(lordlist[i].userid))) {
            curplr->acct_b = i;
            read_player_record();
            curplr->draw_screen = 1;
            return (sysop_player_editor());
          }
        }
        /* nothing found after the current account: search again
           from the first */
        curplr->input_mode = 1;
        for (i = 0; last_acct >= i; i++) {
          rstrin();
          if (samein(input, strip_color_codes(lordlist[i].userid))) {
            curplr->acct_b = i;
            read_player_record();
            curplr->draw_screen = 1;
            return (sysop_player_editor());
          }
        }
#ifdef GCWINNT
        curplr->draw_screen = 1;
        return sysop_player_editor();
#endif
      }
      /* any other option: the record is only written back */
      else {
        save_player_from_chan_b();
        refresh_list_from_chan_b();
      }
    }
    curplr->draw_screen = 1;
    return (sysop_player_editor());
  }
  /* step 1: the menu key */
  /* Q or X: back to the editor menu */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'X')) {
    curplr->draw_screen = 1;
    curplr->acct_b = -1;
    load_player_file();
    return (sysop_editor_menu());
  }
  /* ]: the next account, wrapping to the first */
  else if (buf9c12[0] == ']') {
    curplr->acct_b++;
    if (curplr->acct_b > last_acct) {
      curplr->acct_b = 0;
    }
    read_player_record();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* [: the previous account, wrapping to the last */
  else if (buf9c12[0] == '[') {
    curplr->acct_b--;
    if (curplr->acct_b < 0) {
      curplr->acct_b = last_acct;
    }
    read_player_record();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* R: kill the player, or raise the dead with full hit points */
  else if (buf9c12[0] == 'R') {
    read_player_record();
    if (chan_b->dead == 5) {
      chan_b->dead = 0;
      chan_b->hit_points = chan_b->max_hit_points;
    } else {
      chan_b->dead = 5;
    }
    save_player_from_chan_b();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* #: delete the player (the names become the letter X) */
  else if (buf9c12[0] == '#') {
    read_player_record();
    chan_b->userid_len = copy_text_return_len(chan_b->userid, "X");
    chan_b->name_len = copy_text_return_len(chan_b->name, "X");
    if (find_player_by_account(curplr->acct_b)) {
      strcpy(othplr->name, "X");
    }
    strcpy(lordlist[curplr->acct_b].name, "X");
    strcpy(lordlist[curplr->acct_b].userid, "X");
    save_player_from_chan_b();
    refresh_list_from_chan_b();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* !: toggle whether the player has played today */
  else if (buf9c12[0] == '!') {
    read_player_record();
    if (chan_b->last_day == lordcfg.game_days) {
      chan_b->last_day = lordcfg.game_days - 1;
    } else {
      chan_b->last_day = lordcfg.game_days;
    }
    save_player_from_chan_b();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* T: toggle male and female */
  else if (buf9c12[0] == 'T') {
    read_player_record();
    if (chan_b->sex == 0) {
      chan_b->sex = 5;
    } else {
      chan_b->sex = 0;
    }
    save_player_from_chan_b();
    refresh_list_from_chan_b();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* Y: toggle the horse */
  else if (buf9c12[0] == 'Y') {
    read_player_record();
    if (chan_b->horse == 0) {
      chan_b->horse = 1;
    } else {
      chan_b->horse = 0;
    }
    save_player_from_chan_b();
    refresh_list_from_chan_b();
    show_sysop_player_edit();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* any other key: ask for the value of that option */
  else {
    prfmsg(NUMINPUT);
    curplr->input_mode = 2;
    curplr->editor_key = buf9c12[0];
  }
  return (1);
}

#ifdef GCWINNT
/*
The look-for-a-warrior part of the inn (state 0x9A).  The first call
(flag at +0x3BA is 1) shows the inn fight message and the prompt.  When
the player has just typed a name (flags at +0x27F and +0x27B are 5 and
0x14) the chosen account at +0x277 is checked in turn: no choice, the
player's own account, a player who is out adventuring, one who has no
fights left to look for, one who is not staying at the inn, one who is
dead (a corpse in bed), one who is too weak (more than one level below
the player: a child), and otherwise the player quietly enters the room,
sees the target's weapon and is asked to confirm the attack.  The cost
of backing out is worked out first, from the level: the square of the
level times 400 times half the level, and half of it is given back on Q
or R.  L goes to the list of the inn's guests and S asks for a name.
*/
#else
/*
The look-for-a-warrior part of the inn (state 0x9A).  The first call
(flag at +0x3BA is 1) shows the inn fight message and the prompt.  When
the player has just typed a name (flags at +0x27F and +0x27B are 5 and
0x14) the chosen account at +0x277 is checked in turn: no choice, the
player's own account, a player who is out adventuring, one who has no
fights left to look for, one who is not staying at the inn, one who is
dead (a corpse in bed), one who is too weak (more than one level below
the player: a child), and otherwise the player quietly enters the room,
sees the target's weapon and is asked to confirm the attack.  The cost
of backing out is worked out first, from the level: the square of the
level times 400 times half the level, and half of it is given back on Q
or R.  L goes to the list of the inn's guests and S asks for a name.
*/
#endif
/* The look-for-a-warrior part of the inn (state 0x9A). */
int inn_look_for_warrior(void) {
  char pron1[10];   /* "him", "her", "his" or "her"  */
  char pron2[10];   /* "he" or "she"                 */
  long cost;        /* the price of backing out      */
  char weapon[100]; /* weapon of the target          */

  /* the price: level squared times 400 times half the level */
  cost = chan_a->level * chan_a->level;
  cost = 400L * cost;
  cost = cost * (chan_a->level / 2);
  usrptr->substt = 154;
  set_menu_keys_for_state();
  /* the first call: show the inn message and the prompt */
  if (curplr->draw_screen == 1) {
    prfmsg(INNFIGHT, colour_to_ansi_buf1(curplr->name));
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* a name has been typed */
  if (curplr->name_search == 5 && curplr->state == 0x14) {
    curplr->name_search = 0;
    curplr->state = 0;
    /* nobody chosen */
    if (curplr->acct_b == -1) {
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the pronouns of the chosen player */
    if (lordlist[curplr->acct_b].sex == 0) {
      strcpy(pron1, "him");
    } else {
      strcpy(pron1, "her");
    }
    if (lordlist[curplr->acct_b].sex == 0) {
      strcpy(pron2, "he");
    } else {
      strcpy(pron2, "she");
    }
    /* the player's own account */
    if (curplr->acct_b == curplr->acct) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2Perhaps your inner turmoil is getting a little"
          " out of hand...\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the chosen player is out adventuring */
    if (find_player_by_account(curplr->acct_b)) {
      prf(colour_to_ansi_buf1(
              "\n\n  `0%s`2 is out adventuring.  Maybe you can catch"
              " %s at the Inn.\n"),
          colour_to_ansi_buf2(lordlist[curplr->acct_b].name), pron1);
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* no player fights left for the attacker */
    if (chan_a->player_fights < 1) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2You are too tired to look for that warrior."
          "  Maybe tomorrow.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the chosen player is not staying at the inn */
    if (lordlist[curplr->acct_b].room_rented == 0) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2That person is not staying at the Inn.  Damn!"
          "\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the chosen player is dead */
    if (lordlist[curplr->acct_b].dead == 5) {
      prf(colour_to_ansi_buf1(
              "\n\n  `2You look for that warrior and you find %s."),
          pron1);
      prf(colour_to_ansi_buf1(
          "\n  `2A `brotting corpse`2 laying in bed.  Too late,"
          " pal.\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the chosen player is too far below the attacker's level */
    if (lordlist[curplr->acct_b].level < chan_a->level - 1) {
      prf(colour_to_ansi_buf1(
              "\n\n  `5\"A child could beat %s!  Try someone your own"
              " size!\"\n"),
          pron1);
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* go in quietly and look at the sleeper */
    if (lordlist[curplr->acct_b].sex == 0) {
      strcpy(pron1, "HIM");
    } else {
      strcpy(pron1, "HER");
    }
    prf(colour_to_ansi_buf1(
            "\n\n  `2You quietly enter the sleeping `0%s's`2 room."),
        colour_to_ansi_buf2(lordlist[curplr->acct_b].name));
    /* he or she */
    if (lordlist[curplr->acct_b].sex == 0) {
      strcpy(pron2, "he");
    } else {
      strcpy(pron2, "she");
    }
    /* read the warrior's record and name the weapon */
    read_player_record();
    pascal_to_c_string(weapon, chan_b->weapon_len, chan_b->weapon);
    if (lordlist[curplr->acct_b].sex == 0) {
      strcpy(pron1, "his");
    } else {
      strcpy(pron1, "her");
    }
    prf(colour_to_ansi_buf1(
            "\n  `2You notice %s has a dangerous looking %s by %s bed."),
        pron2, weapon, pron1);
    curplr->draw_screen = 1;
    return (confirm_inn_attack());
  }
  /* Q or R: back out, get half of the price back */
  if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    usrptr->substt = 143;
    set_menu_keys_for_state();
    prf("\n");
    chan_a->gold = chan_a->gold + cost;
    prf(colour_to_ansi_buf1(
        "\n  `5\"So ya aren't gonna attack anyone?  Here is half your"
        " money back..."));
    prf(colour_to_ansi_buf1(
        "\n  `5The other half will cover my time!\" `2the bartender"
        " laughs harshly.\n"));
    show_prompt_with_figures(usrnum);
  }
  /* L: the list of players */
  if (buf9c12[0] == 'L') {
    usrptr->substt = 23;
    curplr->pause_substt = 154;
    strcpy(curplr->saved_keys, curplr->menu_keys);
    show_inn_people_list();
#ifdef GCWINNT
    return 1;
#endif
  }
  /* S: ask who to attack */
  else if (buf9c12[0] == 'S') {
    prf(colour_to_ansi_buf1("\n\n`%  Who would you like to attack?\n"));
    curplr->state = 20;
    prompt_for_player_name();
#ifdef GCWINNT
    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The confirmation of starting a new character (state 0x27), shown after
the name has been typed.  The first call (flag at +0x3BA is
1) shows the confirmation message with the player's name, sets the step
flag at +0x3BC to 1 and the answer keys to Y and N.  N tells the player
the answer is no, shows the name prompt again and sets step 2.  Y gives
the channel record its starting values, adds the account, deletes the
account's mail file if it exists and goes on to ask the player's sex.
*/
#else
/*
The confirmation of starting a new character (state 0x27), shown after
the name has been typed.  The first call (flag at +0x3BA is
1) shows the confirmation message with the player's name, sets the step
flag at +0x3BC to 1 and the answer keys to Y and N.  N tells the player
the answer is no, shows the name prompt again and sets step 2.  Y gives
the channel record its starting values, adds the account, deletes the
account's mail file if it exists and goes on to ask the player's sex.
*/
#endif
/* The confirmation of starting a new character (state 0x27), shown after
 * the name has been typed. */
int confirm_new_character(void) {
  char path[76]; /* name of the mail file         */

  /* the first call: ask the question */
  if (curplr->draw_screen == 1) {
    prfmsg(CONFNAM, colour_to_ansi_buf1(curplr->name));
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "YN");
    curplr->prompt_msg = 39;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* N: back to asking for the name */
  else if (buf9c12[0] == 'N') {
    prf("\n");
    prfmsg(GETNAM);
    echon();
    curplr->input_mode = 2;
    usrptr->substt = 36;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* Y: start the new character */
  else if (buf9c12[0] == 'Y') {
    set_new_player_defaults(chan_a);
    add_player_account();
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct);
#endif
    if (file_exists(path)) {
      unlink(path);
    }
    usrptr->substt = 40;
    curplr->draw_screen = 1;
    return (ask_player_sex());
  }
  return (1);
}

#ifdef GCWINNT
/*
The offer to creep up to a sleeping player's room (state 0x99).  The
price is the square of the level times 800 times half the level.  The
first call (flag at +0x3BA is 1) shows the prompt.  Y with too little
gold gets an insult.  Y with enough takes the price, creeps up the
stairs and goes on to the look-for-a-warrior step.  N ends the deal.
*/
#else
/*
The offer to creep up to a sleeping player's room (state 0x99).  The
price is the square of the level times 800 times half the level.  The
first call (flag at +0x3BA is 1) shows the prompt.  Y with too little
gold gets an insult.  Y with enough takes the price, creeps up the
stairs and goes on to the look-for-a-warrior step.  N ends the deal.
*/
#endif
/* The offer to creep up to a sleeping player's room (state 0x99). */
int inn_creep_upstairs_offer(void) {
#ifdef GCWINNT
  char unused[200];
#endif
  long cost; /* the price of the room         */

  /* the price: level squared times 800 times half the level */
  cost = chan_a->level * chan_a->level;
  cost = 800L * cost;
  cost = cost * (chan_a->level / 2);
  usrptr->substt = 153;
  set_menu_keys_for_state();
  /* the first call: show the prompt */
  if (curplr->draw_screen == 1) {
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    return 1;
#endif
  }
  /* Y: pay and go up */
  else if (buf9c12[0] == 'Y') {
    /* not enough gold: back to the menu */
    if (chan_a->gold < cost) {
      prf(colour_to_ansi_buf1(
          "\n\n  `5\"Hey!  You slobbering idiot!  You don't have"
          " that much gold!\"\n"));
#ifdef GCWINNT
      goto done; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (done). */
#else
      usrptr->substt = 143;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
      return (1);
#endif
    }
    /* pay the price and go looking for the warrior */
    chan_a->gold = chan_a->gold - cost;
    curplr->draw_screen = 1;
    prf(colour_to_ansi_buf1(
        "\n\n  `2You and the bartender carefully creep up the"
        " stairs.  You wince"));
    prf(
        colour_to_ansi_buf1("\n  as your portly accomplice makes a board squeak"
                            " loudly."));
    return (inn_look_for_warrior());
  }
  /* N: no deal */
  else if (buf9c12[0] == 'N') {
    prf(colour_to_ansi_buf1(
        "\n\n  `5\"Fine - Forget I offered this little deal to"
        " you\"\n"));
#ifdef GCWINNT
  done:
#endif
    usrptr->substt = 143;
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
The old man's offer at the inn (state 0x125).  The first call (flag at
+0x3BA is 1) shows the offer.  Y takes the old man's gold: level times
500 is added to the player's gold, it is shown with commas, a counter at
+0x79 goes up by one and the counter at +0x69 goes down by one when it
is above zero.  N is turned down coldly.  Both end by going back to the
inn menu (state 0xD2) with the pause message and the flags set.
*/
#else
/*
The old man's offer at the inn (state 0x125).  The first call (flag at
+0x3BA is 1) shows the offer.  Y takes the old man's gold: level times
500 is added to the player's gold, it is shown with commas, a counter at
+0x79 goes up by one and the counter at +0x69 goes down by one when it
is above zero.  N is turned down coldly.  Both end by going back to the
inn menu (state 0xD2) with the pause message and the flags set.
*/
#endif
/* The old man's offer at the inn (state 0x125). */
int old_man_inn_event(void) {
  char amount[20]; /* the gold, with commas         */

  usrptr->substt = 293;
  set_menu_keys_for_state();
  /* the first call: show the offer */
  if (curplr->draw_screen == 1) {
    prfmsg(EVE5);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* Y: take the gold */
  else if (buf9c12[0] == 'Y') {
    prf(colour_to_ansi_buf1(
        "\n\n  `2You gladly take the old man to the Inn, he is"
        " pleased\n"));
    /* the old man gives the player level times 500 gold */
    strcpy(amount, format_with_commas(chan_a->level * 500));
    chan_a->gold += chan_a->level * 500;
    chan_a->charm++;
    prf(colour_to_ansi_buf1(
            "  with you - and gives you`0 %s `2gold!\n\n  `%CHARM GOES"
            " UP BY ONE.\n"),
        amount);
    if (chan_a->forest_fights > 0) {
      chan_a->forest_fights--;
    }
  back_to_inn:
    /* back to the inn */
    usrptr->substt = 210;
    set_menu_keys_for_state();
    prfmsg(PAUSE);
    curplr->skip_forest = 1;
    curplr->draw_screen = 1;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* N: turned down */
  else if (buf9c12[0] == 'N') {
    prf(colour_to_ansi_buf1(
        "\n\n  `0\"I don't have time for you.  Sorry,\"`2 you tell"
        " the old\n"));
    prf(colour_to_ansi_buf1("  man coldly.  He sighs and wanders off.\n"));
#ifdef GCWINNT
    goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
#else
    goto back_to_inn;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The event of the Death Knight's court (state 0x12A).  The title "Lord"
or "Lady" is chosen from the sex byte at +0xA2.  When the player has
just arrived (flag at +0x27B is 0x21) the event text is shown and the
player's value at +0xD6 decides the outcome: above 0x27 the hit points
are restored and the counter at +0xD9 goes up, above 0x13 and otherwise
the Death Knight's men lead the player on to the court (state 0x7D).  In
the court the first call shows the question.  The answer is 1 (execute
the prisoner) or 2 (plead for him); a coin toss made before the answer
decides whether the prisoner was guilty, and the matching text and the
return to the inn menu (state 0xD2) follow.  A good outcome shows the
mastery screen.
*/
#else
/*
The event of the Death Knight's court (state 0x12A).  The title "Lord"
or "Lady" is chosen from the sex byte at +0xA2.  When the player has
just arrived (flag at +0x27B is 0x21) the event text is shown and the
player's value at +0xD6 decides the outcome: above 0x27 the hit points
are restored and the counter at +0xD9 goes up, above 0x13 and otherwise
the Death Knight's men lead the player on to the court (state 0x7D).  In
the court the first call shows the question.  The answer is 1 (execute
the prisoner) or 2 (plead for him); a coin toss made before the answer
decides whether the prisoner was guilty, and the matching text and the
return to the inn menu (state 0xD2) follow.  A good outcome shows the
mastery screen.
*/
#endif
/* The event of the Death Knight's court (state 0x12A). */
int death_knight_court_event(void) {
  char good;      /* the coin toss: 1 or 0         */
  char word[20];  /* WISELY or POORLY              */
  char title[20]; /* Lord or Lady                  */

  usrptr->substt = 298;
  set_menu_keys_for_state();
  /* the title from the sex byte */
  if (chan_a->sex == 0) {
    strcpy(title, "Lord");
  } else {
    strcpy(title, "Lady");
  }
  /* the player has just arrived */
  if (curplr->state == 33) {
    curplr->state = 0;
    prfmsg(EVE7);
    /* the value at +0xD6 decides the outcome */
    if ((unsigned char)chan_a->dk_skill > 39) {
      prfmsg(EVE7A, title, colour_to_ansi_buf1(curplr->name));
      chan_a->hit_points = chan_a->max_hit_points;
      chan_a->dk_uses++;
#ifdef GCWINNT
      goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
#else
      goto back_to_inn;
#endif
    } else if ((unsigned char)chan_a->dk_skill > 19) {
      prfmsg(EVE7B, title, colour_to_ansi_buf1(curplr->name));
    } else {
      prfmsg(EVE7C, title, colour_to_ansi_buf1(curplr->name));
    }
    /* the men lead the player to the dungeon */
    prf(
        colour_to_ansi_buf1("  `2THEY LEAD YOU TO THE DEATH KNIGHT"
                            " DUNGEON.\n"));
    prfmsg(JABP2);
    curplr->prompt_msg = 125;
    return (1);
  }
  /* the first call in the court: show the question */
  if (curplr->draw_screen == 1) {
    prfmsg(EVE7D);
    curplr->draw_screen = 0;
    return (1);
  }
  /* the coin toss */
#ifdef GCWINNT
  good = random(2);
#else
  good = rand() * 2L / 32768L;
#endif
  if (good) {
    strcpy(word, "WISELY");
  } else {
    strcpy(word, "POORLY");
  }
  /* 1: execute the prisoner */
  if (buf9c12[0] == '1') {
    /* the deed */
    prf(
        colour_to_ansi_buf1("\n\n  `2You take the axe and bring it"
                            " down as hard as you can.  After\n"));
    prf(
        colour_to_ansi_buf1("  a sickening (but satisfying) crunch"
                            " the deed is done.\n"));
    prf(colour_to_ansi_buf1("\n  `0You have chosen...`%%s!\n"), word);
    /* the outcome of the coin toss */
    if (good) {
      prf(
          colour_to_ansi_buf1("  `2\"You have done this country justice"
                              " today.\"\n"));
      raise_class_skill();
    } else {
      prf(
          colour_to_ansi_buf1("  `0\"This man did no crime.  He was the"
                              " father of 6 children. 'Was'\n"));
      prf(
          colour_to_ansi_buf1("  being the key word here.  Perhaps"
                              " another time.\n"));
    }
  back_to_inn:
    /* back to the inn menu */
    usrptr->substt = 210;
    set_menu_keys_for_state();
    prfmsg(PAUSE);
    curplr->skip_forest = 1;
    curplr->draw_screen = 1;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* 2: plead for him */
  else if (buf9c12[0] == '2') {
    prf(
        colour_to_ansi_buf1("\n\n  `0\"That man is innocent!  You"
                            " shall not harm a hair on his\n"));
    prf(
#ifdef GCWINNT
        colour_to_ansi_buf1("  head, as long as I have a breath in me"
#else
        colour_to_ansi_buf1("  head, as long as I have a breath in me"
#endif
                            " to fight!\" `2you\n"));
    prf(colour_to_ansi_buf1("  shout dramatically.\n"));
    prf(colour_to_ansi_buf1("\n  `0You have chosen...`%%s!\n"), word);
    /* the outcome of the coin toss */
    if (good) {
      prf(
          colour_to_ansi_buf1("  `0\"You speak eloquently.  Your words"
                              " do not fall upon deaf ears.\n"));
      prf(
          colour_to_ansi_buf1("  We believe you.  You are sagacious"
                              " today.\"\n"));
      raise_class_skill();
    } else {
      prf(
          colour_to_ansi_buf1("  `2\"That man raped 6 women.  And you"
                              " defend him?  Good God man!\"\n"));
    }
#ifdef GCWINNT
    goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
#else
    goto back_to_inn;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The Master's riddle at the old man's window (state 0x130).  The player
knocks and is asked to guess a number.  The first call (+0x27B is 0x62)
shows the first message and starts the guessing at 1 with the number in
riddle_number.  Then every number typed is compared with it: the right guess
passes the test, a wrong sixth guess shows the old man's refusal, and
any other wrong guess tells the player if the number is lower or higher
than the guess.  Other keys knock at the door (B hard, K politely): the
old man is out one time in four, otherwise the player is offered the
six guesses.  L walks away.  Every way out of the riddle ends in the
same few lines that return to state 0xD2.
*/
#else
/*
The Master's riddle at the old man's window (state 0x130).  The player
knocks and is asked to guess a number.  The first call (+0x27B is 0x62)
shows the first message and starts the guessing at 1 with the number in
riddle_number.  Then every number typed is compared with it: the right guess
passes the test, a wrong sixth guess shows the old man's refusal, and
any other wrong guess tells the player if the number is lower or higher
than the guess.  Other keys knock at the door (B hard, K politely): the
old man is out one time in four, otherwise the player is offered the
six guesses.  L walks away.  Every way out of the riddle ends in the
same few lines that return to state 0xD2.
*/
#endif
/* The Master's riddle at the old man's window (state 0x130). */
int old_man_number_test(void) {
#ifdef GCWINNT
  long guess;  /* the number the player typed   */
  long number; /* the secret number, as a long  */
  char numtxt[20]; /* the secret number with commas */
  do { /* the secret number with commas */
#else
  long guess;      /* the number the player typed   */
  long number;     /* the secret number, as a long  */
  char numtxt[20]; /* the secret number with commas */
#endif

#ifdef GCWINNT
    usrptr->substt = 304;
#else
  usrptr->substt = 304;
  set_menu_keys_for_state();
  /* the first call: the old man asks for guesses */
  if (curplr->state == 98) {
    curplr->state = 99;
#endif
    set_menu_keys_for_state();
#ifdef GCWINNT
    /* the first call: the old man asks for guesses */
    if (curplr->state == 98) {
      curplr->state = 99;
      set_menu_keys_for_state();
      curplr->guess_count = 1;
      prfmsg(EVE8A);
      curplr->input_mode = 2;
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* a guess has been typed */
    if (curplr->state == 99) {
      guess = atol(margv[0]);
      /* the right number */
      if ((long)curplr->riddle_number == guess) {
        prf(
            colour_to_ansi_buf1("\n  `0\"That's right!  That's the number"
                                " I was thinking of!  You read my mind!\"\n"));
        prf(
            colour_to_ansi_buf1("  `2The old man nearly falls from his window"
                                " in his excitement.\n\n"));
        prf(
            colour_to_ansi_buf1("\n  `%                             ** YOU"
                                " HAVE PASSED THE TEST **\n\n"));
        raise_class_skill();
        break;
      }
      /* the sixth wrong guess: the old man gives up */
      if (curplr->guess_count > 5) {
        number = curplr->riddle_number;
        strcpy(numtxt, format_with_commas(number));
        prf(
            colour_to_ansi_buf1("\n  `2The old man drops his head and shakes"
                                " it sadly.  You notice small\n"));
        prf(
            colour_to_ansi_buf1("  dandruff flakes drifting down from the"
                                " window.  `0\"No, no, NO!  The number\n"));
        prf(colour_to_ansi_buf1(
                "  was %s!  Geez!  I won't teach such an unpromising"
                " student!\"\n"),
            numtxt);
        prf(
            colour_to_ansi_buf1("\n  `2He slams his window shut, and leaves"
                                " you no recourse but to leave.\n"));
        break;
      }
      /* a wrong guess: lower or higher */
      if ((long)curplr->riddle_number < guess) {
        prf(colour_to_ansi_buf1("  `0\"The number is lower than that!\"\n"));
      } else {
        prf(colour_to_ansi_buf1("  `0\"The number is higher than that!\"\n"));
      }
      curplr->guess_count++;
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* the first call after the walk to the window */
    if (curplr->draw_screen == 1) {
      prfmsg(EVE8, colour_to_ansi_buf1(curplr->name));
      curplr->draw_screen = 0;
      return (1);
    }
    /* B knocks hard, K knocks politely */
    if (buf9c12[0] == 'B') {
      prf(colour_to_ansi_buf1("\n\n  `2You bang on the door as hard you can!\n"));
    } else if (buf9c12[0] == 'K') {
      prf(
          colour_to_ansi_buf1("\n\n  `2You politely knock on the knotted"
                              " wooden door.\n"));
    } else {
      goto test_l; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (test_l). */
    }
    /* one time in four the old man is out */
    if (random(4) + 1 == 2) {
      prf(
          colour_to_ansi_buf1("\n  `2You wait a while but no one is home."
                              "  Maybe next time.\n"));
      break;
    }
    prf(
        colour_to_ansi_buf1("\n  `2You are about to leave when you hear"
                            " a voice from above:\n"));
    prf(
        colour_to_ansi_buf1("  `0\"Whatcha doin' down there?!\" `2You"
                            " look up to see a wizened:\n"));
    prf(colour_to_ansi_buf1("  old man.\n"));
    prf(
        colour_to_ansi_buf1("\n  `0\"Tell ya what!  I'll give ya a mystical"
                            " lesson if you can pass my\n"));
    prf(colour_to_ansi_buf1("  give ya six guesses.\"\n"));
    /* wait for a key; the guessing starts at the next call */
    prfmsg(PAUSE);
    curplr->prompt_msg = 125;
    curplr->state = 98;
#else
    curplr->guess_count = 1;
    prfmsg(EVE8A);
    curplr->input_mode = 2;
    show_prompt_with_figures(usrnum);
#endif
    return (1);
#ifdef GCWINNT
    /* every way out of the riddle ends here */

  } while (0);

  while (1) {
    usrptr->substt = 210;
    set_menu_keys_for_state();
    prfmsg(PAUSE);
    curplr->prompt_msg = 125;
    curplr->skip_forest = 1;
    curplr->draw_screen = 1;
    return (1);
  test_l:
    /* L walks away */
    if (buf9c12[0] == 'L') {
      prf(
          colour_to_ansi_buf1("\n\n  `2You walk away.  Who needs magical"
                              " instruction anyway!\n"));
      continue;
    }
    return (1);

    break;
#endif
  }
#ifndef GCWINNT
  /* a guess has been typed */
  if (curplr->state == 99) {
    guess = atol(margv[0]);
    /* the right number */
    if ((long)curplr->riddle_number == guess) {
      prf(
          colour_to_ansi_buf1("\n  `0\"That's right!  That's the number"
                              " I was thinking of!  You read my mind!\"\n"));
      prf(
          colour_to_ansi_buf1("  `2The old man nearly falls from his window"
                              " in his excitement.\n\n"));
      prf(
          colour_to_ansi_buf1("\n  `%                             ** YOU"
                              " HAVE PASSED THE TEST **\n\n"));
      raise_class_skill();
      goto leave;
    }
    /* the sixth wrong guess: the old man gives up */
    if (curplr->guess_count > 5) {
      number = curplr->riddle_number;
      strcpy(numtxt, format_with_commas(number));
      prf(
          colour_to_ansi_buf1("\n  `2The old man drops his head and shakes"
                              " it sadly.  You notice small\n"));
      prf(
          colour_to_ansi_buf1("  dandruff flakes drifting down from the"
                              " window.  `0\"No, no, NO!  The number\n"));
      prf(colour_to_ansi_buf1(
              "  was %s!  Geez!  I won't teach such an unpromising"
              " student!\"\n"),
          numtxt);
      prf(
          colour_to_ansi_buf1("\n  `2He slams his window shut, and leaves"
                              " you no recourse but to leave.\n"));
      goto leave;
    }
    /* a wrong guess: lower or higher */
    if ((long)curplr->riddle_number < guess) {
      prf(colour_to_ansi_buf1("  `0\"The number is lower than that!\"\n"));
    } else {
      prf(colour_to_ansi_buf1("  `0\"The number is higher than that!\"\n"));
    }
    curplr->guess_count++;
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* the first call after the walk to the window */
  if (curplr->draw_screen == 1) {
    prfmsg(EVE8, colour_to_ansi_buf1(curplr->name));
    curplr->draw_screen = 0;
    return (1);
  }
  /* B knocks hard, K knocks politely */
  if (buf9c12[0] == 'B') {
    prf(colour_to_ansi_buf1("\n\n  `2You bang on the door as hard you can!\n"));
  } else if (buf9c12[0] == 'K') {
    prf(
        colour_to_ansi_buf1("\n\n  `2You politely knock on the knotted"
                            " wooden door.\n"));
  } else {
    goto test_l;
  }
  /* one time in four the old man is out */
  if ((int)(rand() * 4L / 32768L) + 1 == 2) {
    prf(
        colour_to_ansi_buf1("\n  `2You wait a while but no one is home."
                            "  Maybe next time.\n"));
    goto leave;
  }
  prf(
      colour_to_ansi_buf1("\n  `2You are about to leave when you hear"
                          " a voice from above:\n"));
  prf(
      colour_to_ansi_buf1("  `0\"Whatcha doin' down there?!\" `2You"
                          " look up to see a wizened:\n"));
  prf(colour_to_ansi_buf1("  old man.\n"));
  prf(
      colour_to_ansi_buf1("\n  `0\"Tell ya what!  I'll give ya a mystical"
                          " lesson if you can pass my\n"));
  prf(colour_to_ansi_buf1("  give ya six guesses.\"\n"));
  /* wait for a key; the guessing starts at the next call */
  prfmsg(PAUSE);
  curplr->prompt_msg = 125;
  curplr->state = 98;
  return (1);
  /* every way out of the riddle ends here */
leave:
  usrptr->substt = 210;
  set_menu_keys_for_state();
  prfmsg(PAUSE);
  curplr->prompt_msg = 125;
  curplr->skip_forest = 1;
  curplr->draw_screen = 1;
  return (1);
test_l:
  /* L walks away */
  if (buf9c12[0] == 'L') {
    prf(
        colour_to_ansi_buf1("\n\n  `2You walk away.  Who needs magical"
                            " instruction anyway!\n"));
    goto leave;
  }
  return (1);
#endif
}

#ifdef GCWINNT
/*
The Thieves Guild's door (state 0x134).  The first call (+0x3BA is 1)
looks at a figure (+0xD8 of the channel record): a figure above 39
is turned away and the count at +0xDB goes up, one below 20 and one
in between hear a different welcome.  Then G offers a Gem (the player
needs one, +0x9C of the channel record, and it is used up), S spits in
the leader's face and M calls the player a coward.  Every way out ends
in the same few lines that return to state 0xD2.  The word "boy" or
"girl" for the player's sex is kept for the S answer.
*/
#else
/*
The Thieves Guild's door (state 0x134).  The first call (+0x3BA is 1)
looks at a figure (+0xD8 of the channel record): a figure above 39
is turned away and the count at +0xDB goes up, one below 20 and one
in between hear a different welcome.  Then G offers a Gem (the player
needs one, +0x9C of the channel record, and it is used up), S spits in
the leader's face and M calls the player a coward.  Every way out ends
in the same few lines that return to state 0xD2.  The word "boy" or
"girl" for the player's sex is kept for the S answer.
*/
#endif
/* The Thieves Guild's door (state 0x134). */
int thieves_guild_entrance(void) {
#ifdef GCWINNT
  char word[40]; /* "boy" or "girl"               */
#else
  char word[20]; /* "boy" or "girl"               */
#endif

  usrptr->substt = 308;
  set_menu_keys_for_state();
  /* the word for the player's sex */
  if (chan_a->sex == 0) {
    strcpy(word, "boy");
  } else {
    strcpy(word, "girl");
  }
  /* the first call: check the figure at +0xD8 */
  if (curplr->draw_screen == 1) {
    if (chan_a->thief_skill > 39) {
      prfmsg(EVE9A, curplr->name);
      chan_a->thief_uses++;
#ifdef GCWINNT
      goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
      goto leave;
#endif
    }
    if (chan_a->thief_skill < 20) {
      prfmsg(EVE9, colour_to_ansi_buf1(curplr->name));
    } else {
      prfmsg(EVE9B, colour_to_ansi_buf1(curplr->name));
    }
    curplr->draw_screen = 0;
    return (1);
  }
  /* G: give them a Gem */
  if (buf9c12[0] == 'G') {
    /* no Gem to give */
    if (chan_a->gems < 1) {
      prf(
          colour_to_ansi_buf1("\n\n  `2You fumble through your pockets and"
                              " find you don't possess a Gem.  You\n"));
      prf(
          colour_to_ansi_buf1("  don't think it would be wise to try to"
                              " pull one over on the Master\n"));
      prf(
          colour_to_ansi_buf1("\n  Thieves Guild.  You have a reputation"
                              " to worry about!\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    }
    /* one gem pays for the lesson */
    prf(
        colour_to_ansi_buf1("\n\n  `2You nonchalantly flip them a sparking"
                            " Gem.  The Thieves look impressed.\n"));
    prf(
        colour_to_ansi_buf1("  `0\"Nice rock.  Alright...True to our word,"
                            " we will instruct you.\"\n"));
    chan_a->gems--;
    raise_class_skill();
    /* every way out of the Guild returns to state 0xD2 */
  leave:
    usrptr->substt = 210;
    set_menu_keys_for_state();
    prfmsg(PAUSE);
    curplr->skip_forest = 1;
    curplr->draw_screen = 1;
#ifdef GCWINNT
    return 1;
#endif
  }
  /* S: spit in the leader's face */
  else if (buf9c12[0] == 'S') {
    prf(
        colour_to_ansi_buf1("\n\n  `2You hawk a goodly sized piece of"
                            " phlegm into the leader's face.\n"));
    prf(colour_to_ansi_buf1("  `0\"You have spirit, %s!  Maybe next time.\"`2"
                            " the man laughs.\n"),
        word);
#ifdef GCWINNT
    goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
    goto leave;
#endif
  }
  /* M: back down */
  else if (buf9c12[0] == 'M') {
    prf(
        colour_to_ansi_buf1("\n\n  `0\"You are nothing but a coward! "
                            " We will never let you join us!\n"));
    prf(
        colour_to_ansi_buf1("  `2They leave you standing alone, feeling"
                            " like a loser.\n"));
#ifdef GCWINNT
    goto leave; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (leave). */
#else
    goto leave;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The childhood question that picks the player's class (state 0x7D0
follows).  The first call (+0x3BA is 1) asks the question, puts the
keys K, D and L on the menu and sets the prompt.  K, D and L each choose
a class: the choice (1, 2 or 3) goes into +0xB3 of the channel record,
a message describes the chosen way of life and the prompt state is set
to 0x7D0.
*/
#else
/*
The childhood question that picks the player's class (state 0x7D0
follows).  The first call (+0x3BA is 1) asks the question, puts the
keys K, D and L on the menu and sets the prompt.  K, D and L each choose
a class: the choice (1, 2 or 3) goes into +0xB3 of the channel record,
a message describes the chosen way of life and the prompt state is set
to 0x7D0.
*/
#endif
/* The childhood question that picks the player's class (state 0x7D0
 * follows). */
int choose_childhood_class(void) {
  /* the first call: ask what the player wants */
  if (curplr->draw_screen == 1) {
    prfmsg(GETINT);
    prfmsg(CONFINT);
    curplr->draw_screen = 0;
    curplr->input_mode = 1;
    strcpy(curplr->menu_keys, "KDL");
    curplr->prompt_msg = 42;
#ifdef GCWINNT

    return 1;
#endif
  }
  /* K: first kind */
  else if (buf9c12[0] == 'K') {
    chan_a->skill_class = 1;
    prfmsg(DEATHKN);
    prfmsg(SYSMES);
    usrptr->substt = 2000;
    curplr->pause_due = 1;
    curplr->state = 200;
    return (1);
  }
  /* D: second kind */
  else if (buf9c12[0] == 'D') {
    chan_a->skill_class = 2;
    prfmsg(DABBLE);
    prfmsg(SYSMES);
    usrptr->substt = 2000;
    curplr->pause_due = 1;
    curplr->state = 200;
    return (1);
  }
  /* L: third kind */
  else if (buf9c12[0] == 'L') {
    chan_a->skill_class = 3;
    prfmsg(THIEF);
    prfmsg(SYSMES);
    usrptr->substt = 2000;
    curplr->pause_due = 1;
    curplr->state = 200;
    return (1);
  }
  return (1);
}

#ifdef GCWINNT
/*
The armour shop, driven by the player's state word (+0x27B).  It is the
weapon shop's twin, with a shop girl behind the counter.  In state
0x32 the player has been offered half the price of his armour: on "Y"
the armour is taken, the money (half of the price, +0x255) is added to
the gold in the channel record (+0x6D), the armour name is set to
"Nothing!", its defence (+0x259) is taken off the armour figure (+0x75)
and the armour number (+0x98) is cleared; on "N" she is understanding.
In state 0x46 the player has chosen armour to buy: on "Y" the purchase is
made unless he already wears armour (+0x98) or lacks the gold, in which
case a refusal is shown; on "N" she tells him there is no rush.  In
sub-state 2 (+0x3BC) the line the player typed is the number of the
armour he wants (1 to 15, "?" shows the list); the price is shown and
the shop waits for "Y" or "N".  Otherwise this is the shop menu: "Q" or
"R" leaves (through the main menu when the player has used up the day's
armour turns), "S" offers to sell the armour he wears, "B" asks which
armour to buy and "Y" or "V" shows the armour list.  Always returns 1.
*/
#else
/*
The armour shop, driven by the player's state word (+0x27B).  It is the
weapon shop's twin, with a shop girl behind the counter.  In state
0x32 the player has been offered half the price of his armour: on "Y"
the armour is taken, the money (half of the price, +0x255) is added to
the gold in the channel record (+0x6D), the armour name is set to
"Nothing!", its defence (+0x259) is taken off the armour figure (+0x75)
and the armour number (+0x98) is cleared; on "N" she is understanding.
In state 0x46 the player has chosen armour to buy: on "Y" the purchase is
made unless he already wears armour (+0x98) or lacks the gold, in which
case a refusal is shown; on "N" she tells him there is no rush.  In
sub-state 2 (+0x3BC) the line the player typed is the number of the
armour he wants (1 to 15, "?" shows the list); the price is shown and
the shop waits for "Y" or "N".  Otherwise this is the shop menu: "Q" or
"R" leaves (through the main menu when the player has used up the day's
armour turns), "S" offers to sell the armour he wears, "B" asks which
armour to buy and "Y" or "V" shows the armour list.  Always returns 1.
*/
#endif
/* The armour shop, driven by the player's state word (+0x27B). */
int armour_shop(void) /* armour shop                          */
{
  int n;
  char name[30]; /* display name of the armour on offer */
  char gold[16]; /* gold involved in the transaction or award */

  if (curplr->state == 50) {
    /* selling: waiting for the answer to the girl's offer */
    if (curplr->draw_screen == 1) {
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* the answer is in: leave the state and redraw the screen */
      curplr->state = 0;
      set_menu_keys_for_state();
      /* "Y": the shop buys the armour for half its price */
      if (buf9c12[0] == 'Y') {
        armour_table(chan_a->armour_num, name, &curplr->item_price,
                     &curplr->item_power);
        prf(
            colour_to_ansi_buf1("\n\n  `$\"Good doing business with you!\"`6"
                                " the girl takes your armour\n"));
        prf(colour_to_ansi_buf1("  and gives you the money.\n"));
        /* pay the player and leave him with "Nothing!" */
        chan_a->gold += curplr->item_price / 2L;
        chan_a->armour_len = copy_text_return_len(chan_a->armour, "Nothing!");
        chan_a->defense = chan_a->defense - curplr->item_power;
        chan_a->armour_num = 0;
      }
      /* "N": the girl is understanding */
      if (buf9c12[0] == 'N') {
        prf(
            colour_to_ansi_buf1("\n\n `$\"That's ok.  Your armour probably"
                                " has sentimental value to you.\"\n"));
      }
      show_prompt_with_figures(usrnum);
      return (1);
    }
  } else if (curplr->state == 70) {
    /* buying: waiting for the answer to the girl's price */
    if (curplr->draw_screen == 1) {
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* the answer is in: leave the state and redraw the screen */
      curplr->state = 0;
      set_menu_keys_for_state();
      if (buf9c12[0] == 'Y') {
        /* he cannot wear two suits */
        if (chan_a->armour_num != 0) {
          prf(
              colour_to_ansi_buf1("\n\n  `$\"You are already wearing armour!\""
                                  " `6Paula grins, `$\"And you can't\n"));
          prf(colour_to_ansi_buf1("  wear two!\"\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        }
        /* he cannot pay for it */
        else if (chan_a->gold < curplr->item_price) {
          prf(
              colour_to_ansi_buf1("\n\n  `$\"I'm sorry, but you seem to be"
                                  " lacking funds at the\n  moment.\" `6the"
                                  " girl tells you.\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        } else {
          /* he can: take the money and hand over the armour */
          n = curplr->item_num;
          armour_table(n, name, &curplr->item_price, &curplr->item_power);
          prf(
              colour_to_ansi_buf1("\n\n  `$\"Wonderful!\"`6 the girl takes your"
                                  " money, and helps you\n"));
          prf(colour_to_ansi_buf1("  into your new armour.\n"));
          /* pay, and put on the armour */
          chan_a->gold -= curplr->item_price;
          chan_a->armour_len = copy_text_return_len(chan_a->armour, name);
          chan_a->defense = chan_a->defense + curplr->item_power;
          chan_a->armour_num = curplr->item_num;
          usrptr->substt = 282;
          set_menu_keys_for_state();
          show_prompt_with_figures(usrnum);
          return (1);
        }
      } else {
        /* "N": no rush */
        if (buf9c12[0] == 'N') {
          prf(
              colour_to_ansi_buf1("\n\n  `$\"Ok!  No rush!\"`6 the girl"
                                  " smiles.\n"));
        }
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
  } else if (curplr->input_mode == 2) {
    /* the armour number has been typed */
    if (margv[0][0] == '?') {
      prfmsg(ABBUY);
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      /* the armour number that was typed */
      n = (int)atol(margv[0]);
      /* not armour: back to the menu */
      if ((n < 1) | (n > 15)) {
        set_menu_keys_for_state();
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 1;
        return (1);
      } else {
        armour_table(n, name, &curplr->item_price, &curplr->item_power);
        /* remember the choice and quote its price */
        curplr->item_num = n;
        prfmsg(ABHEAD);
        strcpy(gold, format_with_commas(curplr->item_price));
        prf(colour_to_ansi_buf1("  `$\"Hmmm...I will sell you a nice`% %s`$"
                                " for %s.\n  Agreed, friend?\"\n"),
            name, gold);
        curplr->state = 70;
        curplr->prompt_msg = 103;
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 1;
        strcpy(curplr->menu_keys, "NY");
        return (1);
      }
    }
  } else {
    /* the shop menu */
    /* the menu: show it, then act on the letter typed */
    usrptr->substt = 98;
    set_menu_keys_for_state();
    if (curplr->draw_screen == 1) {
      prfmsg(ABDUL, colour_to_ansi_buf1(curplr->name));
      show_prompt_with_figures(usrnum);
      curplr->draw_screen = 0;
      return (1);
    } else {
      /* "Q" or "R": leave the shop */
      if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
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
      }
      /* "S": offer to sell the armour he wears */
      else if (buf9c12[0] == 'S') {
        if (chan_a->armour_num == 0) {
          prfmsg(ABHEAD);
          prf(
              colour_to_ansi_buf1("  `$\"You silly kidder!!\" `6Paula laughs,"
                                  " `$\"You don't have\n"));
          prf(colour_to_ansi_buf1("  any armour to sell!\"\n"));
          show_prompt_with_figures(usrnum);
          return (1);
        } else {
          /* the offer is half the price */
          armour_table(chan_a->armour_num, name, &curplr->item_price,
                       &curplr->item_power);
          prfmsg(ABHEAD);
          strcpy(gold, format_with_commas(curplr->item_price / 2L));
          prf(colour_to_ansi_buf1("  `$\"I will buy that`% %s`$ for %s."
                                  "  Sound ok?\"\n"),
              name, gold);
          curplr->state = 50;
          curplr->prompt_msg = 104;
          show_prompt_with_figures(usrnum);
          strcpy(curplr->menu_keys, "NY");
          return (1);
        }
      }
      /* "B": ask which armour he wants to buy */
      else if (buf9c12[0] == 'B') {
        prfmsg(ABBUY);
        curplr->prompt_msg = 101;
        show_prompt_with_figures(usrnum);
        curplr->input_mode = 2;
        return (1);
      }
      /* "Y" or "V": show the armour list */
      else if ((buf9c12[0] == 'Y') | (buf9c12[0] == 'V')) {
        show_status_with_skills();
        show_prompt_with_figures(usrnum);
        return (1);
      }
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
Kid mode test.  Returns 1 when the user's age (from his account record)
is not above the kid-mode age limit kept in the configuration record at
+0x170 (the sysop sets it, 12 by default), otherwise 0.  The flirting
menus use it to refuse the bolder options to a young user.  It reads no
data of its own module, so it has no frame and loads no data segment.
*/
/* Kid mode test. */
char user_is_kid(void) /* kid mode test                         */
#else
/*
Kid mode test.  Returns 1 when the user's age (from his account record)
is not above the kid-mode age limit kept in the configuration record at
+0x170 (the sysop sets it, 12 by default), otherwise 0.  The flirting
menus use it to refuse the bolder options to a young user.  It reads no
data of its own module, so it has no frame and loads no data segment.
*/
/* Kid mode test. */
int user_is_kid(void) /* kid mode test                         */
#endif
{
#ifdef GCWINNT
  if (usaptr->age > lordcfg.kid_age)
    return 0;
  return 1;
#else
  return (usaptr->age > lordcfg.kid_age ? 0 : 1);
#endif
}

#ifdef GCWINNT
/*
The answer to a piece of romantic mail.  The reply states of the
player record (+0x27B) are 0x3E9 flirt, 0x3EA kiss, 0x3EB dinner, 0x3EC
a night at the inn and 0x3ED a proposal (the question-file reader sets
them from the mail's last line); +0x281 is the list number of the
player who sent the mail.  On the first call (+0x3BA is 1) the sender
is read and shown, the sender's pronoun is chosen and the prompt for
the act is printed; the two answer keys are stored in the hot-key
field (+0x192) and +0x3BA is cleared.  The line the sender's looks
were described into is never shown, and the capitalised pronoun is
never used: both are kept as the original has them.
On the next call the key is in the first byte of the input buffer.
Key A refuses: a reply mail goes to the sender's mail file, the sender
loses the act's points times the sender's level (never below 1) and the
sysop log notes the snub (not for a flirt or a kiss).  Key B accepts:
the reply is friendlier, the sender gains the same points, dinner and a
night at the inn are logged, and the inn adds one to the visit count at
+0xA6 of both players.  A proposal is a wedding (both records get each
other's account number at +0xD0, the log records it and no points
change hands) unless the sender is already married (list +0x46 is not
-1): then the mail only complains and no points change hands either.
Every answer ends with the same prompt message, the hot keys back to a new
line and the reply state cleared; the target account (+0x277), which
is borrowed for the sender, is put back.  Always returns 1.
*/
#else
/*
The answer to a piece of romantic mail.  The reply states of the
player record (+0x27B) are 0x3E9 flirt, 0x3EA kiss, 0x3EB dinner, 0x3EC
a night at the inn and 0x3ED a proposal (the question-file reader sets
them from the mail's last line); +0x281 is the list number of the
player who sent the mail.  On the first call (+0x3BA is 1) the sender
is read and shown, the sender's pronoun is chosen and the prompt for
the act is printed; the two answer keys are stored in the hot-key
field (+0x192) and +0x3BA is cleared.  The line the sender's looks
were described into is never shown, and the capitalised pronoun is
never used: both are kept as the original has them.
On the next call the key is in the first byte of the input buffer.
Key A refuses: a reply mail goes to the sender's mail file, the sender
loses the act's points times the sender's level (never below 1) and the
sysop log notes the snub (not for a flirt or a kiss).  Key B accepts:
the reply is friendlier, the sender gains the same points, dinner and a
night at the inn are logged, and the inn adds one to the visit count at
+0xA6 of both players.  A proposal is a wedding (both records get each
other's account number at +0xD0, the log records it and no points
change hands) unless the sender is already married (list +0x46 is not
-1): then the mail only complains and no points change hands either.
Every answer ends with the same prompt message, the hot keys back to a new
line and the reply state cleared; the target account (+0x277), which
is borrowed for the sender, is put back.  Always returns 1.
*/
#endif
/* The answer to a piece of romantic mail. */
int answer_romantic_mail(void) /* answer a piece of romantic mail     */
{
  char pron[10];    /* a pronoun for the sender       */
  char who[10];     /* capitalised pronoun (not used) */
  long xp;          /* experience points of the act   */
  int save_acct;    /* account to put back at exit    */
  char path[100];   /* the other player's mail file   */
  char text[200];   /* one line of the reply mail     */
  char logtxt[200]; /* one line of the log file       */

  save_acct = curplr->acct_b;
  curplr->acct_b = curplr->mail_acct;
  curplr->prompt_msg = 83;
  strcpy(curplr->menu_keys, "AB");
  if (curplr->draw_screen == 1) {
    /* first call: show the other player and ask for the answer */
    read_player_record();
    /* (sic) the sender's looks are described but never shown */
    describe_looks(chan_b->sex, chan_b->charm, text);
    prf(colour_to_ansi_buf1("\n  "));
    /* pronouns of the sender (the second is never used) */
    if (lordlist[curplr->mail_acct].sex == 0) {
      strcpy(pron, "him");
    } else {
      strcpy(pron, "her");
    }
    if (lordlist[curplr->mail_acct].sex == 0) {
      strcpy(who, "He");
    } else {
      strcpy(who, "She");
    }
    /* the prompt of the act that was asked about */
    if (curplr->state == 1001) {
      prfmsg(FLIRT1, pron, pron);
    }
    if (curplr->state == 1002) {
      prfmsg(FLIRT2, pron, pron);
    }
    /* the reply text depends on the kind of mail received */
    if (curplr->state == 1003) {
      prfmsg(FLIRT3, pron, pron);
    }
    if (curplr->state == 1004) {
      prfmsg(FLIRT4, pron, pron);
    }
    if (curplr->state == 1005) {
      prfmsg(FLIRT5, pron, pron);
    }
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT
    curplr->acct_b = save_acct;
    return 1;
#endif
  } else if (buf9c12[0] == 'A') {
    /* the answer is no: header of the reply mail */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->mail_acct);
#else
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->mail_acct);
#endif
    sprintf(text, "\n `5 ** Romantic Mail Return from `#%s`5 **\n",
            curplr->name);
    append_text_to_file(text, path);
    append_text_to_file(
        "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
        "-=-=-=-=-=-=-=-=-\n",
        path);
    /* one snub for each act: the text, the points, the log */
    if (curplr->state == 1001) {
      /* flirt refused: tell the player, write the sender's mail */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prf(colour_to_ansi_buf1("\n\n  `2How cruel - but %s had it c"
                              "oming.\n"),
          pron);
      sprintf(text, "  `0%s `2ignores you!  You are snubbed good!\n\n",
              curplr->name);
      xp = 5L;
    }
    if (curplr->state == 1002) {
      /* kiss refused */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prf(colour_to_ansi_buf1("\n\n  `2You decide you'd rather kis"
                              "s a troll.\n"),
          pron);
      sprintf(text,
              "  `0%s `2ignores you!  You are snubbed really good!\n"
              "\n",
              curplr->name);
      xp = 10L;
    }
    if (curplr->state == 1003) {
      /* dinner refused: also logged for the sysop */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "boy");
      } else {
        strcpy(pron, "girl");
      }
      prf(colour_to_ansi_buf1("\n\n  `2As if a %s like this has an"
                              "ything to offer!\n"),
          pron);
      sprintf(text,
              "  `0%s `2laughs in your face!  You are snubbed terrib"
              "ly.\n\n",
              curplr->name);
      xp = 20L;
      sprintf(logtxt, "  `0%s`2 refused to dine with `2%s`2!\n", curplr->name,
              lordlist[curplr->mail_acct].name);
      /* write the line to the sysop log */
      append_to_lognow_file(logtxt);
      log_separator_line();
    }
    if (curplr->state == 1004) {
      /* night at the inn refused: two mail lines, then the log */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "guy");
      } else {
        strcpy(pron, "chick");
      }
      prf(colour_to_ansi_buf1("\n\n  `2Shyeah, this %s is dreamin'"
                              "!\n"),
          pron);
      sprintf(text,
              "  `0%s `2laughs in your face!  You are snubbed the wo"
              "rst you\n",
              curplr->name);
      append_text_to_file(text, path);
      sprintf(text, "  have ever been snubbed before in your live.\n\n",
              curplr->name);
      /* the sender's experience change is 50 points for each level */
      xp = 50L;
      sprintf(logtxt, "  `0%s`2 got `bseriously `2snubbed by `2%s`2!\n",
              lordlist[curplr->mail_acct].name, curplr->name);
      /* write the line to the sysop log */
      append_to_lognow_file(logtxt);
      log_separator_line();
    }
    if (curplr->state == 1005) {
      /* proposal refused: logged for the sysop */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prf(colour_to_ansi_buf1("\n\n  `2Was %s joking?  Gawd!\n"), pron);
      sprintf(text, "  `0%s `2laughs in your face!  You are heartbroken.\n",
              curplr->name);
      xp = 50L;
      sprintf(logtxt,
              "  `r4  `r0  `0%s`2 refuses `0%s`2's marriage proposal"
              "!  `r4  `r0\n",
              curplr->name, lordlist[curplr->acct_b].name);
      /* write the line to the sysop log */
      append_to_lognow_file(logtxt);
      log_separator_line();
    }
    /* the sender loses points times level, never below one */
    append_text_to_file(text, path);
    sprintf(text, "  `2You `4LOSE `0%s`2 experience points!\n",
            l2as(xp * lordlist[curplr->mail_acct].level));
    append_text_to_file(text, path);
    /* tell the player the sender is being saved */
    if (lordlist[curplr->mail_acct].sex == 0) {
      strcpy(pron, "HIM");
    } else {
      strcpy(pron, "HER");
    }
    prf(colour_to_ansi_buf1("\n`%  ** WRITING %s BACK **\n"), pron);
    xp = xp * lordlist[curplr->mail_acct].level;
    read_player_record();
    chan_b->experience -= xp;
    if (chan_b->experience < 1L) {
      chan_b->experience = 1L;
    }
#ifdef GCWINNT

#else
  save_sender:
#endif
    save_player_from_chan_b();
  announce:
    /* tell the player and leave the reply state */
    prfmsg(JABP2);
    curplr->prompt_msg = 125;
    strcpy(curplr->menu_keys, "\n");
    curplr->state = 0;
#ifdef GCWINNT
    curplr->acct_b = save_acct;
    return 1;
#endif
  } else if (buf9c12[0] == 'B') {
    /* the answer is yes: header of the reply mail */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->mail_acct);
#else
    sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->mail_acct);
#endif
    sprintf(text, "\n  `5** Romantic Mail Return from `#%s `5**\n",
            curplr->name);
    append_text_to_file(text, path);
    append_text_to_file(
        "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-="
        "-=-=-=-=-=-=-=-=-\n",
        path);
    /* one friendly reply for each act */
    if (curplr->state == 1001) {
      /* flirt returned */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prf(colour_to_ansi_buf1("\n\n  `2You casually flirt back.\n"), pron);
      sprintf(text, "  `0%s `2smiles back, encouragingly!\n\n", curplr->name);
      xp = 5L;
    }
    if (curplr->state == 1002) {
      /* kiss returned */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prf(colour_to_ansi_buf1("\n\n  `2You willingly oblige.\n"), pron);
      sprintf(text, "  `0%s `2gives you a big wet kiss!\n\n", curplr->name);
      xp = 10L;
    }
    if (curplr->state == 1003) {
      /* dinner accepted: mail lines, then the log */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "his");
      } else {
        strcpy(pron, "her");
      }
      prf(colour_to_ansi_buf1("\n\n  `2Yearning more for %s compan"
                              "y than food, you agree.\n"),
          pron);
      /* tell the sender by mail */
      sprintf(text, "  `0%s `2Agrees to go to dinner with you!\n",
              curplr->name);
      append_text_to_file(text, path);
      sprintf(text,
              "\n  You both have a wonderful time, and learn much fr"
              "om each other.\n\n",
              curplr->name);
      /* the sender's experience change is 20 points for each level */
      xp = 20L;
      sprintf(logtxt, "  `0%s`2 agrees to have dinner with `0%s`2!\n",
              curplr->name, lordlist[curplr->mail_acct].name);
      /* write the line to the sysop log */
      append_to_lognow_file(logtxt);
      log_separator_line();
    }
    if (curplr->state == 1004) {
      /* night at the inn accepted: the game text for both players */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "he");
      } else {
        strcpy(pron, "she");
      }
      prfmsg(ROMLAID1, colour_to_ansi_buf1(lordlist[curplr->mail_acct].name),
             colour_to_ansi_buf2(lordlist[curplr->mail_acct].name), pron, pron);
      /* tell the sender by mail */
      sprintf(text, "  `0%s `2agrees to sleep with you!\n", curplr->name);
      append_text_to_file(text, path);
      sprintf(text,
              "\n  You both have a wonderfully sweaty time, and lear"
              "n very little\n",
              curplr->name);
      append_text_to_file(text, path);
      sprintf(text, "  from each other. (but you had fun!)\n\n", curplr->name);
      xp = 50L;
      /* one more night at the inn for both players */
      chan_a->romance_count++;
      read_player_record();
      chan_b->romance_count++;
      save_player_from_chan_b();
      sprintf(logtxt, "  `0%s`2 went up to `0%s`2's room at the Inn!\n",
              curplr->name, lordlist[curplr->mail_acct].name);
      /* write the line to the sysop log */
      append_to_lognow_file(logtxt);
      log_separator_line();
    }
    /* a proposal is answered with a wedding or a complaint */
    if (curplr->state == 1005) {
      /* the sender is married already: no wedding */
      if (lordlist[curplr->acct_b].spouse != -1) {
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pron, "cad");
        } else {
          strcpy(pron, "whore");
        }
        prf(colour_to_ansi_buf1("\n\n  `2That %s is already mar"
                                "ried!  You are quite disgusted"
                                ".\n"),
            pron);
        /* tell the sender by mail that the answer was no */
        sprintf(text, "  `0%s `2agrees to marry you!\n", curplr->name);
        append_text_to_file(text, path);
        sprintf(text,
                "\n  `4Uh oh!  `2You are already wed to another."
                "  Your fickle\n");
        append_text_to_file(text, path);
        sprintf(text, "  heart has ruined everything.\n\n", curplr->name);
        append_text_to_file(text, path);
        sprintf(logtxt,
                "  `r4  `r0  `0%s`2 attempts to love two people b"
                "ut fails!  `r4  `r0\n",
                lordlist[curplr->mail_acct].name);
        /* write the line to the sysop log */
        append_to_lognow_file(logtxt);
        log_separator_line();
        /* tell the player the sender is being saved */
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pron, "HIM");
        } else {
          strcpy(pron, "HER");
        }
        prf(colour_to_ansi_buf1("\n`%  ** WRITING %s BACK **\n"), pron);
#ifdef GCWINNT
        goto announce; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (announce). */
#else
        goto announce;
#endif
      } else {
        /* the wedding: tell the player, the sender and the log */
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pron, "he");
        } else {
          strcpy(pron, "she");
        }
        if (chan_a->sex == 0) {
          prfmsg(ROMMARM, colour_to_ansi_buf1(lordlist[curplr->mail_acct].name),
                 colour_to_ansi_buf2(lordlist[curplr->mail_acct].name), pron,
                 pron);
        } else {
          prfmsg(ROMMARF, colour_to_ansi_buf1(lordlist[curplr->mail_acct].name),
                 colour_to_ansi_buf2(lordlist[curplr->mail_acct].name), pron,
                 pron);
        }
        /* tell the sender by mail, then the log line */
        sprintf(text, "  `0%s `2agrees to marry you!\n", curplr->name);
        append_text_to_file(text, path);
        sprintf(text,
                "\n  The wedding is simple, but beautiful.  Your"
                " significant other\n");
        append_text_to_file(text, path);
        sprintf(text,
                "  stands elequently beside you, as you exchange "
                "vows.\n\n",
                curplr->name);
        append_text_to_file(text, path);
        sprintf(text,
                "  Knowing the Elders don't take marriage lightly"
                ", you hope it will last.\n\n",
                curplr->name);
        append_text_to_file(text, path);
        sprintf(logtxt,
                "  `r4  `r0  `0%s`2 and `0%s`2 are married!  `r4 "
                " `r0\n",
                curplr->name, lordlist[curplr->mail_acct].name);
        /* write the line to the sysop log */
        append_to_lognow_file(logtxt);
        log_separator_line();
        /* tell the player the sender is being saved */
        if (lordlist[curplr->mail_acct].sex == 0) {
          strcpy(pron, "HIM");
        } else {
          strcpy(pron, "HER");
        }
        prf(colour_to_ansi_buf1("\n`%  ** WRITING %s BACK **\n"), pron);
        /* both records now name the other as the spouse */
        read_player_record();
        chan_b->spouse = curplr->acct;
        save_player_from_chan_b();
        refresh_list_from_chan_b();
        chan_a->spouse = curplr->acct_b;
#ifdef GCWINNT
        goto announce; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (announce). */
#else
        goto announce;
#endif
      }
    } else {
      /* the sender gains points times level */
      append_text_to_file(text, path);
      sprintf(text, "  `2You receive `0%s`2 experience points!\n",
              l2as(xp * lordlist[curplr->mail_acct].level));
      append_text_to_file(text, path);
      /* tell the player the sender is being saved */
      if (lordlist[curplr->mail_acct].sex == 0) {
        strcpy(pron, "HIM");
      } else {
        strcpy(pron, "HER");
      }
      prf(colour_to_ansi_buf1("\n`%  ** WRITING %s BACK **\n"), pron);
      /* the sender gains or loses experience, never below 1 */
      xp = xp * lordlist[curplr->mail_acct].level;
      read_player_record();
      chan_b->experience += xp;
      if (chan_b->experience < 1L) {
        chan_b->experience = 1L;
      }
#ifdef GCWINNT
      save_player_from_chan_b();
      goto announce; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (announce). */
#else
      goto save_sender;
#endif
    }
  }
  curplr->acct_b = save_acct;
  return (1);
}

#ifdef GCWINNT
/*
The last step of the romance menu: the player has picked an act (state
0x12D flirt, 0x12E kiss, 0x12F dinner, 0x130 a night at the inn, 0x131
proposal) and now types the words that go with it (sub-state 0x52,
prompt ROMFIN).  On the first call (+0x3BA is 1) only the prompt is
shown and +0x3BA is cleared; on the next call the line the player typed
is used.  A line shorter than three
characters is refused ("that is not going to work") and the player is
sent back to the typing state (+0x3BC is 1).  Otherwise a message is
appended to the other player's mail file (RTSLORD<n>\MAIL<account>.DAT,
account number at +0x277): a header with the sender's game name, a
dashed line, the act's own line (with "him" or "her" taken from the sex
byte of the current player's channel record, +0xA2, for the acts that
name a person), the words typed, and a last line that starts with a
letter for the act (T, Y, U, I or O) and holds the sender's account
number.  The target account is then cleared (+0x277 is -1), the
channel record byte at +0xE8 is set to 5 and "romantic mail sent" is
shown.  Always returns 1.
*/
#else
/*
The last step of the romance menu: the player has picked an act (state
0x12D flirt, 0x12E kiss, 0x12F dinner, 0x130 a night at the inn, 0x131
proposal) and now types the words that go with it (sub-state 0x52,
prompt ROMFIN).  On the first call (+0x3BA is 1) only the prompt is
shown and +0x3BA is cleared; on the next call the line the player typed
is used.  A line shorter than three
characters is refused ("that is not going to work") and the player is
sent back to the typing state (+0x3BC is 1).  Otherwise a message is
appended to the other player's mail file (RTSLORD<n>\MAIL<account>.DAT,
account number at +0x277): a header with the sender's game name, a
dashed line, the act's own line (with "him" or "her" taken from the sex
byte of the current player's channel record, +0xA2, for the acts that
name a person), the words typed, and a last line that starts with a
letter for the act (T, Y, U, I or O) and holds the sender's account
number.  The target account is then cleared (+0x277 is -1), the
channel record byte at +0xE8 is set to 5 and "romantic mail sent" is
shown.  Always returns 1.
*/
#endif
/* Send the selected romantic action to its recipient as game mail. */
int send_romantic_mail(void) /* mail the romantic act to the target  */
{
  char text[400]; /* one line of the mail          */
  char path[100]; /* the target's mail file        */
  char pron[20];  /* "him", "her" or "his"         */

  usrptr->substt = 82;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first call: show the prompt and wait for the words */
    prf("\n");
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    curplr->input_mode = 2;
#ifdef GCWINNT
    return 1;
#endif
  } else {
    rstrin();
    if (strlen(margv[0]) < 3) {
      /* too short: refuse, ask again */
      prf(
          colour_to_ansi_buf1("\n`2`r0  Somehow you don't think"
                              " that is gonna work.  Maybe late"
                              "r.\n"));
    join:
      usrptr->substt = 282;
      curplr->input_mode = 1;
      set_menu_keys_for_state();
      show_prompt_with_figures(usrnum);
#ifdef GCWINNT
      return 1;
#endif
    } else {
      if (curplr->state == 301) {
        /* F: the flirt */
        /* mail file, header, dashed line */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        sprintf(text, "\n  `5Romantic mail from `#%s`5:\n", curplr->name);
        append_text_to_file(text, path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-=-=-=-=-=-\n",
            path);
        /* the act's own line */
        sprintf(text, "  `0%s `2is flirting with you!\n", curplr->name);
        append_text_to_file(text, path);
        /* the words the player typed */
        sprintf(text, "\n  `2\"`0%s`2\"\n", margv[0]);
        append_text_to_file(text, path);
        /* the last line: act letter and the sender's account */
        sprintf(text, "@T %s\n", l2as((long)curplr->acct));
        append_text_to_file(text, path);
#ifdef GCWINNT
      sent:
#endif
        /* mail sent: clear target, tell player */
        curplr->acct_b = -1;
        chan_a->mail_sent = 5;
        prf(
            colour_to_ansi_buf1("`r0\n  `%** `0ROMANTIC MAIL SE"
                                "NT `%**                       "
                                "                      "));
        prf("\n");
#ifdef GCWINNT
        goto join; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (join). */
#else
        goto join;
#endif
      } else if (curplr->state == 302) {
        /* A: the kiss */
        /* mail file, header, dashed line */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        sprintf(text, "\n  `5Romantic mail from `#%s`5:\n", curplr->name);
        append_text_to_file(text, path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-=-=-=-=-=-\n",
            path);
        if (chan_a->sex == 0) {
          strcpy(pron, "him");
        } else {
          strcpy(pron, "her");
        }
        /* the act's own line */
        sprintf(text, "  `0%s `2wants you to kiss %s!\n", curplr->name, pron);
        append_text_to_file(text, path);
        /* the words the player typed */
        sprintf(text, "\n  `2\"`0%s`2\"\n", margv[0]);
        append_text_to_file(text, path);
        /* the last line: act letter and the sender's account */
        sprintf(text, "@Y %s\n", l2as((long)curplr->acct));
        append_text_to_file(text, path);
#ifdef GCWINNT
        goto sent; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (sent). */
#else
        /* mail sent: clear target, tell player */
        curplr->acct_b = -1;
        chan_a->mail_sent = 5;
        prf(
            colour_to_ansi_buf1("`r0\n  `%** `0ROMANTIC MAIL SE"
                                "NT `%**                       "
                                "                      "));
        prf("\n");
        goto join;
#endif
      } else if (curplr->state == 303) {
        /* B: dinner */
        /* mail file, header, dashed line */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        sprintf(text, "\n  `5Romantic mail from `#%s`5:\n", curplr->name);
        append_text_to_file(text, path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-=-=-=-=-=-\n",
            path);
        if (chan_a->sex == 0) {
          strcpy(pron, "him");
        } else {
          strcpy(pron, "her");
        }
        /* the act's own line */
        sprintf(text, "  `0%s `2wants to treat you to dinner!\n", curplr->name,
                pron);
        append_text_to_file(text, path);
        /* the words the player typed */
        sprintf(text, "\n  `2\"`0%s`2\"\n", margv[0]);
        append_text_to_file(text, path);
        /* the last line: act letter and the sender's account */
        sprintf(text, "@U %s\n", l2as((long)curplr->acct));
        append_text_to_file(text, path);
#ifdef GCWINNT
        goto sent; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (sent). */
#else
        /* mail sent: clear target, tell player */
        curplr->acct_b = -1;
        chan_a->mail_sent = 5;
        prf(
            colour_to_ansi_buf1("`r0\n  `%** `0ROMANTIC MAIL SE"
                                "NT `%**                       "
                                "                      "));
        prf("\n");
        goto join;
#endif
      } else if (curplr->state == 304) {
        /* I: a night at the inn */
        /* mail file, header, dashed line */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        sprintf(text, "\n  `5Romantic mail from `#%s`5:\n", curplr->name);
        append_text_to_file(text, path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-=-=-=-=-=-\n",
            path);
        if (chan_a->sex == 0) {
          strcpy(pron, "him");
        } else {
          strcpy(pron, "her");
        }
        /* the act's own line */
        sprintf(text,
                "  `0%s `2wants you to join %s in a night o"
                "f\n",
                curplr->name, pron);
        append_text_to_file(text, path);
        if (chan_a->sex == 0) {
          strcpy(pron, "his");
        } else {
          strcpy(pron, "her");
        }
        sprintf(text,
                "  unbridled passion, in %s room at the Inn"
                ".\n",
                pron);
        append_text_to_file(text, path);
        /* the words the player typed */
        sprintf(text, "\n  `2\"`0%s`2\"\n", margv[0]);
        append_text_to_file(text, path);
        /* the last line: act letter and the sender's account */
        sprintf(text, "@I %s\n", l2as((long)curplr->acct));
        append_text_to_file(text, path);
#ifdef GCWINNT
        goto sent; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (sent). */
#else
        /* mail sent: clear target, tell player */
        curplr->acct_b = -1;
        chan_a->mail_sent = 5;
        prf(
            colour_to_ansi_buf1("`r0\n  `%** `0ROMANTIC MAIL SE"
                                "NT `%**                       "
                                "                      "));
        prf("\n");
        goto join;
#endif
      } else if (curplr->state == 305) {
        /* P: the proposal */
        /* mail file, header, dashed line */
#ifdef GCWINNT
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", LORD_INSTANCE, curplr->acct_b);
#else
        sprintf(path, "RTSLORD%s\\MAIL%d.DAT", GAME_NO, curplr->acct_b);
#endif
        sprintf(text, "\n  `5Romantic mail from `#%s`5:\n", curplr->name);
        append_text_to_file(text, path);
        append_text_to_file(
            "  `0-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-"
            "=-=-=-=-=-=-=-=-=-=-=-\n",
            path);
        if (chan_a->sex == 0) {
          strcpy(pron, "him");
        } else {
          strcpy(pron, "her");
        }
        /* the act's own line */
        sprintf(text, "  `0%s `2is proposing to you.\n", curplr->name, pron);
        append_text_to_file(text, path);
        /* the words the player typed */
        sprintf(text, "\n  `2\"`0%s`2\"\n", margv[0]);
        append_text_to_file(text, path);
        /* the last line: act letter and the sender's account */
        sprintf(text, "@O %s\n", l2as((long)curplr->acct));
        append_text_to_file(text, path);
#ifdef GCWINNT
        goto sent; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (sent). */
#else
        /* mail sent: clear target, tell player */
        curplr->acct_b = -1;
        chan_a->mail_sent = 5;
        prf(
            colour_to_ansi_buf1("`r0\n  `%** `0ROMANTIC MAIL SE"
                                "NT `%**                       "
                                "                      "));
        prf("\n");
        goto join;
#endif
      }
    }
  }
  return (1);
}

#ifdef GCWINNT
/*
The romance menu, shown once the player has chosen a person (the account
number is at +0x277 of the player record).  On the first call (+0x3BA is
1) it introduces the person: the game name from the list, then the
charm rating (record +0x79) with a word for it, and the list of acts
for the sex of the other player (message ROMF when the sex byte at
+0xA2 is 0, otherwise ROMM).  The "I" option (message ROMS) is listed
unless the player is a kid, and "P" (ROMB) to a player with more than
29 charm.  On later calls the key typed (buf9c12) picks the act: "N"
goes back to the street, "F" flirts (state 0x12D), "A" asks for a kiss
(0x12E), "B" buys dinner (0x12F), "I" invites the person to the room at
the inn (0x130, refused to kids) and "P" proposes (0x131, needs 30
charm).  For these acts +0x3BA is set to 1 and the typing step,
send_romantic_mail, is called and its result returned; a refusal shows
its line and the prompt.  Returns 1 in every other case.
*/
#else
/*
The romance menu, shown once the player has chosen a person (the account
number is at +0x277 of the player record).  On the first call (+0x3BA is
1) it introduces the person: the game name from the list, then the
charm rating (record +0x79) with a word for it, and the list of acts
for the sex of the other player (message ROMF when the sex byte at
+0xA2 is 0, otherwise ROMM).  The "I" option (message ROMS) is listed
unless the player is a kid, and "P" (ROMB) to a player with more than
29 charm.  On later calls the key typed (buf9c12) picks the act: "N"
goes back to the street, "F" flirts (state 0x12D), "A" asks for a kiss
(0x12E), "B" buys dinner (0x12F), "I" invites the person to the room at
the inn (0x130, refused to kids) and "P" proposes (0x131, needs 30
charm).  For these acts +0x3BA is set to 1 and the typing step,
send_romantic_mail, is called and its result returned; a refusal shows
its line and the prompt.  Returns 1 in every other case.
*/
#endif
/* The romance menu, shown once the player has chosen a person (the account
 * number is at +0x277 of the player record). */
int romance_action_menu(void) /* romance menu for the chosen person   */
{
#ifdef GCWINNT
  int result; /* outcome of the selected romantic action */

#endif
  char pron[20]; /* pronoun, text of the sex      */
  char buf[200]; /* the charm description         */

  usrptr->substt = 76;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first call: tell the player about the person he picked */
    /* the person's name */
    prfmsg(ROMGEN, colour_to_ansi_buf1(lordlist[curplr->acct_b].name));
    read_player_record();
    /* his or her charm rating and the word for it */
    if (chan_b->sex == 0) {
      strcpy(pron, "His");
    } else {
      strcpy(pron, "Her");
    }
    prf(colour_to_ansi_buf1("\n  `2%s charm rating is`% %s`2.\n"), pron,
        l2as((long)chan_b->charm));
    describe_looks(chan_b->sex, chan_b->charm, buf);
    if (chan_b->sex == 0) {
      strcpy(pron, "He");
    } else {
      strcpy(pron, "She");
    }
    prf(colour_to_ansi_buf1("\n`0  %s %s\n\n"), pron, buf);
    /* the acts to choose from */
    if (chan_b->sex == 0) {
      prfmsg(ROMF);
    } else {
      prfmsg(ROMM);
    }
    if (chan_b->sex == 0) {
      strcpy(pron, "him");
    } else {
      strcpy(pron, "her");
    }
    /* the room at the inn (not for kids) and the proposal */
    if (user_is_kid() == 0) {
      prfmsg(ROMS, pron);
    }
    if (chan_a->charm > 29) {
      prfmsg(ROMB, pron);
    }
    /* done for this call */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* "N": not now */
  if (buf9c12[0] == 'N') {
    prf(
        colour_to_ansi_buf1("\n\n  `2You decide to save your lovin'"
                            " for later.\n"));
    usrptr->substt = 282;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
  }
  /* "F", "A", "B": flirt, kiss, dinner */
  if (buf9c12[0] == 'F') {
    curplr->draw_screen = 1;
    curplr->state = 301;
    return (send_romantic_mail());
  } else if (buf9c12[0] == 'A') {
    curplr->draw_screen = 1;
    curplr->state = 302;
    return (send_romantic_mail());
  } else if (buf9c12[0] == 'B') {
    curplr->draw_screen = 1;
    curplr->state = 303;
    return (send_romantic_mail());
  }
  /* "I": a night at the inn, not for kids */
  else if (buf9c12[0] == 'I') {
    if (user_is_kid()) {
      prf(
          colour_to_ansi_buf1("\n\n  `4Kidmode Alert:  `2Your "
                              "momma wouldn't approve of that "
                              "option!\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      curplr->draw_screen = 1;
      curplr->state = 304;
      return (send_romantic_mail());
    }
  }
  /* "P": propose, needs 30 charm */
  else if (buf9c12[0] == 'P') {
    if (chan_a->charm < 30) {
      prf(
          colour_to_ansi_buf1("\n\n  `2What, propose? Maybe if you"
                              " had 30 charm...\n"));
      show_prompt_with_figures(usrnum);
      return (1);
    } else {
      curplr->draw_screen = 1;
      curplr->state = 305;
      return (send_romantic_mail());
    }
#ifdef GCWINNT
    show_prompt_with_figures(usrnum);
    /* Unreachable tail retained for the NT return-value instruction. */
    result = 1;
    (void)result;
#endif
  }
#ifdef GCWINNT
  return 1;
#else
  return (1);
#endif
}

#ifdef GCWINNT
/*
The player's own status screen with the skills (the first of the four
functions in a row).  Eleven figures of the current channel record
are formatted with thousands separators (+0x48, +0x4E, +0x69, +0x6B,
+0x6D, +0x71, +0x77, +0x75, +0x79, +0x9C and +0x9E) and the two Pascal
strings at +0x52 and +0x83 are turned into C strings; the level
(+0x7F) is turned into text and the whole line goes out as message
STATS with the game name.  Then the three skill lines follow: death
knight (+0xD6, uses left +0xD9), mystical (+0xD7, +0xDA) and thieving
(+0xD8, +0xDB).  A line is shown when the player's chosen class (+0xB3,
1 to 3) is that skill or the skill level is above zero; the level shows
as a padded number, as MASTERED above 39 and as NONE at zero.  A
fairy (player field +0x26C), a horse (+0xB4; tethered outside when the
player field +0x27B is 0xC3) and the number of children (+0xD2) are
listed when present, and the last line names the class the player is
interested in.
*/
#else
/*
The player's own status screen with the skills (the first of the four
functions in a row).  Eleven figures of the current channel record
are formatted with thousands separators (+0x48, +0x4E, +0x69, +0x6B,
+0x6D, +0x71, +0x77, +0x75, +0x79, +0x9C and +0x9E) and the two Pascal
strings at +0x52 and +0x83 are turned into C strings; the level
(+0x7F) is turned into text and the whole line goes out as message
STATS with the game name.  Then the three skill lines follow: death
knight (+0xD6, uses left +0xD9), mystical (+0xD7, +0xDA) and thieving
(+0xD8, +0xDB).  A line is shown when the player's chosen class (+0xB3,
1 to 3) is that skill or the skill level is above zero; the level shows
as a padded number, as MASTERED above 39 and as NONE at zero.  A
fairy (player field +0x26C), a horse (+0xB4; tethered outside when the
player field +0x27B is 0xC3) and the number of children (+0xD2) are
listed when present, and the last line names the class the player is
interested in.
*/
#endif
/* Display the player's attributes and class skills. */
void show_status_with_skills(void) /* show the status with skills          */
{
  long val;
  char gold[20], bank[20], f3[20], f4[20], f5[20], f6[20]; /* gold involved in the transaction or award */
  char name1[20], f7[20], name2[20], f8[20], f9[20], f10[20], f11[20]; /* name shown with the player's status and skills */
  char skill[300]; /* remaining or awarded class skill */

  /* the figures with thousands separators */
  val = chan_a->hit_points;
  strcpy(gold, format_with_commas(val));
  val = chan_a->max_hit_points;
  strcpy(bank, format_with_commas(val));
  val = chan_a->forest_fights;
  strcpy(f3, format_with_commas(val));
  val = chan_a->player_fights;
  strcpy(f4, format_with_commas(val));
  strcpy(f5, format_with_commas(chan_a->gold));
  strcpy(f6, format_with_commas(chan_a->bank_gold));
  /* the two Pascal strings become C strings */
  pascal_to_c_string(name1, chan_a->weapon_len, chan_a->weapon);
  val = chan_a->strength;
  strcpy(f7, format_with_commas(val));
  pascal_to_c_string(name2, chan_a->armour_len, chan_a->armour);
  val = chan_a->defense;
  strcpy(f8, format_with_commas(val));
  val = chan_a->charm;
  strcpy(f9, format_with_commas(val));
  val = chan_a->gems;
  strcpy(f10, format_with_commas(val));
  val = chan_a->experience;
  strcpy(f11, format_with_commas(val));
  /* the status line */
  prfmsg(STATS, colour_to_ansi_buf1(curplr->name), f11, l2as(chan_a->level),
         gold, bank, f3, f4, f5, f6, name1, f7, name2, f8, f9, f10);
  /* death knight skills */
  if ((chan_a->skill_class == 1) | ((unsigned char)chan_a->dk_skill > 0)) {
    /* the level as a padded number, MASTERED or NONE */
    strcpy(skill,
           pad_colored_text(l2as((long)(unsigned char)chan_a->dk_skill), 8));
    if ((unsigned char)chan_a->dk_skill > 39) {
      strcpy(skill, pad_colored_text("MASTERED", 8));
    }
    if ((unsigned char)chan_a->dk_skill < 1) {
      strcpy(skill, pad_colored_text("NONE", 8));
    }
    prf(colour_to_ansi_buf1("`2  Death Knight Skills: `0%s  `2Uses"
                            " Today: (`0%s`2)\n"),
        skill, l2as((long)(unsigned char)chan_a->dk_uses));
  }
  /* mystical skills */
  if ((chan_a->skill_class == 2) | ((unsigned char)chan_a->mystic_skill > 0)) {
    /* the level as a padded number, MASTERED or NONE */
    strcpy(skill, pad_colored_text(
                      l2as((long)(unsigned char)chan_a->mystic_skill), 8));
    if ((unsigned char)chan_a->mystic_skill > 39) {
      strcpy(skill, pad_colored_text("MASTERED", 8));
    }
    if ((unsigned char)chan_a->mystic_skill < 1) {
      strcpy(skill, pad_colored_text("NONE", 8));
    }
    prf(colour_to_ansi_buf1("`2  The Mystical Skills: `0%s  `2Uses"
                            " Today: (`0%s`2)\n"),
        skill, l2as((long)(unsigned char)chan_a->mystic_uses));
  }
  /* thieving skills */
  if ((chan_a->skill_class == 3) | ((unsigned char)chan_a->thief_skill > 0)) {
    /* the level as a padded number, MASTERED or NONE */
    strcpy(skill,
           pad_colored_text(l2as((long)(unsigned char)chan_a->thief_skill), 8));
    if ((unsigned char)chan_a->thief_skill > 39) {
      strcpy(skill, pad_colored_text("MASTERED", 8));
    }
    if ((unsigned char)chan_a->thief_skill < 1) {
      strcpy(skill, pad_colored_text("NONE", 8));
    }
    prf(colour_to_ansi_buf1("`2  The Thieving Skills: `0%s  `2Uses"
                            " Today: (`0%s`2)\n"),
        skill, l2as((long)(unsigned char)chan_a->thief_uses));
  }
  /* the fairy, the horse and the children */
  if (curplr->fairy != 0) {
    prf(
        colour_to_ansi_buf1("\n  `2You have a `0fairy`2 in your"
                            " pocket.\n"));
  }
  /* a horse */
  if (chan_a->horse != 0) {
    if (curplr->state == 195) {
      prf(
          colour_to_ansi_buf1("\n  `2You have a `0horse`2"
                              " tethered outside.\n"));
    } else {
      prf(colour_to_ansi_buf1("\n  `2You have a `0horse`2.\n"));
    }
  }
  /* children */
  if (chan_a->children == 1) {
    prf(colour_to_ansi_buf1("\n  `2You have a `0child`2.\n"));
  }
  if (chan_a->children > 1) {
    prf(colour_to_ansi_buf1("\n  `2You have `0%s`2 children.\n"),
        l2as(chan_a->children));
  }
  /* the class the player is interested in */
  prf("\n");
  if (chan_a->skill_class == 1) {
    prf(
        colour_to_ansi_buf1("  `2You are currently interested in"
                            " `%Death Knight `2skills.\n"));
  }
  if (chan_a->skill_class == 3) {
    prf(
        colour_to_ansi_buf1("  `2You are currently interested in"
                            " `%The Thieving `2skills.\n"));
  }
  if (chan_a->skill_class == 2) {
    prf(
        colour_to_ansi_buf1("  `2You are currently interested in"
                            " `%The Mystical `2skills.\n"));
  }
}

#ifdef GCWINNT
/*
The fairy glade (state 0x127), the healer's place in the forest.  The
first call after the player arrives (+0x27B is 0x1BC) shows the first
message and clears the field, the second (+0x3BA is 1) shows the second
message.  Then the player's key: A asks the fairy for a blessing; a
roll of 1 to 4 decides what comes of it (1: a companion, a stallion or
a mare, and a quarter more of the figure at +0x69; 2: a kiss, which
sets +0x48 to +0x4E; 3: gems, +2 at +0x9C; 4: fairy lore and
experience of level*level*10 points at +0x9E).  T tries to grab the
fairies: on a roll of 1 the hit points go down to 1, otherwise the
player catches a fairy (+0x26C is set).  Both end in the pause
message and the inn menu (state 0xD2, +0x26A is 1, +0x3BA is 1).
Always returns 1.
*/
#else
/*
The fairy glade (state 0x127), the healer's place in the forest.  The
first call after the player arrives (+0x27B is 0x1BC) shows the first
message and clears the field, the second (+0x3BA is 1) shows the second
message.  Then the player's key: A asks the fairy for a blessing; a
roll of 1 to 4 decides what comes of it (1: a companion, a stallion or
a mare, and a quarter more of the figure at +0x69; 2: a kiss, which
sets +0x48 to +0x4E; 3: gems, +2 at +0x9C; 4: fairy lore and
experience of level*level*10 points at +0x9E).  T tries to grab the
fairies: on a roll of 1 the hit points go down to 1, otherwise the
player catches a fairy (+0x26C is set).  Both end in the pause
message and the inn menu (state 0xD2, +0x26A is 1, +0x3BA is 1).
Always returns 1.
*/
#endif
/* The fairy glade (state 0x127), the healer's place in the forest. */
int fairy_glade_blessing(void) /* the fairy glade                      */
{
  int roll;     /* the die: 1 to 4 or 1 to 2     */
  char exp[20]; /* the experience, with commas   */

  usrptr->substt = 295;
  set_menu_keys_for_state();
  if (curplr->state == 444) {
    prfmsg(EVE6);
    curplr->state = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->draw_screen == 1) {
    prfmsg(EVE6A);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'A') {
    /* ask for the blessing */
    prf(
        colour_to_ansi_buf1("\n\n  `%\"Bless me!\" you implore the"
                            " small figure.\n"));
    prf(
        colour_to_ansi_buf1("\n  `0\"Very well.\" `2she agrees,"
                            " `0\"But we're still angry at you!\n"));
    prf(colour_to_ansi_buf1("\n  `0Your blessing is..."));
    /* the die decides the blessing */
#ifdef GCWINNT
    roll = random(4) + 1;
#else
    roll = (int)(rand() * 4L / 32768L) + 1;
#endif
    if (roll == 1) {
      /* a horse: the day grows longer */
      prf(
          colour_to_ansi_buf1("a companion for your travels!\n"
                              "\n"));
#ifdef GCWINNT
      if (random(2) + 1 == 1) {
#else
      if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
        prf(
            colour_to_ansi_buf1("`2  A shiny black stallion"
                                " surfaces its head in the"
                                " lake!"));
      } else {
        prf(
            colour_to_ansi_buf1("`2  A pure white mare nudges"
                                " your back!"));
      }
      prf(
          colour_to_ansi_buf1("\n\n  `%YOU FEEL THE DAY GROW"
                              " LONGER.\n"));
      chan_a->forest_fights += chan_a->forest_fights / 4;
      chan_a->horse = 1;
    } else if (roll == 2) {
      /* a kiss: the figure at +0x48 is refilled */
      prf(colour_to_ansi_buf1("a kiss from "));
      if (chan_a->sex == 0) {
        prf("Teesha!\n\n");
      } else {
        prf("Nolmar!\n\n");
      }
      prf(
          colour_to_ansi_buf1("  `2A fairy near her wordlessly"
                              " upstretches its arms to you.\n"
                              "\n"));
      prf(
          colour_to_ansi_buf1("  `%THE KISS IS STRANGELY"
                              " FULFILLING!  `2(You're"
                              " refreshed)\n"));
      chan_a->hit_points = chan_a->max_hit_points;
    } else if (roll == 3) {
      /* a sad story: gems */
      prf(colour_to_ansi_buf1("an incredibly sad story!\n\n"));
      prf(
          colour_to_ansi_buf1("  `2The small body beckons you to"
                              " lift her.  As you bring her\n"));
      prf(
          colour_to_ansi_buf1("  closer, she begins to whisper."
                              "\n\n"));
      prf(
          colour_to_ansi_buf1("  `2When she is finished, you are"
                              " sobbing as though your heart"
                              " would break.\n"));
      prf(
          colour_to_ansi_buf1("\n  `%YOUR TEARS TURN INTO GEMS"
                              " AND FALL INTO YOUR HANDS!\n"));
      chan_a->gems += 2;
    } else if (roll == 4) {
      /* fairy lore: experience */
      prf(colour_to_ansi_buf1("a forest melody!\n\n"));
      prf(
          colour_to_ansi_buf1("  `2Immediately an impish looking"
                              " lass in the back raises her"
                              " tiny\n"));
      prf(
          colour_to_ansi_buf1("  reed flute to her lips and"
                              " begins to play.\n\n"));
      prf(
          colour_to_ansi_buf1("  `2The strange sounds send"
                              " thousands of images to your"
                              " mind.\n"));
      strcpy(exp, format_with_commas(chan_a->level * chan_a->level * 10));
      chan_a->experience += chan_a->level * chan_a->level * 10;
      prf(colour_to_ansi_buf1("\n  `%YOU LEARN FAIRY LORE - AND"
                              " GET %s EXPERIENCE!\n"),
          exp);
    }
    /* every blessing ends in the inn menu */
  back_to_inn:
    usrptr->substt = 210;
    set_menu_keys_for_state();
    prfmsg(PAUSE);
    curplr->skip_forest = 1;
    curplr->draw_screen = 1;
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'T') {
    /* grab at the fairies */
    prf(
        colour_to_ansi_buf1("\n\n  `%YOU MAKE A WILD GRAB FOR THE"
                            " SMALL FIGURES!\n\n"));
    prf(
        colour_to_ansi_buf1("  `2Your hand finally connects"
                            " with..."));
    /* the toss: failure leaves 1 hit point, success a fairy */
#ifdef GCWINNT
    if (random(2) + 1 == 1) {
#else
    if ((int)(rand() * 2L / 32768L) + 1 == 1) {
#endif
      chan_a->hit_points = 1;
      prf(colour_to_ansi_buf1("`4a thornberry bush!\n"));
      prf(
          colour_to_ansi_buf1("\n  `4HIT POINTS GO DOWN..."
                              " WAAAY DOWN.\n\n"));
      prf(
          colour_to_ansi_buf1("  `2The fairy leader laughs at"
                              " you!  You slink away in"
                              " defeat.\n"));
    } else {
      prf(colour_to_ansi_buf1("`%A FAIRY!\n"));
      /* the fairy is kept in the player's pocket */
      curplr->fairy = 1;
      prf(
          colour_to_ansi_buf1("\n  `2You throw the screaming"
                              " creature in your pouch.  What"
                              " hidden\n"));
      prf(colour_to_ansi_buf1("  `2powers could it have?\n"));
      prf(
          colour_to_ansi_buf1("\n  `2You decide now would be a"
                              " splendid time to leave.\n"));
    }
#ifdef GCWINNT
    goto back_to_inn; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_inn). */
#else
    goto back_to_inn;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The brew seller (state 0x92).  The first call (+0x3BA is 1) shows the
prompt.  Afterwards the player's key picks a brew: H adds the number
typed before (brew_amount) to the figure at +0x4E, S to +0x77
and V to +0x75, each with its own message.  Then the state is set to
0x8F and the prompt is shown again.  Always returns 1.
*/
#else
/*
The brew seller (state 0x92).  The first call (+0x3BA is 1) shows the
prompt.  Afterwards the player's key picks a brew: H adds the number
typed before (brew_amount) to the figure at +0x4E, S to +0x77
and V to +0x75, each with its own message.  Then the state is set to
0x8F and the prompt is shown again.  Always returns 1.
*/
#endif
/* The brew seller (state 0x92). */
int brew_menu(void) /* the brew seller                      */
{
  if (curplr->draw_screen == 1) {
    usrptr->substt = 146;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else {
    /* H adds to the hit points, S to the strength, V to the figure at
       +0x75 */
    if (buf9c12[0] == 'H') {
      prf(
          colour_to_ansi_buf1("\n\n  `%YOU DRINK THE BREW AND"
                              " FEEL REFRESHED!\n"));
      chan_a->max_hit_points += curplr->brew_amount;
    }
    if (buf9c12[0] == 'S') {
      prf(
          colour_to_ansi_buf1("\n\n  `%YOU DRINK THE BREW AND"
                              " FEEL STRONGER!\n"));
      chan_a->strength += curplr->brew_amount;
    }
    if (buf9c12[0] == 'V') {
      prf(
          colour_to_ansi_buf1("\n\n  `%YOU DRINK THE BREW AND"
                              " YOUR SOUL REJOICES!\n"));
      chan_a->defense += curplr->brew_amount;
    }
    usrptr->substt = 143;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
  }
  return (1);
}

#ifdef GCWINNT
/*
How many gems to spend at the brew seller (state 0x91).  The first call
(+0x3BA is 1) shows the prompt for the amount.  Afterwards the line the
player typed is the amount (brew_amount); an empty line means
half of the gems (+0x9C).  An amount of zero, a negative one or more
than half of the gems is turned away with a remark and the player is
sent back to state 0x8F.  Otherwise twice the amount is taken from the
gems and the brew seller's menu follows.
*/
#else
/*
How many gems to spend at the brew seller (state 0x91).  The first call
(+0x3BA is 1) shows the prompt for the amount.  Afterwards the line the
player typed is the amount (brew_amount); an empty line means
half of the gems (+0x9C).  An amount of zero, a negative one or more
than half of the gems is turned away with a remark and the player is
sent back to state 0x8F.  Otherwise twice the amount is taken from the
gems and the brew seller's menu follows.
*/
#endif
/* How many gems to spend at the brew seller (state 0x91). */
int ask_gems_for_brew(void) /* ask for the amount of gems           */
{
#ifdef GCWINNT
  char work[200]; /* text buffer for the gem offer */
#endif
  /* first call: ask for the amount */
  if (curplr->draw_screen == 1) {
    usrptr->substt = 145;
    curplr->prompt_msg = 145;
    curplr->input_mode = 2;
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  }
  /* the amount typed, or half of the gems for an empty line */
  curplr->input_mode = 1;
#ifdef GCWINNT
  if (strlen(margv[0]) == 0) {
    curplr->brew_amount = chan_a->gems / 2;
  } else {
    curplr->brew_amount = (int)atol(margv[0]);
  }
#else
  curplr->brew_amount =
      (strlen(margv[0]) == 0) ? chan_a->gems / 2 : (int)atol(margv[0]);
#endif
  /* nothing, a negative amount or too many gems: turned away */
  if (curplr->brew_amount == 0) {
    prf(
        colour_to_ansi_buf1("\n  `5\"Then why did you ask me about"
                            " them, jackass?!\"\n"));
  back_to_menu:
    usrptr->substt = 143;
    curplr->input_mode = 1;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return (1);
  }
  /* a negative number is refused */
  if (curplr->brew_amount < 0) {
    prf(
        colour_to_ansi_buf1("\n  `5\"Like I'm really going to give"
                            " you a negative amount, idiot!\"\n"));
#ifdef GCWINNT
    goto back_to_menu; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_menu). */
#else
    goto back_to_menu;
#endif
  }
  /* more than half of the gems is refused */
  if (curplr->brew_amount > chan_a->gems / 2) {
    prf(
        colour_to_ansi_buf1("\n  `5\"You don't have enough `#Gems"
                            " `5kid.  Go find some more.\"\n"));
#ifdef GCWINNT
    goto back_to_menu; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (back_to_menu). */
#else
    goto back_to_menu;
#endif
  }
  /* the brew costs twice the amount */
  chan_a->gems -= curplr->brew_amount + curplr->brew_amount;
  curplr->draw_screen = 1;
  return (brew_menu());
}

#ifdef GCWINNT
/*
The Red Dragon's lair (the first of the four functions in a row).
Sets the sub-state to 0xFA and its menu keys.  On the first call
(+0x3BA is 1) the lair prompt DRAGON is shown and +0x3BA is cleared.
Otherwise the key typed is tested: A (attack) fills the monster record
of the current player with the dragon (name "The Red Dragon", attack
text "Scorching Flame", death text "The earth shakes as the mighty
beast falls.", the figures at +0x3FB 2000, +0x3FF 1000, +0x441 1000,
+0x445 15000, +0x4AE and the opponent account +0x277 cleared to -1),
shows the dragon's greeting DRAGHI, sets flag +0x7B of the channel
record and sub-state 0xEE and flushes the output.  One time in ten the
dragon surprises the player and hits back first (the game ends when the
player's hit points, +0x48 of the channel record, drop below one);
otherwise the player gets the first strike.  R (retreat) says the
player wisely departs and returns to sub-state 0xD2.  Any other key
leaves the function without setting a return value (the original has
no return statement there).
*/
#else
/*
The Red Dragon's lair (the first of the four functions in a row).
Sets the sub-state to 0xFA and its menu keys.  On the first call
(+0x3BA is 1) the lair prompt DRAGON is shown and +0x3BA is cleared.
Otherwise the key typed is tested: A (attack) fills the monster record
of the current player with the dragon (name "The Red Dragon", attack
text "Scorching Flame", death text "The earth shakes as the mighty
beast falls.", the figures at +0x3FB 2000, +0x3FF 1000, +0x441 1000,
+0x445 15000, +0x4AE and the opponent account +0x277 cleared to -1),
shows the dragon's greeting DRAGHI, sets flag +0x7B of the channel
record and sub-state 0xEE and flushes the output.  One time in ten the
dragon surprises the player and hits back first (the game ends when the
player's hit points, +0x48 of the channel record, drop below one);
otherwise the player gets the first strike.  R (retreat) says the
player wisely departs and returns to sub-state 0xD2.  Any other key
leaves the function without setting a return value (the original has
no return statement there).
*/
#endif
/* Handle the menu that leads into the Red Dragon encounter. */
int red_dragon_lair_menu(void) /* the Red Dragon's lair                */
{
  /* the lair is sub-state 0xFA */
  usrptr->substt = 250;
  set_menu_keys_for_state();
  if (curplr->draw_screen == 1) {
    /* first call: show the lair prompt */
    prfmsg(DRAGON);
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    return (1);
  } else if (buf9c12[0] == 'A') {
    /* attack: fill the monster record with the dragon */
    strcpy(curplr->foe_name, "`4The Red Dragon`2");
    strcpy(curplr->foe_attack, "`bScorching Flame`2");
    strcpy(curplr->foe_death_text,
           "The earth shakes as the mighty beast falls.");
    /* the dragon's figures (hit points and strength) */
    curplr->foe_strength = 2000L;
    curplr->foe_gold = 1000L;
    curplr->foe_exp = 1000L;
    curplr->foe_hp = 15000L;
    curplr->foe_defense = 0;
    curplr->acct_b = -1;
    /* greet the player and start the fight */
    prfmsg(DRAGHI);
    chan_a->dragon_fought = 1;
    usrptr->substt = 238;
    curplr->draw_screen = 1;
    flush_output(usrnum);
    /* one time in ten the dragon strikes first */
#ifdef GCWINNT
    if (random(10) == 1) {
#else
    if ((int)(rand() * 10L / 32768L) == 1) {
#endif
      prf(colour_to_ansi_buf1("  `0%s `2surprises you!\r\r"), curplr->foe_name);
      monster_hits_back();
      if (chan_a->hit_points < 1) {
        return (resolve_fight_outcome());
      }
    } else {
      prf(colour_to_ansi_buf1(
          "  `2Your skill allows you to get the first strike.\r\r"));
    }
    return (fight_round_key_command());
  } else if (buf9c12[0] == 'R') {
    /* retreat: say so and go back to the main menu state */
    prf(colour_to_ansi_buf1(
        "\n\n  `2You deem it wise to depart this wicked place.\n"));
    usrptr->substt = 210;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    return (1);
  }
}

#ifdef GCWINNT
/*
The question "make an announcement?" (sub-state 0x70, prompt MAKEANN).
On the first call (+0x3BA is 1) the prompt is shown and +0x3BA cleared.
N returns to the sub-state saved at +0x229 and shows its prompt.  Y
builds the announcement file name RTSLORD<n>\TEMP<account>.TMP,
deletes any old file of that name, writes the first line " <game name>
announces:" into it (append_text_to_file appends a line to a file), keeps the
file name in the text buffer at +0x201, sets the flag at +0x22B and
hands the player over to the message text editor.  Always returns 1.
*/
#else
/*
The question "make an announcement?" (sub-state 0x70, prompt MAKEANN).
On the first call (+0x3BA is 1) the prompt is shown and +0x3BA cleared.
N returns to the sub-state saved at +0x229 and shows its prompt.  Y
builds the announcement file name RTSLORD<n>\TEMP<account>.TMP,
deletes any old file of that name, writes the first line " <game name>
announces:" into it (append_text_to_file appends a line to a file), keeps the
file name in the text buffer at +0x201, sets the flag at +0x22B and
hands the player over to the message text editor.  Always returns 1.
*/
#endif
/* The question "make an announcement?" (sub-state 0x70, prompt MAKEANN). */
int ask_make_announcement(void) /* ask whether to make an announcement  */
{
  char path[200]; /* the temporary file name       */
  char text[200]; /* the first line of the file    */

  usrptr->substt = 112;
  if (curplr->draw_screen == 1) {
    /* first call: show the prompt */
    prfmsg(MAKEANN);
    set_menu_keys_for_state();
    curplr->draw_screen = 0;
  } else if (buf9c12[0] == 'N') {
    /* N: back to where the player came from */
    usrptr->substt = curplr->message_substt;
    set_menu_keys_for_state();
    prf("\n");
    show_prompt_with_figures(usrnum);
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'Y') {
    /* Y: start the announcement file and the text editor */
#ifdef GCWINNT
    sprintf(path, "RTSLORD%s\\TEMP%d.TMP", LORD_INSTANCE, curplr->acct);
#else
    sprintf(path, "RTSLORD%s\\TEMP%d.TMP", GAME_NO, curplr->acct);
#endif
    unlink(path);
    sprintf(text, " `0 %s `2announces:\n", curplr->name);
    append_text_to_file(text, path);
    strcpy(curplr->work_file, path);
    curplr->message_kind = 1;
    curplr->draw_screen = 1;
    message_text_input();
#ifdef GCWINNT

    return 1;
#endif
  }
  return (1);
}

#ifdef GCWINNT
/*
The ending story, shown one page at a time (sub-state 0xDA).  The page
is the value at +0x27B of the player record: 0x320 (first page), 0x321
(second), 0x322 (third) and 0x323 (last).  Each page of the first two
depends on the class the player chose (+0xB3 of the channel record: 1,
2 or 3) and some of them show a name picked by the sex byte (+0xA2 of
the channel record); every page but the last is followed by the PAUSE
message.  The last page (END3) returns to sub-state 0xD2 and clears
+0x27B.  When +0x27B holds none of these, the first call (+0x3BA is 1)
shows the opening page END and starts the story at 0x320, and any
later call just returns to sub-state 0xD2.  Always returns 1.
*/
#else
/*
The ending story, shown one page at a time (sub-state 0xDA).  The page
is the value at +0x27B of the player record: 0x320 (first page), 0x321
(second), 0x322 (third) and 0x323 (last).  Each page of the first two
depends on the class the player chose (+0xB3 of the channel record: 1,
2 or 3) and some of them show a name picked by the sex byte (+0xA2 of
the channel record); every page but the last is followed by the PAUSE
message.  The last page (END3) returns to sub-state 0xD2 and clears
+0x27B.  When +0x27B holds none of these, the first call (+0x3BA is 1)
shows the opening page END and starts the story at 0x320, and any
later call just returns to sub-state 0xD2.  Always returns 1.
*/
#endif
/* The ending story, shown one page at a time (sub-state 0xDA). */
int ending_story_pages(void) /* the ending story, page by page       */
{
  /* the story is sub-state 0xDA; the page is kept in +0x27B */
  usrptr->substt = 218;
  set_menu_keys_for_state();
  if (curplr->state == 800) {
    /* first page: one of three, by class */
    if (chan_a->skill_class == 1) {
      if (chan_a->sex == 0) {
        prfmsg(ENDW1, "Violet");
      } else {
        prfmsg(ENDW1, "Seth Able");
      }
    }
    /* class 2 */
    if (chan_a->skill_class == 2) {
      prfmsg(ENDM1);
    }
    /* class 3 */
    if (chan_a->skill_class == 3) {
      if (chan_a->sex == 0) {
        prfmsg(ENDT1, "Violet");
      } else {
        prfmsg(ENDT1, "Seth Able");
      }
    }
    /* wait for a key, then go on to the second page */
    prfmsg(PAUSE);
    curplr->state = 801;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->state == 801) {
    /* second page: again by class, with the other name */
    if (chan_a->skill_class == 1) {
      if (chan_a->sex == 0) {
        prfmsg(ENDW2, "Violet");
      } else {
        prfmsg(ENDW2, "Seth Able");
      }
    }
    /* class 2 */
    if (chan_a->skill_class == 2) {
      if (chan_a->sex == 0) {
        prfmsg(ENDM2, "Violet");
      } else {
        prfmsg(ENDM2, "Seth Able");
      }
    }
    /* class 3 */
    if (chan_a->skill_class == 3) {
      if (chan_a->sex == 0) {
        prfmsg(ENDT2M);
      } else {
        prfmsg(ENDT2F, "Seth Able");
      }
    }
    /* wait for a key, then go on to the third page */
    prfmsg(PAUSE);
    curplr->state = 802;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->state == 802) {
    /* third page */
    prfmsg(END2);
    /* wait for a key, then go on to the last page */
    prfmsg(PAUSE);
    curplr->state = 803;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->state == 803) {
    /* last page: back to the main menu */
    prfmsg(END3);
    usrptr->substt = 210;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
    curplr->state = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (curplr->draw_screen == 1) {
    /* first call: the opening page */
    prfmsg(END);
    /* ask for a key and start the story at the first page */
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
    curplr->state = 800;
#ifdef GCWINNT

    return 1;
#endif
  } else {
    /* any later call: back to the main menu state */
    usrptr->substt = 210;
    set_menu_keys_for_state();
    show_prompt_with_figures(usrnum);
  }
  return (1);
}

#ifdef GCWINNT
/*
The list of heroes, 20 names to a page (sub-state 0x2F).  The first
time (+0x274 of the player record is -1) it says "wait" (LISTKING),
clears the 401 entries of the table at ds5:0E60 and ranks the players:
for each rank it picks the list entry (name of three letters or more,
not yet used) with the highest figure at +0x44, writes its index into
the table and marks it used.  If nobody qualifies it says there are no
heroes and leaves.  Otherwise a page of up to 20 entries (18 on the
first page) is shown, starting at the position kept in +0x274: for
each hero a line KINGRANK with the class letter, the figure, the
amount, the name, the alive or dead state, the classes in which the
hero reached the top levels, a marker for the heroes who are on line
now and so on.  Q, or the end of the list, leaves: +0x274 is set back
to -1, the sub-state saved at +0x245 returns and the menu keys are
restored.  A long list asks for a key to go on (PAUSE1).
(sic) BCC32 note: the page size and a constant zero are the two
elements of one local array.  Plain int locals made the compiler keep
the count of accounts in DX across the page set-up; a store into an
array element does not, and gives the original's bytes.
*/
#else
/*
The list of heroes, 20 names to a page (sub-state 0x2F).  The first
time (+0x274 of the player record is -1) it says "wait" (LISTKING),
clears the 401 entries of the table at ds5:0E60 and ranks the players:
for each rank it picks the list entry (name of three letters or more,
not yet used) with the highest figure at +0x44, writes its index into
the table and marks it used.  If nobody qualifies it says there are no
heroes and leaves.  Otherwise a page of up to 20 entries (18 on the
first page) is shown, starting at the position kept in +0x274: for
each hero a line KINGRANK with the class letter, the figure, the
amount, the name, the alive or dead state, the classes in which the
hero reached the top levels, a marker for the heroes who are on line
now and so on.  Q, or the end of the list, leaves: +0x274 is set back
to -1, the sub-state saved at +0x245 returns and the menu keys are
restored.  A long list asks for a key to go on (PAUSE1).
Compiler note: the page size and a constant zero are the two
elements of one local array.  Plain int locals made the compiler keep
the count of accounts in DX across the page set-up; a store into an
array element does not, and gives the original's bytes.
*/
#endif
/* Display the heroes list twenty names at a time. */
void show_heroes_list(void) /* show the list of heroes              */
{
#ifdef GCWINNT
  do {
    register int i;
    int j, best;             /* hero, scan index, best hero   */
    char kind[10], mark[10]; /* class colour and letter, flag */
    long bestval;            /* best figure so far            */
    int zero, page;          /* [0] a zero, [1] heroes a page */
    char tint[20], online[20], score_txt[20], gold_txt[20];
    char name_txt[150], rank_txt[100], state_txt[20];
#else
  int i, j, best;          /* hero, scan index, best hero   */
  char kind[10], mark[10]; /* class colour and letter, flag */
  long bestval;            /* best figure so far            */
  int page[2];             /* [0] a zero, [1] heroes a page */
  char tint[20], online[20], score_txt[20], gold_txt[20]; /* colour prefix used in the output */
  char name_txt[150], rank_txt[100], state_txt[20]; /* character name as display text */
#endif

#ifdef GCWINNT
    /* twenty heroes to a page, the keys M and Q, prompt 0x2F */
    page = 20;
    btutsw(usrnum, 0);
    strcpy(curplr->menu_keys, "MQ");
    curplr->prompt_msg = 47;
    curplr->last_key = 0xFF;
    if (curplr->list_pos == -1) {
      /* first page: clear the table and rank the players */
      prfmsg(LISTKING);
      for (i = 0; i <= 400; i++) {
        hero_ranks[i].list_idx = -1;
        hero_ranks[i].used = 0;
      }
      if (last_acct == 0) {
        i = 0;
        goto show_hero; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_hero). */
      }
      /* rank: for each place pick the best unused hero */
      for (i = 0; i <= last_acct; i++) {
        bestval = 0L;
        best = -1;
        /* find the best entry that is not ranked yet (highest figure at
         +0x44) */
        for (j = 0; j <= last_acct; j++) {
          if (strlen(lordlist[j].name) >= 3 &&
              (long)lordlist[j].dragon_kills > bestval &&
              hero_ranks[j].used == 0) {
            bestval = (long)lordlist[j].dragon_kills;
            best = j;
          }
        }
        /* rank i is that entry */
        hero_ranks[i].list_idx = best;
        hero_ranks[best].used = 1;
        curplr->list_pos = 0;
        page = 18;
      }
      if (hero_ranks[0].list_idx == -1) {
        prf(
            colour_to_ansi_buf1("                    `2Sad times in"
                                "deed - there are no heroes.\n"));
        goto finish_page; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (finish_page). */
      }
    } else {
      prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
#else
  /* twenty heroes to a page, the keys M and Q, prompt 0x2F */
  page[1] = 20;
  btutsw(usrnum, 0);
  strcpy(curplr->menu_keys, "MQ");
  curplr->prompt_msg = 47;
  curplr->last_key = 0xFF;
  if (curplr->list_pos == -1) {
    /* first page: clear the table and rank the players */
    prfmsg(LISTKING);
    for (i = 0; i <= 400; i++) {
      hero_ranks[i].list_idx = -1;
      hero_ranks[i].used = 0;
#endif
    }
#ifdef GCWINNT
    /* work out how many heroes this page shows */
    zero = 0;
    if (acct_cnt - zero - curplr->list_pos <= page) {
      page = acct_cnt - zero - curplr->list_pos;
#else
    if (last_acct == 0) {
      i = 0;
      goto show_hero;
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
      show_hero:
        /* the colour and the letter of the class */
        strcpy(tint, colour_to_ansi_buf1("`2"));
        if (lordlist[i].skill_class == 1) {
          strcpy(kind, colour_to_ansi_buf1("`0D"));
#else
    /* rank: for each place pick the best unused hero */
    for (i = 0; i <= last_acct; i++) {
      bestval = 0L;
      best = -1;
      /* find the best entry that is not ranked yet (highest figure at
         +0x44) */
      for (j = 0; j <= last_acct; j++) {
        if (strlen(lordlist[j].name) >= 3 &&
            (long)lordlist[j].dragon_kills > bestval &&
            hero_ranks[j].used == 0) {
          bestval = (long)lordlist[j].dragon_kills;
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
        /* the figures, the name and the state as text */
        strcpy(score_txt, format_with_commas((long)lordlist[i].dragon_kills));
        strcpy(gold_txt, format_with_commas(lordlist[i].experience));
        strcpy(gold_txt, pad_colored_text(gold_txt, 12));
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
        /* mark the heroes who are on line, then print the line */
        strcpy(online, "");
        if (list_flag_set(i)) {
          strcpy(online, colour_to_ansi_buf1("`bOn"));
        }
        if (strlen(lordlist[i].name) <= 1) {
          goto leave; /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (leave). */
        }
        prfmsg(KINGRANK, mark, kind, name_txt, tint, score_txt,
               l2as((long)lordlist[i].level), gold_txt, state_txt, online);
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
      hero_ranks[i].list_idx = best;
      hero_ranks[best].used = 1;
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
    if (hero_ranks[0].list_idx == -1) {
      prf(
          colour_to_ansi_buf1("                    `2Sad times in"
                              "deed - there are no heroes.\n"));
      goto leave;
    }
  } else {
    prf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b");
  }
  /* work out how many heroes this page shows */
  page[0] = 0;
  if (acct_cnt - curplr->list_pos <= page[1]) {
    page[1] = acct_cnt - curplr->list_pos;
  }
  if (buf9c12[0] != 'Q' && curplr->list_pos < acct_cnt - page[0]) {
    for (j = curplr->list_pos; curplr->list_pos + page[1] >= j; j++) {
      i = hero_ranks[j].list_idx;
    show_hero:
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
      strcpy(score_txt, format_with_commas((long)lordlist[i].dragon_kills));
      strcpy(gold_txt, format_with_commas(lordlist[i].experience));
      strcpy(gold_txt, pad_colored_text(gold_txt, 12));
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
      /* mark the heroes who are on line, then print the line */
      strcpy(online, "");
      if (list_flag_set(i)) {
        strcpy(online, colour_to_ansi_buf1("`bOn"));
      }
      if (strlen(lordlist[i].name) <= 1) {
        goto leave;
      }
      prfmsg(KINGRANK, mark, kind, name_txt, tint, score_txt,
             l2as((long)lordlist[i].level), gold_txt, state_txt, online);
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
The talk-to-the-patrons menu in the tavern (sub-state 0x8F).  On the
first call (+0x3BA is 1) it names the person to talk to, the Red Dragon
when the player has passed level 11, otherwise Violet or the
Bard by a flag of the channel record (+0xA2), and shows the TALK
message with that name.  Then the key typed is tested: V (Violet), S
(the Bard) and D (the Dragon) answer with a short remark, or a message
when that person is not the one on offer; G sends the player to the gem
brew, B to the sleeper's room offer and C to the name change; Q and R
return to sub-state 0xCF.
*/
#else
/*
The talk-to-the-patrons menu in the tavern (sub-state 0x8F).  On the
first call (+0x3BA is 1) it names the person to talk to, the Red Dragon
when the player has passed level 11, otherwise Violet or the
Bard by a flag of the channel record (+0xA2), and shows the TALK
message with that name.  Then the key typed is tested: V (Violet), S
(the Bard) and D (the Dragon) answer with a short remark, or a message
when that person is not the one on offer; G sends the player to the gem
brew, B to the sleeper's room offer and C to the name change; Q and R
return to sub-state 0xCF.
*/
#endif
/* The talk-to-the-patrons menu in the tavern (sub-state 0x8F). */
int tavern_talk_menu(void) /* tavern talk menu                     */
{
  char who[200]; /* patron chosen for the conversation */

  /* the talk menu is sub-state 0x8F */
  usrptr->substt = 143;
  set_menu_keys_for_state();
  curplr->state = 0;
  if (curplr->draw_screen == 1) {
    /* first call: name the person, then show the prompt */
    if (chan_a->level > 11) {
      strcpy(who, colour_to_ansi_buf1("`2(`4D`2)`4ragon`2\n"));
    } else if (chan_a->sex == 0) {
      strcpy(who, colour_to_ansi_buf1("`2(`5V`2)iolet\n"));
    } else {
      strcpy(who, colour_to_ansi_buf1("`2(`5S`2)eth Able the Bard\n"));
    }
    prfmsg(TALK, who);
  show_prompt:
    show_prompt_with_figures(usrnum);
    curplr->draw_screen = 0;
#ifdef GCWINNT

    return 1;
#endif
  } else if (buf9c12[0] == 'V') {
    /* Violet */
    if (chan_a->sex == 5) {
      prf(colour_to_ansi_buf1(
          "\n\n  `5\"Violet?  Why?  You 'n her gonna get in a "
          "catfight?! Haw!\"\n"));
    } else {
      prfmsg(TALKVIO);
    }
#ifdef GCWINNT
    goto show_prompt; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_prompt). */
#else
    goto show_prompt;
#endif
  } else if (buf9c12[0] == 'G') {
    /* gems for the brew */
    curplr->state = 0;
    curplr->draw_screen = 1;
    return (ask_gems_for_brew());
  } else if (buf9c12[0] == 'B') {
    /* the way up to a sleeper's room */
    curplr->draw_screen = 1;
    return (inn_creep_upstairs_offer());
  } else if (buf9c12[0] == 'S') {
    /* the Bard */
    if (chan_a->sex == 0) {
      prf(colour_to_ansi_buf1(
          "\n\n  `2`5\"What?  That weird bard that comes in "
          "here all the time?!\"\n"));
    } else {
      prfmsg(TALKBARD);
    }
#ifdef GCWINNT
    goto show_prompt; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_prompt). */
#else
    goto show_prompt;
#endif
  } else if (buf9c12[0] == 'D') {
    /* the Dragon */
    if (chan_a->level < 12) {
      prf(
          colour_to_ansi_buf1("\n\n  `2`5\"D? Why hit the D key?  What's your "
                              "angle, kid?!\"\n"));
    } else {
      prfmsg(TALKDRAG);
    }
#ifdef GCWINNT
    goto show_prompt; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (show_prompt). */
#else
    goto show_prompt;
#endif
  } else if (buf9c12[0] == 'C') {
    /* the name change */
    curplr->draw_screen = 1;
    return (pay_for_name_change());
  } else if ((buf9c12[0] == 'Q') | (buf9c12[0] == 'R')) {
    /* leave the talk menu */
    prf("\n");
    usrptr->substt = 207;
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
Builds a text from the sayings file and appends it to the log.  The
callee read_random_text_line, given the path of BADSAY.DAT in the data folder,
fills a 300-byte work area.  The function then makes two name texts in
a line buffer (the game name of the current player in colour 5, then
the text at +0x3BE in colour 0, each closed with colour 2) and passes
each, with the codes "`g" and "`e", to replace_word_in_text together with the
work area.  The work area is finally appended to the log file by
append_to_lognow_file, followed by a separator line (log_separator_line).
*/
#else
/*
Builds a text from the sayings file and appends it to the log.  The
callee read_random_text_line, given the path of BADSAY.DAT in the data folder,
fills a 300-byte work area.  The function then makes two name texts in
a line buffer (the game name of the current player in colour 5, then
the text at +0x3BE in colour 0, each closed with colour 2) and passes
each, with the codes "`g" and "`e", to replace_word_in_text together with the
work area.  The work area is finally appended to the log file by
append_to_lognow_file, followed by a separator line (log_separator_line).
*/
#endif
/* Build a text from the sayings file and appends it to the log. */
STATIC void log_bad_saying(void) /* log a saying                         */
{
  char saying[300]; /* selected saying for output */
  char path[80]; /* pathname used for the file operation */
  char line[300]; /* one line of text being read or formatted */

  /* the sayings file of the data folder */
#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\BADSAY.DAT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\BADSAY.DAT", GAME_NO);
#endif
  read_random_text_line(path, saying);
  /* first line: player name in colour 5, then colour 2 */
  strcpy(line, "`5");
  strncat(line, curplr->name, 100);
  strncat(line, "`2", 10);
  replace_word_in_text("`g", line, saying);
  /* second line: second name text in colour 0, then colour 2 */
  strcpy(line, "`0");
  strncat(line, curplr->foe_name, 100);
  strncat(line, "`2", 20);
  replace_word_in_text("`e", line, saying);
  append_to_lognow_file(saying);
  log_separator_line();
}

#ifdef GCWINNT
/*
Picks one of five greetings at random, for a patron who speaks to the
player: roll 1 and 4 give "Greetings.  How fare you, traveler?", 2 and
3 and 5 give other remarks, and a roll outside 1 to 5 (which cannot
happen) gives an error text.  Returns the text.
*/
/* Choose a random greeting for a tavern patron. */
char *random_greeting(void) /* a random greeting                    */
#else
/*
Picks one of five greetings at random, for a patron who speaks to the
player: roll 1 and 4 give "Greetings.  How fare you, traveler?", 2 and
3 and 5 give other remarks, and a roll outside 1 to 5 (which cannot
happen) gives an error text.  Returns the text.
*/
/* Choose a random greeting for a tavern patron. */
char* random_greeting(void) /* a random greeting                    */
#endif
{
  int roll; /* random roll used to pick an outcome */

  /* one in five */
#ifdef GCWINNT
  roll = random(5) + 1;
#else
  roll = (int)(rand() * 5L / 32768L) + 1;
#endif
  if (roll == 1) {
    return ("`0  Greetings.  How fare you, traveler?\n");
  } else if (roll == 2) {
    return ("`0  How goes it, fellow adventurer?\n");
  }
  /* sayings 3 to 5 */
  else if (roll == 3) {
    return (
        "`0  Didn't I see you on that table in the Dark "
        "Cloak tavern?\n");
  } else if (roll == 4) {
    return ("`0  Greetings.  How fare you, traveler?\n");
  } else if (roll == 5) {
    return (
        "`0  Sorry - I forgot what I was going to say, "
        "old bean.\n");
  } else {
    return ("Error, couldn't get a saying!");
  }
}

#ifdef GCWINNT
/*
Appends a text to a file.  Does nothing when the text is empty.  The
file is opened for append when it exists and created otherwise.
*/
#else
/*
Appends a text to a file.  Does nothing when the text is empty.  The
file is opened for append when it exists and created otherwise.
*/
#endif
/* Append a text to a file. */
void append_text_to_file(            /* append text to a file                */
#ifdef GCWINNT
                         char *txt,  /*   the text                           */
                         char *path) /*   the file name                      */
#else
                         char* txt,  /*   the text                           */
                         char* path) /*   the file name                      */
#endif
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif

  if (strlen(txt) >= 1) {
    if (file_exists(path) == 0) {
      fp = fopen(path, "wb");
#ifdef GCWINNT
      fwrite(txt, strlen(txt), 1, fp);
      fclose(fp);
#endif
    } else {
      fp = fopen(path, "ab");
#ifdef GCWINNT
      fwrite(txt, strlen(txt), 1, fp);
      fclose(fp);
#endif
    }
#ifndef GCWINNT
    fwrite(txt, strlen(txt), 1, fp);
    fclose(fp);
#endif
  }
}

#ifdef GCWINNT
/*
Appends a line to the log file LOGNOW.TXT in the data folder.
*/
#else
/*
Appends a line to the log file LOGNOW.TXT in the data folder.
*/
#endif
/* Append a line to the log file LOGNOW.TXT in the data folder. */
void append_to_lognow_file(           /* add a line to the log file           */
#ifdef GCWINNT
                           char *txt) /*   the text                           */
#else
                           char* txt) /*   the text                           */
#endif
{
  char path[80]; /* pathname used for the file operation */

#ifdef GCWINNT
  sprintf(path, "RTSLORD%s\\LOGNOW.TXT", LORD_INSTANCE);
#else
  sprintf(path, "RTSLORD%s\\LOGNOW.TXT", GAME_NO);
#endif
  append_text_to_file(txt, path);
}

#ifdef GCWINNT
/*
First activation-code generator.  It copies the BBS serial number
(bturno) into a 20-byte work area, then folds its first eight
characters into one long number with a fixed run of products of
character pairs, two added constants and one step that adds a
multiple of the running total.  A last pair of steps adds and subtracts
the total times two of the characters; if that leaves zero, the total
before the subtraction is used instead.  Only the check in
check_activation_code calls it, and the entered code must equal the result.
*/
#else
/*
First activation-code generator.  It copies the BBS serial number
(bturno) into a 20-byte work area, then folds its first eight
characters into one long number with a fixed run of products of
character pairs, two added constants and one step that adds a
multiple of the running total.  A last pair of steps adds and subtracts
the total times two of the characters; if that leaves zero, the total
before the subtraction is used instead.  Only the check in
check_activation_code calls it, and the entered code must equal the result.
*/
#endif
/* Support validation of the first registration code. */
STATIC unsigned long
#ifdef GCWINNT
first_activation_generator(              /* code expected for a serial number    */
                           char *serial) /*   the BBS serial number */
#else
first_activation_generator(/* code expected for a serial number    */
                           char* serial) /*   the BBS serial number */
#endif
{
  unsigned long total;
  unsigned long before;
  unsigned long after;
#ifdef GCWINNT
  unsigned char s[220];
#else
  unsigned char s[20];
#endif

  /* work on a copy of the serial number */
#ifdef GCWINNT
  strcpy((char *)s, serial);
#else
  strcpy((char*)s, serial);
#endif
  /* fold the first eight characters into one number */
  total = 67L;
  total += s[1] * s[6];
  total += s[6] * s[4];
  total += s[5] * s[2];
  total += total * 9L;
  total += s[6] * s[6];
  total += s[5] * s[3];
  total += s[3] * s[7];
  total += 71L;
  total += s[2] * s[0];
  total += s[7] * s[4];
  total += s[5] * s[7];
  total += s[3] * s[4];
  total += s[5] * s[5];
  total += s[1] * s[3];
  /* mix in two of the characters, then take the product away again */
  before = total;
  total += before * s[5];
  after = total;
  total -= before * s[6];
  /* never return zero: use the earlier total */
  if (total == 0L) {
    total = after;
  }
  return (total);
}

#ifdef GCWINNT
/*
Second activation-code generator, the same kind of fold over the same
serial number with another run of products and other constants;
it ends with the same add, subtract and "if zero use the earlier total"
steps (using characters 2 and 3).  In this second game only the title
screen's entry command (intro_menu_command) still calls it, for the limit
of four living players.
*/
#else
/*
Second activation-code generator, the same kind of fold over the same
serial number with another run of products and other constants;
it ends with the same add, subtract and "if zero use the earlier total"
steps (using characters 2 and 3).  Only the check in check_activation_code
calls it.
*/
#endif
/* Support validation of the second registration code. */
STATIC unsigned long
#ifdef GCWINNT
second_activation_generator(              /* second code for a serial number      */
                            char *serial) /*   the BBS serial number */
#else
second_activation_generator(/* second code for a serial number      */
                            char* serial) /*   the BBS serial number */
#endif
{
  unsigned long total;
  unsigned long before;
  unsigned long after;
#ifdef GCWINNT
  unsigned char s[220];
#else
  unsigned char s[20];
#endif

  /* work on a copy of the serial number */
#ifdef GCWINNT
  strcpy((char *)s, serial);
#else
  strcpy((char*)s, serial);
#endif
  /* fold the first eight characters into one number */
  total = 45L;
  total += s[6] * s[3];
  total += s[3] * s[2];
  total += s[4] * s[6];
  total += total * 9L;
  total += s[6] * s[4];
  total += s[4] * s[2];
  total += s[2] * s[4];
  total += 71L;
  total += s[1] * s[6];
  total += s[3] * s[1];
  total += s[6] * s[7];
  total += s[3] * s[5];
  total += s[5] * s[3];
  total += s[7] * s[5];
  /* mix in two of the characters, then take the product away again */
  before = total;
  total += before * s[2];
  after = total;
  total -= before * s[3];
  /* never return zero: use the earlier total */
  if (total == 0L) {
    total = after;
  }
  return (total);
}

#ifdef GCWINNT
/*
Reads one random line of a text file into a buffer.  The first line of
the file is skipped; the second holds the number of lines that follow.
A random line number from 0 up to that count is picked, the file is
read down to it (or to its end), and the line found is returned in the
caller's buffer, led by the colour code "`2".  If the file cannot be
opened the player is told so and the buffer is left alone.
*/
#else
/*
Reads one random line of a text file into a buffer.  The first line of
the file is skipped; the second holds the number of lines that follow.
A random line number from 0 up to that count is picked, the file is
read down to it (or to its end), and the line found is returned in the
caller's buffer, led by the colour code "`2".  If the file cannot be
opened the player is told so and the buffer is left alone.
*/
#endif
/* Read one random line of a text file into a buffer. */
void read_random_text_line(            /* read a random text line             */
#ifdef GCWINNT
                           char *path, /*   name of the text file */
                           char *
#else
                           char* path, /*   name of the text file */
                           char*
#endif
                               line_buf) /*   buffer for the line (500 bytes) */
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
#else
  FILE* fp; /* open stream for this operation */
#endif
  long count = 0; /* number of matching entries */
  long i;
  char tmp[500];

  fp = fopen(path, "r");
  if (fp == NULL) {
    prf("\n  Uh oh.. file %s is missing.  Oh well. \n\n", path);
    return;
  }
  /* skip the first line, then read the line count */
  fgets(line_buf, 500, fp);
  fgets(line_buf, 500, fp);
  count = atol(line_buf);
  /* pick a line at random and read down to it */
#ifdef GCWINNT
  count = random(count);
#else
  count = (int)(count * rand() / 32768L);
#endif
  for (i = 0; i < count + 1; i++) {
    if (fgets(line_buf, 500, fp) == NULL) {
      break;
    }
  }
  fclose(fp);
  /* put the colour code in front of the line */
  strcpy(tmp, "  `2");
  strncat(tmp, line_buf, 500);
  strcpy(line_buf, tmp);
}

#ifdef GCWINNT
/*
Raises the current player's class skill by one lesson.  Called when the
player finishes a lesson with the master of their class (1 = Death
Knight, 2 = Mystical, 3 = Thief).  Every fourth lesson also raises the
daily uses count (Death Knight and Thief), and each lesson prints how
many more are needed for the next raise; the Mystical class gets a
visit from an old man at the lessons that teach a new skill.  A class
that has reached the top (more than 0x27 lessons) is told so.
*/
#else
/*
Raises the current player's class skill by one lesson.  Called when the
player finishes a lesson with the master of their class (1 = Death
Knight, 2 = Mystical, 3 = Thief).  Every fourth lesson also raises the
daily uses count (Death Knight and Thief), and each lesson prints how
many more are needed for the next raise; the Mystical class gets a
visit from an old man at the lessons that teach a new skill.  A class
that has reached the top (more than 0x27 lessons) is told so.
*/
#endif
/* Raises the current player's class skill by one lesson. */
void raise_class_skill(void) {
  long quot; /* number of completed four-lesson groups */
  long left; /* lessons until the next daily use */

  prf("\n");
  /* all three classes at the top: nothing left to raise */
  if ((unsigned char)chan_a->dk_skill > 0x27 &&
      (unsigned char)chan_a->mystic_skill > 0x27 &&
      (unsigned char)chan_a->thief_skill > 39) {
    prf(
        colour_to_ansi_buf1("  `%** `0YOU HAVE ALREADY MASTERED ALL"
                            " SKILLS `%**\n"));
    return;
  }
  /* a class that is already at the top */
#ifdef GCWINNT
  if (chan_a->skill_class == 1 && (unsigned char)chan_a->dk_skill > 0x27) {
    prf(colour_to_ansi_buf1("  `%** `0YOU HAVE ALREADY MASTERED THIS CLASS `%**\n"));
    return;
  }
  if (chan_a->skill_class == 2 && (unsigned char)chan_a->mystic_skill > 0x27) {
    prf(colour_to_ansi_buf1("  `%** `0YOU HAVE ALREADY MASTERED THIS CLASS `%**\n"));
    return;
  }
  if (chan_a->skill_class == 3 && (unsigned char)chan_a->thief_skill > 0x27) {
    prf(colour_to_ansi_buf1("  `%** `0YOU HAVE ALREADY MASTERED THIS CLASS `%**\n"));
#else
  if ((chan_a->skill_class == 1 && (unsigned char)chan_a->dk_skill > 0x27) ||
      (chan_a->skill_class == 2 &&
       (unsigned char)chan_a->mystic_skill > 0x27) ||
      (chan_a->skill_class == 3 && (unsigned char)chan_a->thief_skill > 0x27)) {
    prf(
        colour_to_ansi_buf1("  `%** `0YOU HAVE ALREADY MASTERED THIS"
                            " CLASS `%**\n"));
#endif
    return;
  }
  prf(
      colour_to_ansi_buf1("  `%** `0YOUR CLASS SKILL IS RAISED BY"
                          " ONE! `%**\n"));
  /* Death Knight lessons */
  if (chan_a->skill_class == 1) {
    /* one more lesson; four lessons make one extra use a day */
    chan_a->dk_skill++;
    quot = (unsigned char)chan_a->dk_skill / 4;
    left = (unsigned char)chan_a->dk_skill - (quot << 2);
    left = 4 - left;
    /* a fourth lesson: one more use of the skill a day */
    if (left == 4) {
      prf(colour_to_ansi_buf1("\n  `2You now have`0 %s `2uses of Death"
                              " Knight Skills a day.\n"),
          l2as((unsigned char)chan_a->dk_skill / 4));
      chan_a->dk_uses++;
    }
    /* mastered: say so and send the player to new skills */
    if ((unsigned char)chan_a->dk_skill > 39) {
      prf(colour_to_ansi_buf1("\n  `2You have `%Mastered `2the `0Death"
                              " Knight Skills `2completely.\n\n"),
          l2as((unsigned char)chan_a->dk_skill / 4));
      prf(colour_to_ansi_buf1("  `2It would be wise to learn `0NEW`2"
                              " skills now!\n"),
          l2as((unsigned char)chan_a->dk_skill / 4));
      return;
    }
    /* how many lessons until the next raise */
    if (left == 1) {
      prf(
          colour_to_ansi_buf1("\n  `2You need one more lesson to also"
                              " raise your Death Knight Uses Per Day.\n"));
    }
    /* lessons still needed */
    if (left == 2) {
      prf(
          colour_to_ansi_buf1("\n  `2You need two more lessons to also"
                              " raise your Death Knight Uses Per Day.\n"));
    }
    if (left == 3) {
      prf(
          colour_to_ansi_buf1("\n  `2You need three more lessons to"
                              " also raise your Death Knight Uses Per"
                              " Day.\n"));
    }
    if (left == 4) {
      prf(
          colour_to_ansi_buf1("\n  `2(four more lessons needed for next"
                              " raise in uses per day)\n"));
    }
  }
  /* Mystical lessons */
  if (chan_a->skill_class == 2) {
    /* one more lesson for the Mystical skill */
    chan_a->mystic_skill++;
    quot = (unsigned char)chan_a->mystic_skill / 4;
    left = (unsigned char)chan_a->mystic_skill - (quot << 2);
    left = 4 - left;
    if (left == 4 && (unsigned char)chan_a->mystic_skill < 0x15) {
      /* a new skill: the old man appears and teaches it */
      prf(
#ifdef GCWINNT
          colour_to_ansi_buf1("\n  `2An old man with a long white beard"
#else
          colour_to_ansi_buf1("\n  `2An old man with a long white beard"
#endif
                              " suddenly appears next to you.\n\n"));
      /* he greets a boy or a girl */
      if (chan_a->sex == 0) {
        prf(
            colour_to_ansi_buf1("  `0\"You're ready for your next lesson"
                                " boy!\"\n\n"));
      } else {
        prf(
            colour_to_ansi_buf1("  `0\"You're ready for your next lesson"
                                " my girl!\"\n\n"));
      }
      /* the lesson he gives depends on the lesson number */
      if (chan_a->mystic_skill == 4) {
        prf(
            colour_to_ansi_buf1("  `0\"You ever been chased by a monster"
                                " that just wouldn't quit?  I have,\n"));
        prf(
            colour_to_ansi_buf1("   Muh wife!  Heehee! In a case like"
                                " that there is only one thing to do!\n"));
        prf(colour_to_ansi_buf1("   Disappear!\"\n"));
      }
      /* lesson 8 */
      if (chan_a->mystic_skill == 8) {
        prf(
            colour_to_ansi_buf1("  `0\"Ok, you're still new at this, but"
                                " I think you're ready for a little\n"));
        prf(
            colour_to_ansi_buf1("   trick I call The Heat Wave.  This"
                                " little 'beaut will blow a wind that\n"));
        prf(
            colour_to_ansi_buf1("   not only warms your enemy, it cooks"
                                " him.\"\n"));
      }
      /* lesson 12 */
      if (chan_a->mystic_skill == 12) {
        prf(
            colour_to_ansi_buf1("  `0\"Ok, pardner, lemmie give it to"
                                " ya straight.  Sometimes yer enemy is\n"));
        prf(
            colour_to_ansi_buf1("   stronger then ya.  Ya need an advantage."
                                "  For instance, having a\n"));
        prf(
            colour_to_ansi_buf1("   protective Light Shield wrapped around"
                                " ya.  Half damage!\"\n"));
      }
      /* lesson 16 */
      if (chan_a->mystic_skill == 16) {
        prf(
            colour_to_ansi_buf1("  `0\"Ok, sometimes ya lose your temper,"
                                " and you want to vent your anger\n"));
        prf(
            colour_to_ansi_buf1("   in a contructive way?  Am I right?"
                                "  Causing someone's bones to shatter\n"));
        prf(colour_to_ansi_buf1("   is a great way to relieve stress.\"\n"));
      }
      /* lesson 20, the last one */
      if (chan_a->mystic_skill == 20) {
        prf(colour_to_ansi_buf1(
            "  `0\"This is also your LAST lesson!\""
            " `2the old man's face turns sober.  `0\"You\n"));
        prf(
            colour_to_ansi_buf1("   have finally shown enough control"
                                " to master the most complicated thing.\n"));
        prf(
            colour_to_ansi_buf1("   Your body.  Healing yourself with"
                                " your mind is an awesome power.\"\n"));
      }
      prf(
          colour_to_ansi_buf1("\n  `2The old man vanishes as quickly"
                              " as he appeared."));
    }
    /* the new total of Mystical use points */
    prf(colour_to_ansi_buf1("\n  `2You now have`0 %s `2Mystical Use"
                            " Points Per Day.\n"),
        l2as((unsigned char)chan_a->mystic_skill));
    chan_a->mystic_uses++;
    /* the Mystical class is mastered */
    if ((unsigned char)chan_a->mystic_skill > 39) {
      prf(
          colour_to_ansi_buf1("\n  `2You have `%Mastered `2the `5Mystical"
                              " Skills `2completely.\n\n"));
      prf(
          colour_to_ansi_buf1("  `2It would be wise to learn `0NEW`2"
                              " skills now!\n"));
      return;
    }
    /* lessons left before the next new skill */
    if ((unsigned char)chan_a->mystic_skill < 20) {
      if (left == 1) {
        prf(
            colour_to_ansi_buf1("\n  `2You need one more lesson to learn"
                                " a new Mystical Skill.\n"));
      }
      /* lessons still needed */
      if (left == 2) {
        prf(
            colour_to_ansi_buf1("\n  `2You need two more lessons to learn"
                                " a new Mystical Skill.\n"));
      }
      if (left == 3) {
        prf(
            colour_to_ansi_buf1("\n  `2You need three more lessons to"
                                " learn a new Mystical Skill.\n"));
      }
      if (left == 4) {
        prf(
            colour_to_ansi_buf1("\n  `2(four more lessons needed to learn"
                                " new Mystical Skill)\n"));
      }
    }
  }
  /* Thief lessons */
  if (chan_a->skill_class == 3) {
    /* one more lesson for the Thief skill */
    chan_a->thief_skill++;
    quot = (unsigned char)chan_a->thief_skill / 4;
    left = (unsigned char)chan_a->thief_skill - (quot << 2);
    left = 4 - left;
    /* a fourth lesson: one more use of the skill a day */
    if (left == 4) {
      prf(colour_to_ansi_buf1("\n  `2You now have`0 %s `2uses of Thieving"
                              " Skills a day.\n"),
          l2as((unsigned char)chan_a->thief_skill / 4));
      chan_a->thief_uses++;
    }
    /* mastered: say so and send the player to new skills */
    if ((unsigned char)chan_a->thief_skill > 39) {
      prf(colour_to_ansi_buf1("\n  `2You have `%Mastered `2the `0Thieving"
                              " Skills `2completely.\n\n"),
          l2as((unsigned char)chan_a->thief_skill / 4));
      prf(colour_to_ansi_buf1("  `2It would be wise to learn `0NEW`2"
                              " skills now!\n"),
          l2as((unsigned char)chan_a->thief_skill / 4));
      return;
    }
    /* how many lessons until the next raise */
    if (left == 1) {
      prf(
          colour_to_ansi_buf1("\n  `2You need one more lesson to also"
                              " raise your Thieving Uses Per Day.\n"));
    }
    /* lessons still needed */
    if (left == 2) {
      prf(
          colour_to_ansi_buf1("\n  `2You need two more lessons to also"
                              " raise your Thieving Uses Per Day.\n"));
    }
    if (left == 3) {
      prf(
          colour_to_ansi_buf1("\n  `2You need three more lessons to"
                              " also raise your Thieving Uses Per Day.\n"));
    }
    if (left == 4) {
      prf(
          colour_to_ansi_buf1("\n  `2(four more lessons needed for next"
                              " raise in uses per day)\n"));
    }
  }
}

#ifdef GCWINNT
/*
Copies a file byte by byte.  If the source cannot be opened or the copy
cannot be created the player is told so and nothing is copied.
*/
#else
/*
Copies a file byte by byte.  If the source cannot be opened or the copy
cannot be created the player is told so and nothing is copied.
*/
#endif
/* Copy a file byte by byte. */
void copy_file(                /* copy a file                         */
#ifdef GCWINNT
               char *src_path, /*   name of the file to copy           */
               char *dst_path) /*   name of the copy to create         */
#else
               char* src_path, /*   name of the file to copy           */
               char* dst_path) /*   name of the copy to create         */
#endif
{
#ifdef GCWINNT
  FILE *in; /* stream opened on the source file */
  FILE *out; /* stream opened on the destination file */
#else
  FILE* in; /* stream opened on the source file */
  FILE* out; /* stream opened on the destination file */
#endif
  char buf[500]; /* block being copied between streams */

  in = fopen(src_path, "rb");
  if (in == NULL) {
    prf("\n  file %s is missing.  Can't copy it now.\n\n", src_path);
    return;
  }
  /* create the copy */
  out = fopen(dst_path, "wb");
  if (out == NULL) {
    prf("\n  Can't create file %s.  Damn.\n\n", src_path);
    return;
  }
  /* copy one byte at a time */
  while (fread(buf, 1, 1, in) != 0) {
    fwrite(buf, 1, 1, out);
  }
  fclose(in);
  fclose(out);
}

#ifdef GCWINNT
/*
Appends one file to another, byte by byte.  When the target does not
exist yet the source is simply copied to it.  Otherwise the target is
opened for appending and the source for reading, and the player is told
if either fails.
*/
#else
/*
Appends one file to another, byte by byte.  When the target does not
exist yet the source is simply copied to it.  Otherwise the target is
opened for appending and the source for reading, and the player is told
if either fails.
*/
#endif
/* Append one file to another, byte by byte. */
void append_file(                /* append a file                       */
#ifdef GCWINNT
                 char *dst_path, /*   name of the file to append to      */
                 char *src_path) /*   name of the file to append         */
#else
                 char* dst_path, /*   name of the file to append to      */
                 char* src_path) /*   name of the file to append         */
#endif
{
#ifdef GCWINNT
  FILE *out; /* stream positioned at the end of the destination */
  FILE *in; /* stream opened for the bytes being appended */
#else
  FILE* out; /* stream positioned at the end of the destination */
  FILE* in; /* stream opened for the bytes being appended */
#endif
  char buf[500]; /* block copied from the input stream */

  if (file_exists(dst_path) == 0) {
    copy_file(src_path, dst_path);
    return;
  }
  out = fopen(dst_path, "ab");
  if (out == NULL) {
    prf("\n  Can't append to %s.\n\n", dst_path);
    return;
  }
  /* open the file to add */
  in = fopen(src_path, "rb");
  if (out == NULL) {
    prf("\n  Can't append with %s.\n\n", src_path);
    return;
  }
  /* copy one byte at a time */
  while (fread(buf, 1, 1, in) != 0) {
    fwrite(buf, 1, 1, out);
  }
  fclose(out);
  fclose(in);
}

#ifdef GCWINNT
/*
Shows the three-line screen that says the game is now registered and
that the module developer supports the product (tech-support phone
line).  Each line goes through the colour-code translator before it is
printed.
*/
#else
/*
Shows the three-line screen that says the game is now registered and
that the module developer supports the product (tech-support phone
line).  Each line goes through the colour-code translator before it is
printed.
*/
#endif
/* Display the registration confirmation screen. */
STATIC void show_game_registered(void) /* "game is now registered" screen */
{
  prf(colour_to_ansi_buf1("\n  `%**  `0THE GAME IS NOW REGISTERED.  `%**\n\n"));
  prf(
      colour_to_ansi_buf1("  `2We support our products AFTER you buy them."
                          "  If you have any problems or\n"));
  prf(
      colour_to_ansi_buf1("  questions, call our tech support line voice "
                          "at (503) 391-4274 10 to 5.\n"));
}

#ifdef GCWINNT
/*
A random event in the forest (the EVE messages). Rolls 1 to 10 and
acts on the result. 1 to 4 are small boons: the first moves one of the
channel's counters, the second adds one to another, the third adds one
to a third and shows the player's stored name, the fourth pays a
random amount of gold (250 to 749 times the player's level, twice) and
shows it. 5 and 6 start the old man's inn event and the fairy glade
blessing. 7 starts the death knight's court, the old man's number test
or the thieves' guild, depending on a flag of the channel record. 8
takes one off a counter, 9 adds five to it and 10 asks for a key press
in sub-state 0x10B. Any other roll shows the pause message.
*/
#else
/*
A random event in the forest (the EVE messages). Rolls 1 to 10 and
acts on the result. 1 to 4 are small boons: the first moves one of the
channel's counters, the second adds one to another, the third adds one
to a third and shows the player's stored name, the fourth pays a
random amount of gold (250 to 749 times the player's level, twice) and
shows it. 5 and 6 start the old man's inn event and the fairy glade
blessing. 7 starts the death knight's court, the old man's number test
or the thieves' guild, depending on a flag of the channel record. 8
takes one off a counter, 9 adds five to it and 10 asks for a key press
in sub-state 0x10B. Any other roll shows the pause message.
*/
#endif
/* A random event in the forest (the EVE messages). */
void random_forest_event(void) /* random event in the forest            */
{
  int roll; /* random roll used to pick an outcome */
  long amount; /* amount entered or applied */
  char name[100]; /* display name used in the forest encounter */
  char text[16]; /* message text for the selected event */

  /* pick the event, 1 to 10 */
#ifdef GCWINNT
  roll = random(10) + 1;
#else
  roll = (int)(rand() * 10L / 32768L) + 1;
#endif
  /* event 1: one counter takes the value of another */
  if (roll == 1) {
    prfmsg(EVE1);
    chan_a->hit_points = chan_a->max_hit_points;
  }
  /* event 2: a counter goes up by one */
  if (roll == 2) {
    prfmsg(EVE2);
    chan_a->gems = chan_a->gems + 1;
  }
  /* event 3: shows the stored name, another counter goes up */
  if (roll == 3) {
    pascal_to_c_string(name, chan_a->weapon_len, chan_a->weapon);
    prfmsg(EVE3, name);
    chan_a->strength = chan_a->strength + 1;
  }
  if (roll == 4) {
    /* the gold: a random 250 to 749 times the level, twice */
#ifdef GCWINNT
    amount = random(500) + 250;
#else
    amount = (int)(rand() * 500L / 32768L) + 250;
#endif
    amount = amount * chan_a->level;
    amount = amount * chan_a->level;
    strcpy(text, format_with_commas(amount));
    prfmsg(EVE4, text);
    chan_a->gold = chan_a->gold + amount;
  }
  /* 5 and 6 hand over to the inn and glade events */
  if (roll == 5) {
    curplr->draw_screen = 1;
    old_man_inn_event();
  } else if (roll == 6) {
    curplr->draw_screen = 1;
    curplr->state = 444;
    fairy_glade_blessing();
  } else {
    if (roll == 7) {
      /* the flag picks the scene: court, number test, guild */
      if (chan_a->skill_class == 1) {
        curplr->draw_screen = 1;
        curplr->state = 33;
        death_knight_court_event();
        return;
      }
      /* class 2: the old man's number test */
      if (chan_a->skill_class == 2) {
        curplr->draw_screen = 1;
        curplr->guess_count = 7;
#ifdef GCWINNT
        curplr->riddle_number = random(100) + 1;
#else
        curplr->riddle_number = (int)(rand() * 100L / 32768L) + 1;
#endif
        curplr->state = 0;
        old_man_number_test();
        return;
      }
      /* class 3: the thieves' guild */
      if (chan_a->skill_class == 3) {
        curplr->draw_screen = 1;
        thieves_guild_entrance();
        return;
      }
    }
    /* 8 to 10 are small adjustments and a key-press prompt */
    if (roll == 8) {
      prfmsg(EVE10);
      if (chan_a->charm > 0) {
        chan_a->charm--;
      }
    }
    /* event 9 adds five, event 10 asks for a key press */
    if (roll == 9) {
      prfmsg(EVE11);
      chan_a->charm += 5;
    }
    if (roll == 10) {
      prfmsg(EVE12);
      usrptr->substt = 46;
      set_menu_keys_for_state();
      usrptr->substt = 267;
      prfmsg(PAUSE);
#ifdef GCWINNT
      curplr->draw_screen = 1;
#endif
    } else {
      prfmsg(PAUSE);
      curplr->skip_forest = 1;
#ifdef GCWINNT
      curplr->draw_screen = 1;
#endif
    }
#ifndef GCWINNT
    curplr->draw_screen = 1;
#endif
  }
}

#ifdef GCWINNT
/*
Checks an activation code.  The entered code is compared with the code
the first generator derives from the serial number (bturno); a match
accepts it.  The first game also tries the second generator's code
(the 4-node license) here; this one does not.  Returns 1 for an
accepted code and 0 for a wrong one.
*/
/* Check the configured registration code and update activation status. */
char check_activation_code(           /* is this activation code right?       */
                           long code) /*   the code the sysop entered         */
#else
/*
Checks an activation code.  The entered code is compared with the code
the first generator derives from the serial number (bturno); a match
accepts it.  Otherwise, only in the first game, whose game number is the
empty string, the second generator's code is tried the same way; the
test compares the addresses of the two literals, so it fails here.
Returns 1 for an accepted code and 0 for a wrong one.
*/
/* Check the configured registration code and update activation status. */
int check_activation_code(           /* is this activation code right?       */
                          long code) /*   the code the sysop entered         */
#endif
{
  unsigned long expected;
#ifdef GCWINNT
  char work[20];
#endif

  /* the code the first generator expects */
#ifdef GCWINNT
  if (code == (long)first_activation_generator(bturno)) {
#else
  expected = first_activation_generator(bturno);
  if (expected == code) {
#endif
    return (1);
#ifndef GCWINNT
  }
  /* the first game tries the second generator too; (sic) == on strings */
  if (GAME_NO == "") {
    expected = second_activation_generator(bturno);
    if (expected == code) {
      return (1);
    }
#endif
  }
  return (0);
}

#ifdef GCWINNT
/*
Keeps only the last keep lines of a text file.  The file is read once
to note where each line starts, in a ring of keep+1 positions; a
carriage return and line feed pair counts as one line break whichever
order the two come in.  When the file has at least keep lines the file
is positioned at the oldest position kept, otherwise at its start, and
the rest is copied to a temporary file with the carriage returns taken
out; the temporary file then replaces the original.  Returns 0 when
done, 1 when the ring cannot be allocated, 2 when the file cannot be
opened and 3 when the positioning fails (the file stays open then, and
the ring is not freed).
*/
/* Keeps only the last keep lines of a text file. */
int trim_file_to_last_lines(            /* trim a text file to its last lines   */
                            char *path, /*   name of the text file */
                            int keep)   /*   how many lines to keep             */
#else
/*
Keeps only the last keep lines of a text file.  The file is read once
to note where each line starts, in a ring of keep+1 positions; a
carriage return and line feed pair counts as one line break whichever
order the two come in.  When the file has at least keep lines the file
is positioned at the oldest position kept, otherwise at its start, and
the rest is copied to a temporary file with the carriage returns taken
out; the temporary file then replaces the original.  Returns 0 when
done, 1 when the ring cannot be allocated, 2 when the file cannot be
opened and 3 when the positioning fails (the file stays open then, and
the ring is not freed).
*/
/* Keeps only the last keep lines of a text file. */
int trim_file_to_last_lines(/* trim a text file to its last lines   */
                            char* path, /*   name of the text file */
                            int keep) /*   how many lines to keep             */
#endif
{
#ifdef GCWINNT
  FILE *fp; /* open stream for this operation */
  FILE *out; /* temporary output stream for the retained lines */
  unsigned long idx;
  long *table; /* offsets used to find the start of the retained lines */
#else
  FILE* fp; /* open stream for this operation */
  FILE* out; /* temporary output stream for the retained lines */
  unsigned idx;
  long* table; /* offsets used to find the start of the retained lines */
#endif
  unsigned long lines; /* number of text lines */
  int c;

  /* one more position than lines asked for */
  lines = 0;
  idx = 0;
  keep++;
  fp = fopen(path, "rb");
  if (fp == NULL) {
    return (2);
  }
  /* the ring of line start positions */
  table = galmalloc(keep * 4);
  if (table == NULL) {
    return (1);
  }
  /* the first line starts at the beginning of the file */
  table[0] = ftell(fp);
  idx = 0;
  c = getc(fp);
  while (c != EOF) {
    /* a carriage return or a line feed ends a line */
    if (c == '\r') {
      /* carriage return: count the line, swallow a line feed */
      lines++;
      c = getc(fp);
      if (c != '\n') {
        ungetc(c, fp);
      }
      idx++;
#ifdef GCWINNT
      idx %= keep;
#else
      idx = idx % keep;
#endif
      table[idx] = ftell(fp);
    } else if (c == '\n') {
      /* line feed: count the line, swallow a carriage return */
      lines++;
      c = getc(fp);
      if (c != '\r') {
        ungetc(c, fp);
      }
      idx++;
#ifdef GCWINNT
      idx %= keep;
#else
      idx = idx % keep;
#endif
      table[idx] = ftell(fp);
    }
    c = getc(fp);
  }
  /* go back to the oldest line still in the ring */
  if (lines >= (unsigned)(keep - 1)) {
    idx++;
#ifdef GCWINNT
    idx %= keep;
#else
    idx = idx % keep;
#endif
  } else {
    idx = 0;
  }
  if (fseek(fp, table[idx], 0) == -1) {
    return (3);
  }
  galfree(table);
  /* copy the rest into the temporary file without carriage returns */
  out = fopen("NANA.TMP", "wt");
  c = getc(fp);
  while (c != EOF) {
    if (c != '\r') {
      fputc(c, out);
    }
    c = getc(fp);
  }
  /* the trimmed copy replaces the original file */
  fclose(fp);
  fclose(out);
  unlink(path);
  rename("NANA.TMP", path);
  return (0);
}

#ifdef GCWINNT
/*
Writes the text built up in the print buffer to a file, one line at a
time.  The first argument is overwritten with the start of the print
buffer.  From the sixth character on, the characters are collected
into a line; a line feed, a vertical tab or a carriage return ends it,
and the line, closed with a line feed, is appended to the file named
by path.  The print buffer is cleared at the end.  (The test for
position 4 inside the loop can never hold, as the loop starts at 5.)
*/
#else
/*
Writes the text built up in the print buffer to a file, one line at a
time.  The first argument is overwritten with the start of the print
buffer.  From the sixth character on, the characters are collected
into a line; a line feed, a vertical tab or a carriage return ends it,
and the line, closed with a line feed, is appended to the file named
by path.  The print buffer is cleared at the end.  (The test for
position 4 inside the loop can never hold, as the loop starts at 5.)
*/
#endif
/* Write the text built up in the print buffer to a file, one line at a
 * time. */
void save_print_buffer_to_file(/* save the print buffer to a file      */
#ifdef GCWINNT
                               char *
                                   pbuf,   /*   (replaced by the print buffer) */
                               char *path) /*   name of the file to append to */
#else
                               char*
                                   pbuf, /*   (replaced by the print buffer) */
                               char* path) /*   name of the file to append to */
#endif
{
  int i;
  char line[500]; /* one line of text being read or formatted */

  /* the text to save is the print buffer itself */
  pbuf = prfbuf;
  strcpy(line, "");
  /* collect characters until the end of the text in the buffer */
  for (i = 5; pbuf + i != prfptr; i++) {
    if ((pbuf[i] == 10) | (pbuf[i] == 11) | (pbuf[i] == 13) | (i == 4)) {
      /* the line is complete: close it and write it out */
      append_character(line, 10);
      append_text_to_file(line, path);
      strcpy(line, "");
    } else {
      /* an ordinary character joins the line */
      append_character(line, pbuf[i]);
    }
  }
  /* the buffer has been saved, so empty it */
  clrprf();
}

#ifdef GCWINNT
/*
Shows one of seven gory finishing blows, picked at random, that the
player deals to an enemy.  foe_name is the enemy's name and weapon the
player's weapon, which some of the texts name.
*/
/* Print the graphic description of the winning fighter's finishing blow. */
void show_gory_finishing_blow(                /* player's winning move, in words      */
                              char *foe_name, /*   the enemy's name */
                              char *weapon)   /*   the player's weapon   */
#else
/*
Shows one of seven gory finishing blows, picked at random, that the
player deals to an enemy.  foe_name is the enemy's name and weapon the
player's weapon, which some of the texts name.
*/
/* Print the graphic description of the winning fighter's finishing blow. */
void show_gory_finishing_blow(/* player's winning move, in words      */
                              char* foe_name, /*   the enemy's name */
                              char* weapon)   /*   the player's weapon   */
#endif
{
  char roll; /* random roll used to pick an outcome */

#ifdef GCWINNT
  roll = random(7) + 1;
#else
  roll = rand() * 7L / 32768L + 1;
#endif
  prf(colour_to_ansi_buf1("\n\n`2"));
  /* blow 1: the neck and the pressure */
  if (roll == 1) {
    prf(colour_to_ansi_buf1("  In a swift move you have `0%s`2 by the"
                            " neck and begin to\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  exert huge amounts of pressure.  You hear"
                            " a sickening crack."));
  }
  /* blow 2: the legs */
  if (roll == 2) {
    prf(colour_to_ansi_buf1("  In a spectacular move, you drive your weapon"
                            " up between `0%s`2's\n"),
        foe_name);
    prf(colour_to_ansi_buf1("  legs.  You grin as your %s crunches noisily."),
        weapon);
  }
  /* blow 3: the left arm */
  if (roll == 3) {
    prf(
        colour_to_ansi_buf1("  Seeing an opening, you feel your tendons"
                            " strain as you swing your\n"));
    prf(colour_to_ansi_buf1("  %s.  `0%s's`2 left arm falls to the ground,\n"),
        weapon, foe_name);
    prf(colour_to_ansi_buf1("  a gout of blood pulsating at the stump."));
  }
  /* blow 4: the belly */
  if (roll == 4) {
    prf(
        colour_to_ansi_buf1("  You duck an uncontrolled swing, and retaliate"
                            " by slicing a wide gash\n"));
    prf(colour_to_ansi_buf1("  under `0%s's`2 belly.  You feel sick as"
                            " steamy intestines\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  slither out into a pile at your enemy's"
                            " feet."));
  }
  /* blow 5: the enemy's nose */
  if (roll == 5) {
    prf(colour_to_ansi_buf1("  In a scream of rage, you brandish your"
                            " %s wildly.  The\n"),
        weapon);
    prf(colour_to_ansi_buf1("  surprised `0%s`2 misses a parry, and you"
                            " are able to send your\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  enemy's nose into the air with a smooth"
                            " blow."));
  }
  /* blow 6: the severed head */
  if (roll == 6) {
    prf(colour_to_ansi_buf1("  After exchanging blows & blocks for nearly"
                            " a minute, `0%s\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  `2gets too fancy, and as a result an attempt"
                            " to jump a low swing results\n"));
    prf(
        colour_to_ansi_buf1("  in the severing of your enemy's left leg."
                            "  His remaining leg slips in\n"));
    prf(colour_to_ansi_buf1("  blood."));
  }
  /* blow 7: the weapon through the skull */
  if (roll == 7) {
    prf(colour_to_ansi_buf1("  You swing your giant %s as hard as you"
                            " can, intending to\n"),
        weapon);
    prf(
        colour_to_ansi_buf1("  drive it into the fiend's side.  Intead"
                            " he ducks, and your blade slides\n"));
    prf(
        colour_to_ansi_buf1("  right into the top part of his skull. "
                            " He stares at you in horror.  The\n"));
    prf(
        colour_to_ansi_buf1("  creature's warm brain slides smoothly from"
                            " the cloven skull and lands\n"));
    prf(
        colour_to_ansi_buf1("  with a soft plop on your shoe.  You kick"
                            " it away, disgusted."));
  }
}

#ifdef GCWINNT
/*
Shows one of five cunning finishing moves, picked at random, that the
player uses on an enemy.  foe_name is the enemy's name and weapon the
player's weapon, which one of the texts names.
*/
/* Print the alternate description of the winning fighter's finishing move. */
void show_cunning_finishing_move(                /* player's winning move, in words      */
                                 char *foe_name, /*   the enemy's name */
                                 char *weapon)   /*   the player's weapon   */
#else
/*
Shows one of five cunning finishing moves, picked at random, that the
player uses on an enemy.  foe_name is the enemy's name and weapon the
player's weapon, which one of the texts names.
*/
/* Print the alternate description of the winning fighter's finishing move. */
void show_cunning_finishing_move(/* player's winning move, in words      */
                                 char* foe_name, /*   the enemy's name */
                                 char* weapon)   /*   the player's weapon   */
#endif
{
  char roll; /* random roll used to pick an outcome */

#ifdef GCWINNT
  roll = random(5) + 1;
#else
  roll = rand() * 5L / 32768L + 1;
#endif
  prf(colour_to_ansi_buf1("\n\n`2"));
  /* move 1: pointing behind the enemy */
  if (roll == 1) {
    prf(colour_to_ansi_buf1("  You point behind your enemy, and yell \"Whats"
                            " that?!\"  `0%s\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  `2turns around stupidly, before the fool"
                            " realizes its error, there are\n"));
    prf(colour_to_ansi_buf1("  two daggers planted in its back."));
  }
  /* move 2: a thrown dagger */
  if (roll == 2) {
    prf(colour_to_ansi_buf1("  You suddenly find `0%s's`2 right eye very"
                            " unnatractive.\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  In a smooth motion you slide a dagger from"
                            " your boot into the air.  End\n"));
    prf(
        colour_to_ansi_buf1("  over end it flies, finding its mark.  Your"
                            " enemy's right eye \"pops\"."));
  }
  /* move 3: a scream into the neck */
  if (roll == 3) {
    prf(
        colour_to_ansi_buf1("  A devious plan enters your mind.  You fall"
                            " to the ground, clutching\n"));
    prf(colour_to_ansi_buf1("  at your chest.  The dumbfounded `0%s`2"
                            " drops his guard and\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  leans over you.  You scream \"Surprise"
                            " you hoochie fiend!\" and drive your\n"));
    prf(colour_to_ansi_buf1("  %s into his neck.  It's nice to be covered"
                            " with someone\n"),
        weapon);
    prf(colour_to_ansi_buf1("  else's blood for once."));
  }
  /* move 4: a wrist pinned down */
  if (roll == 4) {
    prf(colour_to_ansi_buf1("  You notice `0%s`2 is over extending its"
                            " leading leg.  With a flic\n"),
        foe_name);
    prf(
        colour_to_ansi_buf1("  of your wrist you pin it to the ground"
                            " with one of your tiny steel friends.\n"));
    prf(
        colour_to_ansi_buf1("  Your enemy yelps in surprise - it brings"
                            " a smile to your face."));
  }
  /* move 5: the enemy is talked out of it */
  if (roll == 5) {
    prf(
        colour_to_ansi_buf1("  You are struck - with an idea this time."
                            "  \"Wait!\" you cry. \"This thing\n"));
    prf(
        colour_to_ansi_buf1("  called war is a senseless monstrosity -"
                            " let us call a truce, my friend.\"\n"));
    prf(colour_to_ansi_buf1("  `0%s`2 lowers its weapon with a smile."
                            "  Right about then your\n"),
        foe_name);
    prf(colour_to_ansi_buf1("  enemy loses an arm."));
  }
}

#ifdef GCWINNT
/*
Cleans a line of text typed by a player, in place.  A "`" followed by
a colour code character is kept (the character itself is handled on
its own turn), any other "`" is dropped together with the character
after it; every other character from space up to "z" is kept and the
rest dropped.  The text is then run through replace_word_in_text once for
each of the format words %s, %d, %l and %u, for the form feed and for
each of the five words of the configuration record that are not set to
NONE, each time with an empty replacement, so these are taken out of
the text (replace_word_in_text takes the word out when the
replacement is empty).
*/
#else
/*
Cleans a line of text typed by a player, in place.  A "`" followed by
a colour code character is kept (the character itself is handled on
its own turn), any other "`" is dropped together with the character
after it; every other character from space up to "z" is kept and the
rest dropped.  The text is then run through replace_word_in_text once for
each of the format words %s, %d, %l and %u, for the form feed and for
each of the five words of the configuration record that are not set to
NONE, each time with an empty replacement, so these are taken out of
the text (replace_word_in_text takes the word out when the
replacement is empty).
*/
#endif
/* Cleans a line of text typed by a player, in place. */
void clean_player_text(           /* clean a line of text                 */
#ifdef GCWINNT
                       char *txt) /*   the text, changed in place         */
#else
                       char* txt) /*   the text, changed in place         */
#endif
{
  int i;
  char line[500]; /* one line of text being read or formatted */

  strcpy(line, "");
  /* keep the printable characters and the colour codes */
  for (i = 0; i < strlen(txt); i++) {
    if (txt[i] == '`') {
      /* a back-quote is kept only before a colour code */
      if (txt[i + 1] == '1' || txt[i + 1] == '2' || txt[i + 1] == '3' ||
          txt[i + 1] == '4' || txt[i + 1] == '5' || txt[i + 1] == '6' ||
          txt[i + 1] == '7' || txt[i + 1] == '8' || txt[i + 1] == '9' ||
          txt[i + 1] == '0' || txt[i + 1] == '!' || txt[i + 1] == '@' ||
          txt[i + 1] == '#' || txt[i + 1] == '$' || txt[i + 1] == '%' ||
          txt[i + 1] == '3') {
        append_character(line, txt[i]);
      } else {
        i++;
      }
    }
    /* any other character is kept when printable */
    else if (txt[i] > 31 && txt[i] < 123) {
      append_character(line, txt[i]);
    }
  }
  strcpy(txt, line);
  /* take out the format words and the form feed */
  replace_word_in_text("%s", "", txt);
  replace_word_in_text("%d", "", txt);
  replace_word_in_text("%l", "", txt);
  replace_word_in_text("%u", "", txt);
  sprintf(line, "%c", 12);
  replace_word_in_text(line, "", txt);
  /* and the five configured words, unless they are set to NONE */
  if (strlen(lordcfg.strip_word_1) >= 1 &&
      !sameas(lordcfg.strip_word_1, "NONE")) {
    replace_word_in_text(lordcfg.strip_word_1, "", txt);
  }
  if (strlen(lordcfg.strip_word_2) >= 1 &&
      !sameas(lordcfg.strip_word_2, "NONE")) {
    replace_word_in_text(lordcfg.strip_word_2, "", txt);
  }
  if (strlen(lordcfg.strip_word_3) >= 1 &&
      !sameas(lordcfg.strip_word_3, "NONE")) {
    replace_word_in_text(lordcfg.strip_word_3, "", txt);
  }
  if (strlen(lordcfg.strip_word_4) >= 1 &&
      !sameas(lordcfg.strip_word_4, "NONE")) {
    replace_word_in_text(lordcfg.strip_word_4, "", txt);
  }
  if (strlen(lordcfg.strip_word_5) >= 1 &&
      !sameas(lordcfg.strip_word_5, "NONE")) {
    replace_word_in_text(lordcfg.strip_word_5, "", txt);
  }
}

#ifdef GCWINNT
/*
Fills in the details of one of the twelve masters, picked by master_num
(1 to 12).  For a master from 1 to 11 it copies the master's name to
master_name, the weapon's name to weapon_name and the words said when
beaten to beaten_text, and stores the master's figures in strength,
hit_points and exp_needed (long) and in hp_gain, str_gain and def_gain
(int); the figures grow with the number.  Master 12 only gets a name
("yourself").  Any other number leaves everything alone.  Called by
training_master_hall with the level of the player as master_num.
*/
#else
/*
Fills in the details of one of the twelve masters, picked by master_num
(1 to 12).  For a master from 1 to 11 it copies the master's name to
master_name, the weapon's name to weapon_name and the words said when
beaten to beaten_text, and stores the master's figures in strength,
hit_points and exp_needed (long) and in hp_gain, str_gain and def_gain
(int); the figures grow with the number.  Master 12 only gets a name
("yourself").  Any other number leaves everything alone.  Called by
training_master_hall with the level of the player as master_num.
*/
#endif
/* Fill in the details of one of the twelve masters, picked by master_num (1
 * to 12). */
STATIC void
get_master_details(                   /* fill in a master's details           */
                   int master_num,    /*   the master, 1 to 12                */
#ifdef GCWINNT
                   char *master_name, /*   gets the master's name             */
                   char *weapon_name, /*   gets the weapon's name             */
                   long *strength,    /*   gets a first figure                */
                   long *hit_points,  /*   gets a second figure               */
                   char *beaten_text, /*   gets the words said when beaten    */
                   int *hp_gain,      /*   gets a third figure                */
                   int *str_gain,     /*   gets a fourth figure               */
                   int *def_gain,     /*   gets a fifth figure                */
                   long *exp_needed)  /*   gets a sixth figure                */
#else
                   char* master_name, /*   gets the master's name             */
                   char* weapon_name, /*   gets the weapon's name             */
                   long* strength,    /*   gets a first figure                */
                   long* hit_points,  /*   gets a second figure               */
                   char* beaten_text, /*   gets the words said when beaten    */
                   int* hp_gain,      /*   gets a third figure                */
                   int* str_gain,     /*   gets a fourth figure               */
                   int* def_gain,     /*   gets a fifth figure                */
                   long* exp_needed)  /*   gets a sixth figure                */
#endif
{
  /* each master has a block of its own, tested in turn */
  if (master_num == 1) {
    /* the first master */
    strcpy(master_name, "Halder");
#ifdef GCWINNT
    strcpy(weapon_name, "Short Sword");
#else
    strcpy(weapon_name, "Short Sword");
#endif
    *strength = 15L;
    *hit_points = 30L;
    strcpy(beaten_text, "Belar!!! You are truly a great warrior!");
    *hp_gain = 10;
    *str_gain = 5;
    *def_gain = 2;
    *exp_needed = 100L;
  }
  if (master_num == 2) {
    /* the second master */
    strcpy(master_name, "Barak");
    strcpy(weapon_name, "Battle Axe");
    *strength = 17L;
    *hit_points = 40L;
    strcpy(beaten_text, "Children Of Mara!  You have bested me?!!");
    *hp_gain = 15;
    *str_gain = 7;
    *def_gain = 3;
    *exp_needed = 400L;
  }
  if (master_num == 3) {
    /* the third master */
    strcpy(master_name, "Aragorn");
    strcpy(weapon_name, "Twin Swords");
    *strength = 35L;
    *hit_points = 70L;
    strcpy(beaten_text, "Torak's Eye!!! You are a great warrior!!");
    *hp_gain = 20;
    *str_gain = 10;
    *def_gain = 5;
    *exp_needed = 1000L;
  }
  if (master_num == 4) {
    /* the fourth master */
    strcpy(master_name, "Olodrin");
    strcpy(weapon_name, "Power Axe");
    *strength = 70L;
    *hit_points = 120L;
    strcpy(beaten_text, "Ye Gods!! You are a master warrior!");
    *hp_gain = 30;
    *str_gain = 12;
    *def_gain = 10;
    *exp_needed = 4000L;
  }
  if (master_num == 5) {
    /* the fifth master */
    strcpy(master_name, "Sandtiger");
    strcpy(weapon_name, "Blessed Sword");
    *strength = 100L;
    *hit_points = 200L;
    strcpy(beaten_text, "Very impressive...Very VERY impressive.");
    *hp_gain = 50;
    *str_gain = 20;
    *def_gain = 15;
    *exp_needed = 10000L;
  }
  if (master_num == 6) {
    /* the sixth master */
    strcpy(master_name, "Sparhawk");
#ifdef GCWINNT
    strcpy(weapon_name, "Double Bladed Sword");
#else
    strcpy(weapon_name, "Double Bladed Sword");
#endif
    *strength = 150L;
    *hit_points = 400L;
    strcpy(beaten_text, "This battle is yours.  You have fought with honor.");
    *hp_gain = 75;
    *str_gain = 35;
    *def_gain = 22;
    *exp_needed = 40000L;
  }
  if (master_num == 7) {
    /* the seventh master */
    strcpy(master_name, "Atsuko Sensei");
    strcpy(weapon_name, "Huge Carved Blade");
    *strength = 250L;
    *hit_points = 600L;
    strcpy(beaten_text, "Even though you can beat me, I am proud of you.");
    *hp_gain = 125;
    *str_gain = 50;
    *def_gain = 35;
    *exp_needed = 100000L;
  }
  if (master_num == 8) {
    /* the eighth master */
    strcpy(master_name, "Aladdin");
    strcpy(weapon_name, "Shiny Lamp");
    *strength = 350L;
    *hit_points = 800L;
    strcpy(beaten_text, "I don't need a genie to see that you beat me, man!");
    *hp_gain = 185;
    *str_gain = 75;
    *def_gain = 60;
    *exp_needed = 400000L;
  }
  if (master_num == 9) {
    /* the ninth master */
    strcpy(master_name, "Prince Caspian");
    strcpy(weapon_name, "Flashing Rapier");
    *strength = 500L;
    *hit_points = 1200L;
    strcpy(beaten_text, "Good show, chap!  Jolly good show!");
    *hp_gain = 250;
    *str_gain = 110;
    *def_gain = 80;
    *exp_needed = 1000000L;
  }
  if (master_num == 10) {
    /* the tenth master */
    strcpy(master_name, "Gandalf");
    strcpy(weapon_name, "Huge Fireballs");
    *strength = 800L;
    *hit_points = 1800L;
    strcpy(beaten_text, "Torak's Tooth!  You are friggin' Fantastic!");
    *hp_gain = 350;
    *str_gain = 150;
    *def_gain = 120;
    *exp_needed = 4000000L;
  }
  if (master_num == 11) {
    /* the eleventh master */
    strcpy(master_name, "Turgon");
    strcpy(weapon_name, "Ables Sword");
    *strength = 1200L;
    *hit_points = 2500L;
    strcpy(beaten_text, "You are a master warrior!");
    *hp_gain = 550;
    *str_gain = 200;
    *def_gain = 150;
    *exp_needed = 10000000L;
  }
  if (master_num == 12) {
    /* the twelfth entry has only a name */
    strcpy(master_name, "yourself");
  }
}

#ifdef GCWINNT
/*
Replaces the first place where find_str occurs in the text txt with repl,
whatever the case of the letters, and repeats until find_str no longer
occurs.  When the first letter of the match is in capitals (below "a")
the first letter of repl is made a capital.  Works on copies of 500
and 200 characters, so a longer text overflows them.
*/
/* Replace a matched word in the supplied text buffer. */
void replace_word_in_text(                /* replace a word in a text             */
                          char *find_str, /*   the word to find */
                          char *repl,     /*   what to put in its place           */
                          char *txt)      /*   the text, changed in place         */
#else
/*
Replaces the first place where find_str occurs in the text txt with repl,
whatever the case of the letters, and repeats until find_str no longer
occurs.  When the first letter of the match is in capitals (below "a")
the first letter of repl is made a capital.  Works on copies of 500
and 200 characters, so a longer text overflows them.
*/
/* Replace a matched word in the supplied text buffer. */
void replace_word_in_text(/* replace a word in a text             */
                          char* find_str, /*   the word to find */
                          char* repl, /*   what to put in its place           */
                          char* txt)  /*   the text, changed in place         */
#endif
{
  int i;
  int j;
  int k;
  char out[500]; /* rebuilt text containing the replacement */
  char find_up[200]; /* uppercase search term used for matching */
  char text_up[500]; /* uppercase copy used for matching */

again:
  /* upper case copies for the search */
  strcpy(out, "");
  strcpy(text_up, txt);
  strcpy(find_up, find_str);
  strupr(text_up);
  strupr(find_up);
  if (strstr(text_up, find_up) == NULL) {
    return;
  }
  /* walk the text, k counts the letters of the word matched so far */
  k = -1;
  strcpy(out, "");
  for (i = 0; strlen(txt) > i; i++) {
    if (k > -1) {
      if (toupper(txt[i]) == toupper(find_str[k])) {
        if (strlen(find_str) == k + 1) {
        found:
          /* i is the last letter of the match */
          i -= strlen(find_str);
          i++;
          /* the text before the match */
          for (j = 0; j < i; j++) {
            out[j] = txt[j];
          }
          /* the replacement */
          for (j = 0; strlen(repl) > j; j++) {
            out[i + j] = repl[j];
          }
          out[strlen(repl) + i] = 0;
          /* the text after the match */
          for (j = 0; strlen(txt) - i - strlen(find_str) > j; j++) {
            out[strlen(repl) + i + j] = txt[strlen(find_str) + i + j];
          }
          out[strlen(txt) - strlen(find_str) + strlen(repl)] = 0;
          strcpy(txt, out);
#ifdef GCWINNT
          goto again; /* (sic) BCC32 shares this earlier tail; a loop adds an exit edge and changes branch displacements (again). */
#else
          goto again;
#endif
        } else {
          k++;
        }
      } else {
        k = -1;
      }
    }
    if (k == -1) {
      if (toupper(txt[i]) == toupper(find_str[0])) {
        /* keep a capital at the start of the match */
        if ((unsigned char)txt[i] < 'a') {
          repl[0] = toupper(repl[0]);
        }
        k = 1;
        if (strlen(find_str) == 1) {
#ifdef GCWINNT
          goto found; /* (sic) BCC32 enters this shared block inside another arm; hoisting changes fallthrough and branch displacements (found). */
#else
          goto found;
#endif
        }
      }
    }
  }
}

#ifdef GCWINNT
/*
Cleans a line of text typed by a player (clean_player_text) and then
swaps eight rude words for mild ones, whatever their case: each rude
word is replaced through replace_word_in_text by the word that follows it
in this list.  The text is changed in place.
*/
#else
/*
Cleans a line of text typed by a player (clean_player_text) and then
swaps eight rude words for mild ones, whatever their case: each rude
word is replaced through replace_word_in_text by the word that follows it
in this list.  The text is changed in place.
*/
#endif
/* Apply configured word substitutions to player-entered text. */
void filter_rude_words(           /* clean and tone down typed text       */
#ifdef GCWINNT
                       char *txt) /*   the text, changed in place         */
#else
                       char* txt) /*   the text, changed in place         */
#endif
{
  clean_player_text(txt);
  replace_word_in_text("FUCK", "fudge", txt);
  replace_word_in_text("SHIT", "shoot", txt);
  replace_word_in_text("pussy", "kitty", txt);
  replace_word_in_text("dick", "richard", txt);
  replace_word_in_text("prick", "thorn", txt);
  replace_word_in_text("cock", "rooster", txt);
  replace_word_in_text("cunt", "meanie", txt);
  replace_word_in_text("penis", "pencil", txt);
}
