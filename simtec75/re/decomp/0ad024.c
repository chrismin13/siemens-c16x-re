// thr_angle_fast @ 0ad024  (196 bytes)

/* Throttle angle for the air calculation, once per segment (task 0x3F), straight from the raw
   sensor readings: average of both sensors counted from their closed stop (0xE494, 0xE496); if one
   has failed (0xFDA4.12 or .13) the other alone; if both, the rest angle 0xD0C0. x cal 0x707EE
   (14349) / 1024, cut to 0 to cal 0x707EA (90 degrees), result 0xD0BA (0ad05a to 0ad0e2) */

void thr_angle_fast(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  if (((DAT_00fda4 & 0x1000) == 0) && ((DAT_00fda4 & 0x2000) == 0)) {
    uVar1 = lib_sub_sat_u16(v_thr_zero_tps2,DAT_00f9be & 0x3ff);
    uVar2 = lib_sub_sat_u16(DAT_00f9c0 & 0x3ff,v_thr_zero_tps1);
    uVar1 = lib_avg_u16(uVar2,uVar1);
    uVar1 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
    v_thr_angle_fast = lib_clamp_u16(uVar1,0,c_thr_angle_max);
    return;
  }
  if ((DAT_00fda4 & 0x1000) == 0) {
    uVar1 = lib_sub_sat_u16(DAT_00f9c0 & 0x3ff,v_thr_zero_tps1);
    uVar1 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
    v_thr_angle_fast = lib_clamp_u16(uVar1,0,c_thr_angle_max);
    return;
  }
  if ((DAT_00fda4 & 0x2000) == 0) {
    uVar1 = lib_sub_sat_u16(v_thr_zero_tps2,DAT_00f9be & 0x3ff);
    uVar1 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
    v_thr_angle_fast = lib_clamp_u16(uVar1,0,c_thr_angle_max);
    return;
  }
  v_thr_angle_fast = v_thr_rest_angle;
  return;
}


/* ---- disassembly ----
0ad024  jb 0xfda4.0xc,0x0ad02c
0ad028  jnb 0xfda4.0xd,0x0ad09e
0ad02c  LAB_0ad02c: jb 0xfda4.0xc,0x0ad060
0ad030  mov r12,0xf9c0
0ad034  and r12,#0x3ff
0ad038  mov r13,0xe494
0ad03c  calls 0x0a4eb2
0ad040  mov r12,r4
0ad042  mov r13,0x7ee
0ad046  mov r14,#0xa
0ad048  calls 0x0a4b52
0ad04c  mov r12,r4
0ad04e  mov r13,0xff1c
0ad052  mov r14,0x7ea
0ad056  calls 0x0a478a
0ad05a  mov 0xd0ba,r4
0ad05e  rets
0ad060  LAB_0ad060: jb 0xfda4.0xd,0x0ad094
0ad064  mov r12,0xe496
0ad068  mov r13,0xf9be
0ad06c  and r13,#0x3ff
0ad070  calls 0x0a4eb2
0ad074  mov r12,r4
0ad076  mov r13,0x7ee
0ad07a  mov r14,#0xa
0ad07c  calls 0x0a4b52
0ad080  mov r12,r4
0ad082  mov r13,0xff1c
0ad086  mov r14,0x7ea
0ad08a  calls 0x0a478a
0ad08e  mov 0xd0ba,r4
0ad092  rets
0ad094  LAB_0ad094: mov r12,0xd0c0
0ad098  mov 0xd0ba,r12
0ad09c  rets
0ad09e  LAB_0ad09e: mov r12,0xe496
0ad0a2  mov r13,0xf9be
0ad0a6  and r13,#0x3ff
0ad0aa  calls 0x0a4eb2
0ad0ae  mov [-r0],r4
0ad0b0  mov r12,0xf9c0
0ad0b4  and r12,#0x3ff
0ad0b8  mov r13,0xe494
0ad0bc  calls 0x0a4eb2
0ad0c0  mov r12,r4
0ad0c2  mov r13,[r0+]
0ad0c4  calls 0x0a43c2
0ad0c8  mov r12,r4
0ad0ca  mov r13,0x7ee
0ad0ce  mov r14,#0xa
0ad0d0  calls 0x0a4b52
0ad0d4  mov r12,r4
0ad0d6  mov r13,0xff1c
0ad0da  mov r14,0x7ea
0ad0de  calls 0x0a478a
0ad0e2  mov 0xd0ba,r4
0ad0e6  rets
*/
