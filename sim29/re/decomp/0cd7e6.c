// FUN_0cd7e6 @ 0cd7e6  (276 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cd7e6(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd78;
  uVar3 = DAT_00fd5c;
  DAT_00fd5c = uVar3 & 0xfffb | ((uVar5 & 0x800) >> 0xb) << 2;
  uVar3 = DAT_00fdf4;
  if ((uVar3 & 8) == 0) {
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,(ushort)DAT_001cf0 << 5);
  }
  else {
    bVar1 = DAT_00e0a3;
    if (bVar1 < 0xa4) {
      uVar4 = DAT_00e0a3;
    }
    else {
      uVar4 = 0xa3;
    }
    uVar2 = FUN_098d34(uVar4,0x32);
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,uVar2);
  }
  uVar3 = DAT_00fd58;
  if ((((uVar3 & 0x8000) == 0) && (uVar3 = DAT_00fd78, (uVar3 & 0x800) == 0)) &&
     (uVar3 = DAT_00e7e0, uVar3 != _DAT_001cda)) {
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,_DAT_001cee);
  }
  uVar3 = DAT_00fd78;
  if ((uVar3 & 0x800) != 0) {
    bVar1 = DAT_00e2d7;
    uVar3 = FUN_09854e((ushort)DAT_001cf2 << 5,(ushort)DAT_001ce8 * (ushort)bVar1);
    if ((ushort)DAT_003f3f * 0x20 < uVar3) {
      uVar3 = (ushort)DAT_003f3f << 5;
    }
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,uVar3);
  }
  uVar3 = DAT_00fd52;
  if ((uVar3 & 1) != 0) {
    uVar3 = DAT_00e7e0;
    uVar5 = _DAT_001cea;
    if (uVar3 <= _DAT_001cea) {
      uVar5 = DAT_00e7e0;
    }
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,uVar5);
  }
  uVar3 = DAT_00fd34;
  if ((uVar3 & 0x400) != 0) {
    uVar3 = (ushort)DAT_003f3f * 0x20;
    uVar5 = DAT_00e7e0;
    if (uVar5 <= uVar3) {
      uVar3 = DAT_00e7e0;
    }
    uVar5 = _DAT_001cda;
    if (uVar3 <= _DAT_001cda) {
      uVar5 = uVar3;
    }
    FUN_09aa76((short)&DAT_00e7e0,(short)&UNK_00e7e2,uVar5);
  }
  return;
}


/* ---- disassembly ----
0cd7e6  mov [-r0],r9
0cd7e8  mov [-r0],r6
0cd7ea  bmov 0xfd5c.0x2,0xfd78.0xb
0cd7ee  jnb 0xfdf4.0x3,0x0cd820
0cd7f2  movb RL4,0xe0a3
0cd7f6  cmpb RL4,#0xa3
0cd7fa  jmpr cc_ULE,0x0cd802
0cd7fc  movb RL6,#0xa3
0cd800  jmpr cc_UC,0x0cd806
0cd802  LAB_0cd802: movb RL6,0xe0a3
0cd806  LAB_0cd806: movbz r12,RL6
0cd808  mov r13,#0x32
0cd80c  calls 0x098d34
0cd810  mov r14,r4
0cd812  mov r12,#0xe7e0
0cd816  mov r13,#0xe7e2
0cd81a  calls 0x09aa76
0cd81e  jmpr cc_UC,0x0cd832
0cd820  LAB_0cd820: mov r12,#0xe7e0
0cd824  mov r13,#0xe7e2
0cd828  movbz r14,0x1cf0
0cd82c  shl r14,#0x5
0cd82e  calls 0x09aa76
0cd832  LAB_0cd832: jb 0xfd58.0xf,0x0cd854
0cd836  jb 0xfd78.0xb,0x0cd854
0cd83a  mov r4,0xe7e0
0cd83e  cmp r4,0x1cda
0cd842  jmpr cc_EQ,0x0cd854
0cd844  mov r12,#0xe7e0
0cd848  mov r13,#0xe7e2
0cd84c  mov r14,0x1cee
0cd850  calls 0x09aa76
0cd854  LAB_0cd854: jnb 0xfd78.0xb,0x0cd896
0cd858  movbz r9,0x1ce8
0cd85c  movbz r4,0xe2d7
0cd860  mul r9,r4
0cd862  mov r9,0xfe0e
0cd866  movbz r12,0x1cf2
0cd86a  shl r12,#0x5
0cd86c  mov r13,r9
0cd86e  calls 0x09854e
0cd872  mov r9,r4
0cd874  mov r12,#0xe7e0
0cd878  mov r13,#0xe7e2
0cd87c  movbz r4,0x3f3f
0cd880  shl r4,#0x5
0cd882  cmp r4,r9
0cd884  jmpr cc_NC,0x0cd890
0cd886  jmpr cc_UC,0x0cd888
0cd888  LAB_0cd888: movbz r14,0x3f3f
0cd88c  shl r14,#0x5
0cd88e  jmpr cc_UC,0x0cd892
0cd890  LAB_0cd890: mov r14,r9
0cd892  LAB_0cd892: calls 0x09aa76
0cd896  LAB_0cd896: jnb 0xfd52.0x0,0x0cd8be
0cd89a  mov r4,0x1cea
0cd89e  cmp r4,0xe7e0
0cd8a2  jmpr cc_NC,0x0cd8ac
0cd8a4  jmpr cc_UC,0x0cd8a6
0cd8a6  LAB_0cd8a6: mov r9,0x1cea
0cd8aa  jmpr cc_UC,0x0cd8b0
0cd8ac  LAB_0cd8ac: mov r9,0xe7e0
0cd8b0  LAB_0cd8b0: mov r12,#0xe7e0
0cd8b4  mov r13,#0xe7e2
0cd8b8  mov r14,r9
0cd8ba  calls 0x09aa76
0cd8be  LAB_0cd8be: jnb 0xfd34.0xa,0x0cd8f4
0cd8c2  movbz r1,0x3f3f
0cd8c6  shl r1,#0x5
0cd8c8  cmp r1,0xe7e0
0cd8cc  jmpr cc_NC,0x0cd8d4
0cd8ce  jmpr cc_UC,0x0cd8d0
0cd8d0  LAB_0cd8d0: mov r9,r1
0cd8d2  jmpr cc_UC,0x0cd8d8
0cd8d4  LAB_0cd8d4: mov r9,0xe7e0
0cd8d8  LAB_0cd8d8: mov r12,#0xe7e0
0cd8dc  mov r13,#0xe7e2
0cd8e0  cmp r9,0x1cda
0cd8e4  jmpr cc_ULE,0x0cd8ee
0cd8e6  jmpr cc_UC,0x0cd8e8
0cd8e8  LAB_0cd8e8: mov r14,0x1cda
0cd8ec  jmpr cc_UC,0x0cd8f0
0cd8ee  LAB_0cd8ee: mov r14,r9
0cd8f0  LAB_0cd8f0: calls 0x09aa76
0cd8f4  LAB_0cd8f4: mov r6,[r0+]
0cd8f6  mov r9,[r0+]
0cd8f8  rets
*/
