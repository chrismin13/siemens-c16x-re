// knk_gain_err_calc_ch2 @ 0c2dc4  (174 bytes)

/* Compute sensor-2 knock reference gain error v_knk_gain_adapt_err (0xCDF8) vs target 0xF1AA2
   outside deadband 0xF1AAE under steady RPM/load/ECT window */

void knk_gain_err_calc_ch2(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  v_knk_gain_adapt_err = 0;
  uVar4 = v_thr_misf_flags;
  if (((((((uVar4 & 0x2000) == 0) && (uVar4 = v_knk_flags_a, (uVar4 & 0x80) == 0)) &&
        (bVar2 = v_rpm_u8, bVar2 <= DAT_0f1aa9)) &&
       ((DAT_0f1aaa <= bVar2 && (bVar2 = v_air_load_u8, DAT_0f1aa8 < bVar2)))) &&
      ((uVar4 = v_knk_rpm_grad_filt, uVar4 < DAT_0f1aa6 &&
       ((bVar2 = v_ect, DAT_0f1aab <= bVar2 && (cVar1 = DAT_00e225, cVar1 == '\0')))))) &&
     (uVar4 = v_knk_flags_b, (uVar4 & 1) != 0)) {
    uVar4 = v_knk_flags_a;
    v_knk_flags_a = uVar4 | 0x4000;
    uVar4 = v_knk_cyl_idx + 0xe20d;
    if (*(char *)((uint3)(uVar4 & 0x3fff) + 0xf0000) != '\0') {
      *(char *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar4 & 0x3fff) + 0xf0000) + -1;
    }
    if (*(char *)((uint3)(uVar4 & 0x3fff) + 0xf0000) == '\0') {
      *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = DAT_0f1aa5;
      uVar3 = lib_sub_u16_sat_s16((&v_knk_noise_floor)[v_knk_cyl_idx],DAT_0f1aa2);
      uVar4 = uVar3;
      if ((short)uVar3 < 0) {
        uVar4 = -uVar3;
      }
      if (DAT_0f1aae < uVar4) {
        v_knk_gain_adapt_err = uVar3;
      }
    }
  }
  else {
    uVar4 = v_knk_flags_a;
    v_knk_flags_a = uVar4 & 0xbfff;
    (&UNK_00e20d)[v_knk_cyl_idx] = DAT_0f1aa5;
  }
  return;
}


/* ---- disassembly ----
0c2dc4  mov [-r0],r9
0c2dc6  mov [-r0],r6
0c2dc8  mov 0xcdf8,0xff1c
0c2dcc  jb 0xfd0e.0xd,0x0c2e5e
0c2dd0  jb 0xfd46.0x7,0x0c2e5e
0c2dd4  movb RL4,0xe2c0
0c2dd8  cmpb RL4,0x1aa9
0c2ddc  jmpr cc_UGT,0x0c2e5e
0c2dde  cmpb RL4,0x1aaa
0c2de2  jmpr cc_C,0x0c2e5e
0c2de4  movb RL5,0xe254
0c2de8  cmpb RL5,0x1aa8
0c2dec  jmpr cc_ULE,0x0c2e5e
0c2dee  mov r4,0xcdfa
0c2df2  cmp r4,0x1aa6
0c2df6  jmpr cc_NC,0x0c2e5e
0c2df8  movb RL4,0xe30e
0c2dfc  cmpb RL4,0x1aab
0c2e00  jmpr cc_C,0x0c2e5e
0c2e02  movb RL3,0xe225
0c2e06  cmpb RL3,#0x0
0c2e08  jmpr cc_NE,0x0c2e5e
0c2e0a  jnb 0xfd48.0x0,0x0c2e5e
0c2e0e  bset 0xfd46.0xe
0c2e10  mov r6,#0xe20d
0c2e14  movbz r4,0xf429
0c2e18  add r6,r4
0c2e1a  movb RL4,[r6]
0c2e1c  cmpb RL4,#0x0
0c2e1e  jmpr cc_EQ,0x0c2e26
0c2e20  movb RL4,[r6]
0c2e22  subb RL4,#0x1
0c2e24  movb [r6],RL4
0c2e26  LAB_0c2e26: movb RL4,[r6]
0c2e28  cmpb RL4,#0x0
0c2e2a  jmpr cc_NE,0x0c2e6c
0c2e2c  movb [r6],0x1aa5
0c2e30  movbz r4,0xf429
0c2e34  shl r4,#0x1
0c2e36  mov r12,[r4+#0xce04]
0c2e3a  mov r13,0x1aa2
0c2e3e  calls 0x098ffa
0c2e42  mov r9,r4
0c2e44  cmp r9,#0x0
0c2e46  jmpr cc_SGE,0x0c2e50
0c2e48  jmpr cc_UC,0x0c2e4a
0c2e4a  LAB_0c2e4a: mov r4,r9
0c2e4c  neg r4
0c2e4e  jmpr cc_UC,0x0c2e52
0c2e50  LAB_0c2e50: mov r4,r9
0c2e52  LAB_0c2e52: cmp r4,0x1aae
0c2e56  jmpr cc_ULE,0x0c2e6c
0c2e58  mov 0xcdf8,r9
0c2e5c  jmpr cc_UC,0x0c2e6c
0c2e5e  LAB_0c2e5e: bclr 0xfd46.0xe
0c2e60  movb RL4,0x1aa5
0c2e64  movbz r5,0xf429
0c2e68  movb [r5+#0xe20d],RL4
0c2e6c  LAB_0c2e6c: mov r6,[r0+]
0c2e6e  mov r9,[r0+]
0c2e70  ret
*/
