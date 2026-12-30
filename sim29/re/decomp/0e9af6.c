// crk_isr_cc24_angle @ 0e9af6  (210 bytes)

/* vec 0x38 CC24IC (bank 0xFB88): 36-1 crank angle resumable state machine; Phase A T7=1 tbl
   0x90A30, Phase B T7=37 tbl 0x90AA2, 72 teeth/cycle */

void crk_isr_cc24_angle(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort extraout_r1;
  ushort extraout_r1_00;
  short sVar5;
  short unaff_r6;
  ushort unaff_r8;
  
  uVar3 = v_crk_sync_flags;
  if ((uVar3 & 0x200) == 0) {
    sVar5 = (*(code *)(ZEXT23(&stack0xfffe) | 0xe0000))();
    uVar3 = v_crk_sync_flags;
    if ((uVar3 & 0x40) == 0) {
      uVar3 = v_crk_sync_flags;
      if ((uVar3 & 0x200) == 0) {
        sVar5 = CC24;
        CC24 = sVar5 + 1;
        uVar3 = T0;
        uVar4 = CC24;
        if (uVar4 <= uVar3) {
          uVar3 = S0EIC;
          S0EIC = uVar3 & 0xff7f | 0x80;
        }
      }
      else {
        uVar3 = v_crk_sync_flags;
        if ((uVar3 & 0x4000) == 0) {
          uVar3 = T78CON;
          T78CON = uVar3 & 0xffbf;
          v_crk_tooth_per = unaff_r6;
          v_crk_tooth_per_sh = unaff_r6;
          uVar2 = CC15;
          v_crk_prev_stamp = uVar2;
          sVar1 = v_crk_prev_stamp;
          v_crk_prev_stamp = sVar1 - unaff_r6;
          uVar2 = CC15;
          DAT_00f994 = uVar2;
          sVar1 = DAT_00f994;
          DAT_00f994 = sVar1 - sVar5;
          CC24 = DAT_0f0a30;
          uVar3 = v_crk_sync_flags;
          if ((uVar3 & 0x8000) != 0) {
            __atomic(1);
            uVar3 = CC15IC;
            CC15IC = uVar3 & 0xff8c | 0xff;
          }
          T0 = 1;
          uVar2 = T7;
          T0 = uVar2;
          uVar3 = T01CON;
          T01CON = uVar3 | 0x40;
          uVar3 = T78CON;
          T78CON = uVar3 | 0x40;
        }
        else {
          uVar3 = T78CON;
          T78CON = uVar3 & 0xffbf;
          v_crk_tooth_per = unaff_r6;
          v_crk_tooth_per_sh = unaff_r6;
          uVar2 = CC15;
          v_crk_prev_stamp = uVar2;
          sVar1 = v_crk_prev_stamp;
          v_crk_prev_stamp = sVar1 - unaff_r6;
          uVar2 = CC15;
          DAT_00f994 = uVar2;
          sVar1 = DAT_00f994;
          DAT_00f994 = sVar1 - sVar5;
          CC24 = DAT_0f0aa2;
          uVar3 = v_crk_sync_flags;
          if ((uVar3 & 0x8000) != 0) {
            __atomic(1);
            uVar3 = CC15IC;
            CC15IC = uVar3 & 0xff8c | 0xff;
          }
          T0 = 0x25;
          uVar2 = T7;
          T0 = uVar2;
          uVar3 = T01CON;
          T01CON = uVar3 | 0x40;
          uVar3 = T78CON;
          T78CON = uVar3 | 0x40;
        }
      }
      (*(code *)((uint3)extraout_r1 | 0xe0000))();
    }
    else {
      uVar3 = v_crk_sync_flags;
      v_crk_sync_flags = uVar3 & 0xffbf;
    }
    uVar3 = v_crk_sync_flags;
    if ((uVar3 & 0x20) != 0) {
      uVar3 = v_crk_sync_flags;
      v_crk_sync_flags = uVar3 & 0xffdf;
    }
  }
  else {
    (*(code *)(ZEXT23(&stack0xfffe) | 0xe0000))();
    (*(code *)((uint3)extraout_r1_00 | 0xe0000))();
    CC24 = *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0xf0000);
    uVar3 = T0;
    uVar4 = CC24;
    if (uVar4 <= uVar3) {
      uVar3 = S0EIC;
      S0EIC = uVar3 & 0xff7f | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0e9af6  scxt 0xfe10,#0xfb88
0e9afa  jb 0xfdd4.0x9,0x0e9ba8
0e9afe  calli cc_UC,[r0]
0e9b00  jbc 0xfdd4.0x6,0x0e9b9c
0e9b04  jb 0xfdd4.0x9,0x0e9b1c
0e9b08  sub 0xfe70,0xff1e
0e9b0c  extr #0x1
0e9b0e  cmp 0xfe50,0xfe70
0e9b12  jmpr cc_C,0x0e9b1a
0e9b14  extr #0x1
0e9b16  bfldl 0xff70,#0x80,#0x80
0e9b1a  LAB_0e9b1a: jmpr cc_UC,0x0e9b9a
0e9b1c  LAB_0e9b1c: jb 0xfdd4.0xe,0x0e9b5e
0e9b20  bclr 0xff20.0x6
0e9b22  mov 0xf982,r6
0e9b26  mov 0xf984,r6
0e9b2a  mov 0xd508,0xfe9e
0e9b2e  sub 0xd508,r6
0e9b32  mov 0xf994,0xfe9e
0e9b36  sub 0xf994,r4
0e9b3a  mov r8,#0x4a30
0e9b3e  mov r2,[r8+]
0e9b40  mov 0xfe70,r2
0e9b44  jnb 0xfdd4.0xf,0x0e9b4e
0e9b48  atomic #0x1
0e9b4a  bfldl 0xff96,#0x73,#0xff
0e9b4e  LAB_0e9b4e: extr #0x1
0e9b50  mov 0xfe50,#0x1
0e9b54  mov 0xfe50,0xf050
0e9b58  bset 0xff50.0x6
0e9b5a  bset 0xff20.0x6
0e9b5c  jmpr cc_UC,0x0e9b9a
0e9b5e  LAB_0e9b5e: bclr 0xff20.0x6
0e9b60  mov 0xf982,r6
0e9b64  mov 0xf984,r6
0e9b68  mov 0xd508,0xfe9e
0e9b6c  sub 0xd508,r6
0e9b70  mov 0xf994,0xfe9e
0e9b74  sub 0xf994,r4
0e9b78  mov r8,#0x4aa2
0e9b7c  mov r2,[r8+]
0e9b7e  mov 0xfe70,r2
0e9b82  jnb 0xfdd4.0xf,0x0e9b8c
0e9b86  atomic #0x1
0e9b88  bfldl 0xff96,#0x73,#0xff
0e9b8c  LAB_0e9b8c: extr #0x1
0e9b8e  mov 0xfe50,#0x25
0e9b92  mov 0xfe50,0xf050
0e9b96  bset 0xff50.0x6
0e9b98  bset 0xff20.0x6
0e9b9a  LAB_0e9b9a: calli cc_UC,[r1]
0e9b9c  LAB_0e9b9c: jnb 0xfdd4.0x5,0x0e9ba6
0e9ba0  mov r0,[r8+]
0e9ba2  mov r1,[r8+]
0e9ba4  bclr 0xfdd4.0x5
0e9ba6  LAB_0e9ba6: jmpr cc_UC,0x0e9bc4
0e9ba8  LAB_0e9ba8: calli cc_UC,[r0]
0e9baa  calli cc_UC,[r1]
0e9bac  mov r2,[r8+]
0e9bae  mov 0xfe70,r2
0e9bb2  mov r0,[r8+]
0e9bb4  mov r1,[r8+]
0e9bb6  extr #0x1
0e9bb8  cmp 0xfe50,0xfe70
0e9bbc  jmpr cc_C,0x0e9bc4
0e9bbe  extr #0x1
0e9bc0  bfldl 0xff70,#0x80,#0x80
0e9bc4  LAB_0e9bc4: pop 0xfe10
0e9bc6  reti
*/
