// lib_sub_u8_sat_s8 @ 0a4e06  (36 bytes)

/* u8 a - u8 b -> s8, clamp -128..127 */

ushort lib_sub_u8_sat_s8(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = (param_1 & 0xff) - (param_2 & 0xff);
  if (!(bool)((byte)(uVar1 >> 8) & 1 ^ (byte)((uVar1 & 0x80) >> 7))) {
    return uVar1;
  }
  if ((uVar1 & 0x100) != 0) {
    return 0x80;
  }
  return 0x7f;
}


/* ---- disassembly ----
0a4e06  mov r4,r12
0a4e08  movbz r12,RL4
0a4e0a  mov r4,r13
0a4e0c  movbz r13,RL4
0a4e0e  sub r12,r13
0a4e10  bcmp r12.0x8,r12.0x7
0a4e14  jmpr cc_N,0x0a4e1a
0a4e16  mov r4,r12
0a4e18  rets
0a4e1a  LAB_0a4e1a: jb r12.0x8,0x0a4e24
0a4e1e  movb RL4,#0x7f
0a4e22  rets
0a4e24  LAB_0a4e24: movb RL4,#0x80
0a4e28  rets
*/
