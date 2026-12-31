/* TTIPOL.C: BBSopoly for The Major BBS 6 (DOS), by Tessier Technologies, release of 1994-09-19.
 *
 * Rebuilt from TTIPOL.DLL.  The names and comments are ours; message names come from TTIPOL.MSG.  Remarks that start
 * with "Original:" mark behaviour that looks like a mistake and is kept as it is. */
#include "gcomm.h"
#include "majorbbs.h"
#include "ttipol.h"
#include "bbsopoly.h"

#ifdef GCWINNT
void EXPORT init__ttipol(void);
#else
void EXPORT init__inimon(void);
#endif
int game_logon(void);
int game_input(void);
int game_injoth(void);
void game_hangup(void);
void game_cleanup(void);
void game_delete(char *userid);
void game_shutdown(void);

void read_options(void);
void enter_module(void);
void list_others(void);
int in_module(int unum);
void add_text(int unum, char *text);
int first_word(char *text);
void show_text(int unum);
void draw_card(int unum, int place, int x, int y);
void send_to(int who);
void start_game(void);
int free_number(void);
void enter_game(int number);
int load_game(int number);
void clear_board(int unum);
void clear_window(int unum);
void show_window(int window);
int is_player(char *name);
int player_number(char *name);
void show_status(int unum);
void roll_dice(void);
void advance(int count);
int is_debt(void);
int next_turn(int last);
int is_sold(int place);
int owner_of(int place);
void give_place(int num, int place);
void save_game(int number);
void buy_place(void);
void pay_debt(void);
void join_game(void);
void update_window(int window, int num);
void log_move(char *text);
void show_stats(void);
void show_property(void);
void show_unsold(void);
void show_moves(void);
int rent_of(int place);
int whole_group(int place);
int has_place(int num, int place);
void land_on(int place);
void use_chest(int card, int action);
void use_chance(int card, int action);
void charge(int num, int owes_to, int amount);
void update_status(void);
int worth_of(int num);
void show_side(void);
void set_top(void);
void mortgage_place(void);
int find_place(char *name);
void show_card(void);
void unmortgage_place(void);
void shuffle_chance(void);
void shuffle_chest(void);
void go_to_jail(int num);
void use_jail_card(void);
void return_jail_card(void);
void pay_out(void);
void build_line(void);
int none_mortgaged(int place);
void update_supply(void);
int is_even(int place);
void sell_line(void);
void sell_group(void);
int clear_group(int place, int num);
void start_auction(int place);
void make_bid(void);
void end_auction(void);
int best_bidder(void);
void show_money(void);
void resign(void);
void show_help(void);
void add_score(char *name, int lost);
void show_high_scores(void);
void show_place(void);
void scan_game(void);
void scan_all(void);
void list_own_games(void);
void list_open_games(void);
void list_all_games(void);
void next_game(void);
int must_move(void);
void help_screen(int message);
int can_raise(int num);
void offer_trade(void);
int find_for(void);
void accept_trade(void);
void take_place(int num, int place);
void show_number(void);
int none_built(int place);
void delete_moves(void);
int is_activated(void);
char *rip_number(int value);
char *centered(char *text, int width);
void draw_piece(int num);
void draw_pieces(int unum);
void update_piece(int num);
void choose_piece(void);
int is_piece_taken(int piece);
void take_piece(void);
void draw_buildings(void);
void draw_hotel(int place);
void draw_houses(int place, int count);
void show_rip_player(void);
void draw_button(int position, int place);
void rip_click(void);
void send_rip(int number);
void update_names(void);
void show_chest(int card);
void show_chance(int card);
void show_rip_unsold(void);
void show_rip_moves(void);

