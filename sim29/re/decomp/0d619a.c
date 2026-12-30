// thr_limphome_learn_init @ 0d619a  (246 bytes)

/* Helper (0d5212): backs up NVM stops to 0xE4CC..0xE4D2, resets stops to defaults, arms limp-home
   stability window +/- 0xF2126 */

void thr_limphome_learn_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_00fd7c;
  if ((uVar1 & 2) == 0) {
    uVar2 = DAT_00e784;
    DAT_00e4cc = uVar2;
    uVar2 = DAT_00e786;
    DAT_00e4ce = uVar2;
    uVar2 = v_thr_nvm_lh1;
    DAT_00e4d0 = uVar2;
    uVar2 = v_thr_nvm_lh2;
    DAT_00e4d2 = uVar2;
    uVar1 = DAT_00fd7c;
    DAT_00fd7c = uVar1 | 2;
  }
  sys_ram_csum_write_u16(0xe788,c_thr_lh1_def);
  sys_ram_csum_write_u16(0xe78a,c_thr_lh2_def);
  sys_ram_csum_write_u16(0xe784,c_thr_stop1_lo_def);
  sys_ram_csum_write_u16(0xe786,c_thr_stop2_lo_def);
  sys_ram_csum_write_u16(0xe780,c_thr_stop1_lo_def);
  sys_ram_csum_write_u16(0xe782,c_thr_stop2_lo_def);
  DAT_00d30a = c_thr_lh1_def + DAT_0f2126;
  if (0x3ff < (ushort)(c_thr_lh1_def + DAT_0f2126)) {
    DAT_00d30a = 0x3ff;
  }
  DAT_00d30e = c_thr_lh2_def + DAT_0f2126;
  if (0x3ff < (ushort)(c_thr_lh2_def + DAT_0f2126)) {
    DAT_00d30e = 0x3ff;
  }
  uVar2 = lib_sub_sat_u16(c_thr_lh1_def,DAT_0f2126);
  DAT_00d30c = uVar2;
  uVar2 = lib_sub_sat_u16(c_thr_lh2_def,DAT_0f2126);
  DAT_00d310 = uVar2;
  uVar2 = v_tps1_adc;
  DAT_00e4c0 = uVar2;
  DAT_00d306 = uVar2;
  DAT_00d302 = uVar2;
  uVar2 = v_tps2_adc;
  DAT_00e4c2 = uVar2;
  DAT_00d308 = uVar2;
  DAT_00d304 = uVar2;
  DAT_00f404 = DAT_0f1efe;
  DAT_00f403 = DAT_0f1e9c;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 | 0x200;
  return;
}


/* ---- disassembly ----
0d619a  jb 0xfd7c.0x1,0x0d61c0
0d619e  mov r4,0xe784
0d61a2  mov 0xe4cc,r4
0d61a6  mov r5,0xe786
0d61aa  mov 0xe4ce,r5
0d61ae  mov r2,0xe788
0d61b2  mov 0xe4d0,r2
0d61b6  mov r3,0xe78a
0d61ba  mov 0xe4d2,r3
0d61be  bset 0xfd7c.0x1
0d61c0  LAB_0d61c0: mov r12,#0xe788
0d61c4  mov r13,0x2130
0d61c8  calls 0x09aa3e
0d61cc  mov r12,#0xe78a
0d61d0  mov r13,0x2132
0d61d4  calls 0x09aa3e
0d61d8  mov r12,#0xe784
0d61dc  mov r13,0x211c
0d61e0  calls 0x09aa3e
0d61e4  mov r12,#0xe786
0d61e8  mov r13,0x211e
0d61ec  calls 0x09aa3e
0d61f0  mov r12,#0xe780
0d61f4  mov r13,0x211c
0d61f8  calls 0x09aa3e
0d61fc  mov r12,#0xe782
0d6200  mov r13,0x211e
0d6204  calls 0x09aa3e
0d6208  mov r4,0x2130
0d620c  add r4,0x2126
0d6210  mov 0xd30a,r4
0d6214  cmp r4,#0x3ff
0d6218  jmpr cc_ULE,0x0d6222
0d621a  mov r5,#0x3ff
0d621e  mov 0xd30a,r5
0d6222  LAB_0d6222: mov r4,0x2132
0d6226  add r4,0x2126
0d622a  mov 0xd30e,r4
0d622e  cmp r4,#0x3ff
0d6232  jmpr cc_ULE,0x0d623c
0d6234  mov r5,#0x3ff
0d6238  mov 0xd30e,r5
0d623c  LAB_0d623c: mov r12,0x2130
0d6240  mov r13,0x2126
0d6244  calls 0x09909e
0d6248  mov 0xd30c,r4
0d624c  mov r12,0x2132
0d6250  mov r13,0x2126
0d6254  calls 0x09909e
0d6258  mov 0xd310,r4
0d625c  mov r5,0xd2f6
0d6260  mov 0xe4c0,r5
0d6264  mov 0xd306,r5
0d6268  mov 0xd302,r5
0d626c  mov r2,0xd2f8
0d6270  mov 0xe4c2,r2
0d6274  mov 0xd308,r2
0d6278  mov 0xd304,r2
0d627c  movb RL4,0x1efe
0d6280  movb 0xf404,RL4
0d6284  movb RL5,0x1e9c
0d6288  movb 0xf403,RL5
0d628c  bset 0xfd78.0x9
0d628e  rets
*/
