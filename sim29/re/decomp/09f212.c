// FUN_09f212 @ 09f212  (68 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09f212(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if (DAT_00228e == '\0') {
    uVar2 = DAT_00c8ee;
    uVar2 = FUN_09854e(uVar2,_DAT_00180c);
  }
  else {
    uVar2 = DAT_00c8ee;
    uVar2 = FUN_09909e(uVar2,_DAT_00180c);
  }
  uVar2 = FUN_098a20(uVar2,_DAT_001802,_DAT_001800);
  DAT_00c8ee = uVar2;
  DAT_00c8f0 = uVar2;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
09f212  mov [-r0],r9
09f214  movb RL4,0x228e
09f218  cmpb RL4,#0x0
09f21a  jmpr cc_EQ,0x09f22c
09f21c  mov r12,0xc8ee
09f220  mov r13,0x180c
09f224  calls 0x09909e
09f228  mov r9,r4
09f22a  jmpr cc_UC,0x09f23a
09f22c  LAB_09f22c: mov r12,0xc8ee
09f230  mov r13,0x180c
09f234  calls 0x09854e
09f238  mov r9,r4
09f23a  LAB_09f23a: mov r12,r9
09f23c  mov r13,0x1802
09f240  mov r14,0x1800
09f244  calls 0x098a20
09f248  mov 0xc8ee,r4
09f24c  mov 0xc8f0,r4
09f250  bclr 0xfd1c.0x3
09f252  mov r9,[r0+]
09f254  rets
*/