struct space board[SPACES] = { /* Board rules and rendering data indexed by space. */
     {"Go", IS_RESTING, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 31, "00"},
     {"", IS_GROUP, 60, 30, 2, {10, 30, 90, 160, 250}, 338, 252, 372, 258, 50, 0, 34, "01"},
     {"Community Chest", IS_COMMUNITY, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 33, "00"},
     {"", IS_GROUP, 60, 30, 4, {20, 60, 180, 320, 450}, 266, 252, 300, 258, 50, 0, 34, "01"},
     {"Income Tax", IS_INCOME, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 37, "00"},
     {"Reading Railroad", IS_RAILROAD, 200, 100, 0, {25, 50, 100, 200, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"", IS_GROUP, 100, 50, 6, {30, 90, 270, 400, 550}, 158, 252, 192, 258, 50, 0, 36, "0B"},
     {"Chance", IS_CHANCE, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 31, "00"},
     {"", IS_GROUP, 100, 50, 6, {30, 90, 270, 400, 550}, 86, 252, 120, 258, 50, 0, 36, "0B"},
     {"", IS_GROUP, 120, 60, 8, {40, 100, 300, 450, 600}, 50, 252, 84, 258, 50, 0, 36, "0B"},
     {"(Just Visiting)", IS_RESTING, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 37, "00"},
     {"", IS_GROUP, 140, 70, 10, {50, 150, 450, 625, 750}, 40, 228, 48, 250, 100, 0, 35, "0D"},
     {"Electric Company", IS_UTILITY, 150, 75, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"", IS_GROUP, 140, 70, 10, {50, 150, 450, 625, 750}, 40, 180, 48, 202, 100, 0, 35, "0D"},
     {"", IS_GROUP, 160, 80, 12, {60, 180, 500, 700, 900}, 40, 156, 48, 178, 100, 0, 35, "0D"},
     {"Pennsylvania Railroad", IS_RAILROAD, 200, 100, 0, {25, 50, 100, 200, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"", IS_GROUP, 180, 90, 14, {70, 200, 550, 750, 950}, 40, 109, 48, 130, 100, 0, 33, "06"},
     {"Community Chest", IS_COMMUNITY, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 33, "00"},
     {"", IS_GROUP, 180, 90, 14, {70, 200, 550, 750, 950}, 40, 61, 48, 83, 100, 0, 33, "06"},
     {"", IS_GROUP, 200, 100, 16, {80, 220, 600, 800, 1000}, 40, 37, 48, 59, 100, 0, 33, "06"},
     {"Free Parking", IS_RESTING, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 31, "00"},
     {"", IS_GROUP, 220, 110, 18, {90, 250, 700, 875, 1050}, 50, 29, 84, 35, 150, 1, 31, "04"},
     {"Chance", IS_CHANCE, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 31, "00"},
     {"", IS_GROUP, 220, 110, 18, {90, 250, 700, 875, 1050}, 122, 29, 156, 35, 150, 1, 31, "04"},
     {"", IS_GROUP, 240, 120, 20, {100, 300, 750, 925, 1100}, 159, 29, 192, 35, 150, 1, 31, "04"},
     {"B&O Railroad", IS_RAILROAD, 200, 100, 0, {25, 50, 100, 200, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"", IS_GROUP, 260, 130, 22, {110, 330, 800, 975, 1150}, 230, 29, 264, 35, 150, 1, 33, "0E"},
     {"", IS_GROUP, 260, 130, 22, {110, 330, 800, 975, 1150}, 266, 29, 300, 35, 150, 1, 33, "0E"},
     {"Water Works", IS_UTILITY, 150, 75, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"", IS_GROUP, 280, 140, 24, {120, 360, 850, 1025, 1200}, 338, 29, 372, 35, 150, 1, 33, "0E"},
     {"Go To Jail", IS_GO_TO_JAIL, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 0, 0, "00"},
     {"", IS_GROUP, 300, 150, 26, {130, 390, 900, 1100, 1275}, 374, 37, 382, 59, 200, 0, 32, "0A"},
     {"", IS_GROUP, 300, 150, 26, {130, 390, 900, 1100, 1275}, 374, 61, 382, 83, 200, 0, 32, "0A"},
     {"Community Chest", IS_COMMUNITY, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 33, "00"},
     {"", IS_GROUP, 320, 160, 28, {150, 450, 1000, 1200, 1400}, 374, 109, 382, 130, 200, 0, 32, "0A"},
     {"Short Line Railroad", IS_RAILROAD, 200, 100, 0, {25, 50, 100, 200, 0}, 0, 0, 0, 0, 0, 1, 37, "0F"},
     {"Chance", IS_CHANCE, 0, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 31, "00"},
     {"", IS_GROUP, 350, 175, 35, {175, 500, 1100, 1300, 1500}, 374, 180, 382, 202, 200, 1, 34, "09"},
     {"Luxury Tax", IS_LUXURY, 75, 0, 0, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0, 1, 37, "09"},
     {"", IS_GROUP, 400, 200, 50, {200, 600, 1400, 1700, 2000}, 374, 228, 382, 250, 200, 1, 34, "09"}
};

struct card chest_card[CARDS] = { /* Message and action data for the Community Chest deck. */
     {"Grand Opera Opening!  COLLECT $50 FROM EACH PLAYER.",
      COLLECT_ALL, 50, 0},
     {"You inherit $100.",
      COLLECT, 100, 0},
     {"From sale of stock, YOU GET $45.",
      COLLECT, 45, 0},
     {"You have won second prize in a beauty contest, COLLECT $10.",
      COLLECT_ALL, 10, 0},
     {"Advance to go! COLLECT $200.",
      ADVANCE, 0, 0},
     {"You are assessed for phone repairs.  $40 PER 2400  $115 PER 9600.",
      REPAIRS, 40, 115},
     {"Bank error in your favor, COLLECT $200.",
      COLLECT, 200, 0},
     {"Receive for services $25.",
      COLLECT, 25, 0},
     {"Go to JAIL.  Go directly to JAIL.  Do not pass GO, Do not collect "
      "$200.",
      DIRECT_JAIL, 0, 0},
     {"Pay hospital $100.",
      PAY_BANK, 100, 0},
     {"Income tax refund, COLLECT $20.",
      COLLECT, 20, 0},
     {"Pay school tax of $150.",
      PAY_BANK, 150, 0},
     {"Life Insurance matures, COLLECT $100.",
      COLLECT, 100, 0},
     {"Xmas fund matures, COLLECT $100.",
      COLLECT, 100, 0},
     {"Get out of Jail FREE!",
      FREE_CARD, 100, 0},
     {"Doctors fee, PAY $50",
      PAY_BANK, 50, 0}
};

struct chance chance_card[CARDS] = { /* Message and action data for the Chance deck. */
     {"Advance token to the nearest Railroad and pay owner Twice the Rental "
      "to which he is otherwise entitled.  If Railroad is unowned, you may "
      "buy it from the bank.",
      NEXT_RAILROAD, 0, 0},
     {"Go back 3 spaces.",
      GO_BACK, 3, 0},
     {"Make general repairs on all your stuff.  For each 2400 PAY $25.  For "
      "each 9600 PAY $100.",
      REPAIRS, 25, 100},
     {"Get out of jail FREE!.",
      FREE_CARD, 0, 0},
     {"Advance token to the nearest Railroad and pay owner Twice the Rental "
      "to which he is otherwise entitled.  If Railroad is unowned, you may "
      "buy it from the bank.",
      NEXT_RAILROAD, 0, 0},
     {"You have been elected Chairman of the Board, pay each player $50.",
      PAY_ALL, 50, 0},
     {"Advance to KBBS.  If you pass go, collect $200!",
      ADVANCE, 11, 0},
     {"Advance to go, COLLECT $200.",
      ADVANCE, 0, 0},
     {"Advance to The Castle.",
      ADVANCE, 24, 0},
     {"Go to Jail.  Go directly to Jail.  Do not pass go, do not collect "
      "$200.",
      DIRECT_JAIL, 0, 0},
     {"Take a walk on -------------------------.  Advance token to "
      "-------------------------.",
      ADVANCE, 39, 0},
     {"Take a ride on the Reading.  If you pass go collect $200!",
      ADVANCE, 5, 0},
     {"Advance token to nearest Utility.  If UNOWNED you may buy it from the "
      "bak.  If OWNED, throw dice and pay ower ten times the amount thrown.",
      NEXT_UTILITY, 0, 0},
     {"Your building and loan matures.  Collect $150!",
      COLLECT, 150, 0},
     {"Pay poor tax of $15!",
      PAY_BANK, 15, 0},
     {"Bank pays you dividend of $50",
      COLLECT, 50, 0}
};

struct module game_module = { /* BBS lifecycle and input callbacks. */
     "",                           /* the name comes from TTIPOL.MDF           */
     game_logon,
     game_input,
     dfsthn,
     game_injoth,
     NULL,
     game_hangup,
     game_cleanup,
     game_delete,
     game_shutdown
};

char *command_name[COMMANDS] = { /* Help keywords in catalog order. */
     "BANKRUPT", "BID", "BOUGHT", "BUILD", "CARD",
     "HIGH", "JOIN", "LIST", "LIST ALL", "MONEY",
     "MORTGAGE", "MOVES", "NEXT", "NUM", "OPEN",
     "PAY OUT", "PLACE", "PROP", "RESIGN", "ROLL",
     "SCAN", "SCAN ALL", "SELL", "SELL ALL", "START",
     "STATS", "TOP", "TRADE", "UNMORTGAGE", "USE CARD"
};

char *piece_name[PIECES] = {      /* icon files */
     "POLCAR", "POLBOOT", "POLHAT", "POLIRON", "POLGUN",
     "POLSHIP", "POLWAGON", "POLTHIM", "POLDOG", "POLHORSE"
};

#ifdef GCWINNT
HMCVFILE messages; /* Handle for the module's message catalog. */
#else
FILE *messages; /* Handle for the module's message catalog. */
#endif
BTVFILE *move_file; /* Handle for the move-log Btrieve file. */
BTVFILE *game_file; /* Handle for the saved-game Btrieve file. */
BTVFILE *high_file; /* Handle for the high-score Btrieve file. */
struct game game;                  /* the game that is loaded                  */
struct highscore high; /* Score record used for updates and ranking. */
struct move move; /* Move record used for logging and display. */
int min_games;                     /* games needed to be in the high scores    */
int start_days;                    /* days a game may wait for its start       */
int idle_days;                     /* days a game may stand still              */
int logon_alert; /* Whether logon notices are enabled. */
int module_number; /* Host state assigned to BBSopoly. */
int word_size;                     /* bytes in the word first_word() found     */
int double_rent;                   /* sent here by a card: twice the rent      */
char activation_code[15]; /* Registration setting read from the catalog. */
char number_text[3];               /* result of rip_number()                   */
char corner_text[4];               /* never filled                             */
char *house_name; /* Configured display name for a house. */
char *hotel_name; /* Configured display name for a hotel. */

/* Register the BBS module and open the message, game, score, and move files. */
#ifdef GCWINNT
void EXPORT init__ttipol(void)
#else
void EXPORT init__inimon(void)
#endif
{
     stzcpy(game_module.descrp, gmdnam("TTIPOL.MDF"), MNMSIZ);
     module_number = register_module(&game_module);
     messages = opnmsg("TTIPOL.MCV");
     setmbk(messages);
     game_file = opnbtv("TTIPOLGM.DAT", GAME_SIZE);
     high_file = opnbtv("TTIPOLHI.DAT", HIGH_SIZE);
     move_file = opnbtv("TTIPOLAU.DAT", MOVE_SIZE);
     read_options();
}

/* Notify the user about pending BBSopoly activity when they log on. */
int game_logon(void)
{
     if (logon_alert) {
          setmbk(messages);
          setbtv(game_file);
          if (qrybtv(usaptr->userid, 1, GET_EQUAL)) {
               prfmsg(THISGAM);
               do {
                    gabbtv(&game, absbtv(), 1);
                    if (!sameas(game.turn, usaptr->userid)) {
                         break;
                    }
                    prfmsg(GAMEIN, game.number);
               } while (qnpbtv(GET_NEXT));
               prfmsg(BAKSPC);
               outprf(usrnum);
               clrprf();
          }
     }
     return 0;
}

/* Dispatch terminal input according to the current board screen and command. */
int game_input(void)
{
     setmbk(messages);
     setbtv(game_file);
     switch (usrptr->substt) {
     case 0:
          if (!is_activated()) {
               if (usrptr->flags & MASTER) {
                    prfmsg(SYSREG);
               }
               else {
                    prfmsg(NOTREG);
               }
               outprf(usrnum);
               return 0;
          }
          if (!usaptr->ansifl & ANSON) {
               prfmsg(CNTANS);
               return 0;
          }
          btuxnf(usrnum, 0, 0);
          enter_module();
          break;
     case HELPME:
          if (margc == 1 && sameas(margv[0], "X")) {
               ses->game = ses->saved_game;
               prfmsg(RETHLP, usaptr->userid);
               send_to(TO_GAME);
               prfmsg(RIPBOA);
               prfmsg(SIGN);
               prfmsg(INTRO);
               prfmsg(RIPSC1);
               prfmsg(PROPBUT);
               outprf(usrnum);
               draw_card(usrnum, GO_SPACE, 427, 140);
               ses->top_on = 1;
               prfmsg(usrptr->substt = INPUT);
               prfmsg(MONANS);
          }
          else if (margc == 1 && atoi(margv[0]) > 0 && atoi(margv[0]) < COMMANDS+1) {
               sprintf(input, "HELP %s", command_name[atoi(margv[0])-1]);
               parsin();
               show_help();
          }
          break;
     case INPUT:
          if (margc == 0) {
               break;
          }
          if (margc == 1) {
               if (sameas(margv[0], "RESIGN") || sameas(margv[0], "BANKRUPT")) {
                    resign();
                    break;
               }
               if (sameas(margv[0], "NEXT") || sameas(margv[0], "N")) {
                    next_game();
                    break;
               }
               if (sameas(margv[0], "LIST")) {
                    list_own_games();
                    break;
               }
               if (sameas(margv[0], "OPEN")) {
                    list_open_games();
                    break;
               }
               if (sameas(margv[0], "SCAN")) {
                    scan_game();
                    break;
               }
               if (sameas(margv[0], "PLACE")) {
                    show_place();
                    break;
               }
               if (sameas(margv[0], "HIGH")) {
                    show_high_scores();
                    break;
               }
               if (sameas(margv[0], "MONEY")) {
                    show_money();
                    break;
               }
               if (sameas(margv[0], "X")) {
                    prfmsg(CLEAR);
                    outprf(usrnum);
                    return 0;
               }
               if (sameas(margv[0], "START")) {
                    start_game();
                    break;
               }
               if (sameas(margv[0], "ROLL") || sameas(margv[0], "R")) {
                    roll_dice();
                    break;
               }
               if (sameas(margv[0], "JOIN")) {
                    join_game();
                    break;
               }
               if (atoi(margv[0]) > 0) {
                    enter_game(atoi(margv[0]));
                    break;
               }
               if (sameas(margv[0], "BOUGHT")) {
                    show_unsold();
                    break;
               }
               if (ses->rip) {
                    if (sameas(margv[0], "RM")) {
                         prfmsg(ses->rip_command = RIPMORT);
                         break;
                    }
                    if (sameas(margv[0], "RU")) {
                         prfmsg(ses->rip_command = RIPUMORT);
                         break;
                    }
                    if (sameas(margv[0], "RS")) {
                         prfmsg(ses->rip_command = RIPSELL);
                         break;
                    }
                    if (sameas(margv[0], "RSA")) {
                         prfmsg(ses->rip_command = RIPSELLA);
                         break;
                    }
                    if (sameas(margv[0], "RB")) {
                         prfmsg(ses->rip_command = RIPBUILD);
                         break;
                    }
               }
          }
          if (margc == 1 && strlen(margv[0]) > 2 && margv[0][0] == 'M' && margv[0][1] == 'P'
              && alldgs(margv[0]+2)) {
               if (ses->game == 0) {
                    prfmsg(GOTBGAM);
                    break;
               }
               if (ses->rip_command == 0) {
                    draw_card(usrnum, atoi(margv[0]+2), 427, 140);
               }
               rip_click();
               break;
          }
          if (margc == 2) {
               if (ses->rip) {
                    if (sameas(margv[0], "RIPSTATS") && atoi(margv[1]) >= 0 && atoi(margv[1]) < PLAYERS) {
                         if (ses->game == 0) {
                              prfmsg(GOTBGAM);
                              break;
                         }
                         show_rip_player();
                         break;
                    }
                    if (sameas(margv[0], "RPIECE")) {
                         take_piece();
                         break;
                    }
                    if (sameas(margv[0], "RIPSCREEN") && sameas(margv[1], "1")) {
                         ses->rip_screen = 1;
                         prfmsg(RIPSC1);
                         prfmsg(PROPBUT);
                         break;
                    }
                    if (sameas(margv[0], "RIPSCREEN") && sameas(margv[1], "2")) {
                         if (ses->game == 0) {
                              prfmsg(GOTBGAM);
                              break;
                         }
                         load_game(ses->game);
                         ses->rip_screen = 2;
                         prfmsg(RIPSC2, game.player[0].name, game.player[1].name, game.player[2].name,
                              game.player[3].name, game.player[4].name, game.player[5].name, game.player[6].name,
                              game.player[7].name);
                         prfmsg(PROPBUT);
                         break;
                    }
               }
               if (sameas(margv[0], "BID")) {
                    make_bid();
                    break;
               }
               if (sameas(margv[0], "SCAN") && sameas(margv[1], "ALL")) {
                    scan_all();
                    break;
               }
               if (sameas(margv[0], "LIST") && sameas(margv[1], "ALL")) {
                    list_all_games();
                    break;
               }
               if (sameas(margv[0], "TOP")) {
                    set_top();
                    break;
               }
               if (sameas(margv[0], "USE") && sameas(margv[1], "CARD")) {
                    use_jail_card();
                    break;
               }
               if (sameas(margv[0], "PAY") && sameas(margv[1], "OUT")) {
                    pay_out();
                    break;
               }
          }
          if (sameas(margv[0], "SELL") && sameas(margv[1], "ALL")) {
               sell_group();
          }
          else if (sameas(margv[0], "ACCEPT")) {
               accept_trade();
          }
          else if (sameas(margv[0], "NUM")) {
               show_number();
          }
          else if (sameas(margv[0], "SELL")) {
               sell_line();
          }
          else if (sameas(margv[0], "BUILD")) {
               build_line();
          }
          else if (sameas(margv[0], "TRADE")) {
               offer_trade();
          }
          else if (sameas(margv[0], "CARD")) {
               show_card();
          }
          else if (sameas(margv[0], "MORTGAGE") || sameas(margv[0], "M")) {
               mortgage_place();
          }
          else if (sameas(margv[0], "UNMORTGAGE") || sameas(margv[0], "U")) {
               unmortgage_place();
          }
          else if (sameas(margv[0], "STATS")) {
               show_stats();
          }
          else if (sameas(margv[0], "PROP")) {
               show_property();
          }
          else if (sameas(margv[0], "MOVES")) {
               show_moves();
          }
          else if (sameas(margv[0], "HELP") || sameas(margv[0], "?")) {
               show_help();
          }
          else {
               send_to(TO_GAME_TOLD);
          }
          break;
     case WANBUY:
          if (margc != 0) {
               if (sameto(margv[0], "NO")) {
                    prfmsg(NOTPUR);
                    send_to(TO_GAME);
                    load_game(ses->game);
                    start_auction(game.player[game.current].place);
                    game.may_buy = 0;
                    game.current = next_turn(game.current);
                    save_game(ses->game);
                    usrptr->substt = INPUT;
                    break;
               }
               if (sameto(margv[0], "YES")) {
                    buy_place();
                    usrptr->substt = INPUT;
                    break;
               }
          }
          prfmsg(WANBUY);
          outprf(usrnum);
          clrprf();
          prfmsg(MAKSEL);
          break;
     }
     if (strlen(prfbuf) != 0) {
          send_to(TO_USER);
     }
     pay_debt();
     if (usrptr->substt != WANBUY) {
          prfmsg(INPUT);
          prfmsg(MONANS);
          outprf(usrnum);
          clrprf();
     }
     return 1;
}

/* Handle carrier loss for a user who was in BBSopoly. */
void game_hangup(void)
{
     if (usrptr->state == module_number) {
          setmbk(messages);
          prfmsg(ZAPPED, usaptr->userid);
          send_to(TO_GAME);
     }
}

#pragma argsused
/* Keep recorded games and scores when the host deletes an account. */
void game_delete(char *userid)     /* games and scores of a deleted user stay  */
{
}

/* Close the message catalog and Btrieve files. */
void game_shutdown(void)
{
     clsbtv(game_file);
     clsbtv(high_file);
     clsbtv(move_file);
     clsmsg(messages);
}

/* Read the catalog options and apply configured property names. */
void read_options(void)
{
     int i, unnamed; /* Board index and count of names supplied by catalog options. */

     dclvda(sizeof(struct session));
     double_rent = 0;
     logon_alert = ynopt(LOGON);
     idle_days = numopt(DELETE, 1, 1000);
     start_days = numopt(DELSTA, 1, 1000);
     min_games = numopt(REQGAM, 1, 100);
     srand((unsigned)time(NULL));
     house_name = stgopt(NAME1);
     hotel_name = stgopt(NAME2);
     setmem(activation_code, sizeof(activation_code), 0);
     unnamed = 0;
     for (i = 0 ; i < SPACES ; i++) {
          if (strlen(board[i].name) == 0) {
               strcpy(board[i].name, stgopt(unnamed+MONS1));
               unnamed++;
          }
     }
     strcpy(activation_code, stgopt(ACTCOD));
     sprintf(chance_card[2].text, "Make general repairs to all your stuff.  For each %s pay $25.   "
          "For each %s pay $100", house_name, hotel_name);
     sprintf(chance_card[6].text, "Advance to %s.  If you pass go, collect $200", board[11].name);
     sprintf(chance_card[8].text, "Advance to %s.", board[24].name);
     sprintf(chance_card[10].text, "Take a walk on the %s.  Advance token to %s.", board[39].name, board[39].name);
     sprintf(chest_card[5].text, "You are assesed for repairs.  $40 PER %s  $115 PER %s.", house_name, hotel_name);
}

/* Initialize this user's BBSopoly session and display the entry screen. */
void enter_module(void)
{
     setmem(ses->text, sizeof(ses->text), 0);
     ses->game = 0;
     ses->window = 0;
     ses->shown_player = 0;
     ses->top_on = 0;
     ses->side = 0;
     ses->trade_with = -1;
     ses->rip = 0;
     ses->rip_command = 0;
     if (samein("/RIP", languages[clingo]->name)) {
          ses->rip_screen = 1;
          ses->rip = 1;
     }
     prfmsg(MONBOA);
     prfmsg(RIPBOA);
     prfmsg(SIGN);
     prfmsg(INTRO);
     prfmsg(RIPSC1);
     prfmsg(PROPBUT);
     outprf(usrnum);
     draw_card(usrnum, GO_SPACE, 427, 140);
     ses->top_on = 1;
     prfmsg(usrptr->substt = INPUT);
     prfmsg(MONANS);
     outprf(usrnum);
     clrprf();
     prfmsg(ARRIVED, usaptr->userid);
     send_to(TO_GAME);
     prfmsg(WELCOM);
     list_others();
}

/* List the other online users in BBSopoly. */
void list_others(void)
{
     int i, count;

     count = 0;
     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && i != usrnum && othses(i)->game == ses->game) {
               count++;
               othuap = uacoff(i);
               if (count > 1) {
                    prfmsg(WHOHR2, othuap->userid);
               }
               else {
                    prfmsg(WHOHR1, ses->game, othuap->userid);
               }
          }
     }
     if (count == 0) {
          prfmsg(ONYHRE);
     }
     else {
          prfmsg(PERIOD);
     }
}

/* Test whether the supplied channel is currently in BBSopoly. */
int in_module(int unum)
{
     if (user_state(unum) == module_number) {
          return 1;
     }
     return 0;
}

/* Add a message to the session's rolling board text window. */
void add_text(int unum, char *text)
{
     int i;
     char *rest;
     int length;
     char line[TEXT_WIDTH];

     rest = text;
     setmem(line, sizeof(line), 0);
     length = first_word(rest);
     strncat(line, rest, word_size);
     while (*rest != '\0') {
          switch (*rest) {
          case ' ':
               rest++;
               length += first_word(rest);
               if (length+1 > 75) {
                    for (i = 1 ; i < TEXT_LINES ; i++) {
                         setmem(othses(unum)->text[i-1], TEXT_WIDTH, 0);
                         strcpy(othses(unum)->text[i-1], othses(unum)->text[i]);
                    }
                    setmem(othses(unum)->text[TEXT_LINES-1], TEXT_WIDTH, 0);
                    strcpy(othses(unum)->text[TEXT_LINES-1], line);
                    setmem(line, sizeof(line), 0);
                    while (*rest == ' ' || *rest == '\r' || *rest == '\n') {
                         rest++;
                    }
                    length = first_word(rest);
                    strncat(line, rest, word_size);
               }
               else {
                    length++;
                    strcat(line, " ");
                    strncat(line, rest, word_size);
               }
               break;
          case '\n':
          case '\r':
               rest++;
               for (i = 1 ; i < TEXT_LINES ; i++) {
                    setmem(othses(unum)->text[i-1], TEXT_WIDTH, 0);
                    strcpy(othses(unum)->text[i-1], othses(unum)->text[i]);
               }
               setmem(othses(unum)->text[TEXT_LINES-1], TEXT_WIDTH, 0);
               strcpy(othses(unum)->text[TEXT_LINES-1], line);
               setmem(line, sizeof(line), 0);
               while (*rest == ' ' || *rest == '\r' || *rest == '\n') {
                    rest++;
               }
               if (*rest != '\0') {
                    length = first_word(rest);
                    strncat(line, rest, word_size);
               }
               break;
          default:
               rest++;
               break;
          }
     }
     show_text(unum);
}

/* Find the length of the leading word in a line. */
int first_word(char *text)         /* its size on the screen; word_size: bytes */
{
     int i;
     char word[TEXT_WIDTH];

     i = 0;
     while (text[i] != '\0' && text[i] != ' ' && text[i] != '\r' && text[i] != '\n') {
          i++;
     }
     setmem(word, sizeof(word), 0);
     strncpy(word, text, i);
     stpans(word);
     word_size = i;
     return strlen(word);
}

/* Redraw the recent messages at the foot of the terminal board. */
void show_text(int unum)
{
     int i;

     strncpy(vdatmp, prfbuf, vdasiz-1);
     vdatmp[vdasiz-1] = '\0';
     clrprf();
     prf("\33[s");
     for (i = 0 ; i < TEXT_LINES ; i++) {
          prfmsg(PRNBUF, i+21, othses(unum)->text[i]);
     }
     prf("\33[u");
     prfmsg(MONANS);
     outprf(unum);
     clrprf();
     prf(vdatmp);
}

/* Render the named board space in the card area. */
void draw_card(int unum, int place, int x, int y)
{
     prfmsg(RIPBOX1, rip_number(x), rip_number(y), rip_number(x+180), rip_number(y+144));
     if (game.lines[place] == MORTGAGED) {
          prfmsg(RIPMORTG, rip_number(x), rip_number(y));
          prfmsg(RIPRNAM, rip_number(x+21), rip_number(y+29), centered(board[place].name, 12));
          prfmsg(RIPRNAM, rip_number(x+21), rip_number(y+73), centered(spr("FOR $%d", board[place].mortgage), 12));
          prfmsg(WHITE);
          prfmsg(MORNAM, 15-strlen(board[place].name)/2, board[place].name);
          prfmsg(MORPRI, board[place].mortgage);
     }
     else {
          switch (place) {
          case 1:
          case 3:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "01", rip_number(x+19), rip_number(y+17));
               prfmsg(BLUE, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 37:
          case 39:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "09", rip_number(x+19), rip_number(y+17));
               prfmsg(LBLUE, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 6:
          case 8:
          case 9:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "0B", rip_number(x+19), rip_number(y+17));
               prfmsg(CYAN, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 11:
          case 13:
          case 14:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "0D", rip_number(x+19), rip_number(y+17));
               prfmsg(MAGENTA, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 16:
          case 18:
          case 19:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "06", rip_number(x+19), rip_number(y+17));
               prfmsg(ORANGE, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 26:
          case 27:
          case 29:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "0E", rip_number(x+19), rip_number(y+17));
               prfmsg(YELLOW, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 21:
          case 23:
          case 24:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "04", rip_number(x+19), rip_number(y+17));
               prfmsg(RED, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 31:
          case 32:
          case 34:
               prfmsg(RIPBOX2, rip_number(x+9), rip_number(y+8), rip_number(x+171), rip_number(y+136));
               prfmsg(RIPBOX3, rip_number(x+18), rip_number(y+16), rip_number(x+162), rip_number(y+40));
               prfmsg(RIPFILL, "0A", rip_number(x+19), rip_number(y+17));
               prfmsg(GREEN, house_name, house_name, house_name, house_name, hotel_name, house_name, hotel_name,
                    house_name);
               break;
          case 2:
          case 17:
          case 33:
               prfmsg(RIPCOM, rip_number(x), rip_number(y));
               prfmsg(COMMUN);
               break;
          case 7:
          case 22:
          case 36:
               prfmsg(RIPCHA, rip_number(x), rip_number(y));
               prfmsg(CHANCE);
               break;
          case INCOME_TAX:
               prfmsg(RIPINC, rip_number(x), rip_number(y));
               prfmsg(INCOME);
               break;
          case 5:
          case 15:
          case 25:
          case 35:
               prfmsg(RIPRAIL, rip_number(x), rip_number(y));
               prfmsg(RIPRNAM, rip_number(x+19), rip_number(y+49), centered(board[place].name, 12));
               prfmsg(RAIL);
               break;
          case GO_SPACE:
               prfmsg(RIPGO, rip_number(x), rip_number(y));
               prfmsg(GO);
               break;
          case JAIL_SPACE:
               prfmsg(RIPJAIL, rip_number(x), rip_number(y));
               prfmsg(JAIL);
               break;
          case ELECTRIC:
               prfmsg(RIPELEC, rip_number(x), rip_number(y));
               prfmsg(ELEC);
               break;
          case 20:
               prfmsg(RIPFREE, rip_number(x), rip_number(y));
               prfmsg(FREE);
               break;
          case 38:
               prfmsg(RIPLUX, rip_number(x), rip_number(y));
               prfmsg(LUXURY);
               break;
          case WATER_WORKS:
               prfmsg(RIPWAT, rip_number(x), rip_number(y));
               prfmsg(WATER);
               break;
          case 30:
               prfmsg(RIPGOTO, rip_number(x), rip_number(y));
               prfmsg(GOJAIL);
               break;
          }
     }
     if (board[place].type == IS_GROUP && game.lines[place] != MORTGAGED) {
          prfmsg(RIPREN, rip_number(x+66), rip_number(y+40), board[place].rent);
          prfmsg(RIPHOS, rip_number(x+25), rip_number(y+52), 1, ' ', '$', board[place].house_rent[0]);
          prfmsg(RIPHOS, rip_number(x+25), rip_number(y+61), 2, 's', ' ', board[place].house_rent[1]);
          prfmsg(RIPHOS, rip_number(x+25), rip_number(y+70), 3, 's', ' ', board[place].house_rent[2]);
          prfmsg(RIPHOS, rip_number(x+25), rip_number(y+79), 4, 's', ' ', board[place].house_rent[3]);
          prfmsg(RIPHOT, rip_number(x+47), rip_number(y+89), board[place].house_rent[4]);
          prfmsg(RIPMOR, rip_number(x+35), rip_number(y+102), board[place].mortgage);
          prfmsg(RIPHCS, rip_number(x+30), rip_number(y+112), board[place].house_cost);
          prfmsg(RIPCOS, rip_number(x+12), rip_number(y+122), board[place].house_cost);
          if (place <= 3 || place >= 37) {
               prfmsg(RIPWHITE);
          }
          prfmsg(RIPNAM, rip_number(x+21), rip_number(y+29), centered(board[place].name, 12));
          prfmsg(RIPTIT, rip_number(x+68), rip_number(y+18));
          prfmsg(PRONAM, 15-strlen(board[place].name)/2, board[place].name);
          prfmsg(PRNREN, board[place].rent);
          prfmsg(PRNHOS, 11, '$', board[place].house_rent[0]);
          prfmsg(PRNHOS, 12, ' ', board[place].house_rent[1]);
          prfmsg(PRNHOS, 13, ' ', board[place].house_rent[2]);
          prfmsg(PRNHOS, 14, ' ', board[place].house_rent[3]);
          prfmsg(PRNHOT, board[place].house_rent[4]);
          prfmsg(PRNMOR, board[place].mortgage);
          prfmsg(PRNHCS, board[place].house_cost);
          prfmsg(PRNCOS, board[place].house_cost);
          if (game.lines[place] != 0) {
               if (game.lines[place] != HOTEL) {
                    if (game.lines[place] == 4) {
                         prfmsg(PRNHOU, board[place].color+10, 7, 22);
                    }
                    if (game.lines[place] >= 3) {
                         prfmsg(PRNHOU, board[place].color+10, 7, 17);
                    }
                    if (game.lines[place] >= 2) {
                         prfmsg(PRNHOU, board[place].color+10, 7, 10);
                    }
                    prfmsg(PRNHOU, board[place].color+10, 7, 5);
               }
               else {
                    prfmsg(PRNHTT, board[place].color+10);
               }
          }
     }
     else if (board[place].type == IS_RAILROAD && game.lines[place] != MORTGAGED) {
          prfmsg(RALNAM, 15-strlen(board[place].name)/2, board[place].name);
     }
     outprf(unum);
     clrprf();
     show_side();
}

/* Route the print buffer to the audience designated by a TO_* selector. */
void send_to(int who)
{
     int i, told;

     if (who == TO_GAME_TOLD) {
          told = 0;
          rstrin();
          prfmsg(DISPLA, usaptr->userid, margv[0]);
     }
     if (who == TO_ALL_TOLD) {
          told = 0;
          rstrin();
          prfmsg(YDISPLA, usaptr->userid, margv[1]);
     }
     for (i = 0 ; i < nterms ; i++) {
          switch (who) {
          case TO_GAME:
               if (in_module(i) && usrnum != i && othses(i)->game == ses->game) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_GAME_TOLD:
               if (in_module(i) && usrnum != i && othses(i)->game == ses->game) {
                    told = 1;
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_ALL:
               if (in_module(i) && usrnum != i) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_ALL_TOLD:
               if (in_module(i) && usrnum != i) {
                    told = 1;
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_USER:
               if (usrnum == i) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_WHOLE_GAME:
               if (in_module(i) && othses(i)->game == ses->game) {
                    outprf(i);
               }
               break;
          case TO_OTHER:
               if (othusn == i) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_NOT_OTHER:
               if (in_module(i) && othusn != i && othses(i)->game == ses->game) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          case TO_LOADED_GAME:
               if (in_module(i) && othses(i)->game == game.number) {
                    if (othses(i)->rip == 0) {
                         add_text(i, prfbuf);
                    }
                    else {
                         outprf(i);
                    }
               }
               break;
          }
     }
     clrprf();
     if (who == TO_GAME_TOLD) {
          if (told == 0) {
               prfmsg(ONYHRE);
          }
          else {
               prfmsg(MESENT);
          }
     }
     if (who == TO_ALL_TOLD) {
          if (told == 0) {
               prfmsg(ONYGAM);
          }
          else {
               prfmsg(YLSENT);
          }
     }
}

/* Create a new game record and enter its first player. */
void start_game(void)
{
     int i, number;

     number = free_number();
     prfmsg(JUSSTA, usaptr->userid, number);
     send_to(TO_ALL);
     setmem(&game, sizeof(game), 0);
     game.number = number;
     strcpy(game.turn, usaptr->userid);
     strcpy(game.player[0].name, usaptr->userid);
     game.player[0].piece = -1;
     game.hotels = 12;
     game.houses = 32;
     game.current = 0;
     game.players = 1;
     game.player[0].place = GO_SPACE;
     game.player[0].money = FIRST_MONEY;
     game.moves = 0;
     for (i = 1 ; i < PLAYERS ; i++) {
          strcpy(game.player[i].name, EMPTY_NAME);
          game.player[i].piece = -1;
     }
     shuffle_chance();
     shuffle_chest();
     log_move(spr("%s started game.", usaptr->userid));
     save_game(number);
     enter_game(number);
     send_to(TO_USER);
     choose_piece();
}

/* Find an unused persistent game number. */
int free_number(void)
{
     int number;

     setbtv(game_file);
     number = 1;
     while (qrybtv(&number, 0, GET_EQUAL)) {
          number++;
     }
     return number;
}

/* Load the selected game and set up its board display. */
void enter_game(int number)
{
     if (ses->game == number) {
          prfmsg(ALRGAM);
          return;
     }
     if (load_game(number)) {
          prfmsg(JUSSWI, usaptr->userid, number);
          send_to(TO_GAME);
          ses->game = number;
          prfmsg(SWITO, usaptr->userid);
          send_to(TO_GAME);
          prfmsg(RIPBOA);
          ses->rip_screen = 2;
          ses->rip_command = 0;
          prfmsg(RIPSC2, game.player[0].name, game.player[1].name, game.player[2].name, game.player[3].name,
               game.player[4].name, game.player[5].name, game.player[6].name, game.player[7].name);
          prfmsg(PROPBUT);
          outprf(usrnum);
          clrprf();
          draw_buildings();
          outmlt(usrnum);
          clrmlt();
          draw_pieces(usrnum);
          ses->window = SHOW_PLACES;
          show_window(SHOW_PLACES);
          show_status(usrnum);
          if (is_player(usaptr->userid)) {
               draw_card(usrnum, game.player[player_number(usaptr->userid)].place, 427, 140);
               if (sameas(game.turn, usaptr->userid) && game.may_buy == 1) {
                    prfmsg(usrptr->substt = WANBUY);
                    if (ses->rip) {
                         draw_card(usrnum, game.player[player_number(usaptr->userid)].place, 140, 88);
                    }
                    prfmsg(WANBUYD);
                    outprf(usrnum);
                    clrprf();
               }
          }
          else {
               draw_card(usrnum, GO_SPACE, 427, 140);
          }
          ses->trade_with = -1;
          prfmsg(NOWGAM, number);
     }
}

/* Fetch a game record by its number. */
int load_game(int number)
{
     setbtv(game_file);
     if (qrybtv(&number, 0, GET_EQUAL)) {
          gabbtv(&game, absbtv(), 0);
          return 1;
     }
     prfmsg(NOTCUR);
     return 0;
}

/* Clear the terminal board for the supplied session. */
void clear_board(int unum)
{
     int i;

     prf("\33[40m");
     for (i = 6 ; i < 19 ; i++) {
          prf("\33[%d;29H\33[K", i);
     }
     outprf(unum);
     clrprf();
}

/* Erase the middle window on the supplied user's board. */
void clear_window(int unum)
{
     int i;

     prf("\33[40m");
     for (i = 7 ; i < 18 ; i++) {
          prf("\33[%d;29H\33[K", i);
     }
     outprf(unum);
     clrprf();
}

/* Display the selected panel in the middle of the board. */
void show_window(int window)
{
     int i, count, place;
     char mark;
     struct movekey key;

     if (ses->game == 0 || ses->rip == 1) {
          return;
     }
     clear_board(usrnum);
     load_game(ses->game);
     switch (window) {
     case SHOW_PLACES:
          prfmsg(SCREEN0);
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].place == JAIL_SPACE && game.player[i].in_jail == 1) {
                    prfmsg(DISPLAY0, i+8, i+1, game.player[i].name, board[game.player[i].place].bright,
                         board[game.player[i].place].color,
                         game.player[i].name[0] == NO_PLAYER ? "---------------" : "IN JAIL");
               }
               else {
                    prfmsg(DISPLAY0, i+8, i+1, game.player[i].name, board[game.player[i].place].bright,
                         board[game.player[i].place].color,
                         game.player[i].name[0] == NO_PLAYER ? "---------------" :
                         board[game.player[i].place].name);
               }
          }
          break;
     case SHOW_MONEY:
          prfmsg(SCREEN1);
          for (i = 0 ; i < PLAYERS ; i++) {
               prfmsg(DISPLAY1, i+8, i+1, game.player[i].name, game.player[i].houses, game.player[i].hotels,
                    game.player[i].money);
          }
          break;
     case SHOW_PROPERTY:
          prfmsg(SCREEN2, game.player[ses->shown_player].name);
          count = 0;
          for (i = 0 ; i < MAX_PROPS ; i++) {
               if ((place = game.player[ses->shown_player].props[i]) != 0) {
                    mark = ' ';
                    if (game.lines[place] == MORTGAGED) {
                         mark = 'M';
                    }
                    if (game.lines[place] == 1) {
                         mark = '1';
                    }
                    if (game.lines[place] == 2) {
                         mark = '2';
                    }
                    if (game.lines[place] == 3) {
                         mark = '3';
                    }
                    if (game.lines[place] == 4) {
                         mark = '4';
                    }
                    if (game.lines[place] == HOTEL) {
                         mark = 'H';
                    }
                    if (count < LIST_ROWS) {
                         prfmsg(DISPLAY2, count+7, 30, mark, board[place].bright, board[place].color,
                              board[place].name);
                    }
                    else {
                         prfmsg(DISPLAY2, count-4, 56, mark, board[place].bright, board[place].color,
                              board[place].name);
                    }
                    count++;
                    if (count == 2*LIST_ROWS) {
                         break;
                    }
               }
          }
          break;
     case SHOW_UNSOLD:
          prfmsg(SCREEN2, "Property still left to buy");
          count = 0;
          for (i = 0 ; i < SPACES ; i++) {
               if (board[i].type == IS_GROUP || board[i].type == IS_RAILROAD || board[i].type == IS_UTILITY) {
                    if (!is_sold(i)) {
                         if (count < LIST_ROWS) {
                              prfmsg(DISPLAY2, count+7, 30, ' ', board[i].bright, board[i].color, board[i].name);
                         }
                         else {
                              prfmsg(DISPLAY2, count-4, 56, ' ', board[i].bright, board[i].color, board[i].name);
                         }
                         count++;
                         if (count == 2*LIST_ROWS) {
                              break;
                         }
                    }
               }
          }
          break;
     case SHOW_MOVES:
          prfmsg(SCREEN2, "           List of Moves");
          setbtv(move_file);
          key.game = ses->game;
          key.number = ses->first_move;
          count = 0;
          if (qrybtv(&key, 0, GET_EQUAL)) {
               do {
                    gabbtv(&move, absbtv(), 0);
                    if (ses->game != move.game) {
                         break;
                    }
                    count++;
                    prfmsg(DISPLAY4, count+6, move.number, move.text);
                    if (count == LIST_ROWS) {
                         break;
                    }
               } while (qnpbtv(GET_NEXT));
          }
          rstbtv();
          break;
     }
     if (window == SHOW_PLACES || window == SHOW_MONEY) {
          prfmsg(NUMHOU, house_name, game.houses, hotel_name, game.hotels);
     }
     outprf(usrnum);
     clrprf();
     show_status(usrnum);
}

