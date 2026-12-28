// cam_fault_reload_counter @ 0b2fc8  (40 bytes)

/* At engine start sets the intake cam sensor fault counter (P0340) just above half of its limit, so
   a missing cam signal is noticed quickly after the start (0xC7BC, used in cam_in_monitor 0b3234)
    */

void cam_fault_reload_counter(void)

{
  ushort uVar1;
  
  if ((v_sys_mode & 0x20) == 0) {
    DAT_00c7bc = (*(byte *)((uint3)(USHORT_090ea0 + 3 & 0x3fff) + 0x70000) >> 1) + 1;
    uVar1 = obd_fault_get_entry_ptr(2);
    *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) = DAT_00c7bc;
    v_cru_flags = v_cru_flags & 0xfffb;
  }
  return;
}


/* ---- disassembly ----
0b2fc8  movb RL1,0xce0c
0b2fcc  jb r1.0x5,0x0b2fee
0b2fd0  mov r12,0x8ea0
0b2fd4  movb RL2,[r12+#0x3]
0b2fd8  movbz r2,RL2
0b2fda  shr r2,#0x1
0b2fdc  addb RL2,#0x1
0b2fde  movb 0xc7bc,RL2
0b2fe2  mov r12,#0x2
0b2fe4  calls 0x0b7484
0b2fe8  movb [r4],0xc7bc
0b2fec  bclr 0xfd3c.0x2
0b2fee  LAB_0b2fee: rets
*/
