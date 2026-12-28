// FUN_09f256 @ 09f256  (48 bytes)

undefined1 FUN_09f256(undefined2 param_1)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 2;
  uVar2 = DAT_00c3d0;
  DAT_00c204 = uVar2;
  if ((char)param_1 == '\x01') {
    uVar3 = DAT_00fd1c;
    DAT_00fd1c = uVar3 | 0x20;
    FUN_09fac2(param_1);
    cVar1 = DAT_00c203;
    DAT_00c203 = cVar1 + '\x01';
    uVar3 = DAT_00fd1c;
    if ((uVar3 & 0x20) == 0) {
      uVar4 = 1;
    }
    else {
      uVar3 = DAT_00fd1c;
      DAT_00fd1c = uVar3 & 0xffdf;
    }
  }
  return uVar4;
}


/* ---- disassembly ----
09f256  mov [-r0],r12
09f258  mov [-r0],r6
09f25a  movb RL6,#0x2
09f25c  movb RL4,0xc3d0
09f260  movb 0xc204,RL4
09f264  mov r5,r12
09f266  cmpb RL5,#0x1
09f268  jmpr cc_NE,0x09f27e
09f26a  bset 0xfd1c.0x5
09f26c  calls 0x09fac2
09f270  subb 0xc203,0xff1e
09f274  jnb 0xfd1c.0x5,0x09f27c
09f278  bclr 0xfd1c.0x5
09f27a  jmpr cc_UC,0x09f27e
09f27c  LAB_09f27c: movb RL6,#0x1
09f27e  LAB_09f27e: movb RL4,RL6
09f280  mov r6,[r0+]
09f282  add r0,#0x2
09f284  rets
*/
