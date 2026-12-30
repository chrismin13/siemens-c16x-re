// idle_ctrl_preseed @ 0b71dc  (54 bytes)

/* Seed idle I-term 0xCB24/0xCB40 from 0xF20BA (A/C off) or 0xF20B8 (A/C on 0xFD14.15), clear P-term
   0xCB22, set 0xFD3C.12 (called by 0ddd88) */

void idle_ctrl_preseed(void)

{
  ushort uVar1;
  
  uVar1 = v_tq_revlim_ac_flags;
  if ((uVar1 & 0x8000) == 0) {
    v_idle_i_tq = DAT_0f20ba;
    DAT_00cb40 = DAT_0f20ba;
    DAT_00cb3e = 0;
  }
  else {
    v_idle_i_tq = DAT_0f20b8;
    DAT_00cb40 = DAT_0f20b8;
    DAT_00cb3e = 0;
  }
  v_idle_p_tq = 0;
  uVar1 = v_idle_flags;
  v_idle_flags = uVar1 | 0x1000;
  return;
}


/* ---- disassembly ----
0b71dc  jnb 0xfd14.0xf,0x0b71f6
0b71e0  mov r4,0x20b8
0b71e4  mov 0xcb24,r4
0b71e8  mov r5,0x20b8
0b71ec  mov 0xcb40,r5
0b71f0  mov 0xcb3e,0xff1c
0b71f4  jmpr cc_UC,0x0b720a
0b71f6  LAB_0b71f6: mov r4,0x20ba
0b71fa  mov 0xcb24,r4
0b71fe  mov r5,0x20ba
0b7202  mov 0xcb40,r5
0b7206  mov 0xcb3e,0xff1c
0b720a  LAB_0b720a: mov 0xcb22,0xff1c
0b720e  bset 0xfd3c.0xc
0b7210  rets
*/
