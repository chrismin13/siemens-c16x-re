// lib_add_u16_s16_sat_u16 @ 0984de  (20 bytes)

/* u16 a + s16 b -> u16, clamp 0..0xFFFF */

short lib_add_u16_s16_sat_u16(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = PSW;
  if ((bool)((byte)(param_2 >> 0xf) ^ (byte)((uVar1 & 2) >> 1))) {
    return (short)(in_r4 & 0x7fff | (param_2 >> 0xf ^ 1) << 0xf) >> 0xf;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0984de  add r12,r13
0984e0  bcmp r13.0xf,0xff10.0x1
0984e4  jmpr cc_N,0x0984ea
0984e6  mov r4,r12
0984e8  rets
0984ea  LAB_0984ea: bmovn r4.0xf,r13.0xf
0984ee  ashr r4,#0xf
0984f0  rets
*/
