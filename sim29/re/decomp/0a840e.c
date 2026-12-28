// FUN_0a840e @ 0a840e  (102 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a840e(void)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  byte bVar5;
  
  uVar2 = DAT_00fdaa;
  if ((uVar2 & 0x4000) != 0) {
    uVar2 = DAT_00c2b4;
    if (uVar2 < _DAT_001e5c) {
      sVar3 = DAT_00c2b4;
      DAT_00c2b4 = sVar3 + 1;
    }
    else {
      DAT_00c2b4 = _DAT_001e5c;
    }
  }
  uVar2 = DAT_00c2b4;
  if (_DAT_001e5a < uVar2) {
    DAT_00e0cf = DAT_001a22;
  }
  else {
    DAT_00e0cf = 0;
  }
  cVar4 = DAT_00e0d5;
  if (cVar4 == '\0') {
    bVar5 = DAT_00c27d;
    if (DAT_001e60 < bVar5) {
      DAT_00c27d = 0;
    }
  }
  else {
    uVar1 = DAT_00c27d;
    bVar5 = FUN_09853e(uVar1,1);
    DAT_00c27d = bVar5;
    if (DAT_001e60 < bVar5) {
      DAT_00c2b4 = 0;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0a840e  jnb 0xfdaa.0xe,0x0a842a
0a8412  mov r4,0xc2b4
0a8416  cmp r4,0x1e5c
0a841a  jmpr cc_C,0x0a8426
0a841c  mov r5,0x1e5c
0a8420  mov 0xc2b4,r5
0a8424  jmpr cc_UC,0x0a842a
0a8426  LAB_0a8426: sub 0xc2b4,0xff1e
0a842a  LAB_0a842a: mov r4,0xc2b4
0a842e  cmp r4,0x1e5a
0a8432  jmpr cc_ULE,0x0a843e
0a8434  movb RL4,0x1a22
0a8438  movb 0xe0cf,RL4
0a843c  jmpr cc_UC,0x0a8442
0a843e  LAB_0a843e: movb 0xe0cf,0xff1c
0a8442  LAB_0a8442: movb RL4,0xe0d5
0a8446  cmpb RL4,#0x0
0a8448  jmpr cc_EQ,0x0a8464
0a844a  movbz r12,0xc27d
0a844e  mov r13,#0x1
0a8450  calls 0x09853e
0a8454  movb 0xc27d,RL4
0a8458  cmpb RL4,0x1e60
0a845c  jmpr cc_ULE,0x0a8472
0a845e  mov 0xc2b4,0xff1c
0a8462  rets
0a8464  LAB_0a8464: movb RL4,0xc27d
0a8468  cmpb RL4,0x1e60
0a846c  jmpr cc_ULE,0x0a8472
0a846e  movb 0xc27d,0xff1c
0a8472  LAB_0a8472: rets
*/
