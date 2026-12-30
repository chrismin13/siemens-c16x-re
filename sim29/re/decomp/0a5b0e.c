// can_tx_4f0_cfg_a @ 0a5b0e  (156 bytes)

/* CAN1 TX 0x4F0 (1000 ms, 6B, table 0x912D0[8]): broadcasts PCM config/variant ID A from cal
   0xF187F..0xF1887 + byte5 override 0xF188D (0x40 in Morgan/Caterham, 0 in Focus) or runtime
   0xE38F/90 */

void can_tx_4f0_cfg_a(void)

{
  char cVar1;
  
  DAT_00c938 = DAT_0f1883;
  DAT_00c939 = DAT_0f1885 << 3 | DAT_0f1886 & 7;
  DAT_00c93a = DAT_0f187f << 4 | DAT_0f1884 & 0xf;
  DAT_00c93b = DAT_0f1887;
  DAT_00c93c = DAT_0f1882;
  if (DAT_0f2237 != '\0') {
    DAT_00c93d = c_can_4f0_b5_ovr;
    return;
  }
  cVar1 = DAT_00e38f;
  if (cVar1 == '\x01') {
    DAT_00c93d = 0x40;
    return;
  }
  cVar1 = DAT_00e38f;
  if ((cVar1 == '\x02') && (cVar1 = DAT_00e390, cVar1 != '\x03')) {
    DAT_00c93d = 0x41;
    return;
  }
  cVar1 = DAT_00e38f;
  if ((cVar1 == '\x02') && (cVar1 = DAT_00e390, cVar1 == '\x03')) {
    DAT_00c93d = 0x42;
    return;
  }
  DAT_00c93d = 0;
  return;
}


/* ---- disassembly ----
0a5b0e  movb RL4,0x1883
0a5b12  movb 0xc938,RL4
0a5b16  movbz r4,0x1885
0a5b1a  shl r4,#0x3
0a5b1c  movb RL5,0x1886
0a5b20  andb RL5,#0x7
0a5b22  orb RL4,RL5
0a5b24  movb 0xc939,RL4
0a5b28  movbz r4,0x187f
0a5b2c  shl r4,#0x4
0a5b2e  movb RL5,0x1884
0a5b32  andb RL5,#0xf
0a5b36  orb RL4,RL5
0a5b38  movb 0xc93a,RL4
0a5b3c  movb RL5,0x1887
0a5b40  movb 0xc93b,RL5
0a5b44  movb RL3,0x1882
0a5b48  movb 0xc93c,RL3
0a5b4c  movb RL2,0x2237
0a5b50  cmpb RL2,#0x0
0a5b52  jmpr cc_EQ,0x0a5b5e
0a5b54  movb RL1,0x188d
0a5b58  movb 0xc93d,RL1
0a5b5c  rets
0a5b5e  LAB_0a5b5e: movb RL4,0xe38f
0a5b62  cmpb RL4,#0x1
0a5b64  jmpr cc_NE,0x0a5b70
0a5b66  movb RL5,#0x40
0a5b6a  movb 0xc93d,RL5
0a5b6e  rets
0a5b70  LAB_0a5b70: movb RL4,0xe38f
0a5b74  cmpb RL4,#0x2
0a5b76  jmpr cc_NE,0x0a5b8a
0a5b78  movb RL5,0xe390
0a5b7c  cmpb RL5,#0x3
0a5b7e  jmpr cc_EQ,0x0a5b8a
0a5b80  movb RL3,#0x41
0a5b84  movb 0xc93d,RL3
0a5b88  rets
0a5b8a  LAB_0a5b8a: movb RL4,0xe38f
0a5b8e  cmpb RL4,#0x2
0a5b90  jmpr cc_NE,0x0a5ba4
0a5b92  movb RL5,0xe390
0a5b96  cmpb RL5,#0x3
0a5b98  jmpr cc_NE,0x0a5ba4
0a5b9a  movb RL3,#0x42
0a5b9e  movb 0xc93d,RL3
0a5ba2  rets
0a5ba4  LAB_0a5ba4: movb 0xc93d,0xff1c
0a5ba8  rets
*/
