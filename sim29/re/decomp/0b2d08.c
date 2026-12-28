// FUN_0b2d08 @ 0b2d08  (122 bytes)

void FUN_0b2d08(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  
  uVar1 = DAT_00fd38;
  if (((uVar1 & 0x2000) != 0) &&
     ((uVar1 = DAT_00fd30, (uVar1 & 0x200) != 0 || (uVar1 = DAT_00fd30, (uVar1 & 0x100) != 0)))) {
    uVar3 = DAT_00e166;
    DAT_00e14b = uVar3;
    DAT_00e14a = uVar3;
    DAT_00e149 = uVar3;
    uVar3 = DAT_00e166;
    DAT_00e14c = uVar3;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 | 0x1000;
    uVar3 = DAT_00e166;
    DAT_00e147 = uVar3;
    sVar5 = 0;
    do {
      bVar2 = DAT_00e166;
      *(byte *)(uint3)(ushort)((short)&DAT_00f52f + sVar5) = ~bVar2;
      bVar2 = FUN_098516(bVar2,(short)DAT_00f533);
      uVar3 = FUN_099064(~bVar2,5);
      uVar4 = FUN_098c20(uVar3,0x9999);
      uVar3 = FUN_0989c6(uVar4,0x90);
      *(undefined1 *)(uint3)(ushort)((short)&DAT_00f534 + sVar5) = uVar3;
      sVar5 = sVar5 + 1;
    } while (sVar5 < 4);
  }
  return;
}


/* ---- disassembly ----
0b2d08  mov [-r0],r9
0b2d0a  mov [-r0],r6
0b2d0c  jnb 0xfd38.0xd,0x0b2d7c
0b2d10  jb 0xfd30.0x9,0x0b2d18
0b2d14  jnb 0xfd30.0x8,0x0b2d7c
0b2d18  LAB_0b2d18: movb RL4,0xe166
0b2d1c  movb 0xe14b,RL4
0b2d20  movb 0xe14a,RL4
0b2d24  movb 0xe149,RL4
0b2d28  movb RL5,0xe166
0b2d2c  movb 0xe14c,RL5
0b2d30  bset 0xfd38.0xc
0b2d32  movb RL3,0xe166
0b2d36  movb 0xe147,RL3
0b2d3a  mov r9,#0x0
0b2d3c  LAB_0b2d3c: movb RL6,0xe166
0b2d40  cplb RL6
0b2d42  movb [r9+#0xf52f],RL6
0b2d46  movb RL4,RL6
0b2d48  cplb RL4
0b2d4a  movbz r12,RL4
0b2d4c  movbs r13,0xf533
0b2d50  calls 0x098516
0b2d54  cplb RL4
0b2d56  movbz r12,RL4
0b2d58  mov r13,#0x5
0b2d5a  calls 0x099064
0b2d5e  movbz r12,RL4
0b2d60  mov r13,#0x9999
0b2d64  calls 0x098c20
0b2d68  mov r12,r4
0b2d6a  mov r13,#0x90
0b2d6e  calls 0x0989c6
0b2d72  movb [r9+#0xf534],RL4
0b2d76  add r9,#0x1
0b2d78  cmp r9,#0x4
0b2d7a  jmpr cc_SLT,0x0b2d3c
0b2d7c  LAB_0b2d7c: mov r6,[r0+]
0b2d7e  mov r9,[r0+]
0b2d80  rets
*/
