// io_starter_relay_wakeup_init @ 0d2626  (24 bytes)

/* KL15-on init (0ddb62): clears latched fault 0xFD72.6 (0d270c), reloads delay 0xE302 (map 9374e),
   sets 0xFD72.4 */

void io_starter_relay_wakeup_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  io_starter_fault_latch_clr();
  uVar2 = v_ect;
  uVar2 = lib_map1d_u8_x8(0x774e,uVar2);
  DAT_00e302 = uVar2;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 | 0x10;
  return;
}


/* ---- disassembly ----
0d2626  calls 0x0d270c
0d262a  mov r12,#0x774e
0d262e  movbz r13,0xe30e
0d2632  calls 0x0979ca
0d2636  movb 0xe302,RL4
0d263a  bset 0xfd72.0x4
0d263c  rets
*/
