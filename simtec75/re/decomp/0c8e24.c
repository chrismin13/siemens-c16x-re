// obd_simcond_slot @ 0c8e24  (32 bytes)

/* returns index 0..5 if fault id RL12 is in similar-conditions table 0x91FA2 ({0x26..0x29, 0x74,
   0x75}), else 6 */

byte obd_simcond_slot(char param_1)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = 0;
  cVar1 = t_obd_simcond_ids;
  while ((param_1 != cVar1 && (bVar2 = bVar2 + 1, bVar2 < 6))) {
    cVar1 = *(char *)((uint3)bVar2 + 0x91fa2);
  }
  return bVar2;
}


/* ---- disassembly ----
0c8e24  mov r2,r12
0c8e26  movb RL1,#0x0
0c8e28  cmpb RL2,0x9fa2
0c8e2c  jmpr cc_EQ,0x0c8e40
0c8e2e  LAB_0c8e2e: addb RL1,#0x1
0c8e30  movbz r12,RL1
0c8e32  cmp r12,#0x6
0c8e34  jmpr cc_SGE,0x0c8e40
0c8e36  movbz r12,RL1
0c8e38  movb RL3,[r12+#0x9fa2]
0c8e3c  cmpb RL3,RL2
0c8e3e  jmpr cc_NE,0x0c8e2e
0c8e40  LAB_0c8e40: movb RL4,RL1
0c8e42  rets
*/
