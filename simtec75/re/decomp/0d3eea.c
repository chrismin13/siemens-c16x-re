// sys_variant_check @ 0d3eea  (78 bytes)

/* validates program byte 0x90110 (0xFF on O758301C -> fails, FD74.7=0, CE0C|=0x10) against
   {0x16,0x18,0x20,0x22} and cal 0x7007F/0x70080 nibbles unless 0x9004C==0xA8 */

byte sys_variant_check(byte param_1)

{
  v_crk_flags2 = v_crk_flags2 & 0xff7f;
  if ((param_1 == 0x16) || (param_1 == 0x18)) {
    v_crk_flags2 = v_crk_flags2 | 0x80;
  }
  else if ((param_1 != 0x20) && (param_1 != 0x22)) {
    param_1 = 0;
  }
  if ((DAT_09004c != -0x58) && ((byte)(c_variant_id_hi << 4 | c_variant_id_lo & 0xf) != param_1)) {
    param_1 = 0;
  }
  return param_1;
}


/* ---- disassembly ----
0d3eea  mov r1,r12
0d3eec  bclr 0xfd8e.0x7
0d3eee  cmpb RL1,#0x16
0d3ef2  jmpr cc_EQ,0x0d3f08
0d3ef4  cmpb RL1,#0x18
0d3ef8  jmpr cc_EQ,0x0d3f08
0d3efa  cmpb RL1,#0x20
0d3efe  jmpr cc_EQ,0x0d3f0e
0d3f00  cmpb RL1,#0x22
0d3f04  jmpr cc_EQ,0x0d3f0e
0d3f06  jmpr cc_UC,0x0d3f0c
0d3f08  LAB_0d3f08: bset 0xfd8e.0x7
0d3f0a  jmpr cc_UC,0x0d3f0e
0d3f0c  LAB_0d3f0c: movb RL1,#0x0
0d3f0e  LAB_0d3f0e: movb RL2,0x804c
0d3f12  cmpb RL2,#0xa8
0d3f16  jmpr cc_EQ,0x0d3f34
0d3f18  movbz r12,0x7f
0d3f1c  and r12,#0xf
0d3f20  shl r12,#0x4
0d3f22  movb RL3,0x80
0d3f26  and r3,#0xf
0d3f2a  or r12,r3
0d3f2c  movbz r13,RL1
0d3f2e  cmp r12,r13
0d3f30  jmpr cc_EQ,0x0d3f34
0d3f32  movb RL1,#0x0
0d3f34  LAB_0d3f34: movb RL4,RL1
0d3f36  rets
*/
