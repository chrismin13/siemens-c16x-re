// FUN_0b396a @ 0b396a  (72 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0b396a(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  undefined1 uVar4;
  
  uVar1 = DAT_00fd30;
  if (((uVar1 & 0x200) == 0) && (uVar1 = DAT_00fd30, (uVar1 & 0x100) == 0)) {
    uVar1 = DAT_00cb1a;
    if (_DAT_001faa < uVar1) {
      sVar3 = DAT_00d25c;
      DAT_00cb1a = sVar3 + _DAT_001fac;
      if (0x7ff0 < (ushort)(sVar3 + _DAT_001fac)) {
        DAT_00cb1a = 0x7ff0;
      }
    }
    else {
      uVar2 = DAT_00d25c;
      DAT_00cb1a = uVar2;
    }
    uVar2 = DAT_00cb1a;
    uVar4 = FUN_098116(0x6d84,uVar2);
    DAT_00e16d = uVar4;
  }
  return;
}


/* ---- disassembly ----
0b396a  jb 0xfd30.0x9,0x0b39b0
0b396e  jb 0xfd30.0x8,0x0b39b0
0b3972  mov r4,0xcb1a
0b3976  cmp r4,0x1faa
0b397a  jmpr cc_ULE,0x0b3998
0b397c  mov r5,0xd25c
0b3980  add r5,0x1fac
0b3984  mov 0xcb1a,r5
0b3988  cmp r5,#0x7ff0
0b398c  jmpr cc_ULE,0x0b39a0
0b398e  mov r4,#0x7ff0
0b3992  mov 0xcb1a,r4
0b3996  jmpr cc_UC,0x0b39a0
0b3998  LAB_0b3998: mov r4,0xd25c
0b399c  mov 0xcb1a,r4
0b39a0  LAB_0b39a0: mov r12,#0x6d84
0b39a4  mov r13,0xcb1a
0b39a8  calls 0x098116
0b39ac  movb 0xe16d,RL4
0b39b0  LAB_0b39b0: rets
*/
