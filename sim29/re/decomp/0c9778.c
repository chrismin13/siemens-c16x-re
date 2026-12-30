// air_maf_diag_kl15_init @ 0c9778  (122 bytes)

/* KL15-on (0ddb62): refreshes MAF diagnostic fault flags 0xFD50.0..5 from DTC status table */

void air_maf_diag_kl15_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_air_maf_fault_flags;
  uVar3 = PSW;
  uVar2 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar2 & 0xffdf | ((uVar3 & 0x40) >> 6) << 5;
  return;
}


/* ---- disassembly ----
0c9778  mov r4,0x6628
0c977c  mov r5,[r4]
0c977e  shr r5,#0x8
0c9780  and r5,#0x1
0c9782  cmp r5,#0x0
0c9784  bmovn 0xff10.0x6,0xff10.0x3
0c9788  bmov 0xfd50.0x0,0xff10.0x6
0c978c  mov r5,0x6632
0c9790  mov r2,[r5]
0c9792  shr r2,#0x8
0c9794  and r2,#0x1
0c9796  cmp r2,#0x0
0c9798  bmovn 0xff10.0x6,0xff10.0x3
0c979c  bmov 0xfd50.0x1,0xff10.0x6
0c97a0  mov r2,0x663c
0c97a4  mov r3,[r2]
0c97a6  shr r3,#0x8
0c97a8  and r3,#0x1
0c97aa  cmp r3,#0x0
0c97ac  bmovn 0xff10.0x6,0xff10.0x3
0c97b0  bmov 0xfd50.0x2,0xff10.0x6
0c97b4  mov r3,0x6646
0c97b8  mov r1,[r3]
0c97ba  shr r1,#0x8
0c97bc  and r1,#0x1
0c97be  cmp r1,#0x0
0c97c0  bmovn 0xff10.0x6,0xff10.0x3
0c97c4  bmov 0xfd50.0x3,0xff10.0x6
0c97c8  mov r1,0x6650
0c97cc  mov r2,[r1]
0c97ce  shr r2,#0x8
0c97d0  and r2,#0x1
0c97d2  cmp r2,#0x0
0c97d4  bmovn 0xff10.0x6,0xff10.0x3
0c97d8  bmov 0xfd50.0x4,0xff10.0x6
0c97dc  mov r2,0x665a
0c97e0  mov r3,[r2]
0c97e2  shr r3,#0x8
0c97e4  and r3,#0x1
0c97e6  cmp r3,#0x0
0c97e8  bmovn 0xff10.0x6,0xff10.0x3
0c97ec  bmov 0xfd50.0x5,0xff10.0x6
0c97f0  rets
*/
