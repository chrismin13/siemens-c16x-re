// FUN_09f542 @ 09f542  (252 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09f542(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  if (*(byte *)(uint3)(_DAT_006394 + 3) < DAT_001dd0) {
    uVar3 = DAT_00fd1c;
    DAT_00fd1c = uVar3 & 0xfeff;
    return;
  }
  if ((DAT_001dd0 < *(byte *)(uint3)(_DAT_006394 + 3)) && (uVar3 = DAT_00fd1c, (uVar3 & 0x100) == 0)
     ) {
    uVar4 = DAT_00c205;
    uVar4 = FUN_09853e(uVar4,1);
    DAT_00c205 = uVar4;
    sVar1 = DAT_00c2a2;
    if (sVar1 == 0) {
      sVar1 = DAT_00c2a0;
      if (sVar1 == 0) {
        sVar1 = DAT_00c29e;
        if (sVar1 == 0) {
          sVar1 = DAT_00c29c;
          if (sVar1 == 0) {
            sVar1 = DAT_00c29a;
            if (sVar1 == 0) {
              uVar5 = DAT_00c2b8;
              uVar2 = DAT_00c2ba;
              uVar5 = FUN_09888e(uVar5,uVar2,0x30);
              DAT_00c29a = uVar5;
            }
            else {
              uVar5 = DAT_00c2b8;
              uVar2 = DAT_00c2ba;
              uVar5 = FUN_09888e(uVar5,uVar2,0x30);
              DAT_00c29c = uVar5;
            }
          }
          else {
            uVar5 = DAT_00c2b8;
            uVar2 = DAT_00c2ba;
            uVar5 = FUN_09888e(uVar5,uVar2,0x30);
            DAT_00c29e = uVar5;
          }
        }
        else {
          uVar5 = DAT_00c2b8;
          uVar2 = DAT_00c2ba;
          uVar5 = FUN_09888e(uVar5,uVar2,0x30);
          DAT_00c2a0 = uVar5;
        }
      }
      else {
        uVar5 = DAT_00c2b8;
        uVar2 = DAT_00c2ba;
        uVar5 = FUN_09888e(uVar5,uVar2,0x30);
        DAT_00c2a2 = uVar5;
      }
    }
    else {
      uVar5 = DAT_00c29c;
      DAT_00c29a = uVar5;
      uVar5 = DAT_00c29e;
      DAT_00c29c = uVar5;
      uVar5 = DAT_00c2a0;
      DAT_00c29e = uVar5;
      DAT_00c2a0 = sVar1;
      uVar5 = DAT_00c2b8;
      uVar2 = DAT_00c2ba;
      uVar5 = FUN_09888e(uVar5,uVar2,0x30);
      DAT_00c2a2 = uVar5;
    }
    uVar3 = DAT_00fd1c;
    DAT_00fd1c = uVar3 | 0x100;
  }
  return;
}


/* ---- disassembly ----
09f542  mov r4,0x6394
09f546  movb RL5,[r4+#0x3]
09f54a  cmpb RL5,0x1dd0
09f54e  jmpr cc_NC,0x09f554
09f550  bclr 0xfd1c.0x8
09f552  rets
09f554  LAB_09f554: mov r4,0x6394
09f558  movb RL5,[r4+#0x3]
09f55c  cmpb RL5,0x1dd0
09f560  jmpr cc_ULE,0x09f63c
09f562  jb 0xfd1c.0x8,0x09f63c
09f566  movbz r12,0xc205
09f56a  mov r13,#0x1
09f56c  calls 0x09853e
09f570  movb 0xc205,RL4
09f574  mov r4,0xc2a2
09f578  cmp r4,#0x0
09f57a  jmpr cc_EQ,0x09f5ae
09f57c  mov r5,0xc29c
09f580  mov 0xc29a,r5
09f584  mov r2,0xc29e
09f588  mov 0xc29c,r2
09f58c  mov r3,0xc2a0
09f590  mov 0xc29e,r3
09f594  mov 0xc2a0,r4
09f598  mov r12,0xc2b8
09f59c  mov r13,0xc2ba
09f5a0  mov r14,#0x30
09f5a4  calls 0x09888e
09f5a8  mov 0xc2a2,r4
09f5ac  jmpr cc_UC,0x09f63a
09f5ae  LAB_09f5ae: mov r4,0xc2a0
09f5b2  cmp r4,#0x0
09f5b4  jmpr cc_EQ,0x09f5cc
09f5b6  mov r12,0xc2b8
09f5ba  mov r13,0xc2ba
09f5be  mov r14,#0x30
09f5c2  calls 0x09888e
09f5c6  mov 0xc2a2,r4
09f5ca  jmpr cc_UC,0x09f63a
09f5cc  LAB_09f5cc: mov r4,0xc29e
09f5d0  cmp r4,#0x0
09f5d2  jmpr cc_EQ,0x09f5ea
09f5d4  mov r12,0xc2b8
09f5d8  mov r13,0xc2ba
09f5dc  mov r14,#0x30
09f5e0  calls 0x09888e
09f5e4  mov 0xc2a0,r4
09f5e8  jmpr cc_UC,0x09f63a
09f5ea  LAB_09f5ea: mov r4,0xc29c
09f5ee  cmp r4,#0x0
09f5f0  jmpr cc_EQ,0x09f608
09f5f2  mov r12,0xc2b8
09f5f6  mov r13,0xc2ba
09f5fa  mov r14,#0x30
09f5fe  calls 0x09888e
09f602  mov 0xc29e,r4
09f606  jmpr cc_UC,0x09f63a
09f608  LAB_09f608: mov r4,0xc29a
09f60c  cmp r4,#0x0
09f60e  jmpr cc_EQ,0x09f626
09f610  mov r12,0xc2b8
09f614  mov r13,0xc2ba
09f618  mov r14,#0x30
09f61c  calls 0x09888e
09f620  mov 0xc29c,r4
09f624  jmpr cc_UC,0x09f63a
09f626  LAB_09f626: mov r12,0xc2b8
09f62a  mov r13,0xc2ba
09f62e  mov r14,#0x30
09f632  calls 0x09888e
09f636  mov 0xc29a,r4
09f63a  LAB_09f63a: bset 0xfd1c.0x8
09f63c  LAB_09f63c: rets
*/