/* Test whether a user ID appears in the loaded game's roster. */
int is_player(char *name)
{
     int i;

     if (game.over != 1) {
          for (i = 0 ; i < PLAYERS ; i++) {
               if (sameas(name, game.player[i].name)) {
                    return 1;
               }
          }
     }
     return 0;
}

/* Find a user ID's slot in the loaded game. */
int player_number(char *name)
{
     int i;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (sameas(name, game.player[i].name)) {
               return i;
          }
     }
     return -1;
}

/* Render turn and player status for the supplied channel. */
void show_status(int unum)
{
     int i;
     char line[50];

     setmem(line, sizeof(line), 0);
     if (game.over == 1) {
          sprintf(line, "GAME OVER");
     }
     else if (game.auction[0] != 0) {
          sprintf(line, "Bidding on %s.", board[game.auction[0]].name);
     }
     else if (is_debt()) {
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].owes > 0) {
                    if (game.player[i].owes_to == THE_BANK) {
                         sprintf(line, " %.20s owes the bank %d.", game.player[i].name, game.player[i].owes);
                    }
                    else if (game.player[i].owes_to == EVERYONE) {
                         sprintf(line, " %.15s owes Everyone %d.", game.player[i].name, game.player[i].owes);
                    }
                    else {
                         sprintf(line, " %.10s owes %.10s %d.", game.player[i].name,
                              game.player[game.player[i].owes_to].name, game.player[i].owes);
                    }
                    break;
               }
          }
     }
     else if (game.players == 1) {
          sprintf(line, " Waiting for another player.");
     }
     else {
          sprintf(line, " %s's turn.", game.turn);
     }
     prfmlt(STATUS, line);
     prfmlt(MONANS);
     outmlt(unum);
     clrmlt();
}

/* Resolve a dice roll, including jail and consecutive doubles. */
void roll_dice(void)
{
     int die1, die2, card, place, num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     if (!sameas(usaptr->userid, game.turn)) {
          prfmsg(NOTTRN);
          return;
     }
     if (is_debt()) {
          prfmsg(SOMOWE);
          return;
     }
     if (game.auction[0] != 0) {
          prfmsg(STLBID);
          return;
     }
     if (game.players == 1) {
          prfmsg(NOTNPL);
          return;
     }
     game.started = 1;
     die1 = random(6)+1;
     die2 = random(6)+1;
     game.die1 = die1;
     game.die2 = die2;
     log_move(spr("%s rolled %d & %d", usaptr->userid, die1, die2));
     if (game.player[game.current].in_jail == 1) {
          if (game.die1 != game.die2) {
               prfmsg(HEROLL1, usaptr->userid, die1, die2);
               send_to(TO_GAME);
               prfmsg(YOUROLL1, die1, die2);
               send_to(TO_USER);
               game.player[game.current].jail_turns++;
               if (game.player[game.current].jail_turns == 3) {
                    game.player[game.current].in_jail = 0;
                    log_move(spr("%.25s has to pay 50.", usaptr->userid));
                    charge(game.current, THE_BANK, BAIL);
                    update_window(SHOW_PLACES, game.current);
                    prfmsg(PAYOUT1, usaptr->userid);
                    send_to(TO_GAME);
                    prfmsg(PAYOUT);
               }
               else {
                    prfmsg(NOTROL);
                    if (game.player[game.current].jail_cards == 1) {
                         prfmsg(HAVEJL);
                    }
               }
               send_to(TO_USER);
               game.current = next_turn(game.current);
               save_game(ses->game);
               return;
          }
          log_move(spr("%s got out of jail.", usaptr->userid, die1, die2));
          game.player[game.current].in_jail = 0;
     }
     if (die1 == die2) {
          game.doubles++;
     }
     if (game.doubles == 3) {
          prfmsg(HEROLL1, usaptr->userid, die1, die2);
          send_to(TO_GAME);
          prfmsg(YOUROLL1, die1, die2);
          send_to(TO_USER);
          go_to_jail(game.current);
          game.current = next_turn(game.current);
          save_game(ses->game);
          return;
     }
     update_piece(num = game.current);
     advance(die1+die2);
     log_move(spr("%.17s moved to %.17s", usaptr->userid, board[game.player[game.current].place].name));
     update_window(SHOW_PLACES, player_number(usaptr->userid));
     prfmsg(HEROLL, usaptr->userid, die1, die2, usaptr->sex == 'M' ? "He" : "She",
          board[game.player[game.current].place].name);
     send_to(TO_GAME);
     draw_card(usrnum, game.player[game.current].place, 427, 140);
     prfmsg(YOUROLL, die1, die2, board[game.player[game.current].place].name);
     send_to(TO_USER);
     place = game.player[game.current].place;
     switch (board[place].type) {
     case IS_GROUP:
     case IS_RAILROAD:
     case IS_UTILITY:
          land_on(place);
          break;
     case IS_COMMUNITY:
          do {
               card = game.chest[0];
               movmem(&game.chest[1], &game.chest[0], CARDS-1);
               game.chest[CARDS-1] = card;
          } while (card == CARD_TAKEN);
          prfmsg(UCOMM, chest_card[card].text);
          send_to(TO_GAME);
          show_chest(card);
          use_chest(card, chest_card[card].action);
          if (card == JAIL_CARD) {
               game.chest[CARDS-1] = CARD_TAKEN;
          }
          break;
     case IS_CHANCE:
          do {
               card = game.chance[0];
               movmem(&game.chance[1], &game.chance[0], CARDS-1);
               game.chance[CARDS-1] = card;
          } while (card == CARD_TAKEN);
          prfmsg(UCHAN, chance_card[card].text);
          send_to(TO_GAME);
          show_chance(card);
          use_chance(card, chance_card[card].action);
          if (card == JAIL_CARD) {
               game.chance[CARDS-1] = CARD_TAKEN;
          }
          break;
     case IS_GO_TO_JAIL:
          go_to_jail(game.current);
          game.current = next_turn(game.current);
          break;
     case IS_LUXURY:
          charge(game.current, THE_BANK, 75);
          game.current = next_turn(game.current);
          break;
     case IS_INCOME:
          if ((card = worth_of(game.current)/10) > 200) {
               charge(game.current, THE_BANK, 200);
          }
          else {
               charge(game.current, THE_BANK, card);
          }
          game.current = next_turn(game.current);
          break;
     case IS_RESTING:
          game.current = next_turn(game.current);
          break;
     }
     update_piece(num);
     save_game(ses->game);
}

