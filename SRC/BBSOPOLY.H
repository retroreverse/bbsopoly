/* BBSOPOLY.H: records, limits and shared names of BBSopoly.  (TTIPOL.H is the list of message numbers that BBSMSX
 * makes from TTIPOL.MSG.) */

#define SPACES           40        /* spaces on the board                      */
#define PLAYERS          8         /* players in one game                      */
#define MAX_PROPS        28        /* properties that can be owned             */
#define CARDS            16        /* cards in each deck                       */
#define PIECES           10        /* playing pieces of the RIP screens        */
#define COMMANDS         30        /* commands with a help screen              */
#define TEXT_LINES       4         /* message lines at the foot of the screen  */
#define TEXT_WIDTH       500       /* room for one of them, with ANSI codes    */
#define TRADE_ITEMS      30        /* items on one side of a trade             */
#define LIST_ROWS        11        /* rows of the board's middle window        */
#define GO_MONEY         200       /* paid when a player passes Go             */
#define FIRST_MONEY      1500      /* what a player starts with                */
#define BAIL             50
#define HIGH_ROWS        10        /* entries of the high score screen         */

#define NAME_SIZE        30        /* a user-ID and its terminator             */
#define GAME_SIZE        1500      /* record sizes of the Btrieve files        */
#define HIGH_SIZE        100
#define MOVE_SIZE        100

#define GET_EQUAL        55        /* Btrieve operations of qrybtv, qnpbtv     */
#define GET_NEXT         56
#define GET_PREVIOUS     57
#define GET_LOWEST       62
#define GET_HIGHEST      63

/* spaces with a meaning of their own */
#define GO_SPACE         0
#define INCOME_TAX       4
#define JAIL_SPACE       10
#define ELECTRIC         12
#define COMMUNITY_19     19        /* reached by "go back 3 spaces"            */
#define WATER_WORKS      28
#define COMMUNITY_33     33

/* struct space, type */
#define IS_GROUP         1         /* a BBS of a color group                   */
#define IS_RAILROAD      2
#define IS_COMMUNITY     3
#define IS_CHANCE        4
#define IS_GO_TO_JAIL    5
#define IS_LUXURY        6
#define IS_INCOME        7
#define IS_UTILITY       8
#define IS_RESTING       9

/* struct game, lines[]: 0 to 4 are houses (2400 baud lines) */
#define HOTEL            5         /* a 9600 baud line                         */
#define MORTGAGED        99

/* struct player, owes_to: a player's number, or one of these */
#define THE_BANK         (-1)
#define EVERYONE         99

#define JAIL_CARD        8         /* "get out of jail" in the chest deck      */
#define CARD_TAKEN       99        /* a player holds this card                 */

/* struct card and struct chance, action */
#define COLLECT          1
#define COLLECT_ALL      2
#define PAY_BANK         3
#define PAY_ALL          4
#define GO_BACK          5
#define NEXT_RAILROAD    6
#define DIRECT_JAIL      7
#define FREE_CARD        8
#define REPAIRS          9
#define ADVANCE          10
#define NEXT_UTILITY     11

/* who gets the text in the print buffer: send_to() */
#define TO_GAME          1         /* the others in this user's game           */
#define TO_GAME_TOLD     2         /*   the same, and tell this user           */
#define TO_ALL           3         /* every other player of the module         */
#define TO_ALL_TOLD      4         /*   the same, and tell this user           */
#define TO_USER          5         /* this user                                */
#define TO_WHOLE_GAME    6         /* this user's game, this user included     */
#define TO_OTHER         7         /* the user othusn                          */
#define TO_NOT_OTHER     8         /* this user's game without othusn          */
#define TO_LOADED_GAME   9         /* everybody in the game that is loaded     */

/* the board's middle window: struct session, window */
#define SHOW_PLACES      0
#define SHOW_MONEY       1
#define SHOW_PROPERTY    2
#define SHOW_UNSOLD      3
#define SHOW_MOVES       4
#define SHOW_OTHER       10        /* help or the high scores                  */

#define NO_PLAYER        '-'       /* first letter of an empty player's name   */
#define EMPTY_NAME       "-------------------------"

struct space {                     /* a space of the board                     */
     char name[26];                /*   empty: taken from the options          */
     int type; /* Landing rule associated with this space. */
     int price; /* Initial purchase price. */
     int mortgage; /* Cash the bank pays on mortgage. */
     int rent;                     /*   without houses                         */
     int house_rent[5];            /*   with 1 to 4 houses, and with a hotel   */
     int left;                     /*   where RIP draws the houses             */
     int top; /* Upper edge of the RIP building area. */
     int right; /* Right edge of the RIP building area. */
     int bottom; /* Lower edge of the RIP building area. */
     int house_cost; /* Price of one improvement. */
     int bright;                   /*   ANSI attributes of the name            */
     int color; /* ANSI color of the space's name. */
     char rip_color[3]; /* RIP palette value for the space. */
};

struct card {                      /* a Community Chest card                   */
     char *text; /* Text displayed for the card or board panel. */
     int action; /* Rule to apply when the card is drawn. */
     int amount;                   /*   dollars, or dollars for each house     */
     int hotel_amount;             /*   dollars for each hotel                 */
};

