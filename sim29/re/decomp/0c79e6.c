// lam_o2_up_switch_eval @ 0c79e6  (276 bytes)

/* 10 ms (0c4a30): evaluates upstream O2 rich/lean switching (0xFDB2.9/.10), counts lean/rich
   half-periods (0xCEAE/0xCEAF), calls 0c7b74 */

void lam_o2_up_switch_eval(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  sVar2 = v_lam_bank_ptr;
  uVar1 = v_lam_cl_flags;
  if (((uVar1 & 1) != 0) || (uVar1 = v_lam_sw_flags, (uVar1 & 0x100) != 0)) {
    uVar1 = v_lam_sw_flags;
    if ((uVar1 & 0x400) != 0) {
      uVar1 = v_lam_sw_flags;
      v_lam_sw_flags = uVar1 & 0xfbff;
      uVar1 = v_lam_sw_flags;
      if ((uVar1 & 0x200) == 0) {
        *(undefined1 *)((uint3)(sVar2 + 0x86U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        *(undefined1 *)((uint3)(sVar2 + 0x87U & 0x3fff) + 0xf0000) = 0;
      }
    }
    uVar1 = v_lam_cl_flags;
    if ((uVar1 & 1) == 0) {
      *(undefined2 *)((uint3)(sVar2 + 0x8aU & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar1 = v_lam_sw_flags;
      if ((uVar1 & 0x200) == 0) {
        uVar1 = sVar2 + 0x86;
        if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
          *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
        }
      }
      else {
        uVar1 = sVar2 + 0x87;
        if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
          *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
        }
      }
    }
    uVar1 = v_lam_sw_flags;
    if ((uVar1 & 0x80) != 0) {
      uVar1 = sVar2 + 0xad;
      bVar3 = DAT_00e253;
      if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < bVar3) {
        *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
      }
      else {
        uVar1 = v_lam_sw_flags;
        v_lam_sw_flags = uVar1 & 0xff7f;
      }
    }
    lam_o2_up_hyst_switch();
    uVar1 = v_lam_flags_a;
    if (((uVar1 & 8) == 0) && (DAT_0f22d1 == '\0')) {
      uVar1 = v_lam_sw_flags;
      if ((uVar1 & 0x80) == 0) {
        uVar1 = v_lam_sw_flags;
        if ((uVar1 & 0x200) == 0) {
          if (*(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000) < DAT_0f2178) {
            uVar1 = v_lam_sw_flags;
            v_lam_sw_flags = uVar1 | 0x200;
            uVar1 = v_lam_sw_flags;
            v_lam_sw_flags = uVar1 | 0x400;
          }
        }
        else if (DAT_0f217e < *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000)) {
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 & 0xfdff;
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 | 0x400;
          uVar1 = sVar2 + 0x8a;
          if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != -1) {
            *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
                 *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + 1;
          }
          *(undefined1 *)((uint3)(sVar2 + 0x88U & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(sVar2 + 0x87U & 0x3fff) + 0xf0000);
        }
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 | 0x1000;
        uVar1 = v_lam_sw_flags;
        if ((uVar1 & 0x400) != 0) {
          uVar1 = v_lam_sw_flags;
          v_lam_sw_flags = uVar1 | 0x80;
          *(undefined1 *)((uint3)(sVar2 + 0xadU & 0x3fff) + 0xf0000) = 0;
        }
      }
      else {
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 & 0xefff;
      }
    }
    else {
      uVar4 = v_lam_sw_flags;
      uVar4 = v_lam_adapt_flags;
      uVar1 = PSW;
      if ((uVar1 & 1) != 0) {
        uVar1 = v_lam_sw_flags;
        v_lam_sw_flags = uVar1 | 0x400;
      }
      uVar4 = v_lam_sw_flags;
      uVar5 = v_lam_adapt_flags;
      uVar1 = v_lam_sw_flags;
      v_lam_sw_flags = uVar1 & 0xfdff | ((uVar5 & 0x2000) >> 0xd) << 9;
      *(undefined2 *)((uint3)(sVar2 + 0x8aU & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar2 + 0xb0U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(sVar2 + 0x88U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar2 + 0xb2U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(sVar2 + 0xadU & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar2 + 0xb3U & 0x3fff) + 0xf0000);
    }
  }
  return;
}


/* ---- disassembly ----
0c79e6  mov [-r0],r9
0c79e8  mov [-r0],r6
0c79ea  mov r9,0xd008
0c79ee  jb 0xfdae.0x0,0x0c79fa
0c79f2  jb 0xfdb2.0x8,0x0c79fa
0c79f6  jmpa cc_UC,0x0c7af4
0c79fa  LAB_0c79fa: jnb 0xfdb2.0xa,0x0c7a12
0c79fe  bclr 0xfdb2.0xa
0c7a00  jnb 0xfdb2.0x9,0x0c7a0c
0c7a04  movb RL4,#0x0
0c7a06  movb [r9+#0x87],RL4
0c7a0a  jmpr cc_UC,0x0c7a12
0c7a0c  LAB_0c7a0c: movb RL4,#0x0
0c7a0e  movb [r9+#0x86],RL4
0c7a12  LAB_0c7a12: jnb 0xfdae.0x0,0x0c7a46
0c7a16  jnb 0xfdb2.0x9,0x0c7a30
0c7a1a  mov r6,r9
0c7a1c  add r6,#0x87
0c7a20  movb RL4,[r6]
0c7a22  cmpb RL4,#0xff
0c7a26  jmpr cc_NC,0x0c7a4c
0c7a28  movb RL4,[r6]
0c7a2a  addb RL4,#0x1
0c7a2c  movb [r6],RL4
0c7a2e  jmpr cc_UC,0x0c7a4c
0c7a30  LAB_0c7a30: mov r6,r9
0c7a32  add r6,#0x86
0c7a36  movb RL4,[r6]
0c7a38  cmpb RL4,#0xff
0c7a3c  jmpr cc_NC,0x0c7a4c
0c7a3e  movb RL4,[r6]
0c7a40  addb RL4,#0x1
0c7a42  movb [r6],RL4
0c7a44  jmpr cc_UC,0x0c7a4c
0c7a46  LAB_0c7a46: mov r4,#0x0
0c7a48  mov [r9+#0x8a],r4
0c7a4c  LAB_0c7a4c: jnb 0xfdb2.0x7,0x0c7a68
0c7a50  mov r6,r9
0c7a52  add r6,#0xad
0c7a56  movb RL4,[r6]
0c7a58  cmpb RL4,0xe253
0c7a5c  jmpr cc_C,0x0c7a62
0c7a5e  bclr 0xfdb2.0x7
0c7a60  jmpr cc_UC,0x0c7a68
0c7a62  LAB_0c7a62: movb RL4,[r6]
0c7a64  addb RL4,#0x1
0c7a66  movb [r6],RL4
0c7a68  LAB_0c7a68: calls 0x0c7b74
0c7a6c  jb 0xfd4a.0x3,0x0c7ace
0c7a70  movb RL4,0x22d1
0c7a74  cmpb RL4,#0x0
0c7a76  jmpr cc_NE,0x0c7ace
0c7a78  jb 0xfdb2.0x7,0x0c7aca
0c7a7c  jnb 0xfdb2.0x9,0x0c7aac
0c7a80  mov r4,[r9+#0x84]
0c7a84  cmp r4,0x217e
0c7a88  jmpr cc_ULE,0x0c7aba
0c7a8a  bclr 0xfdb2.0x9
0c7a8c  bset 0xfdb2.0xa
0c7a8e  mov r6,r9
0c7a90  add r6,#0x8a
0c7a94  mov r4,[r6]
0c7a96  cmp r4,#0xffff
0c7a9a  jmpr cc_NC,0x0c7aa2
0c7a9c  mov r4,[r6]
0c7a9e  add r4,#0x1
0c7aa0  mov [r6],r4
0c7aa2  LAB_0c7aa2: movb RL4,[r9+#0x87]
0c7aa6  movb [r9+#0x88],RL4
0c7aaa  jmpr cc_UC,0x0c7aba
0c7aac  LAB_0c7aac: mov r4,[r9+#0x84]
0c7ab0  cmp r4,0x2178
0c7ab4  jmpr cc_NC,0x0c7aba
0c7ab6  bset 0xfdb2.0x9
0c7ab8  bset 0xfdb2.0xa
0c7aba  LAB_0c7aba: bset 0xfd4c.0xc
0c7abc  jnb 0xfdb2.0xa,0x0c7af4
0c7ac0  bset 0xfdb2.0x7
0c7ac2  movb RL4,#0x0
0c7ac4  movb [r9+#0xad],RL4
0c7ac8  jmpr cc_UC,0x0c7af4
0c7aca  LAB_0c7aca: bclr 0xfd4c.0xc
0c7acc  jmpr cc_UC,0x0c7af4
0c7ace  LAB_0c7ace: bcmp 0xfdb2.0x9,0xfdb6.0xd
0c7ad2  jnb 0xff10.0x0,0x0c7ad8
0c7ad6  bset 0xfdb2.0xa
0c7ad8  LAB_0c7ad8: bmov 0xfdb2.0x9,0xfdb6.0xd
0c7adc  mov r4,[r9+#0xb0]
0c7ae0  mov [r9+#0x8a],r4
0c7ae4  movb RL4,[r9+#0xb2]
0c7ae8  movb [r9+#0x88],RL4
0c7aec  movb RL4,[r9+#0xb3]
0c7af0  movb [r9+#0xad],RL4
0c7af4  LAB_0c7af4: mov r6,[r0+]
0c7af6  mov r9,[r0+]
0c7af8  rets
*/