/* Move the current player around the board, paying for passing Go. */
void advance(int count)
{
     game.player[game.current].place += count;
     if (game.player[game.current].place > SPACES-1) {
          game.player[game.current].place -= SPACES;
          game.player[game.current].money += GO_MONEY;
          update_window(SHOW_MONEY, game.current);
          if (game.player[game.current].place == GO_SPACE) {
               prfmsg(LANGO);
          }
          else {
               prfmsg(PASGO);
          }
          send_to(TO_USER);
     }
}

/* Test whether the current player has an outstanding payment. */
int is_debt(void)
{
     int i;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].owes > 0) {
               return 1;
          }
     }
     return 0;
}

/* Choose the next eligible player and advance the turn. */
int next_turn(int last)
{
     int i;

     if (game.die1 == game.die2 && game.doubles != 3) {
          prfmsg(DOUBLES, game.player[last].name);
          send_to(TO_GAME);
          prfmsg(YORDBL);
          send_to(TO_USER);
          update_status();
          return last;
     }
     game.doubles = 0;
     for (i = last+1 ; i < PLAYERS ; i++) {
          if (game.player[i].name[0] != NO_PLAYER) {
               setmem(game.turn, NAME_SIZE, 0);
               strcpy(game.turn, game.player[i].name);
               game.may_buy = 0;
               if (onsys(game.turn)) {
                    if (in_module(othusn) && othses(othusn)->game == game.number) {
                         prfmsg(YORTRN);
                         send_to(TO_OTHER);
                    }
                    else {
                         prfmsg(NYRTRN, game.number);
                         injoth();
                         clrprf();
                    }
                    prfmsg(HISTRN, game.turn);
                    send_to(TO_NOT_OTHER);
               }
               else {
                    prfmsg(HISTRN, game.turn);
                    send_to(TO_LOADED_GAME);
               }
               update_status();
               return i;
          }
     }
     for (i = 0 ; i < last ; i++) {
          if (game.player[i].name[0] != NO_PLAYER) {
               setmem(game.turn, NAME_SIZE, 0);
               strcpy(game.turn, game.player[i].name);
               game.may_buy = 0;
               if (onsys(game.turn)) {
                    if (in_module(othusn) && othses(othusn)->game == game.number) {
                         prfmsg(YORTRN);
                         send_to(TO_OTHER);
                    }
                    else {
                         prfmsg(NYRTRN, game.number);
                         injoth();
                         clrprf();
                    }
                    prfmsg(HISTRN, game.turn);
                    send_to(TO_NOT_OTHER);
               }
               else {
                    prfmsg(HISTRN, game.turn);
                    send_to(TO_LOADED_GAME);
               }
               update_status();
               return i;
          }
     }
     return last;
}

/* Test whether the selected space has an owner. */
int is_sold(int place)
{
     int i, j;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].name[0] != NO_PLAYER) {
               for (j = 0 ; j < MAX_PROPS ; j++) {
                    if (game.player[i].props[j] == place) {
                         return 1;
                    }
               }
          }
     }
     return 0;
}

/* Look up the owner of a board space. */
int owner_of(int place)
{
     int i, j;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].name[0] != NO_PLAYER) {
               for (j = 0 ; j < MAX_PROPS ; j++) {
                    if (game.player[i].props[j] == place) {
                         return i;
                    }
               }
          }
     }
     return -1;
}

/* Add the space to a player's property holdings. */
void give_place(int num, int place)     /* and keep the list in order          */
{
     int i, other;

     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] == 0) {
               game.player[num].props[i] = place;
               break;
          }
     }
     if (i != 0) {
          do {
               i--;
               if (game.player[num].props[i] > game.player[num].props[i+1]) {
                    other = game.player[num].props[i];
                    game.player[num].props[i] = game.player[num].props[i+1];
                    game.player[num].props[i+1] = other;
               }
          } while (i != 0);
     }
}

/* Write the loaded game back under the specified number. */
void save_game(int number)
{
     setbtv(game_file);
     if (number == game.number) {
          if (qrybtv(&number, 0, GET_EQUAL)) {
               gabbtv(NULL, absbtv(), 0);
               updbtv(&game);
          }
          else {
               insbtv(&game);
          }
     }
}

/* Charge the asking price and transfer the offered property to the buyer. */
void buy_place(void)
{
     int place;

     load_game(ses->game);
     place = game.player[game.current].place;
     game.player[game.current].just_bought = game.player[game.current].place;
     game.player[game.current].owes += board[place].price;
     game.player[game.current].owes_to = THE_BANK;
     prfmsg(JUSBOT, usaptr->userid, board[place].name, board[place].price);
     send_to(TO_GAME);
     give_place(game.current, place);
     update_window(SHOW_PROPERTY, player_number(usaptr->userid));
     update_window(SHOW_UNSOLD, 0);
     log_move(spr("%.20s bought %.20s", usaptr->userid, board[place].name));
     prfmsg(NOWOWN, board[place].name);
     send_to(TO_USER);
     game.current = next_turn(game.current);
     game.may_buy = 0;
     save_game(ses->game);
}

/* Settle the current player's outstanding obligation if funds allow. */
void pay_debt(void)
{
     int i, num, paid;

     paid = 0;
     if (ses->game <= 0) {
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          return;
     }
     num = player_number(usaptr->userid);
     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && othses(i)->game == ses->game && othses(i)->trade_with == num) {
               othses(i)->trade_with = -1;
          }
     }
     if (game.auction[0] != 0 && game.player[num].has_bid == 0) {
          prfmsg(NEDBID);
          send_to(TO_USER);
     }
     if (game.player[num].owes > 0) {
          if (game.players >= 2 && can_raise(num) < game.player[num].owes) {
               prfmsg(NOTNUF);
               resign();
               return;
          }
          if (game.player[num].owes_to == EVERYONE) {
               if (game.player[num].owes*(game.players-1) < game.player[num].money) {
                    for (i = 0 ; i < PLAYERS ; i++) {
                         if (game.player[i].name[0] != NO_PLAYER && i != num) {
                              game.player[i].money += game.player[num].owes;
                         }
                         update_window(SHOW_MONEY, i);
                    }
                    log_move(spr("%.20s paid %d to all.", usaptr->userid, game.player[num].owes));
                    paid = game.player[num].owes;
                    game.player[num].owes = 0;
                    update_window(SHOW_MONEY, num);
               }
          }
          else {
               if (game.player[num].owes > game.player[num].money) {
                    paid = game.player[num].money;
                    game.player[num].owes = game.player[num].owes-paid;
               }
               else {
                    paid = game.player[num].owes;
                    game.player[num].owes = 0;
               }
          }
          if (game.player[num].owes_to != THE_BANK && game.player[num].owes_to != EVERYONE) {
               game.player[game.player[num].owes_to].money += paid;
               update_window(SHOW_MONEY, game.player[num].owes_to);
          }
          if (game.player[num].owes > 0) {
               if (game.player[num].owes_to == THE_BANK) {
                    prfmsg(STLOWE, game.player[num].owes, "the bank");
               }
               else if (game.player[num].owes_to == EVERYONE) {
                    prfmsg(STLOWE, game.player[num].owes, "everyone");
               }
               else {
                    prfmsg(STLOWE, game.player[num].owes, game.player[game.player[num].owes_to].name);
               }
               send_to(TO_USER);
          }
          if (paid > 0) {
               log_move(spr("%.20s paid %d.", usaptr->userid, paid));
               if (game.player[num].owes != 0) {
                    log_move(spr("%.20s owes %d.", usaptr->userid, game.player[num].owes));
               }
          }
          game.player[num].money -= paid;
          if (game.player[num].owes == 0) {
               game.player[num].just_bought = 0;
          }
          update_status();
          update_window(SHOW_MONEY, num);
          save_game(ses->game);
     }
}

/* Handle a request to take a seat in an existing game. */
void join_game(void)
{
     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (is_player(usaptr->userid)) {
          prfmsg(ALRIGM);
          return;
     }
     if (game.started == 1) {
          prfmsg(GAMSTA);
          return;
     }
     if (game.players == PLAYERS) {
          prfmsg(GAMFUL);
          return;
     }
     game.player[game.players].place = GO_SPACE;
     game.player[game.players].money = FIRST_MONEY;
     strcpy(game.player[game.players].name, usaptr->userid);
     game.players++;
     update_window(SHOW_PLACES, game.players-1);
     update_window(SHOW_MONEY, game.players-1);
     log_move(spr("%s joined the game.", usaptr->userid));
     save_game(ses->game);
     update_names();
     prfmsg(JUSJOI, usaptr->userid);
     send_to(TO_GAME);
     prfmsg(YOUJOI);
     send_to(TO_USER);
     choose_piece();
}

/* Refresh an affected board window for players viewing it. */
void update_window(int window, int num) /* of all who have it on their screen  */
{
     int unum, i, count, place;
     char mark;

     for (unum = 0 ; unum < nterms ; unum++) {
          if (in_module(unum) && othses(unum)->game == ses->game && othses(unum)->window == window
              && othses(unum)->rip == 0) {
               if (window == SHOW_PROPERTY && othses(unum)->shown_player != num) {
                    continue;
               }
               prf("\33[s");
               switch (window) {
               case SHOW_PLACES:
                    if (game.player[num].place == JAIL_SPACE && game.player[num].in_jail == 1) {
                         prfmsg(DISPLAY0, num+8, num+1, game.player[num].name, board[game.player[num].place].bright,
                              board[game.player[num].place].color,
                              game.player[num].name[0] == NO_PLAYER ? "---------------" : "IN JAIL");
                    }
                    else {
                         prfmsg(DISPLAY0, num+8, num+1, game.player[num].name, board[game.player[num].place].bright,
                              board[game.player[num].place].color,
                              game.player[num].name[0] == NO_PLAYER ? "---------------" :
                              board[game.player[num].place].name);
                    }
                    break;
               case SHOW_MONEY:
                    prfmsg(DISPLAY1, num+8, num+1, game.player[num].name, game.player[num].houses,
                         game.player[num].hotels, game.player[num].money);
                    break;
               case SHOW_PROPERTY:
                    clear_window(unum);
                    count = 0;
                    for (i = 0 ; i < MAX_PROPS ; i++) {
                         if ((place = game.player[num].props[i]) != 0) {
                              mark = ' ';
                              if (game.lines[place] == MORTGAGED) {
                                   mark = 'M';
                              }
                              if (game.lines[place] == 1) {
                                   mark = '1';
                              }
                              if (game.lines[place] == 2) {
                                   mark = '2';
                              }
                              if (game.lines[place] == 3) {
                                   mark = '3';
                              }
                              if (game.lines[place] == 4) {
                                   mark = '4';
                              }
                              if (game.lines[place] == HOTEL) {
                                   mark = 'H';
                              }
                              if (count < LIST_ROWS) {
                                   prfmsg(DISPLAY2, count+7, 30, mark, board[place].bright, board[place].color,
                                        board[place].name);
                              }
                              else {
                                   prfmsg(DISPLAY2, count-4, 56, mark, board[place].bright, board[place].color,
                                        board[place].name);
                              }
                              count++;
                              if (count == 2*LIST_ROWS) {
                                   break;
                              }
                         }
                    }
                    break;
               case SHOW_UNSOLD:
                    clear_window(unum);
                    count = 0;
                    for (i = 0 ; i < SPACES ; i++) {
                         if (board[i].type == IS_GROUP || board[i].type == IS_RAILROAD
                             || board[i].type == IS_UTILITY) {
                              if (!is_sold(i)) {
                                   if (count < LIST_ROWS) {
                                        prfmsg(DISPLAY2, count+7, 30, ' ', board[i].bright, board[i].color,
                                             board[i].name);
                                   }
                                   else {
                                        prfmsg(DISPLAY2, count-4, 56, ' ', board[i].bright, board[i].color,
                                             board[i].name);
                                   }
                                   count++;
                                   if (count == 2*LIST_ROWS) {
                                        break;
                                   }
                              }
                         }
                    }
                    break;
               }
               prf("\33[u");
               prfmsg(MONANS);
               outprf(unum);
               clrprf();
          }
     }
}

/* Write a move to the log under the current game's number. */
void log_move(char *text)
{
     game.moves++;
     setbtv(move_file);
     setmem(game.last_date, sizeof(game.last_date), 0);
     strcpy(game.last_date, ncdate(today()));
     setmem(&move, sizeof(move), 0);
     move.number = game.moves;
     move.game = game.number;
     strncpy(move.text, text, sizeof(move.text));
     dinsbtv(&move);
     rstbtv();
     update_window(SHOW_MOVES, 0);
}

/* Display statistics for the loaded game. */
void show_stats(void)
{
     int window;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     if (margc == 1) {
          prfmsg(STAUSE);
          return;
     }
     window = atoi(margv[1]);
     window--;
     if (window < SHOW_PLACES || window > SHOW_MONEY) {
          prfmsg(STAUSE);
          return;
     }
     load_game(ses->game);
     ses->window = window;
     show_window(window);
     prfmsg(SCREEN, window+1);
}

/* List the properties held by the selected player. */
void show_property(void)
{
     int num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (margc == 1) {
          if (!is_player(usaptr->userid)) {
               prfmsg(INGAME);
               return;
          }
          num = player_number(usaptr->userid);
     }
     else {
          num = atoi(margv[1])-1;
          if (num < 0 || num > PLAYERS || game.player[num].name[0] == NO_PLAYER) {
               prfmsg(NOTPLA);     /* Original: one too many gets through      */
               return;
          }
     }
     ses->shown_player = num;
     ses->window = SHOW_PROPERTY;
     show_window(SHOW_PROPERTY);
     prfmsg(PROPS, game.player[ses->shown_player].name);
}

/* List the board's remaining unowned properties. */
void show_unsold(void)
{
     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     ses->window = SHOW_UNSOLD;
     if (ses->rip == 1) {
          show_rip_unsold();
     }
     else {
          show_window(ses->window);
     }
     prfmsg(PRNBOT);
}

/* Display a page of the current game's move log. */
void show_moves(void)
{
     int first;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (margc == 1) {
          first = game.moves-10;
          if (first < 1) {
               first = 1;
          }
     }
     else {
          first = atoi(margv[1])-10;
          if (first > game.moves) {
               first = game.moves-10;
          }
          if (first < 1) {
               first = 1;
          }
     }
     ses->first_move = first;
     ses->window = SHOW_MOVES;
     if (ses->rip == 0) {
          show_window(SHOW_MOVES);
     }
     else {
          show_rip_moves();
     }
}

/* Calculate rent from ownership, improvements, and any card adjustment. */
int rent_of(int place)
{
     if (board[place].type == IS_GROUP) {
          if (game.lines[place] == 0) {
               if (whole_group(place)) {
                    return board[place].rent*2;
               }
               return board[place].rent;
          }
          return board[place].house_rent[game.lines[place]-1];
     }
     if (board[place].type == IS_RAILROAD) {
          if (double_rent == 1) {
               return board[place].house_rent[whole_group(place)]*2;
          }
          return board[place].house_rent[whole_group(place)];
     }
     if (board[place].type == IS_UTILITY) {
          if (whole_group(place) || double_rent == 1) {
               return (game.die1+game.die2)*10;
          }
          return (game.die1+game.die2)*4;
     }
     return 0;
}

/* Check color-group ownership or count the owner's other railroads. */
int whole_group(int place)         /* railroads: the owner's others, 0 to 3    */
{
     int num, count;

     num = owner_of(place);
     switch (place) {
     case 1:
     case 3:
          if (has_place(num, 1) && has_place(num, 3)) {
               return 1;
          }
          return 0;
     case 5:
     case 15:
     case 25:
     case 35:
          count = 0;
          if (has_place(num, 5)) {
               count++;
          }
          if (has_place(num, 15)) {
               count++;
          }
          if (has_place(num, 25)) {
               count++;
          }
          if (has_place(num, 35)) {
               count++;
          }
          return count-1;
     case 6:
     case 8:
     case 9:
          if (has_place(num, 6) && has_place(num, 8) && has_place(num, 9)) {
               return 1;
          }
          return 0;
     case 11:
     case 13:
     case 14:
          if (has_place(num, 11) && has_place(num, 13) && has_place(num, 14)) {
               return 1;
          }
          return 0;
     case ELECTRIC:
     case WATER_WORKS:
          if (has_place(num, ELECTRIC) && has_place(num, WATER_WORKS)) {
               return 1;
          }
          return 0;
     case 16:
     case 18:
     case 19:
          if (has_place(num, 16) && has_place(num, 18) && has_place(num, 19)) {
               return 1;
          }
          return 0;
     case 21:
     case 23:
     case 24:
          if (has_place(num, 21) && has_place(num, 23) && has_place(num, 24)) {
               return 1;
          }
          return 0;
     case 26:
     case 27:
     case 29:
          if (has_place(num, 26) && has_place(num, 27) && has_place(num, 29)) {
               return 1;
          }
          return 0;
     case 31:
     case 32:
     case 34:
          if (has_place(num, 31) && has_place(num, 32) && has_place(num, 34)) {
               return 1;
          }
          return 0;
     case 37:
     case 39:
          if (has_place(num, 37) && has_place(num, 39)) {
               return 1;
          }
          return 0;
     }
     return 0;
}

/* Test whether the player owns the given space. */
int has_place(int num, int place)
{
     int i;

     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] == place) {
               return 1;
          }
     }
     return 0;
}

/* Apply the rule for the kind of space the player reached. */
void land_on(int place)
{
     if (!is_sold(place)) {
          game.may_buy = 1;
          prfmsg(NOTOWN, board[place].price);
          send_to(TO_GAME);
          prfmsg(usrptr->substt = WANBUY);
          if (ses->rip) {
               draw_card(usrnum, game.player[player_number(usaptr->userid)].place, 140, 88);
          }
          prfmsg(WANBUYD);
          outprf(usrnum);
          clrprf();
          prfmsg(NOTOWN, board[place].price);
     }
     else {
          prfmsg(OWNWHO, game.player[owner_of(place)].name);
          send_to(TO_GAME);
          if (owner_of(place) == game.current) {
               prfmsg(OWNYOU);
               send_to(TO_USER);
          }
          else if (game.lines[place] == MORTGAGED) {
               prfmsg(ISMORT, game.player[owner_of(place)].name);
               send_to(TO_LOADED_GAME);
          }
          else {
               charge(game.current, owner_of(place), rent_of(place));
          }
          game.current = next_turn(game.current);
     }
}

