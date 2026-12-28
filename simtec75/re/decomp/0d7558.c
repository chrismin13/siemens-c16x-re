// obd_m09_vin @ 0d7558  (46 bytes)

/* GAP fn (mode $09 InfoType 02): VIN, 17 bytes from RAM 0xC8A2, length 20 */

void obd_m09_vin(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 2;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 1;
  uVar2 = 0;
  uVar1 = param_1 + 2;
  do {
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = (&v_vin)[uVar2];
    uVar2 = uVar2 + 1;
    uVar1 = uVar1 + 1;
  } while (uVar2 < 0x11);
  v_diag_len = 0x14;
  return;
}


/* ---- disassembly ----
0d7558  movb RL1,#0x2
0d755a  mov r13,r12
0d755c  add r12,#0x1
0d755e  movb [r13],RL1
0d7560  movb RL2,#0x1
0d7562  mov r13,r12
0d7564  add r12,#0x1
0d7566  movb [r13],RL2
0d7568  mov r13,#0x0
0d756a  LAB_0d756a: movb RL1,[r13+#0xc8a2]
0d756e  mov r14,r12
0d7570  add r12,#0x1
0d7572  movb [r14],RL1
0d7574  add r13,#0x1
0d7576  cmp r13,#0x11
0d757a  jmpr cc_C,0x0d756a
0d757c  mov r12,#0x14
0d7580  mov 0xf428,r12
0d7584  rets
*/
