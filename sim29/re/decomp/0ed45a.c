// FUN_0ed45a @ 0ed45a  (122 bytes)

undefined4 FUN_0ed45a(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  uVar3 = PSW;
  PSW = uVar3 & 0xfff | 0x9000;
  __atomic(1);
  uVar3 = CCM3;
  CCM3 = uVar3 | 0xf;
  uVar3 = DAT_00fda0;
  if ((uVar3 & 2) == 0) {
    uVar5 = 0x35;
    sVar4 = 0;
  }
  else {
    uVar5 = 0x11;
    sVar4 = 2;
  }
  bVar1 = *(byte *)(uint3)(ushort)((short)&DAT_00f534 + sVar4);
  uVar2 = DAT_00f8c8;
  DAT_00f886 = uVar2;
  *(byte *)(uint3)(sVar4 - 0xad5) = bVar1;
  uVar3 = DAT_00fdcc;
  if ((((uVar3 & 0x100) == 0) && (uVar3 = DAT_00fdce, (uVar3 & 1) == 0)) &&
     (uVar3 = DAT_00fd9e, (uVar3 & 8) == 0)) {
    uVar3 = DAT_00fdcc;
    DAT_00fdcc = uVar3 & 0xfffe;
  }
  else {
    uVar3 = DAT_00fdcc;
    DAT_00fdcc = uVar3 | 1;
  }
  if ((DAT_00f53a < 0x14) && ((DAT_00f53a & 1) == 0)) {
                    /* WARNING: Could not emulate address calculation at 0x0ed4c0 */
                    /* WARNING: Treating indirect jump as call */
    uVar6 = (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f53a + 0x4bf6) | 0xe0000))();
    return uVar6;
  }
  uVar3 = P2;
  P2 = uVar3 & 0xefff;
  return CONCAT22(uVar5,(ushort)bVar1 << 4);
}


/* ---- disassembly ----
0ed45a  bfldh 0xff10,#0xf0,#0x90
0ed45e  scxt 0xfe10,#0xfbfa
0ed462  nop
0ed464  atomic #0x1
0ed466  bfldl 0xff58,#0x0,#0xf
0ed46a  scxt 0xff0e,#0x0
0ed46e  push 0xfe0c
0ed470  push 0xfe0e
0ed472  mov r4,0xff1c
0ed476  jnb 0xfda0.0x1,0x0ed482
0ed47a  mov r5,#0x11
0ed47e  mov r2,#0x2
0ed480  jmpr cc_UC,0x0ed488
0ed482  LAB_0ed482: mov r5,#0x35
0ed486  mov r2,#0x0
0ed488  LAB_0ed488: movb RL4,[r2+#0xf534]
0ed48c  mov r1,0xf8c8
0ed490  mov 0xf886,r1
0ed494  movb [r2+#0xf52b],RL4
0ed498  shl r4,#0x4
0ed49a  jb 0xfdcc.0x8,0x0ed4aa
0ed49e  jb 0xfdce.0x0,0x0ed4aa
0ed4a2  jb 0xfd9e.0x3,0x0ed4aa
0ed4a6  bclr 0xfdcc.0x0
0ed4a8  jmpr cc_UC,0x0ed4ac
0ed4aa  LAB_0ed4aa: bset 0xfdcc.0x0
0ed4ac  LAB_0ed4ac: movbz r1,0xf53a
0ed4b0  cmpb RL1,#0x14
0ed4b4  jmpa cc_NC,0x0ed9cc
0ed4b8  jnb r1.0x0,0x0ed4c0
0ed4bc  jmpa cc_UC,0x0ed9cc
0ed4c0  LAB_0ed4c0: mov r0,[r1+#0x4bf6]
0ed4c4  jmpi cc_UC,[r0]
0ed9cc  LAB_0ed9cc: bclr 0xffc0.0xc
0ed9ce  jmpr cc_UC,0x0ed9d0
0ed9d0  LAB_0ed9d0: pop 0xfe0e
0ed9d2  pop 0xfe0c
0ed9d4  pop 0xff0e
0ed9d6  pop 0xfe10
0ed9d8  reti
*/
