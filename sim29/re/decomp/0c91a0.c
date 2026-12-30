// air_maf_diag_boot_init @ 0c91a0  (138 bytes)

/* Boot init (0dd90c): initializes MAF diagnostic steady timers 0xD0F6/0xD0F8 and syncs fault flags
   0xFD50.0..5 */

void air_maf_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00d0f8 = DAT_0f1f08;
  DAT_00d0f6 = DAT_0f1f06;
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
0c91a0  mov r4,0x1f08
0c91a4  mov 0xd0f8,r4
0c91a8  mov r5,0x1f06
0c91ac  mov 0xd0f6,r5
0c91b0  mov r2,0x6628
0c91b4  mov r3,[r2]
0c91b6  shr r3,#0x8
0c91b8  and r3,#0x1
0c91ba  cmp r3,#0x0
0c91bc  bmovn 0xff10.0x6,0xff10.0x3
0c91c0  bmov 0xfd50.0x0,0xff10.0x6
0c91c4  mov r3,0x6632
0c91c8  mov r1,[r3]
0c91ca  shr r1,#0x8
0c91cc  and r1,#0x1
0c91ce  cmp r1,#0x0
0c91d0  bmovn 0xff10.0x6,0xff10.0x3
0c91d4  bmov 0xfd50.0x1,0xff10.0x6
0c91d8  mov r1,0x663c
0c91dc  mov r2,[r1]
0c91de  shr r2,#0x8
0c91e0  and r2,#0x1
0c91e2  cmp r2,#0x0
0c91e4  bmovn 0xff10.0x6,0xff10.0x3
0c91e8  bmov 0xfd50.0x2,0xff10.0x6
0c91ec  mov r2,0x6646
0c91f0  mov r3,[r2]
0c91f2  shr r3,#0x8
0c91f4  and r3,#0x1
0c91f6  cmp r3,#0x0
0c91f8  bmovn 0xff10.0x6,0xff10.0x3
0c91fc  bmov 0xfd50.0x3,0xff10.0x6
0c9200  mov r3,0x6650
0c9204  mov r2,[r3]
0c9206  shr r2,#0x8
0c9208  and r2,#0x1
0c920a  cmp r2,#0x0
0c920c  bmovn 0xff10.0x6,0xff10.0x3
0c9210  bmov 0xfd50.0x4,0xff10.0x6
0c9214  mov r2,0x665a
0c9218  mov r3,[r2]
0c921a  shr r3,#0x8
0c921c  and r3,#0x1
0c921e  cmp r3,#0x0
0c9220  bmovn 0xff10.0x6,0xff10.0x3
0c9224  bmov 0xfd50.0x5,0xff10.0x6
0c9228  rets
*/
