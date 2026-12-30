// fuel_post_inj_ticks_10ms @ 0d3a0e  (60 bytes)

/* 10 ms (0d3c3a): scales cal 0xF2016 by 0.75 -> T1 ticks in 0xF8DA (or 0xFFFF during cranking
   0xFD30.9 or 0xFD80.6) */

ushort fuel_post_inj_ticks_10ms(void)

{
  ushort uVar1;
  ushort in_r5;
  
  uVar1 = v_tq_flags_a;
  if (((uVar1 & 0x40) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)) {
    if (DAT_0f2016 < 0xaaaa) {
      DAT_00f8da = (ushort)((uint)DAT_0f2016 * 0xc000) >> 0xf |
                   (short)((uint)DAT_0f2016 * 0xc000 >> 0x10) << 1;
      return DAT_0f2016 / 0xaaab;
    }
    DAT_00f8da = 0xffff;
    return in_r5;
  }
  DAT_00f8da = 0xffff;
  return in_r5;
}


/* ---- disassembly ----
0d3a0e  jb 0xfd80.0x6,0x0d3a44
0d3a12  jb 0xfd30.0x9,0x0d3a44
0d3a16  mov r4,0x2016
0d3a1a  cmp r4,#0xaaa9
0d3a1e  jmpr cc_UGT,0x0d3a3e
0d3a20  mov r2,#0xc000
0d3a24  mulu r4,r2
0d3a26  mov r5,0xfe0c
0d3a2a  mov r4,0xfe0e
0d3a2e  mov r2,r5
0d3a30  shr r4,#0xf
0d3a32  shr r5,#0xf
0d3a34  shl r2,#0x1
0d3a36  or r4,r2
0d3a38  mov 0xf8da,r4
0d3a3c  rets
0d3a3e  LAB_0d3a3e: mov 0xf8da,0xff1e
0d3a42  rets
0d3a44  LAB_0d3a44: mov 0xf8da,0xff1e
0d3a48  rets
*/
