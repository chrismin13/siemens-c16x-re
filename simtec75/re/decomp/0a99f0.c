// ccp_mem_access_check @ 0a99f0  (116 bytes)

/* CCP memory window check: (addr, len) inside a table entry -> its resource mask (0 = not allowed).
   Write (R15!=0) table 0x90626: RAM 0xCF40-0xCF43 (CAL|DAQ), cal 0x70000-0x7000F (CAL|DAQ), cal
   0x70000-0x7EFEF (CAL); read table 0x90644: 0xCF32-0xCF55 (free), RAM 0xC000-0xD7FF,
   0xE000-0xE7FF, 0xF600-0xFDFF, 0x40000-0x43FFF, cal 0x70000-0x7EFEF (CAL|DAQ). Sets 0xFD20.1 when
   found */

undefined1 ccp_mem_access_check(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  
  if (param_4 == 0) {
    sVar5 = 6;
    uVar6 = 0x8644;
  }
  else {
    sVar5 = 3;
    uVar6 = 0x8626;
  }
  do {
    if (sVar5 == 0) {
      return 0;
    }
    uVar1 = *(ushort *)((uint3)(uVar6 + 2 & 0x3fff) + 0x70000);
    if (uVar1 <= param_2 &&
        (param_2 != uVar1 || *(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) <= param_1)) {
      uVar1 = *(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0x70000);
      uVar2 = *(ushort *)((uint3)(uVar6 + 6 & 0x3fff) + 0x70000);
      if (param_2 - uVar2 == (ushort)(param_1 < uVar1) && param_1 == uVar1 ||
          (param_2 < uVar2 || param_2 == uVar2 && param_1 < uVar1)) {
        uVar3 = (param_1 + param_3) - 1;
        uVar4 = (param_2 + CARRY2(param_1,param_3)) - (ushort)(param_1 + param_3 == 0);
        uVar2 = *(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0x70000);
        uVar1 = *(ushort *)((uint3)(uVar6 + 6 & 0x3fff) + 0x70000);
        if (uVar4 - uVar1 == (ushort)(uVar3 < uVar2) && uVar3 == uVar2 ||
            (uVar4 < uVar1 || uVar4 == uVar1 && uVar3 < uVar2)) {
          uVar1 = (PSW & 8) >> 3 ^ 1;
          v_mon_faults_a = v_mon_faults_a & 0xfffd | uVar1 << 1;
          PSW = PSW & 0xffbf | uVar1 << 6;
          return *(undefined1 *)((uint3)(uVar6 + 8 & 0x3fff) + 0x70000);
        }
      }
    }
    uVar6 = uVar6 + 10;
    sVar5 = sVar5 + -1;
  } while( true );
}


/* ---- disassembly ----
0a99f0  cmp r15,#0x0
0a99f2  jmpr cc_NE,0x0a99fc
0a99f4  mov r1,#0x6
0a99f6  mov r15,#0x8644
0a99fa  jmpr cc_UC,0x0a9a02
0a99fc  LAB_0a99fc: mov r1,#0x3
0a99fe  mov r15,#0x8626
0a9a02  LAB_0a9a02: movb RL2,#0x0
0a9a04  cmp r1,#0x0
0a9a06  jmpr cc_EQ,0x0a9a60
0a9a08  LAB_0a9a08: mov r3,[r15]
0a9a0a  mov r4,[r15+#0x2]
0a9a0e  mov r5,r12
0a9a10  mov r10,r13
0a9a12  sub r5,r3
0a9a14  subc r10,r4
0a9a16  jmpr cc_C,0x0a9a58
0a9a18  mov r3,r15
0a9a1a  add r3,#0x4
0a9a1c  mov r4,[r3]
0a9a1e  mov r5,[r3+#0x2]
0a9a22  mov r10,r12
0a9a24  mov r11,r13
0a9a26  sub r10,r4
0a9a28  subc r11,r5
0a9a2a  jmpr cc_UGT,0x0a9a58
0a9a2c  mov r4,r14
0a9a2e  mov r5,#0x0
0a9a30  mov r10,r12
0a9a32  mov r11,r13
0a9a34  add r10,r4
0a9a36  addc r11,r5
0a9a38  sub r10,#0x1
0a9a3a  subc r11,#0x0
0a9a3c  mov r4,[r3+]
0a9a3e  mov r5,[r3]
0a9a40  sub r10,r4
0a9a42  subc r11,r5
0a9a44  jmpr cc_UGT,0x0a9a58
0a9a46  movb RL2,[r15+#0x8]
0a9a4a  movb RL1,[r15+#0x9]
0a9a4e  bmovn 0xff10.0x6,0xff10.0x3
0a9a52  bmov 0xfd20.0x1,0xff10.0x6
0a9a56  jmpr cc_UC,0x0a9a60
0a9a58  LAB_0a9a58: add r15,#0xa
0a9a5c  sub r1,#0x1
0a9a5e  jmpr cc_NE,0x0a9a08
0a9a60  LAB_0a9a60: movb RL4,RL2
0a9a62  rets
*/
