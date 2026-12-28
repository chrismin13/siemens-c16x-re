// can_monitor_msg_enable @ 099a22  (42 bytes)

/* Adds CAN1 message R12 to the supervised messages: sets its bit in 0xF7E0; which bit comes from
   table 0x933E2, 0xFF = not supervised (099a22). Called at network start for message 2 (0x382,
   0b2714) and 3 (0x380, 0b271a). Old name can_flag_set_from_tab */

void can_monitor_msg_enable(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = *(byte *)((uint3)(param_1 & 0xff) + 0x933e2);
  if (bVar1 != 0xff) {
    uVar2 = (bVar1 >> 3) - 0x820;
    *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) | (byte)(1 << (ushort)(bVar1 & 7));
  }
  return;
}


/* ---- disassembly ----
099a22  mov r2,r12
099a24  movbz r12,RL2
099a26  movb RL1,[r12+#0xb3e2]
099a2a  movbz r12,RL1
099a2c  cmp r12,#0xff
099a30  jmpr cc_EQ,0x099a4a
099a32  mov r12,#0xf7e0
099a36  movbz r2,RL1
099a38  shr r2,#0x3
099a3a  add r12,r2
099a3c  andb RL1,#0x7
099a3e  movbz r13,RL1
099a40  mov r1,#0x1
099a42  shl r1,r13
099a44  movb RL2,[r12]
099a46  orb RL2,RL1
099a48  movb [r12],RL2
099a4a  LAB_099a4a: rets
*/
