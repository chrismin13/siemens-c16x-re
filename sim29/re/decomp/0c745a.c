// lam_htr2_duty_calc @ 0c745a  (176 bytes)

/* WARNING: Removing unreachable block (ram,0x0c74e6) */
/* Computes downstream O2 heater 2 PWM duty 0xCF54 with V_eff^2/v_ubatt^2 compensation -> writes
   v_lam_htr2_duty (0xF7C2) */

int lam_htr2_duty_calc(void)

{
  byte bVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  
  v_lam_bank_ptr = 0xce28;
  if (DAT_0f0f52 == 0) {
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 300U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar2 + 0x134U & 0x3fff) + 0xf0000);
  }
  else {
    uVar5 = lib_add_u16_s16_sat_u16(DAT_0f0f56,(short)DAT_0f20f3);
    uVar7 = lib_mul_u32_u16_sat(uVar5 << 8,uVar5 >> 8,uVar5);
    bVar1 = v_ubatt;
    bVar3 = v_ubatt;
    uVar6 = lib_div_u32_u16_rnd_sat
                      ((short)uVar7,(short)((uint)uVar7 >> 0x10),(ushort)bVar1 * (ushort)bVar3);
    uVar6 = lib_mul_u16_u8_shr7_sat(uVar6,DAT_0f1a0c);
    uVar4 = lib_clamp_u16(uVar6,5,0xfb);
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 300U & 0x3fff) + 0xf0000) = uVar4;
  }
  bVar1 = v_lam_htr2_pct;
  v_lam_htr2_duty = (short)((uint)bVar1 * 12000000 >> 0x10);
  return (uint)bVar1 * 12000000;
}


/* ---- disassembly ----
0c745a  mov [-r0],r9
0c745c  mov [-r0],r8
0c745e  mov [-r0],r7
0c7460  mov [-r0],r6
0c7462  movb RL6,#0x0
0c7464  LAB_0c7464: mov r4,#0xce28
0c7468  mov 0xd008,r4
0c746c  mov r5,[r4+#0x12a]
0c7470  cmp r5,#0x0
0c7472  jmpr cc_EQ,0x0c74d6
0c7474  movb RL5,[r4+#0x12e]
0c7478  movbz r12,RL5
0c747a  movbs r13,0x20f3
0c747e  calls 0x0984de
0c7482  mov r9,r4
0c7484  mov r12,r9
0c7486  mov r13,#0x0
0c7488  mov r4,r12
0c748a  shl r12,#0x8
0c748c  shl r13,#0x8
0c748e  shr r4,#0x8
0c7490  or r13,r4
0c7492  mov r14,r9
0c7494  calls 0x098e44
0c7498  mov r7,r4
0c749a  mov r8,r5
0c749c  mov r12,r7
0c749e  mov r13,r8
0c74a0  movbz r14,0xe382
0c74a4  movbz r4,0xe382
0c74a8  mul r14,r4
0c74aa  mov r14,0xfe0e
0c74ae  calls 0x09888e
0c74b2  mov r9,r4
0c74b4  mov r12,r9
0c74b6  movbz r13,0x1a0c
0c74ba  calls 0x098e08
0c74be  mov r9,r4
0c74c0  mov r12,r9
0c74c2  mov r13,#0x5
0c74c4  mov r14,#0xfb
0c74c8  calls 0x098a20
0c74cc  mov r5,0xd008
0c74d0  movb [r5+#0x12c],RL4
0c74d4  jmpr cc_UC,0x0c74e2
0c74d6  LAB_0c74d6: mov r4,0xd008
0c74da  movb RL5,[r4+#0x134]
0c74de  movb [r4+#0x12c],RL5
0c74e2  LAB_0c74e2: addb RL6,#0x1
0c74e4  cmpb RL6,#0x1
0c74e6  jmpr cc_C,0x0c7464
0c74e8  movbz r4,0xcf54
0c74ec  shl r4,#0x8
0c74ee  mov r2,#0xb71b
0c74f2  mulu r4,r2
0c74f4  mov r5,0xfe0c
0c74f8  mov r4,0xfe0e
0c74fc  mov 0xf7c2,0xfe0c
0c7500  mov r6,[r0+]
0c7502  mov r7,[r0+]
0c7504  mov r8,[r0+]
0c7506  mov r9,[r0+]
0c7508  rets
*/
