// io_odrvB_cfg_check2 @ 095b18  (190 bytes)

/* Same as 094f2a for chip B: compares two configuration bytes with F982. Only effective at start-up
   (094ff2) */

ushort io_odrvB_cfg_check2(ushort param_1,ushort param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = (byte)param_1;
  bVar2 = (byte)param_2;
  return ((short)(param_2 & 0x80) >> 1 | (short)(param_2 & 0x40) >> 2 | (short)(param_2 & 0x20) >> 3
          | (short)(param_2 & 0x10) >> 4 |
          ((short)(param_1 & 0x80) >> 1 | (short)(param_1 & 0x40) >> 2 |
           (short)(param_1 & 0x20) >> 3 | (short)(param_1 & 0x10) >> 4) << 8 |
         (ushort)(byte)((bVar2 & 8) << 3 | (bVar2 & 4) << 2 | (bVar2 & 2) << 1 | bVar2 & 1) << 1 |
         (ushort)(byte)((bVar1 & 8) << 3 | (bVar1 & 4) << 2 | (bVar1 & 2) << 1 | bVar1 & 1) << 9) ^
         DAT_00f982;
}


/* ---- disassembly ----
095b18  mov [-r0],r6
095b1a  mov r1,r13
095b1c  mov r2,r12
095b1e  movb RL3,RL2
095b20  andb RL3,#0x8
095b24  movbz r3,RL3
095b26  shl r3,#0x3
095b28  movb RL4,RL2
095b2a  andb RL4,#0x4
095b2c  movbz r4,RL4
095b2e  shl r4,#0x2
095b30  orb RL3,RL4
095b32  movb RL4,RL2
095b34  andb RL4,#0x2
095b36  movbz r4,RL4
095b38  shl r4,#0x1
095b3a  orb RL3,RL4
095b3c  movb RL4,RL2
095b3e  andb RL4,#0x1
095b40  orb RL3,RL4
095b42  movb RL4,RL2
095b44  and r4,#0x80
095b48  ashr r4,#0x1
095b4a  movb RL5,RL2
095b4c  and r5,#0x40
095b50  ashr r5,#0x2
095b52  or r4,r5
095b54  movb RL5,RL2
095b56  and r5,#0x20
095b5a  ashr r5,#0x3
095b5c  or r4,r5
095b5e  and r2,#0x10
095b62  ashr r2,#0x4
095b64  or r4,r2
095b66  movb RL2,RL4
095b68  movb RL6,RL1
095b6a  andb RL6,#0x8
095b6e  movbz r6,RL6
095b70  shl r6,#0x3
095b72  movb RL4,RL1
095b74  andb RL4,#0x4
095b76  movbz r4,RL4
095b78  shl r4,#0x2
095b7a  orb RL6,RL4
095b7c  movb RL4,RL1
095b7e  andb RL4,#0x2
095b80  movbz r4,RL4
095b82  shl r4,#0x1
095b84  orb RL6,RL4
095b86  movb RL4,RL1
095b88  andb RL4,#0x1
095b8a  orb RL6,RL4
095b8c  movb RL4,RL1
095b8e  and r4,#0x80
095b92  ashr r4,#0x1
095b94  movb RL5,RL1
095b96  and r5,#0x40
095b9a  ashr r5,#0x2
095b9c  or r4,r5
095b9e  movb RL5,RL1
095ba0  and r5,#0x20
095ba4  ashr r5,#0x3
095ba6  or r4,r5
095ba8  and r1,#0x10
095bac  ashr r1,#0x4
095bae  or r4,r1
095bb0  movb RL1,RL4
095bb2  movbz r12,RL2
095bb4  shl r12,#0x8
095bb6  movbz r4,RL1
095bb8  or r4,r12
095bba  and r4,#0x5555
095bbe  movbz r12,RL6
095bc0  shl r12,#0x1
095bc2  movbz r13,RL3
095bc4  shl r13,#0x9
095bc6  or r12,r13
095bc8  and r12,#0xaaaa
095bcc  or r4,r12
095bce  xor r4,0xf982
095bd2  mov r6,[r0+]
095bd4  rets
*/
