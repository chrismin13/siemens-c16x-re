// kwp_sec_lockout_powerdown @ 0a21be  (140 bytes)

/* Power-down hook (0d1460): if security invalid-key flag 0xD52E!=0xFF & EEPROM 0x003EC0==0xFF,
   writes lockout byte to EEPROM 0x003EC0 via far call (magic 65 96 CA 35) */

void kwp_sec_lockout_powerdown(void)

{
  char cVar1;
  undefined1 auStack_2 [2];
  
  cVar1 = v_kwp_sec_lock_ram;
  if ((cVar1 != -1) && (DAT_003ec0 == -1)) {
    DAT_00c04a = 0x20;
    DAT_00c046 = 0x65;
    DAT_00c047 = 0x96;
    DAT_00c048 = 0xca;
    DAT_00c049 = 0x35;
    DAT_00c096 = 1;
    DAT_00c090 = 0x3ec0;
    DAT_00c092 = 0;
    DAT_00c094 = auStack_2;
    sys_call_far_r4r5();
    DAT_00c046 = 0;
    DAT_00c047 = 0;
    DAT_00c048 = 0;
    DAT_00c049 = 0;
  }
  return;
}


/* ---- disassembly ----
0a21be  sub r0,#0x2
0a21c0  movb RL4,0xd52e
0a21c4  cmpb RL4,#0xff
0a21c8  jmpr cc_EQ,0x0a2246
0a21ca  extp 0x0, #0x1
0a21ce  movb RL5,0x3ec0
0a21d2  cmpb RL5,#0xff
0a21d6  jmpr cc_NE,0x0a2246
0a21d8  movb RL3,#0xa5
0a21dc  movb [r0],RL3
0a21de  movb RL2,#0x20
0a21e2  movb 0xc04a,RL2
0a21e6  movb RL1,#0x65
0a21ea  movb 0xc046,RL1
0a21ee  movb RL4,#0x96
0a21f2  movb 0xc047,RL4
0a21f6  movb RL4,#0xca
0a21fa  movb 0xc048,RL4
0a21fe  movb RL4,#0x35
0a2202  movb 0xc049,RL4
0a2206  mov r4,#0x1
0a2208  mov 0xc096,r4
0a220c  mov r4,#0x3ec0
0a2210  mov r5,#0x0
0a2214  mov 0xc090,r4
0a2218  mov 0xc092,r5
0a221c  mov r2,r0
0a221e  mov 0xc094,r2
0a2222  extp 0x0, #0x1
0a2226  mov r4,0x20e
0a222a  extp 0x0, #0x1
0a222e  mov r5,0x210
0a2232  calls 0x0df536
0a2236  movb 0xc046,0xff1c
0a223a  movb 0xc047,0xff1c
0a223e  movb 0xc048,0xff1c
0a2242  movb 0xc049,0xff1c
0a2246  LAB_0a2246: add r0,#0x2
0a2248  rets
*/
