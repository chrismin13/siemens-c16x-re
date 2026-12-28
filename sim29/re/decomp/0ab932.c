// FUN_0ab932 @ 0ab932  (298 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ab932(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  
  uVar1 = DAT_00fd2e;
  if ((((((uVar1 & 4) == 0) && (uVar1 = DAT_00fd2e, (uVar1 & 0x40) == 0)) &&
       (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) &&
      ((uVar1 = DAT_00fd30, (uVar1 & 0x100) == 0 && (uVar1 = DAT_00fd30, (uVar1 & 0x200) == 0)))) &&
     ((uVar1 = DAT_00fd2e, (uVar1 & 8) != 0 ||
      ((uVar1 = DAT_00fd2e, (uVar1 & 0x20) != 0 || (uVar1 = DAT_00fd2e, (uVar1 & 0x10) != 0)))))) {
    uVar1 = DAT_00fd2c;
    DAT_00fd2c = uVar1 | 0x8000;
  }
  else {
    uVar1 = DAT_00fd2c;
    DAT_00fd2c = uVar1 & 0x7fff;
  }
  uVar6 = DAT_00ca5c;
  DAT_00ca5e = uVar6;
  bVar2 = DAT_00e30e;
  uVar5 = FUN_098580(uVar6,(ushort)bVar2 << 8,(ushort)DAT_0019ed << 8);
  DAT_00ca5c = uVar5;
  uVar6 = DAT_00ca5e;
  uVar5 = FUN_098ffa(uVar5,uVar6);
  DAT_00ca60 = uVar5;
  uVar6 = DAT_00ca62;
  uVar6 = FUN_0985e2(uVar6,uVar5,(ushort)DAT_0019ec << 8);
  DAT_00ca62 = uVar6;
  uVar6 = FUN_098c28(uVar6,DAT_0019eb);
  DAT_00ca5a = uVar6;
  bVar2 = DAT_00e106;
  if (bVar2 < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0ab9c2 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)bVar2 * 2 + 0x5f5e & 0x3fff) | 0xa0000))();
    return;
  }
  DAT_00e106 = 0;
  uVar1 = DAT_00fd2e;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00caa6;
    if ((uVar1 & 0x80) == 0) {
      if (DAT_00224e == '\0') {
        uVar6 = DAT_00ca52;
        DAT_00ca50 = uVar6;
      }
      else {
        DAT_00ca50 = _DAT_0019a4;
      }
    }
    else {
      uVar6 = DAT_00cada;
      DAT_00ca50 = uVar6;
    }
  }
  else {
    DAT_00ca50 = 0xb333;
  }
  uVar1 = DAT_00ca50;
  if (uVar1 < 0x666) {
    DAT_00ca50 = 0x666;
  }
  else {
    uVar1 = DAT_00ca50;
    if ((ushort)&UNK_00f999 < uVar1) {
      DAT_00ca50 = 0xf999;
    }
  }
  uVar1 = DAT_00ca50;
  DAT_00f7c4 = (short)((uint)uVar1 * 0xea6 >> 0x10);
  uVar4 = DAT_00e105;
  uVar3 = DAT_00e30e;
  uVar4 = FUN_0990aa(uVar4,uVar3);
  DAT_00e104 = uVar4;
  return;
}


