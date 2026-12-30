// misf_30deg_subseg_task @ 0c9d98  (182 bytes)

/* 30 degCA sub-segment task 0x19 (0d278c): calls 0cbebc, sums 6x 30 degCA periods 0xD16A[0..5]>>4
   -> 0xD110, shifts history, computes instantaneous segment RPM 0xD108 = min(0x7270E0/0xD110,
   0x1FE0) */

void misf_30deg_subseg_task(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  byte bVar4;
  short sVar5;
  
  uVar3 = v_crk_sync_flags;
  if ((uVar3 & 0x200) == 0) {
    misf_seg_hist_clear();
  }
  else {
    uVar2 = DAT_00d142;
    DAT_00d114 = uVar2;
    uVar2 = DAT_00d112;
    DAT_00d142 = uVar2;
    uVar2 = DAT_00d140;
    DAT_00d112 = uVar2;
    uVar2 = v_misf_load_norm;
    DAT_00d140 = uVar2;
    misf_subseg_prep_thresholds();
    uVar2 = DAT_00d116;
    DAT_00d118 = uVar2;
    uVar2 = v_misf_seg_per;
    DAT_00d116 = uVar2;
    uVar3 = v_misf_30deg_scaled;
    sVar5 = 0;
    bVar4 = 1;
    do {
      bVar1 = CARRY2(uVar3,(&v_misf_30deg_scaled)[bVar4]);
      uVar3 = uVar3 + (&v_misf_30deg_scaled)[bVar4];
      sVar5 = sVar5 + (ushort)bVar1;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 6);
    uVar3 = uVar3 >> 4 | sVar5 * 0x1000;
    v_misf_seg_per = uVar3;
    uVar2 = DAT_00d11a;
    DAT_00d10a = uVar2;
    uVar2 = v_misf_seg_rpm;
    DAT_00d11a = uVar2;
    uVar3 = lib_div_u32_u16_rnd_sat(0x70e0,0x72,uVar3);
    if (uVar3 < 0x1fe1) {
      v_misf_seg_rpm = uVar3;
    }
    else {
      v_misf_seg_rpm = 0x1fe0;
    }
  }
  return;
}


/* ---- disassembly ----
0c9d98  mov [-r0],r9
0c9d9a  mov [-r0],r8
0c9d9c  mov [-r0],r7
0c9d9e  mov [-r0],r6
0c9da0  jnb 0xfdd4.0x9,0x0c9e40
0c9da4  mov r4,0xd142
0c9da8  mov 0xd114,r4
0c9dac  mov r5,0xd112
0c9db0  mov 0xd142,r5
0c9db4  mov r2,0xd140
0c9db8  mov 0xd112,r2
0c9dbc  mov r3,0xd17e
0c9dc0  mov 0xd140,r3
0c9dc4  calls 0x0cbebc
0c9dc8  mov r4,0xd116
0c9dcc  mov 0xd118,r4
0c9dd0  mov r5,0xd110
0c9dd4  mov 0xd116,r5
0c9dd8  mov r7,0xd16a
0c9ddc  mov r8,#0x0
0c9dde  movb RL6,#0x1
0c9de0  LAB_0c9de0: movbz r4,RL6
0c9de2  shl r4,#0x1
0c9de4  mov r5,[r4+#0xd16a]
0c9de8  mov r10,r5
0c9dea  mov r11,#0x0
0c9dec  add r7,r10
0c9dee  addc r8,r11
0c9df0  addb RL6,#0x1
0c9df2  movbz r4,RL6
0c9df4  cmp r4,#0x5
0c9df6  jmpr cc_SLE,0x0c9de0
0c9df8  mov r4,r7
0c9dfa  mov r5,r8
0c9dfc  mov r2,r5
0c9dfe  shr r4,#0x4
0c9e00  shr r5,#0x4
0c9e02  shl r2,#0xc
0c9e04  or r4,r2
0c9e06  mov 0xd110,r4
0c9e0a  mov r5,0xd11a
0c9e0e  mov 0xd10a,r5
0c9e12  mov r2,0xd108
0c9e16  mov 0xd11a,r2
0c9e1a  mov r12,#0x70e0
0c9e1e  mov r13,#0x72
0c9e22  mov r14,r4
0c9e24  calls 0x09888e
0c9e28  mov r9,r4
0c9e2a  cmp r9,#0x1fe0
0c9e2e  jmpr cc_UGT,0x0c9e36
0c9e30  mov 0xd108,r9
0c9e34  jmpr cc_UC,0x0c9e44
0c9e36  LAB_0c9e36: mov r4,#0x1fe0
0c9e3a  mov 0xd108,r4
0c9e3e  jmpr cc_UC,0x0c9e44
0c9e40  LAB_0c9e40: calls 0x0cb5a6
0c9e44  LAB_0c9e44: mov r6,[r0+]
0c9e46  mov r7,[r0+]
0c9e48  mov r8,[r0+]
0c9e4a  mov r9,[r0+]
0c9e4c  rets
*/
