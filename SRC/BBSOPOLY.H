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
     int type;
     int price;
     int mortgage;
     int rent;                     /*   without houses                         */
     int house_rent[5];            /*   with 1 to 4 houses, and with a hotel   */
     int left;                     /*   where RIP draws the houses             */
     int top;
     int right;
     int bottom;
     int house_cost;
     int bright;                   /*   ANSI attributes of the name            */
     int color;
     char rip_color[3];
};

struct card {                      /* a Community Chest card                   */
     char *text;
     int action;
     int amount;                   /*   dollars, or dollars for each house     */
     int hotel_amount;             /*   dollars for each hotel                 */
};

struct chance {                    /* a Chance card; some texts are made at    */
     char text[200];               /*   start-up from the names in the options */
     int action;
     int amount;                   /*   dollars, or the space to go to         */
     int hotel_amount;
};

struct player {
     char name[NAME_SIZE];
     int place;
     int money;
     int owes;
     int owes_to;
     char props[MAX_PROPS];        /*   spaces owned, 0 ends the list          */
     int houses;
     int hotels;
     int in_jail;
     int jail_turns;
     int jail_cards;
     int bid;
     int has_bid;
     int just_bought;
     int piece;                    /*   playing piece, or -1                   */
     char spare[66];
};

struct game {                      /* TTIPOLGM.DAT                             */
     int number;
     char turn[NAME_SIZE];         /*   whose turn it is                       */
     char lines[SPACES];           /*   houses, HOTEL or MORTGAGED             */
     int houses;                   /*   left in the bank                       */
     int hotels;
     struct player player[PLAYERS];
     int current;                  /*   whose turn it is, as a number          */
     int players;
     int started;
     int moves;                    /*   number of the last move                */
     int die1;
     int die2;
     int may_buy;
     int doubles;                  /*   doubles rolled in a row                */
     char chance[CARDS];           /*   the two decks, next card first         */
     char chest[CARDS];
     char auction[MAX_PROPS];      /*   spaces to be auctioned, 0 ends the list */
     int over;
     char last_date[10];
     char spare[136];
};

struct highscore {                 /* TTIPOLHI.DAT                             */
     char name[NAME_SIZE];
     long average;                 /*   games won in every thousand            */
     long games;
     long won;
     char spare[58];
};

struct move {                      /* TTIPOLAU.DAT                             */
     int game;
     int number;
     char text[40];
     char spare[56];
};

struct movekey {                   /* key 0 of TTIPOLAU.DAT                    */
     int game;
     int number;
};

struct session {                   /* a user's volatile data                   */
     int game;                     /*   number of the game, 0 if none          */
     int window;                   /*   SHOW_...                               */
     int shown_player;             /*   for SHOW_PROPERTY                      */
     int first_move;               /*   for SHOW_MOVES                         */
     int top_on;                   /*   show the side of the board             */
     int side;                     /*   which side it is now, 1 to 4           */
     char text[TEXT_LINES][TEXT_WIDTH];
     int give[TRADE_ITEMS];        /*   the trade this user offers             */
     int want[TRADE_ITEMS];
     int give_count;
     int want_count;
     int trade_with;
     int rip;                      /*   user has RIP graphics                  */
     int rip_screen;
     int rip_command;              /*   RIPMORT...: what a click will do       */
     int saved_game;               /*   the game, while in the help screens    */
};

#define ses              ((struct session *)vdaptr)
#define othses(unum)     ((struct session *)vdaoff(unum))
