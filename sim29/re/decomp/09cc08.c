// ac_sm_boot_init @ 09cc08  (10 bytes)

/* Boot init (0dd90c): arms 10 ms soft-timer 2 (0xF7D6=1) for task 0x29 and sets 100 ms divider
   bypass bit 0xFD16.3 */

void ac_sm_boot_init(void)

{
  ushort uVar1;
  
  DAT_00f7d6 = 1;
  uVar1 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar1 | 8;
  return;
}


/* ---- disassembly ----
09cc08  mov r4,#0x1
09cc0a  mov 0xf7d6,r4
09cc0e  bset 0xfd16.0x3
09cc10  rets
*/
