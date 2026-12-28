// lib_mul_s16_u8_shr7_sat @ 0a4996  (68 bytes)

/* s16 a * u8 b >> 7 toward zero, saturated (128 = x1.0) */

ushort lib_mul_s16_u8_shr7_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  int iVar2;
  
  if ((param_1 & 0x8000) != 0) {
    iVar2 = (uint)-param_1 * (uint)(param_2 & 0xff);
    uVar1 = (short)((uint)iVar2 >> 0x10) << 9;
    if ((uVar1 & 0x8000) != 0) {
      return 0x8000;
    }
    return -((ushort)iVar2 >> 7 | uVar1);
  }
  iVar2 = (uint)(param_2 & 0xff) * (uint)param_1;
  uVar1 = (short)((uint)iVar2 >> 0x10) << 9;
  if ((uVar1 & 0x8000) != 0) {
    return 0x7fff;
  }
  return (ushort)iVar2 >> 7 | uVar1;
}


/* ---- disassembly ----
0a4996  mov r4,r13
0a4998  movbz r13,RL4
0a499a  jnb r12.0xf,0x0a49be
0a499e  neg r12
0a49a0  mulu r12,r13
0a49a2  mov r5,0xfe0c
0a49a6  mov r4,0xfe0e
0a49aa  shr r4,#0x7
0a49ac  shl r5,#0x9
0a49ae  or r4,r5
0a49b0  jb r4.0xf,0x0a49b8
0a49b4  neg r4
0a49b6  rets
0a49b8  LAB_0a49b8: mov r4,#0x8000
0a49bc  rets
0a49be  LAB_0a49be: mulu r13,r12
0a49c0  mov r5,0xfe0c
0a49c4  mov r4,0xfe0e
0a49c8  shr r4,#0x7
0a49ca  shl r5,#0x9
0a49cc  or r4,r5
0a49ce  jb r4.0xf,0x0a49d4
0a49d2  rets
0a49d4  LAB_0a49d4: mov r4,#0x7fff
0a49d8  rets
*/
