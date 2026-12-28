// FUN_096e4e @ 096e4e  (94 bytes)

void FUN_096e4e(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd84;
  DAT_00fd84 = uVar3 & 0xefff;
  uVar3 = DAT_00fdf0;
  DAT_00fdf0 = uVar3 | 0x2000;
  uVar3 = DAT_00fd84;
  if ((uVar3 & 0x1000) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00d44c = 0;
  DAT_00d458 = 0xffff;
  sVar1 = DAT_00d44c;
  if (sVar1 != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e378 = 0;
  DAT_00e37a = 0xff;
  cVar2 = DAT_00e378;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00d44e = 0;
  DAT_00d45a = 0xffff;
  sVar1 = DAT_00d44e;
  if (sVar1 != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00d450 = 0;
  DAT_00d45c = 0xffff;
  sVar1 = DAT_00d450;
  if (sVar1 != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
096e4e  bclr 0xfd84.0xc
096e50  bset 0xfdf0.0xd
096e52  jnb 0xfd84.0xc,0x096e5a
096e56  bset 0xfd9a.0x7
096e58  bclr 0xfdf0.0xe
096e5a  LAB_096e5a: mov 0xd44c,0xff1c
096e5e  mov 0xd458,0xff1e
096e62  mov r4,0xd44c
096e66  cmp r4,#0x0
096e68  jmpr cc_EQ,0x096e6e
096e6a  bset 0xfd9a.0x7
096e6c  bclr 0xfdf0.0xe
096e6e  LAB_096e6e: movb 0xe378,0xff1c
096e72  movb 0xe37a,0xff1e
096e76  movb RL4,0xe378
096e7a  cmpb RL4,#0x0
096e7c  jmpr cc_EQ,0x096e82
096e7e  bset 0xfd9a.0x7
096e80  bclr 0xfdf0.0xe
096e82  LAB_096e82: mov 0xd44e,0xff1c
096e86  mov 0xd45a,0xff1e
096e8a  mov r4,0xd44e
096e8e  cmp r4,#0x0
096e90  jmpr cc_EQ,0x096e96
096e92  bset 0xfd9a.0x7
096e94  bclr 0xfdf0.0xe
096e96  LAB_096e96: mov 0xd450,0xff1c
096e9a  mov 0xd45c,0xff1e
096e9e  mov r4,0xd450
096ea2  cmp r4,#0x0
096ea4  jmpr cc_EQ,0x096eaa
096ea6  bset 0xfd9a.0x7
096ea8  bclr 0xfdf0.0xe
096eaa  LAB_096eaa: rets
*/
