// FUN_0afeb2 @ 0afeb2  (94 bytes)

void FUN_0afeb2(byte param_1)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = DAT_00c3d2;
  if (cVar1 == '\0') {
    DAT_00c3d2 = 1;
  }
  else {
    DAT_00c3d2 = 1;
  }
  bVar2 = DAT_00c3d2;
  *(undefined2 *)(uint3)((short)&UNK_00c7b4 + (ushort)bVar2 * 2) =
       *(undefined2 *)(uint3)((short)&DAT_00c3ea + (ushort)param_1 * 10);
  bVar2 = DAT_00c3d2;
  FUN_0b11d8(param_1);
  *(undefined1 *)(uint3)((short)&DAT_00c3d0 + (ushort)bVar2) = 0;
  return;
}


/* ---- disassembly ----
0afeb2  mov [-r0],r12
0afeb4  mov [-r0],r7
0afeb6  mov [-r0],r6
0afeb8  sub r0,#0x2
0afeba  mov r7,#0xc3ea
0afebe  mov r4,r12
0afec0  movbz r4,RL4
0afec2  mov r5,r4
0afec4  shl r5,#0x2
0afec6  add r5,r4
0afec8  shl r5,#0x1
0afeca  add r7,r5
0afecc  movb RL4,0xc3d2
0afed0  cmpb RL4,#0x1
0afed2  jmpr cc_NC,0x0afedc
0afed4  addb RL4,#0x1
0afed6  movb 0xc3d2,RL4
0afeda  jmpr cc_UC,0x0afee2
0afedc  LAB_0afedc: movb RL4,#0x1
0afede  movb 0xc3d2,RL4
0afee2  LAB_0afee2: mov r4,[r7]
0afee4  movbz r5,0xc3d2
0afee8  shl r5,#0x1
0afeea  mov [r5+#0xc7b4],r4
0afeee  mov r6,#0xc3d0
0afef2  movbz r4,0xc3d2
0afef6  add r6,r4
0afef8  movb RL4,[r0+#0x6]
0afefc  movbz r12,RL4
0afefe  calls 0x0b11d8
0aff02  movb RL4,#0x0
0aff04  movb [r6],RL4
0aff06  add r0,#0x2
0aff08  mov r6,[r0+]
0aff0a  mov r7,[r0+]
0aff0c  add r0,#0x2
0aff0e  rets
*/
