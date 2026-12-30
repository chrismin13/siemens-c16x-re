// lib_rt_mul_32x32 @ 0df5ea  (32 bytes)

/* Tasking C166 runtime 32x32->32-bit multiply: R5:R4 = R5:R4 * R11:R10 */

undefined4 lib_rt_mul_32x32(void)

{
  ushort in_r4;
  short in_r5;
  short sVar1;
  ushort in_r10;
  short in_r11;
  
  if (in_r5 == 0) {
    sVar1 = 0;
  }
  else {
    sVar1 = in_r5 * in_r10;
  }
  if (in_r11 != 0) {
    sVar1 = sVar1 + in_r11 * in_r4;
  }
  return CONCAT22(sVar1 + (short)((uint)in_r4 * (uint)in_r10 >> 0x10),
                  (short)((uint)in_r4 * (uint)in_r10));
}


/* ---- disassembly ----
0df5ea  or r5,r5
0df5ec  jmpr cc_EQ,0x0df5f4
0df5ee  mulu r5,r10
0df5f0  mov r5,0xfe0e
0df5f4  LAB_0df5f4: or r11,r11
0df5f6  jmpr cc_EQ,0x0df5fe
0df5f8  mulu r11,r4
0df5fa  add r5,0xfe0e
0df5fe  LAB_0df5fe: mulu r4,r10
0df600  add r5,0xfe0c
0df604  mov r4,0xfe0e
0df608  rets
*/
