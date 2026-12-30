// can2_ccp_dto_build @ 0e413e  (106 bytes)

/* Builds CCP DTO TX request block 0xE6C0 (code 0x26, msg 1 = 0x7EA, buf 0xE574, copies 8 response
   bytes from 0xE56A..0xE571) */

void can2_ccp_dto_build(void)

{
  undefined1 uVar1;
  
  DAT_00e6c0 = 0x26;
  DAT_00e6c2 = 1;
  DAT_00e6c4 = 0xe574;
  DAT_00e574 = 0;
  DAT_00e576 = 1;
  uVar1 = v_ccp_dto_buf;
  DAT_00e577 = uVar1;
  uVar1 = DAT_00e56b;
  DAT_00e578 = uVar1;
  uVar1 = DAT_00e56c;
  DAT_00e579 = uVar1;
  uVar1 = DAT_00e56d;
  DAT_00e57a = uVar1;
  uVar1 = DAT_00e56e;
  DAT_00e57b = uVar1;
  uVar1 = DAT_00e56f;
  DAT_00e57c = uVar1;
  uVar1 = DAT_00e570;
  DAT_00e57d = uVar1;
  uVar1 = DAT_00e571;
  DAT_00e57e = uVar1;
  DAT_00e57f = 5;
  return;
}


/* ---- disassembly ----
0e413e  movb RL4,#0x26
0e4142  movb 0xe6c0,RL4
0e4146  movb RL5,#0x1
0e4148  movb 0xe6c2,RL5
0e414c  mov r4,#0xe574
0e4150  mov 0xe6c4,r4
0e4154  mov r5,#0x0
0e4156  mov 0xe574,r5
0e415a  movb RL4,#0x1
0e415c  movb 0xe576,RL4
0e4160  movb RL5,0xe56a
0e4164  movb 0xe577,RL5
0e4168  movb RL3,0xe56b
0e416c  movb 0xe578,RL3
0e4170  movb RL2,0xe56c
0e4174  movb 0xe579,RL2
0e4178  movb RL1,0xe56d
0e417c  movb 0xe57a,RL1
0e4180  movb RL4,0xe56e
0e4184  movb 0xe57b,RL4
0e4188  movb RL4,0xe56f
0e418c  movb 0xe57c,RL4
0e4190  movb RL4,0xe570
0e4194  movb 0xe57d,RL4
0e4198  movb RL4,0xe571
0e419c  movb 0xe57e,RL4
0e41a0  movb RL4,#0x5
0e41a2  movb 0xe57f,RL4
0e41a6  rets
*/