struct chance {                    /* a Chance card; some texts are made at    */
     char text[200];               /*   start-up from the names in the options */
     int action; /* Rule to apply when the card is drawn. */
     int amount;                   /*   dollars, or the space to go to         */
     int hotel_amount; /* Payment per hotel for a repair card. */
};

#ifdef GCWINNT
typedef short btv_int;
#define user_state(u)    (usroff(u)->state)
#else
typedef int btv_int;
#define user_state(u)    (user[u].state)
#endif

#ifdef GCWINNT
#pragma option -a1
#endif

struct player { /* Persistent roster and property holdings. */
     char name[NAME_SIZE]; /* User ID saved with the record. */
     btv_int place; /* Current board position. */
     btv_int money; /* Cash on hand. */
     btv_int owes; /* Outstanding payment. */
     btv_int owes_to; /* Creditor slot, THE_BANK, or EVERYONE. */
     char props[MAX_PROPS];        /*   spaces owned, 0 ends the list          */
     btv_int houses; /* Number of houses currently held. */
     btv_int hotels; /* Number of hotels currently held or available. */
     btv_int in_jail; /* Whether the player is serving a jail term. */
     btv_int jail_turns; /* Turns spent in the current jail term. */
     btv_int jail_cards; /* Number of jail release cards held. */
     btv_int bid; /* Amount offered in the current auction. */
     btv_int has_bid; /* Whether the player's bid is active. */
     btv_int just_bought; /* Tracks a property purchase during this turn. */
     btv_int piece;                /*   playing piece, or -1                   */
     char spare[66]; /* Reserved record storage. */
};

struct game {                      /* TTIPOLGM.DAT                             */
     btv_int number; /* Record number within the file or game. */
     char turn[NAME_SIZE];         /*   whose turn it is                       */
     char lines[SPACES];           /*   houses, HOTEL or MORTGAGED             */
     btv_int houses;               /*   left in the bank                       */
     btv_int hotels; /* Number of hotels currently held or available. */
     struct player player[PLAYERS]; /* Persistent roster and property holdings. */
     btv_int current;              /*   whose turn it is, as a number          */
     btv_int players; /* Number of players in the roster. */
     btv_int started; /* Whether the game has left its lobby. */
     btv_int moves;                /*   number of the last move                */
     btv_int die1; /* Value of the first die. */
     btv_int die2; /* Value of the second die. */
     btv_int may_buy; /* Whether a purchase is available after landing. */
     btv_int doubles;              /*   doubles rolled in a row                */
     char chance[CARDS];           /*   the two decks, next card first         */
     char chest[CARDS]; /* Shuffled Community Chest deck, next card first. */
     char auction[MAX_PROPS];      /*   spaces to be auctioned, 0 ends the list */
     btv_int over; /* Whether the game has finished. */
     char last_date[10]; /* Date of the game's most recent activity. */
     char spare[136]; /* Reserved record storage. */
};

struct highscore {                 /* TTIPOLHI.DAT                             */
     char name[NAME_SIZE]; /* User ID saved with the record. */
     long average;                 /*   games won in every thousand            */
     long games; /* Number of games counted in the ranking. */
     long won; /* Number of those games won. */
     char spare[58]; /* Reserved record storage. */
};

struct move {                      /* TTIPOLAU.DAT                             */
     btv_int game; /* Game number used to associate log entries. */
     btv_int number; /* Record number within the file or game. */
     char text[40]; /* Text displayed for the card or board panel. */
     char spare[56]; /* Reserved record storage. */
};

struct movekey {                   /* key 0 of TTIPOLAU.DAT                    */
     btv_int game; /* Game number used to associate log entries. */
     btv_int number; /* Record number within the file or game. */
};

#ifdef GCWINNT
#pragma option -a.
typedef char _ttipol_chk_player[sizeof(struct player) == 150 ? 1 : -1];
typedef char _ttipol_chk_game[sizeof(struct game) == GAME_SIZE ? 1 : -1];
typedef char _ttipol_chk_high[sizeof(struct highscore) == HIGH_SIZE ? 1 : -1];
typedef char _ttipol_chk_move[sizeof(struct move) == MOVE_SIZE ? 1 : -1];
typedef char _ttipol_chk_mkey[sizeof(struct movekey) == 4 ? 1 : -1];
#endif

struct session {                   /* a user's volatile data                   */
     int game;                     /*   number of the game, 0 if none          */
     int window;                   /*   SHOW_...                               */
     int shown_player;             /*   for SHOW_PROPERTY                      */
     int first_move;               /*   for SHOW_MOVES                         */
     int top_on;                   /*   show the side of the board             */
     int side;                     /*   which side it is now, 1 to 4           */
     char text[TEXT_LINES][TEXT_WIDTH]; /* Text displayed for the card or board panel. */
     int give[TRADE_ITEMS];        /*   the trade this user offers             */
     int want[TRADE_ITEMS]; /* Properties requested in the current trade offer. */
     int give_count; /* Number of items offered. */
     int want_count; /* Number of items requested. */
     int trade_with; /* Player associated with the pending trade offer. */
     int rip;                      /*   user has RIP graphics                  */
     int rip_screen; /* Current RIP graphics screen. */
     int rip_command;              /*   RIPMORT...: what a click will do       */
     int saved_game;               /*   the game, while in the help screens    */
};

#define ses              ((struct session *)vdaptr)
#define othses(unum)     ((struct session *)vdaoff(unum))
