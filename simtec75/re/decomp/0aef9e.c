// ac_restart_delay @ 0aef9e  (32 bytes)

/* CORRECTS ac_restart_delay in 05_0aa.tsv: sets 0xFD9A.13=1, .12=0, timer 0xF652 = 0x702D5 if
   hot-soak flag 0xFDC4.1 (NOT clutch!) else 0x702D4 (both 20) */

void ac_restart_delay(void)

{
  if ((v_start_gear_flags & 2) != 0) {
    v_ac_flags = v_ac_flags & 0xefff | 0x2000;
    DAT_00f652 = (ushort)c_ac_restart_delay_hot;
    return;
  }
  v_ac_flags = v_ac_flags & 0xefff | 0x2000;
  DAT_00f652 = (ushort)c_ac_restart_delay_norm;
  return;
}


/* ---- disassembly ----
0aef9e  jb 0xfdc4.0x1,0x0aefb0
0aefa2  bset 0xfd9a.0xd
0aefa4  bclr 0xfd9a.0xc
0aefa6  movbz r12,0x2d4
0aefaa  mov 0xf652,r12
0aefae  rets
0aefb0  LAB_0aefb0: bset 0xfd9a.0xd
0aefb2  bclr 0xfd9a.0xc
0aefb4  movbz r12,0x2d5
0aefb8  mov 0xf652,r12
0aefbc  rets
*/
