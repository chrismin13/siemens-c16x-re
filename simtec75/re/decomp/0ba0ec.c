// ign_dwell_factor @ 0ba0ec  (46 bytes)

/* Longest time a coil may stay switched on, as a multiple of the planned charging time (0xF6EA):
   1.25 normally, 1.0 above 15.6 V or with a confirmed coil fault. It does not change the planned
   charging time. Used in 09fba0-09fbc4 to queue the forced switch-off; called from 0d5062 */

void ign_dwell_factor(void)

{
  if (((((DAT_00fda0 & 0x4000) == 0) && ((DAT_00fda0 & 0x8000) == 0)) && ((DAT_00fda2 & 1) == 0)) &&
     ((DAT_00fda2 & 2) == 0)) {
    if (0x9c < v_ubatt) {
      v_ign_dwell_factor = 0x8000;
      return;
    }
    v_ign_dwell_factor = 0x9fff;
  }
  return;
}


/* ---- disassembly ----
0ba0ec  jb 0xfda0.0xe,0x0ba118
0ba0f0  jb 0xfda0.0xf,0x0ba118
0ba0f4  jb 0xfda2.0x0,0x0ba118
0ba0f8  jb 0xfda2.0x1,0x0ba118
0ba0fc  movb RL1,0xcd3a
0ba100  cmpb RL1,#0x9c
0ba104  jmpr cc_ULE,0x0ba110
0ba106  mov r12,#0x8000
0ba10a  mov 0xf6ea,r12
0ba10e  rets
0ba110  LAB_0ba110: mov r12,#0x9fff
0ba114  mov 0xf6ea,r12
0ba118  LAB_0ba118: rets
*/
