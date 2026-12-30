// obd_rdy_byte_d @ 0bdb1c  (32 bytes)

/* OBD-II Mode $01 PID $01 byte D: reads readiness word 0xF688/0xF68A via 0afa92, stores low byte of
   0xF688 */

void obd_rdy_byte_d(ushort param_1)

{
  undefined1 uVar1;
  char cVar2;
  
  cVar2 = obd_readiness_compute();
  DAT_00e1b1 = cVar2;
  if (cVar2 == '\x01') {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar1 = v_obd_rdy_lo._0_1_;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar1;
  }
  return;
}


/* ---- disassembly ----
0bdb1c  mov [-r0],r9
0bdb1e  mov r9,r12
0bdb20  calls 0x0afa92
0bdb24  movb 0xe1b1,RL4
0bdb28  cmpb RL4,#0x1
0bdb2a  jmpr cc_EQ,0x0bdb34
0bdb2c  movb RL5,0xf688
0bdb30  movb [r9],RL5
0bdb32  jmpr cc_UC,0x0bdb38
0bdb34  LAB_0bdb34: movb RL4,#0x0
0bdb36  movb [r9],RL4
0bdb38  LAB_0bdb38: mov r9,[r0+]
0bdb3a  rets
*/