/* Show a Community Chest card or apply its effect. */
void use_chest(int card, int action)
{
     int i;

     switch (action) {
     case COLLECT:
          log_move(spr("%s collects %d.", usaptr->userid, chest_card[card].amount));
          game.player[game.current].money += chest_card[card].amount;
          update_window(SHOW_MONEY, game.current);
          game.current = next_turn(game.current);
          break;
     case COLLECT_ALL:
          log_move(spr("%s collects %d from all.", usaptr->userid, chest_card[card].amount));
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].name[0] != NO_PLAYER && i != game.current) {
                    if (game.player[i].money > chest_card[card].amount) {
                         game.player[i].money -= chest_card[card].amount;
                         game.player[game.current].money += chest_card[card].amount;
                         update_window(SHOW_MONEY, i);
                    }
                    else {
                         game.player[i].owes = chest_card[card].amount;
                         game.player[i].owes_to = game.current;
                    }
                    update_window(SHOW_MONEY, game.current);
               }
          }
          game.current = next_turn(game.current);
          break;
     case PAY_BANK:
          log_move(spr("%s pays %d.", usaptr->userid, chest_card[card].amount));
          charge(game.current, THE_BANK, chest_card[card].amount);
          game.current = next_turn(game.current);
          break;
     case PAY_ALL:
          log_move(spr("%s pays %d to all.", usaptr->userid, chest_card[card].amount));
          charge(game.current, EVERYONE, chest_card[card].amount);
          game.current = next_turn(game.current);
          break;
     case DIRECT_JAIL:
          log_move(spr("%s goes directly to jail.", usaptr->userid));
          go_to_jail(game.current);
          game.current = next_turn(game.current);
          break;
     case FREE_CARD:
          log_move(spr("%.20s gets GET OUT OF JAIL FREE.", usaptr->userid));
          game.player[game.current].jail_cards++;
          game.current = next_turn(game.current);
          break;
     case REPAIRS:
          log_move(spr("%.20s pays %d for all %ss.", usaptr->userid, chest_card[card].amount, house_name));
          log_move(spr("%.20s pays %d for all %ss.", usaptr->userid, chest_card[card].hotel_amount, hotel_name));
          charge(game.current, THE_BANK, game.player[game.current].houses*chest_card[card].amount
               +game.player[game.current].hotels*chest_card[card].hotel_amount);
          game.current = next_turn(game.current);
          break;
     case ADVANCE:
          log_move(spr("%.20s advances to go.", usaptr->userid));
          advance(SPACES-game.player[game.current].place);
          update_window(SHOW_PLACES, game.current);
          draw_card(usrnum, game.player[game.current].place, 427, 140);
          game.current = next_turn(game.current);
          break;
     }
}

/* Show a Chance card or apply its effect. */
void use_chance(int card, int action)
{
     int i, other, place;

     switch (action) {
     case COLLECT:
          log_move(spr("%s collects %d.", usaptr->userid, chance_card[card].amount));
          game.player[game.current].money += chance_card[card].amount;
          update_window(SHOW_MONEY, game.current);
          game.current = next_turn(game.current);
          break;
     case COLLECT_ALL:
          log_move(spr("%s collects %d from all.", usaptr->userid, chance_card[card].amount));
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].name[0] != NO_PLAYER && i != game.current) {
                    if (game.player[i].money > chance_card[card].amount) {
                         game.player[i].money -= chance_card[card].amount;
                         game.player[game.current].money += chance_card[card].amount;
                         update_window(SHOW_MONEY, i);
                    }
                    else {
                         game.player[i].owes = chance_card[card].amount;
                         game.player[i].owes_to = game.current;
                    }
                    update_window(SHOW_MONEY, game.current);
               }
          }
          game.current = next_turn(game.current);
          break;
     case PAY_BANK:
          log_move(spr("%s pays %d.", usaptr->userid, chance_card[card].amount));
          charge(game.current, THE_BANK, chance_card[card].amount);
          game.current = next_turn(game.current);
          break;
     case PAY_ALL:
          log_move(spr("%s pays %d to all.", usaptr->userid, chance_card[card].amount));
          charge(game.current, EVERYONE, chance_card[card].amount);
          game.current = next_turn(game.current);
          break;
     case GO_BACK:
          game.player[game.current].place -= 3;
          draw_card(usrnum, game.player[game.current].place, 427, 140);
          if (game.player[game.current].place == INCOME_TAX) {
               if ((other = worth_of(game.current)/10) > 200) {
                    charge(game.current, THE_BANK, 200);
               }
               else {
                    charge(game.current, THE_BANK, other);
               }
               game.current = next_turn(game.current);
          }
          else if (game.player[game.current].place == COMMUNITY_19) {
               land_on(game.player[game.current].place);
          }
          else if (game.player[game.current].place == COMMUNITY_33) {
               other = random(CARDS);
               prfmsg(UCOMM, chest_card[other].text);
               send_to(TO_LOADED_GAME);
               use_chest(other, chest_card[other].action);
          }
          update_window(SHOW_PLACES, game.current);
          break;
     case NEXT_RAILROAD:
          double_rent = 1;
          place = game.player[game.current].place;
          if (place == 36) {
               advance(9);
          }
          if (place == 7) {
               advance(8);
          }
          if (place == 22) {
               advance(3);
          }
          draw_card(usrnum, game.player[game.current].place, 427, 140);
          land_on(game.player[game.current].place);
          update_window(SHOW_PLACES, game.current);
          double_rent = 0;
          break;
     case DIRECT_JAIL:
          log_move(spr("%s goes directly to jail.", usaptr->userid));
          go_to_jail(game.current);
          game.current = next_turn(game.current);
          break;
     case FREE_CARD:
          log_move(spr("%.20s gets GET OUT OF JAIL FREE.", usaptr->userid));
          game.player[game.current].jail_cards++;
          game.current = next_turn(game.current);
          break;
     case REPAIRS:
          log_move(spr("%.20s pays %d for all %ss.", usaptr->userid, chance_card[card].amount, house_name));
          log_move(spr("%.20s pays %d for all %ss.", usaptr->userid, chance_card[card].hotel_amount, hotel_name));
          charge(game.current, THE_BANK, game.player[game.current].houses*chance_card[card].amount
               +game.player[game.current].hotels*chance_card[card].hotel_amount);
          game.current = next_turn(game.current);
          break;
     case ADVANCE:                 /* Original: names the space with the card's number */
          log_move(spr("%.15s advances to %.15s.", usaptr->userid, board[card].name));
          advance((chance_card[card].amount < game.player[game.current].place ? chance_card[card].amount+SPACES :
               chance_card[card].amount)-game.player[game.current].place);
          update_window(SHOW_PLACES, game.current);
          draw_card(usrnum, game.player[game.current].place, 427, 140);
          if (game.player[game.current].place != GO_SPACE) {
               land_on(game.player[game.current].place);
          }
          break;
     case NEXT_UTILITY:
          place = game.player[game.current].place;
          advance(place > WATER_WORKS ? SPACES-place+ELECTRIC : (place < ELECTRIC ? ELECTRIC : WATER_WORKS)-place);
          game.die1 = random(6)+1;
          game.die2 = random(6)+1;
          double_rent = 1;
          land_on(game.player[game.current].place);
          double_rent = 0;
          break;
     }
}

/* Apply a payment or record the debt when payment cannot be made. */
void charge(int num, int owes_to, int amount)
{
     game.player[num].owes_to = owes_to;
     game.player[num].owes = amount;
     if (strlen(prfbuf) != 0) {
          send_to(TO_USER);
     }
     if (owes_to == THE_BANK) {
          if (onsys(game.player[num].name) && in_module(othusn)) {
               if (othses(num)->game == ses->game) {     /* Original: num is not a channel */
                    prfmsg(NPAYED, othuap->userid, "THE BANK", amount);
                    send_to(TO_NOT_OTHER);
                    prfmsg(YPAYED, "THE BANK", amount);
                    send_to(TO_OTHER);
               }
          }
          else {
               prfmsg(NPAYED, game.player[num].name, "THE BANK", amount);
               send_to(TO_LOADED_GAME);
          }
     }
     else if (owes_to == EVERYONE) {
          if (onsys(game.player[num].name) && in_module(othusn)) {
               if (othses(othusn)->game == ses->game) {
                    prfmsg(NPAYED, othuap->userid, "EVERYONE", amount);
                    send_to(TO_NOT_OTHER);
                    prfmsg(YPAYED, "EVERYONE", amount);
                    send_to(TO_OTHER);
               }
          }
          else {
               prfmsg(NPAYED, game.player[num].name, "EVERYONE", amount);
               send_to(TO_LOADED_GAME);
          }
     }
     else {
          if (onsys(game.player[num].name) && in_module(othusn)) {
               if (othses(othusn)->game == ses->game) {
                    prfmsg(NPAYED, othuap->userid, game.player[owes_to].name, amount);
                    send_to(TO_NOT_OTHER);
                    prfmsg(YPAYED, game.player[owes_to].name, amount);
                    send_to(TO_OTHER);
               }
          }
          else {
               prfmsg(NPAYED, game.player[num].name, game.player[owes_to].name, amount);
               send_to(TO_LOADED_GAME);
          }
     }
}

/* Refresh the status display for players in the loaded game. */
void update_status(void)
{
     int i;

     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && othses(i)->game == ses->game) {
               show_status(i);
          }
     }
}

/* Calculate a player's total worth from cash and holdings. */
int worth_of(int num)
{
     int i, worth;

     worth = 0;
     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] != 0) {
               worth += board[game.player[num].props[i]].price;
               if (game.lines[game.player[num].props[i]] != MORTGAGED) {
                    worth += game.lines[game.player[num].props[i]]*board[game.player[num].props[i]].house_cost;
               }
          }
     }
     worth += game.player[num].money;
     return worth;
}

/* Render the selected side of the board. */
void show_side(void)               /* the side of the board the player is on   */
{
     int side;

     if (ses->top_on && ses->rip == 0) {
          if (game.player[game.current].place < 10) {
               side = 1;
          }
          else if (game.player[game.current].place < 20) {
               side = 2;
          }
          else if (game.player[game.current].place < 30) {
               side = 3;
          }
          else {
               side = 4;
          }
          if (ses->side != side) {
               ses->side = side;
               prfmsg(CLRTOP);
               switch (side) {
               case 1:
                    prfmsg(MONO1);
                    break;
               case 2:
                    prfmsg(MONO2);
                    break;
               case 3:
                    prfmsg(MONO3);
                    break;
               case 4:
                    prfmsg(MONO4, corner_text);
                    break;
               }
               outprf(usrnum);
               clrprf();
          }
     }
}

/* Select the board side appropriate to the current position. */
void set_top(void)
{
     if (sameas(margv[1], "ON")) {
          ses->top_on = 1;
          prfmsg(TOPON);
     }
     else if (sameas(margv[1], "OFF")) {
          prfmsg(SIGN);
          outprf(usrnum);
          clrprf();
          ses->top_on = 0;
          prfmsg(TOPOFF);
     }
     else {
          prfmsg(TOPUSG);
     }
}

/* Mortgage an eligible property and credit its mortgage value. */
void mortgage_place(void)
{
     int place, num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     if (owner_of(place) != num) {
          prfmsg(NOTOWD, board[place].name);
          return;
     }
     if (game.lines[place] == MORTGAGED) {
          prfmsg(ALRMOR);
          return;
     }
     if (!none_built(place)) {
          prfmsg(CANMOR);
          return;
     }
     if (game.player[num].just_bought == place) {
          prfmsg(MORBOT);
          return;
     }
     log_move(spr("%.17s mortgaged %.17s", usaptr->userid, board[place].name));
     game.lines[place] = MORTGAGED;
     game.player[num].money += board[place].mortgage;
     save_game(ses->game);
     update_window(SHOW_MONEY, num);
     update_window(SHOW_PROPERTY, num);
     prfmsg(JUSMOR, usaptr->userid, board[place].name, board[place].mortgage);
     send_to(TO_GAME);
     prfmsg(NOWMOR, board[place].name, board[place].mortgage);
     send_to(TO_USER);
}

/* Match a typed property name to a board space. */
int find_place(char *name)
{
     int i;

     for (i = 0 ; i < SPACES ; i++) {
          if (sameto(name, board[i].name)) {
               return i;
          }
     }
     return 0;
}

/* Show the deed for a selected space. */
void show_card(void)
{
     int place;

     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     draw_card(usrnum, place, 427, 140);
}

/* Collect the redemption cost and restore the property's rent. */
void unmortgage_place(void)
{
     int place, num, cost;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     if (owner_of(place) != num) {
          prfmsg(NOTOWD, board[place].name);
          return;
     }
     if (game.lines[place] != MORTGAGED) {
          prfmsg(NOTMOR);
          return;
     }
     game.lines[place] = 0;
     cost = board[place].mortgage/10+board[place].mortgage;
     prfmsg(JUSUMOR, usaptr->userid, board[place].name);
     send_to(TO_GAME);
     prfmsg(NOWUMOR, board[place].name, cost);
     send_to(TO_USER);
     charge(num, THE_BANK, cost);
     update_window(SHOW_PROPERTY, num);
     save_game(ses->game);
}

/* Shuffle the game's Chance deck. */
void shuffle_chance(void)
{
     int i, j, is_new;

     for (i = 0 ; i < CARDS ; i++) {
          do {
               game.chance[i] = random(CARDS);
               is_new = 1;
               for (j = 0 ; j < i ; j++) {
                    if (game.chance[i] == game.chance[j]) {
                         is_new = 0;
                         break;
                    }
               }
          } while (!is_new);
     }
}

/* Shuffle the game's Community Chest deck. */
void shuffle_chest(void)
{
     int i, j, is_new;

     for (i = 0 ; i < CARDS ; i++) {
          do {
               game.chest[i] = random(CARDS);
               is_new = 1;
               for (j = 0 ; j < i ; j++) {
                    if (game.chest[i] == game.chest[j]) {
                         is_new = 0;
                         break;
                    }
               }
          } while (!is_new);
     }
}

/* Move the specified player to jail and initialize the jail state. */
void go_to_jail(int num)
{
     log_move(spr("%.25s goes to jail.", usaptr->userid));
     game.player[num].place = JAIL_SPACE;
     game.player[num].in_jail = 1;
     game.player[num].jail_turns = 0;
     prfmsg(INJAILD, game.player[num].name);
     send_to(TO_GAME);
     prfmsg(INJAIL);
     send_to(TO_USER);
     update_window(SHOW_PLACES, num);
     draw_card(usrnum, game.player[num].place, 427, 140);
}

/* Release the current player from jail using a held card. */
void use_jail_card(void)
{
     int num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].in_jail == 0) {
          prfmsg(NOTJAIL);
          return;
     }
     if (game.player[num].jail_cards == 0) {
          prfmsg(DONHAV);
          return;
     }
     prfmsg(USEOUT, usaptr->userid, usaptr->sex == 'M' ? "his" : "her");
     send_to(TO_GAME);
     game.player[num].jail_cards--;
     game.player[num].in_jail = 0;
     return_jail_card();
     save_game(ses->game);
     prfmsg(NOWOUT);
}

/* Put a used jail release card back in circulation. */
void return_jail_card(void)
{
     int i;

     for (i = 0 ; i < CARDS ; i++) {
          if (game.chance[i] == CARD_TAKEN) {
               movmem(&game.chance[i+1], &game.chance[i], CARDS-i-1);
               game.chance[CARDS-1] = JAIL_CARD;
               return;
          }
     }
     for (i = 0 ; i < CARDS ; i++) {
          if (game.chest[i] == CARD_TAKEN) {
               movmem(&game.chest[i+1], &game.chest[i], CARDS-i-1);
               game.chance[CARDS-1] = JAIL_CARD;       /* Original: the wrong deck */
               return;
          }
     }
}

/* Handle the current player's request to pay for release from jail. */
void pay_out(void)
{
     int num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].in_jail == 0) {
          prfmsg(NOTJAIL);
          return;
     }
     game.player[num].in_jail = 0;
     prfmsg(PAYOUT, usaptr->userid);
     send_to(TO_USER);
     charge(num, THE_BANK, BAIL);
     save_game(ses->game);
     prfmsg(NOWOUT);
}