/* ---- disassembly ----
0ab932  mov [-r0],r9
0ab934  mov [-r0],r8
0ab936  mov [-r0],r7
0ab938  mov [-r0],r6
0ab93a  sub r0,#0x2
0ab93c  jb 0xfd2e.0x2,0x0ab960
0ab940  jb 0xfd2e.0x6,0x0ab960
0ab944  jnb 0xfdaa.0xc,0x0ab960
0ab948  jb 0xfd30.0x8,0x0ab960
0ab94c  jb 0xfd30.0x9,0x0ab960
0ab950  jb 0xfd2e.0x3,0x0ab95c
0ab954  jb 0xfd2e.0x5,0x0ab95c
0ab958  jnb 0xfd2e.0x4,0x0ab960
0ab95c  LAB_0ab95c: bset 0xfd2c.0xf
0ab95e  jmpr cc_UC,0x0ab962
0ab960  LAB_0ab960: bclr 0xfd2c.0xf
0ab962  LAB_0ab962: mov r4,0xca5c
0ab966  mov 0xca5e,r4
0ab96a  mov r12,r4
0ab96c  movbz r13,0xe30e
0ab970  shl r13,#0x8
0ab972  movbz r14,0x19ed
0ab976  shl r14,#0x8
0ab978  calls 0x098580
0ab97c  mov 0xca5c,r4
0ab980  mov r12,r4
0ab982  mov r13,0xca5e
0ab986  calls 0x098ffa
0ab98a  mov 0xca60,r4
0ab98e  mov r12,0xca62
0ab992  mov r13,r4
0ab994  movbz r14,0x19ec
0ab998  shl r14,#0x8
0ab99a  calls 0x0985e2
0ab99e  mov 0xca62,r4
0ab9a2  mov r12,r4
0ab9a4  movbz r13,0x19eb
0ab9a8  calls 0x098c28
0ab9ac  mov 0xca5a,r4
0ab9b0  movb RL4,0xe106
0ab9b4  cmpb RL4,#0x5
0ab9b6  jmpa cc_UGT,0x0abfd0
0ab9ba  movbz r4,RL4
0ab9bc  shl r4,#0x1
0ab9be  add r4,#0x5f5e
0ab9c2  mov r4,[r4]
0ab9c4  jmpi cc_UC,[r4]
0abfd0  LAB_0abfd0: movb 0xe106,0xff1c
0abfd4  jnb 0xfd2e.0x1,0x0abfe2
0abfd8  mov r4,#0xb333
0abfdc  mov 0xca50,r4
0abfe0  jmpr cc_UC,0x0ac00e
0abfe2  LAB_0abfe2: mov r4,0xcaa6
0abfe6  jnb r4.0x7,0x0abff4
0abfea  mov r5,0xcada
0abfee  mov 0xca50,r5
0abff2  jmpr cc_UC,0x0ac00e
0abff4  LAB_0abff4: movb RL4,0x224e
0abff8  cmpb RL4,#0x0
0abffa  jmpr cc_EQ,0x0ac006
0abffc  mov r4,0x19a4
0ac000  mov 0xca50,r4
0ac004  jmpr cc_UC,0x0ac00e
0ac006  LAB_0ac006: mov r4,0xca52
0ac00a  mov 0xca50,r4
0ac00e  LAB_0ac00e: mov r4,0xca50
0ac012  cmp r4,#0x666
0ac016  jmpr cc_NC,0x0ac022
0ac018  mov r5,#0x666
0ac01c  mov 0xca50,r5
0ac020  jmpr cc_UC,0x0ac034
0ac022  LAB_0ac022: mov r4,0xca50
0ac026  cmp r4,#0xf999
0ac02a  jmpr cc_ULE,0x0ac034
0ac02c  mov r5,#0xf999
0ac030  mov 0xca50,r5
0ac034  LAB_0ac034: mov r4,0xca50
0ac038  mov r2,#0xea6
0ac03c  mulu r4,r2
0ac03e  mov r5,0xfe0c
0ac042  mov r4,0xfe0e
0ac046  mov 0xf7c4,0xfe0c
0ac04a  movbz r12,0xe105
0ac04e  movbz r13,0xe30e
0ac052  calls 0x0990aa
0ac056  movb 0xe104,RL4
0ac05a  add r0,#0x2
0ac05c  mov r6,[r0+]
0ac05e  mov r7,[r0+]
0ac060  mov r8,[r0+]
0ac062  mov r9,[r0+]
0ac064  rets
*/
