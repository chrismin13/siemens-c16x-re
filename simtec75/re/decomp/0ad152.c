// thr_tps_select @ 0ad152  (96 bytes)

/* actual angle 0xD0BC = mean(0xD0C2,0xD0C4), or the healthy sensor (0xFDA4.12/.13), or full scale
   (0xFD6A.8) */

void thr_tps_select(void)

{
  if ((((DAT_00fda4 & 0x1000) == 0) && ((DAT_00fda4 & 0x2000) == 0)) &&
     ((v_tps_start_flags & 0x200) == 0)) {
    v_thr_angle = v_thr_angle_tps1 + v_thr_angle_tps2 >> 1;
    return;
  }
  if ((v_tps_start_flags & 0x100) != 0) {
    v_thr_angle = c_thr_angle_max;
    return;
  }
  if ((DAT_00fda4 & 0x2000) == 0) {
    if ((DAT_00fda4 & 0x1000) != 0) {
      v_thr_angle = v_thr_angle_tps2;
      return;
    }
    v_thr_angle = v_thr_angle_tps1;
    if (v_thr_angle_tps1 <= v_thr_angle_tps2) {
      v_thr_angle = v_thr_angle_tps2;
    }
    return;
  }
  v_thr_angle = v_thr_angle_tps1;
  return;
}


/* ---- disassembly ----
0ad152  jb 0xfda4.0xc,0x0ad16e
0ad156  jb 0xfda4.0xd,0x0ad16e
0ad15a  jb 0xfd6a.0x9,0x0ad16e
0ad15e  mov r12,0xd0c2
0ad162  add r12,0xd0c4
0ad166  shr r12,#0x1
0ad168  mov 0xd0bc,r12
0ad16c  rets
0ad16e  LAB_0ad16e: jnb 0xfd6a.0x8,0x0ad17c
0ad172  mov r12,0x7ea
0ad176  mov 0xd0bc,r12
0ad17a  rets
0ad17c  LAB_0ad17c: jnb 0xfda4.0xd,0x0ad18a
0ad180  mov r12,0xd0c2
0ad184  mov 0xd0bc,r12
0ad188  rets
0ad18a  LAB_0ad18a: jnb 0xfda4.0xc,0x0ad198
0ad18e  mov r12,0xd0c4
0ad192  mov 0xd0bc,r12
0ad196  rets
0ad198  LAB_0ad198: mov r12,0xd0c2
0ad19c  cmp r12,0xd0c4
0ad1a0  jmpr cc_ULE,0x0ad1a8
0ad1a2  mov r12,0xd0c2
0ad1a6  jmpr cc_UC,0x0ad1ac
0ad1a8  LAB_0ad1a8: mov r12,0xd0c4
0ad1ac  LAB_0ad1ac: mov 0xd0bc,r12
0ad1b0  rets
*/
