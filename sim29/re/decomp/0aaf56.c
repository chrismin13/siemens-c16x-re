// FUN_0aaf56 @ 0aaf56  (120 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0aaf56(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00c9f0;
  if (uVar1 < _DAT_00189e) {
    uVar1 = DAT_00c9f0;
    if (_DAT_00189c < uVar1) {
      uVar4 = FUN_097dbc(0x5ec6,uVar1);
      uVar1 = DAT_00d00a;
      uVar2 = DAT_00d00a;
      if (uVar4 == uVar2 || uVar4 < uVar1) {
        DAT_00ca30 = uVar4;
        DAT_00ca2e = uVar4;
      }
      else {
        uVar3 = DAT_00d00a;
        DAT_00ca2e = uVar3;
        DAT_00ca30 = uVar4;
      }
    }
    else {
      DAT_00e0f0 = 5;
      DAT_00ca34 = _DAT_001e1c;
      DAT_00ca32 = _DAT_001ea0;
      DAT_00ca30 = 0;
      DAT_00ca2e = 0;
    }
  }
  else {
    uVar3 = FUN_097dbc(0x5ec6,uVar1);
    DAT_00ca2e = uVar3;
    DAT_00ca30 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0aaf56  mov [-r0],r9
0aaf58  mov r4,0xc9f0
0aaf5c  cmp r4,0x189e
0aaf60  jmpr cc_C,0x0aaf76
0aaf62  mov r12,#0x5ec6
0aaf66  mov r13,r4
0aaf68  calls 0x097dbc
0aaf6c  mov 0xca2e,r4
0aaf70  mov 0xca30,r4
0aaf74  jmpr cc_UC,0x0aafca
0aaf76  LAB_0aaf76: mov r4,0xc9f0
0aaf7a  cmp r4,0x189c
0aaf7e  jmpr cc_ULE,0x0aafac
0aaf80  mov r12,#0x5ec6
0aaf84  mov r13,r4
0aaf86  calls 0x097dbc
0aaf8a  mov r9,r4
0aaf8c  cmp r9,0xd00a
0aaf90  jmpr cc_ULE,0x0aafa0
0aaf92  mov r4,0xd00a
0aaf96  mov 0xca2e,r4
0aaf9a  mov 0xca30,r9
0aaf9e  jmpr cc_UC,0x0aafca
0aafa0  LAB_0aafa0: mov 0xca30,r9
0aafa4  mov r4,r9
0aafa6  mov 0xca2e,r4
0aafaa  jmpr cc_UC,0x0aafca
0aafac  LAB_0aafac: movb RL4,#0x5
0aafae  movb 0xe0f0,RL4
0aafb2  mov r4,0x1e1c
0aafb6  mov 0xca34,r4
0aafba  mov r5,0x1ea0
0aafbe  mov 0xca32,r5
0aafc2  mov 0xca30,0xff1c
0aafc6  mov 0xca2e,0xff1c
0aafca  LAB_0aafca: mov r9,[r0+]
0aafcc  rets
*/
