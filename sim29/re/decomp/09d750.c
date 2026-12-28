// FUN_09d750 @ 09d750  (128 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09d750(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  
  uVar1 = DAT_00f922;
  DAT_00c8e8 = uVar1 & 0x3ff;
  uVar1 = DAT_00fdf2;
  if (((uVar1 & 1) == 0) || (DAT_002225 == '\0')) {
    DAT_00e01b = 0;
  }
  else {
    uVar1 = DAT_00c8e8;
    if ((_DAT_0017c0 < uVar1) && (uVar1 < _DAT_0017bc)) {
      uVar3 = FUN_098116(0x50e4,uVar1);
      uVar2 = DAT_00e01b;
      bVar4 = FUN_0990e2(uVar2,uVar3);
      if (DAT_0017b7 < bVar4) {
        uVar1 = DAT_00fd18;
        if ((uVar1 & 0x200) == 0) {
          uVar1 = DAT_00fd18;
          DAT_00fd18 = uVar1 | 0x200;
          uVar2 = DAT_00e020;
          DAT_00e01b = uVar2;
        }
        else {
          uVar1 = DAT_00fd18;
          DAT_00fd18 = uVar1 & 0xfdff;
          DAT_00e01b = uVar3;
        }
      }
      else {
        uVar1 = DAT_00fd18;
        DAT_00fd18 = uVar1 & 0xfdff;
        DAT_00e01b = uVar3;
      }
    }
    else {
      DAT_00e01b = DAT_0017c2;
    }
  }
  uVar2 = DAT_00e01b;
  DAT_00e020 = uVar2;
  return;
}


/* ---- disassembly ----
09d750  mov [-r0],r6
09d752  mov r4,0xf922
09d756  and r4,#0x3ff
09d75a  mov 0xc8e8,r4
09d75e  jnb 0xfdf2.0x0,0x09d7c0
09d762  movb RL4,0x2225
09d766  cmpb RL4,#0x0
09d768  jmpr cc_EQ,0x09d7c0
09d76a  mov r4,0xc8e8
09d76e  cmp r4,0x17c0
09d772  jmpr cc_ULE,0x09d7b6
09d774  cmp r4,0x17bc
09d778  jmpr cc_NC,0x09d7b6
09d77a  mov r12,#0x50e4
09d77e  mov r13,r4
09d780  calls 0x098116
09d784  movb RL6,RL4
09d786  movbz r12,0xe01b
09d78a  movbz r13,RL6
09d78c  calls 0x0990e2
09d790  cmpb RL4,0x17b7
09d794  jmpr cc_ULE,0x09d7ae
09d796  jnb 0xfd18.0x9,0x09d7a2
09d79a  bclr 0xfd18.0x9
09d79c  movb 0xe01b,RL6
09d7a0  jmpr cc_UC,0x09d7c4
09d7a2  LAB_09d7a2: bset 0xfd18.0x9
09d7a4  movb RL4,0xe020
09d7a8  movb 0xe01b,RL4
09d7ac  jmpr cc_UC,0x09d7c4
09d7ae  LAB_09d7ae: bclr 0xfd18.0x9
09d7b0  movb 0xe01b,RL6
09d7b4  jmpr cc_UC,0x09d7c4
09d7b6  LAB_09d7b6: movb RL4,0x17c2
09d7ba  movb 0xe01b,RL4
09d7be  jmpr cc_UC,0x09d7c4
09d7c0  LAB_09d7c0: movb 0xe01b,0xff1c
09d7c4  LAB_09d7c4: movb RL4,0xe01b
09d7c8  movb 0xe020,RL4
09d7cc  mov r6,[r0+]
09d7ce  rets
*/
