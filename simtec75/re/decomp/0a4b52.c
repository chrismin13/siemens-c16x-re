// lib_mul_u16_shrn_sat @ 0a4b52  (34 bytes)

/* u16 a * u16 b >> n (n=R14 word), clamp 0xFFFF */

undefined4 lib_mul_u16_shrn_sat(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (ushort)((uint)param_1 * (uint)param_2 >> 0x10);
  uVar2 = uVar1 >> param_3;
  if (uVar2 != 0) {
    return CONCAT22(uVar2,0xffff);
  }
  uVar1 = uVar1 << -param_3;
  return CONCAT22(uVar1,(ushort)((uint)param_1 * (uint)param_2) >> param_3 | uVar1);
}


/* ---- disassembly ----
0a4b52  mulu r12,r13
0a4b54  mov r5,0xfe0c
0a4b58  shr r5,r14
0a4b5a  jmpr cc_NE,0x0a4b6e
0a4b5c  mov r5,0xfe0c
0a4b60  mov r4,0xfe0e
0a4b64  shr r4,r14
0a4b66  neg r14
0a4b68  shl r5,r14
0a4b6a  or r4,r5
0a4b6c  rets
0a4b6e  LAB_0a4b6e: mov r4,#0xffff
0a4b72  rets
*/
