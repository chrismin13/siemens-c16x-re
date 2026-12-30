// can_rx_flag_set @ 0e5d58  (48 bytes)

/* Sets received-frame flag bit in 0xF9CA bitfield for CAN1 API message index R12 via map table
   0x906B8 */

void can_rx_flag_set(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = *(byte *)((uint3)(param_1 & 0xff) + 0x906b8);
  if (bVar1 != 0xff) {
    uVar2 = (bVar1 >> 3) - 0x636;
    *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
         *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) | (byte)(1 << (ushort)(bVar1 & 7));
  }
  return;
}


/* ---- disassembly ----
0e5d58  mov [-r0],r6
0e5d5a  mov r4,r12
0e5d5c  movbz r4,RL4
0e5d5e  movb RL6,[r4+#0x46b8]
0e5d62  movbz r4,RL6
0e5d64  cmp r4,#0xff
0e5d68  jmpr cc_EQ,0x0e5d84
0e5d6a  movb RL4,#0x7
0e5d6c  andb RL4,RL6
0e5d6e  movbz r4,RL4
0e5d70  mov r5,#0x1
0e5d72  shl r5,r4
0e5d74  mov r4,#0xf9ca
0e5d78  movbz r2,RL6
0e5d7a  shr r2,#0x3
0e5d7c  add r4,r2
0e5d7e  movb RL3,[r4]
0e5d80  orb RL3,RL5
0e5d82  movb [r4],RL3
0e5d84  LAB_0e5d84: mov r6,[r0+]
0e5d86  rets
*/
