// obd_simcond_clear_rec @ 0c9772  (26 bytes)

/* zeroes all 6 bytes of a similar-conditions record at near ptr R12 */

void obd_simcond_clear_rec(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0c9772  movb RL1,#0x0
0c9774  movb [r12+#0x4],RL1
0c9778  movb [r12+#0x5],RL1
0c977c  movb [r12+#0x1],RL1
0c9780  movb [r12],RL1
0c9782  movb [r12+#0x3],RL1
0c9786  movb [r12+#0x2],RL1
0c978a  ret
*/
