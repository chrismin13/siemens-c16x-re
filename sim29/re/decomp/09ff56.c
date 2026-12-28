// FUN_09ff56 @ 09ff56  (42 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09ff56(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd18;
  if (((((uVar2 & 0x4000) == 0) && (uVar2 = DAT_00fd20, (uVar2 & 1) == 0)) &&
      (uVar2 = DAT_00fd20, (uVar2 & 2) == 0)) &&
     ((cVar1 = DAT_00e069, cVar1 == '\0' && ((*(ushort *)(uint3)_DAT_006466 & 0xf) == 0)))) {
    uVar2 = DAT_00fd22;
    DAT_00fd22 = uVar2 & 0xfffd;
    return;
  }
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 | 2;
  return;
}


/* ---- disassembly ----
09ff56  jb 0xfd18.0xe,0x09ff78
09ff5a  jb 0xfd20.0x0,0x09ff78
09ff5e  jb 0xfd20.0x1,0x09ff78
09ff62  movb RL4,0xe069
09ff66  cmpb RL4,#0x0
09ff68  jmpr cc_NE,0x09ff78
09ff6a  mov r4,0x6466
09ff6e  mov r5,[r4]
09ff70  and r5,#0xf
09ff74  cmp r5,#0x0
09ff76  jmpr cc_EQ,0x09ff7c
09ff78  LAB_09ff78: bset 0xfd22.0x1
09ff7a  rets
09ff7c  LAB_09ff7c: bclr 0xfd22.0x1
09ff7e  rets
*/
