// FUN_0ed9da @ 0ed9da  (122 bytes)

undefined4 FUN_0ed9da(void)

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
  CCM3 = uVar3 | 0xf0;
  uVar3 = DAT_00fda0;
  if ((uVar3 & 0x10) == 0) {
    uVar5 = 0x47;
    sVar4 = 1;
  }
  else {
    uVar5 = 0x23;
    sVar4 = 3;
  }
  bVar1 = *(byte *)(uint3)(ushort)((short)&DAT_00f534 + sVar4);
  uVar2 = DAT_00f8d0;
  DAT_00f886 = uVar2;
  *(byte *)(uint3)(sVar4 - 0xad5) = bVar1;
  uVar3 = DAT_00fdcc;
  if ((((uVar3 & 0x200) == 0) && (uVar3 = DAT_00fdce, (uVar3 & 2) == 0)) &&
     (uVar3 = DAT_00fd9e, (uVar3 & 0x10) == 0)) {
    uVar3 = DAT_00fdcc;
    DAT_00fdcc = uVar3 & 0xfffd;
  }
  else {
    uVar3 = DAT_00fdcc;
    DAT_00fdcc = uVar3 | 2;
  }
  if ((DAT_00f53b < 0x14) && ((DAT_00f53b & 1) == 0)) {
                    /* WARNING: Could not emulate address calculation at 0x0eda40 */
                    /* WARNING: Treating indirect jump as call */
    uVar6 = (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f53b + 0x4c0c) | 0xe0000))();
    return uVar6;
  }
  uVar3 = P2;
  P2 = uVar3 & 0xdfff;
  return CONCAT22(uVar5,(ushort)bVar1 << 4);
}


/* ---- disassembly ----
0ed9da  bfldh 0xff10,#0xf0,#0x90
0ed9de  scxt 0xfe10,#0xfbfa
0ed9e2  nop
0ed9e4  atomic #0x1
0ed9e6  bfldl 0xff58,#0x0,#0xf0
0ed9ea  scxt 0xff0e,#0x0
0ed9ee  push 0xfe0c
0ed9f0  push 0xfe0e
0ed9f2  mov r4,0xff1c
0ed9f6  jnb 0xfda0.0x4,0x0eda02
0ed9fa  mov r5,#0x23
0ed9fe  mov r2,#0x3
0eda00  jmpr cc_UC,0x0eda08
0eda02  LAB_0eda02: mov r5,#0x47
0eda06  mov r2,#0x1
0eda08  LAB_0eda08: movb RL4,[r2+#0xf534]
0eda0c  mov r1,0xf8d0
0eda10  mov 0xf886,r1
0eda14  movb [r2+#0xf52b],RL4
0eda18  shl r4,#0x4
0eda1a  jb 0xfdcc.0x9,0x0eda2a
0eda1e  jb 0xfdce.0x1,0x0eda2a
0eda22  jb 0xfd9e.0x4,0x0eda2a
0eda26  bclr 0xfdcc.0x1
0eda28  jmpr cc_UC,0x0eda2c
0eda2a  LAB_0eda2a: bset 0xfdcc.0x1
0eda2c  LAB_0eda2c: movbz r1,0xf53b
0eda30  cmpb RL1,#0x14
0eda34  jmpa cc_NC,0x0edf4c
0eda38  jnb r1.0x0,0x0eda40
0eda3c  jmpa cc_UC,0x0edf4c
0eda40  LAB_0eda40: mov r0,[r1+#0x4c0c]
0eda44  jmpi cc_UC,[r0]
0edf4c  LAB_0edf4c: bclr 0xffc0.0xd
0edf4e  jmpr cc_UC,0x0edf50
0edf50  LAB_0edf50: pop 0xfe0e
0edf52  pop 0xfe0c
0edf54  pop 0xff0e
0edf56  pop 0xfe10
0edf58  reti
*/
