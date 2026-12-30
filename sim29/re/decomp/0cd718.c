// drv_gear_fault_kl15_init @ 0cd718  (12 bytes)

/* KL15 init (0ddb62): clears VSS/gear/TCU fault summary bits 0xFD5A.13..15 and 0xFD5C.0..1 */

void drv_gear_fault_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xdfff;
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0xbfff;
  uVar1 = v_mon_state_flags;
  v_mon_state_flags = uVar1 & 0x7fff;
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0xfffe;
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0xfffd;
  return;
}


/* ---- disassembly ----
0cd718  bclr 0xfd5a.0xd
0cd71a  bclr 0xfd5a.0xe
0cd71c  bclr 0xfd5a.0xf
0cd71e  bclr 0xfd5c.0x0
0cd720  bclr 0xfd5c.0x1
0cd722  rets
*/
