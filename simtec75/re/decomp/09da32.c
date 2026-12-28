// crk_ang_ign_trigger @ 09da32  (48 bytes)

/* Runs at teeth 22, 52, 82 and 112: picks the coil that fires next from table 0x936BA (or 0x936BE
   when both coils of a pair fire, 0xFD8A.8) with the segment number 0xCD43, puts it in 0xCD34 and
   starts the software interrupt ign_isr_cc31_kick, which plans the coil charging */

void crk_ang_ign_trigger(void)

{
  byte bVar1;
  
  bVar1 = *(byte *)(v_seg_cyl_isr + 0xb6ba);
  if ((*(char *)(*(byte *)(v_seg_cyl_isr + 0xb6ba) + 0xcd2a) != '\0') ||
     (((v_pwr_flags & 0x100) != 0 &&
      (bVar1 = *(byte *)(v_seg_cyl_isr + 0xb6be),
      *(char *)(*(byte *)(v_seg_cyl_isr + 0xb6be) + 0xcd2a) != '\0')))) {
    v_ign_kick_cyl = bVar1;
    CC14IC = CC14IC | 0x80;
  }
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09da32  movbz r0,0xcd43
09da36  movb RL0,[r0+#0xb6ba]
09da3a  movb RL1,[r0+#0xcd2a]
09da3e  cmpb RL1,#0x0
09da40  jmpr cc_NE,0x09da58
09da42  jnb 0xfd8a.0x8,0x09da60
09da46  movbz r0,0xcd43
09da4a  movb RL0,[r0+#0xb6be]
09da4e  movb RL1,[r0+#0xcd2a]
09da52  cmpb RL1,#0x0
09da54  jmpr cc_NE,0x09da58
09da56  jmpr cc_UC,0x09da60
09da58  LAB_09da58: movb 0xcd34,RL0
09da5c  extr #0x1
09da5e  bset 0xff94.0x7
09da60  LAB_09da60: jmpr cc_UC,0x09daf2
*/
