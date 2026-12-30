// lam_o2_diag_arb_100ms @ 0c638c  (194 bytes)

/* 100 ms (0d2992): time-multiplexes upstream (0xFD4A.8, 0xE24A=1) vs downstream (0xFD4A.9,
   0xE24A=4) O2 response diagnostics when 0xF229F!=0 */

void lam_o2_diag_arb_100ms(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  char cVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = v_eng_state_flags;
  if ((uVar6 & 0x100) != 0) {
    return;
  }
  uVar6 = v_lam_flags_a;
  if ((uVar6 & 0x400) == 0) goto LAB_0c6448;
  if (DAT_0f229f == '\0') {
    DAT_00e24a = 0xf;
    uVar6 = v_lam_flags_a;
    v_lam_flags_a = uVar6 & 0xfeff;
    uVar6 = v_lam_flags_a;
    v_lam_flags_a = uVar6 & 0xfdff;
    goto LAB_0c6448;
  }
  cVar4 = DAT_00e24b;
  if (cVar4 != '\0') {
    DAT_00e24b = cVar4 + -1;
  }
  cVar4 = DAT_00e24a;
  if (cVar4 == '\x01') {
    cVar4 = DAT_00e24b;
    if (cVar4 != '\0') {
      sVar1 = DAT_00cf10;
      sVar3 = DAT_00d038;
      if (sVar1 == sVar3) goto LAB_0c641c;
    }
    DAT_00e24b = DAT_0f1ee4;
    DAT_00e24a = 4;
    uVar2 = DAT_00cf32;
    DAT_00d038 = uVar2;
  }
  else if (cVar4 != '\x02') {
    if (cVar4 == '\x04') {
      cVar4 = DAT_00e24b;
      if (cVar4 != '\0') {
        sVar1 = DAT_00cf32;
        sVar3 = DAT_00d038;
        if (sVar1 == sVar3) goto LAB_0c641c;
      }
      DAT_00e24b = DAT_0f1ee4;
      DAT_00e24a = 1;
      uVar2 = DAT_00cf10;
      DAT_00d038 = uVar2;
    }
    else if (cVar4 != '\b') {
      DAT_00e24a = 1;
    }
  }
LAB_0c641c:
  uVar5 = DAT_00e24a;
  uVar2 = PSW;
  uVar6 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_lam_flags_a;
  uVar7 = PSW;
  uVar6 = v_lam_flags_a;
  v_lam_flags_a = uVar6 & 0xfeff | ((uVar7 & 0x40) >> 6 ^ 1) << 8;
  uVar5 = DAT_00e24a;
  uVar2 = PSW;
  uVar6 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_lam_flags_a;
  uVar7 = PSW;
  uVar6 = v_lam_flags_a;
  v_lam_flags_a = uVar6 & 0xfdff | ((uVar7 & 0x40) >> 6 ^ 1) << 9;
LAB_0c6448:
  uVar6 = v_lam_flags_a;
  uVar7 = v_lam_flags_a;
  v_lam_flags_a = uVar7 & 0xfbff | ((uVar6 & 0x400) >> 10 ^ 1) << 10;
  return;
}


/* ---- disassembly ----
0c638c  jb 0xfd30.0x8,0x0c644c
0c6390  jnb 0xfd4a.0xa,0x0c6448
0c6394  movb RL4,0x229f
0c6398  cmpb RL4,#0x0
0c639a  jmpr cc_EQ,0x0c643e
0c639c  movb RL5,0xe24b
0c63a0  cmpb RL5,#0x0
0c63a2  jmpr cc_ULE,0x0c63aa
0c63a4  subb RL5,#0x1
0c63a6  movb 0xe24b,RL5
0c63aa  LAB_0c63aa: movb RL4,0xe24a
0c63ae  cmpb RL4,#0x1
0c63b0  jmpr cc_EQ,0x0c63c2
0c63b2  cmpb RL4,#0x2
0c63b4  jmpr cc_EQ,0x0c641c
0c63b6  cmpb RL4,#0x4
0c63b8  jmpr cc_EQ,0x0c63ec
0c63ba  cmpb RL4,#0x8
0c63be  jmpr cc_EQ,0x0c641c
0c63c0  jmpr cc_UC,0x0c6416
0c63c2  LAB_0c63c2: movb RL4,0xe24b
0c63c6  cmpb RL4,#0x0
0c63c8  jmpr cc_EQ,0x0c63d4
0c63ca  mov r4,0xcf10
0c63ce  cmp r4,0xd038
0c63d2  jmpr cc_EQ,0x0c641c
0c63d4  LAB_0c63d4: movb RL4,0x1ee4
0c63d8  movb 0xe24b,RL4
0c63dc  movb RL5,#0x4
0c63de  movb 0xe24a,RL5
0c63e2  mov r4,0xcf32
0c63e6  mov 0xd038,r4
0c63ea  jmpr cc_UC,0x0c641c
0c63ec  LAB_0c63ec: movb RL4,0xe24b
0c63f0  cmpb RL4,#0x0
0c63f2  jmpr cc_EQ,0x0c63fe
0c63f4  mov r4,0xcf32
0c63f8  cmp r4,0xd038
0c63fc  jmpr cc_EQ,0x0c641c
0c63fe  LAB_0c63fe: movb RL4,0x1ee4
0c6402  movb 0xe24b,RL4
0c6406  movb RL5,#0x1
0c6408  movb 0xe24a,RL5
0c640c  mov r4,0xcf10
0c6410  mov 0xd038,r4
0c6414  jmpr cc_UC,0x0c641c
0c6416  LAB_0c6416: movb RL4,#0x1
0c6418  movb 0xe24a,RL4
0c641c  LAB_0c641c: movb RL4,0xe24a
0c6420  andb RL4,#0x1
0c6422  cmpb RL4,#0x0
0c6424  bmovn 0xff10.0x6,0xff10.0x3
0c6428  bmovn 0xfd4a.0x8,0xff10.0x6
0c642c  movb RL4,0xe24a
0c6430  andb RL4,#0x4
0c6432  cmpb RL4,#0x0
0c6434  bmovn 0xff10.0x6,0xff10.0x3
0c6438  bmovn 0xfd4a.0x9,0xff10.0x6
0c643c  jmpr cc_UC,0x0c6448
0c643e  LAB_0c643e: movb RL4,#0xf
0c6440  movb 0xe24a,RL4
0c6444  bclr 0xfd4a.0x8
0c6446  bclr 0xfd4a.0x9
0c6448  LAB_0c6448: bxor 0xfd4a.0xa,0xfd1e.0x0
0c644c  LAB_0c644c: rets
*/
