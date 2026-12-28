// FUN_09c026 @ 09c026  (74 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09c026(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  if (DAT_00223e != '\0') {
    uVar3 = DAT_00fd30;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = DAT_00fd10;
      if ((uVar3 & 0x1000) != 0) {
        DAT_00c896 = 0;
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 & 0xf7ff;
      }
    }
    else {
      sVar1 = DAT_00c896;
      if ((((sVar1 != -1) && (DAT_00c896 = sVar1 + 1U, _DAT_001ea8 < sVar1 + 1U)) &&
          (uVar3 = DAT_00fd10, (uVar3 & 0x800) == 0)) && (cVar2 = DAT_00e00c, cVar2 != -1)) {
        DAT_00e00c = cVar2 + '\x01';
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 | 0x800;
      }
    }
    uVar4 = DAT_00fd10;
    uVar5 = DAT_00fd30;
    uVar3 = DAT_00fd10;
    DAT_00fd10 = uVar3 & 0xefff | ((uVar5 & 0x2000) >> 0xd) << 0xc;
  }
  return;
}


/* ---- disassembly ----
09c026  movb RL4,0x223e
09c02a  cmpb RL4,#0x0
09c02c  jmpr cc_EQ,0x09c06e
09c02e  jnb 0xfd30.0xd,0x09c060
09c032  mov r4,0xc896
09c036  cmp r4,#0xffff
09c03a  jmpr cc_NC,0x09c06a
09c03c  add r4,#0x1
09c03e  mov 0xc896,r4
09c042  cmp r4,0x1ea8
09c046  jmpr cc_ULE,0x09c06a
09c048  jb 0xfd10.0xb,0x09c06a
09c04c  movb RL4,0xe00c
09c050  cmpb RL4,#0xff
09c054  jmpr cc_NC,0x09c06a
09c056  addb RL4,#0x1
09c058  movb 0xe00c,RL4
09c05c  bset 0xfd10.0xb
09c05e  jmpr cc_UC,0x09c06a
09c060  LAB_09c060: jnb 0xfd10.0xc,0x09c06a
09c064  mov 0xc896,0xff1c
09c068  bclr 0xfd10.0xb
09c06a  LAB_09c06a: bmov 0xfd10.0xc,0xfd30.0xd
09c06e  LAB_09c06e: rets
*/
