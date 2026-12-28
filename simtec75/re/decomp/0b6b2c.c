// obd_fault_id_flags_init @ 0b6b2c  (60 bytes)

/* At start-up (0dcd7c) and ignition on (0dfde4): for fault numbers 1 to 0x76 sets bits 0x21 in
   0xC81D (enabled, not passed since ignition on) when any symptom of the fault is enabled in the
   calibration, else clears them */

void obd_fault_id_flags_init(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 1;
  do {
    v_flt_status_tmp = (ushort)*(byte *)((uint3)(bVar2 + 0xc81d & 0x3fff) + 0x70000);
    uVar1 = obd_fault_symptom_flags(bVar2);
    if ((uVar1 & 1) == 0) {
      v_flt_status_tmp = v_flt_status_tmp & 0xffde;
    }
    else {
      v_flt_status_tmp = v_flt_status_tmp | 0x21;
    }
    *(undefined1 *)((uint3)(bVar2 + 0xc81d & 0x3fff) + 0x70000) = (undefined1)v_flt_status_tmp;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x77);
  return;
}


/* ---- disassembly ----
0b6b2c  mov [-r0],r6
0b6b2e  movb RL6,#0x1
0b6b30  LAB_0b6b30: mov r12,#0xc81d
0b6b34  movbz r13,RL6
0b6b36  add r12,r13
0b6b38  movb RL1,[r12]
0b6b3a  movbz r13,RL1
0b6b3c  mov 0xfd9c,r13
0b6b40  mov [-r0],r12
0b6b42  movbz r12,RL6
0b6b44  calls 0x0b74aa
0b6b48  mov r12,[r0+]
0b6b4a  jnb r4.0x0,0x0b6b54
0b6b4e  bset 0xfd9c.0x5
0b6b50  bset 0xfd9c.0x0
0b6b52  jmpr cc_UC,0x0b6b58
0b6b54  LAB_0b6b54: bclr 0xfd9c.0x5
0b6b56  bclr 0xfd9c.0x0
0b6b58  LAB_0b6b58: movb [r12],0xfd9c
0b6b5c  addb RL6,#0x1
0b6b5e  cmpb RL6,#0x77
0b6b62  jmpr cc_C,0x0b6b30
0b6b64  mov r6,[r0+]
0b6b66  rets
*/