/* Buy an improvement after checking ownership, building rules, and supply. */
void build_line(void)
{
     int place, num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].owes != 0) {
          prfmsg(CNTBLDO);
          return;
     }
     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     if (owner_of(place) != num) {
          prfmsg(NOTOWD, board[place].name);
          return;
     }
     if (!whole_group(place)) {
          prfmsg(DONOWN);
          return;
     }
     if (board[place].type != IS_GROUP) {
          prfmsg(CANTBUL);
          return;
     }
     if (!none_mortgaged(place)) {
          prfmsg(ONEMOR);
          return;
     }
     if (game.lines[place] == HOTEL) {
          prfmsg(ALRHOT);
          return;
     }
     game.lines[place]++;
     if (!is_even(place)) {
          prfmsg(BULEVN);
          return;
     }
     if (game.lines[place] == HOTEL) {
          if (game.hotels == 0) {
               prfmsg(NOHOT, hotel_name);
               send_to(TO_USER);
               update_supply();
               return;
          }
          game.hotels--;
          game.houses += 4;
          game.player[num].hotels++;
          game.player[num].houses -= 4;
          log_move(spr("%.15s-B %s-%.15s", usaptr->userid, hotel_name, board[place].name));
          prfmsg(BULWHT, usaptr->userid, spr("A %s", hotel_name), board[place].name);
          send_to(TO_GAME);
          prfmsg(YOUBUL, hotel_name, board[place].name);
          send_to(TO_USER);
     }
     else if (game.lines[place] == 1) {
          if (game.houses == 0) {
               prfmsg(NOHOU, house_name);
               send_to(TO_USER);
               return;
          }
          game.houses--;
          game.player[num].houses++;
          log_move(spr("%.15s-B HOU-%.15s", usaptr->userid, board[place].name));
          prfmsg(BULWHT, usaptr->userid, spr("1 %s", house_name), board[place].name);
          send_to(TO_GAME);
          prfmsg(YOUBUL, spr("1 %s", house_name), board[place].name);
          send_to(TO_USER);
     }
     else {
          if (game.houses == 0) {
               prfmsg(NOHOU, house_name);
               send_to(TO_USER);
               return;
          }
          game.houses--;
          game.player[num].houses++;
          log_move(spr("%.15s-B %s-%.15s", usaptr->userid, house_name, board[place].name));
          prfmsg(BULWHT, usaptr->userid, spr("%d %ss", game.lines[place], house_name), board[place].name);
          send_to(TO_GAME);
          prfmsg(YOUBUL, spr("%d %ss", game.lines[place], house_name), board[place].name);
          send_to(TO_USER);
     }
     if (game.lines[place] == HOTEL) {
          draw_hotel(place);
     }
     else {
          draw_houses(place, game.lines[place]);
     }
     send_rip(ses->game);
     update_window(SHOW_PROPERTY, num);
     update_supply();
     charge(num, THE_BANK, board[place].house_cost);
     save_game(ses->game);
}

/* Check for mortgages across the target property's group. */
int none_mortgaged(int place)
{
     switch (place) {
     case 1:
     case 3:
          if (game.lines[1] == MORTGAGED) {
               return 0;
          }
          if (game.lines[3] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 6:
     case 8:
     case 9:                       /* Original: 7 and 8 should be 8 and 9      */
          if (game.lines[6] == MORTGAGED) {
               return 0;
          }
          if (game.lines[7] == MORTGAGED) {
               return 0;
          }
          if (game.lines[8] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 11:
     case 13:
     case 14:
          if (game.lines[11] == MORTGAGED) {
               return 0;
          }
          if (game.lines[13] == MORTGAGED) {
               return 0;
          }
          if (game.lines[14] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 16:
     case 18:
     case 19:
          if (game.lines[16] == MORTGAGED) {
               return 0;
          }
          if (game.lines[18] == MORTGAGED) {
               return 0;
          }
          if (game.lines[19] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 21:
     case 23:
     case 24:
          if (game.lines[21] == MORTGAGED) {
               return 0;
          }
          if (game.lines[23] == MORTGAGED) {
               return 0;
          }
          if (game.lines[24] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 26:
     case 27:
     case 29:
          if (game.lines[26] == MORTGAGED) {
               return 0;
          }
          if (game.lines[27] == MORTGAGED) {
               return 0;
          }
          if (game.lines[29] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 31:
     case 32:
     case 34:
          if (game.lines[31] == MORTGAGED) {
               return 0;
          }
          if (game.lines[32] == MORTGAGED) {
               return 0;
          }
          if (game.lines[34] == MORTGAGED) {
               return 0;
          }
          return 1;
     case 37:
     case 39:
          if (game.lines[37] == MORTGAGED) {
               return 0;
          }
          if (game.lines[39] == MORTGAGED) {
               return 0;
          }
          return 1;
     }
     return 0;
}

/* Update the display of improvements available from the bank. */
void update_supply(void)           /* houses and hotels left                   */
{
     int i;

     prfmsg(NUMHOU, house_name, game.houses, hotel_name, game.hotels);
     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && othses(i)->game == ses->game
              && (othses(i)->window == SHOW_PLACES || othses(i)->window == SHOW_MONEY)) {
               outprf(i);
          }
     }
}

/* Check whether building on this property keeps the group balanced. */
int is_even(int place)             /* houses may differ by one within a group  */
{
     int most, least;

     most = 0;
     least = 999;
     switch (place) {
     case 1:
     case 3:
          if (game.lines[1] > most) {
               most = game.lines[1];
          }
          if (game.lines[3] > most) {
               most = game.lines[3];
          }
          if (game.lines[1] < least) {
               least = game.lines[1];
          }
          if (game.lines[3] < least) {
               least = game.lines[3];
          }
          break;
     case 6:
     case 8:
     case 9:
          if (game.lines[6] > most) {
               most = game.lines[6];
          }
          if (game.lines[8] > most) {
               most = game.lines[8];
          }
          if (game.lines[9] > most) {
               most = game.lines[9];
          }
          if (game.lines[6] < least) {
               least = game.lines[6];
          }
          if (game.lines[8] < least) {
               least = game.lines[8];
          }
          if (game.lines[9] < least) {
               least = game.lines[9];
          }
          break;
     case 11:
     case 13:
     case 14:
          if (game.lines[11] > most) {
               most = game.lines[11];
          }
          if (game.lines[13] > most) {
               most = game.lines[13];
          }
          if (game.lines[14] > most) {
               most = game.lines[14];
          }
          if (game.lines[11] < least) {
               least = game.lines[11];
          }
          if (game.lines[13] < least) {
               least = game.lines[13];
          }
          if (game.lines[14] < least) {
               least = game.lines[14];
          }
          break;
     case 16:
     case 18:
     case 19:
          if (game.lines[16] > most) {
               most = game.lines[16];
          }
          if (game.lines[18] > most) {
               most = game.lines[18];
          }
          if (game.lines[19] > most) {
               most = game.lines[19];
          }
          if (game.lines[16] < least) {
               least = game.lines[16];
          }
          if (game.lines[18] < least) {
               least = game.lines[18];
          }
          if (game.lines[19] < least) {
               least = game.lines[19];
          }
          break;
     case 21:
     case 23:
     case 24:
          if (game.lines[21] > most) {
               most = game.lines[21];
          }
          if (game.lines[23] > most) {
               most = game.lines[23];
          }
          if (game.lines[24] > most) {
               most = game.lines[24];
          }
          if (game.lines[21] < least) {
               least = game.lines[21];
          }
          if (game.lines[23] < least) {
               least = game.lines[23];
          }
          if (game.lines[24] < least) {
               least = game.lines[24];
          }
          break;
     case 26:
     case 27:
     case 29:
          if (game.lines[26] > most) {
               most = game.lines[26];
          }
          if (game.lines[27] > most) {
               most = game.lines[27];
          }
          if (game.lines[29] > most) {
               most = game.lines[29];
          }
          if (game.lines[26] < least) {
               least = game.lines[26];
          }
          if (game.lines[27] < least) {
               least = game.lines[27];
          }
          if (game.lines[29] < least) {
               least = game.lines[29];
          }
          break;
     case 31:
     case 32:
     case 34:
          if (game.lines[31] > most) {
               most = game.lines[31];
          }
          if (game.lines[32] > most) {
               most = game.lines[32];
          }
          if (game.lines[34] > most) {
               most = game.lines[34];
          }
          if (game.lines[31] < least) {
               least = game.lines[31];
          }
          if (game.lines[32] < least) {
               least = game.lines[32];
          }
          if (game.lines[34] < least) {
               least = game.lines[34];
          }
          break;
     case 37:
     case 39:
          if (game.lines[37] > most) {
               most = game.lines[37];
          }
          if (game.lines[39] > most) {
               most = game.lines[39];
          }
          if (game.lines[37] < least) {
               least = game.lines[37];
          }
          if (game.lines[39] < least) {
               least = game.lines[39];
          }
          break;
     }
     if (least+1 < most) {
          return 0;
     }
     return 1;
}

/* Sell an improvement back to the bank and update the board. */
void sell_line(void)
{
     int place, num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     if (owner_of(place) != num) {
          prfmsg(NOTOWD, board[place].name);
          return;
     }
     if (game.lines[place] < 1 || game.lines[place] > HOTEL) {
          prfmsg(CANSEL);
          return;
     }
     game.lines[place]--;
     if (!is_even(place)) {
          prfmsg(SELEVN);
          return;
     }
     if (game.lines[place] == 4) {
          if (game.houses < 4) {
               prfmsg(NOHOU, house_name);
               send_to(TO_USER);
               update_supply();
               return;
          }
          game.hotels++;
          game.houses -= 4;
          game.player[num].hotels--;
          game.player[num].houses += 4;
          log_move(spr("%.15s-S %s-%.15s", usaptr->userid, hotel_name, board[place].name));
          prfmsg(SELWHT, usaptr->userid, spr("A %s", hotel_name), board[place].name);
          send_to(TO_GAME);
          prfmsg(YOUSOL, spr("A %s", hotel_name), board[place].name, board[place].house_cost/2);
          send_to(TO_USER);
     }
     else {
          game.houses++;
          game.player[num].houses--;
          log_move(spr("%.15s-S %s-%.15s", usaptr->userid, house_name, board[place].name));
          prfmsg(SELWHT, usaptr->userid, spr("A %s", house_name), board[place].name);
          send_to(TO_GAME);
          prfmsg(YOUSOL, spr("A %s", house_name), board[place].name, board[place].house_cost/2);
          send_to(TO_USER);
     }
     update_window(SHOW_PROPERTY, num);
     update_supply();
     game.player[num].money += board[place].house_cost/2;
     update_window(SHOW_MONEY, num);
     save_game(ses->game);
}

/* Sell the improvements across the selected color group. */
void sell_group(void)
{
     int place, num, count;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     rstrin();
     if ((place = find_place(margv[2])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     if (owner_of(place) != num) {
          prfmsg(NOTOWD, board[place].name);
          return;
     }
     if (game.lines[place] < 1 || game.lines[place] > HOTEL) {
          prfmsg(CANSEL);
          return;
     }
     count = clear_group(place, num);
     prfmsg(SELGRP, usaptr->userid, board[place].name, board[place].house_cost*count/2);
     send_to(TO_GAME);
     prfmsg(YOUGRP, board[place].name, board[place].house_cost*count/2);
     send_to(TO_USER);
     update_supply();
     game.player[num].money += board[place].house_cost*count/2;
     update_window(SHOW_MONEY, num);
     log_move(spr("%.15s-S ALL-%.15s", usaptr->userid, board[place].name));
     save_game(ses->game);
     update_window(SHOW_PROPERTY, num);
}

/* Check whether the selected group can be cleared for this player. */
int clear_group(int place, int num)     /* the number of houses, a hotel is 5  */
{
     int houses, hotels;

     houses = 0;
     hotels = 0;
     switch (place) {
     case 1:
     case 3:
          if (game.lines[1] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[1];
          }
          if (game.lines[3] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[3];
          }
          game.lines[1] = 0;
          game.lines[3] = 0;
          break;
     case 6:
     case 8:
     case 9:
          if (game.lines[6] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[6];
          }
          if (game.lines[8] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[8];
          }
          if (game.lines[8] == HOTEL) {     /* Original: should be 9 */
               hotels++;
          }
          else {
               houses += game.lines[8];
          }
          game.lines[6] = 0;
          game.lines[8] = 0;
          game.lines[9] = 0;
          break;
     case 11:
     case 13:
     case 14:
          if (game.lines[11] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[11];
          }
          if (game.lines[13] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[13];
          }
          if (game.lines[14] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[14];
          }
          game.lines[11] = 0;
          game.lines[13] = 0;
          game.lines[14] = 0;
          break;
     case 16:
     case 18:
     case 19:
          if (game.lines[16] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[16];
          }
          if (game.lines[18] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[18];
          }
          if (game.lines[19] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[19];
          }
          game.lines[16] = 0;
          game.lines[18] = 0;
          game.lines[19] = 0;
          break;
     case 21:
     case 23:
     case 24:
          if (game.lines[21] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[21];
          }
          if (game.lines[23] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[23];
          }
          if (game.lines[24] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[24];
          }
          game.lines[21] = 0;
          game.lines[23] = 0;
          game.lines[24] = 0;
          break;
     case 26:
     case 27:
     case 29:
          if (game.lines[26] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[26];
          }
          if (game.lines[27] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[27];
          }
          if (game.lines[29] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[29];
          }
          game.lines[26] = 0;
          game.lines[27] = 0;
          game.lines[29] = 0;
          break;
     case 31:
     case 32:
     case 34:
          if (game.lines[31] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[31];
          }
          if (game.lines[32] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[32];
          }
          if (game.lines[34] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[34];
          }
          game.lines[31] = 0;
          game.lines[32] = 0;
          game.lines[34] = 0;
          break;
     case 37:
     case 39:
          if (game.lines[37] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[37];
          }
          if (game.lines[39] == HOTEL) {
               hotels++;
          }
          else {
               houses += game.lines[39];
          }
          game.lines[37] = 0;
          game.lines[39] = 0;
          break;
     }
     game.houses += houses;
     game.hotels += hotels;
     game.player[num].houses -= houses;
     game.player[num].hotels -= hotels;
     return hotels*5+houses;
}

/* Open bidding for the selected property. */
void start_auction(int place)      /* or put it at the end of the list         */
{
     int i;

     if (game.auction[0] == 0) {
          game.auction[0] = place;
          for (i = 0 ; i < PLAYERS ; i++) {
               game.player[i].bid = 0;
               game.player[i].has_bid = 0;
          }
          prfmsg(BIDING, board[place].name);
          send_to(TO_LOADED_GAME);
          log_move(spr("Bid on %s.", board[place].name));
          update_status();
     }
     else {
          for (i = 0 ; i < MAX_PROPS ; i++) {
               if (game.auction[i] == 0) {
                    game.auction[i] = place;
                    break;
               }
          }
     }
}

/* Validate and record a player's bid in the current auction. */
void make_bid(void)
{
     int num, bid;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].has_bid == 1) {
          prfmsg(ALRBID);
          return;
     }
     bid = atoi(margv[1]);
     if (bid < 0 || bid > 31212) {
          prfmsg(BADBID);
          return;
     }
     game.player[num].has_bid = 1;
     game.player[num].bid = bid;
     log_move(spr("%s bid.", usaptr->userid));
     prfmsg(JUSBID, usaptr->userid);
     send_to(TO_GAME);
     prfmsg(YOUBID);
     send_to(TO_USER);
     end_auction();
     save_game(ses->game);
}

/* Close bidding and settle the auction's result. */
void end_auction(void)             /* if everybody has made a bid              */
{
     int i, winner;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].name[0] != NO_PLAYER && game.player[i].has_bid == 0) {
               return;
          }
     }
     winner = best_bidder();
     if (winner == -1) {
          log_move("Tie on proeprty - REBID");
          prfmsg(HAVTIE);
          send_to(TO_LOADED_GAME);
          winner = game.auction[0];
          game.auction[0] = 0;
          start_auction(winner);
          return;
     }
     log_move(spr("%s wins property", game.player[winner].name));
     prfmsg(WONPRO, game.player[winner].name, board[game.auction[0]].name, game.player[winner].bid);
     send_to(TO_LOADED_GAME);
     give_place(winner, game.auction[0]);
     if (game.player[winner].money >= game.player[winner].bid) {
          game.player[winner].money -= game.player[winner].bid;
          update_window(SHOW_MONEY, winner);
     }
     else {
          charge(winner, THE_BANK, game.player[winner].bid);
     }
     game.auction[0] = 0;
     if (game.auction[1] != 0) {
          start_auction(game.auction[1]);
          movmem(&game.auction[2], &game.auction[1], MAX_PROPS-2);
          game.auction[MAX_PROPS-1] = 0;
     }
     update_status();
}

/* Find the player with the highest valid bid. */
int best_bidder(void)              /* -1: two are equal                        */
{
     int i, best, winner;

     best = -1;
     winner = -1;
     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].bid > best) {
               best = game.player[i].bid;
               winner = i;
          }
          else if (game.player[i].bid == best) {
               winner = -1;
          }
     }
     return winner;
}

/* Display the roster's cash balances. */
void show_money(void)
{
     int num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     prfmsg(YOUHAVD, game.player[num].money);
}

/* Process a resignation and deal with the departing player's assets. */
void resign(void)
{
     int i, num, interest;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     if (game.players == 1) {
          prfmsg(CNTRES);
          return;
     }
     num = player_number(usaptr->userid);
     prfmsg(RESIGN, usaptr->userid);
     if (game.player[num].owes_to == EVERYONE || game.player[num].owes == 0
         || game.player[num].owes_to == THE_BANK) {
          prfmsg(UPBIDS);
          send_to(TO_LOADED_GAME);
          for (i = 0 ; i < MAX_PROPS ; i++) {
               if (game.player[num].props[i] == 0) {
                    break;
               }
               start_auction(game.player[num].props[i]);
               if (game.lines[game.player[num].props[i]] != MORTGAGED
                   && game.lines[game.player[num].props[i]] > 0) {
                    clear_group(num, i);     /* Original: the arguments are wrong        */
               }
               game.player[num].props[i] = 0;
          }
     }
     else {
          prfmsg(GETPRO, game.player[game.player[num].owes_to].name);
          interest = 0;
          for (i = 0 ; i < MAX_PROPS ; i++) {
               if (game.player[num].props[i] == 0) {
                    break;
               }
               if (game.lines[game.player[num].props[i]] != MORTGAGED
                   && game.lines[game.player[num].props[i]] > 0) {
                    clear_group(num, i);
               }
               give_place(game.player[num].owes_to, game.player[num].props[i]);
               if (game.lines[game.player[num].props[i]] == MORTGAGED) {
                    interest += board[game.player[num].props[i]].mortgage/10;
               }
          }
          if (interest > 0) {
               charge(game.player[num].owes_to, THE_BANK, interest);
          }
     }
     add_score(game.player[num].name, 1);
     game.player[num].owes = 0;
     game.player[num].owes_to = 0;
     game.player[num].money = 0;
     game.player[num].bid = 0;
     setmem(&game.player[num], sizeof(struct player), 0);
     strcpy(game.player[num].name, EMPTY_NAME);
     game.players--;
     update_window(SHOW_PLACES, num);
     update_window(SHOW_MONEY, num);
     update_names();
     if (game.players == 1) {
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].name[0] != NO_PLAYER) {
                    add_score(game.player[i].name, 0);
               }
          }
          game.over = 1;
          save_game(ses->game);
          prfmsg(GAMOVR);
          send_to(TO_LOADED_GAME);
     }
     else {
          game.die1 = 0;
          if (game.current == num) {
               game.current = next_turn(game.current);
          }
          save_game(ses->game);
     }
}

