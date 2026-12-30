// lib_rt_memcpy_huge_to_near @ 0df57c  (88 bytes)

/* Tasking C166 runtime copy R15 bytes from huge (seg R14 : off R13) across 16 KB page boundaries to
   near R12 */

void lib_rt_memcpy_huge_to_near(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  uVar3 = DPP0;
  uVar5 = DPP2;
  if (((param_1 & 0x8000) == 0) && ((param_1 & 0x4000) == 0)) {
    DPP2 = uVar3;
  }
  uVar6 = param_2 & 0x3fff;
  DPP0 = param_3 << 2 | (param_2 & 0x4000) >> 0xe | (param_2 >> 0xf) << 1;
  do {
    uVar2 = uVar6 & 0x3fff;
    uVar6 = uVar6 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = *(undefined1 *)((uint3)uVar2 + 0xf0000);
    param_1 = param_1 + 1;
    if ((uVar6 & 0x4000) != 0) {
      sVar4 = DPP0;
      DPP0 = sVar4 + 1;
      uVar6 = 0;
    }
    bVar1 = 1 < param_4;
    param_4 = param_4 - 1;
  } while (bVar1);
  DPP2 = uVar5;
  DPP0 = uVar3;
  return;
}


/* ---- disassembly ----
0df57c  mov r3,r15
0df57e  mov r5,r14
0df580  mov r4,r13
0df582  mov r10,r12
0df584  mov [-r0],r1
0df586  mov [-r0],r2
0df588  mov r1,0xfe00
0df58c  mov r2,0xfe04
0df590  jb r10.0xf,0x0df59e
0df594  jb r10.0xe,0x0df59e
0df598  bset r10.0xf
0df59a  mov 0xfe04,r1
0df59e  LAB_0df59e: shl r5,#0x2
0df5a0  bmov r5.0x0,r4.0xe
0df5a4  bmov r5.0x1,r4.0xf
0df5a8  and r4,#0x3fff
0df5ac  mov 0xfe00,r5
0df5b0  nop
0df5b2  LAB_0df5b2: movb [r10],[r4+]
0df5b4  add r10,#0x1
0df5b6  jnb r4.0xe,0x0df5c0
0df5ba  add 0xfe00,#0x1
0df5be  and r4,#0x0
0df5c0  LAB_0df5c0: cmpd1 r3,#0x1
0df5c2  jmpr cc_UGT,0x0df5b2
0df5c4  mov 0xfe04,r2
0df5c8  mov 0xfe00,r1
0df5cc  nop
0df5ce  mov r2,[r0+]
0df5d0  mov r1,[r0+]
0df5d2  rets
*/
