// lib_add_sat_s8 @ 0a4232  (36 bytes)

/* s8 a + s8 b, clamp -128..127 */

ushort lib_add_sat_s8(char param_1,char param_2)

{
  ushort uVar1;
  
  uVar1 = (short)param_1 + (short)param_2;
  if (!(bool)((byte)(uVar1 >> 8) & 1 ^ (byte)((uVar1 & 0x80) >> 7))) {
    return uVar1;
  }
  if ((uVar1 & 0x80) != 0) {
    return 0x7f;
  }
  return 0x80;
}


/* ---- disassembly ----
0a4232  mov r4,r12
0a4234  movbs r12,RL4
0a4236  mov r4,r13
0a4238  movbs r13,RL4
0a423a  add r12,r13
0a423c  bcmp r12.0x8,r12.0x7
0a4240  jmpr cc_N,0x0a4246
0a4242  mov r4,r12
0a4244  rets
0a4246  LAB_0a4246: jb r12.0x7,0x0a4250
0a424a  movb RL4,#0x80
0a424e  rets
0a4250  LAB_0a4250: movb RL4,#0x7f
0a4254  rets
*/