/* Choose and display the help page for a command. */
void show_help(void)
{
     if (margc == 1 && ses->rip == 0) {
          clear_window(usrnum);
          prfmsg(HELP);
          outprf(usrnum);
          clrprf();
          prfmsg(HELPDS);
          ses->window = SHOW_OTHER;
     }
     else if (margc == 1 && ses->rip == 1) {
          prfmsg(usrptr->substt = HELPME);
          outprf(usrnum);
          clrprf();
          prfmsg(LEFHLP, usaptr->userid);
          send_to(TO_GAME);
          ses->saved_game = ses->game;
          ses->game = -1;
     }
     else if (sameas(margv[1], "BANKRUPT") || sameas(margv[1], "RESIGN")) {
          help_screen(RESIGN1);
     }
     else if (sameas(margv[1], "BID")) {
          help_screen(BID);
     }
     else if (sameas(margv[1], "BOUGHT")) {
          help_screen(BOUGHT);
     }
     else if (sameas(margv[1], "BUILD")) {
          help_screen(BUILD);
     }
     else if (sameas(margv[1], "CARD")) {
          help_screen(CARD);
     }
     else if (sameas(margv[1], "HIGH")) {
          help_screen(DHIGH);
     }
     else if (sameas(margv[1], "JOIN")) {
          help_screen(JOIN);
     }
     else if (sameas(margv[1], "LIST") && margc == 2) {
          help_screen(LIST);
     }
     else if (margc == 3 && sameas(margv[1], "LIST") && sameas(margv[2], "ALL")) {
          help_screen(LISTALL);
     }
     else if (sameas(margv[1], "MONEY")) {
          help_screen(MONEY);
     }
     else if (sameas(margv[1], "MORTGAGE") || sameas(margv[1], "M")) {
          help_screen(MORTGAGE);
     }
     else if (sameas(margv[1], "MOVES")) {
          help_screen(MOVES);
     }
     else if (sameas(margv[1], "NEXT") || sameas(margv[1], "N")) {
          help_screen(NEXT);
     }
     else if (sameas(margv[1], "NUM")) {
          help_screen(NUM);
     }
     else if (sameas(margv[1], "OPEN")) {
          help_screen(OPEN);
     }
     else if (margc == 3 && sameas(margv[1], "PAY") && sameas(margv[2], "OUT")) {
          help_screen(PAYOUT2);
     }
     else if (sameas(margv[1], "PLACE")) {
          help_screen(PLACE);
     }
     else if (sameas(margv[1], "PROP")) {
          help_screen(PROP);
     }
     else if (sameas(margv[1], "ROLL")) {
          help_screen(ROLL);
     }
     else if (sameas(margv[1], "SCAN")) {
          help_screen(SCAN);
     }
     else if (margc == 3 && sameas(margv[1], "SCAN") && sameas(margv[2], "ALL")) {
          help_screen(SCANALL);    /* Original: never reached                  */
     }
     else if (margc == 3 && sameas(margv[1], "SELL") && sameas(margv[2], "ALL")) {
          help_screen(SELLALL);
     }
     else if (sameas(margv[1], "SELL")) {
          help_screen(SELL);
     }
     else if (sameas(margv[1], "START")) {
          help_screen(START);
     }
     else if (sameas(margv[1], "STATS")) {
          help_screen(STATS);
     }
     else if (sameas(margv[1], "TOP")) {
          help_screen(TOP);
     }
     else if (sameas(margv[1], "TRADE")) {
          help_screen(TRADE);
     }
     else if (sameas(margv[1], "UNMORTGAGE") || sameas(margv[1], "U")) {
          help_screen(UNMORT);
     }
     else if (margc == 3 && sameas(margv[1], "USE") && sameas(margv[2], "CARD")) {
          help_screen(USECARD);
     }
     else {
          prfmsg(NOHELP);
     }
}

/* Update the user's high-score totals for a completed game. */
void add_score(char *name, int lost)
{
     setbtv(high_file);
     if (!qrybtv(name, 0, GET_EQUAL)) {
          setmem(&high, sizeof(high), 0);
          strcpy(high.name, name);
          high.games = 0;
          high.won = 0;
          high.average = 0;
          insbtv(&high);
     }
     gabbtv(&high, absbtv(), 0);
     high.games++;
     if (lost == 0) {
          high.won++;
     }
     high.average = high.won*1000L/high.games;
     updbtv(&high);
     rstbtv();
}

/* Read and display the top entries from the score file. */
void show_high_scores(void)
{
     int count;

     setbtv(high_file);
     if (ses->rip == 0) {
          clear_window(usrnum);
     }
     else {
          prfmsg(HLPSCR);
     }
     prfmsg(HIGH);
     outprf(usrnum);
     clrprf();
     ses->window = SHOW_OTHER;
     if (qrybtv(NULL, 1, GET_HIGHEST)) {
          count = 0;
          do {
               gabbtv(&high, absbtv(), 1);
               if (min_games < high.games) {
                    prfmsg(HIGHSC, count+7, high.name, l2as(high.games), l2as(high.won), l2as(high.average));
                    count++;
               }
               if (count == HIGH_ROWS) {
                    break;
               }
          } while (qnpbtv(GET_PREVIOUS));
     }
     if (qrybtv(usaptr->userid, 0, GET_EQUAL)) {
          gabbtv(&high, absbtv(), 0);
          prfmsg(HIGHSC2, 17, high.name, l2as(high.games), l2as(high.won), l2as(high.average));
     }
     prfmsg(RIPHEND);
     outprf(usrnum);
     clrprf();
     prfmsg(HIGHDS);
}

/* Display the details for a selected board space. */
void show_place(void)
{
     int num;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     prfmsg(ONPLACE, board[game.player[num].place].name);
}

/* Show a summary of the current game's players and status. */
void scan_game(void)
{
     int i, count;

     prfmsg(THSGAM, ses->game);
     count = 0;
     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && othses(i)->game == ses->game && usrnum != i) {
               count++;
               prfmsg(SCNUSR, uacoff(i)->userid);
          }
     }
     if (count == 0) {
          prfmsg(NOBELS);
     }
     else {
          prfmsg(BAKSPC);
     }
}

/* Show summaries of all games. */
void scan_all(void)
{
     int i, count;

     prfmsg(THEGAM, ses->game);
     count = 0;
     for (i = 0 ; i < nterms ; i++) {
          if (in_module(i) && usrnum != i) {
               count++;
               prfmsg(SCNUSR2, uacoff(i)->userid, othses(i)->game);
          }
     }
     if (count == 0) {
          prfmsg(NOBELS);
     }
     else {
          prfmsg(BAKSPC);
     }
}

/* List saved games in which the caller has a seat. */
void list_own_games(void)
{
     int number, last, found;

     setbtv(game_file);
     prfmsg(GAMIN);
     found = 0;
     if (qrybtv(NULL, 0, GET_HIGHEST)) {
          gabbtv(&game, absbtv(), 0);
          last = game.number;
          for (number = 1 ; number < last+1 ; number++) {
               if (qrybtv(&number, 0, GET_EQUAL)) {
                    gabbtv(&game, absbtv(), 0);
                    if (is_player(usaptr->userid)) {
                         prfmsg(GAMEIN, number);
                         found = 1;
                    }
               }
          }
     }
     if (found == 0) {
          prfmsg(NOTING);
     }
     else {
          prfmsg(BAKSPC);
     }
}

/* List games that are accepting additional players. */
void list_open_games(void)
{
     int number, last, found;

     setbtv(game_file);
     prfmsg(OPENS);
     found = 0;
     if (qrybtv(NULL, 0, GET_HIGHEST)) {
          gabbtv(&game, absbtv(), 0);
          last = game.number;
          for (number = 1 ; number < last+1 ; number++) {
               if (qrybtv(&number, 0, GET_EQUAL)) {
                    gabbtv(&game, absbtv(), 0);
                    if (game.started == 0) {
                         prfmsg(GAMEIN, number);
                         found = 1;
                    }
               }
          }
     }
     if (found == 0) {
          prfmsg(NOOPEN);
     }
     else {
          prfmsg(BAKSPC);
     }
}

/* List the saved games in the game file. */
void list_all_games(void)
{
     int number, last;

     setbtv(game_file);
     prfmsg(LISALL);
     if (qrybtv(NULL, 0, GET_HIGHEST)) {
          gabbtv(&game, absbtv(), 0);
          last = game.number;
          for (number = 1 ; number < last+1 ; number++) {
               if (qrybtv(&number, 0, GET_EQUAL)) {
                    prfmsg(GAMEIN, number);
               }
          }
          prfmsg(BAKSPC);
     }
     else {
          prfmsg(NOGAME);
     }
}

/* Switch to the next game available to the caller. */
void next_game(void)
{
     int number, last;

     setbtv(game_file);
     prfmsg(LISALL);
     if (qrybtv(NULL, 0, GET_HIGHEST)) {
          gabbtv(&game, absbtv(), 0);
          last = game.number;
          for (number = 1 ; number < last+1 ; number++) {
               if (qrybtv(&number, 0, GET_EQUAL)) {
                    gabbtv(&game, absbtv(), 0);
                    if (is_player(usaptr->userid) && game.over == 0 && must_move()) {
                         enter_game(number);
                         return;
                    }
               }
          }
     }
     prfmsg(NOWAIT);
}

/* Check whether the caller has a pending move. */
int must_move(void)
{
     int num;

     if (sameas(game.turn, usaptr->userid)) {
          return 1;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].owes != 0) {
          return 1;
     }
     if (game.auction[0] != 0 && game.player[num].has_bid == 0) {
          return 1;
     }
     return 0;
}

/* Display a catalog help page and preserve the board state for return. */
void help_screen(int message)
{
     if (ses->rip == 0) {
          clear_window(usrnum);
     }
     else {
          prfmsg(HLPSCR);
     }
     prfmsg(message);
     prfmsg(RIPHEND);
     outprf(usrnum);
     clrprf();
     ses->window = SHOW_OTHER;
}

/* Calculate how much cash a player can raise by selling and mortgaging. */
int can_raise(int num)             /* money, mortgages and half of the houses  */
{
     int i, total; /* Loop index and cash available after liquidating holdings. */

     total = game.player[num].money;
     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] != 0 && game.lines[game.player[num].props[i]] != MORTGAGED) {
               total += board[game.player[num].props[i]].mortgage;
               total += game.lines[game.player[num].props[i]]*board[game.player[num].props[i]].house_cost/2;
          }
     }
     return total;
}

/* Build the terms of a trade and send them to the other player. */
void offer_trade(void)             /* TRADE player places FOR places           */
{
     int i, place, other, cash, middle, count, num;

     cash = 0;
     if (margc < 5) {
          prfmsg(HAVTRD);
          return;
     }
     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     other = atoi(margv[1])-1;
     if (num == other) {
          prfmsg(CNTSLF);
          return;
     }
     if (other < 0 || other > PLAYERS-1) {
          prfmsg(NOTPLA);
          return;
     }
     if (!onsys(game.player[other].name)) {
          prfmsg(NOTRAD, game.player[other].name);
          return;
     }
     if (ses->game != ses->game) {  /* Original: compares with itself */
          prfmsg(NOTRAD, game.player[other].name);
          return;
     }
     middle = find_for();
     if (middle == 2) {
          prfmsg(HAVTRD);
          return;
     }
     if (middle == -1) {
          prfmsg(HAVTFR);
          return;
     }
     for (i = 0 ; i < TRADE_ITEMS ; i++) {
          ses->give[i] = 0;
          ses->want[i] = 0;
     }
     count = 0;
     for (i = 2 ; i < middle ; i++) {
          place = atoi(margv[i]);
          if (place > SPACES-1) {
               cash += place;
          }
          else {
               if (owner_of(place) != num) {
                    prfmsg(DONOWN2, board[place].name);
                    return;
               }
               if (!none_built(place)) {
                    prfmsg(CANTRD, board[place].name);
                    return;
               }
               ses->give[count] = place;
               count++;
          }
     }
     ses->give[count] = cash;
     ses->give_count = count+1;
     cash = 0;
     count = 0;
     for (i = middle+1 ; i < margc ; i++) {
          place = atoi(margv[i]);
          if (place > SPACES-1) {
               cash += place;
          }
          else {
               if (owner_of(place) != other) {
                    prfmsg(HENOWN, game.player[other].name, board[place].name);
                    return;
               }
               if (!none_built(place)) {
                    prfmsg(CANTRD, board[place].name);
                    return;
               }
               ses->want[count] = place;
               count++;
          }
     }
     ses->want[count] = cash;
     ses->want_count = count+1;
     ses->trade_with = other;
     prfmsg(WANTRD, usaptr->userid);
     for (i = 0 ; i < ses->give_count ; i++) {
          if (ses->give[i] == 0) {
               break;
          }
          if ((place = ses->give[i]) < SPACES) {
               prfmsg(PROPT, board[place].name);
          }
          else {
               prfmsg(MONEY2, place);
          }
     }
     prfmsg(FOR);
     for (i = 0 ; i < ses->want_count ; i++) {
          if (ses->want[i] == 0) {
               break;
          }
          if ((place = ses->want[i]) < SPACES) {
               prfmsg(PROPT, board[place].name);
          }
          else {
               prfmsg(MONEY2, place);
          }
     }
     prfmsg(BAKSPC);
     prfmsg(TYPACC, num+1);
     send_to(TO_OTHER);
     prfmsg(ACTTRD, game.player[other].name);
}

/* Locate the separator between the two sides of a trade offer. */
int find_for(void)
{
     int i;

     for (i = 0 ; i < margc ; i++) {
          if (sameas(margv[i], "FOR")) {
               return i;
          }
     }
     return -1;
}

/* Validate and apply the recorded terms of a trade. */
void accept_trade(void)
{
     int i, num, other;

     if (margc < 2) {
          prfmsg(TYPACC2);
          return;
     }
     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     other = atoi(margv[1])-1;
     if (num == other) {
          prfmsg(CNTSLF);
          return;
     }
     if (other < 0 || other > PLAYERS || game.player[other].name[0] == NO_PLAYER) {
          prfmsg(DIDTRD, "They");
          return;
     }
     if (!onsys(game.player[other].name) || othses(othusn)->game != ses->game) {
          prfmsg(NOTRAD, game.player[other].name);
          return;
     }
     if (othses(othusn)->trade_with != num) {
          prfmsg(DIDTRD, game.player[other].name);
          return;
     }
     for (i = 0 ; i < othses(othusn)->give_count ; i++) {
          if (othses(othusn)->give[i] == 0) {
               break;
          }
          if (othses(othusn)->give[i] < SPACES) {
               give_place(num, othses(othusn)->give[i]);
               take_place(other, othses(othusn)->give[i]);
          }
          else {
               charge(other, num, othses(othusn)->give[i]);
          }
     }
     for (i = 0 ; i < othses(othusn)->want_count ; i++) {
          if (othses(othusn)->want[i] == 0) {
               break;
          }
          if (othses(othusn)->want[i] < SPACES) {
               give_place(other, othses(othusn)->want[i]);
               take_place(num, othses(othusn)->want[i]);
          }
          else {
               charge(num, other, othses(othusn)->want[i]);
          }
     }
     save_game(ses->game);
     update_window(SHOW_PROPERTY, num);
     update_window(SHOW_PROPERTY, other);
     prfmsg(TRDACC, usaptr->userid);
     send_to(TO_OTHER);
     prfmsg(TRDCOM);
}

/* Remove a board space from the player's list of holdings. */
void take_place(int num, int place)
{
     int i;

     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] == place) {
               game.player[num].props[i] = 0;
               break;
          }
     }
     movmem(&game.player[num].props[i+1], &game.player[num].props[i], MAX_PROPS-1-i);
     game.player[num].props[MAX_PROPS-1] = 0;
}

/* Report the currently selected game number. */
void show_number(void)
{
     int place;

     rstrin();
     if ((place = find_place(margv[1])) == 0) {
          prfmsg(NVLPRO);
          return;
     }
     prfmsg(PRONUM, board[place].name, place);
}

