// mon_freeze_init @ 0a656a  (18 bytes)

/* clears L2 fault freeze-frame bytes 0xCAB7-0xCABA */

void mon_freeze_init(void)

{
  v_mon_freeze_3 = 0;
  v_mon_freeze_2 = 0;
  v_mon_freeze_1 = 0;
  v_mon_freeze_code = 0;
  return;
}


/* ---- disassembly ----
0a656a  movb 0xcaba,0xff1c
0a656e  movb 0xcab9,0xff1c
0a6572  movb 0xcab8,0xff1c
0a6576  movb 0xcab7,0xff1c
0a657a  rets
*/
