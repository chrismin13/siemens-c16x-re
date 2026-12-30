// lam_htr1_enable_check @ 0c6c26  (148 bytes)

/* Evaluates upstream O2 heater 1 dewpoint/exhaust-temp/KL15 enable conditions (0xCABA, 0xCA88,
   0xCA8A) for 0c6918 */

ushort lam_htr1_enable_check(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = DAT_00caba;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar4 = DAT_00ca88;
  if (((uVar4 & 0x80) == 0) || (uVar1 == 0)) {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  uVar3 = PSW;
  uVar4 = DAT_00ca8a;
  if ((((uVar4 & 0x80) == 0) && ((uVar3 & 0x40) != 0)) &&
     (uVar3 = v_eng_state_flags, (uVar3 & 0x8000) != 0)) {
    uVar4 = CONCAT11((char)(uVar4 >> 8),PTR_DAT_0f2286._0_1_);
    uVar2 = PSW;
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar2 = v_lam_flags_a;
    uVar3 = PSW;
    uVar1 = v_lam_flags_a;
    v_lam_flags_a = uVar1 & 0x7fff | ((uVar3 & 0x40) >> 6 ^ 1) << 0xf;
    DAT_00e24d = 0;
    uVar1 = v_lam_flags_b;
    v_lam_flags_b = uVar1 & 0xfffe;
  }
  else {
    uVar4 = v_lam_flags_a;
    v_lam_flags_a = uVar4 | 0x8000;
    uVar4 = DAT_00ca8a;
    if ((uVar4 & 0x80) == 0) {
      uVar4 = DAT_00ca88;
      if ((uVar4 & 0x80) == 0) {
        DAT_00e24d = 0;
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 & 0xfffe;
      }
      else if (uVar1 == 0) {
        DAT_00e24d = 0;
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 & 0xfffe;
      }
      else {
        DAT_00e24d = (char)((ushort)DAT_0f1b50 >> 8);
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 | 1;
      }
    }
    else {
      uVar2 = DAT_00cabc;
      DAT_00e24d = (char)((ushort)uVar2 >> 8);
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 | 1;
    }
  }
  return uVar4;
}


/* ---- disassembly ----
0c6c26  mov [-r0],r9
0c6c28  mov r4,0xcaba
0c6c2c  and r4,#0x1
0c6c2e  cmp r4,#0x0
0c6c30  bmovn 0xff10.0x6,0xff10.0x3
0c6c34  bmov r9.0x0,0xff10.0x6
0c6c38  mov r4,0xca88
0c6c3c  jb r4.0x7,0x0c6c42
0c6c40  jmpr cc_UC,0x0c6c48
0c6c42  LAB_0c6c42: jb r9.0x0,0x0c6c4c
0c6c46  jmpr cc_UC,0x0c6c48
0c6c48  LAB_0c6c48: bset 0xff10.0x6
0c6c4a  jmpr cc_UC,0x0c6c4e
0c6c4c  LAB_0c6c4c: bclr 0xff10.0x6
0c6c4e  LAB_0c6c4e: bmov r9.0x2,0xff10.0x6
0c6c52  mov r4,0xca8a
0c6c56  jb r4.0x7,0x0c6c76
0c6c5a  jnb r9.0x2,0x0c6c76
0c6c5e  jnb 0xfd30.0xf,0x0c6c76
0c6c62  movb RL4,0x2286
0c6c66  bmovn 0xff10.0x6,0xff10.0x3
0c6c6a  bmovn 0xfd4a.0xf,0xff10.0x6
0c6c6e  movb 0xe24d,0xff1c
0c6c72  bclr 0xfd4c.0x0
0c6c74  jmpr cc_UC,0x0c6cb6
0c6c76  LAB_0c6c76: bset 0xfd4a.0xf
0c6c78  mov r4,0xca8a
0c6c7c  jnb r4.0x7,0x0c6c8e
0c6c80  mov r5,0xcabc
0c6c84  shr r5,#0x8
0c6c86  movb 0xe24d,RL5
0c6c8a  bset 0xfd4c.0x0
0c6c8c  jmpr cc_UC,0x0c6cb6
0c6c8e  LAB_0c6c8e: mov r4,0xca88
0c6c92  jnb r4.0x7,0x0c6cb0
0c6c96  jnb r9.0x0,0x0c6ca8
0c6c9a  mov r5,0x1b50
0c6c9e  shr r5,#0x8
0c6ca0  movb 0xe24d,RL5
0c6ca4  bset 0xfd4c.0x0
0c6ca6  jmpr cc_UC,0x0c6cb6
0c6ca8  LAB_0c6ca8: movb 0xe24d,0xff1c
0c6cac  bclr 0xfd4c.0x0
0c6cae  jmpr cc_UC,0x0c6cb6
0c6cb0  LAB_0c6cb0: movb 0xe24d,0xff1c
0c6cb4  bclr 0xfd4c.0x0
0c6cb6  LAB_0c6cb6: mov r9,[r0+]
0c6cb8  ret
*/
