// FUN_0afa4c @ 0afa4c  (70 bytes)

void FUN_0afa4c(undefined2 param_1)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = DAT_00c3d0;
  if ((char)param_1 == '\x01') {
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 | 0x4000;
  }
  else {
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 & 0xbfff;
    while (bVar2 != 0) {
      bVar2 = bVar2 - 1;
      if ((*(ushort *)(uint3)((short)&DAT_00c3ee + (ushort)bVar2 * 10) & 0x40) != 0) {
        FUN_0b03dc(*(undefined2 *)(uint3)((short)&DAT_00c3ec + (ushort)bVar2 * 10),param_1);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0afa4c  mov [-r0],r12
0afa4e  mov [-r0],r9
0afa50  mov [-r0],r6
0afa52  movb RL6,0xc3d0
0afa56  mov r4,r12
0afa58  cmpb RL4,#0x1
0afa5a  jmpr cc_NE,0x0afa60
0afa5c  bset 0xfd34.0xe
0afa5e  jmpr cc_UC,0x0afa8a
0afa60  LAB_0afa60: bclr 0xfd34.0xe
0afa62  jmpr cc_UC,0x0afa86
0afa64  LAB_0afa64: subb RL6,#0x1
0afa66  mov r9,#0xc3ea
0afa6a  movbz r4,RL6
0afa6c  mov r5,r4
0afa6e  shl r5,#0x2
0afa70  add r5,r4
0afa72  shl r5,#0x1
0afa74  add r9,r5
0afa76  mov r4,[r9+#0x4]
0afa7a  jnb r4.0x6,0x0afa86
0afa7e  mov r12,[r9+#0x2]
0afa82  calls 0x0b03dc
0afa86  LAB_0afa86: cmpb RL6,#0x0
0afa88  jmpr cc_NE,0x0afa64
0afa8a  LAB_0afa8a: mov r6,[r0+]
0afa8c  mov r9,[r0+]
0afa8e  add r0,#0x2
0afa90  rets
*/
