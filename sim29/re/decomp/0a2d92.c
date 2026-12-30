// kwp_did_1621_get @ 0a2d92  (28 bytes)

/* KWP $22 DID 0x1621 getter (table 0x91444[59]): returns high byte of 0xC352 (after reading 0xC350)
    */

undefined1 kwp_did_1621_get(void)

{
  undefined2 uVar1;
  
  uVar1 = v_misf_rev_cnt_32;
  uVar1 = DAT_00c352;
  return (char)((ushort)uVar1 >> 8);
}


/* ---- disassembly ----
0a2d92  mov [-r0],r6
0a2d94  movb RL6,#0x0
0a2d96  mov r4,0xc350
0a2d9a  mov r5,0xc352
0a2d9e  mov r4,r5
0a2da0  shr r4,#0x8
0a2da2  mov r5,0xff1c
0a2da6  orb RL6,RL4
0a2da8  movb RL4,RL6
0a2daa  mov r6,[r0+]
0a2dac  rets
*/
