// cam_deadtime_cal_load @ 0bb5ae  (66 bytes)

/* Loads cal dead-time defaults (0xF1950/0xF1966 -> 0xCC7E/7F in, 0xF194F/0xF1965 -> 0xCD94/95 ex)
   in closed-loop run */

void cam_deadtime_cal_load(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  sVar1 = v_cam_ctrl_state;
  if (sVar1 == 2) {
    uVar3 = v_cam_flags_b;
    if (((uVar3 & 0x4000) == 0) && (cVar2 = v_cam_in_struct, cVar2 == '\0')) {
      DAT_00cc7e = DAT_0f1950;
      DAT_00cc7f = DAT_0f1966;
    }
    uVar3 = v_cam_flags_b;
    if (((uVar3 & 0x8000) == 0) && (cVar2 = v_cam_ex_struct, cVar2 == '\0')) {
      DAT_00cd94 = DAT_0f194f;
      DAT_00cd95 = DAT_0f1965;
    }
  }
  return;
}


/* ---- disassembly ----
0bb5ae  mov r4,0xcb58
0bb5b2  cmp r4,#0x2
0bb5b4  jmpr cc_NE,0x0bb5ee
0bb5b6  jb 0xfd42.0xe,0x0bb5d2
0bb5ba  movb RL4,0xcb7e
0bb5be  cmpb RL4,#0x0
0bb5c0  jmpr cc_NE,0x0bb5d2
0bb5c2  movb RL5,0x1950
0bb5c6  movb 0xcc7e,RL5
0bb5ca  movb RL3,0x1966
0bb5ce  movb 0xcc7f,RL3
0bb5d2  LAB_0bb5d2: jb 0xfd42.0xf,0x0bb5ee
0bb5d6  movb RL4,0xcc94
0bb5da  cmpb RL4,#0x0
0bb5dc  jmpr cc_NE,0x0bb5ee
0bb5de  movb RL5,0x194f
0bb5e2  movb 0xcd94,RL5
0bb5e6  movb RL3,0x1965
0bb5ea  movb 0xcd95,RL3
0bb5ee  LAB_0bb5ee: rets
*/
