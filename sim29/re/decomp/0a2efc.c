// kwp_did_c925_o2_cl @ 0a2efc  (30 bytes)

/* KWP $22 DID 0xC925 getter (table 0x91444[106]): packs upstream/downstream O2 closed-loop status
   flags from 0xCEAA.8 (bit0) & 0xCEDE.0 (bit1) */

byte kwp_did_c925_o2_cl(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = DAT_00ceaa;
  uVar2 = DAT_00cede;
  return (byte)((ushort)uVar1 >> 8) & 1 | (byte)((uVar2 & 1) << 1);
}


/* ---- disassembly ----
0a2efc  mov [-r0],r6
0a2efe  mov r4,0xceaa
0a2f02  and r4,#0x100
0a2f06  shr r4,#0x8
0a2f08  movb RL6,RL4
0a2f0a  mov r4,0xcede
0a2f0e  and r4,#0x1
0a2f10  shl r4,#0x1
0a2f12  orb RL6,RL4
0a2f14  movb RL4,RL6
0a2f16  mov r6,[r0+]
0a2f18  rets
*/
