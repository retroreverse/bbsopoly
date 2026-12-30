/* LICENSE.H: the activation check of BBSopoly, a part of TTIPOL.C.  It stands in a file of its own so that it can be
 * left out of a published copy. */

int is_activated(void)
{
     int i;
     int digit[8];
     char code[10];

     setmbk(messages);
     if (cofdat(today()) < 5479
         && (sameas(usaptr->userid, "SYSOP") || sameas(usaptr->userid, "COSYSOP")) && haskey("MASTER")) {
          return 1;
     }
     for (i = 0 ; i < 8 ; i++) {
          digit[i] = bturno[i]-'0';
     }
     code[0] = digit[6]*2+'F';
     code[1] = (digit[1]*2+4)/3+'0';
     code[2] = digit[4]+digit[0]+'D';
     code[3] = '-';
     code[4] = '9'-digit[5];
     code[5] = digit[2]+'P';
     code[6] = (digit[1]*digit[5]+5)/11+'0';
     code[7] = 'V'-digit[7];
     code[8] = (digit[3]+digit[0]+digit[6])/2+'C';
     code[9] = '\0';
     if (sameto(code, activation_code)) {
          return 1;
     }
     return 0;
}
