// obd_rdy_byte_c @ 0bdaf2  (42 bytes)

/* OBD-II Mode $01 PID $01 byte C: reads readiness word 0xF688/0xF68A via 0afa92, stores low byte of
   0xF68A */

undefined2 obd_rdy_byte_c(ushort param_1)

{
  undefined2 uVar1;
  char extraout_RL4;
  undefined2 uVar2;
  
  uVar2 = obd_readiness_compute();
  DAT_00e1b1 = extraout_RL4;
  if (extraout_RL4 == '\x01') {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar2 = v_obd_rdy_lo;
    uVar1 = v_obd_rdy_hi;
    uVar2 = 0;
    *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) = (char)uVar1;
  }
  return uVar2;
}


/* ---- disassembly ----
0bdaf2  mov [-r0],r9
0bdaf4  mov r9,r12
0bdaf6  calls 0x0afa92
0bdafa  movb 0xe1b1,RL4
0bdafe  cmpb RL4,#0x1
0bdb00  jmpr cc_EQ,0x0bdb14
0bdb02  mov r4,0xf688
0bdb06  mov r5,0xf68a
0bdb0a  mov r4,r5
0bdb0c  mov r5,0xff1c
0bdb10  movb [r9],RL4
0bdb12  jmpr cc_UC,0x0bdb18
0bdb14  LAB_0bdb14: movb RL4,#0x0
0bdb16  movb [r9],RL4
0bdb18  LAB_0bdb18: mov r9,[r0+]
0bdb1a  rets
*/
