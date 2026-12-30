// lam_htr2_enable_check @ 0c7078  (152 bytes)

/* Evaluates downstream O2 heater 2 dewpoint/enable flags (0xCABA.1, 0xCA88, 0xCA8C, 0xF2284) */

ushort lam_htr2_enable_check(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00caba;
  uVar4 = uVar4 & 2;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar3 = DAT_00fdaa;
  if ((uVar3 & 0x1000) != 0) {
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
    uVar4 = DAT_00ca8c;
    if ((((uVar4 & 0x80) == 0) && ((uVar3 & 0x40) != 0)) &&
       (uVar3 = v_eng_state_flags, (uVar3 & 0x8000) != 0)) {
      uVar4 = CONCAT11((char)(uVar4 >> 8),DAT_0f2284);
      uVar2 = PSW;
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar2 = v_lam_flags_b;
      uVar3 = PSW;
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 & 0xffdf | ((uVar3 & 0x40) >> 6 ^ 1) << 5;
      DAT_00cf5c = 0;
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 & 0xffef;
    }
    else {
      uVar4 = v_lam_flags_b;
      v_lam_flags_b = uVar4 | 0x20;
      uVar4 = DAT_00ca8c;
      if ((uVar4 & 0x80) == 0) {
        uVar4 = DAT_00ca88;
        if ((uVar4 & 0x80) == 0) {
          DAT_00cf5c = 0;
          uVar1 = v_lam_flags_b;
          v_lam_flags_b = uVar1 & 0xffef;
        }
        else if (uVar1 == 0) {
          DAT_00cf5c = 0;
          uVar1 = v_lam_flags_b;
          v_lam_flags_b = uVar1 & 0xffef;
        }
        else {
          DAT_00cf5c = (char)((ushort)DAT_0f1b4e >> 8);
          uVar1 = v_lam_flags_b;
          v_lam_flags_b = uVar1 | 0x10;
        }
      }
      else {
        uVar2 = DAT_00cabe;
        DAT_00cf5c = (char)((ushort)uVar2 >> 8);
        uVar1 = v_lam_flags_b;
        v_lam_flags_b = uVar1 | 0x10;
      }
    }
  }
  return uVar4;
}


/* ---- disassembly ----
0c7078  mov [-r0],r9
0c707a  mov r4,0xcaba
0c707e  and r4,#0x2
0c7080  cmp r4,#0x0
0c7082  bmovn 0xff10.0x6,0xff10.0x3
0c7086  bmov r9.0x0,0xff10.0x6
0c708a  jnb 0xfdaa.0xc,0x0c710c
0c708e  mov r4,0xca88
0c7092  jb r4.0x7,0x0c7098
0c7096  jmpr cc_UC,0x0c709e
0c7098  LAB_0c7098: jb r9.0x0,0x0c70a2
0c709c  jmpr cc_UC,0x0c709e
0c709e  LAB_0c709e: bset 0xff10.0x6
0c70a0  jmpr cc_UC,0x0c70a4
0c70a2  LAB_0c70a2: bclr 0xff10.0x6
0c70a4  LAB_0c70a4: bmov r9.0x2,0xff10.0x6
0c70a8  mov r4,0xca8c
0c70ac  jb r4.0x7,0x0c70cc
0c70b0  jnb r9.0x2,0x0c70cc
0c70b4  jnb 0xfd30.0xf,0x0c70cc
0c70b8  movb RL4,0x2284
0c70bc  bmovn 0xff10.0x6,0xff10.0x3
0c70c0  bmovn 0xfd4c.0x5,0xff10.0x6
0c70c4  movb 0xcf5c,0xff1c
0c70c8  bclr 0xfd4c.0x4
0c70ca  jmpr cc_UC,0x0c710c
0c70cc  LAB_0c70cc: bset 0xfd4c.0x5
0c70ce  mov r4,0xca8c
0c70d2  jnb r4.0x7,0x0c70e4
0c70d6  mov r5,0xcabe
0c70da  shr r5,#0x8
0c70dc  movb 0xcf5c,RL5
0c70e0  bset 0xfd4c.0x4
0c70e2  jmpr cc_UC,0x0c710c
0c70e4  LAB_0c70e4: mov r4,0xca88
0c70e8  jnb r4.0x7,0x0c7106
0c70ec  jnb r9.0x0,0x0c70fe
0c70f0  mov r5,0x1b4e
0c70f4  shr r5,#0x8
0c70f6  movb 0xcf5c,RL5
0c70fa  bset 0xfd4c.0x4
0c70fc  jmpr cc_UC,0x0c710c
0c70fe  LAB_0c70fe: movb 0xcf5c,0xff1c
0c7102  bclr 0xfd4c.0x4
0c7104  jmpr cc_UC,0x0c710c
0c7106  LAB_0c7106: movb 0xcf5c,0xff1c
0c710a  bclr 0xfd4c.0x4
0c710c  LAB_0c710c: mov r9,[r0+]
0c710e  rets
*/
