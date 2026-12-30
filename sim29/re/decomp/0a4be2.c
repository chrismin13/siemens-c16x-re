// ccp_addr_perm_check @ 0a4be2  (134 bytes)

/* Validates 24-bit CCP address range (R13:R12, len R14, write=R15) against ROM tables 0x91A24 (7
   read) / 0x919FC (4 write); returns perm byte (0xBC denied) and sets 0xFD20.13 */

undefined2 ccp_addr_perm_check(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort in_r4;
  undefined1 uVar5;
  undefined1 uVar6;
  short sVar7;
  ushort uVar8;
  
  if (param_4 == 0) {
    sVar7 = 7;
    uVar8 = 0x5a24;
  }
  else {
    sVar7 = 4;
    uVar8 = 0x59fc;
  }
  uVar6 = 0xbc;
  do {
    uVar5 = (undefined1)(in_r4 >> 8);
    if (sVar7 == 0) {
LAB_0a4c5e:
      return CONCAT11(uVar5,uVar6);
    }
    in_r4 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
    uVar1 = *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000);
    if (uVar1 <= param_2 && (param_2 != uVar1 || in_r4 <= param_1)) {
      in_r4 = *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000);
      uVar1 = *(ushort *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000);
      if (param_2 - uVar1 == (ushort)(param_1 < in_r4) && param_1 == in_r4 ||
          (param_2 < uVar1 || param_2 == uVar1 && param_1 < in_r4)) {
        in_r4 = *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000);
        uVar1 = *(ushort *)((uint3)(uVar8 + 6 & 0x3fff) + 0xf0000);
        uVar2 = (param_1 + param_3) - 1;
        uVar3 = (param_2 + CARRY2(param_1,param_3)) - (ushort)(param_1 + param_3 == 0);
        if (uVar3 - uVar1 == (ushort)(uVar2 < in_r4) && uVar2 == in_r4 ||
            (uVar3 < uVar1 || uVar3 == uVar1 && uVar2 < in_r4)) {
          uVar6 = *(undefined1 *)((uint3)(uVar8 + 8 & 0x3fff) + 0xf0000);
          uVar5 = (undefined1)(in_r4 >> 8);
          uVar4 = PSW;
          uVar8 = PSW;
          uVar1 = PSW;
          PSW = uVar1 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
          uVar4 = DAT_00fd20;
          uVar1 = PSW;
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 & 0xdfff | ((uVar1 & 0x40) >> 6) << 0xd;
          goto LAB_0a4c5e;
        }
      }
    }
    uVar8 = uVar8 + 10;
    sVar7 = sVar7 + -1;
  } while( true );
}


/* ---- disassembly ----
0a4be2  mov [-r0],r9
0a4be4  mov [-r0],r8
0a4be6  mov [-r0],r6
0a4be8  cmp r15,#0x0
0a4bea  jmpr cc_NE,0x0a4bf4
0a4bec  mov r8,#0x7
0a4bee  mov r9,#0x5a24
0a4bf2  jmpr cc_UC,0x0a4bfa
0a4bf4  LAB_0a4bf4: mov r8,#0x4
0a4bf6  mov r9,#0x59fc
0a4bfa  LAB_0a4bfa: movb RL6,#0xbc
0a4bfe  jmpr cc_UC,0x0a4c5a
0a4c00  LAB_0a4c00: mov r4,[r9]
0a4c02  mov r5,[r9+#0x2]
0a4c06  mov r10,r12
0a4c08  mov r11,r13
0a4c0a  sub r10,r4
0a4c0c  subc r11,r5
0a4c0e  jmpr cc_C,0x0a4c54
0a4c10  mov r1,r9
0a4c12  add r1,#0x4
0a4c14  mov r4,[r1]
0a4c16  mov r5,[r1+#0x2]
0a4c1a  mov r10,r12
0a4c1c  mov r11,r13
0a4c1e  sub r10,r4
0a4c20  subc r11,r5
0a4c22  jmpr cc_UGT,0x0a4c54
0a4c24  mov r4,[r1]
0a4c26  mov r5,[r1+#0x2]
0a4c2a  mov r10,r14
0a4c2c  mov r11,#0x0
0a4c2e  mov r2,r12
0a4c30  mov r3,r13
0a4c32  add r2,r10
0a4c34  addc r3,r11
0a4c36  sub r2,#0x1
0a4c38  subc r3,#0x0
0a4c3a  sub r2,r4
0a4c3c  subc r3,r5
0a4c3e  jmpr cc_UGT,0x0a4c54
0a4c40  movb RL6,[r9+#0x8]
0a4c44  movb RL4,[r9+#0x9]
0a4c48  cmpb RL4,#0x0
0a4c4a  bmovn 0xff10.0x6,0xff10.0x3
0a4c4e  bmov 0xfd20.0xd,0xff10.0x6
0a4c52  jmpr cc_UC,0x0a4c5e
0a4c54  LAB_0a4c54: add r9,#0xa
0a4c58  sub r8,#0x1
0a4c5a  LAB_0a4c5a: cmp r8,#0x0
0a4c5c  jmpr cc_NE,0x0a4c00
0a4c5e  LAB_0a4c5e: movb RL4,RL6
0a4c60  mov r6,[r0+]
0a4c62  mov r8,[r0+]
0a4c64  mov r9,[r0+]
0a4c66  rets
*/
