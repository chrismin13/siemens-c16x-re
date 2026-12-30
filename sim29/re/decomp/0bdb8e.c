// obd_ff_dtc_read @ 0bdb8e  (36 bytes)

/* Copies freeze-frame triggering DTC bytes (0xCDB5:0xCDB4) to [R12..R12+1] if freeze frame valid
   (0xE1B1==1) [unused] */

void obd_ff_dtc_read(ushort param_1)

{
  undefined1 uVar1;
  char cVar2;
  
  cVar2 = DAT_00e1b1;
  if (cVar2 != '\x01') {
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = 0;
    return;
  }
  uVar1 = DAT_00cdb5;
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar1;
  uVar1 = v_obd_ff_buf;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = uVar1;
  return;
}


/* ---- disassembly ----
0bdb8e  movb RL4,0xe1b1
0bdb92  cmpb RL4,#0x1
0bdb94  jmpr cc_NE,0x0bdba6
0bdb96  mov r4,r12
0bdb98  movb [r4],0xcdb5
0bdb9c  movb RL4,0xcdb4
0bdba0  movb [r12+#0x1],RL4
0bdba4  rets
0bdba6  LAB_0bdba6: movb RL4,#0x0
0bdba8  mov r5,r12
0bdbaa  movb [r5],RL4
0bdbac  movb [r12+#0x1],RL4
0bdbb0  rets
*/