/* Check that no property in the group has improvements. */
int none_built(int place)          /* on the group of this space               */
{
     switch (place) {
     case 1:
     case 3:
          if (game.lines[1] > 0 && game.lines[1] != MORTGAGED) {
               return 0;
          }
          if (game.lines[3] > 0 && game.lines[3] != MORTGAGED) {
               return 0;
          }
          break;
     case 6:
     case 8:
     case 9:
          if (game.lines[6] > 0 && game.lines[6] != MORTGAGED) {
               return 0;
          }
          if (game.lines[8] > 0 && game.lines[8] != MORTGAGED) {
               return 0;
          }
          if (game.lines[9] > 0 && game.lines[9] != MORTGAGED) {
               return 0;
          }
          break;
     case 11:
     case 13:
     case 14:
          if (game.lines[11] > 0 && game.lines[11] != MORTGAGED) {
               return 0;
          }
          if (game.lines[13] > 0 && game.lines[13] != MORTGAGED) {
               return 0;
          }
          if (game.lines[14] > 0 && game.lines[14] != MORTGAGED) {
               return 0;
          }
          break;
     case 16:
     case 18:
     case 19:
          if (game.lines[16] > 0 && game.lines[16] != MORTGAGED) {
               return 0;
          }
          if (game.lines[18] > 0 && game.lines[18] != MORTGAGED) {
               return 0;
          }
          if (game.lines[19] > 0 && game.lines[19] != MORTGAGED) {
               return 0;
          }
          break;
     case 21:
     case 23:
     case 24:
          if (game.lines[21] > 0 && game.lines[21] != MORTGAGED) {
               return 0;
          }
          if (game.lines[23] > 0 && game.lines[23] != MORTGAGED) {
               return 0;
          }
          if (game.lines[24] > 0 && game.lines[24] != MORTGAGED) {
               return 0;
          }
          break;
     case 26:
     case 27:
     case 29:
          if (game.lines[26] > 0 && game.lines[26] != MORTGAGED) {
               return 0;
          }
          if (game.lines[27] > 0 && game.lines[27] != MORTGAGED) {
               return 0;
          }
          if (game.lines[29] > 0 && game.lines[29] != MORTGAGED) {
               return 0;
          }
          break;
     case 31:
     case 32:
     case 34:
          if (game.lines[31] > 0 && game.lines[31] != MORTGAGED) {
               return 0;
          }
          if (game.lines[32] > 0 && game.lines[32] != MORTGAGED) {
               return 0;
          }
          if (game.lines[34] > 0 && game.lines[34] != MORTGAGED) {
               return 0;
          }
          break;
     case 37:
     case 39:
          if (game.lines[37] > 0 && game.lines[37] != MORTGAGED) {
               return 0;
          }
          if (game.lines[39] > 0 && game.lines[39] != MORTGAGED) {
               return 0;
          }
          break;
     }
     return 1;
}

/* Handle incoming host text while BBSopoly is active. */
int game_injoth(void)
{
     if (othses(othusn)->rip == 1) {
          dftinj();
     }
     else {
          setmbk(messages);
          add_text(othusn, prfbuf);
          rstmbk();
     }
     return 1;
}

/* Delete the move records belonging to the loaded game. */
void delete_moves(void)
{
     setbtv(move_file);
     while (qrybtv(&game.number, 1, GET_EQUAL)) {
          gabbtv(NULL, absbtv(), 1);
          delbtv();
     }
     rstbtv();
}

/* Apply the configured age limits to saved games during cleanup. */
void game_cleanup(void)
{
     shocst("BBSopoly", "Cleanup Started");
     setbtv(game_file);
     if (qrybtv(NULL, 0, GET_LOWEST)) {
          do {
               gabbtv(&game, absbtv(), 0);
               if (game.over == 1 || today()-dcdate(game.last_date) >= idle_days
                   || (game.started == 0 && today()-dcdate(game.last_date) >= start_days)) {
                    delbtv();
                    delete_moves();
               }
          } while (qnpbtv(GET_NEXT));
     }
     shocst("BBSopoly", "Cleanup Finished");
}

#include "license.h"

/* Encode a numeric argument as a two-character RIP value. */
char *rip_number(int value)        /* two digits of RIP's base 36              */
{
     int high_digit, low_digit;

     high_digit = value/36;
     low_digit = value-high_digit*36;
     number_text[0] = high_digit < 10 ? high_digit+'0' : high_digit-10+'A';
     number_text[1] = low_digit < 10 ? low_digit+'0' : low_digit-10+'A';
     number_text[2] = '\0';
     return spr("%s", number_text);
}

/* Pad text for centered display in the specified width. */
char *centered(char *text, int width)
{
     int i, length;
     char line[100];

     setmem(line, sizeof(line), 0);
     length = strlen(text);
     i = length/2;
     if (i*2 != length) {
          i++;
     }
     for ( ; i < width ; i++) {
          strcat(line, " ");
     }
     strcat(line, text);
     return spr("%s", line);
}

/* Render the selected player's token on the RIP board. */
void draw_piece(int num)
{
     int x, y, place;

     place = game.player[num].place;
     if (place == 0) {
          x = 381;
          y = 268;
     }
     if (place == 1) {
          x = 339;
          y = 267;
     }
     if (place == 2) {
          x = 303;
          y = 267;
     }
     if (place == 3) {
          x = 267;
          y = 266;
     }
     if (place == 4) {
          x = 231;
          y = 266;
     }
     if (place == 5) {
          x = 195;
          y = 266;
     }
     if (place == 6) {
          x = 159;
          y = 266;
     }
     if (place == 7) {
          x = 123;
          y = 266;
     }
     if (place == 8) {
          x = 87;
          y = 266;
     }
     if (place == 9) {
          x = 51;
          y = 266;
     }
     if (place == 10) {
          x = 13;
          y = 269;
     }
     if (place == 11) {
          x = 5;
          y = 232;
     }
     if (place == 12) {
          x = 7;
          y = 208;
     }
     if (place == 13) {
          x = 5;
          y = 185;
     }
     if (place == 14) {
          x = 5;
          y = 160;
     }
     if (place == 15) {
          x = 8;
          y = 136;
     }
     if (place == 16) {
          x = 5;
          y = 113;
     }
     if (place == 17) {
          x = 8;
          y = 89;
     }
     if (place == 18) {
          x = 4;
          y = 66;
     }
     if (place == 19) {
          x = 5;
          y = 42;
     }
     if (place == 20) {
          x = 9;
          y = 14;
     }
     if (place == 21) {
          x = 51;
          y = 8;
     }
     if (place == 22) {
          x = 87;
          y = 8;
     }
     if (place == 23) {
          x = 123;
          y = 8;
     }
     if (place == 24) {
          x = 159;
          y = 8;
     }
     if (place == 25) {
          x = 195;
          y = 10;
     }
     if (place == 26) {
          x = 231;
          y = 8;
     }
     if (place == 27) {
          x = 267;
          y = 8;
     }
     if (place == 28) {
          x = 304;
          y = 9;
     }
     if (place == 29) {
          x = 339;
          y = 8;
     }
     if (place == 30) {
          x = 380;
          y = 12;
     }
     if (place == 31) {
          x = 385;
          y = 41;
     }
     if (place == 32) {
          x = 385;
          y = 66;
     }
     if (place == 33) {
          x = 384;
          y = 90;
     }
     if (place == 34) {
          x = 385;
          y = 112;
     }
     if (place == 35) {
          x = 383;
          y = 136;
     }
     if (place == 36) {
          x = 384;
          y = 160;
     }
     if (place == 37) {
          x = 384;
          y = 185;
     }
     if (place == 38) {
          x = 381;
          y = 208;
     }
     if (place == 39) {
          x = 384;
          y = 233;
     }
     if (game.player[num].piece >= 0 && game.player[num].piece <= PIECES-1) {
          prfmlt(RIPPIC, rip_number(x), rip_number(y), piece_name[game.player[num].piece]);
     }
}

/* Render all of the game tokens for the supplied channel. */
void draw_pieces(int unum)
{
     int i;

     if (othses(unum)->rip) {
          for (i = 0 ; i < PLAYERS ; i++) {
               if (game.player[i].name[0] != NO_PLAYER) {
                    draw_piece(i);
               }
          }
          outmlt(unum);
          clrmlt();
     }
}

/* Refresh the selected player's RIP token after a status change. */
void update_piece(int num)         /* the icon is drawn with XOR               */
{
     int i;

     draw_piece(num);
     for (i = 0 ; i < nterms ; i++) {
          if (user_state(i) == module_number && othses(i)->rip == 1 && othses(i)->game == game.number) {
               outmlt(i);
          }
     }
     clrmlt();
}

/* Prompt the new player to select an unused graphical token. */
void choose_piece(void)
{
     int i;
     char name[10];

     load_game(ses->game);
     if (ses->rip == 0) {
          do {
               i = random(PIECES);
          } while (is_piece_taken(i));
          game.player[player_number(usaptr->userid)].piece = i;
          save_game(ses->game);
          update_piece(player_number(usaptr->userid));
     }
     else {
          prfmsg(MONCHO);
          for (i = 0 ; i < PIECES ; i++) {
               setmem(name, sizeof(name), 0);
               strcpy(name, piece_name[i]);
               if (!is_piece_taken(i)) {
                    prfmsg(RIPPIC, rip_number(i*50+70), rip_number(120), name);
                    prfmsg(RIPPIC2, i, rip_number(i*50+70), rip_number(120), rip_number(i*50+101), rip_number(133),
                         i);
               }
          }
          prfmsg(RIPEND);
     }
}

/* Check the game roster for an existing owner of the token. */
int is_piece_taken(int piece)
{
     int i;

     for (i = 0 ; i < PLAYERS ; i++) {
          if (game.player[i].name[0] != NO_PLAYER && game.player[i].piece == piece) {
               return 1;
          }
     }
     return 0;
}

/* Validate and save the chosen player token. */
void take_piece(void)
{
     int num, piece;

     if (ses->game == 0) {
          prfmsg(HAVGAM);
          return;
     }
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmsg(INGAME);
          return;
     }
     num = player_number(usaptr->userid);
     if (game.player[num].piece != -1) {
          prfmsg(ALRPIC);
          return;
     }
     piece = atoi(margv[1]);
     if (piece < 0 || piece > PIECES-1) {
          prfmsg(INVPIC);
          return;
     }
     game.player[num].piece = piece;
     save_game(ses->game);
     update_piece(num);
}

/* Draw the current improvements at their RIP board positions. */
void draw_buildings(void)
{
     int i;

     for (i = 0 ; i < SPACES ; i++) {
          if (board[i].type == IS_GROUP && game.lines[i] > 0 && game.lines[i] != MORTGAGED) {
               if (game.lines[i] == HOTEL) {
                    draw_hotel(i);
               }
               else {
                    draw_houses(i, game.lines[i]);
               }
          }
     }
}

/* Draw a hotel at the selected board position. */
void draw_hotel(int place)
{
     prfmlt(RIPFILLH, board[place].rip_color, rip_number(board[place].left), rip_number(board[place].top),
          rip_number(board[place].right), rip_number(board[place].bottom));
     if (place < 10 || (place > 20 && place < 30)) {
          prfmlt(RIPHOTEL, rip_number(board[place].left+8), rip_number(board[place].top+1), "POLHOT1");
     }
     else {
          prfmlt(RIPHOTEL, rip_number(board[place].left+2), rip_number(board[place].top+4), "POLHOT2");
     }
}

/* Draw the supplied number of houses at the selected board position. */
void draw_houses(int place, int count)
{
     int i;

     prfmlt(RIPFILLH, board[place].rip_color, rip_number(board[place].left), rip_number(board[place].top),
          rip_number(board[place].right), rip_number(board[place].bottom));
     if (place < 10 || (place > 20 && place < 30)) {
          for (i = 0 ; i < count ; i++) {
               prfmlt(RIPHOUSE, rip_number(board[place].left+i*8+2), rip_number(board[place].top+1));
          }
     }
     else {
          for (i = 0 ; i < count ; i++) {
               prfmlt(RIPHOUSE, rip_number(board[place].left+2), rip_number(board[place].top+i*6));
          }
     }
}

/* Draw the active player's RIP status display. */
void show_rip_player(void)
{
     int num, i, count;

     num = atoi(margv[1]);
     load_game(ses->game);
     if (game.player[num].name[0] == NO_PLAYER) {
          prfmsg(SORNUSR);
          return;
     }
     prfmsg(MONOLIST);
     prfmsg(RIPNAME, rip_number(330), rip_number(32), game.player[num].name);
     prfmsg(RIPMON, rip_number(430), rip_number(66), game.player[num].money);
     prfmsg(RIPWOR, rip_number(550), rip_number(66), can_raise(num));
     if (game.player[num].piece >= 0) {
          prfmsg(RIPPIC, rip_number(330), rip_number(60), piece_name[game.player[num].piece]);
     }
     count = 0;
     for (i = 0 ; i < MAX_PROPS ; i++) {
          if (game.player[num].props[i] != 0) {
               draw_button(count, game.player[num].props[i]);
               count++;
          }
     }
     prfmsg(RIPEND);
}

/* Draw a clickable RIP control for the specified board space. */
void draw_button(int position, int place)
{
     int x, y;
     char color[4];
     char text[100];

     if (position < 16) {
          x = 32;
     }
     else {
          x = 321;
     }
     if (position < 16) {
          y = position*18+25;
     }
     else {
          y = (position-16)*18+97;
     }
     prfmsg(FILLBOX, board[place].rip_color, board[place].rip_color, rip_number(x), rip_number(y),
          rip_number(x+276), rip_number(y+9));
     sprintf(text, board[place].name);
     if (game.lines[place] == MORTGAGED) {
          strcat(text, " (MORTGAGED)");
     }
     else if (game.lines[place] == HOTEL) {
          strcat(text, " (HOTEL)");
     }
     else if (game.lines[place] > 0) {
          strcat(text, spr(" (%d HOUSES)", game.lines[place]));
     }
     strcpy(color, "00");
     if (place > 36 || place < 4) {
          strcpy(color, "0F");
     }
     prfmsg(FILLBOXN, color, rip_number(x+7), rip_number(y+2), text);
}

/* Interpret a RIP board click according to the current screen mode. */
void rip_click(void)               /* a space was clicked: do rip_command to it */
{
     int place;

     place = atoi(margv[0]+2);
     if (ses->rip_command == RIPMORT) {
          ses->rip_command = 0;
          sprintf(input, "MORTGAGE %s", board[place].name);
          parsin();
          mortgage_place();
     }
     else if (ses->rip_command == RIPUMORT) {
          ses->rip_command = 0;
          sprintf(input, "UNMORTGAGE %s", board[place].name);
          parsin();
          unmortgage_place();
     }
     else if (ses->rip_command == RIPBUILD) {
          ses->rip_command = 0;
          sprintf(input, "BUILD %s", board[place].name);
          parsin();
          build_line();
     }
     else if (ses->rip_command == RIPSELL) {
          ses->rip_command = 0;
          sprintf(input, "SELL %s", board[place].name);
          parsin();
          sell_line();
     }
     else if (ses->rip_command == RIPSELLA) {
          ses->rip_command = 0;    /* Original: the name is not in the format  */
          sprintf(input, "SELL ALL", board[place].name);
          parsin();
          sell_group();
     }
}

/* Send the requested RIP graphics entry to the client. */
void send_rip(int number)
{
     int i;

     for (i = 0 ; i < nterms ; i++) {
          if (user_state(i) == module_number && othses(i)->game == number && othses(i)->rip == 1) {
               outmlt(i);
          }
     }
     clrmlt();
}

/* Refresh the RIP player names on the board. */
void update_names(void)
{
     int i;

     prfmlt(RIPSC2, game.player[0].name, game.player[1].name, game.player[2].name, game.player[3].name,
          game.player[4].name, game.player[5].name, game.player[6].name, game.player[7].name);
     prfmlt(PROPBUT);
     for (i = 0 ; i < nterms ; i++) {
          if (user_state(i) == module_number && othses(i)->game == ses->game && othses(i)->rip == 1) {
               outmlt(i);
          }
     }
     clrmlt();
}

/* Display the selected Community Chest card. */
void show_chest(int card)
{
     int x, y;
     char *text, *end;

     if (ses->rip == 0) {
          prfmsg(UCOMM, chest_card[card].text);
          send_to(TO_USER);
          return;
     }
     x = 180;
     y = 109;
     text = chest_card[card].text;
     prfmsg(RIPPCOM);
     for (;;) {
          if (strlen(text) < 30) {
               prfmsg(RIPCPRN, rip_number(x), rip_number(y), text);
               break;
          }
          end = text+30;
          while (*end != ' ') {
               end--;
          }
          *end = '\0';
          prfmsg(RIPCPRN, rip_number(x), rip_number(y), text);
          *end = ' ';
          text = end+1;
          y += 10;
     }
     prfmsg(RIPEND);
     outprf(usrnum);
     clrprf();
}

/* Display the selected Chance card. */
void show_chance(int card)
{
     int x, y;
     char *text, *end;

     if (ses->rip == 0) {
          prfmsg(UCHAN, chance_card[card].text);
          send_to(TO_USER);
          return;
     }
     x = 180;
     y = 109;
     text = chance_card[card].text;
     prfmsg(RIPPCHA);
     for (;;) {
          if (strlen(text) < 30) {
               prfmsg(RIPCPRN, rip_number(x), rip_number(y), text);
               break;
          }
          end = text+30;
          while (*end != ' ') {
               end--;
          }
          *end = '\0';
          prfmsg(RIPCPRN, rip_number(x), rip_number(y), text);
          *end = ' ';
          text = end+1;
          y += 10;
     }
     prfmsg(RIPEND);
     outprf(usrnum);
     clrprf();
}

/* Draw the unsold-properties panel in the RIP client. */
void show_rip_unsold(void)
{
     int i, count;

     count = 0;
     prfmsg(MONBLIST);
     prfmsg(RIPNAME, rip_number(330), rip_number(32), "Property still left to buy");
     for (i = 0 ; i < SPACES ; i++) {
          if ((board[i].type == IS_GROUP || board[i].type == IS_RAILROAD || board[i].type == IS_UTILITY)
              && !is_sold(i)) {
               draw_button(count, i);
               count++;
          }
     }
     prfmsg(RIPEND);
}

/* Draw the move-log panel in the RIP client. */
void show_rip_moves(void)
{
     int count;
     struct movekey key;

     prfmsg(HLPSCR);
     setbtv(move_file);
     key.game = ses->game;
     key.number = ses->first_move;
     count = 0;
     if (qrybtv(&key, 0, GET_EQUAL)) {
          do {
               gabbtv(&move, absbtv(), 0);
               if (ses->game != move.game) {
                    break;
               }
               count++;
               prfmsg(DISPLAY4, count+6, move.number, move.text);
               if (count == LIST_ROWS) {
                    break;
               }
          } while (qnpbtv(GET_NEXT));
     }
     rstbtv();
     prfmsg(RIPHEND);
}
