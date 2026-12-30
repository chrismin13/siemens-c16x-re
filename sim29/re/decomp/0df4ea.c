// lib_rt_ashr_s32_mem @ 0df4ea  (60 bytes)

/* Tasking C166 runtime in-place signed 32-bit arithmetic right shift: *(s32*)R4 >>= R10 */

void lib_rt_ashr_s32_mem(void)

{
  ushort *in_r4;
  ushort uVar1;
  short sVar2;
  ushort in_r10;
  
  sVar2 = *(short *)((uint3)((ushort)(in_r4 + 1) & 0x3fff) + 0xf0000);
  uVar1 = *in_r4;
  if (in_r10 != 0) {
    if (in_r10 < 0x10) {
      uVar1 = uVar1 >> in_r10 | sVar2 << 0x10 - in_r10;
      sVar2 = sVar2 >> in_r10;
    }
    else {
      uVar1 = sVar2 >> in_r10 - 0x10;
      sVar2 = 0;
      if ((short)uVar1 < 0) {
        sVar2 = -1;
      }
    }
  }
  *(short *)((uint3)((ushort)(in_r4 + 1) & 0x3fff) + 0xf0000) = sVar2;
  *(ushort *)((uint3)((ushort)in_r4 & 0x3fff) + 0xf0000) = uVar1;
  return;
}


/* ---- disassembly ----
0df4ea  mov r3,r4
0df4ec  mov r5,[r4+#0x2]
0df4f0  mov r4,[r4]
0df4f2  or r10,r10
0df4f4  jmpr cc_EQ,0x0df51e
0df4f6  cmp r10,#0x10
0df4fa  jmpr cc_C,0x0df50e
0df4fc  sub r10,#0x10
0df500  mov r4,r5
0df502  mov r5,#0x0
0df504  ashr r4,r10
0df506  jmpr cc_NN,0x0df51e
0df508  mov r5,0xff1e
0df50c  jmpr cc_UC,0x0df51e
0df50e  LAB_0df50e: mov r2,r5
0df510  shr r4,r10
0df512  ashr r5,r10
0df514  neg r10
0df516  add r10,#0x10
0df51a  shl r2,r10
0df51c  or r4,r2
0df51e  LAB_0df51e: mov [r3+#0x2],r5
0df522  mov [r3],r4
0df524  rets
*/
