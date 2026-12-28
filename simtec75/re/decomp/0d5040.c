// sys_flags_fd90_update @ 0d5040  (34 bytes)

/* 10 ms (task 0x22): collects the pump relay samples taken by the 1 ms interrupt (0xFD90), then
   runs output drivers (097f20), switch inputs (096252) and the crank and ignition-key state machine
   (097fb8) */

void sys_flags_fd90_update(void)

{
  __atomic(2);
  v_crk_flags3 = v_crk_flags3 & 0xfe0f |
                 ((v_crk_flags3 & 0x10) >> 4 | (v_crk_flags3 & 0x40) >> 6) << 4 |
                 ((v_crk_flags3 & 0x20) >> 5 | (v_crk_flags3 & 0x80) >> 7 |
                 (v_crk_flags3 & 0x100) >> 8) << 5;
  io_odrv_cyclic();
  io_dig_inputs_sample();
  crk_sync_mgr();
  return;
}


/* ---- disassembly ----
0d5040  bor 0xfd90.0x4,0xfd90.0x6
0d5044  bor 0xfd90.0x5,0xfd90.0x7
0d5048  atomic #0x2
0d504a  bor 0xfd90.0x5,0xfd90.0x8
0d504e  bclr 0xfd90.0x8
0d5050  bclr 0xfd90.0x6
0d5052  bclr 0xfd90.0x7
0d5054  calls 0x097f20
0d5058  calls 0x096252
0d505c  calls 0x097fb8
0d5060  rets
*/
