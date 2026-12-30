// ign_coil_dtc_init @ 0b407a  (142 bytes)

/* Cold init (0dd90c): load coil diag thresholds 0xF88E..94 from 0xF1F90/92/1928/192A and sync
   confirmed coil DTC flags into 0xFDF6.3..8 */

void ign_coil_dtc_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00f88e = DAT_0f1f90;
  DAT_00f890 = DAT_0f1f92;
  DAT_00f892 = DAT_0f1928;
  DAT_00f894 = DAT_0f192a;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_ign_coil_fault_flags;
  uVar3 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_ign_coil_fault_flags;
  uVar3 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
  uVar2 = v_ign_coil_fault_flags;
  if (((uVar2 & 8) == 0) && (uVar2 = v_ign_coil_fault_flags, (uVar2 & 0x10) == 0)) {
    uVar2 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar2 & 0xffdf;
  }
  else {
    uVar2 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar2 | 0x20;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_ign_coil_fault_flags;
  uVar3 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0xffbf | uVar3 & 0x40;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_ign_coil_fault_flags;
  uVar3 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  uVar2 = v_ign_coil_fault_flags;
  if (((uVar2 & 0x40) == 0) && (uVar2 = v_ign_coil_fault_flags, (uVar2 & 0x80) == 0)) {
    uVar2 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar2 & 0xfeff;
    return;
  }
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 | 0x100;
  return;
}


/* ---- disassembly ----
0b407a  mov r4,0x1f90
0b407e  mov 0xf88e,r4
0b4082  mov r5,0x1f92
0b4086  mov 0xf890,r5
0b408a  mov r2,0x1928
0b408e  mov 0xf892,r2
0b4092  mov r3,0x192a
0b4096  mov 0xf894,r3
0b409a  mov r1,0x66d2
0b409e  mov r2,[r1]
0b40a0  shr r2,#0x8
0b40a2  and r2,#0x1
0b40a4  cmp r2,#0x0
0b40a6  bmovn 0xff10.0x6,0xff10.0x3
0b40aa  bmov 0xfdf6.0x3,0xff10.0x6
0b40ae  mov r2,0x66e6
0b40b2  mov r3,[r2]
0b40b4  shr r3,#0x8
0b40b6  and r3,#0x1
0b40b8  cmp r3,#0x0
0b40ba  bmovn 0xff10.0x6,0xff10.0x3
0b40be  bmov 0xfdf6.0x4,0xff10.0x6
0b40c2  jb 0xfdf6.0x3,0x0b40ca
0b40c6  jnb 0xfdf6.0x4,0x0b40ce
0b40ca  LAB_0b40ca: bset 0xfdf6.0x5
0b40cc  jmpr cc_UC,0x0b40d0
0b40ce  LAB_0b40ce: bclr 0xfdf6.0x5
0b40d0  LAB_0b40d0: mov r4,0x66dc
0b40d4  mov r5,[r4]
0b40d6  shr r5,#0x8
0b40d8  and r5,#0x1
0b40da  cmp r5,#0x0
0b40dc  bmovn 0xff10.0x6,0xff10.0x3
0b40e0  bmov 0xfdf6.0x6,0xff10.0x6
0b40e4  mov r5,0x66f0
0b40e8  mov r2,[r5]
0b40ea  shr r2,#0x8
0b40ec  and r2,#0x1
0b40ee  cmp r2,#0x0
0b40f0  bmovn 0xff10.0x6,0xff10.0x3
0b40f4  bmov 0xfdf6.0x7,0xff10.0x6
0b40f8  jb 0xfdf6.0x6,0x0b4100
0b40fc  jnb 0xfdf6.0x7,0x0b4104
0b4100  LAB_0b4100: bset 0xfdf6.0x8
0b4102  rets
0b4104  LAB_0b4104: bclr 0xfdf6.0x8
0b4106  rets
*/
