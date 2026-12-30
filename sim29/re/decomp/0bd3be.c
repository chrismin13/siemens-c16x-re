// cam_tgt_ofs_init @ 0bd3be  (70 bytes)

/* Power-on init of target offsets (0xCC86/0xCD9C=0), map-enable flags (0xCC8D/0xCDA3=1), slew rates
   (0xFF), clears 0xFD44.11/.12 (S75 twin 0c0e12) */

void cam_tgt_ofs_init(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00cdb0 = 0;
  uVar2 = v_cam_flags_c;
  v_cam_flags_c = uVar2 & 0xf7ff;
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    DAT_00cc8d = 1;
    v_cam_in_tgt_ofs = 0;
    DAT_00cc8c = 0xff;
    DAT_00cc8e = 0xff;
    DAT_00cc8f = 0xff;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    DAT_00cda3 = 1;
    v_cam_ex_tgt_ofs = 0;
    DAT_00cda2 = 0xff;
    DAT_00cda4 = 0xff;
    DAT_00cda5 = 0xff;
    uVar2 = v_cam_flags_c;
    v_cam_flags_c = uVar2 & 0xefff;
  }
  return;
}


/* ---- disassembly ----
0bd3be  mov 0xcdb0,0xff1c
0bd3c2  bclr 0xfd44.0xb
0bd3c4  movb RL4,0xcb7e
0bd3c8  cmpb RL4,#0x0
0bd3ca  jmpr cc_NE,0x0bd3e2
0bd3cc  movb RL5,#0x1
0bd3ce  movb 0xcc8d,RL5
0bd3d2  mov 0xcc86,0xff1c
0bd3d6  movb 0xcc8c,0xff1e
0bd3da  movb 0xcc8e,0xff1e
0bd3de  movb 0xcc8f,0xff1e
0bd3e2  LAB_0bd3e2: movb RL4,0xcc94
0bd3e6  cmpb RL4,#0x0
0bd3e8  jmpr cc_NE,0x0bd402
0bd3ea  movb RL5,#0x1
0bd3ec  movb 0xcda3,RL5
0bd3f0  mov 0xcd9c,0xff1c
0bd3f4  movb 0xcda2,0xff1e
0bd3f8  movb 0xcda4,0xff1e
0bd3fc  movb 0xcda5,0xff1e
0bd400  bclr 0xfd44.0xc
0bd402  LAB_0bd402: rets
*/
