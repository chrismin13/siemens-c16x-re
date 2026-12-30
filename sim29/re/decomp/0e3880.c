// can2_err_indication @ 0e3880  (98 bytes)

/* CAN2 error/bus-off ISR event handler: maps flag bit 2 -> code 3 (bus-off) or bit 3 -> code 0
   (wake) into request 0x11 -> can2_il_request 0e3216; else counts 0xE3F9 (S75 09beb6) */

undefined2 can2_err_indication(short param_1)

{
  ushort uVar1;
  char cVar2;
  
  DAT_00e512 = 0x11;
  uVar1 = CC11IC;
  CC11IC = uVar1 & 0xffbf;
  uVar1 = param_1 + 2;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 4) == 0) {
    if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 8) == 0) {
      cVar2 = DAT_00e3f9;
      DAT_00e3f9 = cVar2 + '\x01';
    }
    else {
      DAT_00e514 = 0;
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xf7;
    }
  }
  else {
    DAT_00e514 = 3;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xfb;
  }
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  can2_il_request(0xe512);
  return 0;
}


/* ---- disassembly ----
0e3880  mov [-r0],r9
0e3882  mov [-r0],r6
0e3884  mov r9,r12
0e3886  movb RL4,#0x11
0e388a  movb 0xe512,RL4
0e388e  extr #0x1
0e3890  bclr 0xff8e.0x6
0e3892  mov r6,r9
0e3894  add r6,#0x2
0e3896  movb RL5,[r6]
0e3898  movbz r4,RL5
0e389a  and r4,#0x4
0e389c  cmp r4,#0x0
0e389e  jmpr cc_EQ,0x0e38b0
0e38a0  movb RL4,#0x3
0e38a2  movb 0xe514,RL4
0e38a6  movb RL5,[r6]
0e38a8  andb RL5,#0xfb
0e38ac  movb [r6],RL5
0e38ae  jmpr cc_UC,0x0e38ce
0e38b0  LAB_0e38b0: movb RL4,[r6]
0e38b2  movbz r4,RL4
0e38b4  and r4,#0x8
0e38b8  cmp r4,#0x0
0e38ba  jmpr cc_EQ,0x0e38ca
0e38bc  movb 0xe514,0xff1c
0e38c0  movb RL4,[r6]
0e38c2  andb RL4,#0xf7
0e38c6  movb [r6],RL4
0e38c8  jmpr cc_UC,0x0e38ce
0e38ca  LAB_0e38ca: subb 0xe3f9,0xff1e
0e38ce  LAB_0e38ce: extr #0x1
0e38d0  bset 0xff8e.0x6
0e38d2  mov r12,#0xe512
0e38d6  calls 0x0e3216
0e38da  movb RL4,#0x0
0e38dc  mov r6,[r0+]
0e38de  mov r9,[r0+]
0e38e0  rets
*/
