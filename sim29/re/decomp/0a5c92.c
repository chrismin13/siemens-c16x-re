// can_tx_4f3_cfg_c @ 0a5c92  (66 bytes)

/* CAN1 TX 0x4F3 (1000 ms, 8B, table 0x912D0[10]): broadcasts 8 VID/config bytes from 0xF0058 and
   0xF005A..0xF0060 (all 0xFF in stock 7M51BBC) */

void can_tx_4f3_cfg_c(void)

{
  DAT_00c938 = DAT_0f0058;
  DAT_00c939 = DAT_0f005a;
  DAT_00c93a = DAT_0f005b;
  DAT_00c93b = DAT_0f005c;
  DAT_00c93c = DAT_0f005d;
  DAT_00c93d = DAT_0f005e;
  DAT_00c93e = DAT_0f005f;
  DAT_00c93f = DAT_0f0060;
  return;
}


/* ---- disassembly ----
0a5c92  movb RL4,0x58
0a5c96  movb 0xc938,RL4
0a5c9a  movb RL5,0x5a
0a5c9e  movb 0xc939,RL5
0a5ca2  movb RL3,0x5b
0a5ca6  movb 0xc93a,RL3
0a5caa  movb RL2,0x5c
0a5cae  movb 0xc93b,RL2
0a5cb2  movb RL1,0x5d
0a5cb6  movb 0xc93c,RL1
0a5cba  movb RL4,0x5e
0a5cbe  movb 0xc93d,RL4
0a5cc2  movb RL4,0x5f
0a5cc6  movb 0xc93e,RL4
0a5cca  movb RL4,0x60
0a5cce  movb 0xc93f,RL4
0a5cd2  rets
*/
