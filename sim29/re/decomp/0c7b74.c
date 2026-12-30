// lam_o2_up_hyst_switch @ 0c7b74  (170 bytes)

/* Optional airflow-delayed rich/lean hysteresis switch (0xFDB6.12/.14, delay curves
   0x9343A/0x93442, gated by 0xF22D1) */

void lam_o2_up_hyst_switch(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  sVar2 = v_lam_bank_ptr;
  uVar1 = v_lam_flags_a;
  if (((uVar1 & 8) == 0) && (DAT_0f22d1 != '\0')) {
    uVar1 = v_lam_adapt_flags;
    uVar4 = v_lam_adapt_flags;
    v_lam_adapt_flags = uVar4 & 0xbfff | ((uVar1 & 0x1000) >> 0xc) << 0xe;
    if (*(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000) < DAT_0f217e) {
      if (*(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000) < DAT_0f2178) {
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 & 0xefff;
        uVar1 = v_lam_adapt_flags;
        if ((uVar1 & 0x4000) != 0) {
          uVar3 = DAT_00d0dc;
          uVar5 = lib_map1d_u8_x16(0x7442,uVar3);
          *(undefined1 *)((uint3)(sVar2 + 0xaeU & 0x3fff) + 0xf0000) = uVar5;
        }
      }
    }
    else {
      uVar1 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar1 | 0x1000;
      uVar1 = v_lam_adapt_flags;
      if ((uVar1 & 0x4000) == 0) {
        uVar3 = DAT_00d0dc;
        uVar5 = lib_map1d_u8_x16(0x743a,uVar3);
        *(undefined1 *)((uint3)(sVar2 + 0xaeU & 0x3fff) + 0xf0000) = uVar5;
      }
    }
    uVar1 = sVar2 + 0xae;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == '\0') {
      uVar1 = v_lam_adapt_flags;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 | 0x2000;
        *(undefined1 *)((uint3)(sVar2 + 0xb3U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        uVar1 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar1 & 0xdfff;
        *(short *)((uint3)(sVar2 + 0xb0U & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(sVar2 + 0xb0U & 0x3fff) + 0xf0000) + 1;
        *(undefined1 *)((uint3)(sVar2 + 0xb2U & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(sVar2 + 0x87U & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(sVar2 + 0xb3U & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + -1;
    }
  }
  else {
    uVar1 = v_lam_adapt_flags;
    v_lam_adapt_flags = uVar1 & 0xefff;
    *(undefined1 *)((uint3)(sVar2 + 0xaeU & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c7b74  mov [-r0],r9
0c7b76  mov [-r0],r6
0c7b78  mov r9,0xd008
0c7b7c  jb 0xfd4a.0x3,0x0c7c10
0c7b80  movb RL4,0x22d1
0c7b84  cmpb RL4,#0x0
0c7b86  jmpr cc_EQ,0x0c7c10
0c7b88  bmov 0xfdb6.0xe,0xfdb6.0xc
0c7b8c  mov r6,r9
0c7b8e  add r6,#0x84
0c7b92  mov r4,[r6]
0c7b94  cmp r4,0x217e
0c7b98  jmpr cc_C,0x0c7bb2
0c7b9a  bset 0xfdb6.0xc
0c7b9c  jb 0xfdb6.0xe,0x0c7bd0
0c7ba0  mov r12,#0x743a
0c7ba4  mov r13,0xd0dc
0c7ba8  calls 0x098116
0c7bac  movb [r9+#0xae],RL4
0c7bb0  jmpr cc_UC,0x0c7bd0
0c7bb2  LAB_0c7bb2: mov r4,[r6]
0c7bb4  cmp r4,0x2178
0c7bb8  jmpr cc_NC,0x0c7bd0
0c7bba  bclr 0xfdb6.0xc
0c7bbc  jnb 0xfdb6.0xe,0x0c7bd0
0c7bc0  mov r12,#0x7442
0c7bc4  mov r13,0xd0dc
0c7bc8  calls 0x098116
0c7bcc  movb [r9+#0xae],RL4
0c7bd0  LAB_0c7bd0: mov r6,r9
0c7bd2  add r6,#0xae
0c7bd6  movb RL4,[r6]
0c7bd8  cmpb RL4,#0x0
0c7bda  jmpr cc_ULE,0x0c7be4
0c7bdc  movb RL4,[r6]
0c7bde  subb RL4,#0x1
0c7be0  movb [r6],RL4
0c7be2  jmpr cc_UC,0x0c7c18
0c7be4  LAB_0c7be4: jnb 0xfdb6.0xc,0x0c7c06
0c7be8  bclr 0xfdb6.0xd
0c7bea  mov r4,r9
0c7bec  add r4,#0xb0
0c7bf0  mov r5,[r4]
0c7bf2  add r5,#0x1
0c7bf4  mov [r4],r5
0c7bf6  movb RL4,[r9+#0x87]
0c7bfa  movb [r9+#0xb2],RL4
0c7bfe  movb RL4,#0x0
0c7c00  movb [r9+#0xb3],RL4
0c7c04  jmpr cc_UC,0x0c7c18
0c7c06  LAB_0c7c06: bset 0xfdb6.0xd
0c7c08  movb RL4,#0x0
0c7c0a  movb [r9+#0xb3],RL4
0c7c0e  jmpr cc_UC,0x0c7c18
0c7c10  LAB_0c7c10: bclr 0xfdb6.0xc
0c7c12  movb RL4,#0x0
0c7c14  movb [r9+#0xae],RL4
0c7c18  LAB_0c7c18: mov r6,[r0+]
0c7c1a  mov r9,[r0+]
0c7c1c  rets
*/
