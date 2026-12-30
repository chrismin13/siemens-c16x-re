// cat_temp_boot_init @ 0d339a  (26 bytes)

/* Boot init (0dd90c): sets soak factors 0xE30B=0xE30C=0x10 and initial cat temp 0xD27E=0x0842 */

void cat_temp_boot_init(void)

{
  DAT_00e30b = 0x10;
  DAT_00e30c = 0x10;
  DAT_00d27e = 0x842;
  return;
}


/* ---- disassembly ----
0d339a  movb RL4,#0x10
0d339e  movb 0xe30b,RL4
0d33a2  movb RL5,#0x10
0d33a6  movb 0xe30c,RL5
0d33aa  mov r4,#0x842
0d33ae  mov 0xd27e,r4
0d33b2  rets
*/
