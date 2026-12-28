// lib_mul_s8_u8_shr7_sat @ 0a48a4  (56 bytes)

/* s8 a * u8 b >> 7 toward zero -> s8 saturated (128 = x1.0) */

ushort lib_mul_s8_u8_shr7_sat(char param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = (ushort)param_1;
  if ((uVar2 & 0x80) != 0) {
    uVar1 = -uVar2 * (param_2 & 0xff);
    uVar2 = uVar1 >> 7;
    if ((uVar2 & 0x80) != 0) {
      return CONCAT11((byte)(uVar1 >> 0xf),0x80);
    }
    return -uVar2;
  }
  uVar2 = uVar2 * (param_2 & 0xff);
  uVar1 = uVar2 >> 7;
  if ((uVar1 & 0x80) != 0) {
    return CONCAT11((byte)(uVar2 >> 0xf),0x7f);
  }
  return uVar1;
}


/* ---- disassembly ----
0a48a4  mov r4,r12
0a48a6  movbs r12,RL4
0a48a8  mov r4,r13
0a48aa  movbz r13,RL4
0a48ac  jnb r12.0x7,0x0a48c8
0a48b0  neg r12
0a48b2  mulu r12,r13
0a48b4  mov r4,0xfe0e
0a48b8  shr r4,#0x7
0a48ba  jb r4.0x7,0x0a48c2
0a48be  neg r4
0a48c0  rets
0a48c2  LAB_0a48c2: movb RL4,#0x80
0a48c6  rets
0a48c8  LAB_0a48c8: mulu r12,r13
0a48ca  mov r4,0xfe0e
0a48ce  shr r4,#0x7
0a48d0  jb r4.0x7,0x0a48d6
0a48d4  rets
0a48d6  LAB_0a48d6: movb RL4,#0x7f
0a48da  rets
*/
