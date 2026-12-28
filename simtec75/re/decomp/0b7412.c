// obd_fault_find_slot @ 0b7412  (42 bytes)

/* slot index (0..9) of fault id RL12 in 0xD1FA, 0xFF if not stored (name from 01_lib, verified) */

byte obd_fault_find_slot(char param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  if (v_flt_count != 0) {
    do {
      if ((&v_flt_tab)[(uint3)bVar1 * 0x20] == param_1) {
        return bVar1;
      }
      bVar1 = bVar1 + 1;
    } while (bVar1 < v_flt_count);
  }
  return 0xff;
}


/* ---- disassembly ----
0b7412  movb RL1,#0x0
0b7414  movb RL2,#0x0
0b7416  cmpb RL2,0xc81a
0b741a  jmpr cc_NC,0x0b7436
0b741c  LAB_0b741c: movbz r13,RL1
0b741e  shl r13,#0x5
0b7420  movb RL2,[r13+#0xd1fa]
0b7424  mov r3,r12
0b7426  cmpb RL2,RL3
0b7428  jmpr cc_NE,0x0b742e
0b742a  movb RL4,RL1
0b742c  rets
0b742e  LAB_0b742e: addb RL1,#0x1
0b7430  cmpb RL1,0xc81a
0b7434  jmpr cc_C,0x0b741c
0b7436  LAB_0b7436: movb RL4,0xff1e
0b743a  rets
*/
