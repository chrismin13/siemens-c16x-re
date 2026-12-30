// eng_state_boot_init @ 0accd6  (44 bytes)

/* Boot init: initializes engine state SM 0xE118=0 (stopped 0xFD30.8=1), starts 20 ms timer 23
   (0xF800=2), loads WOT/idle timers 0xE11D/1E */

void eng_state_boot_init(void)

{
  ushort uVar1;
  
  v_eng_state = 0;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 | 0x100;
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 | 8;
  DAT_00f800 = 2;
  DAT_00e11e = DAT_0f1e48;
  if (DAT_0f1e57 == '\0') {
    DAT_00e11d = 1;
    return;
  }
  DAT_00e11d = DAT_0f1e57;
  return;
}


/* ---- disassembly ----
0accd6  movb 0xe118,0xff1c
0accda  bset 0xfd30.0x8
0accdc  bset 0xfd32.0x3
0accde  mov r4,#0x2
0acce0  mov 0xf800,r4
0acce4  movb RL4,0x1e48
0acce8  movb 0xe11e,RL4
0accec  movb RL5,0x1e57
0accf0  cmpb RL5,#0x0
0accf2  jmpr cc_ULE,0x0accfa
0accf4  movb 0xe11d,RL5
0accf8  rets
0accfa  LAB_0accfa: movb RL4,#0x1
0accfc  movb 0xe11d,RL4
0acd00  rets
*/
