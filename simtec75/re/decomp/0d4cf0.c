// sys_cal_id_check @ 0d4cf0  (78 bytes)

/* compares cal bytes 0x70008..0x7000D with program 0x90056..0x9005B; mismatch sets 0xCE0C.0 */

void sys_cal_id_check(void)

{
  if ((((DAT_070007._1_1_ == DAT_090056) && (DAT_070009 == DAT_090057)) &&
      ((char)DAT_07000a == DAT_090058)) &&
     (((DAT_07000a._1_1_ == DAT_090059 && (DAT_07000c == DAT_09005a)) &&
      ((char)DAT_07000d == DAT_09005b)))) {
    v_sys_mode = v_sys_mode & 0xfe;
    return;
  }
  v_sys_mode = v_sys_mode | 1;
  return;
}


/* ---- disassembly ----
0d4cf0  movb RL1,0x8
0d4cf4  cmpb RL1,0x8056
0d4cf8  jmpr cc_NE,0x0d4d36
0d4cfa  movb RL2,0x9
0d4cfe  cmpb RL2,0x8057
0d4d02  jmpr cc_NE,0x0d4d36
0d4d04  movb RL3,0xa
0d4d08  cmpb RL3,0x8058
0d4d0c  jmpr cc_NE,0x0d4d36
0d4d0e  movb RL4,0xb
0d4d12  cmpb RL4,0x8059
0d4d16  jmpr cc_NE,0x0d4d36
0d4d18  movb RL5,0xc
0d4d1c  cmpb RL5,0x805a
0d4d20  jmpr cc_NE,0x0d4d36
0d4d22  movb RL1,0xd
0d4d26  cmpb RL1,0x805b
0d4d2a  jmpr cc_NE,0x0d4d36
0d4d2c  movb RL1,#0xfe
0d4d30  andb 0xce0c,RL1
0d4d34  rets
0d4d36  LAB_0d4d36: movb RL1,#0x1
0d4d38  orb 0xce0c,RL1
0d4d3c  rets
*/
