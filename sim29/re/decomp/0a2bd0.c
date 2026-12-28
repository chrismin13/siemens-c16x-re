// FUN_0a2bd0 @ 0a2bd0  (68 bytes)

void FUN_0a2bd0(undefined2 param_1)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = (char)param_1;
  if (cVar2 == '\0') {
    DAT_00c108 = 1;
    DAT_00c05c = 1;
    DAT_00e072 = 0;
    FUN_0bf516(param_1);
  }
  else if ((cVar2 != '\x01') && (cVar2 != '\x02')) {
    return;
  }
  uVar1 = DAT_00fd06;
  DAT_00fd06 = uVar1 & 0xff7f;
  DAT_00c05f = 0;
  DAT_00c05e = 0;
  DAT_00c060 = 0;
  DAT_00c10a = 0;
  DAT_00c10c = 0;
  return;
}


/* ---- disassembly ----
0a2bd0  mov [-r0],r12
0a2bd2  mov r4,r12
0a2bd4  cmpb RL4,#0x0
0a2bd6  jmpr cc_EQ,0x0a2be2
0a2bd8  cmpb RL4,#0x1
0a2bda  jmpr cc_EQ,0x0a2bf6
0a2bdc  cmpb RL4,#0x2
0a2bde  jmpr cc_EQ,0x0a2bf6
0a2be0  jmpr cc_UC,0x0a2c10
0a2be2  LAB_0a2be2: mov r4,#0x1
0a2be4  mov 0xc108,r4
0a2be8  movb RL4,#0x1
0a2bea  movb 0xc05c,RL4
0a2bee  movb 0xe072,0xff1c
0a2bf2  calls 0x0bf516
0a2bf6  LAB_0a2bf6: bclr 0xfd06.0x7
0a2bf8  movb 0xc05f,0xff1c
0a2bfc  movb 0xc05e,0xff1c
0a2c00  movb 0xc060,0xff1c
0a2c04  mov r4,#0x0
0a2c06  mov r5,#0x0
0a2c08  mov 0xc10a,r4
0a2c0c  mov 0xc10c,r5
0a2c10  LAB_0a2c10: add r0,#0x2
0a2c12  rets
*/
