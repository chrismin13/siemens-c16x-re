// lib_rt_memcpy_far_to_near @ 0df53c  (64 bytes)

/* Tasking C166 runtime copy R15 bytes from far (page R14 : off R13) to near R12 (temporarily swaps
   DPP0/DPP2) */

void lib_rt_memcpy_far_to_near(ushort param_1,ushort param_2,undefined2 param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar3 = DPP0;
  uVar4 = DPP2;
  if (((param_1 & 0x8000) == 0) && ((param_1 & 0x4000) == 0)) {
    DPP2 = uVar3;
  }
  DPP0 = param_3;
  do {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = *(undefined1 *)((uint3)uVar2 + 0xf0000);
    param_1 = param_1 + 1;
    bVar1 = 1 < param_4;
    param_4 = param_4 - 1;
  } while (bVar1);
  DPP2 = uVar4;
  DPP0 = uVar3;
  return;
}


/* ---- disassembly ----
0df53c  mov r3,r15
0df53e  mov r5,r14
0df540  mov r4,r13
0df542  mov r10,r12
0df544  mov [-r0],r1
0df546  mov [-r0],r2
0df548  mov r1,0xfe00
0df54c  mov r2,0xfe04
0df550  jb r10.0xf,0x0df55e
0df554  jb r10.0xe,0x0df55e
0df558  bset r10.0xf
0df55a  mov 0xfe04,r1
0df55e  LAB_0df55e: mov 0xfe00,r5
0df562  nop
0df564  LAB_0df564: movb [r10],[r4+]
0df566  add r10,#0x1
0df568  cmpd1 r3,#0x1
0df56a  jmpr cc_UGT,0x0df564
0df56c  mov 0xfe04,r2
0df570  mov 0xfe00,r1
0df574  nop
0df576  mov r2,[r0+]
0df578  mov r1,[r0+]
0df57a  rets
*/
