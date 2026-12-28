// FUN_09a65e @ 09a65e  (50 bytes)

undefined4 FUN_09a65e(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined2 in_r4;
  undefined2 in_r5;
  undefined4 uVar6;
  
  cVar1 = DAT_00c04d;
  if (cVar1 != '\x04') {
    DAT_00f738 = 0;
    DAT_00f73a = 0;
    return CONCAT22(in_r5,CONCAT11((char)((ushort)in_r4 >> 8),cVar1));
  }
  uVar2 = DAT_00f738;
  uVar4 = DAT_00f73a;
  if (uVar4 < 5 || uVar4 == 5 && uVar2 < 0x7e40) {
    sVar3 = DAT_00f738;
    DAT_00f738 = sVar3 + 1;
    sVar5 = DAT_00f73a;
    DAT_00f73a = (sVar5 + 1) - (ushort)(sVar3 != -1);
    return CONCAT22((uVar4 - 5) - (ushort)(uVar2 < 0x7e40),uVar2 + 0x81c0);
  }
  uVar6 = FUN_0e8352();
  return uVar6;
}


/* ---- disassembly ----
09a65e  movb RL4,0xc04d
09a662  cmpb RL4,#0x4
09a664  jmpr cc_NE,0x09a686
09a666  mov r4,0xf738
09a66a  mov r5,0xf73a
09a66e  sub r4,#0x7e40
09a672  subc r5,#0x5
09a674  jmpr cc_C,0x09a67c
09a676  calls 0x0e8352
09a67a  rets
09a67c  LAB_09a67c: sub 0xf738,0xff1e
09a680  subc 0xf73a,0xff1e
09a684  rets
09a686  LAB_09a686: mov 0xf738,0xff1c
09a68a  mov 0xf73a,0xff1c
09a68e  rets
*/
